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
#include <cstring>
#include <filesystem>
using std::function;

#include "lib/sorting.h"
#include "lib/dataset.h"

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
  constexpr static size_t max_sample_sz{1048576}; //!< Maximum sample size (2^20).
  int n_samples{33}; //!< The number of samples to collect.
  int n_runs{5};   //!< How many runs per average.
  std::vector<std::string> algorithms;
  std::string output_dir{"data"}; //!< Folder where the .csv files are written.
  size_type sample_step() {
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
  {"quick_insertion", sa::quick_insertion<value_type, Comparator>},
};

/// Comparison function for the test experiment.
constexpr bool compare(const value_type &a, const value_type &b) { return (a < b); }

void usage(std::string_view msg = "") {
  if (!msg.empty()) {
    std::cerr << msg << "\n\n";
  } 

  std::cout << "Usage: Algorithm Analysis [<options>]\n"
            << "  --samples n   Number of samples to collect.\n"
            << "  --runs n      Number of runs per average.\n"
            << "  --insertion    Run the insertion sort algorithm.\n"
            << "  --selection    Run the selection sort algorithm.\n"
            << "  --bubble       Run the bubble sort algorithm.\n"
            << "  --shell        Run the shell sort algorithm.\n"
            << "  --quick        Run the quick sort algorithm.\n"
            << "  --merge        Run the merge sort algorithm.\n"
            << "  --radix        Run the radix sort algorithm.\n"
            << "  --quick_insertion Run the quick sort + insertion sort algorithm.\n"
            << "  --output dir  Folder for the output .csv files (default: data).\n"
            << "  --help        Show this help screen.\n";
}

void validate_args(int argc, char *argv[], RunningOptions &opts) {
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "--samples") == 0) {
      if (i + 1 < argc) {
        try {
          opts.n_samples = std::stoi(argv[++i]);
          if (opts.n_samples < 2) {
            usage("Error: --samples option must be at least 2.");
            exit(EXIT_FAILURE);
          }
        } catch (const std::exception&) {
          usage("Error: --samples option requires a valid integer argument.");
          exit(EXIT_FAILURE);
        }
      } else {
        usage("Error: --samples option requires an argument.");
        exit(EXIT_FAILURE);
      }
    } else if (std::strcmp(argv[i], "--runs") == 0) {
      if (i + 1 < argc) {
        try {
          opts.n_runs = std::stoi(argv[++i]);
          if (opts.n_runs < 1) {
            usage("Error: --runs option must be a positive integer.");
            exit(EXIT_FAILURE);
          }
        } catch (const std::exception&) {
          usage("Error: --runs option requires a valid integer argument.");
          exit(EXIT_FAILURE);
        }
      } else {
        usage("Error: --runs option requires an argument.");
        exit(EXIT_FAILURE);
      }
    } else if (std::strcmp(argv[i], "--insertion") == 0) {
      opts.algorithms.push_back("insertion");
    } else if (std::strcmp(argv[i], "--selection") == 0) {
      opts.algorithms.push_back("selection");
    } else if (std::strcmp(argv[i], "--bubble") == 0) {
      opts.algorithms.push_back("bubble");
    } else if (std::strcmp(argv[i], "--shell") == 0) {
      opts.algorithms.push_back("shell");
    } else if (std::strcmp(argv[i], "--quick") == 0) {
      opts.algorithms.push_back("quick");
    } else if (std::strcmp(argv[i], "--merge") == 0) {
      opts.algorithms.push_back("merge");
    } else if (std::strcmp(argv[i], "--radix") == 0) {
      opts.algorithms.push_back("radix");
    } else if (std::strcmp(argv[i], "--quick_insertion") == 0) {
      opts.algorithms.push_back("quick_insertion");
    } else if (std::strcmp(argv[i], "--output") == 0) {
      if (i + 1 < argc) {
        opts.output_dir = argv[++i];
      } else {
        usage("Error: --output option requires a folder name.");
        exit(EXIT_FAILURE);
      }
    } else if (std::strcmp(argv[i], "--help") == 0) {
      usage();
      exit(EXIT_SUCCESS);
    } else {
      usage("Error: Unknown option: " + std::string(argv[i]));
      exit(EXIT_FAILURE);
    }
  }
}

//== The main function, entry point.
int main(int argc, char *argv[]) {
  std::ostringstream data_line;
  RunningOptions opts;
  validate_args(argc, argv, opts);
  std::vector<SortingAlgorithm> selected;

  for (size_t i = 0; i < algorithms.size(); ++i) {
    auto it = algorithms[i];
    bool chosen{opts.algorithms.empty()};
    for (size_t j = 0; j < opts.algorithms.size(); ++j) {
      if (opts.algorithms[j] == it.name) {
        chosen = true;
        break;
      }
    }
    if (chosen) {
      selected.push_back(it);
    }
  }

  DataSet<value_type> dataset{{NON_DECREASING, NON_INCREASING, ALL_RANDOM, SORTED_75, SORTED_50, SORTED_25}, RunningOptions::max_sample_sz};

  const std::filesystem::path data_dir{opts.output_dir};
  std::filesystem::create_directories(data_dir);

  // FOR EACH DATA SCENARIO DO...
  while (not dataset.has_ended()) {
    // Open the output file for this dataset sceneario.
    std::ofstream out_file{data_dir / (dataset.name() + ".csv")};
    out_file << "n";
    for (const auto &algorithm : selected) {
      out_file << ',' << algorithm.name;
    }
    out_file << '\n';

    // Sample step defines the increase in size for each new array.
    size_type sample_step{opts.sample_step()};
    // FOR EACH SAMPLE SIZE DO...
    for (auto ns{0}; ns < opts.n_samples; ++ns) {
      size_type sample_sz{static_cast<size_type>(RunningOptions::min_sample_sz) + ns * sample_step};
      dataset.prepare(sample_sz);
      data_line << sample_sz;
      // FOR EACH SORTING ALGORITHM DO...
      size_t i = 0;
      while (i < selected.size()) {
        // Reset the duration mean
        duration_t elapsed_time_mean{0.0};
        // Get a pointer to the algorithm to run in the list.
        auto algorithm = selected[i];
        // Run each algorithm 'n_run' times and calculate a sample avarage for
        // each dependent variable.
        // FOR EACH RUN DO...
        for (auto ct_run(0); ct_run < opts.n_runs; ++ct_run) {
          dataset.reset();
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
        auto elapsed_ms{std::chrono::duration<double, std::milli>(elapsed_time_mean).count()};
        data_line << ',' << std::fixed << std::setprecision(FormattingOptions::precision) << elapsed_ms;
        // Progress on the terminal, since a full run may take hours.
        std::cout << "[" << dataset.name() << "] n=" << sample_sz << ' '
                  << algorithm.name << ": " << std::fixed
                  << std::setprecision(FormattingOptions::precision)
                  << elapsed_ms << " ms" << std::endl;

        i++;
      }
      // DATA COLLECTION FOR THIS SAMPLE SIZE (ROW) ENDS HERE.
      // Send out data line to the output file. The flush writes it to disk
      // right away, so the data already collected is kept if the run is
      // interrupted.
      out_file << data_line.str() << '\n' << std::flush;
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
