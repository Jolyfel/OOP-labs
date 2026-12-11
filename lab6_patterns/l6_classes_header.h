#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <memory>

bool read_int(int& out) {
    if (std::cin >> out) return true;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return false;
}

bool read_string(std::string& out) {
    if (std::cin >> out) return true;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return false;
}

class UiElement {
public:
    std::string name;
    int x = 0, y = 0;
    int width = 100, height = 30;
    bool visible = true;

    UiElement(std::string n, int x_ = 0, int y_ = 0,
        int w = 100, int h = 30, bool v = true)
        : name(std::move(n)), x(x_), y(y_), width(w), height(h), visible(v) {
    }

    virtual ~UiElement() = default;

    virtual std::string type() const = 0;
    virtual std::unique_ptr<UiElement> clone() const = 0; //prototype
    virtual std::string specific_to_string() const = 0;
    virtual void print_specific(std::ostream& os) const = 0;
    virtual void read_specific() = 0;

    std::string to_string() const { //template method
        std::ostringstream oss;
        oss << type() << ";" << name << ";" << x << ";" << y << ";"
            << width << ";" << height << ";" << (visible ? "1" : "0")
            << ";" << specific_to_string();
        return oss.str();
    }

    void print(std::ostream& os) const {
        os << "[" << type() << "] | Название: " << name
            << " | Позиция: (" << x << "," << y << ")"
            << " | Размер: " << width << "x" << height
            << " | Видимый? " << (visible ? "да" : "нет");
        print_specific(os);
        os << "\n";
    }

    void edit() {
        std::cout << "Название: "; read_string(name);
        int tmp;
        std::cout << "x: "; if (read_int(tmp)) x = tmp;
        std::cout << "y: "; if (read_int(tmp)) y = tmp;
        std::cout << "Ширина: "; if (read_int(tmp)) width = tmp;
        std::cout << "Высота: "; if (read_int(tmp)) height = tmp;
        std::cout << "Видимость (0/1): "; if (read_int(tmp)) visible = (tmp != 0);

        read_specific();
    }
};

class Button : public UiElement {
public:
    std::string label;
    std::string action;

    Button(std::string n = "btn", std::string lbl = "OK",
        std::string act = "onOk", int x_ = 0, int y_ = 0)
        : UiElement(std::move(n), x_, y_),
        label(std::move(lbl)), action(std::move(act)) {
    }

    std::string type() const override { return "Button"; }

    std::unique_ptr<UiElement> clone() const override {
        return std::make_unique<Button>(*this);
    }

    std::string specific_to_string() const override {
        return label + ";" + action;
    }

    void print_specific(std::ostream& os) const override {
        os << " | Надпись:" << label << " | Действие:" << action;
    }

    void read_specific() override {
        std::cout << "Надпись: ";  read_string(label);
        std::cout << "Действие: "; read_string(action);
    }

    static std::unique_ptr<Button> create(std::string name, std::string label, //static factory
        std::string action) {
        return std::make_unique<Button>(std::move(name), std::move(label),
            std::move(action));
    }
};

class TextField : public UiElement {
public:
    std::string placeholder;
    int maxLen;

    TextField(std::string n = "tf", std::string ph = "input",
        int ml = 100, int x_ = 0, int y_ = 0)
        : UiElement(std::move(n), x_, y_),
        placeholder(std::move(ph)), maxLen(ml) {
    }

    std::string type() const override { return "TextField"; }

    std::unique_ptr<UiElement> clone() const override {
        return std::make_unique<TextField>(*this);
    }

    std::string specific_to_string() const override {
        return placeholder + ";" + std::to_string(maxLen);
    }

    void print_specific(std::ostream& os) const override {
        os << " | Подсказка:" << placeholder << " | Макс.длина:" << maxLen;
    }

    void read_specific() override {
        std::cout << "Подсказка: ";  read_string(placeholder);
        int tmp;
        std::cout << "Макс.длина: "; if (read_int(tmp)) maxLen = tmp;
    }

    static std::unique_ptr<TextField> create(std::string name,
        std::string placeholder,
        int maxLen) {
        return std::make_unique<TextField>(std::move(name),
            std::move(placeholder), maxLen);
    }
};

class CheckBox : public UiElement {
public:
    std::string label;
    bool checked;

    CheckBox(std::string n = "cb", std::string lbl = "check",
        bool c = false, int x_ = 0, int y_ = 0)
        : UiElement(std::move(n), x_, y_),
        label(std::move(lbl)), checked(c) {
    }

    std::string type() const override { return "CheckBox"; }

    std::unique_ptr<UiElement> clone() const override {
        return std::make_unique<CheckBox>(*this);
    }

    std::string specific_to_string() const override {
        return label + ";" + (checked ? "1" : "0");
    }

    void print_specific(std::ostream& os) const override {
        os << " | Надпись:" << label << " | Отмечен: " << (checked ? "да" : "нет");
    }

    void read_specific() override {
        std::cout << "Надпись: "; read_string(label);
        int c;
        std::cout << "Отмечен (0/1): "; if (read_int(c)) checked = (c != 0);
    }

    static std::unique_ptr<CheckBox> create(std::string name, std::string label,
        bool checked) {
        return std::make_unique<CheckBox>(std::move(name), std::move(label), checked);
    }
};

class Slider : public UiElement {
public:
    int minVal, maxVal, value;

    Slider(std::string n = "sld", int mn = 0, int mx = 100, int v = 0,
        int x_ = 0, int y_ = 0)
        : UiElement(std::move(n), x_, y_),
        minVal(mn), maxVal(mx), value(v) {
    }

    std::string type() const override { return "Slider"; }

    std::unique_ptr<UiElement> clone() const override {
        return std::make_unique<Slider>(*this);
    }

    std::string specific_to_string() const override {
        return std::to_string(minVal) + ";" + std::to_string(maxVal) + ";" +
            std::to_string(value);
    }

    void print_specific(std::ostream& os) const override {
        os << " | Мин:" << minVal << " | Макс:" << maxVal
            << " | Значение:" << value;
    }

    void read_specific() override {
        int tmp;
        std::cout << "Минимум: ";  if (read_int(tmp)) minVal = tmp;
        std::cout << "Максимум: "; if (read_int(tmp)) maxVal = tmp;
        std::cout << "Значение: "; if (read_int(tmp)) value = tmp;
    }

    static std::unique_ptr<Slider> create(std::string name, int minVal,
        int maxVal, int value) {
        return std::make_unique<Slider>(std::move(name), minVal, maxVal, value);
    }
};

class Dropdown : public UiElement {
public:
    std::vector<std::string> items;
    int selected;

    Dropdown(std::string n = "dd",
        std::vector<std::string> its = { "Yes", "No" },
        int sel = 0, int x_ = 0, int y_ = 0)
        : UiElement(std::move(n), x_, y_),
        items(std::move(its)), selected(sel) {
    }

    std::string type() const override { return "Dropdown"; }

    std::unique_ptr<UiElement> clone() const override {
        return std::make_unique<Dropdown>(*this);
    }

    std::string specific_to_string() const override {
        std::ostringstream oss;
        for (size_t i = 0; i < items.size(); ++i) {
            if (i) oss << "|";
            oss << items[i];
        }
        oss << ";" << selected;
        return oss.str();
    }

    void print_specific(std::ostream& os) const override {
        os << " | Пункты:[";
        for (size_t i = 0; i < items.size(); ++i) {
            if (i) os << ",";
            os << items[i];
        }
        os << "] | Выбран:" << selected;
    }

    void read_specific() override {
        std::cout << "Пункты (через запятую): ";
        std::string s;
        read_string(s);
        items.clear();
        std::stringstream ss(s);
        std::string tok;
        while (std::getline(ss, tok, ',')) items.push_back(tok);
        int sel;
        std::cout << "Индекс выбранного: "; if (read_int(sel)) selected = sel;
    }

    static std::unique_ptr<Dropdown> create(std::string name,
        std::vector<std::string> items,
        int selected) {
        return std::make_unique<Dropdown>(std::move(name), std::move(items), selected);
    }
};

class Creator {
public:
    virtual std::unique_ptr<UiElement> create() const = 0; //factory method
    virtual ~Creator() = default;
};

class ButtonCreator : public Creator {
public:
    std::unique_ptr<UiElement> create() const override {
        return std::make_unique<Button>("btn", "OK", "onOk");
    }
    std::unique_ptr<Button> create(std::string n, std::string lbl,
        std::string act) const {
        return std::make_unique<Button>(std::move(n), std::move(lbl), std::move(act));
    }
};

class TextFieldCreator : public Creator {
public:
    std::unique_ptr<UiElement> create() const override {
        return std::make_unique<TextField>("tf", "input", 100);
    }
    std::unique_ptr<TextField> create(std::string n, std::string ph, int ml) const {
        return std::make_unique<TextField>(std::move(n), std::move(ph), ml);
    }
};

class CheckBoxCreator : public Creator {
public:
    std::unique_ptr<UiElement> create() const override {
        return std::make_unique<CheckBox>("cb", "check", false);
    }
    std::unique_ptr<CheckBox> create(std::string n, std::string lbl, bool c) const {
        return std::make_unique<CheckBox>(std::move(n), std::move(lbl), c);
    }
};

class SliderCreator : public Creator {
public:
    std::unique_ptr<UiElement> create() const override {
        return std::make_unique<Slider>("sld", 0, 100, 50);
    }
    std::unique_ptr<Slider> create(std::string n, int mn, int mx, int v) const {
        return std::make_unique<Slider>(std::move(n), mn, mx, v);
    }
};

class DropdownCreator : public Creator {
public:
    std::unique_ptr<UiElement> create() const override {
        return std::make_unique<Dropdown>("dd",
            std::vector<std::string>{"Yes", "No"}, 0);
    }
    std::unique_ptr<Dropdown> create(std::string n,
        std::vector<std::string> its, int sel) const {
        return std::make_unique<Dropdown>(std::move(n), std::move(its), sel);
    }
};

class PolymorphicFactory {  //parameterized factory
    std::map<std::string, std::unique_ptr<Creator>> registry;
public:
    void register_creator(const std::string& type, std::unique_ptr<Creator> c) {
        registry[type] = std::move(c);
    }
    std::unique_ptr<UiElement> create(const std::string& type,
        const std::string& name) const {
        auto it = registry.find(type);
        if (it == registry.end()) return nullptr;
        auto e = it->second->create();
        e->name = name;
        return e;
    }
    std::vector<std::string> types() const {
        std::vector<std::string> v;
        for (const auto& p : registry) v.push_back(p.first);
        return v;
    }
};