#include "gif_player/2d.h"

using namespace godot;

void GifPlayer2D::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_play", "play"), &GifPlayer2D::set_play);
    ClassDB::bind_method(D_METHOD("set_centered", "centered"), &GifPlayer2D::set_centered);
    ClassDB::bind_method(D_METHOD("set_speed_scale", "speed_scale"), &GifPlayer2D::set_speed_scale);
    ClassDB::bind_method(D_METHOD("set_offset", "offset"), &GifPlayer2D::set_offset);
    ClassDB::bind_method(D_METHOD("set_frame", "frame"), &GifPlayer2D::set_frame);
    ClassDB::bind_method(D_METHOD("set_gif_player_data", "gif_player_data"), &GifPlayer2D::set_gif_player_data);

    ClassDB::bind_method(D_METHOD("get_play"), &GifPlayer2D::get_play);
    ClassDB::bind_method(D_METHOD("get_centered"), &GifPlayer2D::get_centered);
    ClassDB::bind_method(D_METHOD("get_speed_scale"), &GifPlayer2D::get_speed_scale);
    ClassDB::bind_method(D_METHOD("get_offset"), &GifPlayer2D::get_offset);
    ClassDB::bind_method(D_METHOD("get_frame"), &GifPlayer2D::get_frame);
    ClassDB::bind_method(D_METHOD("get_gif_player_data"), &GifPlayer2D::get_gif_player_data);

    ADD_PROPERTY(PropertyInfo(Variant::BOOL, "play"), "set_play", "get_play");
    ADD_PROPERTY(PropertyInfo(Variant::INT, "frame"), "set_frame", "get_frame");
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "speed_scale"), "set_speed_scale", "get_speed_scale");
    ADD_PROPERTY(PropertyInfo(Variant::BOOL, "centered"), "set_centered", "get_centered");
    ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "offset"), "set_offset", "get_offset");
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "gif_player_data", PROPERTY_HINT_RESOURCE_TYPE, "GifPlayerData"), "set_gif_player_data", "get_gif_player_data");

    ADD_SIGNAL(MethodInfo("frame_changed"));
    
}

GifPlayer2D::GifPlayer2D() {
    centered = true;
    play = false;
    compress_mode = GifPlayerData::ImageCompressMode::None;
    frame = 0;
    time = 0;
    speed_scale = 1.0f;
    offset = Vector2(0,0);
}

void GifPlayer2D::_notification(const int p_what) noexcept {
    switch (p_what) {
        case NOTIFICATION_PROCESS :
            if (!play || speed_scale == 0.0f || gif_player_data.is_null()) [[unlikely]] { break; } 
            gif_process();
            break;
        case NOTIFICATION_DRAW :
            gif_draw();
            break;
    }
}

void GifPlayer2D::_process(double delta) noexcept { }

void GifPlayer2D::gif_draw() noexcept {
    if (gif_player_data.is_null()) { return;} 
    Ref<ImageTexture> image = gif_player_data->get_active_image(frame);
    if (image.is_null()) { return;}
    Vector2 _pos =  offset ;
    if (centered) { _pos += Vector2(gif_player_data->full_size) * -0.5; }
    if (gif_player_data->mode == GifPlayerData::Mode::Source) { _pos += gif_player_data->get_frame_position(frame); }
    draw_texture(image,_pos);
}

void GifPlayer2D::gif_process() noexcept {
    time += get_process_delta_time() * abs(speed_scale);
    double frame_delta = gif_player_data->get_frame_delta_float(frame);
    if (time < frame_delta) { return;}
    int_fast32_t local_frame = frame;
    const int_fast8_t add_to_frame = (speed_scale > 0.0f) ? 1 : -1;
    while (time > frame_delta) [[likely]] {
        time -= frame_delta ;
        local_frame += add_to_frame;
        local_frame = gif_player_data->wrapi_valid_frame(local_frame);
        frame_delta = gif_player_data->get_frame_delta_float(local_frame);
    }
    if (frame != local_frame) {
        set_frame(local_frame);
    }
}

void GifPlayer2D::set_gif_player_data( Ref<GifPlayerData> const p_value) {
    if (gif_player_data.is_valid()) {
        gif_player_data->disconnect("changed",Callable(this,"queue_redraw"));
    }
    gif_player_data = p_value;
    if (gif_player_data.is_valid()) {
        gif_player_data->connect("changed",Callable(this,"queue_redraw"));
    }
    queue_redraw();
}

void GifPlayer2D::set_offset(const Vector2 p_value) {
    offset = p_value;
    queue_redraw(); 
}

void GifPlayer2D::set_centered(const bool p_value) {
    centered = p_value;
    queue_redraw(); 
}

void GifPlayer2D::set_frame(int_fast32_t p_value) {
    if (gif_player_data.is_valid()) {
        const int_fast32_t last_array_index = gif_player_data->get_frames_count();
        if (last_array_index == 0) { p_value = 0;}
        else {
            while (p_value >= last_array_index) { p_value -= last_array_index; }
            while (p_value < 0) { p_value += last_array_index; }
        }
    }
    const int_fast32_t old_frame = frame;
    frame = p_value;
    queue_redraw(); 
    if (old_frame != p_value) {emit_signal("frame_changed");}
}

void GifPlayer2D::set_speed_scale(const double p_value) {speed_scale = p_value;} 
void GifPlayer2D::set_play(const bool p_value) {play = p_value;}

bool GifPlayer2D::get_play() const {return play;}
int_fast32_t GifPlayer2D::get_frame() const {return frame;}
bool GifPlayer2D::get_centered() const {return centered;}
double GifPlayer2D::get_speed_scale() const {return double(speed_scale);}
Vector2 GifPlayer2D::get_offset() const {return offset;}
Ref<GifPlayerData> GifPlayer2D::get_gif_player_data() const {return gif_player_data;}
