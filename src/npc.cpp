#include "npc.h"

// Конструктор NPC с явным указанием параметров
NPC::NPC(Type t, int _x, int _y, const std::string& _name) 
    : type(t), x(_x), y(_y), name(_name) {}  // Инициализация полей класса

// Конструктор NPC из входного потока (для загрузки из файла)
NPC::NPC(Type t, std::istream &is) : type(t) {  // Инициализация типа, чтение остального из потока
    is >> x >> y >> name;  // Чтение координат и имени из потока
}

// Метод для подписки наблюдателя на события боя NPC
void NPC::subscribe(std::shared_ptr<IFightObserver> observer) {
    observers.push_back(observer);  // Добавление наблюдателя в вектор наблюдателей
}

// Метод для уведомления всех наблюдателей о результате боя
void NPC::fight_notify(const std::shared_ptr<NPC> defender, bool win) {
    for (auto &o : observers) {  // Цикл по всем подписанным наблюдателям
        o->on_fight(shared_from_this(), defender, win);  // Вызов метода наблюдателя
    }
}

// Метод проверки, находится ли другой NPC в пределах заданной дистанции
bool NPC::is_close(const std::shared_ptr<NPC> &other, size_t distance) const {
    double dx = x - other->x;  // Разность координат X
    double dy = y - other->y;  // Разность координат Y
    return (dx * dx + dy * dy) <= (distance * distance);  // Сравнение квадратов расстояний
}

// Метод сохранения состояния NPC в выходной поток
void NPC::save(std::ostream &os) {
    os << x << " " << y << " " << name;  // Запись координат и имени в поток
}