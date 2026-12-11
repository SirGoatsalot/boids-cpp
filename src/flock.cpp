#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <ctime>
#include <iostream>

#include "boid.cpp"

class Flock {
private:
	const int boid_count;
	Boid* boids;
	float bounds[4] = {0, 0, 0, 0};
	float com_offset[2] = {0, 0};
	float dist_offset[2] = {0, 0};
	float v_offset[2] = {0, 0};
	float bounds_offset[2] = {0, 0};
	float base_velocity[2] = {0, 0};
	SDL_Vertex com;

	float max_speed = 0.4f;
	float min_speed = 0.005f;

	const float gradient = 0.0005f;
	const float spacing = 5.0f;
	const float com_offset_factor = 50000.0f;
	const float v_offset_factor = 50.0f;
	const float bounds_offset_factor = .005f;
	const float dist_offset_factor = .05f;
public:
	explicit Flock( int boid_count, float* bounds, SDL_FColor color )
	: boid_count{ boid_count <= 0 ? 1 : boid_count } 
	, boids{ new Boid[ boid_count ] }
	{
		srand((unsigned int)time(nullptr));

		SDL_FColor adjusted_color {color};
		for (int i = 0; i < boid_count; ++i) {
			boids[i].setID(i);
			
			adjusted_color.r += i * gradient;
			adjusted_color.g += i * gradient;
			
			boids[i].setColor(SDL_FColor(adjusted_color));


			float x = rand() % 800;
			float y = rand() % 800;
			SDL_FPoint pos = SDL_FPoint{x, y};
			boids[i].setDir(10 * i);
			boids[i].setPos(pos);
			boids[i].setBounds(bounds);
		}
	};

	// Get an offset for the given Boid towards its "perceived" center of mass (com), 
	// which is the center of mass of the flock excluding itself.
	void get_com_offset(Boid& b) {
		com_offset[0] = 0;
		com_offset[1] = 0;

		for (int i = 0; i < boid_count; ++i) {
			if (boids[i].getID() != b.getID()) {
				com_offset[0] += boids[i].getPos().x;
				com_offset[1] += boids[i].getPos().y;
			}
		}

		com_offset[0] = com_offset[0] / boid_count - 1;
		com_offset[1] = com_offset[1] / boid_count - 1;
		
		com_offset[0] = (com_offset[0] - b.getPos().x) / com_offset_factor;
		com_offset[1] = (com_offset[1] - b.getPos().y) / com_offset_factor;

	}

	// Check the boids distance to nearby boids, and add a velocity offset to push away if needed
	void get_dist_offset(Boid& b) {
		dist_offset[0] = 0;
		dist_offset[1] = 0;
		SDL_FPoint pos = b.getPos();

		for (int i = 0; i < boid_count; ++i) {
			if (boids[i].getID() != b.getID()) {
				SDL_FPoint tpos = boids[i].getPos();
				float dist[2];
				dist[0] = tpos.x - pos.x;
				dist[1] = tpos.y - pos.y;
				if (std::sqrt((dist[0] * dist[0]) + (dist[1] * dist[1])) < spacing) {
					dist_offset[0] -= dist[0] * dist_offset_factor;
					dist_offset[1] -= dist[1] * dist_offset_factor;
				}
			}
		}

	}
	//
	// Make the boids try to match the average velocity of the group.
	void get_v_offset(Boid &b) {
		v_offset[0] = 0;
		v_offset[1] = 0;

		for (int i = 0; i < boid_count; ++i) {
			if (boids[i].getID() != b.getID()) {
				SDL_FPoint other_v;
				other_v = boids[i].getSpeed();
				v_offset[0] += other_v.x;
				v_offset[1] += other_v.y;
			}
		}

		v_offset[0] /= boid_count - 1;
		v_offset[1] /= boid_count - 1;

		v_offset[0] = (v_offset[0] - b.getSpeed().x) / v_offset_factor;
		v_offset[1] = (v_offset[1] - b.getSpeed().y) / v_offset_factor;
	}

	void get_bounds_offset(Boid &b) {
		bounds_offset[0] = 0;
		bounds_offset[1] = 0;
		SDL_FPoint& pos = b.getPos();

		if (pos.x < bounds[0]) {
			bounds_offset[0] = bounds_offset_factor;
		} else if (pos.x > bounds[2]) {
			bounds_offset[0] = bounds_offset_factor * -1;
		}

		if (pos.y < bounds[1]) {
			bounds_offset[1] = bounds_offset_factor;
		} else if (pos.y > bounds[3]) {
			bounds_offset[1] = bounds_offset_factor * -1;
		}
	}

	void tick(double delta_time) {
		for (int i = 0; i < boid_count; ++i) {
			get_com_offset(boids[i]);
			get_dist_offset(boids[i]);
			get_v_offset(boids[i]);
			get_bounds_offset(boids[i]);
			
			// std::cout << "Com Offset  [ " << com_offset[0] << ", " << com_offset[1] << " ]\n";
			// std::cout << "Dist Offset [ " << dist_offset[0] << ", " << dist_offset[1] << " ]\n";
			// std::cout << "V Offset    [ " << v_offset[0] << ", " << v_offset[1] << " ]\n";
			

			SDL_FPoint velocity = boids[i].getSpeed();
			velocity.x += com_offset[0] + dist_offset[0] + v_offset[0] + bounds_offset[0];
			velocity.y += com_offset[1] + dist_offset[1] + v_offset[1] + bounds_offset[1];
			
			velocity.x = velocity.x > max_speed ? max_speed : velocity.x;
			velocity.y = velocity.y > max_speed ? max_speed : velocity.y;

			boids[i].setSpeed(velocity);

			boids[i].tick(delta_time);
		}
	}

	void draw(SDL_Renderer *renderer) {
		for (int i = 0; i < boid_count; ++i) {
			boids[i].draw(renderer);
		}	
	}

};
