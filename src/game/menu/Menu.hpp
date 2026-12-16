#pragma once
#include "game/progression/Progress.hpp"
#include "game/menu/Settings.hpp"
#include "game/session/Session.hpp"
#include <array>
#include <string>
#include <vector>

namespace kaikeidou {
class MenuController {
public:
    MenuController(GameSession&, std::string);
    RuntimeSettings options;
    DisplayOptions display;
    unsigned revision = 1;
    HostAction action = HostAction::None;
    std::string file;
    int frame();
    void completed(std::string message, std::string replay);
    void returned(bool save);
    void reset_input();
    void map_input(std::array<std::uint8_t,256>& keys, unsigned& buttons) {
        if (waiting) read_binding(keys,buttons);
        mapping.apply(keys,buttons);
    }
    bool busy() const;
    int advance(unsigned micros);
    void wait_for_stage();
private:
    enum class Page {
        Title, Difficulty, Player, Weapon, Stage, Opponent, Music, Training, Replay, Local, Imported, Details,
        SavePrompt, Slots, Name, Overwrite, Options, Picture, Audio, Controls, Bindings,
        Touch, Practice, Storage, Confirm, Busy
    };
    static constexpr std::string_view letters = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz!\"#$_&'()*+,-./0123456789:;<=>?@";
    static_assert(letters.size() == 84);
    static constexpr int pageRows = 13;
    struct Location { Page page; int cursor; };
    enum class Action {
        Start, Library, Music, Options, Quit, Difficulty, Character, Weapon, ChooseStage, ChooseOpponent, Track,
        Open, Back, Confirm, Decline,
        Stage, Section, Attack, Opponent, Lives, Bombs, Power, Oxygen, Hydrogen,
        LoadReplay, OpenReplay, Watch, ExportReplay, SaveSlot, ExportSaves, ImportSaves, Assets,
        Background, Smooth, Hitbox, Display, Resolution, Prompt, Bgm, BgmVolume, SeVolume,
        Keyboard, Gamepad, Defaults, Bind, FinishBindings, Touch, Movement, Fire, Slow, DoubleTap,
        Gain, Layout, Matchless, SaveOptions
    };
    struct Row {
        Action action;
        std::string key, value;
        bool enabled;
        int index;
        Page target;
    };
    struct Film { std::string path; ReplayInfo info; };
    GameState& w;
    GameHost& host;
    GameSession& session;
    std::string root;
    std::vector<Location> trail;
    std::vector<Row> rows;
    std::vector<Film> local, imported;
    bool gamepad = false, waiting = false, held = true;
    bool dirty = true;
    InputMap mapping;
    RuntimeSettings::Keys priorBindings{};
    int candidate = -1, capture = -1;
    unsigned previous = 0, repeat = 0;
    int direction = 0;
    Page page = Page::Title;
    int cursor = 0, slot = 0;
    std::string title, status, name, confirm_text;
    HostAction confirm = HostAction::None;
    Film selected{};
    RunSpec practice, campaign;
    GameMode mode = GameMode::Story;
    RunSpec& selection() { return mode == GameMode::Training ? practice : campaign; }
    struct Portrait { double x, y, scale, alpha; };
    std::array<Portrait, 3> portraits{};
    std::array<double, 3> weapon_x{}, weapon_alpha{};
    double rank_position = 0, weapon_opacity = 0;
    std::array<double, 6> card_scales{}, card_alpha{};
    std::array<int, 17> track_offset{};
    double rank_badge_y = -34;
    enum class Transition { None, Confirm, Back };
    Transition transition = Transition::None;
    int elapsed = 0;
    int transition_duration() const;
    bool close_page(Transition reason);
    int scroll = 0, last_move = 1;
    static constexpr int replay_index = 5;
    void open_start(GameMode);
    void choose_weapon(int weapon);
    void launch();
    void render_selection();
    void render_music();
    RuntimeSettings original;
    GameOptions oldGameSettings;
    void push(Page next, int selection = 0);
    void back(bool commit = false);
    void home(int item);
    void build();
    void draw();
    void navigate(int delta);
    void adjust(int delta);
    int activate();
    void set_page(Page next, int selection);
    void change_settings(bool commit);
    void read_binding(std::array<std::uint8_t,256>&, unsigned&);
    void volumes();
    void scan();
    void open_film(int item);
    void finish_job(std::string message);
    void enter_bind(int code);
    void save_slot();
    void render_name();
    void move_name(int delta, bool vertical);
    void render_title();
    void begin_training();
    std::string from_root(const std::string& path) const;
};
}
