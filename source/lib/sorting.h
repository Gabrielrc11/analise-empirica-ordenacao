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
 * Todos os algoritmos deste arquivo têm a MESMA assinatura:
 *
 *     void nome(DataType *first, DataType *last, Compare cmp);
 *
 * - Ordenam o range [first, last): `first` aponta para o 1º elemento e `last`
 *   aponta para a posição LOGO DEPOIS do último (não é um elemento válido).
 * - `cmp(a, b)` retorna `true` se `a` deve vir antes de `b` (ou seja, a < b).
 *   Deve ser uma ordem ESTRITA (`<`, nunca `<=`).
 * - Ordenam "no lugar": o resultado fica no próprio range recebido.
 *
 * A assinatura igual permite que o main.cpp guarde todos os algoritmos numa
 * lista e chame cada um do mesmo jeito (seção 5.1 do PDF do projeto).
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
 * Ideia: em vez de comparar elementos, ordena olhando um DÍGITO por vez, do
 * menos significativo (unidade) para o mais significativo. Em cada passada,
 * os valores são distribuídos em 10 baldes (um por dígito, 0 a 9) e depois
 * recolhidos em ordem, do balde 0 ao 9.
 *
 * Por que funciona: cada passada é ESTÁVEL (quem entrou primeiro num balde
 * sai primeiro). Assim, a ordem obtida nos dígitos anteriores é preservada
 * entre os valores que empatam no dígito atual.
 *
 * Exemplo com [ 21 13 12 ]:
 *   - 1ª passada (unidade): baldes 1:[21] 2:[12] 3:[13] -> [ 21 12 13 ]
 *   - 2ª passada (dezena):  balde 1:[12 13] 2:[21]     -> [ 12 13 21 ]
 *
 * Complexidade: O(d * n) em todos os casos, onde d = nº de dígitos do maior
 * valor. Não depende de como os dados estão organizados.
 * Estável: sim. Memória extra: O(n) (os baldes guardam todos os valores).
 *
 * @note There is no need for a comparison function to be passed as argument.
 * @note Funciona apenas com inteiros NÃO NEGATIVOS (no projeto, o tipo é
 * `unsigned long`).
 *
 * @param first Pointer/iterator to the beginning of the range we wish to sort.
 * @param last Pointer/iterator to the location just past the last valid value
 * of the range we wish to sort.
 * @tparam DataType Tipo inteiro dos elementos do range.
 * @tparam Comparator A Comparator type function tha returns true if first
 * argument is less than the second argument (não é usado; existe só para manter
 * a mesma assinatura dos outros algoritmos).
 */
template <typename DataType, typename Comparator>
void radix(DataType *first, DataType *last, Comparator /*unused*/) {
  // Range vazio: nada a ordenar (e não existe "maior elemento" para procurar).
  if (first == last) {
    return;
  }
  // [1] Determine how many digits the largest integer in the incoming range
  // has.
  // [1] Descobre quantos dígitos tem o maior valor: divide por 10 até zerar,
  // contando as divisões. Ex.: 123 -> 12 -> 1 -> 0 = 3 dígitos.
  auto largest{*std::max_element(first, last)};
  size_t n_digits{0};
  do {
    ++n_digits;
    largest /= 10;
  } while (largest > 0);
  DataType divisor{1}; // 1, 10, 100, ... seleciona o i-ésimo dígito
  // [2] Traverse the entire range 'n_digits' times, from the less significant
  // to the most significant (i.e. from left to right).
  // [2] Uma passada por dígito, da unidade para o dígito mais significativo.
  for (size_t i{0}; i < n_digits; ++i) {
    // [a]=== Buckets creation.
    // We create the 10 buckets each iteration so that they start empty every
    // time through.
    // [a] 10 baldes (vetores), um para cada dígito de 0 a 9, recriados vazios
    // a cada passada.
    std::array<std::vector<DataType>, 10> buckets;

    // [b]=== Range traversal and values distriburion into buckets.
    // For each value of the range we need to examine i-th less significant
    // digit so that we can assign the value to the corresponding bucket.
    // [b] (value / divisor) % 10 isola o dígito atual do valor; o valor vai
    // para o FIM do balde desse dígito (push_back mantém a estabilidade).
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
    // [c] Recolhe os baldes em ordem (0, 1, ..., 9) de volta para o range.
    // std::copy retorna a posição logo após o último copiado, que é onde o
    // próximo balde deve começar.
    auto dest{first};
    for (const auto &bucket : buckets) {
      dest = std::copy(bucket.begin(), bucket.end(), dest);
    }
    divisor *= 10; // Próximo dígito.
  } // for to traverse the digits.
}
//}}} RADIX SORT

//{{{ INSERTION SORT
/*!
 * Implementation of the Insertion Sort algorithm.
 *
 * Ideia: mantém uma parte já ordenada à esquerda, [first, runner), e insere
 * cada novo elemento (*runner) na posição certa dessa parte, deslocando para a
 * direita os maiores que ele. É como arrumar cartas na mão.
 * O laço interno é o mesmo do exercício `insert_in_sorted`.
 *
 * Exemplo com [ 5 2 4 1 ]:
 *   [5] 2 4 1 -> [2 5] 4 1 -> [2 4 5] 1 -> [1 2 4 5]
 *
 * Complexidade:
 * - Melhor caso O(n): vetor já ordenado (o laço interno nunca anda).
 * - Caso médio e pior caso O(n^2): pior caso com o vetor em ordem inversa
 *   (cada elemento anda até o início).
 * Estável: sim. Memória extra: O(1).
 *
 * @param first Ponteiro para o primeiro elemento do range.
 * @param last Ponteiro para a posição logo após o último elemento.
 * @param cmp Retorna `true` se o 1º argumento é menor que o 2º.
 * @tparam DataType Tipo dos elementos.
 * @tparam Compare Tipo da função de comparação.
 */
template <typename DataType, typename Compare>
void insertion(DataType *first, DataType *last, Compare cmp) {
  // [first, runner) é a parte já ordenada; insere *runner nela (insert_in_sorted).
  for (auto runner{first}; runner != last; ++runner) {
    auto val{*runner}; // Cópia: a posição de runner será sobrescrita no deslocamento.
    auto it{runner};   // `it` marca o "buraco" onde val pode entrar.
    // Enquanto houver alguém à esquerda e ele for maior que val...
    while (it > first and cmp(val, *(it - 1))) { // Compara com o anterior
      *it = *(it - 1); // Desloca o anterior uma casa para a direita
      --it;            // anda pra esquerda
    }
    *it = val; // Achou o lugar: ninguém à esquerda é maior que val.
  }
}
//}}} INSERTION SORT

//{{{ SELECTION SORT
/*!
 * Retorna a primeira ocorrência do menor elemento em [first, last).
 *
 * Percorre o range uma vez guardando a posição do menor visto até agora.
 * Usa `cmp` estrito, então em caso de empate fica com o primeiro encontrado.
 *
 * @note Assume um range não vazio.
 * @return Ponteiro para o menor elemento do range.
 */
template <typename DataType, typename Compare>
DataType *first_smallest(DataType *first, DataType *last, Compare cmp) {
  auto smallest{first}; // Candidato inicial: o primeiro elemento.
  while (first != last) {
    if (cmp(*first, *smallest)) { // Achou alguém menor que o candidato?
      smallest = first;
    }
    ++first;
  }
  return smallest;
}

/*!
 * Implementação do Selection Sort.
 *
 * Ideia: divide o range em [first, runner) já ordenado e [runner, last) não
 * ordenado. A cada passo, SELECIONA o menor elemento da parte não ordenada e o
 * troca com *runner; assim a parte ordenada cresce uma posição.
 *
 * Exemplo com [ 5 2 4 1 ]:
 *   menor=1 -> [1] 2 4 5 ; menor=2 -> [1 2] 4 5 ; menor=4 -> [1 2 4] 5
 *
 * Complexidade: Θ(n^2) em TODOS os casos, mesmo com o vetor já ordenado,
 * porque a busca pelo menor sempre percorre toda a parte não ordenada.
 * Em compensação faz no máximo n trocas.
 * Estável: não (a troca pode passar um elemento por cima de outro igual).
 * Memória extra: O(1).
 *
 * @param first Ponteiro para o primeiro elemento do range.
 * @param last Ponteiro para a posição logo após o último elemento.
 * @param cmp Retorna `true` se o 1º argumento é menor que o 2º.
 * @tparam DataType Tipo dos elementos.
 * @tparam Compare Tipo da função de comparação.
 */
template <typename DataType, typename Compare>
void selection(DataType *first, DataType *last, Compare cmp) {
  auto runner{first}; // Início da parte NÃO ordenada.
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
/*!
 * Implementação do Bubble Sort.
 *
 * Ideia: percorre o range comparando VIZINHOS e trocando os que estão fora de
 * ordem. A cada passada, o maior elemento ainda fora do lugar "borbulha" até o
 * fim do range. Repete até uma passada inteira não fazer nenhuma troca.
 *
 * Exemplo com [ 5 2 4 1 ], 1ª passada:
 *   [2 5 4 1] -> [2 4 5 1] -> [2 4 1 5]   (o 5 chegou ao fim)
 *
 * Complexidade:
 * - Melhor caso O(n): vetor já ordenado (a 1ª passada não troca nada e o
 *   `swapped == false` encerra o algoritmo).
 * - Caso médio e pior caso O(n^2): pior caso com o vetor em ordem inversa.
 * Estável: sim (só troca quando o da direita é ESTRITAMENTE menor).
 * Memória extra: O(1).
 *
 * @param first Ponteiro para o primeiro elemento do range.
 * @param last Ponteiro para a posição logo após o último elemento.
 * @param cmp Retorna `true` se o 1º argumento é menor que o 2º.
 * @tparam DataType Tipo dos elementos.
 * @tparam Compare Tipo da função de comparação.
 */
template <typename DataType, typename Compare>
void bubble(DataType *first, DataType *last, Compare cmp) {
  // Range vazio: sem isso, std::next(runner) passaria de `last` no laço.
  if (first == last) {
    return;
  }
  bool swapped{false}; // Houve alguma troca na passada atual?
  do {
    swapped = false; // De início nenhuma troca é realizada
    // A cada passada o maior elemento "borbulha" para o fim do range.
    // Compara cada par de vizinhos (*runner, *next(runner)).
    for (auto runner{first}; std::next(runner) != last; ++runner) {
      if (cmp(*std::next(runner), *runner)) { // Vizinho da direita é menor?
        std::swap(*runner, *std::next(runner));
        swapped = true;
      }
    }
    // O último já está na posição definitiva. Encolher o range evita
    // comparar de novo a parte final, que já está ordenada.
    --last;
    // Para quando uma passada não trocou nada (já ordenado) ou quando sobra
    // só um elemento.
  } while (swapped and first != last);
}
//}}} BUBBLE SORT

//{{{ SHELL SORT
/*!
 * Implementação do Shell Sort.
 *
 * Ideia: é um insertion sort que compara elementos a uma distância `gap`, em
 * vez de vizinhos. Com gap grande, os elementos dão "saltos" longos e chegam
 * rápido perto da posição final. O gap diminui a cada rodada (n/2, n/4, ...,
 * 1). Na última rodada (gap == 1) ele é exatamente o insertion sort, mas o
 * vetor já está quase ordenado, que é o melhor caso do insertion.
 *
 * Exemplo com [ 5 2 4 1 ] (n = 4):
 *   gap 2: compara posições (0,2) e (1,3) -> [ 4 1 5 2 ]
 *   gap 1: insertion normal                -> [ 1 2 4 5 ]
 *
 * Complexidade: depende da sequência de gaps. Com n/2, n/4, ..., 1 o pior
 * caso é O(n^2), mas na prática é bem mais rápido que insertion, selection e
 * bubble. Melhor caso O(n log n) (vetor já ordenado).
 * Estável: não (os saltos podem passar um elemento por cima de outro igual).
 * Memória extra: O(1).
 *
 * @param first Ponteiro para o primeiro elemento do range.
 * @param last Ponteiro para a posição logo após o último elemento.
 * @param cmp Retorna `true` se o 1º argumento é menor que o 2º.
 * @tparam DataType Tipo dos elementos.
 * @tparam Compare Tipo da função de comparação.
 */
template <typename DataType, typename Compare>
void shell(DataType *first, DataType *last, Compare cmp) {
  // É um insertion sort que compara elementos a uma distância `gap`.
  // O gap começa em n/2 e cai pela metade a cada rodada; com gap == 1
  // ele vira o insertion sort normal, mas com o vetor já quase ordenado.
  auto n{std::distance(first, last)};
  for (auto gap{n / 2}; gap > 0; gap /= 2) {
    // Insertion sort "com saltos": igual ao `insertion`, trocando 1 por gap.
    for (auto runner{first + gap}; runner != last; ++runner) {
      auto val{*runner}; // Cópia: a posição de runner será sobrescrita no deslocamento.
      auto it{runner};
      // `it - first >= gap` garante que existe um elemento `gap` casas atrás.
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
 *
 * Funciona como juntar dois montes de cartas já ordenados: olha a carta do
 * topo de cada monte, pega a menor e repete até um monte acabar.
 *
 * Exemplo: [ 2 5 | 1 4 ] -> pega 1, 2, 4, 5 -> [ 1 2 4 5 ]
 *
 * Complexidade: O(n), com n = last - first. Memória extra: O(n/2) (cópia da
 * metade esquerda).
 *
 * @param first Início da metade esquerda.
 * @param mid Fim da metade esquerda e início da metade direita.
 * @param last Fim da metade direita.
 * @param cmp Retorna `true` se o 1º argumento é menor que o 2º.
 */
template <typename DataType, typename Compare>
void merge_halves(DataType *first, DataType *mid, DataType *last, Compare cmp) {
  // Cópia da metade esquerda; a direita pode ficar no lugar, pois a escrita
  // (out) nunca ultrapassa a leitura da direita (right).
  // (Se a esquerda não fosse copiada, a escrita em `out` apagaria valores da
  // esquerda que ainda não foram lidos.)
  std::vector<DataType> left(first, mid);
  auto l{left.begin()}; // Próximo da metade esquerda (na cópia).
  auto right{mid};      // Próximo da metade direita (no próprio range).
  auto out{first};      // Onde o próximo menor será escrito.
  // Enquanto as duas metades tiverem elementos, escreve o menor dos dois.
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

/*!
 * Implementação do Merge Sort.
 *
 * Ideia (dividir e conquistar):
 *   1. DIVIDE o range ao meio;
 *   2. ORDENA cada metade recursivamente;
 *   3. JUNTA as duas metades ordenadas com `merge_halves`.
 * Um range com 0 ou 1 elemento já está ordenado (caso base).
 *
 * Exemplo com [ 5 2 4 1 ]:
 *   divide: [5 2] [4 1] -> [5] [2] [4] [1]
 *   junta:  [2 5] [1 4] -> [1 2 4 5]
 *
 * Complexidade: O(n log n) em TODOS os casos (log n níveis de divisão, O(n)
 * de trabalho de junção em cada nível). Não depende da organização dos dados.
 * Estável: sim. Memória extra: O(n) (cópias feitas em `merge_halves`).
 *
 * @param first Ponteiro para o primeiro elemento do range.
 * @param last Ponteiro para a posição logo após o último elemento.
 * @param cmp Retorna `true` se o 1º argumento é menor que o 2º.
 * @tparam DataType Tipo dos elementos.
 * @tparam Compare Tipo da função de comparação.
 */
template <typename DataType, typename Compare>
void merge(DataType *first, DataType *last, Compare cmp) {
  // Caso base da recursão: 0 ou 1 elemento, já está ordenado.
  if (std::distance(first, last) <= 1) {
    return;
  }
  auto mid{first + (last - first) / 2}; // Meio do range.
  merge(first, mid, cmp);  // Ordena a metade esquerda
  merge(mid, last, cmp);   // Ordena a metade direita
  merge_halves(first, mid, last, cmp); // Junta as duas metades
}
//}}} MERGE SORT

//{{{ QUICK SORT
/*!
 * Reordena [first, last) de modo que os elementos **menores** que o pivô
 * fiquem antes dele, e os maiores ou iguais, depois.
 *
 * Usa dois ponteiros:
 * - `fast` percorre o range examinando cada elemento;
 * - `slow` marca onde o próximo elemento menor que o pivô deve ser colocado.
 * Invariante: [first, slow) só tem elementos menores que o pivô e
 * [slow, fast) só tem elementos maiores ou iguais.
 * No fim, o pivô é trocado com *slow e fica entre as duas partes, na sua
 * posição definitiva.
 *
 * Exemplo com [ 5 2 4 1 3 ] (pivô = 3, o último):
 *   menores que 3 vão para o início -> [ 2 1 | 3 | 5 4 ]
 *
 * @note Assume que o pivô é o último elemento do range.
 * @note O parâmetro `last` não é usado (o laço vai até o `pivot`); ele fica
 * para manter o formato [first, last) das outras funções.
 * @return Ponteiro para a nova posição do pivô.
 */
template <typename DataType, typename Compare>
DataType *partition(DataType *first, DataType *last, DataType *pivot,
                    Compare comp) {
  auto fast{first};
  auto slow{first};
  while (fast != pivot) {
    if (comp(*fast, *pivot)) {   // *fast é menor que o pivô?
      std::swap(*slow, *fast);   // manda-o para a parte dos menores
      ++slow;                    // e a parte dos menores cresce
    }
    ++fast;
  }
  std::swap(*pivot, *slow); // Pivô vai para o meio, entre menores e maiores.
  return slow; // retorna a posicao do elemento que esta em slow
}

/*!
 * Encontra a mediana entre o primeiro, o do meio e o último elemento do range
 * e a coloca na última posição, para ser usada como pivô pelo `partition`.
 * Evita o pior caso O(n^2) em arranjos já ordenados ou em ordem inversa.
 *
 * Por que é necessário: se o pivô fosse sempre o último elemento, num vetor já
 * ordenado (ou invertido) ele seria sempre o maior (ou o menor). A partição
 * ficaria com n-1 elementos de um lado e 0 do outro, gerando n chamadas
 * recursivas e estourando a pilha (seção 5.6 do PDF). A mediana de três
 * valores nunca é o maior nem o menor deles, o que equilibra a partição.
 *
 * Como decide: compara first com last e depois com median para descobrir qual
 * dos três é o maior. A mediana é então o maior entre os outros dois.
 *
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

/*!
 * Quick sort implementation.
 *
 * Ideia (dividir e conquistar):
 *   1. escolhe um pivô (mediana de 3, colocada no fim do range);
 *   2. PARTICIONA: menores que o pivô à esquerda, maiores ou iguais à direita;
 *      o pivô fica na posição definitiva;
 *   3. ordena recursivamente a parte esquerda e a parte direita.
 * Diferente do merge sort, o trabalho pesado é feito ANTES da recursão (na
 * partição) e não há etapa de junção.
 *
 * Exemplo com [ 5 2 4 1 3 ]:
 *   pivô 3 -> [ 2 1 ] 3 [ 5 4 ] -> ordena cada lado -> [ 1 2 3 4 5 ]
 *
 * Complexidade:
 * - Melhor caso e caso médio O(n log n): partições equilibradas.
 * - Pior caso O(n^2): partições sempre desequilibradas. A mediana de 3 evita
 *   isso nos vetores ordenados e invertidos.
 * Estável: não. Memória extra: O(log n) em média (pilha da recursão).
 *
 * @param first Ponteiro para o primeiro elemento do range.
 * @param last Ponteiro para a posição logo após o último elemento.
 * @param comp Retorna `true` se o 1º argumento é menor que o 2º.
 * @tparam DataType Tipo dos elementos.
 * @tparam Compare Tipo da função de comparação.
 */
template <typename DataType, typename Compare>
void quick(DataType *first, DataType *last, Compare comp) {
  // Caso base da recursão: 0 ou 1 elemento para ordenar,
  // neste caso, nada a fazer, já está ordenado.
  if (std::distance(first, last) <= 1) {
    return;
  }
  median_of_3(first, last, comp); // a mediana vai para o fim e vira o pivô
  auto pivot = partition(first, last, std::prev(last), comp);
  // O pivô já está no lugar certo; falta ordenar os dois lados dele.
  quick(first, pivot, comp);           // lado dos menores: [first, pivot)
  quick(std::next(pivot), last, comp); // lado dos maiores: (pivot, last)
}
//}}} QUICK SORT
}; // namespace sa
#endif // SORTING_H
