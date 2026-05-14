#include "gif_player_data.h"
#include "global"

#include "godot_cpp/classes/file_access.hpp"
#include "godot_cpp/classes/thread.hpp"
#include "godot_cpp/classes/time.hpp"

#include <vector>
#include <algorithm>
#include <bit>
#include <map>
#include <iostream>

using namespace godot;
using namespace std;

struct rgb_color {
    uint8_t r,g,b = 0;
    std::size_t count = 1;
    bool operator==(const rgb_color& other) const {
        return r == other.r && g == other.g && b == other.b;
    }
    void merge(const rgb_color& other) {
        r = (size_t(r) * count + size_t(other.r) * other.count) / (count + other.count);
        g = (size_t(g) * count + size_t(other.g) * other.count) / (count + other.count);
        b = (size_t(b) * count + size_t(other.b) * other.count) / (count + other.count);
        count += other.count;
    }
};

struct reassigned_color {
    rgb_color target_color ;
    std::vector<rgb_color> source_colors = {};

    reassigned_color() {};
    reassigned_color(const rgb_color col) {
        target_color = col;
        source_colors.push_back(col);
    }
    bool operator==(const reassigned_color& other) const {
        return (source_colors == other.source_colors && target_color == other.target_color);
    }
    void merge(const reassigned_color& other) {
        target_color.merge(other.target_color);
        source_colors.insert(source_colors.end(), other.source_colors.begin(), other.source_colors.end());
    }
};

static uint8_t find_color_index(const rgb_color& color, const std::vector<reassigned_color>& reassigned_colors) {
    uint32_t min_dist = 0xFFFFFFFF;
    uint8_t best_idx = 0;
    const uint_fast8_t size = MIN(255,reassigned_colors.size());
    for (uint_fast8_t i = 0; i < size; i++) {
        const auto& p = reassigned_colors[i].target_color;

        uint32_t dr = (int)color.r - (int)p.r;
        uint32_t dg = (int)color.g - (int)p.g;
        uint32_t db = (int)color.b - (int)p.b;
        uint32_t dist = dr*dr + dg*dg + db*db;
        
        if (dist < min_dist) {
            min_dist = dist;
            best_idx = static_cast<uint8_t>(i);
            if (dist == 0) { break; }
        }
    }
    return best_idx;
}

static PackedByteArray write_bytes(PackedByteArray& pre_buffer, PackedByteArray& buffer) {
    const uint8_t* pre_ptr = pre_buffer.ptr();
    std::size_t pre_buffer_size = pre_buffer.size();
    std::size_t buffer_size = buffer.size();
    std::size_t byte_offset = 0;
    while (byte_offset < pre_buffer_size) {
        const uint8_t sub_block_size =  MIN(255, pre_buffer_size - byte_offset);
        buffer.push_back(sub_block_size);
        buffer_size += sub_block_size + 1;
        buffer.resize(buffer_size);
        memcpy(buffer.ptrw() + buffer_size - sub_block_size, pre_ptr, sub_block_size);
        pre_ptr += sub_block_size;
        byte_offset += sub_block_size;
    }
    buffer.push_back(0);
    return buffer;
}

struct LzwContext {
    const uint8_t min_code_size = 0;
    int_fast8_t bits_in_acc = 0;
    uint8_t current_code_size = 0;
    const uint16_t clear_code = 0;
    uint16_t next_code = 0;
    uint32_t accumulator = 0;
    std::map<std::vector<uint8_t>, uint_fast16_t> dictionary = {};
    
    std::vector<uint8_t> index_stream = {};
    PackedByteArray pre_buffer = {};

    explicit LzwContext(const uint8_t min_code_size) noexcept: 
    min_code_size(min_code_size),
    clear_code(static_cast<uint16_t>(1 << min_code_size)), 
    current_code_size(static_cast<uint8_t>(min_code_size + 1)),
    next_code(static_cast<uint16_t>(clear_code + 2)){

        for (int i = 0; i < clear_code; i++) {
            dictionary[{static_cast<uint8_t>(i)}] = static_cast<uint8_t>(i);
        }
    }

    void reset_dict(const uint_fast8_t current_val) {
        pack_bits(clear_code);
        dictionary.clear();
        index_stream = {current_val};
        for (int i = 0; i < clear_code; ++i) {
            dictionary[{uint8_t(i)}] = i;
        }
        current_code_size = min_code_size + 1;
        next_code = clear_code + 2;
    }

    inline void pack_bits(const uint32_t code) {
        accumulator |= (code << bits_in_acc);
        bits_in_acc += current_code_size;
        while (bits_in_acc > 7) {
            pre_buffer.push_back(static_cast<uint8_t>(accumulator));
            accumulator >>= 8;
            bits_in_acc -= 8;
        }
    }

    PackedByteArray encode_lzw(
        const uint8_t*& image_data, 
        const std::size_t image_data_size, 
        PackedByteArray& buffer, 
        const std::vector<reassigned_color>& reassigned_colors
    ) {
        buffer.push_back(min_code_size);
        pack_bits(clear_code);
        for (std::size_t i = 0; i < image_data_size; i += 4) {
            uint8_t current_val = find_color_index({image_data[i], image_data[i+1], image_data[i+2]}, reassigned_colors);
            std::vector<uint8_t> combined = index_stream;
            combined.push_back(uint8_t(current_val));
            if (dictionary.count(combined)) { 
                index_stream = combined;
            }
            else {
                pack_bits(dictionary[index_stream]);
                dictionary[combined] = next_code++;
                index_stream = {uint8_t(current_val)};
                if (next_code > 4095) { 
                    reset_dict(current_val); 
                }
                if (next_code == (1 << current_code_size) + 1) {
                    current_code_size++;
                    if (current_code_size > 12) { 
                        reset_dict(current_val); 
                    }
                }
            }
        }
        pack_bits(dictionary[index_stream]);
        pack_bits(clear_code + 1);
        while (bits_in_acc > 0) {
            pre_buffer.push_back(static_cast<uint8_t>(accumulator));
            accumulator >>= 8;
            bits_in_acc -= 8;
        }
        return write_bytes(pre_buffer, buffer);
    }
};
static void base(PackedByteArray& buffer,const Vector2i& full_size,const Color background_color) {
    buffer.resize(25); //14
    buffer[6] = full_size.x;
    buffer[7] = full_size.x >> 8;
    buffer[8] = full_size.y;
    buffer[9] = full_size.y>> 8;
    buffer[10] = 0b10000001;
    buffer[13] = static_cast<uint8_t>(background_color.r * 255.0f);
    buffer[14] = static_cast<uint8_t>(background_color.g * 255.0f);
    buffer[15] = static_cast<uint8_t>(background_color.b * 255.0f);
    buffer.push_back(Extension_Introducer);
    buffer.push_back(Application_Extension_Label);
    buffer.push_back(11); //block size (11 byte)
    buffer.append_array(String("NETSCAPE2.0").to_ascii_buffer()); 
    buffer.push_back(3); //sub-block size
    buffer.push_back(1); //bool is loop
    buffer.push_back(0); //0 - infinity loop
    buffer.push_back(0); //loop count MSB
    buffer.push_back(0); //block terminator
}

static TypedArray<Image> get_images(TypedArray<ImageTexture>& image_textures) {
    TypedArray<Image> images = {};
    const std::size_t images_size = image_textures.size();
    for (std::size_t i = 0; i < images_size; i++) {
        Ref<ImageTexture> image_texture = image_textures[i];
        if (image_texture.is_null()) { continue; }
        Ref<Image> image = image_texture->get_image();
        ERR_CONTINUE_MSG(image.is_null(),"image get_image is null");
        if (image->is_compressed()) {
            print_error("image is compressed, decompressing");
            image->decompress();
        }
        if (image->get_format() != Image::FORMAT_RGBA8) { 
            print_error("image format is not RGBA8, converting to RGBA8");
            image->convert(Image::FORMAT_RGBA8); 
        }
        images.push_back(image);
    }
    return images;
}

static PackedByteArray color_table(GifPlayerData& gif_player_data,const std::size_t& i,Ref<Image>& image,PackedByteArray& buffer,uint8_t& packed_field) {
    PackedByteArray _data = image->get_data();
    const std::size_t data_size = _data.size();
    uint8_t* image_data = _data.ptrw();
    const Color trc = gif_player_data.get_frame_transparent_color(i);
    const uint8_t red = static_cast<uint8_t>(trc.r * 255.0f);
    const uint8_t green = static_cast<uint8_t>(trc.g * 255.0f);
    const uint8_t blue = static_cast<uint8_t>(trc.b * 255.0f);
    std::vector<reassigned_color> reassigned_colors = {};
    for (std::size_t j = 0; j < data_size; j += 4) {
        if (image_data[j + 3] == 0) {
            image_data[j] = red;
            image_data[j + 1] = green;
            image_data[j + 2] = blue;
        }
        const rgb_color color = {image_data[j],image_data[j + 1],image_data[j + 2]};
        bool found = false;
        for (auto& c : reassigned_colors) {
            if (c.target_color != color) { continue; }
            c.target_color.count++;
            found = true;
            break;
        }
        if (found) { continue; }
        reassigned_colors.emplace_back(reassigned_color(color));
    }
    const bool transparent_color_flag = gif_player_data.get_frame_transparent_color_flag(i);
    const uint_fast16_t max_color_size = (transparent_color_flag) ? 255 : 256;
    if (reassigned_colors.size() > max_color_size) {
        print_line_rich("[color=yellow]detected too many colors: ",reassigned_colors.size(), " ,gif support max 256 colors (or 255 with transparent color), reducing to: " ,max_color_size , "[/color]");
        ranges::sort(reassigned_colors, {} , [](const auto& c) {
            return c.target_color.count;
        });
        reassigned_colors.resize(max_color_size);
    }
    if (transparent_color_flag) {
        const Color _col = gif_player_data.get_frame_transparent_color(i);
        const rgb_color color = {uint8_t(_col.r * 255.0),uint8_t(_col.g * 255.0),uint8_t(_col.b * 255.0)};
        reassigned_colors.insert(reassigned_colors.begin(),reassigned_color(color));
    }
    const std::size_t color_table_size = reassigned_colors.size();
    uint_fast16_t result = std::bit_ceil(color_table_size + 1);
    result = MIN(std::log2(result) - 1,7);
    packed_field |= result;
    buffer.push_back(packed_field);

    const std::size_t color_table_start = buffer.size();
    uint_fast16_t colors_point = 0;
    const uint_fast16_t result_bytes = pow(int(2),int(result + 1)) * 3;
    
    buffer.resize(color_table_start + result_bytes);
    for (std::size_t _col = 0 ; _col < result_bytes; _col+=3) {
        const std::size_t buffer_point = color_table_start + _col;
        buffer[buffer_point] = reassigned_colors[colors_point].target_color.r;
        buffer[buffer_point + 1] = reassigned_colors[colors_point].target_color.g;
        buffer[buffer_point + 2] = reassigned_colors[colors_point].target_color.b;
        colors_point++;
    }
    const uint8_t* _data_ptr = _data.ptr();
    LzwContext lzw_context(result + 1);
    return lzw_context.encode_lzw(_data_ptr, data_size, buffer, reassigned_colors);
}

static void entension_and_grafic(GifPlayerData& gif_player_data,const std::size_t& i, PackedByteArray& buffer) {
    buffer.push_back(Extension_Introducer);
    buffer.push_back(Graphic_Control_Label);
    buffer.push_back(4);
    const bool transparent_color_flag = gif_player_data.get_frame_transparent_color_flag(i);
    uint8_t packed_field = transparent_color_flag;
    packed_field |= (gif_player_data.get_frame_disposal(i) & 0b111) << 2;
    buffer.push_back(packed_field);
    uint16_t delay = uint16_t(gif_player_data.get_frame_delta(i));
    buffer.push_back(uint8_t(delay));
    buffer.push_back(uint8_t(delay >> 8));
    buffer.push_back(0);
    buffer.push_back(0);
}

static PackedByteArray image_separator(GifPlayerData* _gif_player_data,const std::size_t i,Ref<Image> image) {
    GifPlayerData& gif_player_data = *_gif_player_data;
    PackedByteArray buffer = {};
    entension_and_grafic(gif_player_data,i,buffer);
    buffer.push_back(Image_Separator); 
    uint16_t xx = 0;
    uint16_t yy = 0;
    if (gif_player_data.mode == gif_player_data.Source) {
        const Vector2i pos = gif_player_data.get_frame_position(i);
        xx = pos.x;
        yy = pos.y;
    }
    buffer.push_back(xx);
    buffer.push_back(xx >> 8);
    buffer.push_back(yy);
    buffer.push_back(yy >> 8);
    xx = image->get_width();
    yy = image->get_height();
    buffer.push_back(xx);
    buffer.push_back(xx >> 8);
    buffer.push_back(yy);
    buffer.push_back(yy >> 8);
    uint8_t packed_field = 0;
    packed_field = 0;
    packed_field = 1 << 7;

    return color_table(gif_player_data,i,image,buffer,packed_field);
}


void GifPlayerData::save_as_gif(const String full_path) {
    const uint64_t time1 = Time::get_singleton()->get_ticks_msec(); //time
    ERR_FAIL_COND_MSG(full_path.is_empty(),"path is empty");

    PackedByteArray buffer = String("GIF89a").to_utf8_buffer();
    base(buffer,full_size,background_color);
    TypedArray<Image> images = get_images((mode == Source) ? source_image : image);
    const std::size_t images_size = images.size();
    std::vector<Ref<Thread>> tasks = {};
    tasks.reserve(images_size);
    for (std::size_t i = 0; i < images_size; i++) {
        Ref<Image> image = images[i];
        Callable c = callable_mp_static(&image_separator).bind(this,i,image);
        Ref<Thread> task ;
        task.instantiate();
        task->start(c);
        tasks.push_back(task);
        if (tasks.size() > 11) {
            Ref<Thread> _task = tasks[0];
            const PackedByteArray data = _task->wait_to_finish();
            const std::size_t data_size = data.size();
            const std::size_t buffer_size = buffer.size();
            buffer.resize(buffer_size + data_size);
            std::memcpy(buffer.ptrw() + buffer_size, data.ptr(), data_size);
            tasks.erase(tasks.begin());
        }
    }
    for (auto& task : tasks) {
        const PackedByteArray data = task->wait_to_finish();
        const std::size_t data_size = data.size();
        const std::size_t buffer_size = buffer.size();
        buffer.resize(buffer_size + data_size);
        std::memcpy(buffer.ptrw() + buffer_size, data.ptr(), data_size);
    }
    buffer.push_back(Trailer);
    FileAccess::open(full_path, FileAccess::WRITE)->store_buffer(buffer.ptr(), buffer.size());
    const Error err = FileAccess::get_open_error();
    ERR_FAIL_COND_MSG(err != Error::OK,"FileAccess::get_open_error: " + UtilityFunctions::str(FileAccess::get_open_error()));
    print_line("Gif successfully saved to path: ",full_path);
    const uint64_t time2 = Time::get_singleton()->get_ticks_msec(); //time
    std::cout << "gif encoding in: " << time2 - time1 << " ms"<< std::endl;
    //print_line("gif encoding time: ",time2 - time1); //time remake to std count
    
    
}

