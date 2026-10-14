/*!
 * @file main.cpp
 * Benchmarking suit to compare sorting algorithms under various situations.
 */

#include <algorithm>
#include <cassert>
#include <chrono>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using std::function;

#include "lib/sorting.h"

//== ALIASES

/// Data type we are working with.
using value_type = unsigned long;
/// Size type.
using size_type = long int;
/// Comparator alias (necessary to create a SortingCollection object).
using Comparator = std::function<bool(const value_type &, const value_type &)>;
/// Alias for duration measurement.
using duration_t = std::chrono::duration<double>;

//== FUNCTION IMPLEMENTATION.

/// Print time difference in an humam readable form.
void print_diff(const std::chrono::time_point<std::chrono::steady_clock> &start,
                const std::chrono::time_point<std::chrono::steady_clock> &end) {
  auto diff = end - start;
  // Milliseconds (10^-3)
  std::cout << "\t\t>>> "
            << std::chrono::duration<double, std::milli>(diff).count() << " ms"
            << '\n';
  // Nanoseconds (10^-9)
  std::cout << "\t\t>>> "
            << std::chrono::duration<double, std::nano>(diff).count() << " ns"
            << '\n';
  // Seconds
  auto diff_sec = std::chrono::duration_cast<std::chrono::seconds>(diff);
  std::cout << "\t\t>>> " << diff_sec.count() << " s" << '\n';
}

/// The running options
struct RunningOptions {
  constexpr static size_t min_sample_sz{256};     //!< Minimum sample size.
  constexpr static size_t max_sample_sz{1048576}; //!< Maximum sample size.
  constexpr static int n_samples{33}; //!< The number of samples to collect.
  constexpr static short n_runs{5};   //!< How many runs per average.
  /// Returns the sample size step, based on the `[min,max]` sample sizes and #
  /// of samples.
  static size_type sample_step() {
    return static_cast<float>(max_sample_sz - min_sample_sz) / (n_samples - 1);
  }
};

/// Output formatting options.
struct FormattingOptions {
  constexpr static short field_width{10}; //!< Width of the data field.
  constexpr static short precision{3};    //!< Digits length.
};

struct SortingAlgorithm {
  std::string name;
  std::function<void(value_type *, value_type *, Comparator)> fn;
};

std::vector<SortingAlgorithm> algorithms{
  {"insertion", sa::insertion<value_type, Comparator>},
  {"selection", sa::selection<value_type, Comparator>},
  {"bubble",    sa::bubble<value_type, Comparator>},
  {"shell",     sa::shell<value_type, Comparator>},
  {"quick",     sa::quick<value_type, Comparator>},
  {"merge",     sa::merge<value_type, Comparator>},
  {"radix",     sa::radix<value_type, Comparator>},
};

/// Comparison function for the test experiment.
constexpr bool compare(const value_type &a, const value_type &b) { return (a < b); }

//== The main function, entry point.
int main(int argc, char *argv[]) {
  std::ostringstream data_line;
  // TODO: Create DataSets here.
  DataSet<value_type> dataset{ALL_RANDOM, SORTED_25};

  // FOR EACH DATA SCENARIO DO...
  while (not dataset.has_ended()) {
    // Open the output file for this dataset sceneario.
    // TODO... out_file

    // Sample step defines the increase in size for each new array.
    size_type sample_step{RunningOptions::sample_step()};
    // FOR EACH SAMPLE SIZE DO...
    for (auto ns{0}; ns < RunningOptions::n_samples; ++ns) {
      // FOR EACH SORTING ALGORITHM DO...
      value_type i = 0;
      while (i < algorithms.size()) {
        // Reset the duration mean
        duration_t elapsed_time_mean{0.0};
        // Get a pointer to the algorithm to run in the list.
        auto algorithm = algorithms[i];
        // Run each algorithm 'n_run' times and calculate a sample avarage for
        // each dependent variable.
        // FOR EACH RUN DO...
        for (auto ct_run(0); ct_run < RunningOptions::n_runs; ++ct_run) {
          auto start = std::chrono::steady_clock::now();
          //================================================================================
          algorithm.fn(dataset.begin_data(), dataset.end_data(), compare);
          //================================================================================
          auto end = std::chrono::steady_clock::now();
          auto diff(end - start);
          // -------------------------------------------------------------------------------
          // Calculating a running sample average.
          elapsed_time_mean =
              elapsed_time_mean +
              (diff - elapsed_time_mean) / static_cast<double>(ct_run + 1);
        }
        // TODO: Store the formatted elapsed time in the data line information.
        data_line << std::chrono::duration<double, std::milli>(
            elapsed_time_mean.count());

        i++;
      }
      // DATA COLLECTION FOR THIS SAMPLE SIZE (ROW) ENDS HERE.
      // Send out data line to the output file.
      out_file << data_line.str() << '\n';
      // Reset dataline for the next row (sample size).
      data_line.str("");
    }
    // Go to the next active scenario.
    dataset.next();
    // Close the file corresponding to this dataset.
    out_file.close();
  } // Loop data scenarios.

  return EXIT_SUCCESS;
}
