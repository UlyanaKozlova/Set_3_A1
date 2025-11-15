#include <algorithm>
#include <iostream>
#include <random>

bool isInCircle(double p_x, double p_y, double x, double y, double r) {
  return (p_x - x) * (p_x - x) + (p_y - y) * (p_y - y) <= r * r;
}


int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  double x_1 = 0;
  double y_1 = 0;
  double x_2 = 0;
  double y_2 = 0;
  double x_3 = 0;
  double y_3 = 0;
  double r_1 = 0;
  double r_2 = 0;
  double r_3 = 0;
  std::cin >> x_1 >> y_1 >> r_1 >> x_2 >> y_2 >> r_2 >> x_3 >> y_3 >> r_3;

  double max_x = std::max({x_1 + r_1, x_2 + r_2, x_3 + r_3});
  double max_y = std::max({y_1 + r_1, y_2 + r_2, y_3 + r_3});
  double min_x = std::min({x_1 - r_1, x_2 - r_2, x_3 - r_3});
  double min_y = std::min({y_1 - r_1, y_2 - r_2, y_3 - r_3});

  double real_area = (max_x - min_x) * (max_y - min_y);

  int count_in_space = 0;
  int count_all = 15000000;

  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_real_distribution dist_x(min_x, max_x);
  std::uniform_real_distribution dist_y(min_y, max_y);

  for (int i = 0; i < count_all; i++) {
    double p_x = dist_x(gen);
    double p_y = dist_y(gen);

    if (isInCircle(p_x, p_y, x_1, y_1, r_1)
        && isInCircle(p_x, p_y, x_2, y_2, r_2)
        && isInCircle(p_x, p_y, x_3, y_3, r_3)) {
      count_in_space++;
        }
  }
  std::cout << count_in_space / static_cast<double>(count_all) * real_area << std::endl;
}