#pragma once

#include <string>
#include <utility>

class Task {
public:
    Task(int id, std::string title, int categoryId, bool done = false)
        : id_(id), title_(std::move(title)), categoryId_(categoryId), done_(done) {}

    int id() const { return id_; }
    const std::string& title() const { return title_; }
    int categoryId() const { return categoryId_; }
    bool done() const { return done_; }

    void edit(std::string title, int categoryId, bool done) {
        title_ = std::move(title);
        categoryId_ = categoryId;
        done_ = done;
    }

private:
    int id_;
    std::string title_;
    int categoryId_;
    bool done_;
};
