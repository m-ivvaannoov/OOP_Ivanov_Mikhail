#ifndef FACTORY_H
#define FACTORY_H

#include <stdexcept>

class Factory{
    private:
        int spawn_interval;
        int spawn_countdown;
        int hp;
        int max_hp;
    public:
        Factory(int spawn_interval, int max_hp);

        bool is_not_broken() const;
        void take_damage(int damage);
        bool spawn_time();
};

#endif