# Informações sobre o desenvolvimento do projeto

## Identificação Pessoal

Preencha os dados abaixo para identificar a autoria do trabalho.

- Nome: Jônatas Silva Soares / Gabriel Henrique Rocha de Carvalho
- Email: jonatassoaresti@gmail.com / gabrielhenriquerc11@gmail.com
- Turma: 01

## Indique quais algoritmos foram implementados nos experimentos

Marque cada item abaixo com os seguintes símbolos

    ✅: terminei a questão com sucesso!
    ❌: não consegui terminar ou nem tentei.
    ❗: começei a fazer mas não consegui terminar.

- [✅] Insertion sort
- [✅] Selection sort
- [✅] Bubble sort
- [✅] Shell sort
- [✅] Quick sort
- [✅] Merge sort
- [✅] Radix sort

## Indique quais dos cenários de dados abaixo você conseguiu simular nos experimentos

    ✅: testei este cenário
    ❌: não consegui testar este cenário

- [✅] todos randômicos
- [✅] parcialmente ordenado (75%)
- [✅] parcialmente ordenado (50%)
- [✅] parcialmente ordenado (25%)
- [✅] dados em ordem não-decrescente
- [✅] dados em ordem não-crescente

## Escreva a quantidade de amostras coletadas por experimento

-  Utilizamos 33 amostras por experimento (tamanhos de 256 a 1048576, com 5 execuções por amostra). Para insertion, selection e bubble, usei 9 amostras com 1 execução cada, pelo tempo que o experimento completo levaria (explicado na sessão dificuldades)

## Indique quais das perguntas abaixo foram respondidas no relatório

    ✅: terminei a questão com sucesso!
    ❌: não consegui terminar ou nem tentei.
    ❗: começei a fazer mas não consegui terminar.

- [✅] O que você descobriu de maneira geral.
- [✅] Quais algoritmos são recomendados para quais cenários?
- [✅] Como o algoritmo de decomposição de chave (radix) se compara com o melhor algoritmo baseado em _comparação_ de chaves?
- [✅] É verdade que o _quick sort_, na prática, é mesmo mais rápido do que o _merge sort_?
- [✅] Aconteceu algo inesperado nas medições? (por exemplo, picos ou vales nos gráficos) Se sim, por que?
- [✅] Com base nos resultados empíricos, faça uma estimativa para os 7 algoritmos estudados de quanto tempo seria necessário para rodar uma amostra de $10^12$ elementos.
- [✅] A análise empírica é compatível com a análise de complexidade matemática? Ou seja, você consegui ajustar uma curva compatível com a complexidade aos dados?
- [✅] Considerando o quick sort tradicional vs. quick sort + insertion sort
      (utilizado quando range for $<=m$ elementos): a partir de qual valor a
      combinação com o insertion torna-se mais eficiente?

## Dificuldades encontradas

Gabriel: Dificuldade com Overleaf e na preparação do Dataset.
Jônatas: Dificuldade em entender complexidade dos algoritmos em geral. Dificuldade na implementação do MergeSort e Radix. Dificuldade em entender o por que dos picos do shell. 

## Utilização de Inteligência Artificial

Gabriel: Utilizei para tutoria, explicando conceitos, gerar algumas documentações e explicações sobre o projeto.
Jonatas: Implementação de script para graficos do gnuplot. Documentação doxygen. Tutoria em como reduzir o tempo de medida considerando 2^20 elementos, com 33 amostras rodando 5 vezes. Aí executamos os mesmos 2^20 elementos com apenas 9 amostras rodando apenas 1 vez e os 3 quadráticos em paralelo. Ajuda pra entender complexidade dos algoritmos. Fit do gnuplot para encontrar os valores de a da sessão 4.6. 


---

&copy; DIMAp/UFRN 2024-2026.
