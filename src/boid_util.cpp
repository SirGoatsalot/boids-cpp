#include <SDL3/SDL.h>
#include <iostream>
#include <cmath>
#include <math.h>

namespace boid_util {

	void log_msg(int ID, std::string& msg) {
		std::cout << "Boid [" + std::to_string(ID) + "] - " << msg << "\n";
	}

	void rotate_point(SDL_Vertex* center, SDL_Vertex& a, float theta) {
		float r = std::sqrt(
			std::pow(center->position.x - a.position.x, 2) + 
			std::pow(center->position.y - a.position.y, 2)
		);
		a.position.x = center->position.x + (r * std::cos(theta * (M_PI / 180)));
		a.position.y = center->position.y + (r * std::sin(theta * (M_PI / 180)));
	}

	void set_shape(SDL_Vertex* vertices, int vertex_count, float scale, float dir) {
		const int width = 1;
		const int height = 2;

		vertices[1].position.x = vertices[0].position.x + (width * scale);
		vertices[1].position.y = vertices[0].position.y + (height * scale);

		vertices[2].position.x = vertices[0].position.x - (width * scale);
		vertices[2].position.y = vertices[0].position.y + (height * scale);
		
		float angle_offset = 180 - 2 * (std::atan(height / width) * (180 / M_PI));

		rotate_point(&vertices[0], vertices[1], dir - (angle_offset / 2));
		rotate_point(&vertices[0], vertices[2], dir + (angle_offset / 2));
	}

	void move_head(SDL_Vertex* vertices, int vertex_count, float dir, float* speed) {
		vertices[0].position.x += speed[0] * std::cos((dir - 180) * (M_PI / 180));
		vertices[0].position.y += speed[1] * std::sin((dir - 180) * (M_PI / 180));
	}

	void project_ray(SDL_Vertex* vertices, float dist, float dir, float* bounds, bool* result) {
		float end_pos[2];
		end_pos[0] = vertices[0].position.x + ((dist) * std::cos((dir - 180) * (M_PI / 180)));
		end_pos[1] = vertices[0].position.y + ((dist) * std::sin((dir - 180) * (M_PI / 180)));

		result[0] = end_pos[0] <= bounds[0];
		result[1] = end_pos[1] <= bounds[1];
		result[2] = end_pos[0] >= bounds[2];
		result[3] = end_pos[1] >= bounds[3];
	}

	void set_dir(SDL_FPoint& speed, float& dir) {
		float theta = std::atan(speed.y / speed.x);
		if (speed.x <= 0) {
			if (speed.y <= 0) { 
				dir = theta;
			} else {            
				dir = 360 - theta;
			} 
		} else {
			if (speed.y <= 0) { 
				dir = 180.0f - theta;
			} else {            
				dir = 270.0f - theta;
			}
		}
	}
}

