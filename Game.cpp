#include "Engine.h"
#include <stdlib.h>
#include <memory.h>
#include <cmath>
#include <random>
#include <deque>
#include "numbers.cpp"

#include <stdio.h>



//
//  You are free to modify this file
//

//  is_key_pressed(int button_vk_code) - check if a key is pressed,
//                                       use keycodes (VK_SPACE, VK_RIGHT, VK_LEFT, VK_UP, VK_DOWN, VK_RETURN)
//
//  schedule_quit_game() - quit game after act()

//Function that transform RGB to BGRA number

uint32_t to_color(unsigned int red, unsigned int green, unsigned int blue, unsigned int alpha = 255) {
  return (blue) | (green << 8) | (red << 16) | (255 << 24);
}

//Bird class, accelerate to floor, on space button setting speed to roof, on x coordinate just staying
class Bird {
 private:
  float speed = 0;
  const float acc = 300;
  int pos_x = 200;
  int pos_y = 200;
  const int size_coef = 2;
  const int height = 24;
  const int width = 36;
  const uint32_t color = to_color(255, 219, 75);
  const std::vector<std::vector<int>> pixels = {{0, 4, 0, 0, 0}, {0, 5, 0, 0, 0}, {0, 6, 0, 0, 0},
                                                {1, 3, 0, 0, 0}, {1, 4, 255, 255, 255}, {1, 5, 255, 255, 255}, {1, 6, 255, 255, 0}, {1, 7, 0, 0, 0},
                                                {2, 3, 0, 0, 0}, {2, 4, 255, 255, 255}, {2, 5, 255, 255, 255}, {2, 6, 255, 255, 255}, {2, 7, 255, 255, 0}, {2, 8, 0, 0, 0},
                                                {3, 2, 0, 0, 0}, {3, 3, 0, 0, 0}, {3, 4, 255, 255, 255}, {3, 5, 255, 255, 255}, {3, 6, 255, 255, 255}, {3, 7, 255, 255, 0}, {3, 8, 0, 0, 0},
                                                {4, 1, 0, 0, 0}, {4, 2, 255, 255, 0}, {4, 3, 0, 0, 0}, {4, 4, 255, 255, 255}, {4, 5, 255, 255, 255}, {4, 6, 255, 255, 255}, {4, 7, 255, 255, 0}, {4, 8, 0, 0, 0}, {4, 9, 0, 0, 0},
                                                {5, 1, 0, 0, 0}, {5, 2, 255, 255, 0}, {5, 3, 255, 255, 0}, {5, 4, 0, 0, 0}, {5, 5, 255, 255, 255}, {5, 6, 255, 255, 0}, {5, 7, 0, 0, 0}, {5, 8, 204, 204, 0}, {5, 9, 204, 204, 0}, {5, 10, 0, 0, 0},
                                                {6, 1, 0, 0, 0}, {6, 2, 255, 255, 0}, {6, 3, 255, 255, 0}, {6, 4, 255, 255, 0}, {6, 5, 0, 0, 0}, {6, 6, 0, 0, 0}, {6, 7, 255, 255, 0}, {6, 8, 204, 204, 0}, {6, 9, 204, 204, 0}, {6, 10, 0, 0, 0},
                                                {7, 0, 0, 0, 0}, {7, 1, 255, 255, 0}, {7, 2, 255, 255, 0}, {7, 3, 255, 255, 0}, {7, 4, 255, 255, 0}, {7, 5, 255, 255, 0}, {7, 6, 255, 255, 0}, {7, 7, 255, 255, 0}, {7, 8, 204, 204, 0}, {7, 9, 204, 204, 0}, {7, 10, 204, 204, 0}, {7, 11, 0, 0, 0},
                                                {8, 0, 0, 0, 0}, {8, 1, 255, 255, 0}, {8, 2, 255, 255, 0}, {8, 3, 255, 255, 0}, {8, 4, 255, 255, 0}, {8, 5, 255, 255, 0}, {8, 6, 255, 255, 0}, {8, 7, 255, 255, 0}, {8, 8, 204, 204, 0}, {8, 9, 204, 204, 0}, {8, 10, 204, 204, 0}, {8, 11, 0, 0, 0},
                                                {9, 0, 0, 0, 0}, {9, 1, 255, 255, 0}, {9, 2, 255, 255, 0}, {9, 3, 255, 255, 0}, {9, 4, 255, 255, 0}, {9, 5, 255, 255, 0}, {9, 6, 255, 255, 0}, {9, 7, 255, 255, 0}, {9, 8, 204, 204, 0}, {9, 9, 204, 204, 0}, {9, 10, 204, 204, 0}, {9, 11, 0, 0, 0},
                                                {10, 0, 0, 0, 0}, {10, 1, 255, 255, 0}, {10, 2, 0, 0, 0}, {10, 3, 0, 0, 0}, {10, 4, 0, 0, 0}, {10, 5, 255, 255, 0}, {10, 6, 255, 255, 0}, {10, 7, 255, 255, 0}, {10, 8, 0, 0, 0}, {10, 9, 204, 204, 0}, {10, 10, 204, 204, 0}, {10, 11, 0, 0, 0},
                                                {11, 0, 0, 0, 0}, {11, 1, 0, 0, 0}, {11, 2, 255, 255, 255}, {11, 3, 255, 255, 255}, {11, 4, 255, 255, 255}, {11, 5, 0, 0, 0}, {11, 6, 255, 255, 0}, {11, 7, 0, 0, 0}, {11, 8, 255, 165, 0}, {11, 9, 0, 0, 0}, {11, 10, 204, 204, 0}, {11, 11, 0, 0, 0},
                                                {12, 0, 0, 0, 0}, {12, 1, 255, 255, 255}, {12, 2, 255, 255, 255}, {12, 3, 255, 255, 255}, {12, 4, 255, 255, 255}, {12, 5, 255, 255, 255}, {12, 6, 0, 0, 0}, {12, 7, 255, 165, 0}, {12, 8, 0, 0, 0}, {12, 9, 255, 165, 0}, {12, 10, 0, 0, 0},
                                                {13, 1, 0, 0, 0}, {13, 2, 255, 255, 255}, {13, 3, 0, 0, 0}, {13, 4, 0, 0, 0}, {13, 5, 255, 255, 255}, {13, 6, 0, 0, 0}, {13, 7, 255, 165, 0}, {13, 8, 0, 0, 0}, {13, 9, 255, 165, 0}, {13, 10, 0, 0, 0},
                                                {14, 2, 0, 0, 0}, {14, 3, 255, 255, 255}, {14, 4, 255, 255, 255}, {14, 5, 255, 255, 255}, {14, 6, 0, 0, 0}, {14, 7, 255, 165, 0}, {14, 8, 0, 0, 0}, {14, 9, 255, 165, 0}, {14, 10, 0, 0, 0},
                                                {15, 3, 0, 0, 0}, {15, 4, 0, 0, 0}, {15, 5, 0, 0, 0}, {15, 6, 0, 0, 0}, {15, 7, 255, 165, 0}, {15, 8, 0, 0, 0}, {15, 9, 255, 165, 0}, {15, 10, 0, 0, 0},
                                                {16, 6, 0, 0, 0}, {16, 7, 255, 165, 0}, {16, 8, 0, 0, 0}, {16, 9, 0, 0, 0}, {16, 10, 0, 0, 0},
                                                {17, 7, 0, 0, 0}
  };

 public:
  void draw() {
    for (auto pixel : pixels) {
      for (int i = 0; i < size_coef; ++i) {
        for (int j = 0; j < size_coef; ++j) {
          buffer[pos_y + pixel[1] * size_coef + i][pos_x + pixel[0] * size_coef + j] = to_color(pixel[2], pixel[3], pixel[4]);
        }
      }
    }
  }

  void act(float dt) {
    pos_y += (speed * dt);
    pos_y = std::max(pos_y, 0);
    pos_y = std::min(pos_y, SCREEN_HEIGHT - height);
    speed += acc * dt;
    speed = std::min(speed, 300.f);
  }
  void change_speed() { speed = -200; }
  int get_height() const { return height; }
  int get_pos_y() const { return pos_y; }
  int get_pos_x() const { return pos_x; }
  int get_width() const { return width; }
};

//Wall(pipe) class, constantly moving left to bird
class Wall {
 private:
  const int width = 100;
  const int height_gap = 150;
  const float speed = -200;
  bool created_new = false;
  bool scored = false;
  int pos_x = SCREEN_WIDTH;
  int pos_gap;
  const uint32_t color = to_color(0, 255, 0);

 public:
  Wall(int pos_gap): pos_gap(pos_gap) {};
  void act(float dt) {
    pos_x += static_cast<int>((speed * dt));
  }
  void draw() {
    for (int x = std::max(pos_x, 0); x < std::min(SCREEN_WIDTH, std::max(pos_x + width, 0)); ++x) {
      for (int y = 0; y < pos_gap; ++y) {
        buffer[y][x] = color;
      }
      for (int y = pos_gap + height_gap; y < SCREEN_HEIGHT; ++y) {
        buffer[y][x] = color;
      }
    }
  }
  int get_pos_x() const { return pos_x; }
  int get_pos_gap() const { return pos_gap; }
  int get_gap_height() const { return height_gap; }
  int get_width() const { return width; }
  bool check_created() const { return created_new; }
  void set_created() { created_new = true; }
  bool is_scored() const { return scored; }
  void score() { scored = true; }
};

Bird bird;
bool game_ended;
uint32_t background_color = to_color(77, 143, 172);
std::deque<Wall> walls;
int score;


//rand init
std::random_device rd;
std::mt19937 gen(rd());
std::uniform_int_distribution<> dist(100, SCREEN_HEIGHT - 100);


//checking if we hit floor or wall
bool check_lose() {
  if (bird.get_pos_y() == SCREEN_HEIGHT - bird.get_height()) {
    return true;
  }
  for (auto& wall : walls) {
    if (bird.get_pos_x() < wall.get_pos_x() + wall.get_width() && wall.get_pos_x() < bird.get_pos_x() + bird.get_width()) {
      if (bird.get_pos_y() < wall.get_pos_gap() || bird.get_pos_y() + bird.get_height() > wall.get_pos_gap() + wall.get_gap_height()) {
        return true;
      }
    }
  }

  return false;
}


// initialize game data in this function
void initialize()
{
  score = 0;
  game_ended = false;
  walls.emplace_back(300);
}

// this function is called to update game data,
// dt - time elapsed since the previous update (in seconds)
void act(float dt)
{
  if (!game_ended) {
    if (is_key_pressed(VK_SPACE)) {
      bird.change_speed();
    }
    bird.act(dt);
    for (auto& wall: walls) {
      if ((!wall.check_created()) && (wall.get_pos_x() < (SCREEN_WIDTH - wall.get_width() * 5))) {
        wall.set_created();
        walls.emplace_back(dist(gen));
      }
      wall.act(dt);
      if (wall.get_pos_x() < -wall.get_width()) {
        walls.pop_front();
      }
      if (!wall.is_scored() && bird.get_pos_x() > wall.get_pos_x() + wall.get_width()) {
        ++score;
        wall.score();
      }
    }
    if (check_lose()) {
      game_ended = true;
    }

  }

  if (is_key_pressed(VK_ESCAPE))
    schedule_quit_game();


}
// fill buffer in this function
// uint32_t buffer[SCREEN_HEIGHT][SCREEN_WIDTH] - is an array of 32-bit colors (8 bits per R, G, B)

//coefficient for size of numbers
const int number_coef = 4;

//function to draw number
void draw_number(int x, int y, Number num) {
  uint32_t color = to_color(0, 0, 0);
  for (auto pixel : num.pixels) {
    for (int i = 0; i < number_coef; ++i) {
      for (int j = 0; j < number_coef; ++j) {
        buffer[y + pixel.second * number_coef + i][x + pixel.first * number_coef + j] = color;
      }
    }
  }
}


void draw_score() {
  std::vector<int> numbers;
  int score_copy = score;
  do {
    numbers.push_back(score_copy % 10);
    score_copy /= 10;
  } while (score_copy != 0);
  for (int i = 0; i < numbers.size(); ++i) {
    switch(numbers[numbers.size() - 1 - i]) {
      case 0:draw_number(score_pos_x + i * number_size_x * (number_coef + 1), score_pos_y, zero); break;
      case 1:draw_number(score_pos_x + i * number_size_x * (number_coef + 1), score_pos_y, one); break;
      case 2:draw_number(score_pos_x + i * number_size_x * (number_coef + 1), score_pos_y, two); break;
      case 3:draw_number(score_pos_x + i * number_size_x * (number_coef + 1), score_pos_y, three); break;
      case 4:draw_number(score_pos_x + i * number_size_x * (number_coef + 1), score_pos_y, four); break;
      case 5:draw_number(score_pos_x + i * number_size_x * (number_coef + 1), score_pos_y, five); break;
      case 6:draw_number(score_pos_x + i * number_size_x * (number_coef + 1), score_pos_y, six); break;
      case 7:draw_number(score_pos_x + i * number_size_x * (number_coef + 1), score_pos_y, seven); break;
      case 8:draw_number(score_pos_x + i * number_size_x * (number_coef + 1), score_pos_y, eight); break;
      case 9:draw_number(score_pos_x + i * number_size_x * (number_coef + 1), score_pos_y, nine); break;
    }
  }
}

void draw()
{
  // clear backbuffer
  memset(buffer, 0, SCREEN_HEIGHT * SCREEN_WIDTH * sizeof(uint32_t));

  for (size_t h = 0; h < SCREEN_HEIGHT; ++h) {
    for (size_t w = 0; w < SCREEN_WIDTH; ++w) {
      buffer[h][w] = background_color;
    }
  }

  bird.draw();

  for (auto& wall : walls) {
    wall.draw();
  }

  draw_score();

}

// free game data in this function
void finalize()
{
  //destructor would do it anyway btw
  while (!walls.empty()) {
    walls.pop_front();
  }
  printf("Score: %i\n", score);
}

