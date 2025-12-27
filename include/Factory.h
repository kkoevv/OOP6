#pragma once
#include "npc.h"
#include "Bear.h"
#include "Werewolf.h"
#include "Rogue.h"
#include "Observers.h"
#include <memory>
#include <random>
#include <set>

class NPCFactory {
    // Приватные члены класса
    std::shared_ptr<ConsoleObserver> console_observer;  // Наблюдатель для вывода в консоль
    std::shared_ptr<FileObserver> file_observer;        // Наблюдатель для записи в файл
    std::set<std::string> used_names;                   // Множество уже использованных имен
    
    // Метод для генерации случайного имени в зависимости от типа NPC
    std::string generate_name(NPC::Type npc_type) {
        // Статические списки имен для каждого типа NPC
        static std::vector<std::string> bear_names = {"Бурый", "Гризли", "Мишка", "Топтыгин"};
        static std::vector<std::string> werewolf_names = {"Волк", "Лунный", "Клык", "Ночной"};
        static std::vector<std::string> rogue_names = {"Вор", "Тень", "Клинок", "Ловкач"};
        
        // Статические генераторы случайных чисел (создаются один раз)
        static std::random_device rd;
        static std::mt19937 gen(rd());
        
        // Выбор имени в зависимости от типа NPC
        switch(npc_type) {
            case NPC::Type::Bear:
                // Случайное имя из списка имен для медведей
                return bear_names[std::uniform_int_distribution<>(0, bear_names.size()-1)(gen)];
            case NPC::Type::Werewolf:
                // Случайное имя из списка имен для оборотней
                return werewolf_names[std::uniform_int_distribution<>(0, werewolf_names.size()-1)(gen)];
            case NPC::Type::Rogue:
                // Случайное имя из списка имен для разбойников
                return rogue_names[std::uniform_int_distribution<>(0, rogue_names.size()-1)(gen)];
            default:
                return "Безымянный";  // Имя по умолчанию для неизвестных типов
        }
    }
    
    // Метод для генерации уникального имени (не повторяющегося)
    std::string generate_unique_name(NPC::Type type) {
        // Делаем до 100 попыток найти уникальное имя
        for (int i = 0; i < 100; ++i) {
            std::string name = generate_name(type);  // Генерируем случайное имя
            // Проверяем, не использовалось ли это имя ранее
            if (used_names.find(name) == used_names.end()) return name;
        }
        // Если не удалось найти уникальное имя, добавляем суффикс с номером
        return generate_name(type) + "_" + std::to_string(used_names.size());
    }
    
public:
    // Конструктор фабрики
    NPCFactory() {
        // Создаем экземпляры наблюдателей
        console_observer = std::make_shared<ConsoleObserver>();
        file_observer = std::make_shared<FileObserver>();
    }
    
    // Основной метод для создания NPC
    std::shared_ptr<NPC> create(NPC::Type type, int x, int y, const std::string& name = "") {
        // Валидация координат (должны быть в пределах 0-500)
        if (x < 0 || x > 500 || y < 0 || y > 500) {
            std::cerr << "Координаты должны быть в диапазоне 0-500" << std::endl;
            return nullptr;
        }
        
        // Определяем имя NPC: если не передано, генерируем уникальное
        std::string npc_name = name.empty() ? generate_unique_name(type) : name;
        // Проверяем уникальность имени
        if (used_names.find(npc_name) != used_names.end()) {
            std::cerr << "Имя '" << npc_name << "' уже используется" << std::endl;
            return nullptr;
        }
        
        // Создаем конкретный тип NPC в зависимости от переданного типа
        std::shared_ptr<NPC> npc;
        switch(type) {
            case NPC::Type::Bear:
                npc = std::make_shared<Bear>(x, y, npc_name);
                break;
            case NPC::Type::Werewolf:
                npc = std::make_shared<Werewolf>(x, y, npc_name);
                break;
            case NPC::Type::Rogue:
                npc = std::make_shared<Rogue>(x, y, npc_name);
                break;
            default:
                std::cerr << "Неизвестный тип NPC" << std::endl;
                return nullptr;
        }
        
        // Регистрируем имя как использованное
        used_names.insert(npc_name);
        // Подписываем NPC на наблюдателей
        npc->subscribe(console_observer);
        npc->subscribe(file_observer);
        return npc;  // Возвращаем созданного NPC
    }
    
    // Метод для загрузки NPC из потока (десериализация)
    std::shared_ptr<NPC> load(std::istream &is) {
        int type;
        // Читаем тип NPC из потока
        if (!(is >> type)) return nullptr;
        
        // Создаем NPC нужного типа, используя конструктор из потока
        std::shared_ptr<NPC> npc;
        switch(static_cast<NPC::Type>(type)) {
            case NPC::Type::Bear:
                npc = std::make_shared<Bear>(is);  // Bear читает свои данные из потока
                break;
            case NPC::Type::Werewolf:
                npc = std::make_shared<Werewolf>(is);  // Werewolf читает свои данные из потока
                break;
            case NPC::Type::Rogue:
                npc = std::make_shared<Rogue>(is);  // Rogue читает свои данные из потока
                break;
            default:
                return nullptr;  // Неизвестный тип
        }
        
        // Регистрируем имя загруженного NPC
        used_names.insert(npc->get_name());
        // Подписываем загруженного NPC на наблюдателей
        npc->subscribe(console_observer);
        npc->subscribe(file_observer);
        return npc;  // Возвращаем загруженного NPC
    }
};