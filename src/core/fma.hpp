#pragma once
#ifndef DD_AVX_CORE_FMA_HPP_
#define DD_AVX_CORE_FMA_HPP_

namespace ddavx_core{

	//d = a + b * c
	inline void Fma(
			reg& d_hi, reg& d_lo,
			const reg& a_hi, const reg& a_lo,
			const reg& b_hi, const reg& b_lo,
			const reg& c_hi, const reg& c_lo,
			registers& c
			)
	{
		reg bh = b_hi;
		reg ch = c_hi;
		reg bl = b_lo;
		reg cl = c_lo;
		reg p1, p2;

#if defined USE_FMA
		(void)c;
		p1 = mul(bh, ch);
		p2 = fmsub(bh, ch, p1);
		p2 = fmadd(bh, cl, p2);
		p2 = fmadd(bl, ch, p2);
		ch = add(p1, p2);
#else
		p1 = mul(bh, ch);
		reg sh0 = mul(c.sp, bh);
		reg sl0 = mul(c.sp, ch);
		reg th0 = sub(sh0, bh);
		reg tl0 = sub(sl0, ch);
		sh0 = sub(sh0, th0);
		sl0 = sub(sl0, tl0);
		reg t10 = mul(bh, cl);
		reg wh0 = sub(bh, sh0);
		reg t20 = mul(ch, bl);
		reg wl0 = sub(ch, sl0);
		reg t00 = mul(wh0, wl0);
		p2 = mul(sh0, sl0);
		sh0 = mul(sh0, wl0);
		sl0 = mul(sl0, wh0);
		p2 = sub(p2, p1);
		p2 = add(p2, sh0);
		p2 = add(p2, sl0);
		p2 = add(p2, t00);
		p2 = add(p2, t10);
		p2 = add(p2, t20);
		ch = add(p1, p2);
#endif

		reg t1 = sub(ch, p1);
		p2 = sub(p2, t1);
		bh = a_hi;
		bl = a_lo;

		reg sh = add(bh, ch);
		reg th = sub(sh, bh);
		reg t0 = sub(sh, th);
		ch = sub(ch, th);
		bh = sub(bh, t0);
		bh = add(bh, ch);
		reg sl = add(bl, p2);
		th = sub(sl, bl);
		t0 = sub(sl, th);
		p2 = sub(p2, th);
		bl = sub(bl, t0);
		bl = add(bl, p2);
		bh = add(bh, sl);
		th = add(sh, bh);
		sh = sub(th, sh);
		bh = sub(bh, sh);
		bh = add(bh, bl);
		sh = add(th, bh);

		d_hi = sh;
		sh = sub(sh, th);
		bh = sub(bh, sh);
		d_lo = bh;
	}

	inline void Fma(
			reg& d_hi,
			const reg& a_hi, const reg& a_lo,
			const reg& b_hi, const reg& b_lo,
			const reg& c_hi, const reg& c_lo,
			registers& c
			)
	{
		reg bh = b_hi;
		reg ch = c_hi;
		reg bl = b_lo;
		reg cl = c_lo;
		reg p1, p2;

#if defined USE_FMA
		(void)c;
		p1 = mul(bh, ch);
		p2 = fmsub(bh, ch, p1);
		p2 = fmadd(bh, cl, p2);
		p2 = fmadd(bl, ch, p2);
		ch = add(p1, p2);
#else
		p1 = mul(bh, ch);
		reg sh0 = mul(c.sp, bh);
		reg sl0 = mul(c.sp, ch);
		reg th0 = sub(sh0, bh);
		reg tl0 = sub(sl0, ch);
		sh0 = sub(sh0, th0);
		sl0 = sub(sl0, tl0);
		reg t10 = mul(bh, cl);
		reg wh0 = sub(bh, sh0);
		reg t20 = mul(ch, bl);
		reg wl0 = sub(ch, sl0);
		reg t00 = mul(wh0, wl0);
		p2 = mul(sh0, sl0);
		sh0 = mul(sh0, wl0);
		sl0 = mul(sl0, wh0);
		p2 = sub(p2, p1);
		p2 = add(p2, sh0);
		p2 = add(p2, sl0);
		p2 = add(p2, t00);
		p2 = add(p2, t10);
		p2 = add(p2, t20);
		ch = add(p1, p2);
#endif

		reg t1 = sub(ch, p1);
		p2 = sub(p2, t1);
		bh = a_hi;
		bl = a_lo;

		reg sh = add(bh, ch);
		reg th = sub(sh, bh);
		reg t0 = sub(sh, th);
		ch = sub(ch, th);
		bh = sub(bh, t0);
		bh = add(bh, ch);
		reg sl = add(bl, p2);
		th = sub(sl, bl);
		t0 = sub(sl, th);
		p2 = sub(p2, th);
		bl = sub(bl, t0);
		bl = add(bl, p2);
		bh = add(bh, sl);
		th = add(sh, bh);
		sh = sub(th, sh);
		bh = sub(bh, sh);
		bh = add(bh, bl);
		sh = add(th, bh);

		d_hi = sh;
	}

	inline void Fmad(
			reg& d_hi, reg& d_lo,
			const reg& a_hi, const reg& a_lo,
			const reg& b_hi, const reg& b_lo,
			const reg& c_hi,
			registers& c
			)
	{
		reg bh = b_hi;
		reg bl = b_lo;
		reg ch = c_hi;
		reg p1, p2;

#if defined USE_FMA
		(void)c;
		p1 = mul(bh, ch);
		p2 = fmsub(bh, ch, p1);
		p2 = fmadd(bl, ch, p2);
		ch = add(p1, p2);
#else
		p1 = mul(bh, ch);
		bl = mul(bl, ch);
		reg sh0 = mul(c.sp, bh);
		reg th0 = sub(sh0, bh);
		sh0 = sub(sh0, th0);
		bh = sub(bh, sh0);
		reg sl0 = mul(c.sp, ch);
		reg tl0 = sub(sl0, ch);
		sl0 = sub(sl0, tl0);
		ch = sub(ch, sl0);
		reg t20 = mul(bh, ch);
		p2 = mul(sh0, sl0);
		reg t00 = mul(sh0, ch);
		reg t10 = mul(sl0, bh);
		p2 = sub(p2, p1);
		p2 = add(p2, t00);
		p2 = add(p2, t10);
		p2 = add(p2, t20);
		p2 = add(p2, bl);
		ch = add(p1, p2);
#endif
		reg t1 = sub(ch, p1);
		p2 = sub(p2, t1);
		bh = a_hi;
		bl = a_lo;

		reg sh = add(bh, ch);
		reg th = sub(sh, bh);
		reg t0 = sub(sh, th);
		ch = sub(ch, th);
		bh = sub(bh, t0);
		bh = add(bh, ch);
		reg sl = add(bl, p2);
		th = sub(sl, bl);
		t0 = sub(sl, th);
		p2 = sub(p2, th);
		bl = sub(bl, t0);
		bl = add(bl, p2);
		bh = add(bh, sl);
		th = add(sh, bh);
		sh = sub(th, sh);
		bh = sub(bh, sh);
		bh = add(bh, bl);
		sh = add(th, bh);

		d_hi = sh;
		sh = sub(sh, th);
		bh = sub(bh, sh);
		d_lo = bh;
	}

	inline void Fmad(
			double& d_hi, double& d_lo,
			const double& a_hi, const double& a_lo,
			const double& b_hi, const double& b_lo,
			const double& c_hi)
	{
		dd_real a, b, c, d;
		d.x[0] = d_hi; d.x[1] = d_lo;
		a.x[0] = a_hi; a.x[1] = a_lo;
		b.x[0] = b_hi; b.x[1] = b_lo;
		c.x[0] = c_hi; c.x[1] = 0.0;
		d = a + b * c;

		d_hi = d.x[0], d_lo = d.x[1];
	}

	inline void Fma(
			double& d_hi, double& d_lo,
			const double& a_hi, const double& a_lo,
			const double& b_hi, const double& b_lo,
			const double& c_hi, const double& c_lo)
	{
		dd_real a, b, c, d;
		d.x[0] = d_hi; d.x[1] = d_lo;
		a.x[0] = a_hi; a.x[1] = a_lo;
		b.x[0] = b_hi; b.x[1] = b_lo;
		c.x[0] = c_hi; c.x[1] = c_lo;
		d = a + b * c;

		d_hi = d.x[0], d_lo = d.x[1];
	}

	inline void Fma(
			double& d_hi, 
			const double& a_hi, const double& a_lo,
			const double& b_hi, const double& b_lo,
			const double& c_hi, const double& c_lo)
	{
		dd_real a, b, c, d;
		d.x[0] = d_hi; d.x[1] = 0.0;
		a.x[0] = a_hi; a.x[1] = a_lo;
		b.x[0] = b_hi; b.x[1] = b_lo;
		c.x[0] = c_hi; c.x[1] = c_lo;
		d = a + b * c;

		d_hi = d.x[0];
	}
}
#endif
