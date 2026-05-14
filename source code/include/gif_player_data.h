#ifndef GIFPLAYERDATA_H
#define GIFPLAYERDATA_H

#include "godot_cpp/classes/image_texture.hpp"
#include "godot_cpp/classes/line_edit.hpp"
#include "godot_cpp/classes/option_button.hpp"
#include <vector>

namespace godot{
    class GifPlayerData : public Resource{
        GDCLASS(GifPlayerData,Resource)
        public:
            enum ImageCompressMode : uint_fast8_t {None = 0,S3TC = 1,ETC = 2,ETC2 = 3,BPTC = 4,ASTC_4X4 = 5,ASTC_8X8 = 6,Auto = 7};
            enum Mode : uint_fast8_t {Source = 0,Baker = 1};
            enum BakeMode : uint_fast8_t {Save = 0,GenerateOnStart = 1};
        protected:
	        static void _bind_methods();
            void read_end(const TypedArray<Image>& image_array);
            Mode get_bake_mode(TypedArray<Image>& image_array,std::vector<bool>& transparent_color_flag) const;
            
        public:

            BakeMode bake_mode = BakeMode::GenerateOnStart;
            ImageCompressMode bake_compress = ImageCompressMode::None;
            Mode mode = Mode::Source;

            Vector2i full_size = Vector2i(0,0);

            std::vector<bool> transparent_color_flag = {};
            PackedByteArray disposal = {};
            PackedInt32Array delta = {};
            TypedArray<ImageTexture> source_image = {};
            TypedArray<ImageTexture> image = {};
            PackedVector2Array position = {};
            TypedArray<Color> transparent_color = {};
            Color background_color = Color(1,1,1,1);

            void clear() noexcept;
            static void apply_compression(TypedArray<Image>& images,ImageCompressMode compress_mode) noexcept;
            void save_gif();
            void save_as_gif(const String full_path = "res://MyGif.gif");
            void blend_rgb_image(Ref<Image>& prime_img,const Ref<Image>& second_img,const Vector2i& position,const Color transparent_rgb_color);
            void _get_clipped_src_and_dest_rects(const Ref<Image>& prime_img,const Ref<Image> &second_image, const Rect2i &second_image_rect, const Point2i &p_dest, Rect2i &r_clipped_src_rect, Rect2i &r_clipped_dest_rect);
            Ref<ImageTexture> get_active_image(const int64_t image_index) const;
            void load_gif_from_path(const String &path,ImageCompressMode compress_mode = ImageCompressMode::None);
            void load_gif_from_buffer(PackedByteArray const buffer,ImageCompressMode compress_mode = ImageCompressMode::None);
            //void decode_lzw(const uint8_t* buffer,std::size_t byte_offset,std::mutex& mutex,Image& image,const std::size_t local_flag_byte,const std::size_t buffer_size,const Vector2i size);
            void bake_images();
            void load();
            void load_pressed(LineEdit* line_edit,OptionButton* option);
            void file_selected(const String path);
            GifPlayerData();
            void _validate_property(PropertyInfo &p_property) const;
            template <typename T>
            void remove_duplicates_from_end(T& container) {
                int64_t size = container.size();
                while (size > 1 && (container[size - 1] == container[size - 2])) {
                    size--;
                }
                container.resize(size);
            }

            int64_t get_frames_count() const;
            uint_fast8_t get_frame_disposal(const int64_t disposal_index) const;
            uint_fast32_t get_frame_delta(const int64_t delta_index) const;
            double get_frame_delta_float(const int64_t double_index) const;
            Ref<ImageTexture> get_frame_baked(const int64_t image_index) const;
            Ref<ImageTexture> get_frame_source(const int64_t source_index) const;
            Vector2 get_frame_position(const int64_t position_index) const;
            bool get_frame_transparent_color_flag(const int64_t transparent_color_flag_index) const;
            Color get_frame_transparent_color(const int64_t transparent_color_index) const;
            int64_t wrapi_valid_frame(int_fast32_t frame) const;

            void set_transparent_color(TypedArray<Color> new_value);
            void set_transparent_color_flag(TypedArray<bool> new_value);
            void set_bake_mode(const BakeMode new_value);
            void set_mode(const Mode new_value);
            void set_delta(PackedInt32Array new_value);
            void set_full_size(Vector2i new_value);
            void set_image(TypedArray<ImageTexture> new_value);
            void set_baked_image(TypedArray<ImageTexture> new_value);
            void set_position(PackedVector2Array new_value);
            void set_disposal(PackedByteArray new_value);
            void set_background_color(Color const new_value);
            void set_callback(const Callable& p_callback);
            void set_bake_compress(const ImageCompressMode new_value);
            
            TypedArray<Color> get_transparent_color() const;
            TypedArray<bool> get_transparent_color_flag() const;
            BakeMode get_export_bake_mode() const;
            Mode get_mode() const;
            PackedInt32Array get_delta() const;
            Vector2i get_full_size() const;
            TypedArray<ImageTexture> get_image() const;
            TypedArray<ImageTexture> get_baked_image() const;
            PackedVector2Array get_position() const;
            PackedByteArray get_disposal() const;
            Color get_background_color() const;
            Callable get_load_callback();
            Callable get_savegif_callback();
            Callable get_bake_images_callback();
            ImageCompressMode get_bake_compress() const;
    };  
}

VARIANT_ENUM_CAST(GifPlayerData::ImageCompressMode);
VARIANT_ENUM_CAST(GifPlayerData::Mode);
VARIANT_ENUM_CAST(GifPlayerData::BakeMode);

#endif