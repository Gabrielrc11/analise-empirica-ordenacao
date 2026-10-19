# =============================================================================
# graficos.gp
# Generates the charts of the empirical analysis of sorting algorithms.
#
# Input : <datadir>/<algorithm>/<scenario>.csv  (columns: n,<algorithm>; time in ms)
# Output: <outdir>/*.pdf and <outdir>/ajustes.txt
#
# How to run (from the project root):
#     gnuplot scripts/graficos.gp
# Optional folders:
#     gnuplot -e "datadir='data'; outdir='docs/Relatorio/Graficos'" scripts/graficos.gp
#
# Missing files are skipped, so the script can be run with partial results.
# =============================================================================

if (!exists("datadir")) datadir = "data"
if (!exists("outdir"))  outdir  = "docs/Relatorio/Graficos"
system("mkdir -p '" . outdir . "'")

set terminal pdfcairo enhanced font "Helvetica,10" size 6in,3.6in
set encoding utf8
set datafile separator ","

# ---- Helpers ----------------------------------------------------------------
# Path of the data file of an algorithm in a scenario.
file(alg, scen) = sprintf("%s/%s/%s.csv", datadir, alg, scen)
# 1 if the file exists, 0 otherwise.
has(f) = int(system("test -f '" . f . "' && echo 1 || echo 0"))

# Scenarios (file names) and the matching labels used in the report.
scenarios = "non_decreasing non_increasing all_random sorted_75 sorted_50 sorted_25"
scen_label(s) = s eq "non_decreasing" ? "Ordem não decrescente" : \
                s eq "non_increasing" ? "Ordem não crescente" : \
                s eq "all_random"     ? "100% aleatório" : \
                s eq "sorted_75"      ? "75% na posição definitiva" : \
                s eq "sorted_50"      ? "50% na posição definitiva" : \
                                        "25% na posição definitiva"

# Algorithm groups (one chart per group, as suggested by the project description).
quadratic = "insertion selection bubble"
nlogn     = "shell quick merge radix"
all_algs  = "insertion selection bubble shell quick merge radix"

# Same color and marker for each algorithm in every chart.
lt_of(a) = a eq "insertion" ? 1 : a eq "selection" ? 2 : a eq "bubble" ? 3 : \
           a eq "shell" ? 4 : a eq "quick" ? 5 : a eq "merge" ? 6 : \
           a eq "radix" ? 7 : 8
set linetype 1 lc rgb "#1f77b4" pt 7  ps 0.5 lw 1.5
set linetype 2 lc rgb "#d62728" pt 5  ps 0.5 lw 1.5
set linetype 3 lc rgb "#2ca02c" pt 9  ps 0.6 lw 1.5
set linetype 4 lc rgb "#9467bd" pt 13 ps 0.5 lw 1.5
set linetype 5 lc rgb "#ff7f0e" pt 7  ps 0.5 lw 1.5
set linetype 6 lc rgb "#8c564b" pt 5  ps 0.5 lw 1.5
set linetype 7 lc rgb "#17becf" pt 9  ps 0.6 lw 1.5
set linetype 8 lc rgb "#7f7f7f" pt 11 ps 0.6 lw 1.5

# ---- Common style -----------------------------------------------------------
set grid lc rgb "#dddddd"
set key top left Left reverse box opaque
unset title  # no title inside the charts: the report caption describes them
set xlabel "Tamanho da amostra (n)"
set format x "%.0s%c"   # 200k, 400k, 1M, ...
set xrange [0:1100000]

# =============================================================================
# 1) Per scenario: O(n^2) chart (seconds) and O(n log n) + radix chart (ms)
# =============================================================================
do for [s in scenarios] {
    # --- quadratic algorithms ---
    cmd = ""
    do for [a in quadratic] {
        f = file(a, s)
        if (has(f)) {
            cmd = cmd . (strlen(cmd) ? ", " : "") . \
                  sprintf("'%s' skip 1 using 1:($2/1000) with linespoints lt %d title '%s'", f, lt_of(a), a)
        }
    }
    if (strlen(cmd)) {
        set output sprintf("%s/%s_quadraticos.pdf", outdir, s)
        set ylabel "Tempo (s)"
        # Sorted input: insertion and bubble take ~1 ms against ~26 min of
        # selection, so a logarithmic time axis is used to show all three.
        if (s eq "non_decreasing") {
            set logscale y
            set format y "10^{%L}"
            set ylabel "Tempo (s, escala log)"
            set key top left Left reverse
        }
        eval("plot " . cmd)
        unset output
        unset logscale y
        set format y "% h"
    }

    # --- O(n log n) algorithms + radix ---
    cmd = ""
    do for [a in nlogn] {
        f = file(a, s)
        if (has(f)) {
            cmd = cmd . (strlen(cmd) ? ", " : "") . \
                  sprintf("'%s' skip 1 using 1:2 with linespoints lt %d title '%s'", f, lt_of(a), a)
        }
    }
    if (strlen(cmd)) {
        set output sprintf("%s/%s_nlogn.pdf", outdir, s)
        set ylabel "Tempo (ms)"
        eval("plot " . cmd)
        unset output
    }

    # --- all algorithms, logarithmic time axis ---
    cmd = ""
    do for [a in all_algs] {
        f = file(a, s)
        if (has(f)) {
            cmd = cmd . (strlen(cmd) ? ", " : "") . \
                  sprintf("'%s' skip 1 using 1:2 with linespoints lt %d title '%s'", f, lt_of(a), a)
        }
    }
    if (strlen(cmd)) {
        set output sprintf("%s/%s_todos_log.pdf", outdir, s)
        set ylabel "Tempo (ms, escala log)"
        set logscale y
        set format y "10^{%L}"
        set key bottom right Left reverse
        eval("plot " . cmd)
        unset output
        unset logscale y
        set format y "% h"
        set key top left Left reverse
    }
}

# =============================================================================
# 2) Curve fitting on the random scenario (questions f and g)
#    O(n^2): a*n^2   |   O(n log n): a*n*log2(n)   |   radix: a*n
#    Times in ms. Estimates for 10^12 elements are written to ajustes.txt.
# =============================================================================
set fit quiet
set fit logfile "/dev/null"
log2(x) = log(x) / log(2)
N12 = 1.0e12
ms_to_years(t) = t / 1000.0 / 3600.0 / 24.0 / 365.25

set print outdir . "/ajustes.txt"
print "# Ajuste de curvas - cenário 100% aleatório (tempo em ms)"
print "# algoritmo  modelo  constante_a  estimativa_10^12_em_anos"

fits_quad = ""
fits_nlogn = ""
do for [a in all_algs] {
    f = file(a, "all_random")
    if (has(f)) {
        k = 1e-9
        if (strstrt(quadratic, a)) {
            g(x) = k * x**2
            fit g(x) f skip 1 using 1:2 via k
            print sprintf("%-10s  a*n^2        %.6e  %.4g", a, k, ms_to_years(k * N12**2))
            fits_quad = fits_quad . (strlen(fits_quad) ? ", " : "") . \
                sprintf("'%s' skip 1 using 1:($2/1000) with points lt %d title '%s (medido)', %.10e*x**2/1000 with lines lt %d dt 2 title '%s (ajuste a·n^2)'", \
                        f, lt_of(a), a, k, lt_of(a), a)
        } else {
            if (a eq "radix") {
                g(x) = k * x
                fit g(x) f skip 1 using 1:2 via k
                print sprintf("%-10s  a*n          %.6e  %.4g", a, k, ms_to_years(k * N12))
                fits_nlogn = fits_nlogn . (strlen(fits_nlogn) ? ", " : "") . \
                    sprintf("'%s' skip 1 using 1:2 with points lt %d title '%s (medido)', %.10e*x with lines lt %d dt 2 title '%s (ajuste a·n)'", \
                            f, lt_of(a), a, k, lt_of(a), a)
            } else {
                g(x) = k * x * log2(x)
                fit g(x) f skip 1 using 1:2 via k
                print sprintf("%-10s  a*n*log2(n)  %.6e  %.4g", a, k, ms_to_years(k * N12 * log2(N12)))
                fits_nlogn = fits_nlogn . (strlen(fits_nlogn) ? ", " : "") . \
                    sprintf("'%s' skip 1 using 1:2 with points lt %d title '%s (medido)', %.10e*x*log(x)/log(2) with lines lt %d dt 2 title '%s (ajuste a·n log n)'", \
                            f, lt_of(a), a, k, lt_of(a), a)
            }
        }
    }
}
unset print

set samples 300
if (strlen(fits_quad)) {
    set output outdir . "/ajuste_aleatorio_quadraticos.pdf"
    set ylabel "Tempo (s)"
    eval("plot " . fits_quad)
    unset output
}
if (strlen(fits_nlogn)) {
    set output outdir . "/ajuste_aleatorio_nlogn.pdf"
    set ylabel "Tempo (ms)"
    eval("plot " . fits_nlogn)
    unset output
}

# =============================================================================
# 3) Quick sort x QuickInsertionSort (question h)
#    Time with n = 2^20, random scenario, for each M.
#    Each M is in its own folder: data/quick_insertion/m<M>
# =============================================================================
m_values = "1 5 10 15 20 30 50 100"
qi_dir(m) = sprintf("quick_insertion/m%d", m)

set print $QI
do for [ms in m_values] {
    m = int(ms)
    f = file(qi_dir(m), "all_random")
    if (has(f)) {
        stats f skip 1 using 2 nooutput
        print sprintf("%d,%f", m, STATS_max)
    }
}
unset print

f_quick = file("quick", "all_random")
if (|$QI| > 0) {
    if (has(f_quick)) {
        stats f_quick skip 1 using 2 nooutput
        quick_time = STATS_max
    } else {
        quick_time = NaN
    }
    set output outdir . "/quick_vs_quickinsertion.pdf"
    set xlabel "M (tamanho máximo do sub-range ordenado pelo insertion sort)"
    set ylabel "Tempo (ms)"
    set format x "%g"
    set logscale x
    set autoscale x
    set key top right Left reverse
    plot $QI using 1:2 with linespoints lt 8 title "QuickInsertionSort", \
         quick_time with lines lt 5 dt 2 title "Quick sort tradicional"
    unset output
}
