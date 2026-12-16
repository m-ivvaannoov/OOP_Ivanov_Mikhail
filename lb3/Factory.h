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
        struct SavedState{
            int spawn_interval;
            int spawn_countdown;
            int hp;
            int max_hp;
        };

        SavedState get_saved_state();
        Factory(int spawn_interval, int max_hp);
        explicit Factory(SavedState& stats);

        int get_hp() const;
        int get_max_hp() const;
        bool is_not_broken() const;
        void take_damage(int damage);
        bool spawn_time();


        
};

#endif