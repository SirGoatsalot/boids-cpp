#include <SDL3/SDL.h>
#include <SDL3/SDL_stdinc.h>
#include <cmath>

#include "boid_util.cpp"

class Boid {
private:
	float fov = 90;
	float dir = 90;
	float view_dist = 20;
	float scale = 25;
	bool dbg = true;
	int vertex_count = 3;
	float speed = 0.001;
	float turn_speed = 0.1;
	bool bounds_check[4] = {false, false, false, false};

	int ID;
	float* bounds;
	SDL_Vertex* vertices;
	SDL_Renderer* renderer;
public:
	Boid( int ID = 0, SDL_FPoint pos = SDL_FPoint{0.0, 0.0}, SDL_Color color = SDL_Color{255, 255, 255, 255} ) 
	: ID{ ID }
	, vertices{ new SDL_Vertex[vertex_count] }
	{
		setPos(pos);
	};

	void setID(int ID) { this->ID = ID; } 
	void setScale(float scale) { this->scale = scale; }
	void setDir(float dir) { this->dir = dir; }
	void setBounds(float* bounds) { this->bounds = bounds; }
	void setPos(SDL_FPoint pos) { 
		vertices[0].position = pos; 
		boid_util::set_shape(vertices, vertex_count, scale, dir);
	} 
	void setColor(SDL_FColor color) { 
		for (int i = 0; i < vertex_count; ++i) {
			vertices[i].color.r = color.r;
			vertices[i].color.g = color.g;
			vertices[i].color.b = color.b;
			vertices[i].color.a = color.a;
		}
	}

	int getID() { return ID; }
	SDL_Vertex getPos() { return *vertices; }

	void tick(double delta_time) {
		boid_util::move_head(vertices, vertex_count, dir, speed);
		boid_util::set_shape(vertices, vertex_count, scale, dir);

		
		boid_util::project_ray(vertices, view_dist, dir + (0.5 * fov), bounds, bounds_check); 
		if (bounds_check[0] && bounds_check[1]) {
			dir = boid_util::lerp(dir, 225 + (0.5 * fov), turn_speed * delta_time);
		} else if (bounds_check[2] && bounds_check[3]) {
			dir = boid_util::lerp(dir, 45 + (0.5 * fov), turn_speed * delta_time);
		} else if (bounds_check[0]) {
			dir = boid_util::lerp(dir, 90 + (0.5 * fov), turn_speed * delta_time);
		} else if (bounds_check[1]) {
			dir = boid_util::lerp(dir, 180 + (0.5 * fov), turn_speed * delta_time);
		} else if (bounds_check[2]) {
			dir = boid_util::lerp(dir, 0 + (0.5 * fov), turn_speed * delta_time);
		} else if (bounds_check[3]) {
			dir = boid_util::lerp(dir, 270 + (0.5 * fov), turn_speed * delta_time);
		}
	
		boid_util::project_ray(vertices, view_dist, dir - (0.5 * fov), bounds, bounds_check); 
		if (bounds_check[0] && bounds_check[1]) {
			dir = boid_util::lerp(dir, 225 + (0.5 * fov), turn_speed * delta_time);
		} else if (bounds_check[2] && bounds_check[3]) {
			dir = boid_util::lerp(dir, 45 + (0.5 * fov), turn_speed * delta_time);
		} else if (bounds_check[0]) {
			dir = boid_util::lerp(dir, 90 + (0.5 * fov), turn_speed * delta_time);
		} else if (bounds_check[1]) {
			dir = boid_util::lerp(dir, 180 + (0.5 * fov), turn_speed * delta_time);
		} else if (bounds_check[2]) {
			dir = boid_util::lerp(dir, 0 + (0.5 * fov), turn_speed * delta_time);
		} else if (bounds_check[3]) {
			dir = boid_util::lerp(dir, 270 + (0.5 * fov), turn_speed * delta_time);
		}

			/*
			case 1:
				dir = boid_util::lerp(dir, 90, turn_speed * delta_time);
			case 2:
				dir = boid_util::lerp(dir, 180, turn_speed * delta_time);
			case 3:
				dir = boid_util::lerp(dir, 360, turn_speed * delta_time);
			case 4:
				dir = boid_util::lerp(dir, 270, turn_speed * delta_time);
			default:
				break;
		}
		*/
	};

	void draw(SDL_Renderer* renderer) {
		if (!SDL_RenderGeometry(renderer, nullptr, vertices, 3, nullptr, 0)) {
			std::string msg = SDL_GetError();
			boid_util::log_msg(ID, msg);
		}
	};
};
