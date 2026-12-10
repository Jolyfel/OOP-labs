#include "l6_classes_header.h"
#include <windows.h>

static void print_types() {
    std::cout << "1. Button\n"
        << "2. TextField\n"
        << "3. CheckBox\n"
        << "4. Slider\n"
        << "5. Dropdown\n";
}

static std::string type_name(int t) {
    switch (t) {
    case 1: return "Button";
    case 2: return "TextField";
    case 3: return "CheckBox";
    case 4: return "Slider";
    case 5: return "Dropdown";
    }
    return "";
}

static void add_factory_method(std::vector<std::unique_ptr<UiElement>>& store) {
    print_types();
    int t = 0; std::cout << "Ваш выбор: "; read_int(t);
    ButtonCreator bc; TextFieldCreator tfc; CheckBoxCreator cbc;
    SliderCreator sc; DropdownCreator dc;
    Creator* c = nullptr;
    switch (t) {
    case 1: c = &bc; break;
    case 2: c = &tfc; break;
    case 3: c = &cbc; break;
    case 4: c = &sc; break;
    case 5: c = &dc; break;
    default: std::cout << "Неверный ввод\n"; return;
    }
    store.push_back(c->create());
    std::cout << "Добавлено (" << type_name(t) << ")\n";
}

static void add_factory_method_with_args(std::vector<std::unique_ptr<UiElement>>& store) {
    print_types();
    int t = 0; std::cout << "Ваш выбор: "; read_int(t);
    std::string n; std::cout << "Название: "; read_string(n);
    ButtonCreator bc; TextFieldCreator tfc; CheckBoxCreator cbc;
    SliderCreator sc; DropdownCreator dc;
    switch (t) {
    case 1: {
        std::string lbl, act;
        std::cout << "Надпись: ";  read_string(lbl);
        std::cout << "Действие: "; read_string(act);
        store.push_back(bc.create(n, lbl, act));
        break;
    }
    case 2: {
        std::string ph; int ml = 0;
        std::cout << "Подсказка: ";  read_string(ph);
        std::cout << "Макс.длина: "; read_int(ml);
        store.push_back(tfc.create(n, ph, ml));
        break;
    }
    case 3: {
        std::string lbl; int c = 0;
        std::cout << "Надпись: ";       read_string(lbl);
        std::cout << "Отмечен (0/1): "; read_int(c);
        store.push_back(cbc.create(n, lbl, c != 0));
        break;
    }
    case 4: {
        int mn = 0, mx = 0, v = 0;
        std::cout << "Минимум: ";  read_int(mn);
        std::cout << "Максимум: "; read_int(mx);
        std::cout << "Значение: "; read_int(v);
        store.push_back(sc.create(n, mn, mx, v));
        break;
    }
    case 5: {
        std::string s; int sel = 0;
        std::cout << "Пункты (через запятую): "; read_string(s);
        std::cout << "Индекс выбранного: ";      read_int(sel);
        std::vector<std::string> its;
        std::stringstream ss(s); std::string tok;
        while (std::getline(ss, tok, ',')) its.push_back(tok);
        store.push_back(dc.create(n, its, sel));
        break;
    }
    default: std::cout << "Неверный ввод\n"; return;
    }
    std::cout << "Добавлено (" << type_name(t) << ")\n";
}

static void add_factory_constructor(std::vector<std::unique_ptr<UiElement>>& store) {
    print_types();
    int t = 0; std::cout << "Ваш выбор: "; read_int(t);
    std::string n; std::cout << "Название: "; read_string(n);
    switch (t) {
    case 1: {
        std::string lbl, act;
        std::cout << "Надпись: ";  read_string(lbl);
        std::cout << "Действие: "; read_string(act);
        store.push_back(Button::create(n, lbl, act));
        break;
    }
    case 2: {
        std::string ph; int ml = 0;
        std::cout << "Подсказка: ";  read_string(ph);
        std::cout << "Макс.длина: "; read_int(ml);
        store.push_back(TextField::create(n, ph, ml));
        break;
    }
    case 3: {
        std::string lbl; int c = 0;
        std::cout << "Надпись: "; read_string(lbl);
        std::cout << "Отмечен (0/1): "; read_int(c);
        store.push_back(CheckBox::create(n, lbl, c != 0));
        break;
    }
    case 4: {
        int mn = 0, mx = 0, v = 0;
        std::cout << "Минимум: "; read_int(mn);
        std::cout << "Максимум: "; read_int(mx);
        std::cout << "Значение: "; read_int(v);
        store.push_back(Slider::create(n, mn, mx, v));
        break;
    }
    case 5: {
        std::string s; int sel = 0;
        std::cout << "Пункты (через запятую): "; read_string(s);
        std::cout << "Индекс выбранного: "; read_int(sel);
        std::vector<std::string> its;
        std::stringstream ss(s); std::string tok;
        while (std::getline(ss, tok, ',')) its.push_back(tok);
        store.push_back(Dropdown::create(n, its, sel));
        break;
    }
    default: std::cout << "Неверный ввод\n"; return;
    }
    std::cout << "Добавлено (" << type_name(t) << ")\n";
}

static void add_polymorphic_factory(const PolymorphicFactory& factory,
    std::vector<std::unique_ptr<UiElement>>& store) {
    auto ts = factory.types();
    for (size_t i = 0; i < ts.size(); ++i)
        std::cout << (i + 1) << ". " << ts[i] << "\n";
    int t = 0; std::cout << "Ваш выбор: "; read_int(t);
    if (t < 1 || static_cast<size_t>(t) > ts.size()) {
        std::cout << "Неверный ввод\n"; return;
    }
    std::string n; std::cout << "Название: "; read_string(n);
    auto e = factory.create(ts[t - 1], n);
    if (e) { store.push_back(std::move(e)); std::cout << "Добавлено\n"; }
    else std::cout << "Ошибка фабрики\n";
}

static void clone_element(const std::vector<std::unique_ptr<UiElement>>& store,
    std::vector<std::unique_ptr<UiElement>>& out) {
    if (store.empty()) { std::cout << "Список пуст\n"; return; }
    int idx = -1; std::cout << "Индекс для клонирования: "; read_int(idx);
    if (idx < 0 || static_cast<size_t>(idx) >= store.size()) {
        std::cout << "Неверный индекс\n"; return;
    }
    out.push_back(store[idx]->clone());
    std::cout << "Склонировано\n";
}

static void remove_element(std::vector<std::unique_ptr<UiElement>>& store) {
    if (store.empty()) { std::cout << "Список пуст\n"; return; }
    int idx = -1; std::cout << "Индекс: "; read_int(idx);
    if (idx < 0 || static_cast<size_t>(idx) >= store.size()) {
        std::cout << "Неверный индекс\n"; return;
    }
    store.erase(store.begin() + idx);
    std::cout << "Удалено\n";
}

static void edit_element(std::vector<std::unique_ptr<UiElement>>& store) {
    if (store.empty()) { std::cout << "Список пуст\n"; return; }
    int idx = -1; std::cout << "Индекс: "; read_int(idx);
    if (idx < 0 || static_cast<size_t>(idx) >= store.size()) {
        std::cout << "Неверный индекс\n"; return;
    }
    store[idx]->edit();
    std::cout << "Изменено\n";
}

static void print_all(const std::vector<std::unique_ptr<UiElement>>& store) {
    if (store.empty()) { std::cout << "Список пуст\n"; return; }
    for (size_t i = 0; i < store.size(); ++i) {
        std::cout << i << ": ";
        store[i]->print(std::cout);
    }
}

static void save_all(const std::vector<std::unique_ptr<UiElement>>& store) {
    std::string fn; std::cout << "Файл: "; read_string(fn);
    std::ofstream f(fn);
    if (!f.is_open()) { std::cout << "Не удалось открыть файл\n"; return; }
    for (const auto& e : store) f << e->to_string() << "\n";
    std::cout << "Сохранено (" << store.size() << ")\n";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::vector<std::unique_ptr<UiElement>> store;

    PolymorphicFactory factory;
    factory.register_creator("Button", std::make_unique<ButtonCreator>());
    factory.register_creator("TextField", std::make_unique<TextFieldCreator>());
    factory.register_creator("CheckBox", std::make_unique<CheckBoxCreator>());
    factory.register_creator("Slider", std::make_unique<SliderCreator>());
    factory.register_creator("Dropdown", std::make_unique<DropdownCreator>());

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n===== Учёт UI-элементов =====\n"
            << "1. Добавить (фабричный метод)\n"
            << "2. Добавить (фабричный метод с аргументами)\n"
            << "3. Добавить (фабричный конструктор)\n"
            << "4. Добавить (полиморфная фабрика)\n"
            << "5. Клонировать элемент (полиморфное копирование)\n"
            << "6. Удалить по индексу\n"
            << "7. Редактировать по индексу\n"
            << "8. Показать все\n"
            << "9. Сохранить в файл\n"
            << "0. Выход\n"
            << "Ваш выбор: ";

        if (!read_int(choice)) {
            std::cout << "Ожидается число, попробуйте снова\n";
            continue;
        }

        switch (choice) {
        case 1: add_factory_method(store); break;
        case 2: add_factory_method_with_args(store); break;
        case 3: add_factory_constructor(store); break;
        case 4: add_polymorphic_factory(factory, store); break;
        case 5: clone_element(store, store); break;
        case 6: remove_element(store); break;
        case 7: edit_element(store); break;
        case 8: print_all(store); break;
        case 9: save_all(store); break;
        case 0: std::cout << "Выход\n"; break;
        default: std::cout << "Нет такого пункта\n";
        }
    }
    return 0;
}