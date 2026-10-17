/*!
 * Several types of sorting algorithms that work on a data range.
 * @author Jônatas Soares
 * @date October 16th, 2026.
 * @file sorting.h
 */

#ifndef SORTING_H
#define SORTING_H

#include <sstream>
using std::ostringstream;
#include <iterator>
using std::next;
using std::prev;
using std::ostream_iterator;
#include <functional>
using std::function;
using std::less;
#include <vector>
using std::vector;
#include <array>
using std::array;
#include <algorithm>
using std::copy;
using std::swap;
using std::for_each;
using std::max_element;
#include <cmath>
using std::pow;
#include <string>
using std::string;
using std::to_string;

/*
 * All algorithms in this file share the SAME signature:
 *
 *     void name(DataType *first, DataType *last, Compare cmp);
 *
 * - They sort the range [first, last): `first` points to the 1st element and
 *   `last` points to the position JUST PAST the last one (not a valid element).
 * - `cmp(a, b)` returns `true` if `a` must come before `b` (i.e., a < b).
 *   It must be a STRICT order (`<`, never `<=`).
 * - They sort "in place": the result is left in the range they received.
 *
 * The common signature allows main.cpp to store all algorithms in a list and
 * call each one the same way (section 5.1 of the project description).
 */
namespace sa { // sa = sorting algorithms
/// Prints out the range to a string and returns it to the client.
template <typename FwrdIt> std::string to_string(FwrdIt first, FwrdIt last) {
  std::ostringstream oss;
  oss << "[ ";
  while (first != last) {
    oss << *first++ << " ";
  }
  oss << "]";
  return oss.str();
}

//{{{ RADIX SORT
/*!
 * This function implements the Radix Sorting Algorithm based on the **less
 * significant digit** (LSD).
 *
 * Idea: instead of comparing elements, it sorts by looking at one DIGIT at a
 * time, from the least significant (units) to the most significant. In each
 * pass, values are distributed into 10 buckets (one per digit, 0 to 9) and
 * then collected back in order, from bucket 0 to bucket 9.
 *
 * Why it works: each pass is STABLE (first in a bucket, first out). Thus, the
 * order obtained from the previous digits is preserved among values that tie
 * on the current digit.
 *
 * Example with [ 21 13 12 ]:
 *   - 1st pass (units): buckets 1:[21] 2:[12] 3:[13] -> [ 21 12 13 ]
 *   - 2nd pass (tens):  buckets 1:[12 13] 2:[21]     -> [ 12 13 21 ]
 *
 * Complexity: O(d * n) in all cases, where d = number of digits of the
 * largest value. It does not depend on how the data is organized.
 * Stable: yes. Extra memory: O(n) (the buckets hold all values).
 *
 * @note There is no need for a comparison function to be passed as argument.
 * @note Works only with NON-NEGATIVE integers (in this project the type is
 * `unsigned long`).
 *
 * @param first Pointer/iterator to the beginning of the range we wish to sort.
 * @param last Pointer/iterator to the location just past the last valid value
 * of the range we wish to sort.
 * @tparam DataType Integer type of the elements in the range.
 * @tparam Comparator A Comparator type function tha returns true if first
 * argument is less than the second argument (unused; it exists only to keep
 * the same signature as the other algorithms).
 */
template <typename DataType, typename Comparator>
void radix(DataType *first, DataType *last, Comparator /*unused*/) {
  // Empty range: nothing to sort (and there is no "largest element" to find).
  if (first == last) {
    return;
  }
  // [1] Determine how many digits the largest integer in the incoming range
  // has.
  // Divide by 10 until it reaches zero, counting the divisions.
  // E.g.: 123 -> 12 -> 1 -> 0 = 3 digits.
  auto largest{*std::max_element(first, last)};
  size_t n_digits{0};
  do {
    ++n_digits;
    largest /= 10;
  } while (largest > 0);
  DataType divisor{1}; // 1, 10, 100, ... selects the i-th digit
  // [2] Traverse the entire range 'n_digits' times, from the less significant
  // to the most significant (i.e. from left to right).
  for (size_t i{0}; i < n_digits; ++i) {
    // [a]=== Buckets creation.
    // We create the 10 buckets each iteration so that they start empty every
    // time through.
    std::array<std::vector<DataType>, 10> buckets;

    // [b]=== Range traversal and values distriburion into buckets.
    // For each value of the range we need to examine i-th less significant
    // digit so that we can assign the value to the corresponding bucket.
    // (value / divisor) % 10 isolates the current digit; the value goes to the
    // END of that digit's bucket (push_back keeps the pass stable).
    std::for_each(first, last, [&](const DataType &value) {
      buckets[(value / divisor) % 10].push_back(value);
    });

    // ==============================================================
    // What the for_each above does is:
    // --------------------------------------------------------------
    // Assuming value=123 and that the largest number in the collection has 4
    // digits. 1st pass: 123/1 = 123; 123 % 10 = 3. buckets[3].push_back(123).
    // 2nd pass: 123/10 = 12; 12 % 10 = 2.  buckets[2].push_back(123).
    // 3rd pass: 123/100 = 1; 1 % 10 = 1.   buckets[1].push_back(123).
    // 4th pass: 123/1000 = 0; 0 % 10 = 0.  buckets[0].push_back(123).

    // [c]=== Reverse movement from buckets back into range.
    // At the end of the traversal, we copy all values from the buckets
    // back to the original range. They naturally come in ascending order
    // considering the current i-th digit.
    // Points to the location in memory where the values should be copied to.
    // For each bucket...
    // ... copy the bucket's stored values back into the range, and
    // ...at the same time, update the destination pointer for the next
    // iteration.
    // (std::copy returns the position just past the last copied value, which
    // is exactly where the next bucket must start.)
    auto dest{first};
    for (const auto &bucket : buckets) {
      dest = std::copy(bucket.begin(), bucket.end(), dest);
    }
    divisor *= 10; // Next digit.
  } // for to traverse the digits.
}
//}}} RADIX SORT

//{{{ INSERTION SORT
/*!
 * Implementation of the Insertion Sort algorithm.
 *
 * Idea: keeps an already sorted part on the left, [first, runner), and
 * inserts each new element (*runner) into its correct position in that part,
 * shifting the larger ones to the right. It is like sorting playing cards in
 * your hand. The inner loop is the same as in the `insert_in_sorted` exercise.
 *
 * Example with [ 5 2 4 1 ]:
 *   [5] 2 4 1 -> [2 5] 4 1 -> [2 4 5] 1 -> [1 2 4 5]
 *
 * Complexity:
 * - Best case O(n): already sorted array (the inner loop never moves).
 * - Average and worst case O(n^2): the worst case is an array in reverse
 *   order (every element walks all the way to the beginning).
 * Stable: yes. Extra memory: O(1).
 *
 * @param first Pointer to the first element of the range.
 * @param last Pointer to the position just past the last element.
 * @param cmp Returns `true` if the 1st argument is less than the 2nd.
 * @tparam DataType Type of the elements.
 * @tparam Compare Type of the comparison function.
 */
template <typename DataType, typename Compare>
void insertion(DataType *first, DataType *last, Compare cmp) {
  // [first, runner) is the sorted part; insert *runner into it (insert_in_sorted).
  for (auto runner{first}; runner != last; ++runner) {
    auto val{*runner}; // Copy: runner's position will be overwritten by the shifting.
    auto it{runner};   // `it` marks the "hole" where val may be placed.
    // While there is someone on the left and it is greater than val...
    while (it > first and cmp(val, *(it - 1))) { // Compare with the previous one
      *it = *(it - 1); // Shift the previous one a position to the right
      --it;            // walk to the left
    }
    *it = val; // Found the spot: nobody on the left is greater than val.
  }
}
//}}} INSERTION SORT

//{{{ SELECTION SORT
/*!
 * Returns the first occurrence of the smallest element in [first, last).
 *
 * Traverses the range once, keeping the position of the smallest seen so far.
 * Since `cmp` is strict, in case of a tie it keeps the first one found.
 *
 * @note Assumes a non-empty range.
 * @return Pointer to the smallest element of the range.
 */
template <typename DataType, typename Compare>
DataType *first_smallest(DataType *first, DataType *last, Compare cmp) {
  auto smallest{first}; // Initial candidate: the first element.
  while (first != last) {
    if (cmp(*first, *smallest)) { // Found something smaller than the candidate?
      smallest = first;
    }
    ++first;
  }
  return smallest;
}

/*!
 * Implementation of the Selection Sort algorithm.
 *
 * Idea: splits the range into [first, runner), already sorted, and
 * [runner, last), not sorted. At each step it SELECTS the smallest element of
 * the unsorted part and swaps it with *runner, so the sorted part grows by one.
 *
 * Example with [ 5 2 4 1 ]:
 *   min=1 -> [1] 2 4 5 ; min=2 -> [1 2] 4 5 ; min=4 -> [1 2 4] 5
 *
 * Complexity: Θ(n^2) in ALL cases, even with an already sorted array, because
 * the search for the smallest always scans the whole unsorted part.
 * On the other hand, it performs at most n swaps.
 * Stable: no (a swap may move an element past another equal one).
 * Extra memory: O(1).
 *
 * @param first Pointer to the first element of the range.
 * @param last Pointer to the position just past the last element.
 * @param cmp Returns `true` if the 1st argument is less than the 2nd.
 * @tparam DataType Type of the elements.
 * @tparam Compare Type of the comparison function.
 */
template <typename DataType, typename Compare>
void selection(DataType *first, DataType *last, Compare cmp) {
  auto runner{first}; // Beginning of the UNSORTED part.
  while (runner != last) {
    // Find the smallest element in the unsorted range: [runner, last)
    auto smallest = first_smallest(runner, last, cmp);
    // Swap the current smallest with the first element of the unsorted range.
    std::swap(*runner, *smallest);
    // Move the runner forward, shrinking the unsorted range
    ++runner;
  }
}
//}}} SELECTION SORT

//{{{ BUBBLE SORT
/*!
 * Implementation of the Bubble Sort algorithm.
 *
 * Idea: traverses the range comparing NEIGHBORS and swapping those that are
 * out of order. On each pass, the largest element still out of place
 * "bubbles up" to the end of the range. Repeats until a whole pass makes no
 * swap at all.
 *
 * Example with [ 5 2 4 1 ], 1st pass:
 *   [2 5 4 1] -> [2 4 5 1] -> [2 4 1 5]   (the 5 reached the end)
 *
 * Complexity:
 * - Best case O(n): already sorted array (the 1st pass swaps nothing and
 *   `swapped == false` stops the algorithm).
 * - Average and worst case O(n^2): the worst case is an array in reverse order.
 * Stable: yes (it only swaps when the right one is STRICTLY smaller).
 * Extra memory: O(1).
 *
 * @param first Pointer to the first element of the range.
 * @param last Pointer to the position just past the last element.
 * @param cmp Returns `true` if the 1st argument is less than the 2nd.
 * @tparam DataType Type of the elements.
 * @tparam Compare Type of the comparison function.
 */
template <typename DataType, typename Compare>
void bubble(DataType *first, DataType *last, Compare cmp) {
  // Empty range: without this, std::next(runner) would go past `last`.
  if (first == last) {
    return;
  }
  bool swapped{false}; // Was there any swap in the current pass?
  do {
    swapped = false; // At first, no swap has been made
    // On each pass the largest element "bubbles up" to the end of the range.
    // Compare each pair of neighbors (*runner, *next(runner)).
    for (auto runner{first}; std::next(runner) != last; ++runner) {
      if (cmp(*std::next(runner), *runner)) { // Is the right neighbor smaller?
        std::swap(*runner, *std::next(runner));
        swapped = true;
      }
    }
    // The last one is already in its final position. Shrinking the range
    // avoids comparing the final part again, since it is already sorted.
    --last;
    // Stop when a pass made no swaps (already sorted) or when only one
    // element is left.
  } while (swapped and first != last);
}
//}}} BUBBLE SORT

//{{{ SHELL SORT
/*!
 * Implementation of the Shell Sort algorithm.
 *
 * Idea: it is an insertion sort that compares elements at a distance `gap`
 * instead of neighbors. With a large gap, elements make long "jumps" and get
 * close to their final position quickly. The gap shrinks every round (n/2,
 * n/4, ..., 1). In the last round (gap == 1) it is exactly the insertion sort,
 * but the array is already almost sorted, which is insertion's best case.
 *
 * Example with [ 5 2 4 1 ] (n = 4):
 *   gap 2: compares positions (0,2) and (1,3) -> [ 4 1 5 2 ]
 *   gap 1: regular insertion sort             -> [ 1 2 4 5 ]
 *
 * Complexity: depends on the gap sequence. With n/2, n/4, ..., 1 the worst
 * case is O(n^2), but in practice it is much faster than insertion, selection
 * and bubble. Best case O(n log n) (already sorted array).
 * Stable: no (the jumps may move an element past another equal one).
 * Extra memory: O(1).
 *
 * @param first Pointer to the first element of the range.
 * @param last Pointer to the position just past the last element.
 * @param cmp Returns `true` if the 1st argument is less than the 2nd.
 * @tparam DataType Type of the elements.
 * @tparam Compare Type of the comparison function.
 */
template <typename DataType, typename Compare>
void shell(DataType *first, DataType *last, Compare cmp) {
  // It is an insertion sort that compares elements at a distance `gap`.
  // The gap starts at n/2 and is halved every round; with gap == 1 it
  // becomes the regular insertion sort, but with the array almost sorted.
  auto n{std::distance(first, last)};
  for (auto gap{n / 2}; gap > 0; gap /= 2) {
    // Insertion sort "with jumps": same as `insertion`, replacing 1 with gap.
    for (auto runner{first + gap}; runner != last; ++runner) {
      auto val{*runner}; // Copy: runner's position will be overwritten by the shifting.
      auto it{runner};
      // `it - first >= gap` ensures there is an element `gap` positions behind.
      while (it - first >= gap and cmp(val, *(it - gap))) { // Compare with the one `gap` behind
        *it = *(it - gap); // Shift the one behind `gap` positions forward
        it -= gap;         // walk `gap` positions to the left
      }
      *it = val;
    }
  }
}
//}}} SHELL SORT

//{{{ MERGE SORT
/*!
 * Merges the two sorted halves [first, mid) and [mid, last), leaving the
 * whole range [first, last) sorted.
 *
 * It works like merging two sorted piles of cards: look at the top card of
 * each pile, take the smaller one and repeat until one pile runs out.
 *
 * Example: [ 2 5 | 1 4 ] -> takes 1, 2, 4, 5 -> [ 1 2 4 5 ]
 *
 * Complexity: O(n), with n = last - first. Extra memory: O(n/2) (copy of the
 * left half).
 *
 * @param first Beginning of the left half.
 * @param mid End of the left half and beginning of the right half.
 * @param last End of the right half.
 * @param cmp Returns `true` if the 1st argument is less than the 2nd.
 */
template <typename DataType, typename Compare>
void merge_halves(DataType *first, DataType *mid, DataType *last, Compare cmp) {
  // Copy of the left half; the right half can stay in place, because the
  // writing position (out) never overtakes the reading of the right (right).
  // (If the left half were not copied, writing to `out` would overwrite left
  // values that have not been read yet.)
  std::vector<DataType> left(first, mid);
  auto l{left.begin()}; // Next element of the left half (in the copy).
  auto right{mid};      // Next element of the right half (in the range itself).
  auto out{first};      // Where the next smallest will be written.
  // While both halves have elements, write the smaller of the two.
  while (l != left.end() and right != last) {
    if (cmp(*right, *l)) { // Take from the right only if it is smaller (keeps stability)
      *out++ = *right++;
    } else {
      *out++ = *l++;
    }
  }
  // Leftovers from the left half; leftovers from the right are already in place.
  std::copy(l, left.end(), out);
}

/*!
 * Implementation of the Merge Sort algorithm.
 *
 * Idea (divide and conquer):
 *   1. DIVIDE the range in half;
 *   2. SORT each half recursively;
 *   3. MERGE the two sorted halves with `merge_halves`.
 * A range with 0 or 1 element is already sorted (base case).
 *
 * Example with [ 5 2 4 1 ]:
 *   divide: [5 2] [4 1] -> [5] [2] [4] [1]
 *   merge:  [2 5] [1 4] -> [1 2 4 5]
 *
 * Complexity: O(n log n) in ALL cases (log n levels of division, O(n) of
 * merging work on each level). It does not depend on how the data is
 * organized.
 * Stable: yes. Extra memory: O(n) (copies made in `merge_halves`).
 *
 * @param first Pointer to the first element of the range.
 * @param last Pointer to the position just past the last element.
 * @param cmp Returns `true` if the 1st argument is less than the 2nd.
 * @tparam DataType Type of the elements.
 * @tparam Compare Type of the comparison function.
 */
template <typename DataType, typename Compare>
void merge(DataType *first, DataType *last, Compare cmp) {
  // Recursion base case: 0 or 1 element, already sorted.
  if (std::distance(first, last) <= 1) {
    return;
  }
  auto mid{first + (last - first) / 2}; // Middle of the range.
  merge(first, mid, cmp);  // Sort the left half
  merge(mid, last, cmp);   // Sort the right half
  merge_halves(first, mid, last, cmp); // Merge both halves
}
//}}} MERGE SORT

//{{{ QUICK SORT
/*!
 * Reorders [first, last) so that the elements **less** than the pivot come
 * before it, and the greater or equal ones come after it.
 *
 * Uses two pointers:
 * - `fast` walks through the range examining each element;
 * - `slow` marks where the next element less than the pivot must be placed.
 * Invariant: [first, slow) only holds elements less than the pivot and
 * [slow, fast) only holds elements greater than or equal to it.
 * At the end, the pivot is swapped with *slow and sits between the two parts,
 * in its final position.
 *
 * Example with [ 5 2 4 1 3 ] (pivot = 3, the last one):
 *   elements less than 3 go to the beginning -> [ 2 1 | 3 | 5 4 ]
 *
 * @note Assumes the pivot is the last element of the range.
 * @note The `last` parameter is not used (the loop goes up to `pivot`); it is
 * kept to follow the same [first, last) format of the other functions.
 * @return Pointer to the new position of the pivot.
 */
template <typename DataType, typename Compare>
DataType *partition(DataType *first, DataType *last, DataType *pivot,
                    Compare comp) {
  auto fast{first};
  auto slow{first};
  while (fast != pivot) {
    if (comp(*fast, *pivot)) {   // Is *fast less than the pivot?
      std::swap(*slow, *fast);   // send it to the "less than" part
      ++slow;                    // and the "less than" part grows
    }
    ++fast;
  }
  std::swap(*pivot, *slow); // The pivot goes to the middle, between both parts.
  return slow; // returns the position of the element at slow
}

/*!
 * Finds the median among the first, the middle and the last elements of the
 * range and places it in the last position, to be used as the pivot by
 * `partition`. Avoids the O(n^2) worst case on sorted or reversed arrays.
 *
 * Why it is needed: if the pivot were always the last element, in an already
 * sorted (or reversed) array it would always be the largest (or the smallest).
 * The partition would leave n-1 elements on one side and 0 on the other,
 * producing n recursive calls and overflowing the stack (section 5.6 of the
 * project description). The median of three values is never the largest nor
 * the smallest of them, which balances the partition.
 *
 * How it decides: compares first with last and then with median to find out
 * which of the three is the largest. The median is then the larger of the
 * other two.
 *
 * @note Assumes a non-empty range.
 */
template <typename DataType, typename Compare>
void median_of_3(DataType *first, DataType *last, Compare comp) {
  auto back{std::prev(last)};               // last valid element
  auto median{first + (last - first) / 2};  // middle element

  if (comp(*back, *first)) {     // first > last
    if (comp(*median, *first)) { // first is the largest -> median is the larger of median and last
      if (comp(*back, *median)) {
        std::swap(*median, *back);
      } // otherwise last is already the median
    } else { // median >= first > last -> first is the median
      std::swap(*first, *back);
    }
  } else {                       // first <= last
    if (comp(*median, *back)) {  // last is the largest -> median is the larger of first and median
      if (comp(*median, *first)) {
        std::swap(*first, *back);
      } else {
        std::swap(*median, *back);
      }
    } // otherwise median >= last >= first -> last is already the median
  }
}

/*!
 * Quick sort implementation.
 *
 * Idea (divide and conquer):
 *   1. choose a pivot (median of 3, placed at the end of the range);
 *   2. PARTITION: less than the pivot on the left, greater or equal on the
 *      right; the pivot ends up in its final position;
 *   3. recursively sort the left part and the right part.
 * Unlike merge sort, the heavy work is done BEFORE the recursion (in the
 * partition) and there is no merging step.
 *
 * Example with [ 5 2 4 1 3 ]:
 *   pivot 3 -> [ 2 1 ] 3 [ 5 4 ] -> sort each side -> [ 1 2 3 4 5 ]
 *
 * Complexity:
 * - Best and average case O(n log n): balanced partitions.
 * - Worst case O(n^2): always unbalanced partitions. The median of 3 avoids
 *   this on sorted and reversed arrays.
 * Stable: no. Extra memory: O(log n) on average (recursion stack).
 *
 * @param first Pointer to the first element of the range.
 * @param last Pointer to the position just past the last element.
 * @param comp Returns `true` if the 1st argument is less than the 2nd.
 * @tparam DataType Type of the elements.
 * @tparam Compare Type of the comparison function.
 */
template <typename DataType, typename Compare>
void quick(DataType *first, DataType *last, Compare comp) {
  // Recursion base case: 0 or 1 element to sort,
  // in this case there is nothing to do, it is already sorted.
  if (std::distance(first, last) <= 1) {
    return;
  }
  median_of_3(first, last, comp); // the median goes to the end and becomes the pivot
  auto pivot = partition(first, last, std::prev(last), comp);
  // The pivot is already in place; both of its sides still need sorting.
  quick(first, pivot, comp);           // "less than" side: [first, pivot)
  quick(std::next(pivot), last, comp); // "greater or equal" side: (pivot, last)
}

/*!
 * QuickInsertionSort: quick sort combined with insertion sort.
 *
 * Idea: same as `quick`, with ONE difference in the base case. When the
 * sub-range has `M` elements or fewer, instead of dividing it further, it is
 * sorted by `insertion`.
 *
 * Why it may be faster: near the end of the recursion, quick sort makes many
 * calls on tiny ranges, and each one pays for the median, the partition and
 * the function call itself. For small ranges, insertion sort has a very low
 * fixed cost and finishes faster, even though it is O(n^2). If `M` is too
 * large, however, insertion's O(n^2) starts to dominate.
 * Finding the "ideal" `M` is question (h) of section 6 of the project
 * description.
 *
 * `M` is a fixed constant inside the function: change its value manually and
 * recompile to test another `M`. With M = 1 it behaves exactly like `quick`.
 *
 * Complexity: the same as `quick` (O(n log n) average, O(n^2) worst case). The
 * difference is in the constant factor, i.e., in the measured running time.
 * Stable: no. Extra memory: O(log n) on average (recursion stack).
 *
 * @param first Pointer to the first element of the range.
 * @param last Pointer to the position just past the last element.
 * @param comp Returns `true` if the 1st argument is less than the 2nd.
 * @tparam DataType Type of the elements.
 * @tparam Compare Type of the comparison function.
 */
template <typename DataType, typename Compare>
void quick_insertion(DataType *first, DataType *last, Compare comp) {
  // Maximum sub-range size sorted by insertion sort. Change it manually.
  constexpr std::ptrdiff_t M{10};

  // Base case: small sub-range (<= M elements), insertion sort handles it.
  // It also covers 0 or 1 element, where insertion does nothing.
  if (std::distance(first, last) <= M) {
    insertion(first, last, comp);
    return;
  }
  // The rest is exactly the same as `quick`.
  median_of_3(first, last, comp); // the median goes to the end and becomes the pivot
  auto pivot = partition(first, last, std::prev(last), comp);
  quick_insertion(first, pivot, comp);           // "less than" side
  quick_insertion(std::next(pivot), last, comp); // "greater or equal" side
}
//}}} QUICK SORT
}; // namespace sa
#endif // SORTING_H
