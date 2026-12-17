#include <terminal_ctrl.hpp>
#include "controls.hpp"

void Controls::set_controls(int mode)
{
    switch (mode)
    {
        case 1 : 
            key_up    = terminal_ctrl::KeyCode::KEY_UP;
            key_down  = terminal_ctrl::KeyCode::KEY_DOWN;
            key_left  = terminal_ctrl::KeyCode::KEY_LEFT;
            key_right = terminal_ctrl::KeyCode::KEY_RIGHT;
            break;
        case 2 : 
            key_up    = terminal_ctrl::KeyCode::KEY_z;
            key_down  = terminal_ctrl::KeyCode::KEY_s;
            key_left  = terminal_ctrl::KeyCode::KEY_q;
            key_right = terminal_ctrl::KeyCode::KEY_d;
            break;
        default: break;
    }
}