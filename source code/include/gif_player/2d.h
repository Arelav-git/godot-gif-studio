#ifndef GIF2DPLAYER_H
#define GIF2DPLAYER_H

#include "godot_cpp/classes/node2d.hpp"
#include "gif_player_data.h"

namespace godot{

    class GifPlayer2D : public Node2D{
        GDCLASS(GifPlayer2D,Node2D)
        private:

            bool centered = true;
            bool play = false;
            GifPlayerData::ImageCompressMode compress_mode = GifPlayerData::ImageCompressMode::None;
            uint_fast32_t frame = 0;
            double speed_scale = 1.0;
            double time = 0;
            Vector2 offset = Vector2(0,0);
            Ref<GifPlayerData> gif_player_data;

            void gif_process() noexcept;
            void gif_draw() noexcept;

        protected:
	        static void _bind_methods();

        public:
            GifPlayer2D();

            void _notification(const int p_what) noexcept;
            void _process(double delta) noexcept;

            void set_centered(const bool new_value);
            void set_play(const bool new_value);
            void set_frame(const int_fast32_t new_value);
            void set_speed_scale(const double new_value);
            void set_offset(const Vector2 new_value);
            void set_gif_player_data(Ref<GifPlayerData> const new_value);

            bool get_centered() const;
            bool get_play() const;            
            int_fast32_t get_frame() const;
            double get_speed_scale() const;
            Vector2 get_offset() const;
            Ref<GifPlayerData> get_gif_player_data() const;
    };
} 

#endif