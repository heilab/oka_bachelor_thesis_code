#pragma once

class params
{
private:
    /* data */
public:
    params() = default;
    ~params() = default;
    inline static float inserted_position = 25.5; //ばね1つ係合の時は24
    inline static double manual_change_pos = 18;
    inline static float one_step = 1;
    inline static double max_load = 30;
    inline static double weight_load = 10; //1つ係合は10
    inline static double min_pos = 5;
};