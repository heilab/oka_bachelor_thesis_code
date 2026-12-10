#pragma once

class status
{
private:
    /* data */
    float current_position;
public:
    status(/* args */);
    ~status();
    
    enum State{
        READY,
        INSERTING,
        INSERTED,
        HANGING,
        NO_LOAD,
        EXSERTING,
        EXSERTED,
        FINISHED
    };

    State current_state;

    void init();
    void update_current_position();
    double get_current_position();
};

inline status mechanism;