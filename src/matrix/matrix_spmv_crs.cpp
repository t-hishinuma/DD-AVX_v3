#include<DD-AVX_internal.hpp>
using namespace ddavx_core;

namespace dd_avx{

#if defined USE_AVX512

    // 実験的にsetを関数化して書き直しの箇所を減らしてみます
    inline reg set_all(const std::vector<double>& x, const std::vector<int>& index, const size_t i){
        reg tmp;
        tmp = set(x[index[i+0]], x[index[i+1]], x[index[i+2]], x[index[i+3]], x[index[i+4]], x[index[i+5]], x[index[i+6]], x[index[i+7]]);
        return tmp;
    }
    //512
    // D, DD, DD
    void matvec(const d_real_SpMat& A, const dd_real_vector& x, dd_real_vector& y){
        if(x.size() != y.size()){
            std::cerr << "error bad vector size" << std::endl;
            assert(1);
        }
        if(x.size() != A.get_row()){
            std::cerr << "error bad matrix size" << std::endl;
            assert(1);
        }

        registers regs;

#pragma omp parallel for schedule(guided) private(regs)
        for(int i=0; i<A.get_row(); i++){
            reg y_hi = regs.zeros;
            reg y_lo = regs.zeros;
            int j = 0;

            int ww =  A.row_ptr[i+1] - (SIMD_Length-1);
            for(j = A.row_ptr[i]; j < ww; j+=SIMD_Length){

                reg x_hi = set_all(x.hi, A.col_ind, j);
                reg x_lo = set_all(x.lo, A.col_ind, j);

                reg Areg = load(A.val[j]);

                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
            }

            // Fraction Processing (SIMD_Length=8)
            // ここは関数化したいな．．
            if(j == A.row_ptr[i+1]-7){
                reg x_hi = set(0.0, x.hi[A.col_ind[j+6]], x.hi[A.col_ind[j+5]], x.hi[A.col_ind[j+4]], x.hi[A.col_ind[j+3]], x.hi[A.col_ind[j+2]], x.hi[A.col_ind[j+1]], x.hi[A.col_ind[j+0]]);
                reg x_lo = set(0.0, x.lo[A.col_ind[j+6]], x.lo[A.col_ind[j+5]], x.lo[A.col_ind[j+4]], x.lo[A.col_ind[j+3]], x.lo[A.col_ind[j+2]], x.lo[A.col_ind[j+1]], x.lo[A.col_ind[j+0]]);

                reg Areg = load(A.val[j]);

                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=7;
            }

            if(j == A.row_ptr[i+1]-6){
                reg x_hi = set(0.0, 0.0, x.hi[A.col_ind[j+5]], x.hi[A.col_ind[j+4]], x.hi[A.col_ind[j+3]], x.hi[A.col_ind[j+2]], x.hi[A.col_ind[j+1]], x.hi[A.col_ind[j+0]]);
                reg x_lo = set(0.0, 0.0, x.lo[A.col_ind[j+5]], x.lo[A.col_ind[j+4]], x.lo[A.col_ind[j+3]], x.lo[A.col_ind[j+2]], x.lo[A.col_ind[j+1]], x.lo[A.col_ind[j+0]]);

                reg Areg = load(A.val[j]);
                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=6;
            }

            if(j == A.row_ptr[i+1]-5){
                reg x_hi = set(0.0, 0.0, 0.0, x.hi[A.col_ind[j+4]], x.hi[A.col_ind[j+3]], x.hi[A.col_ind[j+2]], x.hi[A.col_ind[j+1]], x.hi[A.col_ind[j+0]]);
                reg x_lo = set(0.0, 0.0, 0.0, x.lo[A.col_ind[j+4]], x.lo[A.col_ind[j+3]], x.lo[A.col_ind[j+2]], x.lo[A.col_ind[j+1]], x.lo[A.col_ind[j+0]]);

                reg Areg = load(A.val[j]);
                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=5;
            }

            if(j == A.row_ptr[i+1]-4){
                reg x_hi = set(0.0, 0.0, 0.0, 0.0, x.hi[A.col_ind[j+3]], x.hi[A.col_ind[j+2]], x.hi[A.col_ind[j+1]], x.hi[A.col_ind[j+0]]);
                reg x_lo = set(0.0, 0.0, 0.0, 0.0, x.lo[A.col_ind[j+3]], x.lo[A.col_ind[j+2]], x.lo[A.col_ind[j+1]], x.lo[A.col_ind[j+0]]);

                reg Areg = load(A.val[j]);
                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=4;
            }

            if(j == A.row_ptr[i+1]-3){
                reg x_hi = set(0.0, 0.0, 0.0, 0.0, 0.0, x.hi[A.col_ind[j+2]], x.hi[A.col_ind[j+1]], x.hi[A.col_ind[j+0]]);
                reg x_lo = set(0.0, 0.0, 0.0, 0.0, 0.0, x.lo[A.col_ind[j+2]], x.lo[A.col_ind[j+1]], x.lo[A.col_ind[j+0]]);

                reg Areg = load(A.val[j]);

                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=3;
            }

            if(j == A.row_ptr[i+1]-2){
                reg x_hi = set(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, x.hi[A.col_ind[j+1]], x.hi[A.col_ind[j+0]]);
                reg x_lo = set(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, x.lo[A.col_ind[j+1]], x.lo[A.col_ind[j+0]]);

                reg Areg = load(A.val[j]);
                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=2;
            }

            if(j == A.row_ptr[i+1]-1){
                reg x_hi = set(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, x.hi[A.col_ind[j+0]]);
                reg x_lo = set(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, x.lo[A.col_ind[j+0]]);

                reg Areg = load(A.val[j]);
                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=1;
            }

            y[i] = reduction(y_hi, y_lo);
        }
    }

    // D, D, DD
    void matvec(const d_real_SpMat& A, const d_real_vector& x, dd_real_vector& y){
        if(x.size() != y.size()){
            std::cerr << "error bad vector size" << std::endl;
            assert(1);
        }
        if(x.size() != A.get_row()){
            std::cerr << "error bad matrix size" << std::endl;
            assert(1);
        }

        registers regs;

#pragma omp parallel for schedule(guided) private(regs)
        for(int i=0; i<A.get_row(); i++){
            reg y_hi = regs.zeros;
            reg y_lo = regs.zeros;
            int j = 0;

            int ww =  A.row_ptr[i+1] - (SIMD_Length-1);
            for(j = A.row_ptr[i]; j < ww; j+=SIMD_Length){

                reg x_hi = set_all(x, A.col_ind, j);
                reg x_lo = regs.zeros;

                reg Areg = load(A.val[j]);

                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
            }

            //Fraction Processing
            if(j == A.row_ptr[i+1]-7){
                reg x_hi = set(0.0, x[A.col_ind[j+6]], x[A.col_ind[j+5]], x[A.col_ind[j+4]], x[A.col_ind[j+3]], x[A.col_ind[j+2]], x[A.col_ind[j+1]], x[A.col_ind[j+0]]);
                reg x_lo = regs.zeros;

                reg Areg = load(A.val[j]);

                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=7;
            }

            if(j == A.row_ptr[i+1]-6){
                reg x_hi = set(0.0, 0.0, x[A.col_ind[j+5]], x[A.col_ind[j+4]], x[A.col_ind[j+3]], x[A.col_ind[j+2]], x[A.col_ind[j+1]], x[A.col_ind[j+0]]);
                reg x_lo = regs.zeros;

                reg Areg = load(A.val[j]);
                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=6;
            }

            if(j == A.row_ptr[i+1]-5){
                reg x_hi = set(0.0, 0.0, 0.0, x[A.col_ind[j+4]], x[A.col_ind[j+3]], x[A.col_ind[j+2]], x[A.col_ind[j+1]], x[A.col_ind[j+0]]);
                reg x_lo = regs.zeros;

                reg Areg = load(A.val[j]);
                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=5;
            }

            if(j == A.row_ptr[i+1]-4){
                reg x_hi = set(0.0, 0.0, 0.0, 0.0, x[A.col_ind[j+3]], x[A.col_ind[j+2]], x[A.col_ind[j+1]], x[A.col_ind[j+0]]);
                reg x_lo = regs.zeros;

                reg Areg = load(A.val[j]);
                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=4;
            }

            if(j == A.row_ptr[i+1]-3){
                reg x_hi = set(0.0, 0.0, 0.0, 0.0, 0.0, x[A.col_ind[j+2]], x[A.col_ind[j+1]], x[A.col_ind[j+0]]);
                reg x_lo = regs.zeros;

                reg Areg = load(A.val[j]);

                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=3;
            }

            if(j == A.row_ptr[i+1]-2){
                reg x_hi = set(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, x[A.col_ind[j+1]], x[A.col_ind[j+0]]);
                reg x_lo = regs.zeros;

                reg Areg = load(A.val[j]);
                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=2;
            }

            if(j == A.row_ptr[i+1]-1){
                reg x_hi = set(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, x[A.col_ind[j+0]]);
                reg x_lo = regs.zeros;

                reg Areg = load(A.val[j]);
                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=1;
            }

            y[i] = reduction(y_hi, y_lo);
        }
    }

    // D, DD, D
    void matvec(const d_real_SpMat& A, const dd_real_vector& x, d_real_vector& y){
        if(x.size() != y.size()){
            std::cerr << "error bad vector size" << std::endl;
            assert(1);
        }
        if(x.size() != A.get_row()){
            std::cerr << "error bad matrix size" << std::endl;
            assert(1);
        }

        registers regs;

#pragma omp parallel for schedule(guided) private(regs)
        for(int i=0; i<A.get_row(); i++){
            reg y_hi = regs.zeros;
            reg y_lo = regs.zeros;
            int j = 0;

            int ww =  A.row_ptr[i+1] - (SIMD_Length-1);
            for(j = A.row_ptr[i]; j < ww; j+=SIMD_Length){

                reg x_hi = set_all(x.hi, A.col_ind, j);
                reg x_lo = set_all(x.lo, A.col_ind, j);

                reg Areg = load(A.val[j]);

                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
            }

            //Fraction Processing
            if(j == A.row_ptr[i+1]-7){
                reg x_hi = set(0.0, x.hi[A.col_ind[j+6]], x.hi[A.col_ind[j+5]], x.hi[A.col_ind[j+4]], x.hi[A.col_ind[j+3]], x.hi[A.col_ind[j+2]], x.hi[A.col_ind[j+1]], x.hi[A.col_ind[j+0]]);
                reg x_lo = set(0.0, x.lo[A.col_ind[j+6]], x.lo[A.col_ind[j+5]], x.lo[A.col_ind[j+4]], x.lo[A.col_ind[j+3]], x.lo[A.col_ind[j+2]], x.lo[A.col_ind[j+1]], x.lo[A.col_ind[j+0]]);

                reg Areg = load(A.val[j]);

                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=7;
            }

            if(j == A.row_ptr[i+1]-6){
                reg x_hi = set(0.0, 0.0, x.hi[A.col_ind[j+5]], x.hi[A.col_ind[j+4]], x.hi[A.col_ind[j+3]], x.hi[A.col_ind[j+2]], x.hi[A.col_ind[j+1]], x.hi[A.col_ind[j+0]]);
                reg x_lo = set(0.0, 0.0, x.lo[A.col_ind[j+5]], x.lo[A.col_ind[j+4]], x.lo[A.col_ind[j+3]], x.lo[A.col_ind[j+2]], x.lo[A.col_ind[j+1]], x.lo[A.col_ind[j+0]]);

                reg Areg = load(A.val[j]);
                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=6;
            }

            if(j == A.row_ptr[i+1]-5){
                reg x_hi = set(0.0, 0.0, 0.0, x.hi[A.col_ind[j+4]], x.hi[A.col_ind[j+3]], x.hi[A.col_ind[j+2]], x.hi[A.col_ind[j+1]], x.hi[A.col_ind[j+0]]);
                reg x_lo = set(0.0, 0.0, 0.0, x.lo[A.col_ind[j+4]], x.lo[A.col_ind[j+3]], x.lo[A.col_ind[j+2]], x.lo[A.col_ind[j+1]], x.lo[A.col_ind[j+0]]);

                reg Areg = load(A.val[j]);
                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=5;
            }

            if(j == A.row_ptr[i+1]-4){
                reg x_hi = set(0.0, 0.0, 0.0, 0.0, x.hi[A.col_ind[j+3]], x.hi[A.col_ind[j+2]], x.hi[A.col_ind[j+1]], x.hi[A.col_ind[j+0]]);
                reg x_lo = set(0.0, 0.0, 0.0, 0.0, x.lo[A.col_ind[j+3]], x.lo[A.col_ind[j+2]], x.lo[A.col_ind[j+1]], x.lo[A.col_ind[j+0]]);

                reg Areg = load(A.val[j]);
                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=4;
            }

            if(j == A.row_ptr[i+1]-3){
                reg x_hi = set(0.0, 0.0, 0.0, 0.0, 0.0, x.hi[A.col_ind[j+2]], x.hi[A.col_ind[j+1]], x.hi[A.col_ind[j+0]]);
                reg x_lo = set(0.0, 0.0, 0.0, 0.0, 0.0, x.lo[A.col_ind[j+2]], x.lo[A.col_ind[j+1]], x.lo[A.col_ind[j+0]]);

                reg Areg = load(A.val[j]);

                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=3;
            }

            if(j == A.row_ptr[i+1]-2){
                reg x_hi = set(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, x.hi[A.col_ind[j+1]], x.hi[A.col_ind[j+0]]);
                reg x_lo = set(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, x.lo[A.col_ind[j+1]], x.lo[A.col_ind[j+0]]);

                reg Areg = load(A.val[j]);
                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=2;
            }


            if(j == A.row_ptr[i+1]-1){
                reg x_hi = set(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, x.hi[A.col_ind[j+0]]);
                reg x_lo = set(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, x.lo[A.col_ind[j+0]]);

                reg Areg = load(A.val[j]);
                Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, Areg, regs);
                j+=1;
            }

            y.data()[i] = reduction(y_hi, y_lo);
        }
    }

    // D, D, D
    void matvec(const d_real_SpMat& A, const d_real_vector& x, d_real_vector& y){
        if(x.size() != y.size()){
            std::cerr << "error bad vector size" << std::endl;
            assert(1);
        }
        if(x.size() != A.get_row()){
            std::cerr << "error bad matrix size" << std::endl;
            assert(1);
        }

        const int nrows = A.get_row();
        const int* row_ptr = A.row_ptr.data();
        const int* col_ind = A.col_ind.data();
        const double* val = A.val.data();
        const double* xp = x.data();
        double* yp = y.data();

#pragma omp parallel for schedule(guided)
        for(int i = 0; i < nrows; i++){
            const int start = row_ptr[i];
            const int end = row_ptr[i + 1];
            double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
            int j = start;
            for(; j + 4 <= end; j += 4){
                s0 += val[j + 0] * xp[col_ind[j + 0]];
                s1 += val[j + 1] * xp[col_ind[j + 1]];
                s2 += val[j + 2] * xp[col_ind[j + 2]];
                s3 += val[j + 3] * xp[col_ind[j + 3]];
            }
            double sum = (s0 + s1) + (s2 + s3);
            for(; j < end; j++){
                sum += val[j] * xp[col_ind[j]];
            }
            yp[i] = sum;
        }
    }

#else
    // 実験的にsetを関数化して書き直しの箇所を減らしてみます
    inline reg set_all(const double* x, const int* index, const int i){
        return set(x[index[i+0]], x[index[i+1]], x[index[i+2]], x[index[i+3]]);
    }

    // D, DD, DD
    void matvec(const d_real_SpMat& A, const dd_real_vector& x, dd_real_vector& y){
        if(x.size() != y.size()){
            std::cerr << "error bad vector size" << std::endl;
            assert(1);
        }
        if(x.size() != A.get_row()){
            std::cerr << "error bad matrix size" << std::endl;
            assert(1);
        }

        registers regs;
        const int nrows = A.get_row();
        const int* row_ptr = A.row_ptr.data();
        const int* col_ind = A.col_ind.data();
        const double* val = A.val.data();
        const double* xh = x.hi.data();
        const double* xl = x.lo.data();
        double* yh = y.hi.data();
        double* yl = y.lo.data();

#pragma omp parallel for schedule(guided) private(regs)
        for(int i = 0; i < nrows; i++){
            reg y_hi = regs.zeros;
            reg y_lo = regs.zeros;
            const int row_start = row_ptr[i];
            const int row_end = row_ptr[i + 1];
            int j = row_start;

            const int ww = row_end - (SIMD_Length - 1);
            for(; j < ww; j += SIMD_Length){
                Fmad(y_hi, y_lo, y_hi, y_lo, set_all(xh, col_ind, j), set_all(xl, col_ind, j), load(val[j]), regs);
            }

            switch(row_end - j){
                case 3: {
                    reg x_hi = set(0.0, xh[col_ind[j+2]], xh[col_ind[j+1]], xh[col_ind[j+0]]);
                    reg x_lo = set(0.0, xl[col_ind[j+2]], xl[col_ind[j+1]], xl[col_ind[j+0]]);
                    Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, load(val[j]), regs);
                    break;
                }
                case 2: {
                    reg x_hi = set(0.0, 0.0, xh[col_ind[j+1]], xh[col_ind[j+0]]);
                    reg x_lo = set(0.0, 0.0, xl[col_ind[j+1]], xl[col_ind[j+0]]);
                    Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, load(val[j]), regs);
                    break;
                }
                case 1: {
                    reg x_hi = set(0.0, 0.0, 0.0, xh[col_ind[j+0]]);
                    reg x_lo = set(0.0, 0.0, 0.0, xl[col_ind[j+0]]);
                    Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, load(val[j]), regs);
                    break;
                }
                default:
                    break;
            }

            dd_real res = reduction(y_hi, y_lo);
            yh[i] = res.x[0];
            yl[i] = res.x[1];
        }
    }

    // D, D, DD
    void matvec(const d_real_SpMat& A, const d_real_vector& x, dd_real_vector& y){
        if(x.size() != y.size()){
            std::cerr << "error bad vector size" << std::endl;
            assert(1);
        }
        if(x.size() != A.get_row()){
            std::cerr << "error bad matrix size" << std::endl;
            assert(1);
        }

        registers regs;
        const int nrows = A.get_row();
        const int* row_ptr = A.row_ptr.data();
        const int* col_ind = A.col_ind.data();
        const double* val = A.val.data();
        const double* xp = x.data();
        double* yh = y.hi.data();
        double* yl = y.lo.data();

#pragma omp parallel for schedule(guided) private(regs)
        for(int i = 0; i < nrows; i++){
            reg y_hi = regs.zeros;
            reg y_lo = regs.zeros;
            const reg zero = regs.zeros;
            const int row_start = row_ptr[i];
            const int row_end = row_ptr[i + 1];
            int j = row_start;

            const int ww = row_end - (SIMD_Length - 1);
            for(; j < ww; j += SIMD_Length){
                Fmad(y_hi, y_lo, y_hi, y_lo, set_all(xp, col_ind, j), zero, load(val[j]), regs);
            }

            switch(row_end - j){
                case 3: {
                    reg x_hi = set(0.0, xp[col_ind[j+2]], xp[col_ind[j+1]], xp[col_ind[j+0]]);
                    Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, zero, load(val[j]), regs);
                    break;
                }
                case 2: {
                    reg x_hi = set(0.0, 0.0, xp[col_ind[j+1]], xp[col_ind[j+0]]);
                    Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, zero, load(val[j]), regs);
                    break;
                }
                case 1: {
                    reg x_hi = set(0.0, 0.0, 0.0, xp[col_ind[j+0]]);
                    Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, zero, load(val[j]), regs);
                    break;
                }
                default:
                    break;
            }

            dd_real res = reduction(y_hi, y_lo);
            yh[i] = res.x[0];
            yl[i] = res.x[1];
        }
    }

    // D, DD, D
    void matvec(const d_real_SpMat& A, const dd_real_vector& x, d_real_vector& y){
        if(x.size() != y.size()){
            std::cerr << "error bad vector size" << std::endl;
            assert(1);
        }
        if(x.size() != A.get_row()){
            std::cerr << "error bad matrix size" << std::endl;
            assert(1);
        }

        registers regs;
        const int nrows = A.get_row();
        const int* row_ptr = A.row_ptr.data();
        const int* col_ind = A.col_ind.data();
        const double* val = A.val.data();
        const double* xh = x.hi.data();
        const double* xl = x.lo.data();
        double* yp = y.data();

#pragma omp parallel for schedule(guided) private(regs)
        for(int i = 0; i < nrows; i++){
            reg y_hi = regs.zeros;
            reg y_lo = regs.zeros;
            const int row_start = row_ptr[i];
            const int row_end = row_ptr[i + 1];
            int j = row_start;

            const int ww = row_end - (SIMD_Length - 1);
            for(; j < ww; j += SIMD_Length){
                Fmad(y_hi, y_lo, y_hi, y_lo, set_all(xh, col_ind, j), set_all(xl, col_ind, j), load(val[j]), regs);
            }

            switch(row_end - j){
                case 3: {
                    reg x_hi = set(0.0, xh[col_ind[j+2]], xh[col_ind[j+1]], xh[col_ind[j+0]]);
                    reg x_lo = set(0.0, xl[col_ind[j+2]], xl[col_ind[j+1]], xl[col_ind[j+0]]);
                    Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, load(val[j]), regs);
                    break;
                }
                case 2: {
                    reg x_hi = set(0.0, 0.0, xh[col_ind[j+1]], xh[col_ind[j+0]]);
                    reg x_lo = set(0.0, 0.0, xl[col_ind[j+1]], xl[col_ind[j+0]]);
                    Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, load(val[j]), regs);
                    break;
                }
                case 1: {
                    reg x_hi = set(0.0, 0.0, 0.0, xh[col_ind[j+0]]);
                    reg x_lo = set(0.0, 0.0, 0.0, xl[col_ind[j+0]]);
                    Fmad(y_hi, y_lo, y_hi, y_lo, x_hi, x_lo, load(val[j]), regs);
                    break;
                }
                default:
                    break;
            }

            yp[i] = reduction(y_hi, y_lo);
        }
    }

    // D, D, D
    void matvec(const d_real_SpMat& A, const d_real_vector& x, d_real_vector& y){
        if(x.size() != y.size()){
            std::cerr << "error bad vector size" << std::endl;
            assert(1);
        }
        if(x.size() != A.get_row()){
            std::cerr << "error bad matrix size" << std::endl;
            assert(1);
        }

        const int nrows = A.get_row();
        const int* row_ptr = A.row_ptr.data();
        const int* col_ind = A.col_ind.data();
        const double* val = A.val.data();
        const double* xp = x.data();
        double* yp = y.data();

#pragma omp parallel for schedule(guided)
        for(int i = 0; i < nrows; i++){
            const int start = row_ptr[i];
            const int end = row_ptr[i + 1];
            double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0;
            int j = start;
            for(; j + 4 <= end; j += 4){
                s0 += val[j + 0] * xp[col_ind[j + 0]];
                s1 += val[j + 1] * xp[col_ind[j + 1]];
                s2 += val[j + 2] * xp[col_ind[j + 2]];
                s3 += val[j + 3] * xp[col_ind[j + 3]];
            }
            double sum = (s0 + s1) + (s2 + s3);
            for(; j < end; j++){
                sum += val[j] * xp[col_ind[j]];
            }
            yp[i] = sum;
        }
    }
#endif
}
