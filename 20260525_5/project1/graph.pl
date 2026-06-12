set terminal postscript eps enhanced
set samples 100

set palette gray
set cbrange [0:1]
unset key
unset colorbox

sample_list = "0 20 40 60 80"
z_list = "0 4 8 12"

do for [i=1:5] {
    idx=word(sample_list, i)

    do for [j=1:4] {
        zidx=word(z_list, j)

        set xrange [0:15]
        set yrange [0:15]

        set output sprintf("data/clean/ae_study_sample%s_z%s.eps", idx, zidx)
        set title sprintf("AE Study (sample %s, z=%s)", idx, zidx)
        set xlabel "X"
        set ylabel "Y"
        plot sprintf("../../20260525_2/project1/data/clean/ae_study_sample%s_z%s_input.dat", idx, zidx) \
            using 2:1:3 with image notitle

        set output sprintf("data/noisy/dae_study_sample%s_z%s.eps", idx, zidx)
        set title sprintf("DAE Study (sample %s, z=%s)", idx, zidx)
        plot sprintf("data/noisy/dae_study_sample%s_z%s_input.dat", idx, zidx) \
            using 2:1:3 with image notitle

        set output sprintf("data/clean/unseen_sample%s_z%s.eps", idx, zidx)
        set title sprintf("Clean Input (sample %s, z=%s)", idx, zidx)
        plot sprintf("../../20260525_2/project1/data/clean/unseen_sample%s_z%s_input.dat", idx, zidx) \
            using 2:1:3 with image notitle

        set output sprintf("data/noisy/unseen_sample%s_z%s.eps", idx, zidx)
        set title sprintf("Noisy Input (sample %s, z=%s)", idx, zidx)
        plot sprintf("data/noisy/unseen_sample%s_z%s_input.dat", idx, zidx) \
            using 2:1:3 with image notitle

        set output sprintf("result/ae_sample%s_z%s_y1.eps", idx, zidx)
        set title sprintf("AE Output (sample %s, z=%s)", idx, zidx)
        plot sprintf("result/ae_sample%s_z%s_y1.dat", idx, zidx) \
            using 2:1:3 with image notitle

    }
}

set palette rgbformulae 33,13,10
set cbrange [0:1]
set colorbox

do for [i=1:5] {
    idx=word(sample_list, i)

    do for [zidx=0:3] {
        set xrange [-0.5:3.5]
        set yrange [-0.5:3.5]

        set output sprintf("result/ae_sample%s_z1_z%d.eps", idx, zidx)
        set title sprintf("AE Latent z (sample %s, z=%d)", idx, zidx)
        set xlabel "X"
        set ylabel "Y"
        plot sprintf("result/ae_sample%s_z1_z%d.dat", idx, zidx) \
            using 2:1:3 with image notitle

    }
}
