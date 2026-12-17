#pragma once

#include <terminal_ctrl.hpp>

struct Controls
{
    terminal_ctrl::KeyCode key_up    {};
    terminal_ctrl::KeyCode key_down  {};
    terminal_ctrl::KeyCode key_left  {};
    terminal_ctrl::KeyCode key_right {};

    void set_controls(int mode);
};