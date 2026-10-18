#ifndef DATASET_H
#define DATASET_H

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <initializer_list>
#include <numeric>
#include <random>
#include <string>
#include <vector>

enum scenario {
  NON_DECREASING,     //!< Elements in non-decreasing order.
  NON_INCREASING,     //!< Elements in non-increasing order.
  ALL_RANDOM,         //!< 100% random elements.
  SORTED_75,          //!< 75% of the elements in their final position.
  SORTED_50,          //!< 50% of the elements in their final position.
  SORTED_25,          //!< 25% of the elements in their final position.
};

template <typename T> struct DataSet {
  std::vector<scenario> m_scenarios;
  std::size_t m_current{0};
  std::size_t m_size{0};
  std::vector<T> m_backup;
  std::vector<T> m_data;
  std::mt19937 m_rng;

  DataSet(std::initializer_list<scenario> scenarios, std::size_t max_size = 1048576): m_scenarios(scenarios), m_backup(max_size), m_data(max_size) {
    if (m_scenarios.empty()) {
      m_scenarios = {NON_DECREASING, NON_INCREASING, ALL_RANDOM, SORTED_75, SORTED_50, SORTED_25};
    }
  }

  bool has_ended() { 
    return m_current >= m_scenarios.size(); 
  }

  void next() {
    ++m_current;
    m_size = 0;
  }

  scenario current() { 
    return m_scenarios[m_current]; 
  }

  std::string name() {
    if (current() == NON_DECREASING) {
      return "non_decreasing";
    } else if (current() == NON_INCREASING) {
      return "non_increasing";
    } else if (current() == ALL_RANDOM) {
      return "all_random";
    } else if (current() == SORTED_75) {
      return "sorted_75";
    } else if (current() == SORTED_50) {
      return "sorted_50";
    } else if (current() == SORTED_25) {
      return "sorted_25";
    }
  }

  std::size_t size() { 
    return m_size; 
  }

  void prepare(std::size_t n) {
    m_size = n;
    auto first{m_backup.begin()};
    auto last{m_backup.begin() + m_size};
    std::uniform_int_distribution<T> dist(10000000, 99999999);
    for (std::size_t i{0}; i < m_size; ++i) {
      m_backup[i] = dist(m_rng);
    }

    if (current() == NON_DECREASING) {
      std::sort(first, last);
    } else if (current() == NON_INCREASING) {
      std::sort(first, last, std::greater<T>());
    } else if (current() == SORTED_75) {
      partially_sort(0.75);
    } else if (current() == SORTED_50) {
      partially_sort(0.50);
    } else if (current() == SORTED_25) {
      partially_sort(0.25);
    }
    reset();
  }

  void reset() {
    std::copy(m_backup.begin(), m_backup.begin() + m_size, m_data.begin());
  }

  T *begin_data() { return m_data.data(); }
  T *end_data() { return m_data.data() + m_size; }

  void partially_sort(double in_place) {
    auto first{m_backup.begin()};
    std::sort(first, first + m_size);

    std::vector<std::size_t> idx(m_size);
    for (std::size_t i{0}; i < m_size; ++i) {
      idx[i] = i;
    }
    std::shuffle(idx.begin(), idx.end(), m_rng);

    auto p{static_cast<std::size_t>(std::ceil((1.0 - in_place) * m_size))};
    for (std::size_t i{0}; i + 1 < p && i + 1 < m_size; i = i + 2) {
      std::swap(first[idx[i]], first[idx[i + 1]]);
    }
  }
};

#endif