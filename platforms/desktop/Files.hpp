#pragma once
#include "runtime/menu/Settings.hpp"
#include <SDL3/SDL.h>
#include "native/application/Installation.hpp"
#include "runtime/storage/UserData.hpp"
#include <atomic>
#include <future>

namespace desktop {
using Action = kaikeidou::HostAction;
struct Request {
    Action action = Action::None;
    std::string replay;
    std::vector<std::string> files;
    std::string error;
};

void choose_files(SDL_Window* window, Request request);

struct Result {
    Action action;
    std::string error, replay;
    std::vector<std::string> legacy;
    std::unique_ptr<thkkd::Installation> install;
    unsigned skipped = 0;
};

class Files {
public:
    explicit Files(std::filesystem::path root);
    ~Files();
    void start(Request request);
    void cancel() { cancelled_ = true; }
    bool ready() const;
    Result finish() { return job_.get(); }
    int progress() const { return progress_.load(); }

private:
    Result execute(const Request& request);
    std::filesystem::path root_;
    thkkd::UserData data_;
    std::atomic<int> progress_{0};
    std::atomic<bool> cancelled_{false};
    std::future<Result> job_;
};
}
