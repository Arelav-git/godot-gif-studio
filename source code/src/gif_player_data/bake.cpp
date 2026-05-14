#include "gif_player_data.h"
#include "global"
#include "godot_cpp/classes/time.hpp"

#include <iostream>
#include <algorithm>

using namespace godot;

static void get_blend_hint(Vector2i& start_hint,Vector2i& end_hint,const Vector2i full_size) {
    const int x_end = start_hint.x + end_hint.x;
    const int y_end = start_hint.y + end_hint.y;
    if (x_end > full_size.x) { end_hint.x -= x_end - full_size.x; }
    if (y_end > full_size.y) { end_hint.y -= y_end - full_size.y; }
    end_hint.x = std::max(0,end_hint.x);
    end_hint.y = std::max(0,end_hint.y);
    start_hint.x = std::max(0,start_hint.x);
    start_hint.y = std::max(0,start_hint.y);
}

void GifPlayerData::bake_images() {
    if (full_size == Vector2i(0,0)) {
        print_error("full_size == Vector2i(0,0)");
        return;
    }
    uint64_t time1 = Time::get_singleton()->get_ticks_msec(); //time
    const std::size_t img_size = source_image.size();
    if (img_size == 0 || mode != Mode::Baker ) { return; }
    image.resize(img_size);
    PackedByteArray last_data = {};
    last_data.resize(full_size.x * full_size.y * 4);
    uint8_t* last_data_ptrw = last_data.ptrw();
    PackedByteArray reserve_data = {};
    uint8_t* reserve_data_ptrw = reserve_data.ptrw();
    const Color _tc = get_frame_transparent_color(0);
    const bool is_background_transparent = (_tc.r == background_color.r && _tc.g == background_color.g && _tc.b == background_color.b);
    TypedArray<Image> _images = {};
    _images.resize(img_size);

    for (std::size_t i = 0; i < img_size; i++) {
        Ref<ImageTexture> _source = source_image[i];
        if (_source.is_null()) { continue; }
        Vector2i size = _source->get_size();
        Vector2i pos = get_frame_position(i);
        Image::Format format = _source->get_format();
        Ref<Image> src_img = _source->get_image();
        
        
        if (src_img.is_null()) { continue; }
        if (src_img->is_compressed()) {
            print_error(" image is compressed,decompressing ");
            src_img->decompress();
            format = src_img->get_format();
        }
        if (format != Image::FORMAT_RGBA8) { 
            print_error(" image format is ",format,"not rgba8,converting to rgba8 ");
            src_img->convert(Image::FORMAT_RGBA8); 
        }

        const Vector2i _size = size;
        const Vector2i _pos = pos;
        PackedByteArray data = src_img->get_data();
        get_blend_hint(pos,size,full_size);
        const uint8_t* data_ptr = data.ptr();

        const uint_fast8_t frame_disposal = get_frame_disposal(i);
        if (frame_disposal == 3) {
            reserve_data_ptrw = reserve_data.ptrw();
            std::memcpy(reserve_data_ptrw, last_data_ptrw, last_data.size());
        }
        uint8_t*& current_ptrw = frame_disposal == 3 ? reserve_data_ptrw : last_data_ptrw;
        
        const bool transparent_flag = get_frame_transparent_color_flag(i);
        const uint_fast32_t start_x = pos.x - _pos.x;
        const uint_fast32_t start_y = pos.y - _pos.y;
        if (transparent_flag) {
            const Color color = get_frame_transparent_color(i);
            const uint8_t r_bg = static_cast<uint8_t>(color.r * 255.0f);
            const uint8_t g_bg = static_cast<uint8_t>(color.g * 255.0f);
            const uint8_t b_bg = static_cast<uint8_t>(color.b * 255.0f);
            for (uint_fast32_t y = start_y; y < size.y; y++) {
                uint8_t* out_ptr = current_ptrw + (full_size.x * (pos.y + y - start_y ) + pos.x) * 4;
                uint_fast32_t x = start_x;
                for (; x < size.x; x++) {
                    const int step = (y * _size.x + x) * 4;
                    if (data_ptr[step + 3] == 0) { 
                        out_ptr += 4; 
                        continue; 
                    }
                    const uint8_t r = data_ptr[step];
                    const uint8_t g = data_ptr[step + 1];
                    const uint8_t b = data_ptr[step + 2];
                    if (r != r_bg || g != g_bg || b != b_bg) {
                        out_ptr[0] = r;
                        out_ptr[1] = g;
                        out_ptr[2] = b;
                        out_ptr[3] = 255;
                    }
                    out_ptr += 4;
                }
            }
        }
        else {
            for (uint_fast32_t y = start_y; y < size.y; y++) {
                uint8_t* out_ptr = current_ptrw + (full_size.x * (pos.y + y - start_y ) + pos.x) * 4;
                uint_fast32_t x = start_x;
                for (; x < size.x; x++) {
                    const int step = (y * _size.x + x) * 4;
                    if (data_ptr[step + 3] == 0) { 
                        out_ptr += 4; 
                        continue; 
                    }
                    out_ptr[0] = data_ptr[step];
                    out_ptr[1] = data_ptr[step + 1];
                    out_ptr[2] = data_ptr[step + 2];
                    out_ptr[3] = 255;
                    out_ptr += 4;
                }
            }
        }
        Ref<Image> new_img = Image::create_empty(2,2,false,Image::FORMAT_RGBA8);
        PackedByteArray& target_array = frame_disposal == 3 ? reserve_data : last_data;
        new_img->set_data(full_size.x,full_size.y,false,Image::FORMAT_RGBA8,target_array) ;
        _images[i] = new_img;
        if (bake_compress == ImageCompressMode::None || bake_compress == ImageCompressMode::Auto) { 
            
        }
        else {
            Image::CompressMode mode = Image::COMPRESS_S3TC;
            Image::ASTCFormat astc_format = Image::ASTC_FORMAT_4x4;
            switch (bake_compress) {
                case S3TC:     mode = Image::COMPRESS_S3TC; break;
                case ETC:      mode = Image::COMPRESS_ETC;  break;
                case ETC2:     mode = Image::COMPRESS_ETC2; break;
                case BPTC:     mode = Image::COMPRESS_BPTC; break;
                case ASTC_4X4: mode = Image::COMPRESS_ASTC; astc_format = Image::ASTC_FORMAT_4x4; break;
                case ASTC_8X8: mode = Image::COMPRESS_ASTC; astc_format = Image::ASTC_FORMAT_8x8; break;
                default : return;
            }
            new_img->compress(mode, Image::COMPRESS_SOURCE_GENERIC, astc_format);
        }
        //if (bake_compress == ImageCompressMode::S3TC ) { //|| bake_compress == ImageCompressMode::Auto) { 
        //    new_img->compress(Image::COMPRESS_S3TC);
        //}
        image[i] = ImageTexture::create_from_image(new_img);
        if (frame_disposal == 2) { 
            if (background_color.a == 0 || get_frame_transparent_color(i) == background_color || is_background_transparent ) {
                std::memset(last_data_ptrw, 0, full_size.x * full_size.y * 4);
                continue;
            }
            const uint32_t whrite_color = 
            static_cast<uint32_t>(background_color.r * 255.0f) << 0 | 
            static_cast<uint32_t>(background_color.g * 255.0f) << 8 | 
            static_cast<uint32_t>(background_color.b * 255.0f) << 16 |
            static_cast<uint32_t>(background_color.a * 255.0f) << 24;
            const size_t pixels = last_data.size() / 4;
            #ifdef IS_X86
            uint32_t* data_ptr = reinterpret_cast<uint32_t*>(last_data_ptrw);
            std::fill(data_ptr, data_ptr + (last_data.size() / 4), whrite_color);
            #else
            uint32_t* data_ptr = reinterpret_cast<uint32_t*>(last_data_ptrw);
            std::fill(data_ptr, data_ptr + (last_data.size() / 4), whrite_color);
            //uint8_t* out_ptr = static_cast<uint8_t*>(last_data_ptrw);
            //const size_t num_pixels = last_data.size() / 4;
            //for (size_t i = 0; i < num_pixels; ++i) {
            //    std::memcpy(out_ptr + (i * 4), color_bytes, 4);
            //}
            #endif
        } //bg
    }

    uint64_t time2 = Time::get_singleton()->get_ticks_msec(); //time
    std::cout << "frames baked in: " << time2 - time1 << " ms"<< std::endl;
    
    //apply_compression(_images, bake_compress);
    //for (size_t i = 0; i < img_size; i++) {
    //    Ref<Image> img = _images[i];
    //    if (img.is_valid()) { image[i] = ImageTexture::create_from_image(img); }
    //}

    emit_signal("changed");
    emit_signal("rebaked");
    notify_property_list_changed();
}

GifPlayerData::Mode GifPlayerData::get_bake_mode(TypedArray<Image>& image_array,std::vector<bool>& transparent_color_flag) const {
    bool needs_baker = std::any_of(transparent_color_flag.begin(), transparent_color_flag.end(), [](bool f) { return f; }) ||
            std::any_of(position.begin(), position.end(), [](const Vector2& p) { return p != Vector2(0, 0); });
    if (needs_baker) { return Mode::Baker; }
    else {
        for (const Ref<Image> &img : image_array) {
            if (img.is_valid() && img->get_size() != full_size) {
                return Mode::Baker;
            }
        }
    return Mode::Source;
    }
}

