/*26. Реализовать работу с контейнерами: 1. queue, 2. stack, 3. priority_queue, 
которые будут хранить объекты классов по предметной области. 
Класс должен содержать функционал по предметной области (добавление, удаление, редактирование, поиск, фильтр данных). 
Для контейнера реализовать добавление, удаление, редактирование, вывод содержимого контейнера на экран и в файл, 
поиск и сортировку элементов. Необходимо создать удобное пользовательское меню для тестирования всех реализованных функций. 
Предметная область: учет элементов пользовательского интерфейса (UI).*/

#include "l5_classes_header.h"
#include <windows.h>

static UIElement read_element(int id) {
    UIElement e;
    e.id = id;
    std::cout << "Название: "; std::cin >> e.name;
    std::cout << "Тип: "; std::cin >> e.type;
    std::cout << "Приоритет: "; std::cin >> e.priority;
    std::cout << "Координата x: "; std::cin >> e.x;
    std::cout << "Координата y: "; std::cin >> e.y;
    return e;
}

template <typename Container>
static void run_menu(Container& c, const std::string& title) {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n--- " << title << " ---\n"
            << "1. Добавить\n"
            << "2. Удалить по id\n"
            << "3. Редактировать по id\n"
            << "4. Найти по id\n"
            << "5. Фильтр по типу\n"
            << "6. Сортировка по названию\n"
            << "7. Показать содержимое\n"
            << "8. Сохранить в файл\n"
            << "0. Назад\n"
            << "Ваш выбор: ";
        std::cin >> choice;

        switch (choice) {
        case 1: {
            int id; std::cout << "id: "; std::cin >> id;
            c.add(read_element(id));
            std::cout << "Добавлено\n";
            break;
        }
        case 2: {
            int id; std::cout << "id: "; std::cin >> id;
            std::cout << (c.remove_by_id(id) ? "Удалено\n" : "Не найдено\n");
            break;
        }
        case 3: {
            int id; std::cout << "id: "; std::cin >> id;
            UIElement nv = read_element(id);
            std::cout << (c.edit_by_id(id, nv) ? "Изменено\n" : "Не найдено\n");
            break;
        }
        case 4: {
            int id; std::cout << "id: "; std::cin >> id;
            UIElement found;
            if (c.find_by_id(id, found)) found.print();
            else std::cout << "Не найдено\n";
            break;
        }
        case 5: {
            std::string t; std::cout << "Тип: "; std::cin >> t;
            for (const auto& e : c.filter_by_type(t)) e.print();
            break;
        }
        case 6: {
            for (const auto& e : c.sorted_by_name()) e.print();
            break;
        }
        case 7: {
            c.print();
            break;
        }
        case 8: {
            std::string file; std::cout << "Файл: "; std::cin >> file;
            c.save(file);
            std::cout << "Сохранено\n";
            break;
        }
        case 0: break;
        default: std::cout << "Такого пункта нет\n";
        }
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n===== МЕНЮ =====\n"
            << "1. События UI (queue)\n"
            << "2. Модальные окна (stack)\n"
            << "3. Уведомления (priority_queue)\n"
            << "0. Выход\n"
            << "Ваш выбор: ";
        std::cin >> choice;

        switch (choice) {
        case 1: {
            UIEventQueue c;
            c.add(UIElement(1, "click_save", "event", 1, 10, 20));
            c.add(UIElement(2, "type_text", "event", 3, 50, 50));
            c.add(UIElement(3, "click_cancel", "event", 2, 100, 30));
            run_menu(c, "UIEventQueue");
            break;
        }
        case 2: {
            UIWindowStack c;
            c.add(UIElement(10, "main_window", "window", 0, 0, 0));
            c.add(UIElement(11, "settings_dialog", "window", 0, 200, 100));
            c.add(UIElement(12, "confirm_delete", "window", 0, 300, 150));
            run_menu(c, "UIWindowStack");
            break;
        }
        case 3: {
            UINotificationPq c;
            c.add(UIElement(20, "new_message", "notification", 5, 0, 0));
            c.add(UIElement(21, "error_save", "notification", 9, 0, 0));
            c.add(UIElement(22, "low_battery", "notification", 2, 0, 0));
            run_menu(c, "UINotificationPq");
            break;
        }
        case 0: std::cout << "Выход\n"; break;
        default: std::cout << "Такого пункта нет\n";
        }
    }
    return 0;
}