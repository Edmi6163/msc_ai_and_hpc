#include <algorithm>
#include <chrono>
#include <cmath>
#include <functional>
#include <iostream>
#include <numeric>
#include <sched.h>
#include <thread>
#include <vector>

/**
 * @brief Wikipedia pseudocode for Mandelbrot
 *
 * @param px
 * @param py
 * @param width
 * @param height
 * @param max_iter
 * @return int
 */
int compute_pixel(int px, int py, int width, int height, int max_iter) {
  double x0 = (px / (double)width) * 2.47 - 2.00;
  double y0 = (py / (double)height) * 2.24 - 1.12;
  double x = 0.0, y = 0.0;
  int iter = 0;

  while (x * x + y * y < 2 * 2 && iter < max_iter) {
    double xtmp = x * x - y * y + x0;
    y = 2 * x * y + y0;
    x = xtmp;
    iter++;
  }
  return iter;
}

void worker(int tid, int num_threads, int width, int height, int max_iter,
            const std::string &mode, std::vector<int> &image,
            std::vector<double> &times, std::vector<int> &actual_cores) {
  actual_cores[tid] = sched_getcpu();
  auto t_start = std::chrono::steady_clock::now();
  if (mode == "block") {
    int rows_per_thread = height / num_threads;
    int remainder = height % num_threads;
    int y_start = tid * rows_per_thread + std::min(tid, remainder);
    int y_end = y_start + rows_per_thread + (tid < remainder ? 1 : 0);

    for (int y = y_start; y < y_end; ++y) {
      for (int x = 0; x < width; ++x) {
        image[y * width + x] = compute_pixel(x, y, width, height, max_iter);
      }
    }
  } else if (mode == "cyclic") {
    for (int y = tid; y < height; y += num_threads) {
      for (int x = 0; x < width; ++x) {
        image[y * width + x] = compute_pixel(x, y, width, height, max_iter);
      }
    }
  }
  auto t_end = std::chrono::steady_clock::now();
  times[tid] =
      std::chrono::duration<double, std::milli>(t_end - t_start).count();
}

int main(int argc, char *argv[]) {
  if (argc < 6) {
    std::cerr << "Usage: " << argv[0]
              << "W H max_iter block|cyclic numm_thread\n";
    return 1;
  }
  int width = std::stoi(argv[1]);
  int height = std::stoi(argv[2]);
  int max_iter = std::stoi(argv[3]);
  std::string mode = argv[4];
  int num_threads = std::stoi(argv[5]);

  std::vector<int> image(width * height);
  std::vector<double> times(num_threads, 0.0);
  std::vector<int> actual_cores(num_threads, -1);
  std::vector<std::thread> threads;

  auto wall_start = std::chrono::steady_clock::now();
  for (int i = 0; i < num_threads; ++i) {
    threads.emplace_back(worker, i, num_threads, width, height, max_iter, mode,
                         std::ref(image), std::ref(times),
                         std::ref(actual_cores));
  }
  for (auto &th : threads)
    th.join();
  auto wall_end = std::chrono::steady_clock::now();
  double wall_ms =
      std::chrono::duration<double, std::milli>(wall_end - wall_start).count();
  double mean = std::accumulate(times.begin(), times.end(), 0.0) / num_threads;
  double variance = 0.0;
  for (double t : times)
    variance += (t - mean) * (t - mean);
  variance /= num_threads;
  double max_t = *std::max_element(times.begin(), times.end());

  std::cout << "mode=" << mode << " threads=" << num_threads
            << " wall_ms=" << wall_ms << " mean_ms=" << mean
            << " var_ms2=" << variance << " std_ms=" << std::sqrt(variance)
            << " imbalance=" << (max_t / mean) << "\n";

  for (int i = 0; i < num_threads; ++i) {
    std::cout << " T" << i << "(core " << actual_cores[i] << "): " << times[i]
              << "ms\n";
  }
}