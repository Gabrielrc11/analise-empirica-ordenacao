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
 * @note There is no need for a comparison function to be passed as argument.
 *
 * @param first Pointer/iterator to the beginning of the range we wish to sort.
 * @param last Pointer/iterator to the location just past the last valid value
 * of the range we wish to sort.
 * @tparam FwrdIt A forward iterator to the range we need to sort.
 * @tparam Comparator A Comparator type function tha returns true if first
 * argument is less than the second argument.
 */
template <typename DataType, typename Comparator>
void radix(DataType *first, DataType *last, Comparator /*unused*/) {
  if (first == last) {
    return;
  }
  // [1] Determine how many digits the largest integer in the incoming range
  // has.
  auto largest{*std::max_element(first, last)};
  size_t n_digits{0};
  do {
    ++n_digits;
    largest /= 10;
  } while (largest > 0);
  DataType divisor{1}; // 1, 10, 100, ... seleciona o i-ésimo dígito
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
    auto dest{first};
    for (const auto &bucket : buckets) {
      dest = std::copy(bucket.begin(), bucket.end(), dest);
    }
    divisor *= 10; // Próximo dígito.
  } // for to traverse the digits.
}
//}}} RADIX SORT

//{{{ INSERTION SORT
/// Implementation of the Insertion Sort algorithm.
template <typename DataType, typename Compare>
void insertion(DataType *first, DataType *last, Compare cmp) {
  // [first, runner) é a parte já ordenada; insere *runner nela (insert_in_sorted).
  for (auto runner{first}; runner != last; ++runner) {
    auto val{*runner}; // Cópia: a posição de runner será sobrescrita no deslocamento.
    auto it{runner};
    while (it > first and cmp(val, *(it - 1))) { // Compara com o anterior
      *it = *(it - 1); // Desloca o anterior uma casa para a direita
      --it;            // anda pra esquerda
    }
    *it = val;
  }
}
//}}} INSERTION SORT

//{{{ SELECTION SORT
/// Retorna a primeira ocorrência do menor elemento em [first, last).
template <typename DataType, typename Compare>
DataType *first_smallest(DataType *first, DataType *last, Compare cmp) {
  auto smallest{first};
  while (first != last) {
    if (cmp(*first, *smallest)) {
      smallest = first;
    }
    ++first;
  }
  return smallest;
}

template <typename DataType, typename Compare>
void selection(DataType *first, DataType *last, Compare cmp) {
  auto runner{first};
  while (runner != last) {
    // Procurar o menor elemento no range dos não ordenados: [runner, last)
    auto smallest = first_smallest(runner, last, cmp);
    // Troca o menor atual com o primeiro elemento do range dos não ordenados.
    std::swap(*runner, *smallest);
    // Avançar o runner, reduzindo intervalo dos não-ordenados
    ++runner;
  }
}
//}}} SELECTION SORT

//{{{ BUBBLE SORT
template <typename DataType, typename Compare>
void bubble(DataType *first, DataType *last, Compare cmp) {
  if (first == last) {
    return;
  }
  bool swapped{false};
  do {
    swapped = false; // De início nenhuma troca é realizada
    // A cada passada o maior elemento "borbulha" para o fim do range.
    for (auto runner{first}; std::next(runner) != last; ++runner) {
      if (cmp(*std::next(runner), *runner)) {
        std::swap(*runner, *std::next(runner));
        swapped = true;
      }
    }
    --last; // O último já está na posição definitiva.
  } while (swapped and first != last);
}
//}}} BUBBLE SORT

//{{{ SHELL SORT
template <typename DataType, typename Compare>
void shell(DataType *first, DataType *last, Compare cmp) {
  // É um insertion sort que compara elementos a uma distância `gap`.
  // O gap começa em n/2 e cai pela metade a cada rodada; com gap == 1
  // ele vira o insertion sort normal, mas com o vetor já quase ordenado.
  auto n{std::distance(first, last)};
  for (auto gap{n / 2}; gap > 0; gap /= 2) {
    for (auto runner{first + gap}; runner != last; ++runner) {
      auto val{*runner}; // Cópia: a posição de runner será sobrescrita no deslocamento.
      auto it{runner};
      while (it - first >= gap and cmp(val, *(it - gap))) { // Compara com o de trás (gap)
        *it = *(it - gap); // Desloca o de trás `gap` casas para a frente
        it -= gap;         // anda `gap` casas pra esquerda
      }
      *it = val;
    }
  }
}
//}}} SHELL SORT

//{{{ MERGE SORT
/*!
 * Intercala as duas metades ordenadas [first, mid) e [mid, last), deixando
 * o range [first, last) inteiro ordenado.
 */
template <typename DataType, typename Compare>
void merge_halves(DataType *first, DataType *mid, DataType *last, Compare cmp) {
  // Cópia da metade esquerda; a direita pode ficar no lugar, pois a escrita
  // (out) nunca ultrapassa a leitura da direita (right).
  std::vector<DataType> left(first, mid);
  auto l{left.begin()};
  auto right{mid};
  auto out{first};
  while (l != left.end() and right != last) {
    if (cmp(*right, *l)) { // Pega da direita só se for menor (mantém a estabilidade)
      *out++ = *right++;
    } else {
      *out++ = *l++;
    }
  }
  // Sobras da esquerda; as sobras da direita já estão na posição certa.
  std::copy(l, left.end(), out);
}

template <typename DataType, typename Compare>
void merge(DataType *first, DataType *last, Compare cmp) {
  // Caso base da recursão: 0 ou 1 elemento, já está ordenado.
  if (std::distance(first, last) <= 1) {
    return;
  }
  auto mid{first + (last - first) / 2};
  merge(first, mid, cmp);  // Ordena a metade esquerda
  merge(mid, last, cmp);   // Ordena a metade direita
  merge_halves(first, mid, last, cmp); // Junta as duas metades
}
//}}} MERGE SORT

//{{{ QUICK SORT
/*!
 * Reordena [first, last) de modo que os elementos **menores** que o pivô
 * fiquem antes dele, e os maiores ou iguais, depois.
 * @note Assume que o pivô é o último elemento do range.
 * @return Ponteiro para a nova posição do pivô.
 */
template <typename DataType, typename Compare>
DataType *partition(DataType *first, DataType *last, DataType *pivot,
                    Compare comp) {
  auto fast{first};
  auto slow{first};
  while (fast != pivot) {
    if (comp(*fast, *pivot)) {
      std::swap(*slow, *fast);
      ++slow;
    }
    ++fast;
  }
  std::swap(*pivot, *slow);
  return slow; // retorna a posicao do elemento que esta em slow
}

/*!
 * Encontra a mediana entre o primeiro, o do meio e o último elemento do range
 * e a coloca na última posição, para ser usada como pivô pelo `partition`.
 * Evita o pior caso O(n^2) em arranjos já ordenados ou em ordem inversa.
 * @note Assume um range não vazio.
 */
template <typename DataType, typename Compare>
void median_of_3(DataType *first, DataType *last, Compare comp) {
  auto back{std::prev(last)};               // último elemento válido
  auto median{first + (last - first) / 2};  // elemento do meio

  if (comp(*back, *first)) {     // first > last
    if (comp(*median, *first)) { // first é o maior -> mediana é o maior entre median e last
      if (comp(*back, *median)) {
        std::swap(*median, *back);
      } // senão last já é a mediana
    } else { // median >= first > last -> first é a mediana
      std::swap(*first, *back);
    }
  } else {                       // first <= last
    if (comp(*median, *back)) {  // last é o maior -> mediana é o maior entre first e median
      if (comp(*median, *first)) {
        std::swap(*first, *back);
      } else {
        std::swap(*median, *back);
      }
    } // senão median >= last >= first -> last já é a mediana
  }
}

/// Quick sort implementation.
template <typename DataType, typename Compare>
void quick(DataType *first, DataType *last, Compare comp) {
  // Caso base da recursão: 0 ou 1 elemento para ordenar,
  // neste caso, nada a fazer, já está ordenado.
  if (std::distance(first, last) <= 1) {
    return;
  }
  median_of_3(first, last, comp); // a mediana vai para o fim e vira o pivô
  auto pivot = partition(first, last, std::prev(last), comp);
  quick(first, pivot, comp);
  quick(std::next(pivot), last, comp);
}
//}}} QUICK SORT
}; // namespace sa
#endif // SORTING_H
