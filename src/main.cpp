#include "npc.h"
#include "Factory.h"
#include "Visitor.h"
#include <iostream>
#include <fstream>
#include <random>
#include <limits>

// Сохранение в файл
void save(const set_t &npcs, const std::string &filename) {
    std::ofstream fs(filename);  // Создаем файловый поток для записи
    if (!fs) {
        std::cerr << "Ошибка открытия файла для записи" << std::endl;
        return;
    }
    fs << npcs.size() << std::endl;  // Сначала записываем количество NPC
    for (auto &npc : npcs) {
        npc->save(fs);  // Каждый NPC сериализует себя в поток
        fs << std::endl;  // Разделитель между NPC
    }
    std::cout << "Сохранено " << npcs.size() << " NPC в файл '" << filename << "'" << std::endl;
}

// Загрузка из файла
set_t load(const std::string &filename, NPCFactory &factory) {
    set_t result;  // Результирующий набор NPC
    std::ifstream is(filename);  // Создаем файловый поток для чтения
    if (!is) {
        std::cerr << " Ошибка открытия файла '" << filename << "'" << std::endl;
        return result;
    }
    
    int count;
    if (!(is >> count)) {  // Читаем количество сохраненных NPC
        std::cerr << " Ошибка чтения количества NPC" << std::endl;
        return result;
    }
    
    for (int i = 0; i < count; ++i) {
        auto npc = factory.load(is);  // Фабрика создает NPC из потока
        if (npc) {
            result.insert(npc);  // Добавляем успешно загруженный NPC в набор
        } else {
            std::cerr << " Ошибка загрузки NPC #" << (i+1) << std::endl;
        }
    }
    
    std::cout << " Загружено " << result.size() << " NPC из файла '" << filename << "'" << std::endl;
    return result;
}

// Печать списка NPC
void print_npcs(const set_t &npcs) {
    if (npcs.empty()) {
        std::cout << " Список NPC пуст" << std::endl;
        return;
    }
    
    std::cout << "\nсписок NPC (" << npcs.size() << "):" << std::endl;
    for (auto &npc : npcs) {
        npc->print();  // Каждый NPC выводит информацию о себе
    }
}

// Боевой режим
set_t fight(const set_t &npcs, size_t distance) {
    set_t dead_list;  // Список убитых NPC
    
    // Преобразуем set в vector для удобного индексирования
    std::vector<std::shared_ptr<NPC>> npc_list(npcs.begin(), npcs.end());
    
    std::cout << "\n  Начало боя (дальность: " << distance << ")" << std::endl;
    std::cout << "NPC на арене: " << npc_list.size() << std::endl;
    
    // Двойной цикл для проверки всех пар NPC
    for (size_t i = 0; i < npc_list.size(); ++i) {
        auto attacker = npc_list[i];  // Текущий атакующий NPC
        if (dead_list.find(attacker) != dead_list.end()) continue;  // Пропускаем уже убитых
        
        for (size_t j = i + 1; j < npc_list.size(); ++j) {
            auto defender = npc_list[j];  // Текущий защищающийся NPC
            if (dead_list.find(defender) != dead_list.end()) continue;  // Пропускаем уже убитых
            
            // Проверяем, находятся ли NPC в пределах дистанции для боя
            if (attacker->is_close(defender, distance)) {
                // Атакующий атакует защитника (прямая атака)
                auto visitor = std::make_shared<FightVisitor>(attacker);
                bool defender_dies = defender->accept(visitor);  // Visitor определяет исход
                
                // Защитник контратакует (ответная атака)
                auto counter_visitor = std::make_shared<FightVisitor>(defender);
                bool attacker_dies = attacker->accept(counter_visitor);  // Visitor определяет исход
                
                // Обработка результатов боя
                if (defender_dies) {
                    // Уведомляем Observer'ов о том, что attacker убил defender
                    attacker->fight_notify(defender, true);
                    dead_list.insert(defender);  // Добавляем защитника в список убитых
                }
                if (attacker_dies) {
                    // Уведомляем Observer'ов о том, что defender убил attacker
                    defender->fight_notify(attacker, true);
                    dead_list.insert(attacker);  // Добавляем атакующего в список убитых
                    break; // Атакующий умер, прекращаем его дальнейшие атаки
                }
            }
        }
    }
    
    std::cout << "Убито NPC: " << dead_list.size() << std::endl;
    return dead_list;  // Возвращаем список убитых NPC
}

// Очистка ввода
void clear_input() {
    std::cin.clear();  // Сбрасываем флаги ошибок
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  // Очищаем буфер ввода
}

// Главное меню
int main() {
    set_t npcs;  // Основной набор NPC
    NPCFactory factory;  // Фабрика для создания NPC
    
    // Генератор случайных чисел
    std::random_device rd;
    std::mt19937 gen(rd());
    
    int choice;  // Выбор пользователя в меню
    do {
        // Вывод меню
        std::cout << "\nМеню:\n";
        std::cout << "1. Добавить NPC\n";
        std::cout << "2. Показать всех NPC\n";
        std::cout << "3. Сохранить в файл\n";
        std::cout << "4. Загрузить из файла\n";
        std::cout << "5. Боевой режим\n";
        std::cout << "6. Сгенерировать случайных NPC\n";
        std::cout << "0. Выход\n";
        std::cout << "Выберите действие: ";
        
        std::cin >> choice;  // Чтение выбора пользователя
        clear_input();  // Очистка буфера ввода
        
        switch(choice) {
            case 1: {  // Добавление NPC вручную
                std::cout << "Тип NPC (1-Медведь, 2-Оборотень, 3-Разбойник): ";
                int type, x, y;
                std::string name;
                std::cin >> type >> x >> y >> name;  // Чтение параметров NPC
                
                // Создание NPC через фабрику
                if (auto npc = factory.create(static_cast<NPC::Type>(type), x, y, name)) {
                    npcs.insert(npc);  // Добавление созданного NPC в набор
                    std::cout << " NPC создан успешно" << std::endl;
                }
                clear_input();  // Очистка буфера ввода
                break;
            }
                
            case 2:  // Показать всех NPC
                print_npcs(npcs);
                break;
                
            case 3:  // Сохранить в файл
                save(npcs, "dungeon.txt");
                break;
                
            case 4:  // Загрузить из файла
                npcs = load("dungeon.txt", factory);
                break;
                
            case 5: {  // Боевой режим
                std::cout << "Введите дальность боя: ";
                size_t d;
                std::cin >> d;  // Чтение дистанции для боя
                clear_input();  // Очистка буфера ввода
                
                // Проведение боя
                auto dead = fight(npcs, d);
                // Удаление убитых NPC из основного набора
                for (auto &d : dead) {
                    npcs.erase(d);
                }
                std::cout << " Бой оончен. Осталось NPC: " << npcs.size() << std::endl;
                break;
            }
                
            case 6: {  // Генерация случайных NPC
                std::cout << "Сколько NPC сгенерировать? ";
                int n;
                std::cin >> n;  // Чтение количества NPC для генерации
                clear_input();  // Очистка буфера ввода
                
                // Генераторы случайных чисел для координат и типов
                std::uniform_int_distribution<> coord(0, 500);
                std::uniform_int_distribution<> type_dist(1, 3);
                
                int created = 0;  // Счетчик успешно созданных NPC
                for (int i = 0; i < n; ++i) {
                    // Создание случайного NPC через фабрику
                    if (auto npc = factory.create(
                        static_cast<NPC::Type>(type_dist(gen)),  // Случайный тип
                        coord(gen),  // Случайная координата X
                        coord(gen)   // Случайная координата Y
                    )) {
                        npcs.insert(npc);  // Добавление созданного NPC в набор
                        created++;  // Увеличение счетчика созданных NPC
                    }
                }
                std::cout << " Сгенерировано " << created << " NPC" << std::endl;
                break;
            }
                
            case 0:  // Выход из программы
                std::cout << "Выход из программы..." << std::endl;
                break;
                
            default:  // Неверный выбор
                std::cout << "Неверный выбор. Попробуйте снова." << std::endl;
        }
        
    } while (choice != 0);  // Цикл продолжается, пока не выбран выход
    
    return 0;  // Завершение программы
}