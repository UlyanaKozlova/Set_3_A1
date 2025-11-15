#include <algorithm>
#include <iostream>
#include <random>

bool isInCircle(double p_x, double p_y, double x, double y, double r) {
  return (p_x - x) * (p_x - x) + (p_y - y) * (p_y - y) <= r * r;
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  double x_1 = 1;
  double y_1 = 1;
  double r_1 = 1;

  double x_2 = 1.5;
  double y_2 = 2;
  double r_2 = sqrt(5) / 2;

  double x_3 = 2;
  double y_3 = 1.5;
  double r_3 = sqrt(5) / 2;

  double max_x_wide = std::max({x_1 + r_1, x_2 + r_2, x_3 + r_3});
  double max_y_wide = std::max({y_1 + r_1, y_2 + r_2, y_3 + r_3});
  double min_x_wide = std::min({x_1 - r_1, x_2 - r_2, x_3 - r_3});
  double min_y_wide = std::min({y_1 - r_1, y_2 - r_2, y_3 - r_3});

  double real_area_wide = (max_x_wide - min_x_wide) * (max_y_wide - min_y_wide);

  double max_x_narrow = std::min({x_1 + r_1, x_2 + r_2, x_3 + r_3});
  double max_y_narrow = std::min({y_1 + r_1, y_2 + r_2, y_3 + r_3});
  double min_x_narrow = std::max({x_1 - r_1, x_2 - r_2, x_3 - r_3});
  double min_y_narrow = std::max({y_1 - r_1, y_2 - r_2, y_3 - r_3});

  double real_area_narrow = (max_x_narrow - min_x_narrow) * (max_y_narrow - min_y_narrow);

  std::random_device rd;
  std::mt19937 gen(rd());

  std::uniform_real_distribution dist_x_wide(min_x_wide, max_x_wide);
  std::uniform_real_distribution dist_y_wide(min_y_wide, max_y_wide);

  std::uniform_real_distribution dist_x_narrow(min_x_narrow, max_x_narrow);
  std::uniform_real_distribution dist_y_narrow(min_y_narrow, max_y_narrow);

  for (int count_all = 100; count_all <= 100000; count_all += 500) {
    int count_in_space_wide = 0;
    int count_in_space_narrow = 0;

    for (int i = 0; i < count_all; i++) {
      double p_x = dist_x_wide(gen);
      double p_y = dist_y_wide(gen);

      if (isInCircle(p_x, p_y, x_1, y_1, r_1)
          && isInCircle(p_x, p_y, x_2, y_2, r_2)
          && isInCircle(p_x, p_y, x_3, y_3, r_3)) {
        count_in_space_wide++;
      }

      p_x = dist_x_narrow(gen);
      p_y = dist_y_narrow(gen);

      if (isInCircle(p_x, p_y, x_1, y_1, r_1)
          && isInCircle(p_x, p_y, x_2, y_2, r_2)
          && isInCircle(p_x, p_y, x_3, y_3, r_3)) {
        count_in_space_narrow++;
      }
    }
    double space_wide = count_in_space_wide / static_cast<double>(count_all) * real_area_wide;
    double space_narrow = count_in_space_narrow / static_cast<double>(count_all) * real_area_narrow;

    std::cout << count_all << " " << space_wide << " " << space_narrow << std::endl;
  }
}