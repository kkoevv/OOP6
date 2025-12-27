#pragma once
#include "npc.h"
#include <fstream>

// Класс ConsoleObserver - наблюдатель для вывода информации о боях в консоль
class ConsoleObserver : public IFightObserver {
public:
    // Метод, вызываемый при событии боя
    void on_fight(const std::shared_ptr<NPC> attacker,   // Атакующий NPC
                 const std::shared_ptr<NPC> defender,    // Защищающийся NPC
                 bool win) override {                    // Флаг победы атакующего
        if (win) {  // Если атакующий победил
            std::cout << attacker->get_name()  // Выводим имя атакующего
                      << " убил " << defender->get_name() << std::endl;  // Выводим имя защищающегося
        }
    }
};

// Класс FileObserver - наблюдатель для записи информации о боях в файл
class FileObserver : public IFightObserver {
    std::ofstream log_file;  // Файловый поток для записи логов
public:
    // Конструктор - открывает файл для записи
    FileObserver() { 
        log_file.open("log.txt", std::ios::app);  // Открываем файл в режиме добавления (append)
        if (log_file.is_open()) {  // Проверяем, успешно ли открыт файл
            log_file << "начало сессии " << std::endl;  // Записываем начало сессии
        }
    }
    
    // Деструктор - закрывает файл
    ~FileObserver() { 
        if (log_file.is_open()) {  // Проверяем, открыт ли файл
            log_file << "конец сессии " << std::endl;  // Записываем конец сессии
            log_file.close();  // Закрываем файл
        }
    }
    
    // Метод, вызываемый при событии боя
    void on_fight(const std::shared_ptr<NPC> attacker,   // Атакующий NPC
                 const std::shared_ptr<NPC> defender,    // Защищающийся NPC
                 bool win) override {                    // Флаг победы атакующего
        if (win && log_file.is_open()) {  // Если атакующий победил и файл открыт
            log_file << attacker->get_name()  // Записываем имя атакующего в файл
                     << " убил " << defender->get_name() << std::endl;  // Записываем имя защищающегося
        }
    }
};