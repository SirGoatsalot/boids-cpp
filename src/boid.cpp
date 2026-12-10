#include <SDL3/SDL.h>
#include <SDL3/SDL_stdinc.h>
#include <cmath>

#include "boid_util.cpp"

class Boid {
private:
	float fov = 90;
	float dir = 90;
	float view_dist = 1;
	float scale = 8;
	bool dbg = true;
	int vertex_count = 3;
	SDL_FPoint speed; 
	bool bounds_check[4] = {false, false, false, false};

	int ID;
	float* bounds;
	SDL_Vertex* vertices;
	SDL_Renderer* renderer;
public:
	Boid( int ID = 0, SDL_FPoint pos = SDL_FPoint{0.0, 0.0}, SDL_Color color = SDL_Color{255, 255, 255, 255} ) 
	: ID{ ID }
	, vertices{ new SDL_Vertex[vertex_count] }
	, speed{ SDL_FPoint{0.0f, 0.0f} }
	{
		setPos(pos);
	};

	void setID(int ID) { this->ID = ID; } 
	void setScale(float scale) { this->scale = scale; }
	void setDir(float dir) { this->dir = dir; }
	void setBounds(float* bounds) { this->bounds = bounds; }
	void setSpeed(SDL_FPoint speed) { 
		this->speed.x = speed.x * 1.0f;
		this->speed.y = speed.y * 1.0f;
		if (ID == 0) {
			std::cout << "Speed:  [ " << this->speed.x << ", " << this->speed.y << " ]\n";
		}
	}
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
	SDL_FPoint& getPos() { return vertices[0].position; }
	SDL_FPoint getSpeed() { return speed; }

	void tick(float delta_time) {
		vertices[0].position.x += speed.x * delta_time;
		vertices[1].position.y += speed.y * delta_time;

		if (ID == 0) {
			std::cout << "Bounds: [ " << bounds[0] << ", " << bounds[1] << ", " << bounds[2] << ", " << bounds[3] << " ]\n";
			std::cout << "Pos:    [ " << vertices[0].position.x << ", " << vertices[0].position.y << "]\n";
		}

		boid_util::set_dir(speed, dir);
		boid_util::set_shape(vertices, vertex_count, scale, dir);
	};

	void draw(SDL_Renderer* renderer) {
		if (!SDL_RenderGeometry(renderer, nullptr, vertices, 3, nullptr, 0)) {
			std::string msg = SDL_GetError();
			boid_util::log_msg(ID, msg);
		}
	};
};
