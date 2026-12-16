#include "simulation/math/FloatBits.hpp"
#include "../support/Headless.hpp"
#include "simulation/stages/StageState.hpp"
#include "game/session/GameHost.hpp"
#include "game/session/Session.hpp"
#include "game/training/Training.hpp"
#include "game/training/Archive.hpp"
#include "game/replay/StateFields.hpp"
#include "game/replay/Checkpoint.hpp"
#include "simulation/projectile/ProjectileCollisionRadii.hpp"
#include "miniz.h"
#include <algorithm>
#include <atomic>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <mutex>
#include <stdexcept>
#include <thread>

namespace {
using namespace kaikeidou;
using Bytes = std::vector<std::uint8_t>;
using U = std::uint32_t;
struct Run {
    HeadlessBackend backend;
    RenderQueue queue;
    DirectInputBuffer input;
    GameSession session{"", backend, queue, input};
    GameState& world = session.world();
    Run() {
        world.savedata.options = {0, 0, true, true};
        world.music.current_track = 0;
        session.host().skip_pixels = true;
        session.host().silent = true;
    }
};

struct Entry {
    RunSpec spec;
    MediaPosition media;
    U seed = 0, track = 0;
    Bytes payload;
};
struct Route {
    RunSpec start;
    std::vector<Entry> entries;
    std::uint64_t steps = 0;
    unsigned bubbleEntries = 0;
};
std::vector<Route> routes() {
    std::vector<Route> result;
    for (unsigned rank = 0; rank < 6; ++rank)
        for (unsigned pilot = 0; pilot < 3; ++pilot)
            for (unsigned weapon = 0; weapon < 3; ++weapon)
                for (unsigned i = 0; i < (rank < 4 ? 6u : rank == 4 ? 1u : 8u); ++i) {
                    RunSpec s;
                    s.mode = GameMode::Training;
                    s.loadout = {pilot, weapon};
                    s.difficulty = rank;
                    s.stage = rank < 4 ? i : rank + 2;
                    s.challenge = rank == 5 ? i : 0;
                    Route route{s};
                    do {
                        for (const auto& attack : training_attacks(s)) {
                            s.attack = attack.entry;
                            route.entries.push_back({s});
                        }
                        s.section = adjacent_section(s, 1);
                        s.attack = 0;
                    } while (s.stage != 7 && s.section != 0);
                    result.push_back(std::move(route));
                }
    return result;
}

void capture(Run& run, Entry& entry) {
    const auto& source = run.world;
    auto clean = std::make_unique<GameState>();
    auto& target = *clean;
    target.stage = source.stage;
    target.stage.flash = 255;
    target.ex_vectors = source.ex_vectors;
    target.orbits = source.orbits;
    target.background = source.background;
    for (unsigned i = 0; i < source.meshes.count; ++i)
        target.meshes.meshes[i].rows = source.meshes.meshes[i].rows;
    target.enemies.next_id = source.enemies.next_id;
    for (unsigned i = 0; i < source.enemies.enemies.size(); ++i)
        if (source.enemies.enemies[i].active == 1) target.enemies.enemies[i] = source.enemies.enemies[i];
    target.projectiles.cursors = source.projectiles.cursors;
    for (unsigned i = 0; i < source.projectiles.bubbles.size(); ++i) {
        const auto& bubble = source.projectiles.bubbles[i];
        if (bubble.active == 1 && bubble.phase != BubblePhase::Clearing) target.projectiles.bubbles[i] = bubble;
    }
    target.boss.actor = source.boss.actor;
    target.boss.attack.kind = source.boss.attack.kind;
    if (source.boss.actor.active) {
        target.boss.attack = source.boss.attack;
        target.boss.attack.playerHit = 0;
        target.boss.attack.result = target.boss.attack.resultTicks = target.boss.attack.usedBomb = 0;
        target.boss.animation = source.boss.animation;
        target.boss.clock = source.boss.clock;
        if (!source.boss.attack.casting()) {
            target.boss.animation.portraitVisible = 0;
            target.boss.animation.panel = {};
            target.boss.attack.bonus = 0;
        }
    }
    entry.media = run.session.host().position();
    entry.media.music = 0;
    entry.track = source.music.current_track;
    entry.seed = run.session.host().platform_seed;
    using namespace checkpoint::detail;
    Bytes bytes(length<true>());
    Fields<Writer> output{{bytes.data()}};
    auto cursor = source.random.cursor();
    fields<true>(output, target, cursor);
    mz_ulong n = mz_compressBound(bytes.size());
    entry.payload.resize(n);
    if (mz_compress2(entry.payload.data(), &n, bytes.data(), bytes.size(), MZ_BEST_COMPRESSION) != MZ_OK)
        throw std::runtime_error("Compression failed");
    entry.payload.resize(n);
}

bool needsBubble(const StageState& stage) {
    if (stage.index == 5 && stage.section() == StagePart::Midboss)
        return stage.phase<Stage6Midboss>() == Stage6Midboss::SilentSirenBubble;
    if (stage.section() != StagePart::Boss) return false;
    switch (stage.index) {
    case 4: {
        const auto attack = stage.phase<Stage5Attack>();
        return attack == Stage5Attack::WaterDanceBubble || attack == Stage5Attack::SeasonalDanceBubble ||
               attack == Stage5Attack::CiderBubbles || attack == Stage5Attack::KaguraBubbles;
    }
    case 5: return stage.phase<Stage6Attack>() == Stage6Attack::MarineBenefitBubble;
    case 6: {
        const auto attack = stage.phase<ExtraAttack>();
        return attack == ExtraAttack::PhysicsBubble || attack == ExtraAttack::DanceBubbles;
    }
    default: return false;
    }
}

bool enterBubble(GameState& world) {
    for (const auto& bubble : world.projectiles.bubbles) {
        if (bubble.active != 1 || bubble.phase != BubblePhase::Forming || !bubble.targetRadius) continue;
        world.player.position = bubble.position;
        return true;
    }
    return false;
}

void generate(Route& route) {
    if (route.entries.size() == 1) return;
    auto run = std::make_unique<Run>();
    auto& world = run->world;
    auto& session = run->session;
    auto start = route.start;
    start.power = 200;
    start.matchless = true;
    if (!session.record(start)) throw std::runtime_error(session.error());
    auto& input = run->input;
    for (auto& entry : route.entries) {
        const auto& spec = entry.spec;
        if (!spec.section) continue;
        const auto& stage = world.stage;
        auto arrived = [&] {
            if (Section(spec.section) == Section::FirstHalf) return world.enemies.next_id != 0;
            return stage.part == spec.section && stage.subphase == spec.attack;
        };
        while (!arrived()) {
            if (stage.index != start.stage || !stage.running() || world.screen != Screen::Battle ||
                route.steps >= 150000)
                throw std::runtime_error("Unreachable section " + std::to_string(spec.section) + "/" +
                                         std::to_string(spec.attack) + " at " + std::to_string(stage.part) + "/" +
                                         std::to_string(stage.subphase) + " frame " + std::to_string(stage.frame));
            const bool enter = needsBubble(stage);
            input.set(Control::Confirm, !enter);
            input.set(Control::Advance, !enter && world.dialogue.fields.line && !(world.replay.cursor & 1));
            if (enter) enterBubble(world);
            if (!session.step()) throw std::runtime_error(session.error());
            ++route.steps;
        }
        capture(*run, entry);
    }
}

Bytes encode(const std::vector<Route>& routes) {
    std::vector<const Entry*> entries;
    for (const auto& route : routes)
        for (const auto& entry : route.entries)
            entries.push_back(&entry);
    std::sort(entries.begin(), entries.end(),
              [](const Entry* a, const Entry* b) { return training::key(a->spec) < training::key(b->spec); });
    Bytes bytes(training::signature, training::signature + 8);
    append_u32(bytes, training::version);
    append_u32(bytes, U(entries.size()));
    append_u32(bytes, U(checkpoint::detail::length<true>()));
    append_u32(bytes, 0);
    auto offset = U(training::headerBytes + training::entryBytes * entries.size());
    for (const auto* entry : entries) {
        append_u32(bytes, training::key(entry->spec));
        append_u32(bytes, offset);
        append_u32(bytes, U(entry->payload.size()));
        append_u32(bytes, entry->track);
        append_u32(bytes, entry->seed);
        for (auto movie : entry->media.movies)
            append_u32(bytes, movie.encode());
        offset += U(entry->payload.size());
    }
    put_u32(bytes.data() + 20,
            U(mz_crc32(0, bytes.data() + training::headerBytes, bytes.size() - training::headerBytes)));
    bytes.reserve(offset);
    for (const auto* entry : entries)
        bytes.insert(bytes.end(), entry->payload.begin(), entry->payload.end());
    return bytes;
}

template <class Action> void process(std::vector<Route>& routes, Action action) {
    std::atomic<std::size_t> next{0};
    std::mutex output;
    unsigned failures = 0;
    const unsigned workers = std::min(4u, std::max(1u, std::thread::hardware_concurrency()));
    std::vector<std::thread> pool;
    for (unsigned i = 0; i < workers; ++i)
        pool.emplace_back([&] {
            for (;;) {
                const auto index = next.fetch_add(1);
                if (index >= routes.size()) break;
                auto& route = routes[index];
                try {
                    action(route);
                } catch (const std::exception& error) {
                    std::lock_guard guard(output);
                    ++failures;
                    const auto& s = route.start;
                    std::cerr << "Stage " << s.stage + 1 << " rank " << s.difficulty << " pilot "
                              << s.loadout.character << " weapon " << s.loadout.weapon << ": " << error.what()
                              << std::endl;
                }
            }
        });
    for (auto& worker : pool)
        worker.join();
    if (failures) throw std::runtime_error(std::to_string(failures) + " failed routes");
}

void check(Route& route, const Bytes& bytes) {
    auto run = std::make_unique<Run>();
    run->backend.catalog = &bytes;
    auto& world = run->world;
    auto& session = run->session;
    auto& input = run->input;
    for (const auto& entry : route.entries) {
        auto spec = entry.spec;
        spec.lives = 3;
        spec.bombs = 2;
        spec.power = 315;
        spec.oxygen = 17;
        spec.hydrogen = 126;
        const auto require = [&](bool ok, const std::string& what) {
            if (!ok)
                throw std::runtime_error("section " + std::to_string(spec.section) + "/" +
                                         std::to_string(spec.attack) + " " + what);
        };
        require(session.record(spec), "launch " + session.error());
        auto& stage = world.stage;
        const auto& p = world.player;
        const bool first = spec.section == unsigned(Section::FirstHalf);
        const auto part = spec.stage == 7 ? spec.challenge : first ? 0 : spec.section;
        require(stage.index == spec.stage && stage.part == part && stage.subphase == spec.attack, "wrong entry");
        require(!world.replay.cursor && stage.running() && world.screen == Screen::Battle &&
                    p.life == PlayerLife::Active && p.lives == spec.lives && p.bombs == spec.bombs &&
                    p.power == spec.power && p.oxygen == spec.oxygen && p.hydrogen == spec.hydrogen,
                "wrong initial resources");
        require(!world.shake.active && !world.boss.attack.resultTicks && !p.clearTicks && !p.clearBonus && !p.score,
                "previous reward");
        for (const auto& item : world.items.items)
            if (item.active) require(false, "previous drop");
        for (const auto& bullet : world.projectiles.bullets)
            require(!bullet.occupied(), "previous bullet");
        for (const auto& e : world.effects.effects)
            if (e.active) require(false, "previous effect");
        const auto& initial = session.data().checkpoints.front();
        require(checkpoint::valid(initial, spec), "invalid replay point");
        const auto retry = [&] {
            require(session.can_retry(), "did not reach pause or defeat");
            session.request_retry();
            require(session.step() && !world.replay.cursor && stage.index == spec.stage && stage.running(),
                    "retry failed");
            GameCheckpoint restarted;
            checkpoint::capture(world, restarted);
            require(restarted.state == initial.state && session.host().platform_seed == initial.platformSeed,
                    "retry state changed");
        };
        if (spec.stage == 7 && spec.challenge == 6 && spec.loadout.character == 2) {
            for (unsigned i = 0; i < 120 && stage.running(); ++i)
                require(session.step(), "contact test failed");
            require(stage.status == BattleStatus::ChallengeDefeated && world.pause.phase == PausePhase::Choose,
                    "expected immediate challenge defeat");
            retry();
        }
        const auto entries = training_attacks(spec);
        const auto expected = entries.find(spec.attack)->spell;
        const bool bubble = needsBubble(stage);
        if (bubble) {
            for (int i = 0; i < 390; ++i) {
                world.player.position = {fp::bits(8.0), fp::bits(16.0)};
                require(session.step() && stage.running() && stage.part == part && stage.subphase == spec.attack &&
                            !world.boss.attack.casting(),
                        "spell launched outside bubbles");
            }
            input.press(Control::Pause);
            require(session.step(), "cannot pause before bubble entry");
            input.release(Control::Pause);
            retry();
            ++route.bubbleEntries;
        }
        bool entered = false;
        const auto frames = expected.number || bubble ? 1300 : 120;
        for (int frame = 0; frame < frames; ++frame) {
            if ((bubble || frame >= 120) && world.boss.attack.casting()) break;
            if (bubble && enterBubble(world)) entered = true;
            input.set(Control::Left, spec.stage == 7 && frame < 24);
            const bool ok = session.step();
            if (!ok || world.screen != Screen::Battle || !stage.running())
                require(false, "cannot play at step " + std::to_string(world.replay.cursor) + " scene " +
                                   std::to_string(unsigned(stage.status)) + " challenge " +
                                   std::to_string(spec.challenge));
            if (frame == 0) require(!world.boss.attack.resultTicks, "inherited spell result");
        }
        if (bubble) require(entered && world.boss.attack.casting(), "bubble did not trigger spell");
        if (expected.number)
            require(world.boss.attack.casting() && world.boss.attack.spell == expected.number,
                    "selected spell differs from active spell");
        input.press(Control::Pause);
        require(session.step() && session.can_retry(), "pause failed");
        input.release(Control::Pause);
        retry();
    }
}

void verify(std::vector<Route>& all, const Bytes& bytes) {
    process(all, [&](Route& route) { check(route, bytes); });
    unsigned bubbles = 0;
    for (const auto& route : all)
        bubbles += route.bubbleEntries;
    std::cout << "All entries and retries passed, " << bubbles << " bubble entries checked inside and outside"
              << std::endl;
}
}

int main(int argc, char** argv) try {
    const bool checking = argc == 3 && std::string_view(argv[1]) == "--verify";
    if (argc != 2 && !checking) throw std::runtime_error("Usage: training-catalog [--verify] <training.bin>");
    auto all = routes();
    std::size_t count = 0;
    for (const auto& route : all)
        count += route.entries.size();
    std::cout << all.size() << " routes, " << count << " entries" << std::endl;
    if (checking) {
        std::ifstream input(std::filesystem::u8path(argv[2]), std::ios::binary | std::ios::ate);
        const auto size = input.tellg();
        if (size <= 0) throw std::runtime_error("Cannot open catalog");
        Bytes bytes(static_cast<std::size_t>(size));
        input.seekg(0);
        if (!input.read(reinterpret_cast<char*>(bytes.data()), size))
            throw std::runtime_error("Cannot read catalog");
        verify(all, bytes);
        return 0;
    }
    process(all, generate);
    const auto bytes = encode(all);
    verify(all, bytes);
    std::uint64_t steps = 0;
    unsigned bubbleEntries = 0;
    for (const auto& route : all)
        steps += route.steps;
    std::cout << steps << " steps, " << bytes.size() << " bytes" << std::endl;
    std::ofstream output(std::filesystem::u8path(argv[1]), std::ios::binary | std::ios::trunc);
    output.write(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    output.close();
    if (!output) throw std::runtime_error("Failed to write training catalog");
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << std::endl;
    return 1;
}
