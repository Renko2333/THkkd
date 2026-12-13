#pragma once
#include "Settings.hpp"
#include "native/application/GameSession.hpp"

namespace desktop {
enum class Page { Closed, Start, Settings, Library, Confirm, Busy };
enum class Action {
    None, Back, Assets, Replay, Library, Restart, Edit, Toggle, Fullscreen,
    Restore, Export, Play, Download, Erase, Previous, Next, Accept, Cancel
};

struct Command {
    Action action = Action::None;
    int index = 0;
    int direction = 1;
};

class Menu {
public:
    Page page() const noexcept { return page_; }
    void show(Page page, std::string message = {});
    void render(thkkd::GameSession& game, SDL_Window* window, const Settings& config);
    Command event(const SDL_Event& event, SDL_Window* window);
    std::string message;
    std::vector<std::string> replays;
    float progress = 0;
    bool cancellable = false;

private:
    struct Target {
        thkkd::Rect bounds;
        Command command;
    };

    bool select(thkkd::Rect rect, Command command);
    int hit(float x, float y) const;
    Command activate(int direction);

    Page page_ = Page::Closed;
    int focus_ = 0, pressed_ = -1;
    int first_ = 0;
    float scale_ = 1, left_ = 0, top_ = 0;
    std::vector<Target> targets_;
    thkkd::Overlay overlay_;
};
}
