#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>

class UIElement {
public:
    int id = 0;
    std::string name;
    std::string type;
    int priority = 0;
    int x = 0;
    int y = 0;
    bool visible = true;

    UIElement() = default;

    UIElement(int id_, std::string name_, std::string type_,
        int priority_ = 0, int x_ = 0, int y_ = 0, bool visible_ = true)
        : id(id_), name(std::move(name_)), type(std::move(type_)),
        priority(priority_), x(x_), y(y_), visible(visible_) {
    }

    void print() const {
        std::cout << "id: " << id
            << " | Название: " << name
            << " | Тип: " << type
            << " | Приоритет: " << priority
            << " | (x,y): (" << x << "," << y << ")"
            << " | Видимый? " << (visible ? "да" : "нет")
            << "\n";
    }

    std::string to_string() const {
        return std::to_string(id) + ";" + name + ";" + type + ";" +
            std::to_string(priority) + ";" + std::to_string(x) + ";" +
            std::to_string(y) + ";" + (visible ? "1" : "0");
    }
};

bool operator<(const UIElement& a, const UIElement& b) {
    return a.priority < b.priority;
}

void save_to_file(const std::string& filename,
    const std::vector<UIElement>& items) {
    std::ofstream f(filename);
    if (!f.is_open()) { std::cout << "cannot open " << filename << "\n"; return; }
    for (const auto& e : items) f << e.to_string() << "\n";
}

class UIEventQueue {
    std::queue<UIElement> data;

public:
    void add(const UIElement& e) { data.push(e); }

    bool pop() {
        if (data.empty()) return false;
        data.pop();
        return true;
    }

    bool remove_by_id(int id) {
        bool found = false;
        std::queue<UIElement> tmp;
        while (!data.empty()) {
            if (!found && data.front().id == id) found = true;
            else tmp.push(data.front());
            data.pop();
        }
        data = std::move(tmp);
        return found;
    }

    bool edit_by_id(int id, const UIElement& new_elem) {
        bool found = false;
        std::queue<UIElement> tmp;
        while (!data.empty()) {
            UIElement e = data.front();
            data.pop();
            if (!found && e.id == id) { e = new_elem; found = true; }
            tmp.push(e);
        }
        data = std::move(tmp);
        return found;
    }

    bool find_by_id(int id, UIElement& out) const {
        std::queue<UIElement> copy = data;
        while (!copy.empty()) {
            if (copy.front().id == id) { out = copy.front(); return true; }
            copy.pop();
        }
        return false;
    }

    std::vector<UIElement> to_vector() const {
        std::vector<UIElement> v;
        std::queue<UIElement> copy = data;
        while (!copy.empty()) { v.push_back(copy.front()); copy.pop(); }
        return v;
    }

    std::vector<UIElement> filter_by_type(const std::string& t) const {
        std::vector<UIElement> res;
        for (const auto& e : to_vector()) if (e.type == t) res.push_back(e);
        return res;
    }

    std::vector<UIElement> sorted_by_name() const {
        auto v = to_vector();
        std::sort(v.begin(), v.end(),
            [](const UIElement& a, const UIElement& b) { return a.name < b.name; });
        return v;
    }

    void print() const {
        std::cout << "== UIEventQueue (" << data.size() << ") ==\n";
        for (const auto& e : to_vector()) e.print();
    }

    void save(const std::string& filename) const {
        save_to_file(filename, to_vector());
    }

    size_t size() const { return data.size(); }
    bool empty() const { return data.empty(); }
};

class UIWindowStack {
    std::stack<UIElement> data;

    std::vector<UIElement> to_vector() const {
        std::vector<UIElement> v(data.size());
        std::stack<UIElement> copy = data;
        for (int i = static_cast<int>(v.size()) - 1; i >= 0; --i) {
            v[i] = copy.top();
            copy.pop();
        }
        return v;
    }

    void from_vector(const std::vector<UIElement>& v) {
        while (!data.empty()) data.pop();
        for (const auto& e : v) data.push(e);
    }

public:
    void add(const UIElement& e) { data.push(e); }

    bool pop() {
        if (data.empty()) return false;
        data.pop();
        return true;
    }

    bool remove_by_id(int id) {
        auto v = to_vector();
        auto it = std::find_if(v.begin(), v.end(),
            [&](const UIElement& e) { return e.id == id; });
        if (it == v.end()) return false;
        v.erase(it);
        from_vector(v);
        return true;
    }

    bool edit_by_id(int id, const UIElement& new_elem) {
        auto v = to_vector();
        bool found = false;
        for (auto& e : v) if (e.id == id) { e = new_elem; found = true; break; }
        if (found) from_vector(v);
        return found;
    }

    bool find_by_id(int id, UIElement& out) const {
        for (const auto& e : to_vector())
            if (e.id == id) { out = e; return true; }
        return false;
    }

    std::vector<UIElement> filter_by_type(const std::string& t) const {
        std::vector<UIElement> res;
        for (const auto& e : to_vector()) if (e.type == t) res.push_back(e);
        return res;
    }

    std::vector<UIElement> sorted_by_name() const {
        auto v = to_vector();
        std::sort(v.begin(), v.end(),
            [](const UIElement& a, const UIElement& b) { return a.name < b.name; });
        return v;
    }

    void print() const {
        std::cout << "== UIWindowStack (" << data.size()
            << ", снизу вверх) ==\n";
        for (const auto& e : to_vector()) e.print();
    }

    void save(const std::string& filename) const {
        save_to_file(filename, to_vector());
    }

    size_t size() const { return data.size(); }
    bool empty() const { return data.empty(); }
};

class UINotificationPq {
    std::priority_queue<UIElement> data;

    std::vector<UIElement> to_vector() const {
        auto copy = data;
        std::vector<UIElement> v;
        while (!copy.empty()) { v.push_back(copy.top()); copy.pop(); }
        return v;
    }

    void from_vector(const std::vector<UIElement>& v) {
        while (!data.empty()) data.pop();
        for (const auto& e : v) data.push(e);
    }

public:
    void add(const UIElement& e) { data.push(e); }

    bool pop() {
        if (data.empty()) return false;
        data.pop();
        return true;
    }

    bool remove_by_id(int id) {
        auto v = to_vector();
        auto it = std::find_if(v.begin(), v.end(),
            [&](const UIElement& e) { return e.id == id; });
        if (it == v.end()) return false;
        v.erase(it);
        from_vector(v);
        return true;
    }

    bool edit_by_id(int id, const UIElement& new_elem) {
        auto v = to_vector();
        bool found = false;
        for (auto& e : v) if (e.id == id) { e = new_elem; found = true; break; }
        if (found) from_vector(v);
        return found;
    }

    bool find_by_id(int id, UIElement& out) const {
        for (const auto& e : to_vector())
            if (e.id == id) { out = e; return true; }
        return false;
    }

    std::vector<UIElement> filter_by_type(const std::string& t) const {
        std::vector<UIElement> res;
        for (const auto& e : to_vector()) if (e.type == t) res.push_back(e);
        return res;
    }

    std::vector<UIElement> sorted_by_name() const {
        auto v = to_vector();
        std::sort(v.begin(), v.end(),
            [](const UIElement& a, const UIElement& b) { return a.name < b.name; });
        return v;
    }

    void print() const {
        std::cout << "== UINotificationPq (" << data.size()
            << ", по приоритету) ==\n";
        for (const auto& e : to_vector()) e.print();
    }

    void save(const std::string& filename) const {
        save_to_file(filename, to_vector());
    }

    size_t size() const { return data.size(); }
    bool empty() const { return data.empty(); }
};