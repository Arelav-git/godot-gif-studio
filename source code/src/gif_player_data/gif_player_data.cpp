#include "gif_player_data.h"
#include "gif_thread_pool.h"

#include "godot_cpp/classes/editor_file_dialog.hpp"
#include "godot_cpp/classes/editor_interface.hpp"
#include "godot_cpp/classes/engine.hpp"
#include "godot_cpp/classes/time.hpp"

#include "godot_cpp/classes/button.hpp"
#include "godot_cpp/classes/window.hpp"
#include "godot_cpp/classes/v_box_container.hpp"

#include <algorithm>
#include <iostream>
#include <functional>

using namespace godot;

void GifPlayerData::_bind_methods() {
    BIND_ENUM_CONSTANT(None);
    BIND_ENUM_CONSTANT(S3TC);
    BIND_ENUM_CONSTANT(ETC);
    BIND_ENUM_CONSTANT(ETC2);
    BIND_ENUM_CONSTANT(BPTC);
    BIND_ENUM_CONSTANT(ASTC_4X4);
    BIND_ENUM_CONSTANT(ASTC_8X8);
    //BIND_ENUM_CONSTANT(Auto);
    BIND_ENUM_CONSTANT(Source);
    BIND_ENUM_CONSTANT(Baker);
    BIND_ENUM_CONSTANT(Save);
    BIND_ENUM_CONSTANT(GenerateOnStart);

    ClassDB::bind_method(D_METHOD("set_bake_mode", "new_mode"), &GifPlayerData::set_bake_mode);
    ClassDB::bind_method(D_METHOD("set_mode", "new_mode"), &GifPlayerData::set_mode);
    ClassDB::bind_method(D_METHOD("set_delta", "new_value"), &GifPlayerData::set_delta);
    ClassDB::bind_method(D_METHOD("set_image", "new_value"), &GifPlayerData::set_image);
    ClassDB::bind_method(D_METHOD("set_position", "new_value"), &GifPlayerData::set_position);
    ClassDB::bind_method(D_METHOD("set_disposal", "new_value"), &GifPlayerData::set_disposal);
    ClassDB::bind_method(D_METHOD("set_background_color", "new_value"), &GifPlayerData::set_background_color);
    ClassDB::bind_method(D_METHOD("set_full_size", "new_value"), &GifPlayerData::set_full_size);
    ClassDB::bind_method(D_METHOD("set_transparent_color", "new_value"), &GifPlayerData::set_transparent_color);
    ClassDB::bind_method(D_METHOD("set_transparent_color_flag", "new_value"), &GifPlayerData::set_transparent_color_flag);
    ClassDB::bind_method(D_METHOD("set_baked_image", "new_value"), &GifPlayerData::set_baked_image);
    ClassDB::bind_method(D_METHOD("set_bake_compress", "new_value"), &GifPlayerData::set_bake_compress);

    ClassDB::bind_method(D_METHOD("get_bake_mode"), &GifPlayerData::get_export_bake_mode);
    ClassDB::bind_method(D_METHOD("get_mode"), &GifPlayerData::get_mode);
    ClassDB::bind_method(D_METHOD("get_delta"), &GifPlayerData::get_delta);
    ClassDB::bind_method(D_METHOD("get_image"), &GifPlayerData::get_image);
    ClassDB::bind_method(D_METHOD("get_position"), &GifPlayerData::get_position);
    ClassDB::bind_method(D_METHOD("get_disposal"), &GifPlayerData::get_disposal);
    ClassDB::bind_method(D_METHOD("get_background_color"), &GifPlayerData::get_background_color);
    ClassDB::bind_method(D_METHOD("get_full_size"), &GifPlayerData::get_full_size);
    ClassDB::bind_method(D_METHOD("get_transparent_color"), &GifPlayerData::get_transparent_color);
    ClassDB::bind_method(D_METHOD("get_transparent_color_flag"), &GifPlayerData::get_transparent_color_flag);
    ClassDB::bind_method(D_METHOD("get_baked_image"), &GifPlayerData::get_baked_image);
    ClassDB::bind_method(D_METHOD("get_bake_compress"), &GifPlayerData::get_bake_compress);

    ClassDB::bind_method(D_METHOD("wrapi_valid_frame","frame"), &GifPlayerData::wrapi_valid_frame);
    ClassDB::bind_method(D_METHOD("get_frames_count"), &GifPlayerData::get_frames_count);
    ClassDB::bind_method(D_METHOD("get_frame_disposal","disposal_index"), &GifPlayerData::get_frame_disposal);
    ClassDB::bind_method(D_METHOD("get_active_image","frame_index"), &GifPlayerData::get_active_image);
    ClassDB::bind_method(D_METHOD("get_frame_delta","delta_index"), &GifPlayerData::get_frame_delta);
    ClassDB::bind_method(D_METHOD("get_frame_delta_float","delta_index"), &GifPlayerData::get_frame_delta_float);
    ClassDB::bind_method(D_METHOD("get_frame_baked","image_index"), &GifPlayerData::get_frame_baked);
    ClassDB::bind_method(D_METHOD("get_frame_source","source_index"), &GifPlayerData::get_frame_source);
    ClassDB::bind_method(D_METHOD("get_frame_position","position_index"), &GifPlayerData::get_frame_position);
    ClassDB::bind_method(D_METHOD("get_frame_transparent_color","position_index"), &GifPlayerData::get_frame_transparent_color);
    ClassDB::bind_method(D_METHOD("get_frame_transparent_color_flag","position_index"), &GifPlayerData::get_frame_transparent_color_flag);

    ClassDB::bind_method(D_METHOD("load_gif_from_path", "path","compress_mode"), &GifPlayerData::load_gif_from_path,DEFVAL(ImageCompressMode::None));
    ClassDB::bind_method(D_METHOD("load_gif_from_buffer", "buffer","compress_mode"), &GifPlayerData::load_gif_from_buffer,DEFVAL(ImageCompressMode::None));
    ClassDB::bind_method(D_METHOD("bake_images"), &GifPlayerData::bake_images);
    ClassDB::bind_method(D_METHOD("save_as_gif", "path"), &GifPlayerData::save_as_gif,DEFVAL("res://MyGif.gif"));

    ClassDB::bind_method(D_METHOD("set_callback", "callback"), &GifPlayerData::set_callback);
    ClassDB::bind_method(D_METHOD("get_load_callback"), &GifPlayerData::get_load_callback);
    ClassDB::bind_method(D_METHOD("get_savegif_callback"), &GifPlayerData::get_savegif_callback);
    ClassDB::bind_method(D_METHOD("get_bake_images_callback"), &GifPlayerData::get_bake_images_callback);
    
    ADD_PROPERTY(PropertyInfo(Variant::CALLABLE, " load_button ",PROPERTY_HINT_TOOL_BUTTON," Load "), "set_callback", "get_load_callback");
    ADD_PROPERTY(PropertyInfo(Variant::CALLABLE, " save_button ",PROPERTY_HINT_TOOL_BUTTON," Save as .gif "), "set_callback", "get_savegif_callback");
    ADD_PROPERTY(PropertyInfo(Variant::CALLABLE, " rebake_button ",PROPERTY_HINT_TOOL_BUTTON," Rebake ",PROPERTY_USAGE_NO_EDITOR), "set_callback", "get_bake_images_callback");
    ADD_PROPERTY(PropertyInfo(Variant::PACKED_INT32_ARRAY, "delta"), "set_delta", "get_delta");
    ADD_PROPERTY(PropertyInfo(Variant::INT, "mode",PROPERTY_HINT_ENUM,"Source,Baker"), "set_mode", "get_mode");
    ADD_PROPERTY(PropertyInfo(Variant::INT, "bake_compress",PROPERTY_HINT_ENUM,"None,S3TC,ETC,ETC2,BPTC,ASTC_4X4,ASTC_8X8",PROPERTY_USAGE_NO_EDITOR), "set_bake_compress", "get_bake_compress");
    ADD_PROPERTY(PropertyInfo(Variant::INT, "bake_mode",PROPERTY_HINT_ENUM,"Save,GenerateOnStart",PROPERTY_USAGE_NO_EDITOR), "set_bake_mode", "get_bake_mode");
    ADD_PROPERTY(PropertyInfo(Variant::VECTOR2I, "full_size",PROPERTY_HINT_NONE,"",PROPERTY_USAGE_NO_EDITOR), "set_full_size", "get_full_size");
    ADD_PROPERTY(PropertyInfo(Variant::COLOR, "background_color",PROPERTY_HINT_COLOR_NO_ALPHA,"",PROPERTY_USAGE_NO_EDITOR), "set_background_color", "get_background_color");
    ADD_PROPERTY(PropertyInfo(Variant::PACKED_VECTOR2_ARRAY, "position",PROPERTY_HINT_NONE,""), "set_position", "get_position");
    ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "transparent_color",PROPERTY_HINT_TYPE_STRING ,String::num(Variant::COLOR) + "/" + String::num(PROPERTY_HINT_COLOR_NO_ALPHA) + ":Color",PROPERTY_USAGE_NO_EDITOR), "set_transparent_color", "get_transparent_color"); 
    ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "transparent_color_flag",PROPERTY_HINT_FLAGS,"",PROPERTY_USAGE_NO_EDITOR), "set_transparent_color_flag", "get_transparent_color_flag");
    
    ADD_PROPERTY(PropertyInfo(Variant::PACKED_BYTE_ARRAY, "disposal",PROPERTY_HINT_NONE,"",PROPERTY_USAGE_NO_EDITOR), "set_disposal", "get_disposal");
    ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "baked_image", PROPERTY_HINT_ARRAY_TYPE, "ImageTexture",PROPERTY_USAGE_NONE), "set_baked_image", "get_baked_image");
    ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "source_image", PROPERTY_HINT_ARRAY_TYPE, "ImageTexture"), "set_image", "get_image");

    ADD_SIGNAL(MethodInfo("source_image_changed"));
    ADD_SIGNAL(MethodInfo("rebaked"));
}

void GifPlayerData::apply_compression(TypedArray<Image>& images,ImageCompressMode compress_mode) noexcept {

    //#ifdef DEBUG_ENABLED
    uint64_t time1 = Time::get_singleton()->get_ticks_msec();
    //#endif

    if (images.is_empty() || compress_mode == ImageCompressMode::None || compress_mode == ImageCompressMode::Auto) { return; }

    Image::CompressMode mode = Image::COMPRESS_S3TC;
    Image::ASTCFormat astc_format = Image::ASTC_FORMAT_4x4;

    switch (compress_mode) {
        case S3TC:     mode = Image::COMPRESS_S3TC; break;
        case ETC:      mode = Image::COMPRESS_ETC;  break;
        case ETC2:     mode = Image::COMPRESS_ETC2; break;
        case BPTC:     mode = Image::COMPRESS_BPTC; break;
        case ASTC_4X4: mode = Image::COMPRESS_ASTC; astc_format = Image::ASTC_FORMAT_4x4; break;
        case ASTC_8X8: mode = Image::COMPRESS_ASTC; astc_format = Image::ASTC_FORMAT_8x8; break;
        default : return;
    }

    const size_t image_count = images.size();
    GifThreadPool* thread_pool = GifThreadPool::get_singleton();
    for (size_t i = 0; i < image_count; i++) {
        Ref<Image> image = images[i];
        if (image.is_valid()) { 
            thread_pool->add_task([image, mode, astc_format]() {
                image->compress(mode, Image::COMPRESS_SOURCE_GENERIC, astc_format);
            });
        }
    }
    thread_pool->wait_all_tasks();
    //#ifdef DEBUG_ENABLED
    uint64_t time2 = Time::get_singleton()->get_ticks_msec();
    std::cout << "frames compressed in: " << time2 - time1 << " ms"<< std::endl;
    //#endif
};

void GifPlayerData::_validate_property(PropertyInfo &p_property) const {
    if (mode == Source) {return;}
    if (p_property.name == StringName("disposal") ||
        p_property.name == StringName("transparent_color") ||
        p_property.name == StringName("transparent_color_flag") ||
        p_property.name == StringName("background_color") ||
        p_property.name == StringName("full_size") ||
        p_property.name == StringName("bake_compress") ||
        p_property.name == StringName(" rebake_button ") ||
        p_property.name == StringName("bake_mode")) {

            p_property.usage = PROPERTY_USAGE_DEFAULT;
        }
    else if (p_property.name == StringName("baked_image")) {
        p_property.usage = (bake_mode == GenerateOnStart) ? PROPERTY_USAGE_EDITOR : PROPERTY_USAGE_DEFAULT;
    }
}

#pragma region setget

void GifPlayerData::set_bake_mode(const BakeMode new_value) {
    if (bake_mode != new_value) {
        bake_mode = new_value;
        notify_property_list_changed();
    }
    emit_changed();
}
void GifPlayerData::set_mode(const Mode new_value) {
    if (mode != new_value) {
        mode = new_value;
        emit_changed();
        notify_property_list_changed();
    }
}

void GifPlayerData::set_delta(PackedInt32Array new_value) {
    delta = new_value;
}

void GifPlayerData::set_transparent_color_flag(TypedArray<bool> new_value) {
    transparent_color_flag.clear();
    for (const auto &f : new_value) { 
        transparent_color_flag.push_back(f);
    }
}
void GifPlayerData::set_image(TypedArray<ImageTexture> new_value) {
    source_image = new_value;
    if (mode == Baker && bake_mode == GenerateOnStart && image.size() == 0) {bake_images();} 
    emit_signal("source_image_changed");
}
void GifPlayerData::set_full_size(Vector2i new_value){
    new_value.x = std::max(new_value.x,0);
    new_value.y = std::max(new_value.y,0);
    full_size = new_value;
}

void GifPlayerData::set_callback(const Callable& p_callback) {}
void GifPlayerData::set_baked_image(TypedArray<ImageTexture> new_value) {image = new_value;}
void GifPlayerData::set_transparent_color(TypedArray<Color> new_value) {transparent_color = new_value;}
void GifPlayerData::set_position(PackedVector2Array new_value) {position = new_value;}
void GifPlayerData::set_disposal(PackedByteArray new_value) {disposal = new_value;}
void GifPlayerData::set_background_color(Color const new_value) {background_color = new_value;}
void GifPlayerData::set_bake_compress(ImageCompressMode new_value) {bake_compress = new_value;}

Ref<ImageTexture> GifPlayerData::get_active_image(const int64_t image_index) const {
    const TypedArray<ImageTexture>& _array = (mode == Baker) ? image : source_image;
    const int64_t size = _array.size();
    if (size == 0) {
        return nullptr;
    }
    return _array[std::clamp(image_index,int64_t(0),size - 1)];
}
TypedArray<bool> GifPlayerData::get_transparent_color_flag() const {
    TypedArray<bool> ret;
    for (bool f : transparent_color_flag) { 
        ret.push_back(f); 
    }
    return ret;
}
int64_t GifPlayerData::get_frames_count() const {
    const TypedArray<ImageTexture>& amper_array = (mode == Source) ? source_image : image;
    return amper_array.size();
}
Callable GifPlayerData::get_load_callback() {return callable_mp(this,&GifPlayerData::load);}
Callable GifPlayerData::get_savegif_callback() {return callable_mp(this,&GifPlayerData::save_gif);}
Callable GifPlayerData::get_bake_images_callback() {return callable_mp(this,&GifPlayerData::bake_images);}
TypedArray<Color> GifPlayerData::get_transparent_color() const {return transparent_color;}
GifPlayerData::BakeMode GifPlayerData::get_export_bake_mode() const {return bake_mode;}
GifPlayerData::Mode GifPlayerData::get_mode() const {return mode;}
PackedInt32Array GifPlayerData::get_delta() const {return delta;}
Vector2i GifPlayerData::get_full_size() const {return full_size;}
TypedArray<ImageTexture> GifPlayerData::get_baked_image() const {return image;}
TypedArray<ImageTexture> GifPlayerData::get_image() const {return source_image;}
PackedVector2Array GifPlayerData::get_position() const {return position;}
PackedByteArray GifPlayerData::get_disposal() const {return disposal;}
Color GifPlayerData::get_background_color() const {return background_color;}
GifPlayerData::ImageCompressMode GifPlayerData::get_bake_compress() const {return bake_compress;}

#pragma endregion setget
#pragma region buttons_stuff

void GifPlayerData::save_gif() {
    if (!Engine::get_singleton()->is_editor_hint()) { return; }
    EditorFileDialog *dialog = memnew(EditorFileDialog);
    dialog->set_access(EditorFileDialog::ACCESS_FILESYSTEM);
    dialog->set_filters(PackedStringArray({"*.gif"}));
    dialog->set_file_mode(EditorFileDialog::FILE_MODE_SAVE_FILE);
    dialog->connect("file_selected",callable_mp(this,&GifPlayerData::save_as_gif));
    EditorInterface::get_singleton()->get_base_control()->add_child(dialog);
    dialog->popup_centered_ratio(0.5f);
    dialog->connect("visibility_changed", Callable(dialog,"queue_free"));
}

void GifPlayerData::load(){
    if (!Engine::get_singleton()->is_editor_hint()) { return; }
    EditorFileDialog *dialog = memnew(EditorFileDialog);
    dialog->set_access(EditorFileDialog::ACCESS_FILESYSTEM);
    dialog->set_filters(PackedStringArray({"*.gif"}));
    dialog->set_file_mode(EditorFileDialog::FILE_MODE_OPEN_FILE);
    dialog->connect("file_selected",callable_mp(this,&GifPlayerData::file_selected));
    EditorInterface::get_singleton()->get_base_control()->add_child(dialog);
    dialog->popup_centered_ratio(0.5f);
    dialog->connect("visibility_changed", Callable(dialog,"queue_free"));
}

void GifPlayerData::file_selected(const String path) {
    if (!Engine::get_singleton()->is_editor_hint()) { return; }
    Window* window = memnew(Window);
    window->set_wrap_controls(true);
    EditorInterface::get_singleton()->get_base_control()->add_child(window);
    window->popup_centered(Vector2i(700,500));
    Button* button = memnew(Button);
    button->set_text("Load");
    button->add_theme_font_size_override("font_size", 24);
    VBoxContainer* vbox = memnew(VBoxContainer);
    vbox->set_anchors_preset(Control::PRESET_HCENTER_WIDE);
    window->add_child(vbox);
    LineEdit* line_edit  = memnew(LineEdit);
    line_edit->set_horizontal_alignment(HORIZONTAL_ALIGNMENT_CENTER);
    line_edit->set_text(path);
    line_edit->add_theme_font_size_override("font_size", 24);
    vbox->add_child(line_edit);
    OptionButton* option = memnew(OptionButton);
    option->set_text_alignment(HORIZONTAL_ALIGNMENT_CENTER);
    option->add_item("Compress mode: None");
    option->add_item("Compress mode: S3TC");
    option->add_item("Compress mode: ETC");
    option->add_item("Compress mode: ETC2");
    option->add_item("Compress mode: BPTC");
    option->add_item("Compress mode: ASTC_4X4");
    option->add_item("Compress mode: ASTC_8X8");
    option->select(0);
    option->add_theme_font_size_override("font_size", 24);
    vbox->add_child(option);
    vbox->add_child(button);
    window->set_min_size(line_edit->get_combined_minimum_size());
    window->connect("close_requested",Callable(window,"queue_free"));
    button->connect("pressed",callable_mp(this,&GifPlayerData::load_pressed).bind(line_edit,option));
    button->connect("pressed",Callable(window,"queue_free"));
}

void GifPlayerData::load_pressed(LineEdit* line_edit,OptionButton* option) {
    ERR_FAIL_COND_MSG(!line_edit || !option,"line_edit or option is null");
    ImageCompressMode compress_mode = ImageCompressMode::None;
    switch (option->get_selected()) {
        case 0: compress_mode = ImageCompressMode::None; break;
        case 1: compress_mode = ImageCompressMode::S3TC; break;
        case 2: compress_mode = ImageCompressMode::ETC; break;
        case 3: compress_mode = ImageCompressMode::ETC2; break;
        case 4: compress_mode = ImageCompressMode::BPTC; break;
        case 5: compress_mode = ImageCompressMode::ASTC_4X4; break;
        case 6: compress_mode = ImageCompressMode::ASTC_8X8; break;
    }
    load_gif_from_path(line_edit->get_text(),compress_mode);
}

#pragma endregion buttons_stuff

GifPlayerData::GifPlayerData(){
    
}

#pragma region get_frame_stuff

int64_t GifPlayerData::wrapi_valid_frame(int_fast32_t frame) const {
    const int64_t size = MAX(mode == Source ? source_image.size() - 1 : image.size() - 1,1);
    return UtilityFunctions::wrapi(frame,0, size);
}

Color GifPlayerData::get_frame_transparent_color(const int64_t transparent_color_index) const {
    const int64_t size = transparent_color.size();
    if (size == 0) {return Color(0.0,0.0,0.0,0.0);}
    return transparent_color[std::clamp(transparent_color_index,int64_t(0),int64_t(size - 1))];
}

bool GifPlayerData::get_frame_transparent_color_flag(const int64_t transparent_color_flag_index) const {
    const int64_t size = transparent_color_flag.size();
    if (size == 0) {return false;}
    return transparent_color_flag[std::clamp(transparent_color_flag_index,int64_t(0),int64_t(size - 1))];
}

uint_fast8_t GifPlayerData::get_frame_disposal(const int64_t disposal_index) const {
    const int64_t size = disposal.size();
    if (size == 0) {return 0;}
    return disposal[std::clamp(disposal_index,int64_t(0),size - 1)];
}

double GifPlayerData::get_frame_delta_float(const int64_t delta_index) const {
    const int64_t size = delta.size();
    if (size == 0) {return 0.01;}
    const double value = static_cast<double>(delta[std::clamp(delta_index,int64_t(0),size - 1)]) / 100.0;
    return value < 0.01 ? 0.01 : value;
}

uint_fast32_t GifPlayerData::get_frame_delta(const int64_t delta_index) const {
    const int64_t size = delta.size();
    if (size == 0) {return 10;}
    const uint_fast32_t value = delta[std::clamp(delta_index,int64_t(0),size- 1)];
    return value == 0 ? 10 : value;
}

Ref<ImageTexture> GifPlayerData::get_frame_baked(const int64_t image_index) const {
    const int64_t size = image.size();
    if (size == 0) {return nullptr;}
    return image[std::clamp(image_index,int64_t(0),size - 1)];
}

Ref<ImageTexture> GifPlayerData::get_frame_source(const int64_t image_index) const {
    const int64_t size = source_image.size();
    if (size == 0) {return nullptr;}
    return source_image[std::clamp(image_index,int64_t(0),size - 1)];
}

Vector2 GifPlayerData::get_frame_position(const int64_t position_index) const {
    const int64_t size = position.size();
    if (size == 0) {return Vector2(0,0);}
    return position[std::clamp(position_index,int64_t(0),size - 1)];
}

#pragma endregion get_frame_stuff
