#pragma once
#include "runtime/menu/Settings.hpp"
#include "runtime/replay/Session.hpp"
#include <array>
#include <string>
#include <vector>

namespace kaikeidou {
class MenuController {
public:
    MenuController(GameState&, GameHost&, CombinedGameHost&, ReplaySession&, std::string);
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
    void restored(std::vector<std::string> paths);
private:
    enum class Page {
        Title, Difficulty, Player, Weapon, Training, Replay, Local, Imported, Details,
        SavePrompt, Slots, Name, Overwrite, Options, Picture, Audio, Controls, Bindings,
        Touch, Practice, Storage, Confirm, Migrate, Busy
    };
    static constexpr std::string_view letters = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz!\"#$_&'()*+,-./0123456789:;<=>?@";
    static_assert(letters.size() == 84);
    static constexpr int pageRows = 13;
    struct Location { Page page; int cursor; };
    struct Row { std::string key, value; bool enabled = true; bool gbk = false; };
    struct Film { std::string path; ReplayInfo info; };
    GameState& w;
    GameHost& host;
    CombinedGameHost& game;
    ReplaySession& session;
    std::string root;
    std::vector<Location> trail;
    std::vector<Row> rows;
    std::vector<Film> local, imported;
    std::vector<std::string> pending;
    std::size_t converting = 0;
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
    RunSpec practice;
    RuntimeSettings original;
    std::array<std::uint32_t,5> oldGameSettings{};
    void push(Page next, int selection = 0);
    void back(bool commit = false);
    void home(int item);
    void build();
    void draw();
    void navigate(int delta);
    void adjust(int delta);
    int activate();
    void open_title(int index);
    void set_page(Page next, int selection);
    void change_settings(bool commit);
    void read_binding(std::array<std::uint8_t,256>&, unsigned&);
    void volumes();
    void scan();
    void open_film(int item);
    void convert(std::vector<std::string> paths, bool preserve);
    bool next_conversion();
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
