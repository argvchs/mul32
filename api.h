#include "lib/actions.h"
#include "lib/attributes.h"
#include "lib/decorations.h"
#include "lib/file.h"
#include "lib/utils.h"
#include <string_view>
inline std::string actions, decorations;
inline const float OPACITY = 20, COLORED = 100;
inline void add(std::string_view a, int x, int y) {
    decorations +=
        add_decoration{
            .decoration_image = "1.png",
            .tag = a,
            .position_x = (float)x,
            .position_y = (float)y,
            .opacity = OPACITY,
            .hitbox = hitbox::event,
        }
            .to_string();
}
inline void addcolored(std::string_view a, int x, int y, std::string_view color) {
    decorations +=
        add_decoration{
            .decoration_image = "1.png",
            .tag = a,
            .position_x = (float)x,
            .position_y = (float)y,
            .color = color,
            .opacity = COLORED,
            .hitbox = hitbox::event,
        }
            .to_string();
}
inline void addecolored(std::string_view a, int x, int y, std::string_view color, std::string_view b, std::string_view e) {
    decorations +=
        add_decoration{
            .decoration_image = "1.png",
            .tag = a,
            .position_x = (float)x,
            .position_y = (float)y,
            .color = color,
            .opacity = COLORED,
            .hitbox = hitbox::event,
            .hitbox_trigger_type = hitbox_trigger_type::per_touch,
            .hitbox_event_tag = e,
            .hitbox_detect_target = hitbox_detect_target::decoration,
            .hitbox_deco_tag = b,
        }
            .to_string();
}
inline void addb(std::string_view a, int x, int y, int w, int h) {
    decorations +=
        add_decoration{
            .decoration_image = "1.png",
            .tag = a,
            .position_x = x + float(w - 1) / 2,
            .position_y = y + float(h - 1) / 2,
            .scale_x = w ? float(w * 150 - 50) : 0,
            .scale_y = h ? float(h * 150 - 50) : 0,
            .opacity = OPACITY,
            .hitbox = hitbox::event,
        }
            .to_string();
}
inline void adde(std::string_view a, int x, int y, std::string_view b, std::string_view e) {
    decorations +=
        add_decoration{
            .decoration_image = "1.png",
            .tag = a,
            .position_x = (float)x,
            .position_y = (float)y,
            .opacity = OPACITY,
            .hitbox = hitbox::event,
            .hitbox_trigger_type = hitbox_trigger_type::per_touch,
            .hitbox_event_tag = e,
            .hitbox_detect_target = hitbox_detect_target::decoration,
            .hitbox_deco_tag = b,
        }
            .to_string();
}
inline void addc(std::string_view a, int x, int y, std::string_view b, std::string_view e,
                 float t) {
    decorations +=
        add_decoration{
            .decoration_image = "1.png",
            .tag = a,
            .position_x = (float)x,
            .position_y = (float)y,
            .opacity = OPACITY,
            .hitbox = hitbox::event,
            .hitbox_trigger_type = hitbox_trigger_type::repeat,
            .hitbox_repeat_interval = t,
            .hitbox_event_tag = e,
            .hitbox_detect_target = hitbox_detect_target::decoration,
            .hitbox_deco_tag = b,
        }
            .to_string();
}
inline void addeb(std::string_view a, int x, int y, int w, int h, std::string_view b,
                  std::string_view e) {
    decorations +=
        add_decoration{
            .decoration_image = "1.png",
            .tag = a,
            .position_x = x + float(w - 1) / 2,
            .position_y = y + float(h - 1) / 2,
            .scale_x = w ? float(w * 150 - 50) : 0,
            .scale_y = h ? float(h * 150 - 50) : 0,
            .opacity = OPACITY,
            .hitbox = hitbox::event,
            .hitbox_trigger_type = hitbox_trigger_type::per_touch,
            .hitbox_event_tag = e,
            .hitbox_detect_target = hitbox_detect_target::decoration,
            .hitbox_deco_tag = b,
        }
            .to_string();
}
inline void addcb(std::string_view a, int x, int y, int w, int h, std::string_view b,
                  std::string_view e, float t) {
    decorations +=
        add_decoration{
            .decoration_image = "1.png",
            .tag = a,
            .position_x = x + float(w - 1) / 2,
            .position_y = y + float(h - 1) / 2,
            .scale_x = w ? float(w * 150 - 50) : 0,
            .scale_y = h ? float(h * 150 - 50) : 0,
            .opacity = OPACITY,
            .hitbox = hitbox::event,
            .hitbox_trigger_type = hitbox_trigger_type::repeat,
            .hitbox_repeat_interval = t,
            .hitbox_event_tag = e,
            .hitbox_detect_target = hitbox_detect_target::decoration,
            .hitbox_deco_tag = b,
        }
            .to_string();
}
inline void addany(add_decoration a) { decorations += a.to_string(); }
inline void addt(std::string_view a, int x, int y, std::string_view s) {
    decorations +=
        add_text{
            .dec_text = s,
            .tag = a,
            .position_x = (float)x,
            .position_y = (float)y,
        }
            .to_string();
}
inline void sett(std::string_view a, std::string_view s, std::string_view e) {
    actions +=
        set_text{
            .dec_text = s,
            .tag = a,
            .event_tag = e,
        }
            .to_string();
}
inline void mov(std::string_view a, int x, int y, std::string_view e) {
    actions +=
        move_decorations{
            .duration = 0,
            .tag = a,
            .position_offset_x = x,
            .position_offset_y = y,
            .event_tag = e,
        }
            .to_string();
}
inline void movx(std::string_view a, int x, std::string_view e) {
    actions +=
        move_decorations{
            .duration = 0,
            .tag = a,
            .position_offset_x = x,
            .event_tag = e,
        }
            .to_string();
}
inline void movy(std::string_view a, int y, std::string_view e) {
    actions +=
        move_decorations{
            .duration = 0,
            .tag = a,
            .position_offset_y = y,
            .event_tag = e,
        }
            .to_string();
}
inline void movr(std::string_view a, int x, int y, std::string_view e) {
    actions +=
        move_decorations{
            .duration = 0,
            .tag = a,
            .relative_to = relative_to::last_position,
            .position_offset_x = x,
            .position_offset_y = y,
            .event_tag = e,
        }
            .to_string();
}
inline void movrx(std::string_view a, int x, std::string_view e) {
    actions +=
        move_decorations{
            .duration = 0,
            .tag = a,
            .relative_to = relative_to::last_position,
            .position_offset_x = x,
            .event_tag = e,
        }
            .to_string();
}
inline void movry(std::string_view a, int y, std::string_view e) {
    actions +=
        move_decorations{
            .duration = 0,
            .tag = a,
            .relative_to = relative_to::last_position,
            .position_offset_y = y,
            .event_tag = e,
        }
            .to_string();
}
inline void scal(std::string_view a, int w, int h, std::string_view e) {
    actions +=
        move_decorations{
            .duration = 0,
            .tag = a,
            .scale_x = w ? float(w * 150 - 50) : 0,
            .scale_y = h ? float(h * 150 - 50) : 0,
            .event_tag = e,
        }
            .to_string();
}
inline void scal1(std::string_view a, std::string_view e) { scal(a, 1, 1, e); }
inline void scal0(std::string_view a, std::string_view e) { scal(a, 0, 0, e); }
inline void scalw(std::string_view a, int w, std::string_view e) {
    actions +=
        move_decorations{
            .duration = 0,
            .tag = a,
            .scale_x = w ? float(w * 150 - 50) : 0,
            .event_tag = e,
        }
            .to_string();
}
inline void scalw1(std::string_view a, std::string_view e) { scalw(a, 1, e); }
inline void scalw0(std::string_view a, std::string_view e) { scalw(a, 0, e); }
inline void scalh(std::string_view a, int h, std::string_view e) {
    actions +=
        move_decorations{
            .duration = 0,
            .tag = a,
            .scale_y = h ? float(h * 150 - 50) : 0,
            .event_tag = e,
        }
            .to_string();
}
inline void scalh1(std::string_view a, std::string_view e) { scalh(a, 1, e); }
inline void scalh0(std::string_view a, std::string_view e) { scalh(a, 0, e); }
inline void bind(std::string_view k, std::string_view s, std::string_view e) {
    actions +=
        set_input_event{
            .target = k,
            .state = s,
            .target_event_tag = e,
        }
            .to_string();
}
inline void bind2(std::string_view k, std::string_view e, std::string_view f) {
    bind(k, state::down, e);
    bind(k, state::up, f);
}
inline int count;
inline std::string alloc() { return std::format("_{}", count++); }
inline std::string combine(std::string s, auto &&...args) { return ((s += ' ', s += args), ...); }
