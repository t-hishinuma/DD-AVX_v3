#include<DD-AVX_internal.hpp>
using namespace ddavx_core;

namespace dd_avx{

	dd_real dot(const dd_real_vector& x, const dd_real_vector& y){
		if(x.size() != y.size()){
			std::cerr << "error bad vector size" << std::endl;
			assert(1);
		}
		registers regs;
		const double* xh = x.hi.data();
		const double* xl = x.lo.data();
		const double* yh = y.hi.data();
		const double* yl = y.lo.data();
		const int step4 = 4 * SIMD_Length;

		dd_real dot[omp_get_max_threads()];

#pragma omp parallel private(regs)
		{
			int thN = omp_get_thread_num();
			int i=0, is=0, ie=0;
			get_isie(y.size(), is, ie);

			reg r0_hi = regs.zeros, r0_lo = regs.zeros;
			reg r1_hi = regs.zeros, r1_lo = regs.zeros;
			reg r2_hi = regs.zeros, r2_lo = regs.zeros;
			reg r3_hi = regs.zeros, r3_lo = regs.zeros;

			int ie4 = ie - step4 + 1;
			for(i = is; i < ie4; i += step4){
				Fma(r0_hi, r0_lo, r0_hi, r0_lo, load(xh[i]), load(xl[i]), load(yh[i]), load(yl[i]), regs);
				Fma(r1_hi, r1_lo, r1_hi, r1_lo, load(xh[i + SIMD_Length]), load(xl[i + SIMD_Length]),
				    load(yh[i + SIMD_Length]), load(yl[i + SIMD_Length]), regs);
				Fma(r2_hi, r2_lo, r2_hi, r2_lo, load(xh[i + 2 * SIMD_Length]), load(xl[i + 2 * SIMD_Length]),
				    load(yh[i + 2 * SIMD_Length]), load(yl[i + 2 * SIMD_Length]), regs);
				Fma(r3_hi, r3_lo, r3_hi, r3_lo, load(xh[i + 3 * SIMD_Length]), load(xl[i + 3 * SIMD_Length]),
				    load(yh[i + 3 * SIMD_Length]), load(yl[i + 3 * SIMD_Length]), regs);
			}

			for(; i < (ie - SIMD_Length + 1); i += SIMD_Length){
				Fma(r0_hi, r0_lo, r0_hi, r0_lo, load(xh[i]), load(xl[i]), load(yh[i]), load(yl[i]), regs);
			}

			Add(r0_hi, r0_lo, r0_hi, r0_lo, r1_hi, r1_lo, regs);
			Add(r2_hi, r2_lo, r2_hi, r2_lo, r3_hi, r3_lo, regs);
			Add(r0_hi, r0_lo, r0_hi, r0_lo, r2_hi, r2_lo, regs);
			dot[thN] = reduction(r0_hi, r0_lo);

			for(; i < ie; i++){
				Fma(dot[thN].x[0], dot[thN].x[1], dot[thN].x[0], dot[thN].x[1], xh[i], xl[i], yh[i], yl[i]);
			}
		}

		dd_real tmp = 0;
		for(int i=0; i < omp_get_max_threads(); i++){
			tmp += dot[i];
		}

		return tmp;
	}


	dd_real dot(const d_real_vector& x, const dd_real_vector& y){
		if(x.size() != y.size()){
			std::cerr << "error bad vector size" << std::endl;
			assert(1);
		}
		registers regs;
		const double* xp = x.data();
		const double* yh = y.hi.data();
		const double* yl = y.lo.data();
		const int step4 = 4 * SIMD_Length;

		dd_real dot[omp_get_max_threads()];

#pragma omp parallel private(regs)
		{
			int thN = omp_get_thread_num();
			int i=0, is=0, ie=0;
			get_isie(y.size(), is, ie);

			reg r0_hi = regs.zeros, r0_lo = regs.zeros;
			reg r1_hi = regs.zeros, r1_lo = regs.zeros;
			reg r2_hi = regs.zeros, r2_lo = regs.zeros;
			reg r3_hi = regs.zeros, r3_lo = regs.zeros;

			int ie4 = ie - step4 + 1;
			for(i = is; i < ie4; i += step4){
				Fmad(r0_hi, r0_lo, r0_hi, r0_lo, load(yh[i]), load(yl[i]), load(xp[i]), regs);
				Fmad(r1_hi, r1_lo, r1_hi, r1_lo, load(yh[i + SIMD_Length]), load(yl[i + SIMD_Length]),
				     load(xp[i + SIMD_Length]), regs);
				Fmad(r2_hi, r2_lo, r2_hi, r2_lo, load(yh[i + 2 * SIMD_Length]), load(yl[i + 2 * SIMD_Length]),
				     load(xp[i + 2 * SIMD_Length]), regs);
				Fmad(r3_hi, r3_lo, r3_hi, r3_lo, load(yh[i + 3 * SIMD_Length]), load(yl[i + 3 * SIMD_Length]),
				     load(xp[i + 3 * SIMD_Length]), regs);
			}

			for(; i < (ie - SIMD_Length + 1); i += SIMD_Length){
				Fmad(r0_hi, r0_lo, r0_hi, r0_lo, load(yh[i]), load(yl[i]), load(xp[i]), regs);
			}

			Add(r0_hi, r0_lo, r0_hi, r0_lo, r1_hi, r1_lo, regs);
			Add(r2_hi, r2_lo, r2_hi, r2_lo, r3_hi, r3_lo, regs);
			Add(r0_hi, r0_lo, r0_hi, r0_lo, r2_hi, r2_lo, regs);
			dot[thN] = reduction(r0_hi, r0_lo);

			for(; i < ie; i++){
				Fmad(dot[thN].x[0], dot[thN].x[1], dot[thN].x[0], dot[thN].x[1], yh[i], yl[i], xp[i]);
			}
		}

		dd_real tmp = 0;
		for(int i=0; i < omp_get_max_threads(); i++){
			tmp += dot[i];
		}

		return tmp;
	}

	dd_real dot(const dd_real_vector& x, const d_real_vector& y){
		if(x.size() != y.size()){
			std::cerr << "error bad vector size" << std::endl;
			assert(1);
		}
		registers regs;
		const double* xh = x.hi.data();
		const double* xl = x.lo.data();
		const double* yp = y.data();
		const int step4 = 4 * SIMD_Length;

		dd_real dot[omp_get_max_threads()];

#pragma omp parallel private(regs)
		{
			int thN = omp_get_thread_num();
			int i=0, is=0, ie=0;
			get_isie(y.size(), is, ie);

			reg r0_hi = regs.zeros, r0_lo = regs.zeros;
			reg r1_hi = regs.zeros, r1_lo = regs.zeros;
			reg r2_hi = regs.zeros, r2_lo = regs.zeros;
			reg r3_hi = regs.zeros, r3_lo = regs.zeros;

			int ie4 = ie - step4 + 1;
			for(i = is; i < ie4; i += step4){
				Fmad(r0_hi, r0_lo, r0_hi, r0_lo, load(xh[i]), load(xl[i]), load(yp[i]), regs);
				Fmad(r1_hi, r1_lo, r1_hi, r1_lo, load(xh[i + SIMD_Length]), load(xl[i + SIMD_Length]),
				     load(yp[i + SIMD_Length]), regs);
				Fmad(r2_hi, r2_lo, r2_hi, r2_lo, load(xh[i + 2 * SIMD_Length]), load(xl[i + 2 * SIMD_Length]),
				     load(yp[i + 2 * SIMD_Length]), regs);
				Fmad(r3_hi, r3_lo, r3_hi, r3_lo, load(xh[i + 3 * SIMD_Length]), load(xl[i + 3 * SIMD_Length]),
				     load(yp[i + 3 * SIMD_Length]), regs);
			}

			for(; i < (ie - SIMD_Length + 1); i += SIMD_Length){
				Fmad(r0_hi, r0_lo, r0_hi, r0_lo, load(xh[i]), load(xl[i]), load(yp[i]), regs);
			}

			Add(r0_hi, r0_lo, r0_hi, r0_lo, r1_hi, r1_lo, regs);
			Add(r2_hi, r2_lo, r2_hi, r2_lo, r3_hi, r3_lo, regs);
			Add(r0_hi, r0_lo, r0_hi, r0_lo, r2_hi, r2_lo, regs);
			dot[thN] = reduction(r0_hi, r0_lo);

			for(; i < ie; i++){
				Fmad(dot[thN].x[0], dot[thN].x[1], dot[thN].x[0], dot[thN].x[1], xh[i], xl[i], yp[i]);
			}
		}

		dd_real tmp = 0;
		for(int i=0; i < omp_get_max_threads(); i++){
			tmp += dot[i];
		}

		return tmp;
	}

	dd_real dot(const d_real_vector& x, const d_real_vector& y){
		if(x.size() != y.size()){
			std::cerr << "error bad vector size" << std::endl;
			assert(1);
		}
		registers regs;
		const double* xp = x.data();
		const double* yp = y.data();
		const int step4 = 4 * SIMD_Length;

		dd_real dot[omp_get_max_threads()];

#pragma omp parallel private(regs)
		{
			int thN = omp_get_thread_num();
			int i=0, is=0, ie=0;
			get_isie(y.size(), is, ie);

			reg r0_hi = regs.zeros, r0_lo = regs.zeros;
			reg r1_hi = regs.zeros, r1_lo = regs.zeros;
			reg r2_hi = regs.zeros, r2_lo = regs.zeros;
			reg r3_hi = regs.zeros, r3_lo = regs.zeros;
			reg zero = regs.zeros;

			int ie4 = ie - step4 + 1;
			for(i = is; i < ie4; i += step4){
				Fmad(r0_hi, r0_lo, r0_hi, r0_lo, load(xp[i]), zero, load(yp[i]), regs);
				Fmad(r1_hi, r1_lo, r1_hi, r1_lo, load(xp[i + SIMD_Length]), zero, load(yp[i + SIMD_Length]), regs);
				Fmad(r2_hi, r2_lo, r2_hi, r2_lo, load(xp[i + 2 * SIMD_Length]), zero, load(yp[i + 2 * SIMD_Length]), regs);
				Fmad(r3_hi, r3_lo, r3_hi, r3_lo, load(xp[i + 3 * SIMD_Length]), zero, load(yp[i + 3 * SIMD_Length]), regs);
			}

			for(; i < (ie - SIMD_Length + 1); i += SIMD_Length){
				Fmad(r0_hi, r0_lo, r0_hi, r0_lo, load(xp[i]), zero, load(yp[i]), regs);
			}

			Add(r0_hi, r0_lo, r0_hi, r0_lo, r1_hi, r1_lo, regs);
			Add(r2_hi, r2_lo, r2_hi, r2_lo, r3_hi, r3_lo, regs);
			Add(r0_hi, r0_lo, r0_hi, r0_lo, r2_hi, r2_lo, regs);
			dot[thN] = reduction(r0_hi, r0_lo);

			for(; i < ie; i++){
				Fmad(dot[thN].x[0], dot[thN].x[1], dot[thN].x[0], dot[thN].x[1], xp[i], 0.0, yp[i]);
			}
		}

		dd_real tmp = 0;
		for(int i=0; i < omp_get_max_threads(); i++){
			tmp += dot[i];
		}

		return tmp;
	}
}
