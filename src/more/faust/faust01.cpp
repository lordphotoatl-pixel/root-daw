// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

class Ffl_dopplerSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFfl_dopplerSIG0() {
		return 0;
	}
	int getNumOutputsFfl_dopplerSIG0() {
		return 1;
	}
	void instanceInitFfl_dopplerSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFfl_dopplerSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Ffl_dopplerSIG0* newFfl_dopplerSIG0() { return (Ffl_dopplerSIG0*)new Ffl_dopplerSIG0(); }
static void deleteFfl_dopplerSIG0(Ffl_dopplerSIG0* dsp) { delete dsp; }
class Ffl_dopplerSIG1 {
  private:
	int iVec3[2];
	int iRec3[2];
  public:
	int getNumInputsFfl_dopplerSIG1() {
		return 0;
	}
	int getNumOutputsFfl_dopplerSIG1() {
		return 1;
	}
	void instanceInitFfl_dopplerSIG1(int sample_rate) {
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iVec3[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec3[l7] = 0;
		}
	}
	void fillFfl_dopplerSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec3[0] = 1;
			iRec3[0] = (iVec3[1] + iRec3[1]) % 65536;
			table[i2] = std::cos(9.58738e-05f * float(iRec3[0]));
			iVec3[1] = iVec3[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Ffl_dopplerSIG1* newFfl_dopplerSIG1() { return (Ffl_dopplerSIG1*)new Ffl_dopplerSIG1(); }
static void deleteFfl_dopplerSIG1(Ffl_dopplerSIG1* dsp) { delete dsp; }
static float ftbl0Ffl_dopplerSIG0[65536];
static float ftbl1Ffl_dopplerSIG1[65536];
class Ffl_doppler : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider1;
	int IOTA0;
	float fVec2[8192];
	int iConst3;
	float fConst4;
	float fConst5;
	float fConst6;
 public:
	Ffl_doppler() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffl_dopplerSIG0* sig0 = newFfl_dopplerSIG0();
		sig0->instanceInitFfl_dopplerSIG0(sample_rate);
		sig0->fillFfl_dopplerSIG0(65536, ftbl0Ffl_dopplerSIG0);
		Ffl_dopplerSIG1* sig1 = newFfl_dopplerSIG1();
		sig1->instanceInitFfl_dopplerSIG1(sample_rate);
		sig1->fillFfl_dopplerSIG1(65536, ftbl1Ffl_dopplerSIG1);
		deleteFfl_dopplerSIG0(sig0);
		deleteFfl_dopplerSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		float fConst2 = 0.5f * fConst0;
		iConst3 = int(fConst2) + 1;
		fConst4 = float(iConst3);
		fConst5 = 0.02f * fConst0;
		fConst6 = fConst2 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(0.5f);
	}
	virtual void instanceClear() {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec1[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec1[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec2[l4] = 0;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 8192; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_doppler* clone() {
		return new Ffl_doppler();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00395f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Distance", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst1 * float(fHslider0);
		float fSlow1 = 1.0737418e+09f * (fSlow0 - std::rint(fSlow0));
		float fSlow2 = std::floor(fSlow1);
		int iSlow3 = int(16777216.0f * (fSlow1 - fSlow2));
		int iSlow4 = int(fSlow2);
		float fSlow5 = float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535));
			float fTemp3 = fSlow5 * ftbl0Ffl_dopplerSIG0[iTemp2];
			float fTemp4 = float(input0[i0]) + float(input1[i0]);
			fVec2[IOTA0 & 8191] = fTemp4;
			float fTemp5 = std::max<float>(0.0f, std::min<float>(fConst5 * (fTemp3 + 1.0f), fConst6));
			int iTemp6 = int(std::min<float>(fConst4, fTemp5));
			float fTemp7 = std::floor(fTemp5);
			output0[i0] = FAUSTFLOAT(0.5f * (fVec2[(IOTA0 - std::min<int>(iConst3, std::max<int>(0, iTemp6))) & 8191] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fVec2[(IOTA0 - std::min<int>(iConst3, std::max<int>(0, iTemp6 + 1))) & 8191]) * (1.0f - 0.6f * std::fabs(fTemp3)));
			float fTemp8 = fSlow5 * ftbl1Ffl_dopplerSIG1[iTemp2];
			float fTemp9 = std::max<float>(0.0f, std::min<float>(fConst5 * (fTemp8 + 1.0f), fConst6));
			int iTemp10 = int(std::min<float>(fConst4, fTemp9));
			float fTemp11 = std::floor(fTemp9);
			output1[i0] = FAUSTFLOAT(0.5f * (fVec2[(IOTA0 - std::min<int>(iConst3, std::max<int>(0, iTemp10))) & 8191] * (fTemp11 + (1.0f - fTemp9)) + (fTemp9 - fTemp11) * fVec2[(IOTA0 - std::min<int>(iConst3, std::max<int>(0, iTemp10 + 1))) & 8191]) * (1.0f - 0.6f * std::fabs(fTemp8)));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFfl_doppler()    { return new Ffl_doppler(); }

static float Ffl_softquad_faustpower2_f(float value) {
	return value * value;
}
class Ffl_softquad : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
 public:
	Ffl_softquad() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(8.0f);
		fHslider1 = FAUSTFLOAT(-3.0f);
	}
	virtual void instanceClear() {
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_softquad* clone() {
		return new Ffl_softquad();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider0, FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Output", &fHslider1, FAUSTFLOAT(-3.0f), FAUSTFLOAT(-18.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.024f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = 2.0f * fSlow0;
		float fSlow2 = std::pow(1e+01f, 0.05f * float(fHslider1));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fSlow0 * fTemp0;
			float fTemp2 = std::fabs(fTemp1);
			float fTemp3 = float((fTemp1 > 0.0f) - (fTemp1 < 0.0f));
			output0[i0] = FAUSTFLOAT(fSlow2 * ((fTemp2 < 0.33333334f) ? fSlow1 * fTemp0 : ((fTemp2 <= 0.6666667f) ? 0.33333334f * fTemp3 * (3.0f - Ffl_softquad_faustpower2_f(2.0f - 3.0f * fTemp2)) : fTemp3)));
			float fTemp4 = float(input1[i0]);
			float fTemp5 = fSlow0 * fTemp4;
			float fTemp6 = std::fabs(fTemp5);
			float fTemp7 = float((fTemp5 > 0.0f) - (fTemp5 < 0.0f));
			output1[i0] = FAUSTFLOAT(fSlow2 * ((fTemp6 < 0.33333334f) ? fSlow1 * fTemp4 : ((fTemp6 <= 0.6666667f) ? 0.33333334f * fTemp7 * (3.0f - Ffl_softquad_faustpower2_f(2.0f - 3.0f * fTemp6)) : fTemp7)));
		}
	}
};
dsp* makeFfl_softquad()    { return new Ffl_softquad(); }

static float Ffl_p90_faustpower2_f(float value) {
	return value * value;
}
class Ffl_p90 : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec5[2];
	int iRec6[2];
	float fConst2;
	float fConst5;
	float fRec16[2];
	float fConst6;
	float fRec13[2];
	float fRec14[2];
	float fRec10[2];
	float fRec11[2];
	float fRec7[2];
	float fRec8[2];
	float fRec2[2];
	float fRec3[2];
	float fConst8;
	float fConst9;
	float fRec0[2];
	float fRec32[2];
	float fRec29[2];
	float fRec30[2];
	float fRec26[2];
	float fRec27[2];
	float fRec23[2];
	float fRec24[2];
	float fRec20[2];
	float fRec21[2];
	float fRec18[2];
 public:
	Ffl_p90() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 10638298.0f / fConst0;
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(104.166664f / fConst0, 1.5676547f)));
		float fConst4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = 2.0f * fConst3 * fConst4;
		fConst6 = 0.9791667f * fConst4;
		float fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(70.92199f / fConst0, 1.5676547f)));
		fConst8 = std::min<float>(3.4028235e+38f, 1.0f / (fConst7 + 1.0f));
		fConst9 = 2.0f * fConst7 * fConst8;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec5[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec6[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec16[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec13[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec14[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec10[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec11[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec7[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec8[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec2[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec3[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec0[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec32[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec29[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec30[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec26[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec27[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec23[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec24[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec20[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec21[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec18[l22] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_p90* clone() {
		return new Ffl_p90();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.05f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00795f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst1 * float(fHslider0);
		float fSlow1 = 1.0737418e+09f * (fSlow0 - std::rint(fSlow0));
		float fSlow2 = std::floor(fSlow1);
		int iSlow3 = int(16777216.0f * (fSlow1 - fSlow2));
		int iSlow4 = int(fSlow2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec6[1];
			iRec5[0] = ((iTemp0) ? 0 : (iSlow4 + iRec5[1] + (iTemp1 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec5[0] >> 6);
			float fTemp3 = 5.9604645e-08f * fTemp2;
			float fTemp4 = 0.15f * ((fTemp3 < 0.65f) ? 1.8339891e-07f * fTemp2 + -1.0f : 1.0f - 5.714286f * (fTemp3 + -0.65f));
			float fTemp5 = fTemp4 + 0.171f;
			int iTemp6 = fTemp5 < 0.0f;
			float fTemp7 = Ffl_p90_faustpower2_f(0.49480456f * (fTemp4 + -1.85f) + 1.0f);
			float fTemp8 = std::tan(std::min<float>(fConst2 * (((iTemp6) ? 0.0f : ((fRec3[1] <= fTemp5) ? 0.0026280219f * (fTemp4 + (0.171f - 0.5f * fRec3[1])) : 0.005367f * (fTemp7 * (0.004f * fRec3[1] + 1.0f) / std::max<float>(fRec3[1], 1e-09f)))) + 4.1666666e-05f), 0.7853982f));
			float fTemp9 = std::tan(std::min<float>(fConst2 * (((iTemp6) ? 0.0f : ((fRec8[1] <= fTemp5) ? 0.0026280219f * (fTemp4 + (0.171f - 0.5f * fRec8[1])) : 0.005367f * (fTemp7 * (0.004f * fRec8[1] + 1.0f) / std::max<float>(fRec8[1], 1e-09f)))) + 4.1666666e-05f), 0.7853982f));
			float fTemp10 = std::tan(std::min<float>(fConst2 * (((iTemp6) ? 0.0f : ((fRec11[1] <= fTemp5) ? 0.0026280219f * (fTemp4 + (0.171f - 0.5f * fRec11[1])) : 0.005367f * (fTemp7 * (0.004f * fRec11[1] + 1.0f) / std::max<float>(fRec11[1], 1e-09f)))) + 4.1666666e-05f), 0.7853982f));
			float fTemp11 = std::tan(std::min<float>(fConst2 * (((iTemp6) ? 0.0f : ((fRec14[1] <= fTemp5) ? 0.0026280219f * (fTemp4 + (0.171f - 0.5f * fRec14[1])) : 0.005367f * (fTemp7 * (0.004f * fRec14[1] + 1.0f) / std::max<float>(fRec14[1], 1e-09f)))) + 4.1666666e-05f), 0.7853982f));
			float fTemp12 = float(input0[i0]) - fRec16[1];
			fRec16[0] = fRec16[1] + fConst5 * fTemp12;
			float fRec17 = fConst6 * fTemp12;
			float fTemp13 = (fRec17 * fTemp11 + fRec13[1]) / (fTemp11 + 1.0f);
			float fTemp14 = 2.0f * fTemp13;
			fRec13[0] = fTemp14 - fRec13[1];
			fRec14[0] = fRec17 - fTemp13;
			float fRec15 = fRec17 - fTemp14;
			float fTemp15 = (fRec15 * fTemp10 + fRec10[1]) / (fTemp10 + 1.0f);
			float fTemp16 = 2.0f * fTemp15;
			fRec10[0] = fTemp16 - fRec10[1];
			fRec11[0] = fRec15 - fTemp15;
			float fRec12 = fRec15 - fTemp16;
			float fTemp17 = (fRec12 * fTemp9 + fRec7[1]) / (fTemp9 + 1.0f);
			float fTemp18 = 2.0f * fTemp17;
			fRec7[0] = fTemp18 - fRec7[1];
			fRec8[0] = fRec12 - fTemp17;
			float fRec9 = fRec12 - fTemp18;
			float fTemp19 = (fRec9 * fTemp8 + fRec2[1]) / (fTemp8 + 1.0f);
			float fTemp20 = 2.0f * fTemp19;
			fRec2[0] = fTemp20 - fRec2[1];
			fRec3[0] = fRec9 - fTemp19;
			float fRec4 = fRec9 - fTemp20;
			float fTemp21 = 0.5f * (fRec17 + fRec4) - fRec0[1];
			fRec0[0] = fRec0[1] + fConst9 * fTemp21;
			float fRec1 = fConst8 * fTemp21;
			output0[i0] = FAUSTFLOAT(-1.788f * fRec1);
			float fTemp22 = std::tan(std::min<float>(fConst2 * (((iTemp6) ? 0.0f : ((fRec21[1] <= fTemp5) ? 0.0026280219f * (fTemp4 + (0.171f - 0.5f * fRec21[1])) : 0.005367f * (fTemp7 * (0.004f * fRec21[1] + 1.0f) / std::max<float>(fRec21[1], 1e-09f)))) + 4.1666666e-05f), 0.7853982f));
			float fTemp23 = std::tan(std::min<float>(fConst2 * (((iTemp6) ? 0.0f : ((fRec24[1] <= fTemp5) ? 0.0026280219f * (fTemp4 + (0.171f - 0.5f * fRec24[1])) : 0.005367f * (fTemp7 * (0.004f * fRec24[1] + 1.0f) / std::max<float>(fRec24[1], 1e-09f)))) + 4.1666666e-05f), 0.7853982f));
			float fTemp24 = std::tan(std::min<float>(fConst2 * (((iTemp6) ? 0.0f : ((fRec27[1] <= fTemp5) ? 0.0026280219f * (fTemp4 + (0.171f - 0.5f * fRec27[1])) : 0.005367f * (fTemp7 * (0.004f * fRec27[1] + 1.0f) / std::max<float>(fRec27[1], 1e-09f)))) + 4.1666666e-05f), 0.7853982f));
			float fTemp25 = std::tan(std::min<float>(fConst2 * (((iTemp6) ? 0.0f : ((fRec30[1] <= fTemp5) ? 0.0026280219f * (fTemp4 + (0.171f - 0.5f * fRec30[1])) : 0.005367f * (fTemp7 * (0.004f * fRec30[1] + 1.0f) / std::max<float>(fRec30[1], 1e-09f)))) + 4.1666666e-05f), 0.7853982f));
			float fTemp26 = float(input1[i0]) - fRec32[1];
			fRec32[0] = fRec32[1] + fConst5 * fTemp26;
			float fRec33 = fConst6 * fTemp26;
			float fTemp27 = (fRec33 * fTemp25 + fRec29[1]) / (fTemp25 + 1.0f);
			float fTemp28 = 2.0f * fTemp27;
			fRec29[0] = fTemp28 - fRec29[1];
			fRec30[0] = fRec33 - fTemp27;
			float fRec31 = fRec33 - fTemp28;
			float fTemp29 = (fRec31 * fTemp24 + fRec26[1]) / (fTemp24 + 1.0f);
			float fTemp30 = 2.0f * fTemp29;
			fRec26[0] = fTemp30 - fRec26[1];
			fRec27[0] = fRec31 - fTemp29;
			float fRec28 = fRec31 - fTemp30;
			float fTemp31 = (fRec28 * fTemp23 + fRec23[1]) / (fTemp23 + 1.0f);
			float fTemp32 = 2.0f * fTemp31;
			fRec23[0] = fTemp32 - fRec23[1];
			fRec24[0] = fRec28 - fTemp31;
			float fRec25 = fRec28 - fTemp32;
			float fTemp33 = (fRec25 * fTemp22 + fRec20[1]) / (fTemp22 + 1.0f);
			float fTemp34 = 2.0f * fTemp33;
			fRec20[0] = fTemp34 - fRec20[1];
			fRec21[0] = fRec25 - fTemp33;
			float fRec22 = fRec25 - fTemp34;
			float fTemp35 = 0.5f * (fRec33 + fRec22) - fRec18[1];
			fRec18[0] = fRec18[1] + fConst9 * fTemp35;
			float fRec19 = fConst8 * fTemp35;
			output1[i0] = FAUSTFLOAT(-1.788f * fRec19);
			iVec0[1] = iVec0[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			fRec16[1] = fRec16[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec32[1] = fRec32[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec18[1] = fRec18[0];
		}
	}
};
dsp* makeFfl_p90()    { return new Ffl_p90(); }

class Ffl_flanger : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fEntry0;
	int IOTA0;
	float fVec0[1024];
	FAUSTFLOAT fHslider3;
	float fRec0[2];
	float fVec1[1024];
	FAUSTFLOAT fHslider4;
	float fRec1[2];
	int fSampleRate;
 public:
	Ffl_flanger() {}
	virtual int getNumInputs() {
		return 1;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fEntry0 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(1e+02f);
		fHslider4 = FAUSTFLOAT(1.2e+02f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 1024; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 1024; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec1[l3] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_flanger* clone() {
		return new Ffl_flanger();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Delay", &fHslider3, FAUSTFLOAT(1e+02f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(0.59f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->addHorizontalSlider("Offset", &fHslider4, FAUSTFLOAT(1.2e+02f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(0.59f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00495f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Feedback", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(-0.95f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.0019f));
		ui_interface->declare(&fEntry0, "6", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Off':0;'On':1}");
		ui_interface->addNumEntry("Invert", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider1);
		float fSlow1 = ((int(float(fHslider0))) ? -fSlow0 : fSlow0);
		float fSlow2 = float(fHslider2);
		float fSlow3 = float(fEntry0);
		float fSlow4 = std::max<float>(0.0f, std::max<float>(0.0f, float(fHslider3) + -1.0f));
		int iSlow5 = int(std::min<float>(4097.0f, fSlow4));
		int iSlow6 = std::min<int>(4097, std::max<int>(0, iSlow5 + 1));
		float fSlow7 = std::floor(fSlow4);
		float fSlow8 = fSlow4 - fSlow7;
		int iSlow9 = std::min<int>(4097, std::max<int>(0, iSlow5));
		float fSlow10 = fSlow7 + (1.0f - fSlow4);
		float fSlow11 = std::max<float>(0.0f, std::max<float>(0.0f, float(fHslider4) + -1.0f));
		int iSlow12 = int(std::min<float>(4097.0f, fSlow11));
		int iSlow13 = std::min<int>(4097, std::max<int>(0, iSlow12 + 1));
		float fSlow14 = std::floor(fSlow11);
		float fSlow15 = fSlow11 - fSlow14;
		int iSlow16 = std::min<int>(4097, std::max<int>(0, iSlow12));
		float fSlow17 = fSlow14 + (1.0f - fSlow11);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow3 + fSlow2 * fRec0[1];
			fVec0[IOTA0 & 1023] = fTemp0;
			fRec0[0] = fSlow10 * fVec0[(IOTA0 - iSlow9) & 1023] + fSlow8 * fVec0[(IOTA0 - iSlow6) & 1023];
			output0[i0] = FAUSTFLOAT(0.5f * (fSlow3 + fRec0[1] * fSlow1));
			float fTemp1 = float(input0[i0]);
			float fTemp2 = fTemp1 + fSlow2 * fRec1[1];
			fVec1[IOTA0 & 1023] = fTemp2;
			fRec1[0] = fSlow17 * fVec1[(IOTA0 - iSlow16) & 1023] + fSlow15 * fVec1[(IOTA0 - iSlow13) & 1023];
			output1[i0] = FAUSTFLOAT(0.5f * (fTemp1 + fSlow1 * fRec1[1]));
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFfl_flanger()    { return new Ffl_flanger(); }

/* link with : "" */
static float Ffl_phaser2_faustpower2_f(float value) {
	return value * value;
}
static float Ffl_phaser2_faustpower3_f(float value) {
	return value * value * value;
}
class Ffl_phaser2 : public dsp {
 private:
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fHslider0;
	int iVec0[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider3;
	float fConst2;
	int iRec7[2];
	int iRec8[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fRec4[2];
	float fRec5[2];
	FAUSTFLOAT fHslider6;
	float fRec1[2];
	float fRec2[2];
	float fRec9[2];
	float fRec10[2];
	float fRec12[2];
	float fRec13[2];
	float fRec0[2];
	float fRec19[2];
	float fRec20[2];
	float fRec16[2];
	float fRec17[2];
	float fRec22[2];
	float fRec23[2];
	float fRec25[2];
	float fRec26[2];
	float fRec15[2];
 public:
	Ffl_phaser2() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 3.1415927f / fConst0;
		fConst2 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fEntry0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(1e+03f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(1.2e+03f);
		fHslider5 = FAUSTFLOAT(1e+02f);
		fHslider6 = FAUSTFLOAT(1.5f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec7[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec8[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec4[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec9[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec10[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec12[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec13[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec0[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec19[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec20[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec16[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec17[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec22[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec23[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec25[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec26[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec15[l20] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_phaser2* clone() {
		return new Ffl_phaser2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Width", &fHslider2, FAUSTFLOAT(1e+03f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(5e+03f), FAUSTFLOAT(4.99f));
		ui_interface->declare(&fHslider5, "2", "");
		ui_interface->declare(&fHslider5, "scale", "log");
		ui_interface->declare(&fHslider5, "unit", "Hz");
		ui_interface->addHorizontalSlider("Lowest", &fHslider5, FAUSTFLOAT(1e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.98f));
		ui_interface->declare(&fHslider6, "3", "");
		ui_interface->addHorizontalSlider("Ratio", &fHslider6, FAUSTFLOAT(1.5f), FAUSTFLOAT(1.1f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0029f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Highest", &fHslider4, FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(7.8f));
		ui_interface->declare(&fHslider3, "5", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00795f));
		ui_interface->declare(&fHslider0, "6", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "7", "");
		ui_interface->addHorizontalSlider("Feedback", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(-0.95f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.0019f));
		ui_interface->declare(&fEntry0, "8", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Off':0;'On':1}");
		ui_interface->addNumEntry("Invert", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 0.5f * fSlow0;
		float fSlow2 = ((int(float(fEntry0))) ? -0.5f * fSlow0 : fSlow1);
		float fSlow3 = float(fHslider1);
		float fSlow4 = 0.5f * std::max<float>(-(fConst1 * float(fHslider2)), -8e+01f);
		float fSlow5 = sinhf(fSlow4);
		float fSlow6 = std::exp(fSlow4);
		float fSlow7 = fSlow6 * fSlow5;
		float fSlow8 = fSlow7 * (fSlow7 + 1.0f);
		float fSlow9 = 16.0f * fSlow8;
		float fSlow10 = 8.0f * fSlow8;
		float fSlow11 = fConst2 * float(fHslider3);
		float fSlow12 = 1.0737418e+09f * (fSlow11 - std::rint(fSlow11));
		float fSlow13 = std::floor(fSlow12);
		int iSlow14 = int(16777216.0f * (fSlow12 - fSlow13));
		int iSlow15 = int(fSlow13);
		float fSlow16 = float(fHslider5);
		float fSlow17 = 3.1415927f * (fSlow16 - float(fHslider4));
		float fSlow18 = 6.2831855f * fSlow16;
		float fSlow19 = 2.0f * fSlow7 + 1.0f;
		float fSlow20 = Ffl_phaser2_faustpower2_f(fSlow6) * Ffl_phaser2_faustpower2_f(fSlow5);
		float fSlow21 = float(fHslider6);
		float fSlow22 = fConst2 * fSlow21;
		float fSlow23 = fConst2 * Ffl_phaser2_faustpower2_f(fSlow21);
		float fSlow24 = fConst2 * Ffl_phaser2_faustpower3_f(fSlow21);
		float fSlow25 = 1.0f - fSlow1;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 + fSlow3 * fRec0[1];
			int iTemp2 = 1 - iVec0[1];
			int iTemp3 = iSlow14 + iRec8[1];
			iRec7[0] = ((iTemp2) ? 0 : (iSlow15 + iRec7[1] + (iTemp3 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp2) ? 0 : iTemp3 & 16777215);
			float fTemp4 = 3.7450704e-07f * float(iRec7[0] >> 6);
			float fTemp5 = fSlow18 - fSlow17 * (1.0f - std::sin(fTemp4));
			float fTemp6 = 0.5f * std::min<float>(2.984513f, fConst2 * fTemp5);
			float fTemp7 = fSlow20 + fSlow19 * Ffl_phaser2_faustpower2_f(std::sin(fTemp6));
			float fTemp8 = fSlow20 + fSlow19 * Ffl_phaser2_faustpower2_f(std::cos(fTemp6));
			float fTemp9 = std::min<float>(3.4028235e+38f, 0.25f / fTemp8);
			float fTemp10 = std::sqrt(4.0f * fTemp7 * fTemp9);
			float fTemp11 = fTemp8 * fTemp10 * (fTemp9 * std::min<float>(3.4028235e+38f, 1.0f / fTemp10) * ((4.0f * fTemp7 - fSlow10) * fRec4[1] + fSlow9 * fTemp1) + fRec5[1]);
			fRec4[0] = fRec4[1] - 2.0f * fTemp11;
			float fTemp12 = fRec4[1] - fTemp11;
			fRec5[0] = fRec5[1] + 2.0f * fTemp10 * fTemp12;
			float fRec6 = fTemp12;
			float fTemp13 = 0.5f * std::min<float>(2.984513f, fSlow22 * fTemp5);
			float fTemp14 = fSlow20 + fSlow19 * Ffl_phaser2_faustpower2_f(std::sin(fTemp13));
			float fTemp15 = fSlow20 + fSlow19 * Ffl_phaser2_faustpower2_f(std::cos(fTemp13));
			float fTemp16 = std::min<float>(3.4028235e+38f, 0.25f / fTemp15);
			float fTemp17 = std::sqrt(4.0f * fTemp14 * fTemp16);
			float fTemp18 = fTemp15 * fTemp17 * (fTemp16 * std::min<float>(3.4028235e+38f, 1.0f / fTemp17) * ((4.0f * fTemp14 - fSlow10) * fRec1[1] + fSlow9 * (fTemp1 - fRec6)) + fRec2[1]);
			fRec1[0] = fRec1[1] - 2.0f * fTemp18;
			float fTemp19 = fRec1[1] - fTemp18;
			fRec2[0] = fRec2[1] + 2.0f * fTemp17 * fTemp19;
			float fRec3 = fTemp19;
			float fTemp20 = fRec6 + fRec3;
			float fTemp21 = 0.5f * std::min<float>(2.984513f, fSlow23 * fTemp5);
			float fTemp22 = fSlow20 + fSlow19 * Ffl_phaser2_faustpower2_f(std::sin(fTemp21));
			float fTemp23 = fSlow20 + fSlow19 * Ffl_phaser2_faustpower2_f(std::cos(fTemp21));
			float fTemp24 = std::min<float>(3.4028235e+38f, 0.25f / fTemp23);
			float fTemp25 = std::sqrt(4.0f * fTemp22 * fTemp24);
			float fTemp26 = fTemp23 * fTemp25 * (fTemp24 * std::min<float>(3.4028235e+38f, 1.0f / fTemp25) * ((4.0f * fTemp22 - fSlow10) * fRec9[1] + fSlow9 * (fTemp1 - fTemp20)) + fRec10[1]);
			fRec9[0] = fRec9[1] - 2.0f * fTemp26;
			float fTemp27 = fRec9[1] - fTemp26;
			fRec10[0] = fRec10[1] + 2.0f * fTemp25 * fTemp27;
			float fRec11 = fTemp27;
			float fTemp28 = fRec11 + fTemp20;
			float fTemp29 = 0.5f * std::min<float>(2.984513f, fSlow24 * fTemp5);
			float fTemp30 = fSlow20 + fSlow19 * Ffl_phaser2_faustpower2_f(std::sin(fTemp29));
			float fTemp31 = fSlow20 + fSlow19 * Ffl_phaser2_faustpower2_f(std::cos(fTemp29));
			float fTemp32 = std::min<float>(3.4028235e+38f, 0.25f / fTemp31);
			float fTemp33 = std::sqrt(4.0f * fTemp30 * fTemp32);
			float fTemp34 = fTemp31 * fTemp33 * (fTemp32 * std::min<float>(3.4028235e+38f, 1.0f / fTemp33) * ((4.0f * fTemp30 - fSlow10) * fRec12[1] + fSlow9 * (fTemp1 - fTemp28)) + fRec13[1]);
			fRec12[0] = fRec12[1] - 2.0f * fTemp34;
			float fTemp35 = fRec12[1] - fTemp34;
			fRec13[0] = fRec13[1] + 2.0f * fTemp33 * fTemp35;
			float fRec14 = fTemp35;
			fRec0[0] = fTemp1 - (fRec14 + fTemp28);
			output0[i0] = FAUSTFLOAT(fSlow25 * fTemp0 + fRec0[0] * fSlow2);
			float fTemp36 = float(input1[i0]);
			float fTemp37 = fTemp36 + fSlow3 * fRec15[1];
			float fTemp38 = fSlow18 - fSlow17 * (1.0f - std::cos(fTemp4));
			float fTemp39 = 0.5f * std::min<float>(2.984513f, fConst2 * fTemp38);
			float fTemp40 = fSlow20 + fSlow19 * Ffl_phaser2_faustpower2_f(std::sin(fTemp39));
			float fTemp41 = fSlow20 + fSlow19 * Ffl_phaser2_faustpower2_f(std::cos(fTemp39));
			float fTemp42 = std::min<float>(3.4028235e+38f, 0.25f / fTemp41);
			float fTemp43 = std::sqrt(4.0f * fTemp40 * fTemp42);
			float fTemp44 = fTemp41 * fTemp43 * (fTemp42 * std::min<float>(3.4028235e+38f, 1.0f / fTemp43) * ((4.0f * fTemp40 - fSlow10) * fRec19[1] + fSlow9 * fTemp37) + fRec20[1]);
			fRec19[0] = fRec19[1] - 2.0f * fTemp44;
			float fTemp45 = fRec19[1] - fTemp44;
			fRec20[0] = fRec20[1] + 2.0f * fTemp43 * fTemp45;
			float fRec21 = fTemp45;
			float fTemp46 = 0.5f * std::min<float>(2.984513f, fSlow22 * fTemp38);
			float fTemp47 = fSlow20 + fSlow19 * Ffl_phaser2_faustpower2_f(std::sin(fTemp46));
			float fTemp48 = fSlow20 + fSlow19 * Ffl_phaser2_faustpower2_f(std::cos(fTemp46));
			float fTemp49 = std::min<float>(3.4028235e+38f, 0.25f / fTemp48);
			float fTemp50 = std::sqrt(4.0f * fTemp47 * fTemp49);
			float fTemp51 = fTemp48 * fTemp50 * (fTemp49 * std::min<float>(3.4028235e+38f, 1.0f / fTemp50) * ((4.0f * fTemp47 - fSlow10) * fRec16[1] + fSlow9 * (fTemp37 - fRec21)) + fRec17[1]);
			fRec16[0] = fRec16[1] - 2.0f * fTemp51;
			float fTemp52 = fRec16[1] - fTemp51;
			fRec17[0] = fRec17[1] + 2.0f * fTemp50 * fTemp52;
			float fRec18 = fTemp52;
			float fTemp53 = fRec21 + fRec18;
			float fTemp54 = 0.5f * std::min<float>(2.984513f, fSlow23 * fTemp38);
			float fTemp55 = fSlow20 + fSlow19 * Ffl_phaser2_faustpower2_f(std::sin(fTemp54));
			float fTemp56 = fSlow20 + fSlow19 * Ffl_phaser2_faustpower2_f(std::cos(fTemp54));
			float fTemp57 = std::min<float>(3.4028235e+38f, 0.25f / fTemp56);
			float fTemp58 = std::sqrt(4.0f * fTemp55 * fTemp57);
			float fTemp59 = fTemp56 * fTemp58 * (fTemp57 * std::min<float>(3.4028235e+38f, 1.0f / fTemp58) * ((4.0f * fTemp55 - fSlow10) * fRec22[1] + fSlow9 * (fTemp37 - fTemp53)) + fRec23[1]);
			fRec22[0] = fRec22[1] - 2.0f * fTemp59;
			float fTemp60 = fRec22[1] - fTemp59;
			fRec23[0] = fRec23[1] + 2.0f * fTemp58 * fTemp60;
			float fRec24 = fTemp60;
			float fTemp61 = fRec24 + fTemp53;
			float fTemp62 = 0.5f * std::min<float>(2.984513f, fSlow24 * fTemp38);
			float fTemp63 = fSlow20 + fSlow19 * Ffl_phaser2_faustpower2_f(std::sin(fTemp62));
			float fTemp64 = fSlow20 + fSlow19 * Ffl_phaser2_faustpower2_f(std::cos(fTemp62));
			float fTemp65 = std::min<float>(3.4028235e+38f, 0.25f / fTemp64);
			float fTemp66 = std::sqrt(4.0f * fTemp63 * fTemp65);
			float fTemp67 = fTemp64 * fTemp66 * (fTemp65 * std::min<float>(3.4028235e+38f, 1.0f / fTemp66) * ((4.0f * fTemp63 - fSlow10) * fRec25[1] + fSlow9 * (fTemp37 - fTemp61)) + fRec26[1]);
			fRec25[0] = fRec25[1] - 2.0f * fTemp67;
			float fTemp68 = fRec25[1] - fTemp67;
			fRec26[0] = fRec26[1] + 2.0f * fTemp66 * fTemp68;
			float fRec27 = fTemp68;
			fRec15[0] = fTemp37 - (fRec27 + fTemp61);
			output1[i0] = FAUSTFLOAT(fSlow25 * fTemp36 + fRec15[0] * fSlow2);
			iVec0[1] = iVec0[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec0[1] = fRec0[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec15[1] = fRec15[0];
		}
	}
};
dsp* makeFfl_phaser2()    { return new Ffl_phaser2(); }

class Ffl_jcrev : public dsp {
 private:
	int IOTA0;
	float fVec0[512];
	float fRec5[2];
	float fVec1[128];
	float fRec3[2];
	float fVec2[64];
	float fRec1[2];
	float fRec0[4096];
	float fRec7[4096];
	float fRec8[2048];
	float fRec9[2048];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
 public:
	Ffl_jcrev() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 512; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec5[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 128; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 64; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 4096; l6 = l6 + 1) {
			fRec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 4096; l7 = l7 + 1) {
			fRec7[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2048; l8 = l8 + 1) {
			fRec8[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2048; l9 = l9 + 1) {
			fRec9[l9] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_jcrev* clone() {
		return new Ffl_jcrev();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 1.0f - fSlow0;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = 0.7f * fRec5[1] + 0.03f * (fTemp1 + fTemp0);
			fVec0[IOTA0 & 511] = fTemp2;
			fRec5[0] = fVec0[(IOTA0 - 346) & 511];
			float fRec6 = -(0.7f * fTemp2);
			float fTemp3 = fRec5[1] + fRec6 + 0.7f * fRec3[1];
			fVec1[IOTA0 & 127] = fTemp3;
			fRec3[0] = fVec1[(IOTA0 - 112) & 127];
			float fRec4 = -(0.7f * fTemp3);
			float fTemp4 = fRec3[1] + fRec4 + 0.7f * fRec1[1];
			fVec2[IOTA0 & 63] = fTemp4;
			fRec1[0] = fVec2[(IOTA0 - 36) & 63];
			float fRec2 = -(0.7f * fTemp4);
			float fTemp5 = fRec2 + fRec1[1];
			fRec0[IOTA0 & 4095] = fTemp5 + 0.733f * fRec0[(IOTA0 - 2251) & 4095];
			fRec7[IOTA0 & 4095] = fTemp5 + 0.753f * fRec7[(IOTA0 - 2053) & 4095];
			fRec8[IOTA0 & 2047] = fTemp5 + 0.773f * fRec8[(IOTA0 - 1867) & 2047];
			fRec9[IOTA0 & 2047] = fRec1[1] + fRec2 + 0.802f * fRec9[(IOTA0 - 1601) & 2047];
			float fTemp6 = fSlow0 * (fRec9[(IOTA0 - 1) & 2047] + fRec8[(IOTA0 - 1) & 2047] + fRec7[(IOTA0 - 1) & 4095] + fRec0[(IOTA0 - 1) & 4095]);
			output0[i0] = FAUSTFLOAT(fSlow1 * fTemp1 + fTemp6);
			output1[i0] = FAUSTFLOAT(fSlow1 * fTemp0 - fTemp6);
			IOTA0 = IOTA0 + 1;
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFfl_jcrev()    { return new Ffl_jcrev(); }

class Ffl_satrev : public dsp {
 private:
	int IOTA0;
	float fRec6[1024];
	float fRec7[1024];
	float fRec8[1024];
	float fRec9[2048];
	float fVec0[128];
	float fRec4[2];
	float fVec1[64];
	float fRec2[2];
	float fVec2[12];
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
 public:
	Ffl_satrev() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 1024; l0 = l0 + 1) {
			fRec6[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 1024; l1 = l1 + 1) {
			fRec7[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 1024; l2 = l2 + 1) {
			fRec8[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2048; l3 = l3 + 1) {
			fRec9[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 128; l4 = l4 + 1) {
			fVec0[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 64; l6 = l6 + 1) {
			fVec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 12; l8 = l8 + 1) {
			fVec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec0[l9] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_satrev* clone() {
		return new Ffl_satrev();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 1.0f - fSlow0;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = 0.02f * (fTemp1 + fTemp0);
			fRec6[IOTA0 & 1023] = 0.827f * fRec6[(IOTA0 - 778) & 1023] + fTemp2;
			fRec7[IOTA0 & 1023] = fTemp2 + 0.805f * fRec7[(IOTA0 - 901) & 1023];
			fRec8[IOTA0 & 1023] = fTemp2 + 0.783f * fRec8[(IOTA0 - 1011) & 1023];
			fRec9[IOTA0 & 2047] = fTemp2 + 0.764f * fRec9[(IOTA0 - 1123) & 2047];
			float fTemp3 = fRec9[(IOTA0 - 1) & 2047] + fRec8[(IOTA0 - 1) & 1023] + fRec7[(IOTA0 - 1) & 1023] + 0.7f * fRec4[1] + fRec6[(IOTA0 - 1) & 1023];
			fVec0[IOTA0 & 127] = fTemp3;
			fRec4[0] = fVec0[(IOTA0 - 124) & 127];
			float fRec5 = -(0.7f * fTemp3);
			float fTemp4 = fRec4[1] + fRec5 + 0.7f * fRec2[1];
			fVec1[IOTA0 & 63] = fTemp4;
			fRec2[0] = fVec1[(IOTA0 - 41) & 63];
			float fRec3 = -(0.7f * fTemp4);
			float fTemp5 = fRec2[1] + fRec3 + 0.7f * fRec0[1];
			fVec2[0] = fTemp5;
			fRec0[0] = fVec2[11];
			float fRec1 = -(0.7f * fTemp5);
			float fTemp6 = fSlow0 * (fRec1 + fRec0[1]);
			output0[i0] = FAUSTFLOAT(fSlow1 * fTemp1 + fTemp6);
			output1[i0] = FAUSTFLOAT(fSlow1 * fTemp0 - fTemp6);
			IOTA0 = IOTA0 + 1;
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
			for (int j0 = 11; j0 > 0; j0 = j0 - 1) {
				fVec2[j0] = fVec2[j0 - 1];
			}
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFfl_satrev()    { return new Ffl_satrev(); }

static float Ffl_zita_faustpower2_f(float value) {
	return value * value;
}
class Ffl_zita : public dsp {
 private:
	int IOTA0;
	float fVec0[16384];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fRec10[2];
	FAUSTFLOAT fHslider2;
	float fConst4;
	FAUSTFLOAT fHslider3;
	float fVec1[2];
	float fConst5;
	FAUSTFLOAT fHslider4;
	float fConst6;
	float fRec12[2];
	float fVec2[16384];
	int iConst8;
	float fVec3[4096];
	int iConst9;
	float fRec8[2];
	float fVec4[16384];
	float fRec15[2];
	float fConst11;
	float fVec5[2];
	float fRec17[2];
	float fVec6[16384];
	int iConst13;
	float fVec7[2048];
	int iConst14;
	float fRec13[2];
	float fRec20[2];
	float fConst16;
	float fVec8[2];
	float fRec22[2];
	float fVec9[16384];
	int iConst18;
	float fVec10[4096];
	int iConst19;
	float fRec18[2];
	float fRec25[2];
	float fConst21;
	float fVec11[2];
	float fRec27[2];
	float fVec12[16384];
	int iConst23;
	float fVec13[2048];
	int iConst24;
	float fRec23[2];
	float fRec30[2];
	float fConst26;
	float fVec14[2];
	float fRec32[2];
	float fVec15[32768];
	int iConst28;
	float fVec16[4096];
	int iConst29;
	float fRec28[2];
	float fRec35[2];
	float fConst31;
	float fVec17[2];
	float fRec37[2];
	float fVec18[16384];
	int iConst33;
	float fVec19[4096];
	int iConst34;
	float fRec33[2];
	float fRec40[2];
	float fConst36;
	float fVec20[2];
	float fRec42[2];
	float fVec21[32768];
	int iConst38;
	float fVec22[4096];
	int iConst39;
	float fRec38[2];
	float fRec45[2];
	float fConst41;
	float fVec23[2];
	float fRec47[2];
	float fVec24[32768];
	int iConst43;
	float fVec25[2048];
	int iConst44;
	float fRec43[2];
	float fRec0[2];
	float fRec1[2];
	float fRec2[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	FAUSTFLOAT fHslider5;
 public:
	Ffl_zita() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 0.001f * fConst0;
		fConst2 = 3.1415927f / fConst0;
		float fConst3 = std::floor(0.174713f * fConst0 + 0.5f);
		fConst4 = 6.9077554f * (fConst3 / fConst0);
		fConst5 = 0.49f * fConst0;
		fConst6 = 6.2831855f / fConst0;
		float fConst7 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst8 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst3 + (-1.0f - fConst7))));
		iConst9 = int(std::min<float>(2048.0f, std::max<float>(0.0f, fConst7 + -1.0f)));
		float fConst10 = std::floor(0.153129f * fConst0 + 0.5f);
		fConst11 = 6.9077554f * (fConst10 / fConst0);
		float fConst12 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst13 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst10 + (-1.0f - fConst12))));
		iConst14 = int(std::min<float>(1024.0f, std::max<float>(0.0f, fConst12 + -1.0f)));
		float fConst15 = std::floor(0.127837f * fConst0 + 0.5f);
		fConst16 = 6.9077554f * (fConst15 / fConst0);
		float fConst17 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst18 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst15 + (-1.0f - fConst17))));
		iConst19 = int(std::min<float>(2048.0f, std::max<float>(0.0f, fConst17 + -1.0f)));
		float fConst20 = std::floor(0.125f * fConst0 + 0.5f);
		fConst21 = 6.9077554f * (fConst20 / fConst0);
		float fConst22 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst23 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst20 + (-1.0f - fConst22))));
		iConst24 = int(std::min<float>(1024.0f, std::max<float>(0.0f, fConst22 + -1.0f)));
		float fConst25 = std::floor(0.210389f * fConst0 + 0.5f);
		fConst26 = 6.9077554f * (fConst25 / fConst0);
		float fConst27 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst28 = int(std::min<float>(16384.0f, std::max<float>(0.0f, fConst25 + (-1.0f - fConst27))));
		iConst29 = int(std::min<float>(2048.0f, std::max<float>(0.0f, fConst27 + -1.0f)));
		float fConst30 = std::floor(0.192303f * fConst0 + 0.5f);
		fConst31 = 6.9077554f * (fConst30 / fConst0);
		float fConst32 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst33 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst30 + (-1.0f - fConst32))));
		iConst34 = int(std::min<float>(2048.0f, std::max<float>(0.0f, fConst32 + -1.0f)));
		float fConst35 = std::floor(0.256891f * fConst0 + 0.5f);
		fConst36 = 6.9077554f * (fConst35 / fConst0);
		float fConst37 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst38 = int(std::min<float>(16384.0f, std::max<float>(0.0f, fConst35 + (-1.0f - fConst37))));
		iConst39 = int(std::min<float>(2048.0f, std::max<float>(0.0f, fConst37 + -1.0f)));
		float fConst40 = std::floor(0.219991f * fConst0 + 0.5f);
		fConst41 = 6.9077554f * (fConst40 / fConst0);
		float fConst42 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst43 = int(std::min<float>(16384.0f, std::max<float>(0.0f, fConst40 + (-1.0f - fConst42))));
		iConst44 = int(std::min<float>(1024.0f, std::max<float>(0.0f, fConst42 + -1.0f)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2e+01f);
		fHslider1 = FAUSTFLOAT(2e+02f);
		fHslider2 = FAUSTFLOAT(2.0f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(6e+03f);
		fHslider5 = FAUSTFLOAT(0.35f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 16384; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec10[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec12[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 16384; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 4096; l5 = l5 + 1) {
			fVec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec8[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 16384; l7 = l7 + 1) {
			fVec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec15[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fVec5[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec17[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 16384; l11 = l11 + 1) {
			fVec6[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2048; l12 = l12 + 1) {
			fVec7[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec13[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec20[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fVec8[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec22[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 16384; l17 = l17 + 1) {
			fVec9[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 4096; l18 = l18 + 1) {
			fVec10[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec18[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec25[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fVec11[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec27[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 16384; l23 = l23 + 1) {
			fVec12[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2048; l24 = l24 + 1) {
			fVec13[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec23[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec30[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fVec14[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec32[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 32768; l29 = l29 + 1) {
			fVec15[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 4096; l30 = l30 + 1) {
			fVec16[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec28[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec35[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fVec17[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec37[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 16384; l35 = l35 + 1) {
			fVec18[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 4096; l36 = l36 + 1) {
			fVec19[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec33[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec40[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fVec20[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec42[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 32768; l41 = l41 + 1) {
			fVec21[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 4096; l42 = l42 + 1) {
			fVec22[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec38[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec45[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fVec23[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec47[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 32768; l47 = l47 + 1) {
			fVec24[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2048; l48 = l48 + 1) {
			fVec25[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec43[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec0[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec1[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec2[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec3[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec4[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec5[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec6[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec7[l57] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_zita* clone() {
		return new Ffl_zita();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider5, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider5, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Predelay", &fHslider0, FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Crossover", &fHslider1, FAUSTFLOAT(2e+02f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.95f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Damping", &fHslider4, FAUSTFLOAT(6e+03f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(14.5f));
		ui_interface->declare(&fHslider3, "5", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Low decay", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0115f));
		ui_interface->declare(&fHslider2, "6", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Mid decay", &fHslider2, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0115f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		int iSlow0 = int(std::min<float>(32768.0f, std::max<float>(0.0f, std::floor(fConst1 * (float(fHslider0) + -2e+01f) + 0.5f))));
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider1), 1.5676547f)));
		float fSlow2 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = float(fHslider2);
		float fSlow5 = std::exp(-(fConst4 / fSlow4));
		float fSlow6 = float(fHslider3);
		float fSlow7 = std::exp(-(fConst4 / fSlow6)) / fSlow5 + -1.0f;
		float fSlow8 = float(fHslider4);
		float fSlow9 = ((fSlow8 > fConst5) ? -1.0f : std::cos(fConst6 * fSlow8));
		float fSlow10 = Ffl_zita_faustpower2_f(fSlow5);
		float fSlow11 = 1.0f - fSlow10 * fSlow9;
		float fSlow12 = 1.0f - fSlow10;
		float fSlow13 = 1.0f / fSlow12 * fSlow11 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffl_zita_faustpower2_f(fSlow12) * Ffl_zita_faustpower2_f(fSlow11) + -1.0f));
		float fSlow14 = std::exp(-(fConst11 / fSlow4));
		float fSlow15 = std::exp(-(fConst11 / fSlow6)) / fSlow14 + -1.0f;
		float fSlow16 = Ffl_zita_faustpower2_f(fSlow14);
		float fSlow17 = 1.0f - fSlow16 * fSlow9;
		float fSlow18 = 1.0f - fSlow16;
		float fSlow19 = 1.0f / fSlow18 * fSlow17 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffl_zita_faustpower2_f(fSlow18) * Ffl_zita_faustpower2_f(fSlow17) + -1.0f));
		float fSlow20 = std::exp(-(fConst16 / fSlow4));
		float fSlow21 = std::exp(-(fConst16 / fSlow6)) / fSlow20 + -1.0f;
		float fSlow22 = Ffl_zita_faustpower2_f(fSlow20);
		float fSlow23 = 1.0f - fSlow22 * fSlow9;
		float fSlow24 = 1.0f - fSlow22;
		float fSlow25 = 1.0f / fSlow24 * fSlow23 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffl_zita_faustpower2_f(fSlow24) * Ffl_zita_faustpower2_f(fSlow23) + -1.0f));
		float fSlow26 = std::exp(-(fConst21 / fSlow4));
		float fSlow27 = std::exp(-(fConst21 / fSlow6)) / fSlow26 + -1.0f;
		float fSlow28 = Ffl_zita_faustpower2_f(fSlow26);
		float fSlow29 = 1.0f - fSlow28 * fSlow9;
		float fSlow30 = 1.0f - fSlow28;
		float fSlow31 = 1.0f / fSlow30 * fSlow29 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffl_zita_faustpower2_f(fSlow30) * Ffl_zita_faustpower2_f(fSlow29) + -1.0f));
		float fSlow32 = std::exp(-(fConst26 / fSlow4));
		float fSlow33 = std::exp(-(fConst26 / fSlow6)) / fSlow32 + -1.0f;
		float fSlow34 = Ffl_zita_faustpower2_f(fSlow32);
		float fSlow35 = 1.0f - fSlow34 * fSlow9;
		float fSlow36 = 1.0f - fSlow34;
		float fSlow37 = 1.0f / fSlow36 * fSlow35 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffl_zita_faustpower2_f(fSlow36) * Ffl_zita_faustpower2_f(fSlow35) + -1.0f));
		float fSlow38 = std::exp(-(fConst31 / fSlow4));
		float fSlow39 = std::exp(-(fConst31 / fSlow6)) / fSlow38 + -1.0f;
		float fSlow40 = Ffl_zita_faustpower2_f(fSlow38);
		float fSlow41 = 1.0f - fSlow40 * fSlow9;
		float fSlow42 = 1.0f - fSlow40;
		float fSlow43 = 1.0f / fSlow42 * fSlow41 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffl_zita_faustpower2_f(fSlow42) * Ffl_zita_faustpower2_f(fSlow41) + -1.0f));
		float fSlow44 = std::exp(-(fConst36 / fSlow4));
		float fSlow45 = std::exp(-(fConst36 / fSlow6)) / fSlow44 + -1.0f;
		float fSlow46 = Ffl_zita_faustpower2_f(fSlow44);
		float fSlow47 = 1.0f - fSlow46 * fSlow9;
		float fSlow48 = 1.0f - fSlow46;
		float fSlow49 = 1.0f / fSlow48 * fSlow47 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffl_zita_faustpower2_f(fSlow48) * Ffl_zita_faustpower2_f(fSlow47) + -1.0f));
		float fSlow50 = std::exp(-(fConst41 / fSlow4));
		float fSlow51 = std::exp(-(fConst41 / fSlow6)) / fSlow50 + -1.0f;
		float fSlow52 = Ffl_zita_faustpower2_f(fSlow50);
		float fSlow53 = 1.0f - fSlow52 * fSlow9;
		float fSlow54 = 1.0f - fSlow52;
		float fSlow55 = 1.0f / fSlow54 * fSlow53 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffl_zita_faustpower2_f(fSlow54) * Ffl_zita_faustpower2_f(fSlow53) + -1.0f));
		float fSlow56 = float(fHslider5);
		float fSlow57 = 0.525f * (fSlow56 / std::sqrt(fSlow4));
		float fSlow58 = 1.0f - fSlow56;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			fVec0[IOTA0 & 16383] = fTemp0;
			float fTemp1 = 0.3f * fVec0[(IOTA0 - iSlow0) & 16383];
			float fTemp2 = fRec4[1] - fRec10[1];
			fRec10[0] = fRec10[1] + fSlow3 * fTemp2;
			float fRec11 = fRec10[1] + fSlow2 * fTemp2;
			float fTemp3 = fSlow5 * (fRec4[1] + fSlow7 * fRec11);
			fVec1[0] = fTemp3;
			fRec12[0] = fSlow13 * (fRec12[1] + std::min<float>(3.4028235e+38f, fVec1[1] - fTemp3));
			fVec2[IOTA0 & 16383] = 0.35355338f * (fRec12[0] + fTemp3) + 1e-20f;
			float fTemp4 = fVec2[(IOTA0 - iConst8) & 16383] + fTemp1 - 0.6f * fRec8[1];
			fVec3[IOTA0 & 4095] = fTemp4;
			fRec8[0] = fVec3[(IOTA0 - iConst9) & 4095];
			float fRec9 = 0.6f * fTemp4;
			float fTemp5 = float(input0[i0]);
			fVec4[IOTA0 & 16383] = fTemp5;
			float fTemp6 = 0.3f * fVec4[(IOTA0 - iSlow0) & 16383];
			float fTemp7 = fRec0[1] - fRec15[1];
			fRec15[0] = fRec15[1] + fSlow3 * fTemp7;
			float fRec16 = fRec15[1] + fSlow2 * fTemp7;
			float fTemp8 = fSlow14 * (fRec0[1] + fSlow15 * fRec16);
			fVec5[0] = fTemp8;
			fRec17[0] = fSlow19 * (fRec17[1] + std::min<float>(3.4028235e+38f, fVec5[1] - fTemp8));
			fVec6[IOTA0 & 16383] = 0.35355338f * (fRec17[0] + fTemp8) + 1e-20f;
			float fTemp9 = fVec6[(IOTA0 - iConst13) & 16383] + fTemp6 - 0.6f * fRec13[1];
			fVec7[IOTA0 & 2047] = fTemp9;
			fRec13[0] = fVec7[(IOTA0 - iConst14) & 2047];
			float fRec14 = 0.6f * fTemp9;
			float fTemp10 = fRec14 + fRec9;
			float fTemp11 = fRec2[1] - fRec20[1];
			fRec20[0] = fRec20[1] + fSlow3 * fTemp11;
			float fRec21 = fRec20[1] + fSlow2 * fTemp11;
			float fTemp12 = fSlow20 * (fRec2[1] + fSlow21 * fRec21);
			fVec8[0] = fTemp12;
			fRec22[0] = fSlow25 * (fRec22[1] + std::min<float>(3.4028235e+38f, fVec8[1] - fTemp12));
			fVec9[IOTA0 & 16383] = 0.35355338f * (fRec22[0] + fTemp12) + 1e-20f;
			float fTemp13 = fVec9[(IOTA0 - iConst18) & 16383] - (fTemp6 + 0.6f * fRec18[1]);
			fVec10[IOTA0 & 4095] = fTemp13;
			fRec18[0] = fVec10[(IOTA0 - iConst19) & 4095];
			float fRec19 = 0.6f * fTemp13;
			float fTemp14 = fRec6[1] - fRec25[1];
			fRec25[0] = fRec25[1] + fSlow3 * fTemp14;
			float fRec26 = fRec25[1] + fSlow2 * fTemp14;
			float fTemp15 = fSlow26 * (fRec6[1] + fSlow27 * fRec26);
			fVec11[0] = fTemp15;
			fRec27[0] = fSlow31 * (fRec27[1] + std::min<float>(3.4028235e+38f, fVec11[1] - fTemp15));
			fVec12[IOTA0 & 16383] = 0.35355338f * (fRec27[0] + fTemp15) + 1e-20f;
			float fTemp16 = fVec12[(IOTA0 - iConst23) & 16383] - (fTemp1 + 0.6f * fRec23[1]);
			fVec13[IOTA0 & 2047] = fTemp16;
			fRec23[0] = fVec13[(IOTA0 - iConst24) & 2047];
			float fRec24 = 0.6f * fTemp16;
			float fTemp17 = fRec24 + fRec19 + fTemp10;
			float fTemp18 = fRec1[1] - fRec30[1];
			fRec30[0] = fRec30[1] + fSlow3 * fTemp18;
			float fRec31 = fRec30[1] + fSlow2 * fTemp18;
			float fTemp19 = fSlow32 * (fRec1[1] + fSlow33 * fRec31);
			fVec14[0] = fTemp19;
			fRec32[0] = fSlow37 * (fRec32[1] + std::min<float>(3.4028235e+38f, fVec14[1] - fTemp19));
			fVec15[IOTA0 & 32767] = 0.35355338f * (fRec32[0] + fTemp19) + 1e-20f;
			float fTemp20 = fVec15[(IOTA0 - iConst28) & 32767] + fTemp6 + 0.6f * fRec28[1];
			fVec16[IOTA0 & 4095] = fTemp20;
			fRec28[0] = fVec16[(IOTA0 - iConst29) & 4095];
			float fRec29 = -(0.6f * fTemp20);
			float fTemp21 = fRec5[1] - fRec35[1];
			fRec35[0] = fRec35[1] + fSlow3 * fTemp21;
			float fRec36 = fRec35[1] + fSlow2 * fTemp21;
			float fTemp22 = fSlow38 * (fRec5[1] + fSlow39 * fRec36);
			fVec17[0] = fTemp22;
			fRec37[0] = fSlow43 * (fRec37[1] + std::min<float>(3.4028235e+38f, fVec17[1] - fTemp22));
			fVec18[IOTA0 & 16383] = 0.35355338f * (fRec37[0] + fTemp22) + 1e-20f;
			float fTemp23 = fVec18[(IOTA0 - iConst33) & 16383] + fTemp1 + 0.6f * fRec33[1];
			fVec19[IOTA0 & 4095] = fTemp23;
			fRec33[0] = fVec19[(IOTA0 - iConst34) & 4095];
			float fRec34 = -(0.6f * fTemp23);
			float fTemp24 = fRec3[1] - fRec40[1];
			fRec40[0] = fRec40[1] + fSlow3 * fTemp24;
			float fRec41 = fRec40[1] + fSlow2 * fTemp24;
			float fTemp25 = fSlow44 * (fRec3[1] + fSlow45 * fRec41);
			fVec20[0] = fTemp25;
			fRec42[0] = fSlow49 * (fRec42[1] + std::min<float>(3.4028235e+38f, fVec20[1] - fTemp25));
			fVec21[IOTA0 & 32767] = 0.35355338f * (fRec42[0] + fTemp25) + 1e-20f;
			float fTemp26 = 0.6f * fRec38[1] + fVec21[(IOTA0 - iConst38) & 32767];
			fVec22[IOTA0 & 4095] = fTemp26 - fTemp6;
			fRec38[0] = fVec22[(IOTA0 - iConst39) & 4095];
			float fRec39 = 0.6f * (fTemp6 - fTemp26);
			float fTemp27 = fRec7[1] - fRec45[1];
			fRec45[0] = fRec45[1] + fSlow3 * fTemp27;
			float fRec46 = fRec45[1] + fSlow2 * fTemp27;
			float fTemp28 = fSlow50 * (fRec7[1] + fSlow51 * fRec46);
			fVec23[0] = fTemp28;
			fRec47[0] = fSlow55 * (fRec47[1] + std::min<float>(3.4028235e+38f, fVec23[1] - fTemp28));
			fVec24[IOTA0 & 32767] = 0.35355338f * (fRec47[0] + fTemp28) + 1e-20f;
			float fTemp29 = 0.6f * fRec43[1] + fVec24[(IOTA0 - iConst43) & 32767];
			fVec25[IOTA0 & 2047] = fTemp29 - fTemp1;
			fRec43[0] = fVec25[(IOTA0 - iConst44) & 2047];
			float fRec44 = 0.6f * (fTemp1 - fTemp29);
			fRec0[0] = fRec43[1] + fRec38[1] + fRec33[1] + fRec28[1] + fRec23[1] + fRec18[1] + fRec8[1] + fRec13[1] + fRec44 + fRec39 + fRec34 + fRec29 + fTemp17;
			fRec1[0] = fRec23[1] + fRec18[1] + fRec8[1] + fRec13[1] + fTemp17 - (fRec43[1] + fRec38[1] + fRec33[1] + fRec28[1] + fRec44 + fRec39 + fRec29 + fRec34);
			float fTemp30 = fRec19 + fRec24;
			fRec2[0] = fRec33[1] + fRec28[1] + fRec8[1] + fRec13[1] + fRec34 + fRec29 + fTemp10 - (fRec43[1] + fRec38[1] + fRec23[1] + fRec18[1] + fRec44 + fRec39 + fTemp30);
			fRec3[0] = fRec43[1] + fRec38[1] + fRec8[1] + fRec13[1] + fRec44 + fRec39 + fTemp10 - (fRec33[1] + fRec28[1] + fRec23[1] + fRec18[1] + fRec34 + fRec29 + fTemp30);
			float fTemp31 = fRec9 + fRec24;
			float fTemp32 = fRec14 + fRec19;
			fRec4[0] = fRec38[1] + fRec28[1] + fRec18[1] + fRec13[1] + fRec39 + fRec29 + fTemp32 - (fRec43[1] + fRec33[1] + fRec23[1] + fRec8[1] + fRec44 + fRec34 + fTemp31);
			fRec5[0] = fRec43[1] + fRec33[1] + fRec18[1] + fRec13[1] + fRec44 + fRec34 + fTemp32 - (fRec38[1] + fRec28[1] + fRec23[1] + fRec8[1] + fRec39 + fRec29 + fTemp31);
			float fTemp33 = fRec9 + fRec19;
			float fTemp34 = fRec14 + fRec24;
			fRec6[0] = fRec43[1] + fRec28[1] + fRec23[1] + fRec13[1] + fRec44 + fRec29 + fTemp34 - (fRec38[1] + fRec33[1] + fRec18[1] + fRec8[1] + fRec39 + fRec34 + fTemp33);
			fRec7[0] = fRec38[1] + fRec33[1] + fRec23[1] + fRec13[1] + fRec39 + fRec34 + fTemp34 - (fRec43[1] + fRec28[1] + fRec18[1] + fRec8[1] + fRec44 + fRec29 + fTemp33);
			output0[i0] = FAUSTFLOAT(fSlow58 * fTemp5 + fSlow57 * (fRec1[0] + fRec2[0]));
			output1[i0] = FAUSTFLOAT(fSlow58 * fTemp0 + fSlow57 * (fRec1[0] - fRec2[0]));
			IOTA0 = IOTA0 + 1;
			fRec10[1] = fRec10[0];
			fVec1[1] = fVec1[0];
			fRec12[1] = fRec12[0];
			fRec8[1] = fRec8[0];
			fRec15[1] = fRec15[0];
			fVec5[1] = fVec5[0];
			fRec17[1] = fRec17[0];
			fRec13[1] = fRec13[0];
			fRec20[1] = fRec20[0];
			fVec8[1] = fVec8[0];
			fRec22[1] = fRec22[0];
			fRec18[1] = fRec18[0];
			fRec25[1] = fRec25[0];
			fVec11[1] = fVec11[0];
			fRec27[1] = fRec27[0];
			fRec23[1] = fRec23[0];
			fRec30[1] = fRec30[0];
			fVec14[1] = fVec14[0];
			fRec32[1] = fRec32[0];
			fRec28[1] = fRec28[0];
			fRec35[1] = fRec35[0];
			fVec17[1] = fVec17[0];
			fRec37[1] = fRec37[0];
			fRec33[1] = fRec33[0];
			fRec40[1] = fRec40[0];
			fVec20[1] = fVec20[0];
			fRec42[1] = fRec42[0];
			fRec38[1] = fRec38[0];
			fRec45[1] = fRec45[0];
			fVec23[1] = fVec23[0];
			fRec47[1] = fRec47[0];
			fRec43[1] = fRec43[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
		}
	}
};
dsp* makeFfl_zita()    { return new Ffl_zita(); }

class Ffl_freeverb : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fRec9[2];
	FAUSTFLOAT fHslider1;
	int IOTA0;
	float fVec0[8192];
	int fSampleRate;
	int iConst3;
	float fRec8[2];
	float fRec11[2];
	float fVec1[8192];
	int iConst6;
	float fRec10[2];
	float fRec13[2];
	float fVec2[8192];
	int iConst9;
	float fRec12[2];
	float fRec15[2];
	float fVec3[8192];
	int iConst12;
	float fRec14[2];
	float fRec17[2];
	float fVec4[8192];
	int iConst15;
	float fRec16[2];
	float fRec19[2];
	float fVec5[8192];
	int iConst18;
	float fRec18[2];
	float fRec21[2];
	float fVec6[8192];
	int iConst21;
	float fRec20[2];
	float fRec23[2];
	float fVec7[8192];
	int iConst24;
	float fRec22[2];
	float fVec8[4096];
	int iConst27;
	float fRec6[2];
	float fVec9[2048];
	int iConst30;
	float fRec4[2];
	float fVec10[2048];
	int iConst33;
	float fRec2[2];
	float fVec11[1024];
	int iConst36;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	float fRec33[2];
	float fVec12[8192];
	int iConst37;
	float fRec32[2];
	float fRec35[2];
	float fVec13[8192];
	int iConst38;
	float fRec34[2];
	float fRec37[2];
	float fVec14[8192];
	int iConst39;
	float fRec36[2];
	float fRec39[2];
	float fVec15[8192];
	int iConst40;
	float fRec38[2];
	float fRec41[2];
	float fVec16[8192];
	int iConst41;
	float fRec40[2];
	float fRec43[2];
	float fVec17[8192];
	int iConst42;
	float fRec42[2];
	float fRec45[2];
	float fVec18[8192];
	int iConst43;
	float fRec44[2];
	float fRec47[2];
	float fVec19[8192];
	int iConst44;
	float fRec46[2];
	float fVec20[4096];
	int iConst45;
	float fRec30[2];
	float fVec21[2048];
	int iConst46;
	float fRec28[2];
	float fVec22[2048];
	int iConst47;
	float fRec26[2];
	float fVec23[1024];
	int iConst48;
	float fRec24[2];
 public:
	Ffl_freeverb() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		int iConst0 = int(std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate))));
		int iConst1 = 1116 * iConst0;
		int iConst2 = int(2.2675737e-05f * float(iConst1 - iConst1 % 44100) + 0.5f);
		iConst3 = std::max<int>(0, iConst2 + -1);
		int iConst4 = 1188 * iConst0;
		int iConst5 = int(2.2675737e-05f * float(iConst4 - iConst4 % 44100) + 0.5f);
		iConst6 = std::max<int>(0, iConst5 + -1);
		int iConst7 = 1277 * iConst0;
		int iConst8 = int(2.2675737e-05f * float(iConst7 - iConst7 % 44100) + 0.5f);
		iConst9 = std::max<int>(0, iConst8 + -1);
		int iConst10 = 1356 * iConst0;
		int iConst11 = int(2.2675737e-05f * float(iConst10 - iConst10 % 44100) + 0.5f);
		iConst12 = std::max<int>(0, iConst11 + -1);
		int iConst13 = 1422 * iConst0;
		int iConst14 = int(2.2675737e-05f * float(iConst13 - iConst13 % 44100) + 0.5f);
		iConst15 = std::max<int>(0, iConst14 + -1);
		int iConst16 = 1491 * iConst0;
		int iConst17 = int(2.2675737e-05f * float(iConst16 - iConst16 % 44100) + 0.5f);
		iConst18 = std::max<int>(0, iConst17 + -1);
		int iConst19 = 1557 * iConst0;
		int iConst20 = int(2.2675737e-05f * float(iConst19 - iConst19 % 44100) + 0.5f);
		iConst21 = std::max<int>(0, iConst20 + -1);
		int iConst22 = 1617 * iConst0;
		int iConst23 = int(2.2675737e-05f * float(iConst22 - iConst22 % 44100) + 0.5f);
		iConst24 = std::max<int>(0, iConst23 + -1);
		int iConst25 = 556 * iConst0;
		int iConst26 = int(2.2675737e-05f * float(iConst25 - iConst25 % 44100) + 0.5f);
		iConst27 = std::min<int>(4096, std::max<int>(0, iConst26 + -1));
		int iConst28 = 441 * iConst0;
		int iConst29 = int(2.2675737e-05f * float(iConst28 - iConst28 % 44100) + 0.5f);
		iConst30 = std::min<int>(4096, std::max<int>(0, iConst29 + -1));
		int iConst31 = 341 * iConst0;
		int iConst32 = int(2.2675737e-05f * float(iConst31 - iConst31 % 44100) + 0.5f);
		iConst33 = std::min<int>(4096, std::max<int>(0, iConst32 + -1));
		int iConst34 = 225 * iConst0;
		int iConst35 = int(2.2675737e-05f * float(iConst34 - iConst34 % 44100) + 0.5f);
		iConst36 = std::min<int>(4096, std::max<int>(0, iConst35 + -1));
		iConst37 = std::max<int>(0, iConst2 + 22);
		iConst38 = std::max<int>(0, iConst5 + 22);
		iConst39 = std::max<int>(0, iConst8 + 22);
		iConst40 = std::max<int>(0, iConst11 + 22);
		iConst41 = std::max<int>(0, iConst14 + 22);
		iConst42 = std::max<int>(0, iConst17 + 22);
		iConst43 = std::max<int>(0, iConst20 + 22);
		iConst44 = std::max<int>(0, iConst23 + 22);
		iConst45 = std::min<int>(4096, std::max<int>(0, iConst26 + 22));
		iConst46 = std::min<int>(4096, std::max<int>(0, iConst29 + 22));
		iConst47 = std::min<int>(4096, std::max<int>(0, iConst32 + 22));
		iConst48 = std::min<int>(4096, std::max<int>(0, iConst35 + 22));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(0.84f);
		fHslider2 = FAUSTFLOAT(0.35f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec9[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 8192; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec8[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec11[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 8192; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec10[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec13[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 8192; l7 = l7 + 1) {
			fVec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec12[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec15[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 8192; l10 = l10 + 1) {
			fVec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec14[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec17[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 8192; l13 = l13 + 1) {
			fVec4[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec16[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec19[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 8192; l16 = l16 + 1) {
			fVec5[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec18[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec21[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 8192; l19 = l19 + 1) {
			fVec6[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec20[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec23[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 8192; l22 = l22 + 1) {
			fVec7[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec22[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 4096; l24 = l24 + 1) {
			fVec8[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec6[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2048; l26 = l26 + 1) {
			fVec9[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec4[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2048; l28 = l28 + 1) {
			fVec10[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec2[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 1024; l30 = l30 + 1) {
			fVec11[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec0[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec33[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 8192; l33 = l33 + 1) {
			fVec12[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec32[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec35[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 8192; l36 = l36 + 1) {
			fVec13[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec34[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec37[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 8192; l39 = l39 + 1) {
			fVec14[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec36[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec39[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 8192; l42 = l42 + 1) {
			fVec15[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec38[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec41[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 8192; l45 = l45 + 1) {
			fVec16[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec40[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec43[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 8192; l48 = l48 + 1) {
			fVec17[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec42[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec45[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 8192; l51 = l51 + 1) {
			fVec18[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec44[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec47[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 8192; l54 = l54 + 1) {
			fVec19[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec46[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 4096; l56 = l56 + 1) {
			fVec20[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec30[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2048; l58 = l58 + 1) {
			fVec21[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec28[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2048; l60 = l60 + 1) {
			fVec22[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec26[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 1024; l62 = l62 + 1) {
			fVec23[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec24[l63] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_freeverb* clone() {
		return new Ffl_freeverb();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider2, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Size", &fHslider1, FAUSTFLOAT(0.84f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.98f), FAUSTFLOAT(0.00048f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Damping", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 1.0f - fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = float(fHslider2);
		float fSlow4 = 3.0f * fSlow3;
		float fSlow5 = 1.0f - fSlow3;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = 0.03f * (fTemp1 + fTemp0);
			fRec9[0] = fSlow0 * fRec9[1] + fSlow1 * fRec8[1];
			fVec0[IOTA0 & 8191] = fSlow2 * fRec9[0] + fTemp2;
			fRec8[0] = fVec0[(IOTA0 - iConst3) & 8191];
			fRec11[0] = fSlow0 * fRec11[1] + fSlow1 * fRec10[1];
			fVec1[IOTA0 & 8191] = fTemp2 + fSlow2 * fRec11[0];
			fRec10[0] = fVec1[(IOTA0 - iConst6) & 8191];
			fRec13[0] = fSlow0 * fRec13[1] + fSlow1 * fRec12[1];
			fVec2[IOTA0 & 8191] = fTemp2 + fSlow2 * fRec13[0];
			fRec12[0] = fVec2[(IOTA0 - iConst9) & 8191];
			fRec15[0] = fSlow0 * fRec15[1] + fSlow1 * fRec14[1];
			fVec3[IOTA0 & 8191] = fTemp2 + fSlow2 * fRec15[0];
			fRec14[0] = fVec3[(IOTA0 - iConst12) & 8191];
			fRec17[0] = fSlow0 * fRec17[1] + fSlow1 * fRec16[1];
			fVec4[IOTA0 & 8191] = fTemp2 + fSlow2 * fRec17[0];
			fRec16[0] = fVec4[(IOTA0 - iConst15) & 8191];
			fRec19[0] = fSlow0 * fRec19[1] + fSlow1 * fRec18[1];
			fVec5[IOTA0 & 8191] = fTemp2 + fSlow2 * fRec19[0];
			fRec18[0] = fVec5[(IOTA0 - iConst18) & 8191];
			fRec21[0] = fSlow0 * fRec21[1] + fSlow1 * fRec20[1];
			fVec6[IOTA0 & 8191] = fTemp2 + fSlow2 * fRec21[0];
			fRec20[0] = fVec6[(IOTA0 - iConst21) & 8191];
			fRec23[0] = fSlow0 * fRec23[1] + fSlow1 * fRec22[1];
			fVec7[IOTA0 & 8191] = fTemp2 + fSlow2 * fRec23[0];
			fRec22[0] = fVec7[(IOTA0 - iConst24) & 8191];
			float fTemp3 = fRec22[1] + fRec20[1] + fRec18[1] + fRec16[1] + fRec14[1] + fRec12[1] + fRec10[1] + 0.5f * fRec6[1] + fRec8[1];
			fVec8[IOTA0 & 4095] = fTemp3;
			fRec6[0] = fVec8[(IOTA0 - iConst27) & 4095];
			float fRec7 = -(0.5f * fTemp3);
			float fTemp4 = fRec6[1] + fRec7 + 0.5f * fRec4[1];
			fVec9[IOTA0 & 2047] = fTemp4;
			fRec4[0] = fVec9[(IOTA0 - iConst30) & 2047];
			float fRec5 = -(0.5f * fTemp4);
			float fTemp5 = fRec4[1] + fRec5 + 0.5f * fRec2[1];
			fVec10[IOTA0 & 2047] = fTemp5;
			fRec2[0] = fVec10[(IOTA0 - iConst33) & 2047];
			float fRec3 = -(0.5f * fTemp5);
			float fTemp6 = fRec2[1] + fRec3 + 0.5f * fRec0[1];
			fVec11[IOTA0 & 1023] = fTemp6;
			fRec0[0] = fVec11[(IOTA0 - iConst36) & 1023];
			float fRec1 = -(0.5f * fTemp6);
			output0[i0] = FAUSTFLOAT(fSlow5 * fTemp1 + fSlow4 * (fRec1 + fRec0[1]));
			fRec33[0] = fSlow0 * fRec33[1] + fSlow1 * fRec32[1];
			fVec12[IOTA0 & 8191] = fTemp2 + fSlow2 * fRec33[0];
			fRec32[0] = fVec12[(IOTA0 - iConst37) & 8191];
			fRec35[0] = fSlow0 * fRec35[1] + fSlow1 * fRec34[1];
			fVec13[IOTA0 & 8191] = fTemp2 + fSlow2 * fRec35[0];
			fRec34[0] = fVec13[(IOTA0 - iConst38) & 8191];
			fRec37[0] = fSlow0 * fRec37[1] + fSlow1 * fRec36[1];
			fVec14[IOTA0 & 8191] = fTemp2 + fSlow2 * fRec37[0];
			fRec36[0] = fVec14[(IOTA0 - iConst39) & 8191];
			fRec39[0] = fSlow0 * fRec39[1] + fSlow1 * fRec38[1];
			fVec15[IOTA0 & 8191] = fTemp2 + fSlow2 * fRec39[0];
			fRec38[0] = fVec15[(IOTA0 - iConst40) & 8191];
			fRec41[0] = fSlow0 * fRec41[1] + fSlow1 * fRec40[1];
			fVec16[IOTA0 & 8191] = fTemp2 + fSlow2 * fRec41[0];
			fRec40[0] = fVec16[(IOTA0 - iConst41) & 8191];
			fRec43[0] = fSlow0 * fRec43[1] + fSlow1 * fRec42[1];
			fVec17[IOTA0 & 8191] = fTemp2 + fSlow2 * fRec43[0];
			fRec42[0] = fVec17[(IOTA0 - iConst42) & 8191];
			fRec45[0] = fSlow0 * fRec45[1] + fSlow1 * fRec44[1];
			fVec18[IOTA0 & 8191] = fTemp2 + fSlow2 * fRec45[0];
			fRec44[0] = fVec18[(IOTA0 - iConst43) & 8191];
			fRec47[0] = fSlow0 * fRec47[1] + fSlow1 * fRec46[1];
			fVec19[IOTA0 & 8191] = fTemp2 + fSlow2 * fRec47[0];
			fRec46[0] = fVec19[(IOTA0 - iConst44) & 8191];
			float fTemp7 = fRec46[1] + fRec44[1] + fRec42[1] + fRec40[1] + fRec38[1] + fRec36[1] + fRec34[1] + 0.5f * fRec30[1] + fRec32[1];
			fVec20[IOTA0 & 4095] = fTemp7;
			fRec30[0] = fVec20[(IOTA0 - iConst45) & 4095];
			float fRec31 = -(0.5f * fTemp7);
			float fTemp8 = fRec30[1] + fRec31 + 0.5f * fRec28[1];
			fVec21[IOTA0 & 2047] = fTemp8;
			fRec28[0] = fVec21[(IOTA0 - iConst46) & 2047];
			float fRec29 = -(0.5f * fTemp8);
			float fTemp9 = fRec28[1] + fRec29 + 0.5f * fRec26[1];
			fVec22[IOTA0 & 2047] = fTemp9;
			fRec26[0] = fVec22[(IOTA0 - iConst47) & 2047];
			float fRec27 = -(0.5f * fTemp9);
			float fTemp10 = fRec26[1] + fRec27 + 0.5f * fRec24[1];
			fVec23[IOTA0 & 1023] = fTemp10;
			fRec24[0] = fVec23[(IOTA0 - iConst48) & 1023];
			float fRec25 = -(0.5f * fTemp10);
			output1[i0] = FAUSTFLOAT(fSlow5 * fTemp0 + fSlow4 * (fRec25 + fRec24[1]));
			fRec9[1] = fRec9[0];
			IOTA0 = IOTA0 + 1;
			fRec8[1] = fRec8[0];
			fRec11[1] = fRec11[0];
			fRec10[1] = fRec10[0];
			fRec13[1] = fRec13[0];
			fRec12[1] = fRec12[0];
			fRec15[1] = fRec15[0];
			fRec14[1] = fRec14[0];
			fRec17[1] = fRec17[0];
			fRec16[1] = fRec16[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			fRec21[1] = fRec21[0];
			fRec20[1] = fRec20[0];
			fRec23[1] = fRec23[0];
			fRec22[1] = fRec22[0];
			fRec6[1] = fRec6[0];
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec33[1] = fRec33[0];
			fRec32[1] = fRec32[0];
			fRec35[1] = fRec35[0];
			fRec34[1] = fRec34[0];
			fRec37[1] = fRec37[0];
			fRec36[1] = fRec36[0];
			fRec39[1] = fRec39[0];
			fRec38[1] = fRec38[0];
			fRec41[1] = fRec41[0];
			fRec40[1] = fRec40[0];
			fRec43[1] = fRec43[0];
			fRec42[1] = fRec42[0];
			fRec45[1] = fRec45[0];
			fRec44[1] = fRec44[0];
			fRec47[1] = fRec47[0];
			fRec46[1] = fRec46[0];
			fRec30[1] = fRec30[0];
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
		}
	}
};
dsp* makeFfl_freeverb()    { return new Ffl_freeverb(); }

class Ffl_dattorro : public dsp {
 private:
	int IOTA0;
	float fVec0[1024];
	float fRec5[2];
	float fVec1[8192];
	FAUSTFLOAT fHslider0;
	float fRec4[2];
	FAUSTFLOAT fHslider1;
	float fVec2[4096];
	float fRec2[2];
	float fVec3[4096];
	float fVec4[256];
	FAUSTFLOAT fHslider2;
	float fRec15[2];
	float fVec5[256];
	float fRec13[2];
	float fVec6[128];
	float fRec11[2];
	float fVec7[512];
	float fRec9[2];
	float fVec8[512];
	float fRec7[2];
	float fRec0[2];
	float fVec9[1024];
	float fRec19[2];
	float fVec10[8192];
	float fRec18[2];
	float fVec11[2048];
	float fRec16[2];
	float fVec12[4096];
	float fRec1[2];
	FAUSTFLOAT fHslider3;
	int fSampleRate;
 public:
	Ffl_dattorro() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.2f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(0.9f);
		fHslider3 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 1024; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec5[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 8192; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec4[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 4096; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 4096; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 256; l7 = l7 + 1) {
			fVec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec15[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 256; l9 = l9 + 1) {
			fVec5[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec13[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 128; l11 = l11 + 1) {
			fVec6[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec11[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 512; l13 = l13 + 1) {
			fVec7[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec9[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 512; l15 = l15 + 1) {
			fVec8[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec7[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec0[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 1024; l18 = l18 + 1) {
			fVec9[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec19[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 8192; l20 = l20 + 1) {
			fVec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec18[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2048; l22 = l22 + 1) {
			fVec11[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec16[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 4096; l24 = l24 + 1) {
			fVec12[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec1[l25] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_dattorro* clone() {
		return new Ffl_dattorro();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Bandwidth", &fHslider2, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.2f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0008f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Decay", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.1f), FAUSTFLOAT(0.97f), FAUSTFLOAT(0.00087f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Damping", &fHslider0, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0009f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 1.0f - fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = float(fHslider2);
		float fSlow4 = 0.5f * fSlow3;
		float fSlow5 = 1.0f - fSlow3;
		float fSlow6 = float(fHslider3);
		float fSlow7 = 1.0f - fSlow6;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.7f * fRec5[1] + fRec1[1];
			fVec0[IOTA0 & 1023] = fTemp0;
			fRec5[0] = fVec0[(IOTA0 - 908) & 1023];
			float fRec6 = -(0.7f * fTemp0);
			fVec1[IOTA0 & 8191] = fRec6 + fRec5[1];
			fRec4[0] = fSlow0 * fRec4[1] + fSlow1 * fVec1[(IOTA0 - 4217) & 8191];
			float fTemp1 = fSlow2 * fRec4[0] - 0.5f * fRec2[1];
			fVec2[IOTA0 & 4095] = fTemp1;
			fRec2[0] = fVec2[(IOTA0 - 2656) & 4095];
			float fRec3 = 0.5f * fTemp1;
			fVec3[IOTA0 & 4095] = fRec3 + fRec2[1];
			float fTemp2 = float(input1[i0]);
			float fTemp3 = float(input0[i0]);
			fVec4[IOTA0 & 255] = fTemp3 + fTemp2;
			fRec15[0] = fSlow5 * fRec15[1] + fSlow4 * fVec4[(IOTA0 - 200) & 255];
			float fTemp4 = fRec15[0] - 0.75f * fRec13[1];
			fVec5[IOTA0 & 255] = fTemp4;
			fRec13[0] = fVec5[(IOTA0 - 142) & 255];
			float fRec14 = 0.75f * fTemp4;
			float fTemp5 = fRec14 + fRec13[1] - 0.75f * fRec11[1];
			fVec6[IOTA0 & 127] = fTemp5;
			fRec11[0] = fVec6[(IOTA0 - 107) & 127];
			float fRec12 = 0.75f * fTemp5;
			float fTemp6 = fRec12 + fRec11[1] - 0.625f * fRec9[1];
			fVec7[IOTA0 & 511] = fTemp6;
			fRec9[0] = fVec7[(IOTA0 - 379) & 511];
			float fRec10 = 0.625f * fTemp6;
			float fTemp7 = fRec10 + fRec9[1] - 0.625f * fRec7[1];
			fVec8[IOTA0 & 511] = fTemp7;
			fRec7[0] = fVec8[(IOTA0 - 277) & 511];
			float fRec8 = 0.625f * fTemp7;
			fRec0[0] = fRec7[1] + fRec8 + fSlow2 * fVec3[(IOTA0 - 3163) & 4095];
			float fTemp8 = 0.7f * fRec19[1] + fRec0[1];
			fVec9[IOTA0 & 1023] = fTemp8;
			fRec19[0] = fVec9[(IOTA0 - 672) & 1023];
			float fRec20 = -(0.7f * fTemp8);
			fVec10[IOTA0 & 8191] = fRec20 + fRec19[1];
			fRec18[0] = fSlow0 * fRec18[1] + fSlow1 * fVec10[(IOTA0 - 4453) & 8191];
			float fTemp9 = fSlow2 * fRec18[0] - 0.5f * fRec16[1];
			fVec11[IOTA0 & 2047] = fTemp9;
			fRec16[0] = fVec11[(IOTA0 - 1800) & 2047];
			float fRec17 = 0.5f * fTemp9;
			fVec12[IOTA0 & 4095] = fRec17 + fRec16[1];
			fRec1[0] = fRec8 + fRec7[1] + fSlow2 * fVec12[(IOTA0 - 3720) & 4095];
			output0[i0] = FAUSTFLOAT(fSlow7 * fTemp3 + fSlow6 * fRec0[0]);
			output1[i0] = FAUSTFLOAT(fSlow7 * fTemp2 + fSlow6 * fRec1[0]);
			IOTA0 = IOTA0 + 1;
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
			fRec15[1] = fRec15[0];
			fRec13[1] = fRec13[0];
			fRec11[1] = fRec11[0];
			fRec9[1] = fRec9[0];
			fRec7[1] = fRec7[0];
			fRec0[1] = fRec0[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			fRec16[1] = fRec16[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFfl_dattorro()    { return new Ffl_dattorro(); }

const static int iFfl_jpverbSIG0Wave0[2048] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,283,293,307,311,313,317,331,337,347,349,353,359,367,373,379,383,389,397,401,409,419,421,431,433,439,443,449,457,461,463,467,479,487,491,499,503,509,521,523,541,547,557,563,569,571,577,587,593,599,601,607,613,617,619,631,641,643,647,653,659,661,673,677,683,691,701,709,719,727,733,739,743,751,757,761,769,773,787,797,809,811,821,823,827,829,839,853,857,859,863,877,881,883,887,907,911,919,929,937,941,947,953,967,971,977,983,991,997,1009,1013,1019,1021,1031,1033,1039,1049,1051,1061,1063,1069,1087,1091,1093,1097,1103,1109,1117,1123,1129,1151,1153,1163,1171,1181,1187,1193,1201,1213,1217,1223,1229,1231,1237,1249,1259,1277,1279,1283,1289,1291,1297,1301,1303,1307,1319,1321,1327,1361,1367,1373,1381,1399,1409,1423,1427,1429,1433,1439,1447,1451,1453,1459,1471,1481,1483,1487,1489,1493,1499,1511,1523,1531,1543,1549,1553,1559,1567,1571,1579,1583,1597,1601,1607,1609,1613,1619,1621,1627,1637,1657,1663,1667,1669,1693,1697,1699,1709,1721,1723,1733,1741,1747,1753,1759,1777,1783,1787,1789,1801,1811,1823,1831,1847,1861,1867,1871,1873,1877,1879,1889,1901,1907,1913,1931,1933,1949,1951,1973,1979,1987,1993,1997,1999,2003,2011,2017,2027,2029,2039,2053,2063,2069,2081,2083,2087,2089,2099,2111,2113,2129,2131,2137,2141,2143,2153,2161,2179,2203,2207,2213,2221,2237,2239,2243,2251,2267,2269,2273,2281,2287,2293,2297,2309,2311,2333,2339,2341,2347,2351,2357,2371,2377,2381,2383,2389,2393,2399,2411,2417,2423,2437,2441,2447,2459,2467,2473,2477,2503,2521,2531,2539,2543,2549,2551,2557,2579,2591,2593,2609,2617,2621,2633,2647,2657,2659,2663,2671,2677,2683,2687,2689,2693,2699,2707,2711,2713,2719,2729,2731,2741,2749,2753,2767,2777,2789,2791,2797,2801,2803,2819,2833,2837,2843,2851,2857,2861,2879,2887,2897,2903,2909,2917,2927,2939,2953,2957,2963,2969,2971,2999,3001,3011,3019,3023,3037,3041,3049,3061,3067,3079,3083,3089,3109,3119,3121,3137,3163,3167,3169,3181,3187,3191,3203,3209,3217,3221,3229,3251,3253,3257,3259,3271,3299,3301,3307,3313,3319,3323,3329,3331,3343,3347,3359,3361,3371,3373,3389,3391,3407,3413,3433,3449,3457,3461,3463,3467,3469,3491,3499,3511,3517,3527,3529,3533,3539,3541,3547,3557,3559,3571,3581,3583,3593,3607,3613,3617,3623,3631,3637,3643,3659,3671,3673,3677,3691,3697,3701,3709,3719,3727,3733,3739,3761,3767,3769,3779,3793,3797,3803,3821,3823,3833,3847,3851,3853,3863,3877,3881,3889,3907,3911,3917,3919,3923,3929,3931,3943,3947,3967,3989,4001,4003,4007,4013,4019,4021,4027,4049,4051,4057,4073,4079,4091,4093,4099,4111,4127,4129,4133,4139,4153,4157,4159,4177,4201,4211,4217,4219,4229,4231,4241,4243,4253,4259,4261,4271,4273,4283,4289,4297,4327,4337,4339,4349,4357,4363,4373,4391,4397,4409,4421,4423,4441,4447,4451,4457,4463,4481,4483,4493,4507,4513,4517,4519,4523,4547,4549,4561,4567,4583,4591,4597,4603,4621,4637,4639,4643,4649,4651,4657,4663,4673,4679,4691,4703,4721,4723,4729,4733,4751,4759,4783,4787,4789,4793,4799,4801,4813,4817,4831,4861,4871,4877,4889,4903,4909,4919,4931,4933,4937,4943,4951,4957,4967,4969,4973,4987,4993,4999,5003,5009,5011,5021,5023,5039,5051,5059,5077,5081,5087,5099,5101,5107,5113,5119,5147,5153,5167,5171,5179,5189,5197,5209,5227,5231,5233,5237,5261,5273,5279,5281,5297,5303,5309,5323,5333,5347,5351,5381,5387,5393,5399,5407,5413,5417,5419,5431,5437,5441,5443,5449,5471,5477,5479,5483,5501,5503,5507,5519,5521,5527,5531,5557,5563,5569,5573,5581,5591,5623,5639,5641,5647,5651,5653,5657,5659,5669,5683,5689,5693,5701,5711,5717,5737,5741,5743,5749,5779,5783,5791,5801,5807,5813,5821,5827,5839,5843,5849,5851,5857,5861,5867,5869,5879,5881,5897,5903,5923,5927,5939,5953,5981,5987,6007,6011,6029,6037,6043,6047,6053,6067,6073,6079,6089,6091,6101,6113,6121,6131,6133,6143,6151,6163,6173,6197,6199,6203,6211,6217,6221,6229,6247,6257,6263,6269,6271,6277,6287,6299,6301,6311,6317,6323,6329,6337,6343,6353,6359,6361,6367,6373,6379,6389,6397,6421,6427,6449,6451,6469,6473,6481,6491,6521,6529,6547,6551,6553,6563,6569,6571,6577,6581,6599,6607,6619,6637,6653,6659,6661,6673,6679,6689,6691,6701,6703,6709,6719,6733,6737,6761,6763,6779,6781,6791,6793,6803,6823,6827,6829,6833,6841,6857,6863,6869,6871,6883,6899,6907,6911,6917,6947,6949,6959,6961,6967,6971,6977,6983,6991,6997,7001,7013,7019,7027,7039,7043,7057,7069,7079,7103,7109,7121,7127,7129,7151,7159,7177,7187,7193,7207,7211,7213,7219,7229,7237,7243,7247,7253,7283,7297,7307,7309,7321,7331,7333,7349,7351,7369,7393,7411,7417,7433,7451,7457,7459,7477,7481,7487,7489,7499,7507,7517,7523,7529,7537,7541,7547,7549,7559,7561,7573,7577,7583,7589,7591,7603,7607,7621,7639,7643,7649,7669,7673,7681,7687,7691,7699,7703,7717,7723,7727,7741,7753,7757,7759,7789,7793,7817,7823,7829,7841,7853,7867,7873,7877,7879,7883,7901,7907,7919,7927,7933,7937,7949,7951,7963,7993,8009,8011,8017,8039,8053,8059,8069,8081,8087,8089,8093,8101,8111,8117,8123,8147,8161,8167,8171,8179,8191,8209,8219,8221,8231,8233,8237,8243,8263,8269,8273,8287,8291,8293,8297,8311,8317,8329,8353,8363,8369,8377,8387,8389,8419,8423,8429,8431,8443,8447,8461,8467,8501,8513,8521,8527,8537,8539,8543,8563,8573,8581,8597,8599,8609,8623,8627,8629,8641,8647,8663,8669,8677,8681,8689,8693,8699,8707,8713,8719,8731,8737,8741,8747,8753,8761,8779,8783,8803,8807,8819,8821,8831,8837,8839,8849,8861,8863,8867,8887,8893,8923,8929,8933,8941,8951,8963,8969,8971,8999,9001,9007,9011,9013,9029,9041,9043,9049,9059,9067,9091,9103,9109,9127,9133,9137,9151,9157,9161,9173,9181,9187,9199,9203,9209,9221,9227,9239,9241,9257,9277,9281,9283,9293,9311,9319,9323,9337,9341,9343,9349,9371,9377,9391,9397,9403,9413,9419,9421,9431,9433,9437,9439,9461,9463,9467,9473,9479,9491,9497,9511,9521,9533,9539,9547,9551,9587,9601,9613,9619,9623,9629,9631,9643,9649,9661,9677,9679,9689,9697,9719,9721,9733,9739,9743,9749,9767,9769,9781,9787,9791,9803,9811,9817,9829,9833,9839,9851,9857,9859,9871,9883,9887,9901,9907,9923,9929,9931,9941,9949,9967,9973,10007,10009,10037,10039,10061,10067,10069,10079,10091,10093,10099,10103,10111,10133,10139,10141,10151,10159,10163,10169,10177,10181,10193,10211,10223,10243,10247,10253,10259,10267,10271,10273,10289,10301,10303,10313,10321,10331,10333,10337,10343,10357,10369,10391,10399,10427,10429,10433,10453,10457,10459,10463,10477,10487,10499,10501,10513,10529,10531,10559,10567,10589,10597,10601,10607,10613,10627,10631,10639,10651,10657,10663,10667,10687,10691,10709,10711,10723,10729,10733,10739,10753,10771,10781,10789,10799,10831,10837,10847,10853,10859,10861,10867,10883,10889,10891,10903,10909,10937,10939,10949,10957,10973,10979,10987,10993,11003,11027,11047,11057,11059,11069,11071,11083,11087,11093,11113,11117,11119,11131,11149,11159,11161,11171,11173,11177,11197,11213,11239,11243,11251,11257,11261,11273,11279,11287,11299,11311,11317,11321,11329,11351,11353,11369,11383,11393,11399,11411,11423,11437,11443,11447,11467,11471,11483,11489,11491,11497,11503,11519,11527,11549,11551,11579,11587,11593,11597,11617,11621,11633,11657,11677,11681,11689,11699,11701,11717,11719,11731,11743,11777,11779,11783,11789,11801,11807,11813,11821,11827,11831,11833,11839,11863,11867,11887,11897,11903,11909,11923,11927,11933,11939,11941,11953,11959,11969,11971,11981,11987,12007,12011,12037,12041,12043,12049,12071,12073,12097,12101,12107,12109,12113,12119,12143,12149,12157,12161,12163,12197,12203,12211,12227,12239,12241,12251,12253,12263,12269,12277,12281,12289,12301,12323,12329,12343,12347,12373,12377,12379,12391,12401,12409,12413,12421,12433,12437,12451,12457,12473,12479,12487,12491,12497,12503,12511,12517,12527,12539,12541,12547,12553,12569,12577,12583,12589,12601,12611,12613,12619,12637,12641,12647,12653,12659,12671,12689,12697,12703,12713,12721,12739,12743,12757,12763,12781,12791,12799,12809,12821,12823,12829,12841,12853,12889,12893,12899,12907,12911,12917,12919,12923,12941,12953,12959,12967,12973,12979,12983,13001,13003,13007,13009,13033,13037,13043,13049,13063,13093,13099,13103,13109,13121,13127,13147,13151,13159,13163,13171,13177,13183,13187,13217,13219,13229,13241,13249,13259,13267,13291,13297,13309,13313,13327,13331,13337,13339,13367,13381,13397,13399,13411,13417,13421,13441,13451,13457,13463,13469,13477,13487,13499,13513,13523,13537,13553,13567,13577,13591,13597,13613,13619,13627,13633,13649,13669,13679,13681,13687,13691,13693,13697,13709,13711,13721,13723,13729,13751,13757,13759,13763,13781,13789,13799,13807,13829,13831,13841,13859,13873,13877,13879,13883,13901,13903,13907,13913,13921,13931,13933,13963,13967,13997,13999,14009,14011,14029,14033,14051,14057,14071,14081,14083,14087,14107,14143,14149,14153,14159,14173,14177,14197,14207,14221,14243,14249,14251,14281,14293,14303,14321,14323,14327,14341,14347,14369,14387,14389,14401,14407,14411,14419,14423,14431,14437,14447,14449,14461,14479,14489,14503,14519,14533,14537,14543,14549,14551,14557,14561,14563,14591,14593,14621,14627,14629,14633,14639,14653,14657,14669,14683,14699,14713,14717,14723,14731,14737,14741,14747,14753,14759,14767,14771,14779,14783,14797,14813,14821,14827,14831,14843,14851,14867,14869,14879,14887,14891,14897,14923,14929,14939,14947,14951,14957,14969,14983,15013,15017,15031,15053,15061,15073,15077,15083,15091,15101,15107,15121,15131,15137,15139,15149,15161,15173,15187,15193,15199,15217,15227,15233,15241,15259,15263,15269,15271,15277,15287,15289,15299,15307,15313,15319,15329,15331,15349,15359,15361,15373,15377,15383,15391,15401,15413,15427,15439,15443,15451,15461,15467,15473,15493,15497,15511,15527,15541,15551,15559,15569,15581,15583,15601,15607,15619,15629,15641,15643,15647,15649,15661,15667,15671,15679,15683,15727,15731,15733,15737,15739,15749,15761,15767,15773,15787,15791,15797,15803,15809,15817,15823,15859,15877,15881,15887,15889,15901,15907,15913,15919,15923,15937,15959,15971,15973,15991,16001,16007,16033,16057,16061,16063,16067,16069,16073,16087,16091,16097,16103,16111,16127,16139,16141,16183,16187,16189,16193,16217,16223,16229,16231,16249,16253,16267,16273,16301,16319,16333,16339,16349,16361,16363,16369,16381,16411,16417,16421,16427,16433,16447,16451,16453,16477,16481,16487,16493,16519,16529,16547,16553,16561,16567,16573,16603,16607,16619,16631,16633,16649,16651,16657,16661,16673,16691,16693,16699,16703,16729,16741,16747,16759,16763,16787,16811,16823,16829,16831,16843,16871,16879,16883,16889,16901,16903,16921,16927,16931,16937,16943,16963,16979,16981,16987,16993,17011,17021,17027,17029,17033,17041,17047,17053,17077,17093,17099,17107,17117,17123,17137,17159,17167,17183,17189,17191,17203,17207,17209,17231,17239,17257,17291,17293,17299,17317,17321,17327,17333,17341,17351,17359,17377,17383,17387,17389,17393,17401,17417,17419,17431,17443,17449,17467,17471,17477,17483,17489,17491,17497,17509,17519,17539,17551,17569,17573,17579,17581,17597,17599,17609,17623,17627,17657,17659,17669,17681,17683,17707,17713,17729,17737,17747,17749,17761,17783,17789,17791,17807,17827,17837,17839,17851,17863};
class Ffl_jpverbSIG0 {
  private:
	int iFfl_jpverbSIG0Wave0_idx;
  public:
	int getNumInputsFfl_jpverbSIG0() {
		return 0;
	}
	int getNumOutputsFfl_jpverbSIG0() {
		return 1;
	}
	void instanceInitFfl_jpverbSIG0(int sample_rate) {
		iFfl_jpverbSIG0Wave0_idx = 0;
	}
	void fillFfl_jpverbSIG0(int count, int* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			table[i1] = iFfl_jpverbSIG0Wave0[iFfl_jpverbSIG0Wave0_idx];
			iFfl_jpverbSIG0Wave0_idx = (1 + iFfl_jpverbSIG0Wave0_idx) % 2048;
		}
	}
};
static Ffl_jpverbSIG0* newFfl_jpverbSIG0() { return (Ffl_jpverbSIG0*)new Ffl_jpverbSIG0(); }
static void deleteFfl_jpverbSIG0(Ffl_jpverbSIG0* dsp) { delete dsp; }
static int itbl0Ffl_jpverbSIG0[2048];
class Ffl_jpverb : public dsp {
 private:
	int iVec0[2];
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst6;
	FAUSTFLOAT fHslider0;
	float fRec19[2];
	float fRec21[2];
	float fRec25[2];
	int IOTA0;
	float fVec1[16384];
	float fVec2[2];
	float fRec24[2];
	float fRec22[2];
	float fRec27[2];
	float fVec3[16384];
	float fVec4[2];
	float fRec26[2];
	float fRec23[2];
	float fRec31[2];
	float fVec5[16384];
	float fVec6[2];
	float fRec30[2];
	float fRec28[2];
	float fRec33[2];
	float fVec7[16384];
	float fVec8[2];
	float fRec32[2];
	float fRec29[2];
	float fRec37[2];
	float fVec9[16384];
	float fVec10[2];
	float fRec36[2];
	float fRec34[2];
	float fRec39[2];
	float fVec11[16384];
	float fVec12[2];
	float fRec38[2];
	float fRec35[2];
	float fRec43[2];
	float fVec13[16384];
	float fVec14[2];
	float fRec42[2];
	float fRec40[2];
	float fRec45[2];
	float fVec15[16384];
	float fVec16[2];
	float fRec44[2];
	float fRec41[2];
	float fRec49[2];
	float fVec17[16384];
	float fVec18[2];
	float fRec48[2];
	float fRec46[2];
	float fRec51[2];
	float fVec19[16384];
	float fVec20[2];
	float fRec50[2];
	float fRec47[2];
	float fVec21[1024];
	FAUSTFLOAT fHslider1;
	float fConst7;
	float fRec52[2];
	float fRec53[2];
	FAUSTFLOAT fHslider2;
	float fVec22[16384];
	float fVec23[2];
	float fRec20[2];
	float fRec57[2];
	float fRec59[2];
	float fVec24[1024];
	float fVec25[16384];
	float fVec26[2];
	float fRec58[2];
	float fVec27[16384];
	float fVec28[2];
	float fRec56[2];
	float fRec54[2];
	float fRec61[2];
	float fVec29[16384];
	float fVec30[2];
	float fRec60[2];
	float fRec55[2];
	float fRec65[2];
	float fVec31[16384];
	float fVec32[2];
	float fRec64[2];
	float fRec62[2];
	float fRec67[2];
	float fVec33[16384];
	float fVec34[2];
	float fRec66[2];
	float fRec63[2];
	float fRec71[2];
	float fVec35[16384];
	float fVec36[2];
	float fRec70[2];
	float fRec68[2];
	float fRec73[2];
	float fVec37[16384];
	float fVec38[2];
	float fRec72[2];
	float fRec69[2];
	float fRec77[2];
	float fVec39[16384];
	float fVec40[2];
	float fRec76[2];
	float fRec74[2];
	float fRec79[2];
	float fVec41[16384];
	float fVec42[2];
	float fRec78[2];
	float fRec75[2];
	float fRec83[2];
	float fVec43[16384];
	float fVec44[2];
	float fRec82[2];
	float fRec80[2];
	float fRec85[2];
	float fVec45[16384];
	float fVec46[2];
	float fRec84[2];
	float fRec81[2];
	float fVec47[16384];
	float fVec48[16384];
	float fVec49[2];
	float fRec18[2];
	float fConst8;
	float fConst9;
	float fConst10;
	float fRec16[2];
	float fConst11;
	float fConst12;
	float fRec13[2];
	float fConst13;
	float fRec14[2];
	float fConst14;
	float fConst15;
	float fRec10[2];
	float fRec11[2];
	float fConst16;
	float fConst17;
	float fConst18;
	float fRec8[2];
	float fConst19;
	float fConst20;
	float fRec5[2];
	float fConst21;
	float fRec6[2];
	float fConst22;
	float fConst23;
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider3;
	float fRec96[2];
	float fRec91[2];
	float fRec92[2];
	float fRec86[2];
	float fRec87[2];
	FAUSTFLOAT fHslider4;
	float fConst24;
	float fRec111[2];
	float fRec106[2];
	float fRec107[2];
	float fRec101[2];
	float fRec102[2];
	float fConst26;
	float fRec98[2];
	float fRec99[2];
	float fConst27;
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
	float fVec50[1024];
	float fVec51[2];
	FAUSTFLOAT fHslider7;
	float fRec113[2];
	FAUSTFLOAT fHslider8;
	float fRec134[2];
	float fVec52[16384];
	float fVec53[16384];
	float fVec54[2];
	float fRec133[2];
	float fRec131[2];
	float fRec128[2];
	float fRec129[2];
	float fRec125[2];
	float fRec126[2];
	float fRec123[2];
	float fRec120[2];
	float fRec121[2];
	float fRec117[2];
	float fRec118[2];
	float fRec145[2];
	float fRec140[2];
	float fRec141[2];
	float fRec135[2];
	float fRec136[2];
	float fRec160[2];
	float fRec155[2];
	float fRec156[2];
	float fRec150[2];
	float fRec151[2];
	float fRec147[2];
	float fRec148[2];
	float fVec55[1024];
	float fVec56[2];
	float fRec162[2];
	float fVec57[16384];
	float fVec58[2];
	float fRec116[2];
	float fRec114[2];
	float fRec164[2];
	float fVec59[16384];
	float fVec60[2];
	float fRec163[2];
	float fRec115[2];
	float fVec61[16384];
	float fVec62[2];
	float fRec167[2];
	float fRec165[2];
	float fVec63[16384];
	float fVec64[2];
	float fRec168[2];
	float fRec166[2];
	float fVec65[16384];
	float fVec66[2];
	float fRec171[2];
	float fRec169[2];
	float fRec173[2];
	float fVec67[16384];
	float fVec68[2];
	float fRec172[2];
	float fRec170[2];
	float fRec177[2];
	float fVec69[16384];
	float fVec70[2];
	float fRec176[2];
	float fRec174[2];
	float fVec71[16384];
	float fVec72[2];
	float fRec178[2];
	float fRec175[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider9;
 public:
	Ffl_jpverb() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffl_jpverbSIG0* sig0 = newFfl_jpverbSIG0();
		sig0->instanceInitFfl_jpverbSIG0(sample_rate);
		sig0->fillFfl_jpverbSIG0(2048, itbl0Ffl_jpverbSIG0);
		deleteFfl_jpverbSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(1570.7964f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.618034f;
		fConst3 = fConst1 + 1.618034f;
		fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(12566.371f / fConst0, 1.5676547f)));
		fConst5 = fConst4 + 0.618034f;
		fConst6 = fConst4 + 1.618034f;
		fConst7 = 6.2831855f / fConst0;
		fConst8 = std::min<float>(3.4028235e+38f, 1.0f / (fConst4 + 1.0f));
		fConst9 = fConst4 * fConst8;
		fConst10 = 2.0f * fConst9;
		fConst11 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * fConst6 + 1.0f));
		fConst12 = 2.0f * fConst11;
		fConst13 = 2.0f * fConst4;
		fConst14 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * fConst5 + 1.0f));
		fConst15 = 2.0f * fConst14;
		fConst16 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst17 = fConst1 * fConst16;
		fConst18 = 2.0f * fConst17;
		fConst19 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst20 = 2.0f * fConst19;
		fConst21 = 2.0f * fConst1;
		fConst22 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst23 = 2.0f * fConst22;
		fConst24 = 1.618034f * fConst1;
		float fConst25 = std::min<float>(3.4028235e+38f, 1.0f / (1.618034f * fConst1 * (0.618034f * fConst1 + 1.0f) + 1.0f));
		fConst26 = 1.618034f * fConst1 * fConst25;
		fConst27 = fConst25 * (1.0f - fConst24);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.5f);
		fHslider1 = FAUSTFLOAT(1.5f);
		fHslider2 = FAUSTFLOAT(0.2f);
		fHslider3 = FAUSTFLOAT(1.0f);
		fHslider4 = FAUSTFLOAT(1.0f);
		fHslider5 = FAUSTFLOAT(0.8f);
		fHslider6 = FAUSTFLOAT(2.5f);
		fHslider7 = FAUSTFLOAT(0.2f);
		fHslider8 = FAUSTFLOAT(0.7f);
		fHslider9 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec19[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec21[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec25[l3] = 0.0f;
		}
		IOTA0 = 0;
		for (int l4 = 0; l4 < 16384; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec24[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec22[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec27[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 16384; l9 = l9 + 1) {
			fVec3[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec4[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec26[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec23[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec31[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 16384; l14 = l14 + 1) {
			fVec5[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fVec6[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec30[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec28[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec33[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 16384; l19 = l19 + 1) {
			fVec7[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fVec8[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec32[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec29[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec37[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 16384; l24 = l24 + 1) {
			fVec9[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fVec10[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec36[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec34[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec39[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 16384; l29 = l29 + 1) {
			fVec11[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fVec12[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec38[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec35[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec43[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 16384; l34 = l34 + 1) {
			fVec13[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fVec14[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec42[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec40[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec45[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 16384; l39 = l39 + 1) {
			fVec15[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fVec16[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec44[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec41[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec49[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 16384; l44 = l44 + 1) {
			fVec17[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fVec18[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec48[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec46[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec51[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 16384; l49 = l49 + 1) {
			fVec19[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fVec20[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec50[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec47[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 1024; l53 = l53 + 1) {
			fVec21[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec52[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec53[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 16384; l56 = l56 + 1) {
			fVec22[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fVec23[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec20[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec57[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec59[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 1024; l61 = l61 + 1) {
			fVec24[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 16384; l62 = l62 + 1) {
			fVec25[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fVec26[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec58[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 16384; l65 = l65 + 1) {
			fVec27[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fVec28[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec56[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec54[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec61[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 16384; l70 = l70 + 1) {
			fVec29[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fVec30[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec60[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fRec55[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec65[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 16384; l75 = l75 + 1) {
			fVec31[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fVec32[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec64[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec62[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec67[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 16384; l80 = l80 + 1) {
			fVec33[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fVec34[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec66[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec63[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec71[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 16384; l85 = l85 + 1) {
			fVec35[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fVec36[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec70[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec68[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec73[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 16384; l90 = l90 + 1) {
			fVec37[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fVec38[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec72[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec69[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec77[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 16384; l95 = l95 + 1) {
			fVec39[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			fVec40[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			fRec76[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			fRec74[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 2; l99 = l99 + 1) {
			fRec79[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 16384; l100 = l100 + 1) {
			fVec41[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = l101 + 1) {
			fVec42[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = l102 + 1) {
			fRec78[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 2; l103 = l103 + 1) {
			fRec75[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			fRec83[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 16384; l105 = l105 + 1) {
			fVec43[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = l106 + 1) {
			fVec44[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec82[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = l108 + 1) {
			fRec80[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 2; l109 = l109 + 1) {
			fRec85[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 16384; l110 = l110 + 1) {
			fVec45[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = l111 + 1) {
			fVec46[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			fRec84[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = l113 + 1) {
			fRec81[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 16384; l114 = l114 + 1) {
			fVec47[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 16384; l115 = l115 + 1) {
			fVec48[l115] = 0.0f;
		}
		for (int l116 = 0; l116 < 2; l116 = l116 + 1) {
			fVec49[l116] = 0.0f;
		}
		for (int l117 = 0; l117 < 2; l117 = l117 + 1) {
			fRec18[l117] = 0.0f;
		}
		for (int l118 = 0; l118 < 2; l118 = l118 + 1) {
			fRec16[l118] = 0.0f;
		}
		for (int l119 = 0; l119 < 2; l119 = l119 + 1) {
			fRec13[l119] = 0.0f;
		}
		for (int l120 = 0; l120 < 2; l120 = l120 + 1) {
			fRec14[l120] = 0.0f;
		}
		for (int l121 = 0; l121 < 2; l121 = l121 + 1) {
			fRec10[l121] = 0.0f;
		}
		for (int l122 = 0; l122 < 2; l122 = l122 + 1) {
			fRec11[l122] = 0.0f;
		}
		for (int l123 = 0; l123 < 2; l123 = l123 + 1) {
			fRec8[l123] = 0.0f;
		}
		for (int l124 = 0; l124 < 2; l124 = l124 + 1) {
			fRec5[l124] = 0.0f;
		}
		for (int l125 = 0; l125 < 2; l125 = l125 + 1) {
			fRec6[l125] = 0.0f;
		}
		for (int l126 = 0; l126 < 2; l126 = l126 + 1) {
			fRec2[l126] = 0.0f;
		}
		for (int l127 = 0; l127 < 2; l127 = l127 + 1) {
			fRec3[l127] = 0.0f;
		}
		for (int l128 = 0; l128 < 2; l128 = l128 + 1) {
			fRec96[l128] = 0.0f;
		}
		for (int l129 = 0; l129 < 2; l129 = l129 + 1) {
			fRec91[l129] = 0.0f;
		}
		for (int l130 = 0; l130 < 2; l130 = l130 + 1) {
			fRec92[l130] = 0.0f;
		}
		for (int l131 = 0; l131 < 2; l131 = l131 + 1) {
			fRec86[l131] = 0.0f;
		}
		for (int l132 = 0; l132 < 2; l132 = l132 + 1) {
			fRec87[l132] = 0.0f;
		}
		for (int l133 = 0; l133 < 2; l133 = l133 + 1) {
			fRec111[l133] = 0.0f;
		}
		for (int l134 = 0; l134 < 2; l134 = l134 + 1) {
			fRec106[l134] = 0.0f;
		}
		for (int l135 = 0; l135 < 2; l135 = l135 + 1) {
			fRec107[l135] = 0.0f;
		}
		for (int l136 = 0; l136 < 2; l136 = l136 + 1) {
			fRec101[l136] = 0.0f;
		}
		for (int l137 = 0; l137 < 2; l137 = l137 + 1) {
			fRec102[l137] = 0.0f;
		}
		for (int l138 = 0; l138 < 2; l138 = l138 + 1) {
			fRec98[l138] = 0.0f;
		}
		for (int l139 = 0; l139 < 2; l139 = l139 + 1) {
			fRec99[l139] = 0.0f;
		}
		for (int l140 = 0; l140 < 1024; l140 = l140 + 1) {
			fVec50[l140] = 0.0f;
		}
		for (int l141 = 0; l141 < 2; l141 = l141 + 1) {
			fVec51[l141] = 0.0f;
		}
		for (int l142 = 0; l142 < 2; l142 = l142 + 1) {
			fRec113[l142] = 0.0f;
		}
		for (int l143 = 0; l143 < 2; l143 = l143 + 1) {
			fRec134[l143] = 0.0f;
		}
		for (int l144 = 0; l144 < 16384; l144 = l144 + 1) {
			fVec52[l144] = 0.0f;
		}
		for (int l145 = 0; l145 < 16384; l145 = l145 + 1) {
			fVec53[l145] = 0.0f;
		}
		for (int l146 = 0; l146 < 2; l146 = l146 + 1) {
			fVec54[l146] = 0.0f;
		}
		for (int l147 = 0; l147 < 2; l147 = l147 + 1) {
			fRec133[l147] = 0.0f;
		}
		for (int l148 = 0; l148 < 2; l148 = l148 + 1) {
			fRec131[l148] = 0.0f;
		}
		for (int l149 = 0; l149 < 2; l149 = l149 + 1) {
			fRec128[l149] = 0.0f;
		}
		for (int l150 = 0; l150 < 2; l150 = l150 + 1) {
			fRec129[l150] = 0.0f;
		}
		for (int l151 = 0; l151 < 2; l151 = l151 + 1) {
			fRec125[l151] = 0.0f;
		}
		for (int l152 = 0; l152 < 2; l152 = l152 + 1) {
			fRec126[l152] = 0.0f;
		}
		for (int l153 = 0; l153 < 2; l153 = l153 + 1) {
			fRec123[l153] = 0.0f;
		}
		for (int l154 = 0; l154 < 2; l154 = l154 + 1) {
			fRec120[l154] = 0.0f;
		}
		for (int l155 = 0; l155 < 2; l155 = l155 + 1) {
			fRec121[l155] = 0.0f;
		}
		for (int l156 = 0; l156 < 2; l156 = l156 + 1) {
			fRec117[l156] = 0.0f;
		}
		for (int l157 = 0; l157 < 2; l157 = l157 + 1) {
			fRec118[l157] = 0.0f;
		}
		for (int l158 = 0; l158 < 2; l158 = l158 + 1) {
			fRec145[l158] = 0.0f;
		}
		for (int l159 = 0; l159 < 2; l159 = l159 + 1) {
			fRec140[l159] = 0.0f;
		}
		for (int l160 = 0; l160 < 2; l160 = l160 + 1) {
			fRec141[l160] = 0.0f;
		}
		for (int l161 = 0; l161 < 2; l161 = l161 + 1) {
			fRec135[l161] = 0.0f;
		}
		for (int l162 = 0; l162 < 2; l162 = l162 + 1) {
			fRec136[l162] = 0.0f;
		}
		for (int l163 = 0; l163 < 2; l163 = l163 + 1) {
			fRec160[l163] = 0.0f;
		}
		for (int l164 = 0; l164 < 2; l164 = l164 + 1) {
			fRec155[l164] = 0.0f;
		}
		for (int l165 = 0; l165 < 2; l165 = l165 + 1) {
			fRec156[l165] = 0.0f;
		}
		for (int l166 = 0; l166 < 2; l166 = l166 + 1) {
			fRec150[l166] = 0.0f;
		}
		for (int l167 = 0; l167 < 2; l167 = l167 + 1) {
			fRec151[l167] = 0.0f;
		}
		for (int l168 = 0; l168 < 2; l168 = l168 + 1) {
			fRec147[l168] = 0.0f;
		}
		for (int l169 = 0; l169 < 2; l169 = l169 + 1) {
			fRec148[l169] = 0.0f;
		}
		for (int l170 = 0; l170 < 1024; l170 = l170 + 1) {
			fVec55[l170] = 0.0f;
		}
		for (int l171 = 0; l171 < 2; l171 = l171 + 1) {
			fVec56[l171] = 0.0f;
		}
		for (int l172 = 0; l172 < 2; l172 = l172 + 1) {
			fRec162[l172] = 0.0f;
		}
		for (int l173 = 0; l173 < 16384; l173 = l173 + 1) {
			fVec57[l173] = 0.0f;
		}
		for (int l174 = 0; l174 < 2; l174 = l174 + 1) {
			fVec58[l174] = 0.0f;
		}
		for (int l175 = 0; l175 < 2; l175 = l175 + 1) {
			fRec116[l175] = 0.0f;
		}
		for (int l176 = 0; l176 < 2; l176 = l176 + 1) {
			fRec114[l176] = 0.0f;
		}
		for (int l177 = 0; l177 < 2; l177 = l177 + 1) {
			fRec164[l177] = 0.0f;
		}
		for (int l178 = 0; l178 < 16384; l178 = l178 + 1) {
			fVec59[l178] = 0.0f;
		}
		for (int l179 = 0; l179 < 2; l179 = l179 + 1) {
			fVec60[l179] = 0.0f;
		}
		for (int l180 = 0; l180 < 2; l180 = l180 + 1) {
			fRec163[l180] = 0.0f;
		}
		for (int l181 = 0; l181 < 2; l181 = l181 + 1) {
			fRec115[l181] = 0.0f;
		}
		for (int l182 = 0; l182 < 16384; l182 = l182 + 1) {
			fVec61[l182] = 0.0f;
		}
		for (int l183 = 0; l183 < 2; l183 = l183 + 1) {
			fVec62[l183] = 0.0f;
		}
		for (int l184 = 0; l184 < 2; l184 = l184 + 1) {
			fRec167[l184] = 0.0f;
		}
		for (int l185 = 0; l185 < 2; l185 = l185 + 1) {
			fRec165[l185] = 0.0f;
		}
		for (int l186 = 0; l186 < 16384; l186 = l186 + 1) {
			fVec63[l186] = 0.0f;
		}
		for (int l187 = 0; l187 < 2; l187 = l187 + 1) {
			fVec64[l187] = 0.0f;
		}
		for (int l188 = 0; l188 < 2; l188 = l188 + 1) {
			fRec168[l188] = 0.0f;
		}
		for (int l189 = 0; l189 < 2; l189 = l189 + 1) {
			fRec166[l189] = 0.0f;
		}
		for (int l190 = 0; l190 < 16384; l190 = l190 + 1) {
			fVec65[l190] = 0.0f;
		}
		for (int l191 = 0; l191 < 2; l191 = l191 + 1) {
			fVec66[l191] = 0.0f;
		}
		for (int l192 = 0; l192 < 2; l192 = l192 + 1) {
			fRec171[l192] = 0.0f;
		}
		for (int l193 = 0; l193 < 2; l193 = l193 + 1) {
			fRec169[l193] = 0.0f;
		}
		for (int l194 = 0; l194 < 2; l194 = l194 + 1) {
			fRec173[l194] = 0.0f;
		}
		for (int l195 = 0; l195 < 16384; l195 = l195 + 1) {
			fVec67[l195] = 0.0f;
		}
		for (int l196 = 0; l196 < 2; l196 = l196 + 1) {
			fVec68[l196] = 0.0f;
		}
		for (int l197 = 0; l197 < 2; l197 = l197 + 1) {
			fRec172[l197] = 0.0f;
		}
		for (int l198 = 0; l198 < 2; l198 = l198 + 1) {
			fRec170[l198] = 0.0f;
		}
		for (int l199 = 0; l199 < 2; l199 = l199 + 1) {
			fRec177[l199] = 0.0f;
		}
		for (int l200 = 0; l200 < 16384; l200 = l200 + 1) {
			fVec69[l200] = 0.0f;
		}
		for (int l201 = 0; l201 < 2; l201 = l201 + 1) {
			fVec70[l201] = 0.0f;
		}
		for (int l202 = 0; l202 < 2; l202 = l202 + 1) {
			fRec176[l202] = 0.0f;
		}
		for (int l203 = 0; l203 < 2; l203 = l203 + 1) {
			fRec174[l203] = 0.0f;
		}
		for (int l204 = 0; l204 < 16384; l204 = l204 + 1) {
			fVec71[l204] = 0.0f;
		}
		for (int l205 = 0; l205 < 2; l205 = l205 + 1) {
			fVec72[l205] = 0.0f;
		}
		for (int l206 = 0; l206 < 2; l206 = l206 + 1) {
			fRec178[l206] = 0.0f;
		}
		for (int l207 = 0; l207 < 2; l207 = l207 + 1) {
			fRec175[l207] = 0.0f;
		}
		for (int l208 = 0; l208 < 2; l208 = l208 + 1) {
			fRec0[l208] = 0.0f;
		}
		for (int l209 = 0; l209 < 2; l209 = l209 + 1) {
			fRec1[l209] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_jpverb* clone() {
		return new Ffl_jpverb();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider5, "10", "");
		ui_interface->addHorizontalSlider("High", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider9, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider9, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider6, "2", "");
		ui_interface->declare(&fHslider6, "scale", "log");
		ui_interface->declare(&fHslider6, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider6, FAUSTFLOAT(2.5f), FAUSTFLOAT(0.3f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0197f));
		ui_interface->declare(&fHslider7, "3", "");
		ui_interface->addHorizontalSlider("Damping", &fHslider7, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.99f), FAUSTFLOAT(0.00099f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Size", &fHslider0, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.5f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0025f));
		ui_interface->declare(&fHslider8, "5", "");
		ui_interface->addHorizontalSlider("Diffusion", &fHslider8, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0009f));
		ui_interface->declare(&fHslider2, "6", "");
		ui_interface->addHorizontalSlider("Swirl", &fHslider2, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "7", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Swirl speed", &fHslider1, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0049f));
		ui_interface->declare(&fHslider3, "8", "");
		ui_interface->addHorizontalSlider("Low", &fHslider3, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "9", "");
		ui_interface->addHorizontalSlider("Mid", &fHslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = itbl0Ffl_jpverbSIG0[int(134.0f * fSlow0)];
		float fSlow2 = 0.005f * float(iSlow1);
		int iSlow3 = itbl0Ffl_jpverbSIG0[int(54.0f * fSlow0)];
		float fSlow4 = 0.005f * float(iSlow3);
		int iSlow5 = itbl0Ffl_jpverbSIG0[int(1e+01f * fSlow0)];
		float fSlow6 = 0.0001f * float(iSlow5);
		int iSlow7 = itbl0Ffl_jpverbSIG0[int(1.1e+02f * fSlow0)];
		float fSlow8 = 0.0001f * float(iSlow7);
		int iSlow9 = itbl0Ffl_jpverbSIG0[int(4e+01f * fSlow0)];
		float fSlow10 = 0.0001f * float(iSlow9);
		int iSlow11 = itbl0Ffl_jpverbSIG0[int(1.4e+02f * fSlow0)];
		float fSlow12 = 0.0001f * float(iSlow11);
		int iSlow13 = itbl0Ffl_jpverbSIG0[int(7e+01f * fSlow0)];
		float fSlow14 = 0.0001f * float(iSlow13);
		int iSlow15 = itbl0Ffl_jpverbSIG0[int(1.7e+02f * fSlow0)];
		float fSlow16 = 0.0001f * float(iSlow15);
		int iSlow17 = itbl0Ffl_jpverbSIG0[int(1e+02f * fSlow0)];
		float fSlow18 = 0.0001f * float(iSlow17);
		int iSlow19 = itbl0Ffl_jpverbSIG0[int(2e+02f * fSlow0)];
		float fSlow20 = 0.0001f * float(iSlow19);
		int iSlow21 = itbl0Ffl_jpverbSIG0[int(1.3e+02f * fSlow0)];
		float fSlow22 = 0.0001f * float(iSlow21);
		int iSlow23 = itbl0Ffl_jpverbSIG0[int(2.3e+02f * fSlow0)];
		float fSlow24 = 0.0001f * float(iSlow23);
		float fSlow25 = fConst7 * float(fHslider1);
		float fSlow26 = std::cos(fSlow25);
		float fSlow27 = std::sin(fSlow25);
		float fSlow28 = 5e+01f * float(fHslider2);
		int iSlow29 = itbl0Ffl_jpverbSIG0[int(125.0f * fSlow0)];
		float fSlow30 = 0.0001f * float(iSlow29);
		int iSlow31 = itbl0Ffl_jpverbSIG0[int(204.0f * fSlow0)];
		float fSlow32 = 0.005f * float(iSlow31);
		int iSlow33 = itbl0Ffl_jpverbSIG0[int(25.0f * fSlow0)];
		float fSlow34 = 0.0001f * float(iSlow33);
		int iSlow35 = itbl0Ffl_jpverbSIG0[int(155.0f * fSlow0)];
		float fSlow36 = 0.0001f * float(iSlow35);
		int iSlow37 = itbl0Ffl_jpverbSIG0[int(55.0f * fSlow0)];
		float fSlow38 = 0.0001f * float(iSlow37);
		int iSlow39 = itbl0Ffl_jpverbSIG0[int(185.0f * fSlow0)];
		float fSlow40 = 0.0001f * float(iSlow39);
		int iSlow41 = itbl0Ffl_jpverbSIG0[int(85.0f * fSlow0)];
		float fSlow42 = 0.0001f * float(iSlow41);
		int iSlow43 = itbl0Ffl_jpverbSIG0[int(215.0f * fSlow0)];
		float fSlow44 = 0.0001f * float(iSlow43);
		int iSlow45 = itbl0Ffl_jpverbSIG0[int(115.0f * fSlow0)];
		float fSlow46 = 0.0001f * float(iSlow45);
		int iSlow47 = itbl0Ffl_jpverbSIG0[int(245.0f * fSlow0)];
		float fSlow48 = 0.0001f * float(iSlow47);
		int iSlow49 = itbl0Ffl_jpverbSIG0[int(145.0f * fSlow0)];
		float fSlow50 = 0.0001f * float(iSlow49);
		float fSlow51 = float(fHslider3);
		float fSlow52 = float(fHslider4);
		float fSlow53 = float(fHslider5);
		float fSlow54 = std::pow(1e+01f, -(0.51f * ((1.25f * fSlow0 + -0.25f) / float(fHslider6))));
		float fSlow55 = float(fHslider7);
		float fSlow56 = float(fHslider8);
		float fSlow57 = std::sin(fSlow56);
		int iSlow58 = itbl0Ffl_jpverbSIG0[int(34.0f * fSlow0)];
		float fSlow59 = 0.005f * float(iSlow58);
		float fSlow60 = std::cos(fSlow56);
		int iSlow61 = itbl0Ffl_jpverbSIG0[int(2.4e+02f * fSlow0)];
		float fSlow62 = 0.0001f * float(iSlow61);
		int iSlow63 = itbl0Ffl_jpverbSIG0[int(1.9e+02f * fSlow0)];
		float fSlow64 = 0.0001f * float(iSlow63);
		int iSlow65 = itbl0Ffl_jpverbSIG0[int(175.0f * fSlow0)];
		float fSlow66 = 0.0001f * float(iSlow65);
		float fSlow67 = float(fHslider9);
		float fSlow68 = 1.0f - fSlow67;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			fRec19[0] = 0.995f * (fRec19[1] + float(iTemp0 * iSlow1)) + fSlow2;
			float fTemp1 = fRec19[0] + -1.49999f;
			float fTemp2 = std::floor(fTemp1);
			fRec21[0] = 0.995f * (fRec21[1] + float(iTemp0 * iSlow3)) + fSlow4;
			float fTemp3 = fRec21[0] + -1.49999f;
			float fTemp4 = std::floor(fTemp3);
			fRec25[0] = 0.9999f * (fRec25[1] + float(iTemp0 * iSlow5)) + fSlow6;
			float fTemp5 = fRec25[0] + -1.49999f;
			float fTemp6 = std::floor(fTemp5);
			float fTemp7 = 0.7602446f * fRec1[1];
			float fTemp8 = 0.6496369f * fRec23[1];
			float fTemp9 = 0.7602446f * fRec0[1] - 0.6496369f * fRec22[1];
			fVec1[IOTA0 & 16383] = 0.70710677f * fTemp9 + 0.70710677f * (fTemp8 - fTemp7);
			float fTemp10 = fVec1[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp5)))))) & 16383];
			fVec2[0] = fTemp10;
			fRec24[0] = fVec2[1] - (fTemp6 + (2.0f - fRec25[0])) * (fRec24[1] - fTemp10) / (fRec25[0] - fTemp6);
			fRec22[0] = fRec24[0];
			fRec27[0] = 0.9999f * (fRec27[1] + float(iTemp0 * iSlow7)) + fSlow8;
			float fTemp11 = fRec27[0] + -1.49999f;
			float fTemp12 = std::floor(fTemp11);
			fVec3[IOTA0 & 16383] = 0.70710677f * fTemp9 + 0.70710677f * (fTemp7 - fTemp8);
			float fTemp13 = fVec3[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp11)))))) & 16383];
			fVec4[0] = fTemp13;
			fRec26[0] = fVec4[1] - (fTemp12 + (2.0f - fRec27[0])) * (fRec26[1] - fTemp13) / (fRec27[0] - fTemp12);
			fRec23[0] = fRec26[0];
			float fTemp14 = 0.7602446f * fRec22[1] + 0.6496369f * fRec0[1];
			fRec31[0] = 0.9999f * (fRec31[1] + float(iTemp0 * iSlow9)) + fSlow10;
			float fTemp15 = fRec31[0] + -1.49999f;
			float fTemp16 = std::floor(fTemp15);
			float fTemp17 = 0.7602446f * fRec23[1] + 0.6496369f * fRec1[1];
			float fTemp18 = 0.7602446f * fTemp17;
			float fTemp19 = 0.6496369f * fRec29[1];
			float fTemp20 = 0.7602446f * fTemp14 - 0.6496369f * fRec28[1];
			fVec5[IOTA0 & 16383] = 0.70710677f * fTemp20 + 0.70710677f * (fTemp19 - fTemp18);
			float fTemp21 = fVec5[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp15)))))) & 16383];
			fVec6[0] = fTemp21;
			fRec30[0] = fVec6[1] - (fTemp16 + (2.0f - fRec31[0])) * (fRec30[1] - fTemp21) / (fRec31[0] - fTemp16);
			fRec28[0] = fRec30[0];
			fRec33[0] = 0.9999f * (fRec33[1] + float(iTemp0 * iSlow11)) + fSlow12;
			float fTemp22 = fRec33[0] + -1.49999f;
			float fTemp23 = std::floor(fTemp22);
			fVec7[IOTA0 & 16383] = 0.70710677f * fTemp20 + 0.70710677f * (fTemp18 - fTemp19);
			float fTemp24 = fVec7[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp22)))))) & 16383];
			fVec8[0] = fTemp24;
			fRec32[0] = fVec8[1] - (fTemp23 + (2.0f - fRec33[0])) * (fRec32[1] - fTemp24) / (fRec33[0] - fTemp23);
			fRec29[0] = fRec32[0];
			float fTemp25 = 0.7602446f * fRec28[1] + 0.6496369f * fTemp14;
			fRec37[0] = 0.9999f * (fRec37[1] + float(iTemp0 * iSlow13)) + fSlow14;
			float fTemp26 = fRec37[0] + -1.49999f;
			float fTemp27 = std::floor(fTemp26);
			float fTemp28 = 0.7602446f * fRec29[1] + 0.6496369f * fTemp17;
			float fTemp29 = 0.7602446f * fTemp28;
			float fTemp30 = 0.6496369f * fRec35[1];
			float fTemp31 = 0.7602446f * fTemp25 - 0.6496369f * fRec34[1];
			fVec9[IOTA0 & 16383] = 0.70710677f * fTemp31 + 0.70710677f * (fTemp30 - fTemp29);
			float fTemp32 = fVec9[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp26)))))) & 16383];
			fVec10[0] = fTemp32;
			fRec36[0] = fVec10[1] - (fTemp27 + (2.0f - fRec37[0])) * (fRec36[1] - fTemp32) / (fRec37[0] - fTemp27);
			fRec34[0] = fRec36[0];
			fRec39[0] = 0.9999f * (fRec39[1] + float(iTemp0 * iSlow15)) + fSlow16;
			float fTemp33 = fRec39[0] + -1.49999f;
			float fTemp34 = std::floor(fTemp33);
			fVec11[IOTA0 & 16383] = 0.70710677f * fTemp31 + 0.70710677f * (fTemp29 - fTemp30);
			float fTemp35 = fVec11[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp33)))))) & 16383];
			fVec12[0] = fTemp35;
			fRec38[0] = fVec12[1] - (fTemp34 + (2.0f - fRec39[0])) * (fRec38[1] - fTemp35) / (fRec39[0] - fTemp34);
			fRec35[0] = fRec38[0];
			float fTemp36 = 0.7602446f * fRec34[1] + 0.6496369f * fTemp25;
			fRec43[0] = 0.9999f * (fRec43[1] + float(iTemp0 * iSlow17)) + fSlow18;
			float fTemp37 = fRec43[0] + -1.49999f;
			float fTemp38 = std::floor(fTemp37);
			float fTemp39 = 0.7602446f * fRec35[1] + 0.6496369f * fTemp28;
			float fTemp40 = 0.7602446f * fTemp39;
			float fTemp41 = 0.6496369f * fRec41[1];
			float fTemp42 = 0.7602446f * fTemp36 - 0.6496369f * fRec40[1];
			fVec13[IOTA0 & 16383] = 0.70710677f * fTemp42 + 0.70710677f * (fTemp41 - fTemp40);
			float fTemp43 = fVec13[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp37)))))) & 16383];
			fVec14[0] = fTemp43;
			fRec42[0] = fVec14[1] - (fTemp38 + (2.0f - fRec43[0])) * (fRec42[1] - fTemp43) / (fRec43[0] - fTemp38);
			fRec40[0] = fRec42[0];
			fRec45[0] = 0.9999f * (fRec45[1] + float(iTemp0 * iSlow19)) + fSlow20;
			float fTemp44 = fRec45[0] + -1.49999f;
			float fTemp45 = std::floor(fTemp44);
			fVec15[IOTA0 & 16383] = 0.70710677f * fTemp42 + 0.70710677f * (fTemp40 - fTemp41);
			float fTemp46 = fVec15[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp44)))))) & 16383];
			fVec16[0] = fTemp46;
			fRec44[0] = fVec16[1] - (fTemp45 + (2.0f - fRec45[0])) * (fRec44[1] - fTemp46) / (fRec45[0] - fTemp45);
			fRec41[0] = fRec44[0];
			float fTemp47 = 0.7602446f * fRec40[1] + 0.6496369f * fTemp36;
			fRec49[0] = 0.9999f * (fRec49[1] + float(iTemp0 * iSlow21)) + fSlow22;
			float fTemp48 = fRec49[0] + -1.49999f;
			float fTemp49 = std::floor(fTemp48);
			float fTemp50 = 0.7602446f * fRec41[1] + 0.6496369f * fTemp39;
			float fTemp51 = 0.7602446f * fTemp50;
			float fTemp52 = 0.6496369f * fRec47[1];
			float fTemp53 = 0.7602446f * fTemp47 - 0.6496369f * fRec46[1];
			fVec17[IOTA0 & 16383] = 0.70710677f * fTemp53 + 0.70710677f * (fTemp52 - fTemp51);
			float fTemp54 = fVec17[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp48)))))) & 16383];
			fVec18[0] = fTemp54;
			fRec48[0] = fVec18[1] - (fTemp49 + (2.0f - fRec49[0])) * (fRec48[1] - fTemp54) / (fRec49[0] - fTemp49);
			fRec46[0] = fRec48[0];
			fRec51[0] = 0.9999f * (fRec51[1] + float(iTemp0 * iSlow23)) + fSlow24;
			float fTemp55 = fRec51[0] + -1.49999f;
			float fTemp56 = std::floor(fTemp55);
			fVec19[IOTA0 & 16383] = 0.70710677f * fTemp53 + 0.70710677f * (fTemp51 - fTemp52);
			float fTemp57 = fVec19[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp55)))))) & 16383];
			fVec20[0] = fTemp57;
			fRec50[0] = fVec20[1] - (fTemp56 + (2.0f - fRec51[0])) * (fRec50[1] - fTemp57) / (fRec51[0] - fTemp56);
			fRec47[0] = fRec50[0];
			float fTemp58 = 0.7602446f * fRec46[1] + 0.6496369f * fTemp47;
			fVec21[IOTA0 & 1023] = fTemp58;
			fRec52[0] = fSlow27 * fRec53[1] + fSlow26 * fRec52[1];
			fRec53[0] = float(iTemp0) + fSlow26 * fRec53[1] - fSlow27 * fRec52[1];
			float fTemp59 = fSlow28 * (fRec53[0] + 1.0f);
			float fTemp60 = fTemp59 + 3.500005f;
			int iTemp61 = int(std::min<float>(516.0f, std::max<float>(-4.0f, fTemp60)));
			int iTemp62 = std::min<int>(516, std::max<int>(0, iTemp61 + 4));
			float fTemp63 = std::floor(fTemp60);
			float fTemp64 = fTemp59 + (2.0f - fTemp63);
			float fTemp65 = fTemp59 + (3.0f - fTemp63);
			float fTemp66 = fTemp59 + (4.0f - fTemp63);
			float fTemp67 = fTemp59 + (5.0f - fTemp63);
			float fTemp68 = fTemp67 * fTemp66;
			float fTemp69 = fTemp68 * fTemp65;
			float fTemp70 = fTemp69 * fTemp64;
			int iTemp71 = std::min<int>(516, std::max<int>(0, iTemp61 + 3));
			int iTemp72 = std::min<int>(516, std::max<int>(0, iTemp61 + 2));
			int iTemp73 = std::min<int>(516, std::max<int>(0, iTemp61 + 1));
			int iTemp74 = std::min<int>(516, std::max<int>(0, iTemp61));
			float fTemp75 = fTemp59 + (1.0f - fTemp63);
			fVec22[IOTA0 & 16383] = fTemp75 * (fTemp64 * (fTemp65 * (0.041666668f * fVec21[(IOTA0 - iTemp74) & 1023] * fTemp66 - 0.16666667f * fTemp67 * fVec21[(IOTA0 - iTemp73) & 1023]) + 0.25f * fTemp68 * fVec21[(IOTA0 - iTemp72) & 1023]) - 0.16666667f * fTemp69 * fVec21[(IOTA0 - iTemp71) & 1023]) + 0.041666668f * fTemp70 * fVec21[(IOTA0 - iTemp62) & 1023];
			float fTemp76 = fVec22[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp3)))))) & 16383];
			fVec23[0] = fTemp76;
			fRec20[0] = fVec23[1] - (fTemp4 + (2.0f - fRec21[0])) * (fRec20[1] - fTemp76) / (fRec21[0] - fTemp4);
			fRec57[0] = 0.9999f * (fRec57[1] + float(iTemp0 * iSlow29)) + fSlow30;
			float fTemp77 = fRec57[0] + -1.49999f;
			float fTemp78 = std::floor(fTemp77);
			fRec59[0] = 0.995f * (fRec59[1] + float(iTemp0 * iSlow31)) + fSlow32;
			float fTemp79 = fRec59[0] + -1.49999f;
			float fTemp80 = std::floor(fTemp79);
			float fTemp81 = 0.7602446f * fRec47[1] + 0.6496369f * fTemp50;
			fVec24[IOTA0 & 1023] = fTemp81;
			float fTemp82 = fSlow28 * (fRec53[0] + -1.0f);
			float fTemp83 = 3.500005f - fTemp82;
			int iTemp84 = int(std::min<float>(516.0f, std::max<float>(-4.0f, fTemp83)));
			float fTemp85 = fTemp82 + std::floor(fTemp83);
			float fTemp86 = 2.0f - fTemp85;
			float fTemp87 = 3.0f - fTemp85;
			float fTemp88 = 4.0f - fTemp85;
			float fTemp89 = 5.0f - fTemp85;
			float fTemp90 = fTemp89 * fTemp88;
			float fTemp91 = fTemp90 * fTemp87;
			fVec25[IOTA0 & 16383] = (1.0f - fTemp85) * (fTemp86 * (fTemp87 * (0.041666668f * fVec24[(IOTA0 - std::min<int>(516, std::max<int>(0, iTemp84))) & 1023] * fTemp88 - 0.16666667f * fTemp89 * fVec24[(IOTA0 - std::min<int>(516, std::max<int>(0, iTemp84 + 1))) & 1023]) + 0.25f * fTemp90 * fVec24[(IOTA0 - std::min<int>(516, std::max<int>(0, iTemp84 + 2))) & 1023]) - 0.16666667f * fTemp91 * fVec24[(IOTA0 - std::min<int>(516, std::max<int>(0, iTemp84 + 3))) & 1023]) + 0.041666668f * fTemp91 * fTemp86 * fVec24[(IOTA0 - std::min<int>(516, std::max<int>(0, iTemp84 + 4))) & 1023];
			float fTemp92 = fVec25[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp79)))))) & 16383];
			fVec26[0] = fTemp92;
			fRec58[0] = fVec26[1] - (fTemp80 + (2.0f - fRec59[0])) * (fRec58[1] - fTemp92) / (fRec59[0] - fTemp80);
			float fTemp93 = 0.7602446f * fRec58[0];
			float fTemp94 = 0.6496369f * fRec55[1];
			float fTemp95 = 0.7602446f * fRec20[0] - 0.6496369f * fRec54[1];
			fVec27[IOTA0 & 16383] = 0.70710677f * fTemp95 + 0.70710677f * (fTemp94 - fTemp93);
			float fTemp96 = fVec27[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp77)))))) & 16383];
			fVec28[0] = fTemp96;
			fRec56[0] = fVec28[1] - (fTemp78 + (2.0f - fRec57[0])) * (fRec56[1] - fTemp96) / (fRec57[0] - fTemp78);
			fRec54[0] = fRec56[0];
			fRec61[0] = 0.9999f * (fRec61[1] + float(iTemp0 * iSlow33)) + fSlow34;
			float fTemp97 = fRec61[0] + -1.49999f;
			float fTemp98 = std::floor(fTemp97);
			fVec29[IOTA0 & 16383] = 0.70710677f * fTemp95 + 0.70710677f * (fTemp93 - fTemp94);
			float fTemp99 = fVec29[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp97)))))) & 16383];
			fVec30[0] = fTemp99;
			fRec60[0] = fVec30[1] - (fTemp98 + (2.0f - fRec61[0])) * (fRec60[1] - fTemp99) / (fRec61[0] - fTemp98);
			fRec55[0] = fRec60[0];
			float fTemp100 = 0.7602446f * fRec54[1] + 0.6496369f * fRec20[0];
			fRec65[0] = 0.9999f * (fRec65[1] + float(iTemp0 * iSlow35)) + fSlow36;
			float fTemp101 = fRec65[0] + -1.49999f;
			float fTemp102 = std::floor(fTemp101);
			float fTemp103 = 0.7602446f * fRec55[1] + 0.6496369f * fRec58[0];
			float fTemp104 = 0.7602446f * fTemp103;
			float fTemp105 = 0.6496369f * fRec63[1];
			float fTemp106 = 0.7602446f * fTemp100 - 0.6496369f * fRec62[1];
			fVec31[IOTA0 & 16383] = 0.70710677f * fTemp106 + 0.70710677f * (fTemp105 - fTemp104);
			float fTemp107 = fVec31[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp101)))))) & 16383];
			fVec32[0] = fTemp107;
			fRec64[0] = fVec32[1] - (fTemp102 + (2.0f - fRec65[0])) * (fRec64[1] - fTemp107) / (fRec65[0] - fTemp102);
			fRec62[0] = fRec64[0];
			fRec67[0] = 0.9999f * (fRec67[1] + float(iTemp0 * iSlow37)) + fSlow38;
			float fTemp108 = fRec67[0] + -1.49999f;
			float fTemp109 = std::floor(fTemp108);
			float fTemp110 = fRec67[0] - fTemp109;
			fVec33[IOTA0 & 16383] = 0.70710677f * fTemp106 + 0.70710677f * (fTemp104 - fTemp105);
			int iTemp111 = std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp108)))));
			float fTemp112 = fVec33[(IOTA0 - iTemp111) & 16383];
			fVec34[0] = fTemp112;
			float fTemp113 = fTemp109 + (2.0f - fRec67[0]);
			fRec66[0] = fVec34[1] - fTemp113 * (fRec66[1] - fTemp112) / fTemp110;
			fRec63[0] = fRec66[0];
			float fTemp114 = 0.7602446f * fRec62[1] + 0.6496369f * fTemp100;
			fRec71[0] = 0.9999f * (fRec71[1] + float(iTemp0 * iSlow39)) + fSlow40;
			float fTemp115 = fRec71[0] + -1.49999f;
			float fTemp116 = std::floor(fTemp115);
			float fTemp117 = 0.7602446f * fRec63[1] + 0.6496369f * fTemp103;
			float fTemp118 = 0.7602446f * fTemp117;
			float fTemp119 = 0.6496369f * fRec69[1];
			float fTemp120 = 0.7602446f * fTemp114 - 0.6496369f * fRec68[1];
			fVec35[IOTA0 & 16383] = 0.70710677f * fTemp120 + 0.70710677f * (fTemp119 - fTemp118);
			float fTemp121 = fVec35[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp115)))))) & 16383];
			fVec36[0] = fTemp121;
			fRec70[0] = fVec36[1] - (fTemp116 + (2.0f - fRec71[0])) * (fRec70[1] - fTemp121) / (fRec71[0] - fTemp116);
			fRec68[0] = fRec70[0];
			fRec73[0] = 0.9999f * (fRec73[1] + float(iTemp0 * iSlow41)) + fSlow42;
			float fTemp122 = fRec73[0] + -1.49999f;
			float fTemp123 = std::floor(fTemp122);
			float fTemp124 = fRec73[0] - fTemp123;
			fVec37[IOTA0 & 16383] = 0.70710677f * fTemp120 + 0.70710677f * (fTemp118 - fTemp119);
			int iTemp125 = std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp122)))));
			float fTemp126 = fVec37[(IOTA0 - iTemp125) & 16383];
			fVec38[0] = fTemp126;
			float fTemp127 = fTemp123 + (2.0f - fRec73[0]);
			fRec72[0] = fVec38[1] - fTemp127 * (fRec72[1] - fTemp126) / fTemp124;
			fRec69[0] = fRec72[0];
			float fTemp128 = 0.7602446f * fRec68[1] + 0.6496369f * fTemp114;
			fRec77[0] = 0.9999f * (fRec77[1] + float(iTemp0 * iSlow43)) + fSlow44;
			float fTemp129 = fRec77[0] + -1.49999f;
			float fTemp130 = std::floor(fTemp129);
			float fTemp131 = fRec77[0] - fTemp130;
			float fTemp132 = 0.7602446f * fRec69[1] + 0.6496369f * fTemp117;
			float fTemp133 = 0.7602446f * fTemp132;
			float fTemp134 = 0.6496369f * fRec75[1];
			float fTemp135 = 0.7602446f * fTemp128 - 0.6496369f * fRec74[1];
			fVec39[IOTA0 & 16383] = 0.70710677f * fTemp135 + 0.70710677f * (fTemp134 - fTemp133);
			int iTemp136 = std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp129)))));
			float fTemp137 = fVec39[(IOTA0 - iTemp136) & 16383];
			fVec40[0] = fTemp137;
			float fTemp138 = fTemp130 + (2.0f - fRec77[0]);
			fRec76[0] = fVec40[1] - fTemp138 * (fRec76[1] - fTemp137) / fTemp131;
			fRec74[0] = fRec76[0];
			fRec79[0] = 0.9999f * (fRec79[1] + float(iTemp0 * iSlow45)) + fSlow46;
			float fTemp139 = fRec79[0] + -1.49999f;
			float fTemp140 = std::floor(fTemp139);
			float fTemp141 = fRec79[0] - fTemp140;
			fVec41[IOTA0 & 16383] = 0.70710677f * fTemp135 + 0.70710677f * (fTemp133 - fTemp134);
			int iTemp142 = std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp139)))));
			float fTemp143 = fVec41[(IOTA0 - iTemp142) & 16383];
			fVec42[0] = fTemp143;
			float fTemp144 = fTemp140 + (2.0f - fRec79[0]);
			fRec78[0] = fVec42[1] - fTemp144 * (fRec78[1] - fTemp143) / fTemp141;
			fRec75[0] = fRec78[0];
			float fTemp145 = 0.7602446f * fRec74[1] + 0.6496369f * fTemp128;
			fRec83[0] = 0.9999f * (fRec83[1] + float(iTemp0 * iSlow47)) + fSlow48;
			float fTemp146 = fRec83[0] + -1.49999f;
			float fTemp147 = std::floor(fTemp146);
			float fTemp148 = 0.7602446f * fRec75[1] + 0.6496369f * fTemp132;
			float fTemp149 = 0.7602446f * fTemp148;
			float fTemp150 = 0.6496369f * fRec81[1];
			float fTemp151 = 0.7602446f * fTemp145 - 0.6496369f * fRec80[1];
			fVec43[IOTA0 & 16383] = 0.70710677f * fTemp151 + 0.70710677f * (fTemp150 - fTemp149);
			float fTemp152 = fVec43[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp146)))))) & 16383];
			fVec44[0] = fTemp152;
			fRec82[0] = fVec44[1] - (fTemp147 + (2.0f - fRec83[0])) * (fRec82[1] - fTemp152) / (fRec83[0] - fTemp147);
			fRec80[0] = fRec82[0];
			fRec85[0] = 0.9999f * (fRec85[1] + float(iTemp0 * iSlow49)) + fSlow50;
			float fTemp153 = fRec85[0] + -1.49999f;
			float fTemp154 = std::floor(fTemp153);
			float fTemp155 = fRec85[0] - fTemp154;
			fVec45[IOTA0 & 16383] = 0.70710677f * fTemp151 + 0.70710677f * (fTemp149 - fTemp150);
			int iTemp156 = std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp153)))));
			float fTemp157 = fVec45[(IOTA0 - iTemp156) & 16383];
			fVec46[0] = fTemp157;
			float fTemp158 = fTemp154 + (2.0f - fRec85[0]);
			fRec84[0] = fVec46[1] - fTemp158 * (fRec84[1] - fTemp157) / fTemp155;
			fRec81[0] = fRec84[0];
			float fTemp159 = 0.7602446f * fRec80[1] + 0.6496369f * fTemp145;
			fVec47[IOTA0 & 16383] = fTemp159;
			float fTemp160 = fSlow28 * (fRec52[0] + 1.0f);
			float fTemp161 = fTemp160 + 3.500005f;
			float fTemp162 = std::max<float>(-4.0f, fTemp161);
			int iTemp163 = int(std::min<float>(8196.0f, fTemp162));
			float fTemp164 = std::floor(fTemp161);
			float fTemp165 = fTemp160 + (2.0f - fTemp164);
			float fTemp166 = fTemp160 + (3.0f - fTemp164);
			float fTemp167 = fTemp160 + (4.0f - fTemp164);
			float fTemp168 = fTemp160 + (5.0f - fTemp164);
			float fTemp169 = fTemp168 * fTemp167;
			float fTemp170 = fTemp169 * fTemp166;
			float fTemp171 = fTemp170 * fTemp165;
			float fTemp172 = fTemp160 + (1.0f - fTemp164);
			fVec48[IOTA0 & 16383] = fTemp172 * (fTemp165 * (fTemp166 * (0.041666668f * fVec47[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp163))) & 16383] * fTemp167 - 0.16666667f * fTemp168 * fVec47[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp163 + 1))) & 16383]) + 0.25f * fTemp169 * fVec47[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp163 + 2))) & 16383]) - 0.16666667f * fTemp170 * fVec47[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp163 + 3))) & 16383]) + 0.041666668f * fTemp171 * fVec47[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp163 + 4))) & 16383];
			float fTemp173 = fVec48[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp1)))))) & 16383];
			fVec49[0] = fTemp173;
			fRec18[0] = fVec49[1] - (fTemp2 + (2.0f - fRec19[0])) * (fRec18[1] - fTemp173) / (fRec19[0] - fTemp2);
			float fTemp174 = fRec18[0] - fRec16[1];
			fRec16[0] = fRec16[1] + fConst10 * fTemp174;
			float fRec17 = fRec16[1] + fConst9 * fTemp174;
			float fTemp175 = fRec17 - (fConst6 * fRec13[1] + fRec14[1]);
			fRec13[0] = fRec13[1] + fConst12 * fTemp175;
			float fTemp176 = fRec13[1] + fConst11 * fTemp175;
			fRec14[0] = fRec14[1] + fConst13 * fTemp176;
			float fRec15 = fRec14[1] + fConst4 * fTemp176;
			float fTemp177 = fRec15 - (fConst5 * fRec10[1] + fRec11[1]);
			fRec10[0] = fRec10[1] + fConst15 * fTemp177;
			float fTemp178 = fRec10[1] + fConst14 * fTemp177;
			fRec11[0] = fRec11[1] + fConst13 * fTemp178;
			float fRec12 = fRec11[1] + fConst4 * fTemp178;
			float fTemp179 = fRec12 - fRec8[1];
			fRec8[0] = fRec8[1] + fConst18 * fTemp179;
			float fRec9 = fRec8[1] + fConst17 * fTemp179;
			float fTemp180 = fRec9 - (fConst3 * fRec5[1] + fRec6[1]);
			fRec5[0] = fRec5[1] + fConst20 * fTemp180;
			float fTemp181 = fRec5[1] + fConst19 * fTemp180;
			fRec6[0] = fRec6[1] + fConst21 * fTemp181;
			float fRec7 = fRec6[1] + fConst1 * fTemp181;
			float fTemp182 = fRec7 - (fConst2 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fConst23 * fTemp182;
			float fTemp183 = fRec2[1] + fConst22 * fTemp182;
			fRec3[0] = fRec3[1] + fConst21 * fTemp183;
			float fRec4 = fRec3[1] + fConst1 * fTemp183;
			float fTemp184 = fRec12 - fRec96[1];
			fRec96[0] = fRec96[1] + fConst18 * fTemp184;
			float fRec97 = fConst16 * fTemp184;
			float fTemp185 = fRec97 - (fConst3 * fRec91[1] + fRec92[1]);
			fRec91[0] = fRec91[1] + fConst20 * fTemp185;
			float fTemp186 = fRec91[1] + fConst19 * fTemp185;
			fRec92[0] = fRec92[1] + fConst21 * fTemp186;
			float fRec93 = fRec97;
			float fRec94 = fTemp186;
			float fRec95 = fRec92[1] + fConst1 * fTemp186;
			float fTemp187 = fRec95 + 1.618034f * fRec94;
			float fTemp188 = fRec93 - (fTemp187 + fConst2 * fRec86[1] + fRec87[1]);
			fRec86[0] = fRec86[1] + fConst23 * fTemp188;
			float fTemp189 = fRec86[1] + fConst22 * fTemp188;
			fRec87[0] = fRec87[1] + fConst21 * fTemp189;
			float fRec88 = fRec93 - fTemp187;
			float fRec89 = fTemp189;
			float fRec90 = fRec87[1] + fConst1 * fTemp189;
			float fTemp190 = fRec18[0] - fRec111[1];
			fRec111[0] = fRec111[1] + fConst10 * fTemp190;
			float fRec112 = fConst8 * fTemp190;
			float fTemp191 = fRec112 - (fConst6 * fRec106[1] + fRec107[1]);
			fRec106[0] = fRec106[1] + fConst12 * fTemp191;
			float fTemp192 = fRec106[1] + fConst11 * fTemp191;
			fRec107[0] = fRec107[1] + fConst13 * fTemp192;
			float fRec108 = fRec112;
			float fRec109 = fTemp192;
			float fRec110 = fRec107[1] + fConst4 * fTemp192;
			float fTemp193 = fRec110 + 1.618034f * fRec109;
			float fTemp194 = fRec108 - (fTemp193 + fConst5 * fRec101[1] + fRec102[1]);
			fRec101[0] = fRec101[1] + fConst15 * fTemp194;
			float fTemp195 = fRec101[1] + fConst14 * fTemp194;
			fRec102[0] = fRec102[1] + fConst13 * fTemp195;
			float fRec103 = fRec108 - fTemp193;
			float fRec104 = fTemp195;
			float fRec105 = fRec102[1] + fConst4 * fTemp195;
			float fTemp196 = fRec103 - (fRec105 + 0.618034f * fRec104 + fRec98[1] + 0.38196602f * (fConst24 * fRec98[1] + fRec99[1]));
			float fTemp197 = fRec98[1] + fConst26 * fTemp196;
			fRec98[0] = 2.0f * fTemp197 - fRec98[1];
			float fTemp198 = fRec99[1] + fConst24 * fTemp197;
			fRec99[0] = 2.0f * fTemp198 - fRec99[1];
			float fRec100 = 0.38196602f * fTemp198 + fConst27 * fTemp196 - fRec98[1];
			float fTemp199 = float(input0[i0]);
			float fTemp200 = fTemp199 + fSlow54 * (fSlow53 * fRec100 + fSlow52 * (fRec88 - (fRec90 + 0.618034f * fRec89)) + fSlow51 * fRec4);
			fVec50[IOTA0 & 1023] = fTemp200;
			int iTemp201 = int(std::min<float>(516.0f, fTemp162));
			float fTemp202 = fTemp172 * (fTemp165 * (fTemp166 * (0.041666668f * fTemp167 * fVec50[(IOTA0 - std::min<int>(516, std::max<int>(0, iTemp201))) & 1023] - 0.16666667f * fTemp168 * fVec50[(IOTA0 - std::min<int>(516, std::max<int>(0, iTemp201 + 1))) & 1023]) + 0.25f * fTemp169 * fVec50[(IOTA0 - std::min<int>(516, std::max<int>(0, iTemp201 + 2))) & 1023]) - 0.16666667f * fTemp170 * fVec50[(IOTA0 - std::min<int>(516, std::max<int>(0, iTemp201 + 3))) & 1023]);
			float fTemp203 = 0.041666668f * fTemp171 * fVec50[(IOTA0 - std::min<int>(516, std::max<int>(0, iTemp201 + 4))) & 1023];
			float fTemp204 = fTemp202 + fTemp203;
			fVec51[0] = fTemp204;
			fRec113[0] = fSlow55 * (fRec113[1] + std::min<float>(3.4028235e+38f, fVec51[1] - fTemp204));
			float fTemp205 = fTemp203 + fRec113[0] + fTemp202;
			fRec134[0] = 0.995f * (fRec134[1] + float(iTemp0 * iSlow58)) + fSlow59;
			float fTemp206 = fRec134[0] + -1.49999f;
			float fTemp207 = std::floor(fTemp206);
			float fTemp208 = 0.7602446f * fRec81[1] + 0.6496369f * fTemp148;
			fVec52[IOTA0 & 16383] = fTemp208;
			float fTemp209 = fSlow28 * (fRec52[0] + -1.0f);
			float fTemp210 = 3.500005f - fTemp209;
			int iTemp211 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fTemp210)));
			float fTemp212 = fTemp209 + std::floor(fTemp210);
			float fTemp213 = 2.0f - fTemp212;
			float fTemp214 = 3.0f - fTemp212;
			float fTemp215 = 4.0f - fTemp212;
			float fTemp216 = 5.0f - fTemp212;
			float fTemp217 = fTemp216 * fTemp215;
			float fTemp218 = fTemp217 * fTemp214;
			fVec53[IOTA0 & 16383] = (1.0f - fTemp212) * (fTemp213 * (fTemp214 * (0.041666668f * fVec52[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp211))) & 16383] * fTemp215 - 0.16666667f * fTemp216 * fVec52[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp211 + 1))) & 16383]) + 0.25f * fTemp217 * fVec52[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp211 + 2))) & 16383]) - 0.16666667f * fTemp218 * fVec52[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp211 + 3))) & 16383]) + 0.041666668f * fTemp218 * fTemp213 * fVec52[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp211 + 4))) & 16383];
			float fTemp219 = fVec53[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp206)))))) & 16383];
			fVec54[0] = fTemp219;
			fRec133[0] = fVec54[1] - (fTemp207 + (2.0f - fRec134[0])) * (fRec133[1] - fTemp219) / (fRec134[0] - fTemp207);
			float fTemp220 = fRec133[0] - fRec131[1];
			fRec131[0] = fRec131[1] + fConst10 * fTemp220;
			float fRec132 = fRec131[1] + fConst9 * fTemp220;
			float fTemp221 = fRec132 - (fConst6 * fRec128[1] + fRec129[1]);
			fRec128[0] = fRec128[1] + fConst12 * fTemp221;
			float fTemp222 = fRec128[1] + fConst11 * fTemp221;
			fRec129[0] = fRec129[1] + fConst13 * fTemp222;
			float fRec130 = fRec129[1] + fConst4 * fTemp222;
			float fTemp223 = fRec130 - (fConst5 * fRec125[1] + fRec126[1]);
			fRec125[0] = fRec125[1] + fConst15 * fTemp223;
			float fTemp224 = fRec125[1] + fConst14 * fTemp223;
			fRec126[0] = fRec126[1] + fConst13 * fTemp224;
			float fRec127 = fRec126[1] + fConst4 * fTemp224;
			float fTemp225 = fRec127 - fRec123[1];
			fRec123[0] = fRec123[1] + fConst18 * fTemp225;
			float fRec124 = fRec123[1] + fConst17 * fTemp225;
			float fTemp226 = fRec124 - (fConst3 * fRec120[1] + fRec121[1]);
			fRec120[0] = fRec120[1] + fConst20 * fTemp226;
			float fTemp227 = fRec120[1] + fConst19 * fTemp226;
			fRec121[0] = fRec121[1] + fConst21 * fTemp227;
			float fRec122 = fRec121[1] + fConst1 * fTemp227;
			float fTemp228 = fRec122 - (fConst2 * fRec117[1] + fRec118[1]);
			fRec117[0] = fRec117[1] + fConst23 * fTemp228;
			float fTemp229 = fRec117[1] + fConst22 * fTemp228;
			fRec118[0] = fRec118[1] + fConst21 * fTemp229;
			float fRec119 = fRec118[1] + fConst1 * fTemp229;
			float fTemp230 = fRec127 - fRec145[1];
			fRec145[0] = fRec145[1] + fConst18 * fTemp230;
			float fRec146 = fConst16 * fTemp230;
			float fTemp231 = fRec146 - (fConst3 * fRec140[1] + fRec141[1]);
			fRec140[0] = fRec140[1] + fConst20 * fTemp231;
			float fTemp232 = fRec140[1] + fConst19 * fTemp231;
			fRec141[0] = fRec141[1] + fConst21 * fTemp232;
			float fRec142 = fRec146;
			float fRec143 = fTemp232;
			float fRec144 = fRec141[1] + fConst1 * fTemp232;
			float fTemp233 = fRec144 + 1.618034f * fRec143;
			float fTemp234 = fRec142 - (fTemp233 + fConst2 * fRec135[1] + fRec136[1]);
			fRec135[0] = fRec135[1] + fConst23 * fTemp234;
			float fTemp235 = fRec135[1] + fConst22 * fTemp234;
			fRec136[0] = fRec136[1] + fConst21 * fTemp235;
			float fRec137 = fRec142 - fTemp233;
			float fRec138 = fTemp235;
			float fRec139 = fRec136[1] + fConst1 * fTemp235;
			float fTemp236 = fRec133[0] - fRec160[1];
			fRec160[0] = fRec160[1] + fConst10 * fTemp236;
			float fRec161 = fConst8 * fTemp236;
			float fTemp237 = fRec161 - (fConst6 * fRec155[1] + fRec156[1]);
			fRec155[0] = fRec155[1] + fConst12 * fTemp237;
			float fTemp238 = fRec155[1] + fConst11 * fTemp237;
			fRec156[0] = fRec156[1] + fConst13 * fTemp238;
			float fRec157 = fRec161;
			float fRec158 = fTemp238;
			float fRec159 = fRec156[1] + fConst4 * fTemp238;
			float fTemp239 = fRec159 + 1.618034f * fRec158;
			float fTemp240 = fRec157 - (fTemp239 + fConst5 * fRec150[1] + fRec151[1]);
			fRec150[0] = fRec150[1] + fConst15 * fTemp240;
			float fTemp241 = fRec150[1] + fConst14 * fTemp240;
			fRec151[0] = fRec151[1] + fConst13 * fTemp241;
			float fRec152 = fRec157 - fTemp239;
			float fRec153 = fTemp241;
			float fRec154 = fRec151[1] + fConst4 * fTemp241;
			float fTemp242 = fRec152 - (fRec154 + 0.618034f * fRec153 + fRec147[1] + 0.38196602f * (fConst24 * fRec147[1] + fRec148[1]));
			float fTemp243 = fRec147[1] + fConst26 * fTemp242;
			fRec147[0] = 2.0f * fTemp243 - fRec147[1];
			float fTemp244 = fRec148[1] + fConst24 * fTemp243;
			fRec148[0] = 2.0f * fTemp244 - fRec148[1];
			float fRec149 = 0.38196602f * fTemp244 + fConst27 * fTemp242 - fRec147[1];
			float fTemp245 = float(input1[i0]);
			float fTemp246 = fTemp245 + fSlow54 * (fSlow53 * fRec149 + fSlow52 * (fRec137 - (fRec139 + 0.618034f * fRec138)) + fSlow51 * fRec119);
			fVec55[IOTA0 & 1023] = fTemp246;
			float fTemp247 = fTemp75 * (fTemp64 * (fTemp65 * (0.041666668f * fTemp66 * fVec55[(IOTA0 - iTemp74) & 1023] - 0.16666667f * fTemp67 * fVec55[(IOTA0 - iTemp73) & 1023]) + 0.25f * fTemp68 * fVec55[(IOTA0 - iTemp72) & 1023]) - 0.16666667f * fTemp69 * fVec55[(IOTA0 - iTemp71) & 1023]);
			float fTemp248 = 0.041666668f * fTemp70 * fVec55[(IOTA0 - iTemp62) & 1023];
			float fTemp249 = fTemp247 + fTemp248;
			fVec56[0] = fTemp249;
			fRec162[0] = fSlow55 * (fRec162[1] + std::min<float>(3.4028235e+38f, fVec56[1] - fTemp249));
			float fTemp250 = fTemp248 + fRec162[0] + fTemp247;
			float fTemp251 = fSlow60 * fTemp250;
			float fTemp252 = fSlow57 * fRec115[1];
			float fTemp253 = fSlow60 * fTemp205 - fSlow57 * fRec114[1];
			fVec57[IOTA0 & 16383] = 0.70710677f * fTemp253 + 0.70710677f * (fTemp252 - fTemp251);
			float fTemp254 = fVec57[(IOTA0 - iTemp111) & 16383];
			fVec58[0] = fTemp254;
			fRec116[0] = fVec58[1] - fTemp113 * (fRec116[1] - fTemp254) / fTemp110;
			fRec114[0] = fRec116[0];
			fRec164[0] = 0.9999f * (fRec164[1] + float(iTemp0 * iSlow61)) + fSlow62;
			float fTemp255 = fRec164[0] + -1.49999f;
			float fTemp256 = std::floor(fTemp255);
			fVec59[IOTA0 & 16383] = 0.70710677f * fTemp253 + 0.70710677f * (fTemp251 - fTemp252);
			float fTemp257 = fVec59[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp255)))))) & 16383];
			fVec60[0] = fTemp257;
			fRec163[0] = fVec60[1] - (fTemp256 + (2.0f - fRec164[0])) * (fRec163[1] - fTemp257) / (fRec164[0] - fTemp256);
			fRec115[0] = fRec163[0];
			float fTemp258 = fSlow60 * fRec114[1] + fSlow57 * fTemp205;
			float fTemp259 = fSlow60 * fRec115[1] + fSlow57 * fTemp250;
			float fTemp260 = fSlow60 * fTemp259;
			float fTemp261 = fSlow57 * fRec166[1];
			float fTemp262 = fSlow60 * fTemp258 - fSlow57 * fRec165[1];
			fVec61[IOTA0 & 16383] = 0.70710677f * fTemp262 + 0.70710677f * (fTemp261 - fTemp260);
			float fTemp263 = fVec61[(IOTA0 - iTemp136) & 16383];
			fVec62[0] = fTemp263;
			fRec167[0] = fVec62[1] - fTemp138 * (fRec167[1] - fTemp263) / fTemp131;
			fRec165[0] = fRec167[0];
			fVec63[IOTA0 & 16383] = 0.70710677f * fTemp262 + 0.70710677f * (fTemp260 - fTemp261);
			float fTemp264 = fVec63[(IOTA0 - iTemp125) & 16383];
			fVec64[0] = fTemp264;
			fRec168[0] = fVec64[1] - fTemp127 * (fRec168[1] - fTemp264) / fTemp124;
			fRec166[0] = fRec168[0];
			float fTemp265 = fSlow60 * fRec165[1] + fSlow57 * fTemp258;
			float fTemp266 = fSlow60 * fRec166[1] + fSlow57 * fTemp259;
			float fTemp267 = fSlow60 * fTemp266;
			float fTemp268 = fSlow57 * fRec170[1];
			float fTemp269 = fSlow60 * fTemp265 - fSlow57 * fRec169[1];
			fVec65[IOTA0 & 16383] = 0.70710677f * fTemp269 + 0.70710677f * (fTemp268 - fTemp267);
			float fTemp270 = fVec65[(IOTA0 - iTemp142) & 16383];
			fVec66[0] = fTemp270;
			fRec171[0] = fVec66[1] - fTemp144 * (fRec171[1] - fTemp270) / fTemp141;
			fRec169[0] = fRec171[0];
			fRec173[0] = 0.9999f * (fRec173[1] + float(iTemp0 * iSlow63)) + fSlow64;
			float fTemp271 = fRec173[0] + -1.49999f;
			float fTemp272 = std::floor(fTemp271);
			fVec67[IOTA0 & 16383] = 0.70710677f * fTemp269 + 0.70710677f * (fTemp267 - fTemp268);
			float fTemp273 = fVec67[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp271)))))) & 16383];
			fVec68[0] = fTemp273;
			fRec172[0] = fVec68[1] - (fTemp272 + (2.0f - fRec173[0])) * (fRec172[1] - fTemp273) / (fRec173[0] - fTemp272);
			fRec170[0] = fRec172[0];
			float fTemp274 = fSlow60 * fRec169[1] + fSlow57 * fTemp265;
			fRec177[0] = 0.9999f * (fRec177[1] + float(iTemp0 * iSlow65)) + fSlow66;
			float fTemp275 = fRec177[0] + -1.49999f;
			float fTemp276 = std::floor(fTemp275);
			float fTemp277 = fSlow60 * fRec170[1] + fSlow57 * fTemp266;
			float fTemp278 = fSlow60 * fTemp277;
			float fTemp279 = fSlow57 * fRec175[1];
			float fTemp280 = fSlow60 * fTemp274 - fSlow57 * fRec174[1];
			fVec69[IOTA0 & 16383] = 0.70710677f * fTemp280 + 0.70710677f * (fTemp279 - fTemp278);
			float fTemp281 = fVec69[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp275)))))) & 16383];
			fVec70[0] = fTemp281;
			fRec176[0] = fVec70[1] - (fTemp276 + (2.0f - fRec177[0])) * (fRec176[1] - fTemp281) / (fRec177[0] - fTemp276);
			fRec174[0] = fRec176[0];
			fVec71[IOTA0 & 16383] = 0.70710677f * fTemp280 + 0.70710677f * (fTemp278 - fTemp279);
			float fTemp282 = fVec71[(IOTA0 - iTemp156) & 16383];
			fVec72[0] = fTemp282;
			fRec178[0] = fVec72[1] - fTemp158 * (fRec178[1] - fTemp282) / fTemp155;
			fRec175[0] = fRec178[0];
			fRec0[0] = fSlow60 * fRec174[1] + fSlow57 * fTemp274;
			fRec1[0] = fSlow60 * fRec175[1] + fSlow57 * fTemp277;
			output0[i0] = FAUSTFLOAT(fSlow68 * fTemp199 + fSlow67 * fRec0[0]);
			output1[i0] = FAUSTFLOAT(fSlow68 * fTemp245 + fSlow67 * fRec1[0]);
			iVec0[1] = iVec0[0];
			fRec19[1] = fRec19[0];
			fRec21[1] = fRec21[0];
			fRec25[1] = fRec25[0];
			IOTA0 = IOTA0 + 1;
			fVec2[1] = fVec2[0];
			fRec24[1] = fRec24[0];
			fRec22[1] = fRec22[0];
			fRec27[1] = fRec27[0];
			fVec4[1] = fVec4[0];
			fRec26[1] = fRec26[0];
			fRec23[1] = fRec23[0];
			fRec31[1] = fRec31[0];
			fVec6[1] = fVec6[0];
			fRec30[1] = fRec30[0];
			fRec28[1] = fRec28[0];
			fRec33[1] = fRec33[0];
			fVec8[1] = fVec8[0];
			fRec32[1] = fRec32[0];
			fRec29[1] = fRec29[0];
			fRec37[1] = fRec37[0];
			fVec10[1] = fVec10[0];
			fRec36[1] = fRec36[0];
			fRec34[1] = fRec34[0];
			fRec39[1] = fRec39[0];
			fVec12[1] = fVec12[0];
			fRec38[1] = fRec38[0];
			fRec35[1] = fRec35[0];
			fRec43[1] = fRec43[0];
			fVec14[1] = fVec14[0];
			fRec42[1] = fRec42[0];
			fRec40[1] = fRec40[0];
			fRec45[1] = fRec45[0];
			fVec16[1] = fVec16[0];
			fRec44[1] = fRec44[0];
			fRec41[1] = fRec41[0];
			fRec49[1] = fRec49[0];
			fVec18[1] = fVec18[0];
			fRec48[1] = fRec48[0];
			fRec46[1] = fRec46[0];
			fRec51[1] = fRec51[0];
			fVec20[1] = fVec20[0];
			fRec50[1] = fRec50[0];
			fRec47[1] = fRec47[0];
			fRec52[1] = fRec52[0];
			fRec53[1] = fRec53[0];
			fVec23[1] = fVec23[0];
			fRec20[1] = fRec20[0];
			fRec57[1] = fRec57[0];
			fRec59[1] = fRec59[0];
			fVec26[1] = fVec26[0];
			fRec58[1] = fRec58[0];
			fVec28[1] = fVec28[0];
			fRec56[1] = fRec56[0];
			fRec54[1] = fRec54[0];
			fRec61[1] = fRec61[0];
			fVec30[1] = fVec30[0];
			fRec60[1] = fRec60[0];
			fRec55[1] = fRec55[0];
			fRec65[1] = fRec65[0];
			fVec32[1] = fVec32[0];
			fRec64[1] = fRec64[0];
			fRec62[1] = fRec62[0];
			fRec67[1] = fRec67[0];
			fVec34[1] = fVec34[0];
			fRec66[1] = fRec66[0];
			fRec63[1] = fRec63[0];
			fRec71[1] = fRec71[0];
			fVec36[1] = fVec36[0];
			fRec70[1] = fRec70[0];
			fRec68[1] = fRec68[0];
			fRec73[1] = fRec73[0];
			fVec38[1] = fVec38[0];
			fRec72[1] = fRec72[0];
			fRec69[1] = fRec69[0];
			fRec77[1] = fRec77[0];
			fVec40[1] = fVec40[0];
			fRec76[1] = fRec76[0];
			fRec74[1] = fRec74[0];
			fRec79[1] = fRec79[0];
			fVec42[1] = fVec42[0];
			fRec78[1] = fRec78[0];
			fRec75[1] = fRec75[0];
			fRec83[1] = fRec83[0];
			fVec44[1] = fVec44[0];
			fRec82[1] = fRec82[0];
			fRec80[1] = fRec80[0];
			fRec85[1] = fRec85[0];
			fVec46[1] = fVec46[0];
			fRec84[1] = fRec84[0];
			fRec81[1] = fRec81[0];
			fVec49[1] = fVec49[0];
			fRec18[1] = fRec18[0];
			fRec16[1] = fRec16[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec8[1] = fRec8[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec96[1] = fRec96[0];
			fRec91[1] = fRec91[0];
			fRec92[1] = fRec92[0];
			fRec86[1] = fRec86[0];
			fRec87[1] = fRec87[0];
			fRec111[1] = fRec111[0];
			fRec106[1] = fRec106[0];
			fRec107[1] = fRec107[0];
			fRec101[1] = fRec101[0];
			fRec102[1] = fRec102[0];
			fRec98[1] = fRec98[0];
			fRec99[1] = fRec99[0];
			fVec51[1] = fVec51[0];
			fRec113[1] = fRec113[0];
			fRec134[1] = fRec134[0];
			fVec54[1] = fVec54[0];
			fRec133[1] = fRec133[0];
			fRec131[1] = fRec131[0];
			fRec128[1] = fRec128[0];
			fRec129[1] = fRec129[0];
			fRec125[1] = fRec125[0];
			fRec126[1] = fRec126[0];
			fRec123[1] = fRec123[0];
			fRec120[1] = fRec120[0];
			fRec121[1] = fRec121[0];
			fRec117[1] = fRec117[0];
			fRec118[1] = fRec118[0];
			fRec145[1] = fRec145[0];
			fRec140[1] = fRec140[0];
			fRec141[1] = fRec141[0];
			fRec135[1] = fRec135[0];
			fRec136[1] = fRec136[0];
			fRec160[1] = fRec160[0];
			fRec155[1] = fRec155[0];
			fRec156[1] = fRec156[0];
			fRec150[1] = fRec150[0];
			fRec151[1] = fRec151[0];
			fRec147[1] = fRec147[0];
			fRec148[1] = fRec148[0];
			fVec56[1] = fVec56[0];
			fRec162[1] = fRec162[0];
			fVec58[1] = fVec58[0];
			fRec116[1] = fRec116[0];
			fRec114[1] = fRec114[0];
			fRec164[1] = fRec164[0];
			fVec60[1] = fVec60[0];
			fRec163[1] = fRec163[0];
			fRec115[1] = fRec115[0];
			fVec62[1] = fVec62[0];
			fRec167[1] = fRec167[0];
			fRec165[1] = fRec165[0];
			fVec64[1] = fVec64[0];
			fRec168[1] = fRec168[0];
			fRec166[1] = fRec166[0];
			fVec66[1] = fVec66[0];
			fRec171[1] = fRec171[0];
			fRec169[1] = fRec169[0];
			fRec173[1] = fRec173[0];
			fVec68[1] = fVec68[0];
			fRec172[1] = fRec172[0];
			fRec170[1] = fRec170[0];
			fRec177[1] = fRec177[0];
			fVec70[1] = fVec70[0];
			fRec176[1] = fRec176[0];
			fRec174[1] = fRec174[0];
			fVec72[1] = fVec72[0];
			fRec178[1] = fRec178[0];
			fRec175[1] = fRec175[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFfl_jpverb()    { return new Ffl_jpverb(); }

const static int iFfl_greyholeSIG0Wave0[2048] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,283,293,307,311,313,317,331,337,347,349,353,359,367,373,379,383,389,397,401,409,419,421,431,433,439,443,449,457,461,463,467,479,487,491,499,503,509,521,523,541,547,557,563,569,571,577,587,593,599,601,607,613,617,619,631,641,643,647,653,659,661,673,677,683,691,701,709,719,727,733,739,743,751,757,761,769,773,787,797,809,811,821,823,827,829,839,853,857,859,863,877,881,883,887,907,911,919,929,937,941,947,953,967,971,977,983,991,997,1009,1013,1019,1021,1031,1033,1039,1049,1051,1061,1063,1069,1087,1091,1093,1097,1103,1109,1117,1123,1129,1151,1153,1163,1171,1181,1187,1193,1201,1213,1217,1223,1229,1231,1237,1249,1259,1277,1279,1283,1289,1291,1297,1301,1303,1307,1319,1321,1327,1361,1367,1373,1381,1399,1409,1423,1427,1429,1433,1439,1447,1451,1453,1459,1471,1481,1483,1487,1489,1493,1499,1511,1523,1531,1543,1549,1553,1559,1567,1571,1579,1583,1597,1601,1607,1609,1613,1619,1621,1627,1637,1657,1663,1667,1669,1693,1697,1699,1709,1721,1723,1733,1741,1747,1753,1759,1777,1783,1787,1789,1801,1811,1823,1831,1847,1861,1867,1871,1873,1877,1879,1889,1901,1907,1913,1931,1933,1949,1951,1973,1979,1987,1993,1997,1999,2003,2011,2017,2027,2029,2039,2053,2063,2069,2081,2083,2087,2089,2099,2111,2113,2129,2131,2137,2141,2143,2153,2161,2179,2203,2207,2213,2221,2237,2239,2243,2251,2267,2269,2273,2281,2287,2293,2297,2309,2311,2333,2339,2341,2347,2351,2357,2371,2377,2381,2383,2389,2393,2399,2411,2417,2423,2437,2441,2447,2459,2467,2473,2477,2503,2521,2531,2539,2543,2549,2551,2557,2579,2591,2593,2609,2617,2621,2633,2647,2657,2659,2663,2671,2677,2683,2687,2689,2693,2699,2707,2711,2713,2719,2729,2731,2741,2749,2753,2767,2777,2789,2791,2797,2801,2803,2819,2833,2837,2843,2851,2857,2861,2879,2887,2897,2903,2909,2917,2927,2939,2953,2957,2963,2969,2971,2999,3001,3011,3019,3023,3037,3041,3049,3061,3067,3079,3083,3089,3109,3119,3121,3137,3163,3167,3169,3181,3187,3191,3203,3209,3217,3221,3229,3251,3253,3257,3259,3271,3299,3301,3307,3313,3319,3323,3329,3331,3343,3347,3359,3361,3371,3373,3389,3391,3407,3413,3433,3449,3457,3461,3463,3467,3469,3491,3499,3511,3517,3527,3529,3533,3539,3541,3547,3557,3559,3571,3581,3583,3593,3607,3613,3617,3623,3631,3637,3643,3659,3671,3673,3677,3691,3697,3701,3709,3719,3727,3733,3739,3761,3767,3769,3779,3793,3797,3803,3821,3823,3833,3847,3851,3853,3863,3877,3881,3889,3907,3911,3917,3919,3923,3929,3931,3943,3947,3967,3989,4001,4003,4007,4013,4019,4021,4027,4049,4051,4057,4073,4079,4091,4093,4099,4111,4127,4129,4133,4139,4153,4157,4159,4177,4201,4211,4217,4219,4229,4231,4241,4243,4253,4259,4261,4271,4273,4283,4289,4297,4327,4337,4339,4349,4357,4363,4373,4391,4397,4409,4421,4423,4441,4447,4451,4457,4463,4481,4483,4493,4507,4513,4517,4519,4523,4547,4549,4561,4567,4583,4591,4597,4603,4621,4637,4639,4643,4649,4651,4657,4663,4673,4679,4691,4703,4721,4723,4729,4733,4751,4759,4783,4787,4789,4793,4799,4801,4813,4817,4831,4861,4871,4877,4889,4903,4909,4919,4931,4933,4937,4943,4951,4957,4967,4969,4973,4987,4993,4999,5003,5009,5011,5021,5023,5039,5051,5059,5077,5081,5087,5099,5101,5107,5113,5119,5147,5153,5167,5171,5179,5189,5197,5209,5227,5231,5233,5237,5261,5273,5279,5281,5297,5303,5309,5323,5333,5347,5351,5381,5387,5393,5399,5407,5413,5417,5419,5431,5437,5441,5443,5449,5471,5477,5479,5483,5501,5503,5507,5519,5521,5527,5531,5557,5563,5569,5573,5581,5591,5623,5639,5641,5647,5651,5653,5657,5659,5669,5683,5689,5693,5701,5711,5717,5737,5741,5743,5749,5779,5783,5791,5801,5807,5813,5821,5827,5839,5843,5849,5851,5857,5861,5867,5869,5879,5881,5897,5903,5923,5927,5939,5953,5981,5987,6007,6011,6029,6037,6043,6047,6053,6067,6073,6079,6089,6091,6101,6113,6121,6131,6133,6143,6151,6163,6173,6197,6199,6203,6211,6217,6221,6229,6247,6257,6263,6269,6271,6277,6287,6299,6301,6311,6317,6323,6329,6337,6343,6353,6359,6361,6367,6373,6379,6389,6397,6421,6427,6449,6451,6469,6473,6481,6491,6521,6529,6547,6551,6553,6563,6569,6571,6577,6581,6599,6607,6619,6637,6653,6659,6661,6673,6679,6689,6691,6701,6703,6709,6719,6733,6737,6761,6763,6779,6781,6791,6793,6803,6823,6827,6829,6833,6841,6857,6863,6869,6871,6883,6899,6907,6911,6917,6947,6949,6959,6961,6967,6971,6977,6983,6991,6997,7001,7013,7019,7027,7039,7043,7057,7069,7079,7103,7109,7121,7127,7129,7151,7159,7177,7187,7193,7207,7211,7213,7219,7229,7237,7243,7247,7253,7283,7297,7307,7309,7321,7331,7333,7349,7351,7369,7393,7411,7417,7433,7451,7457,7459,7477,7481,7487,7489,7499,7507,7517,7523,7529,7537,7541,7547,7549,7559,7561,7573,7577,7583,7589,7591,7603,7607,7621,7639,7643,7649,7669,7673,7681,7687,7691,7699,7703,7717,7723,7727,7741,7753,7757,7759,7789,7793,7817,7823,7829,7841,7853,7867,7873,7877,7879,7883,7901,7907,7919,7927,7933,7937,7949,7951,7963,7993,8009,8011,8017,8039,8053,8059,8069,8081,8087,8089,8093,8101,8111,8117,8123,8147,8161,8167,8171,8179,8191,8209,8219,8221,8231,8233,8237,8243,8263,8269,8273,8287,8291,8293,8297,8311,8317,8329,8353,8363,8369,8377,8387,8389,8419,8423,8429,8431,8443,8447,8461,8467,8501,8513,8521,8527,8537,8539,8543,8563,8573,8581,8597,8599,8609,8623,8627,8629,8641,8647,8663,8669,8677,8681,8689,8693,8699,8707,8713,8719,8731,8737,8741,8747,8753,8761,8779,8783,8803,8807,8819,8821,8831,8837,8839,8849,8861,8863,8867,8887,8893,8923,8929,8933,8941,8951,8963,8969,8971,8999,9001,9007,9011,9013,9029,9041,9043,9049,9059,9067,9091,9103,9109,9127,9133,9137,9151,9157,9161,9173,9181,9187,9199,9203,9209,9221,9227,9239,9241,9257,9277,9281,9283,9293,9311,9319,9323,9337,9341,9343,9349,9371,9377,9391,9397,9403,9413,9419,9421,9431,9433,9437,9439,9461,9463,9467,9473,9479,9491,9497,9511,9521,9533,9539,9547,9551,9587,9601,9613,9619,9623,9629,9631,9643,9649,9661,9677,9679,9689,9697,9719,9721,9733,9739,9743,9749,9767,9769,9781,9787,9791,9803,9811,9817,9829,9833,9839,9851,9857,9859,9871,9883,9887,9901,9907,9923,9929,9931,9941,9949,9967,9973,10007,10009,10037,10039,10061,10067,10069,10079,10091,10093,10099,10103,10111,10133,10139,10141,10151,10159,10163,10169,10177,10181,10193,10211,10223,10243,10247,10253,10259,10267,10271,10273,10289,10301,10303,10313,10321,10331,10333,10337,10343,10357,10369,10391,10399,10427,10429,10433,10453,10457,10459,10463,10477,10487,10499,10501,10513,10529,10531,10559,10567,10589,10597,10601,10607,10613,10627,10631,10639,10651,10657,10663,10667,10687,10691,10709,10711,10723,10729,10733,10739,10753,10771,10781,10789,10799,10831,10837,10847,10853,10859,10861,10867,10883,10889,10891,10903,10909,10937,10939,10949,10957,10973,10979,10987,10993,11003,11027,11047,11057,11059,11069,11071,11083,11087,11093,11113,11117,11119,11131,11149,11159,11161,11171,11173,11177,11197,11213,11239,11243,11251,11257,11261,11273,11279,11287,11299,11311,11317,11321,11329,11351,11353,11369,11383,11393,11399,11411,11423,11437,11443,11447,11467,11471,11483,11489,11491,11497,11503,11519,11527,11549,11551,11579,11587,11593,11597,11617,11621,11633,11657,11677,11681,11689,11699,11701,11717,11719,11731,11743,11777,11779,11783,11789,11801,11807,11813,11821,11827,11831,11833,11839,11863,11867,11887,11897,11903,11909,11923,11927,11933,11939,11941,11953,11959,11969,11971,11981,11987,12007,12011,12037,12041,12043,12049,12071,12073,12097,12101,12107,12109,12113,12119,12143,12149,12157,12161,12163,12197,12203,12211,12227,12239,12241,12251,12253,12263,12269,12277,12281,12289,12301,12323,12329,12343,12347,12373,12377,12379,12391,12401,12409,12413,12421,12433,12437,12451,12457,12473,12479,12487,12491,12497,12503,12511,12517,12527,12539,12541,12547,12553,12569,12577,12583,12589,12601,12611,12613,12619,12637,12641,12647,12653,12659,12671,12689,12697,12703,12713,12721,12739,12743,12757,12763,12781,12791,12799,12809,12821,12823,12829,12841,12853,12889,12893,12899,12907,12911,12917,12919,12923,12941,12953,12959,12967,12973,12979,12983,13001,13003,13007,13009,13033,13037,13043,13049,13063,13093,13099,13103,13109,13121,13127,13147,13151,13159,13163,13171,13177,13183,13187,13217,13219,13229,13241,13249,13259,13267,13291,13297,13309,13313,13327,13331,13337,13339,13367,13381,13397,13399,13411,13417,13421,13441,13451,13457,13463,13469,13477,13487,13499,13513,13523,13537,13553,13567,13577,13591,13597,13613,13619,13627,13633,13649,13669,13679,13681,13687,13691,13693,13697,13709,13711,13721,13723,13729,13751,13757,13759,13763,13781,13789,13799,13807,13829,13831,13841,13859,13873,13877,13879,13883,13901,13903,13907,13913,13921,13931,13933,13963,13967,13997,13999,14009,14011,14029,14033,14051,14057,14071,14081,14083,14087,14107,14143,14149,14153,14159,14173,14177,14197,14207,14221,14243,14249,14251,14281,14293,14303,14321,14323,14327,14341,14347,14369,14387,14389,14401,14407,14411,14419,14423,14431,14437,14447,14449,14461,14479,14489,14503,14519,14533,14537,14543,14549,14551,14557,14561,14563,14591,14593,14621,14627,14629,14633,14639,14653,14657,14669,14683,14699,14713,14717,14723,14731,14737,14741,14747,14753,14759,14767,14771,14779,14783,14797,14813,14821,14827,14831,14843,14851,14867,14869,14879,14887,14891,14897,14923,14929,14939,14947,14951,14957,14969,14983,15013,15017,15031,15053,15061,15073,15077,15083,15091,15101,15107,15121,15131,15137,15139,15149,15161,15173,15187,15193,15199,15217,15227,15233,15241,15259,15263,15269,15271,15277,15287,15289,15299,15307,15313,15319,15329,15331,15349,15359,15361,15373,15377,15383,15391,15401,15413,15427,15439,15443,15451,15461,15467,15473,15493,15497,15511,15527,15541,15551,15559,15569,15581,15583,15601,15607,15619,15629,15641,15643,15647,15649,15661,15667,15671,15679,15683,15727,15731,15733,15737,15739,15749,15761,15767,15773,15787,15791,15797,15803,15809,15817,15823,15859,15877,15881,15887,15889,15901,15907,15913,15919,15923,15937,15959,15971,15973,15991,16001,16007,16033,16057,16061,16063,16067,16069,16073,16087,16091,16097,16103,16111,16127,16139,16141,16183,16187,16189,16193,16217,16223,16229,16231,16249,16253,16267,16273,16301,16319,16333,16339,16349,16361,16363,16369,16381,16411,16417,16421,16427,16433,16447,16451,16453,16477,16481,16487,16493,16519,16529,16547,16553,16561,16567,16573,16603,16607,16619,16631,16633,16649,16651,16657,16661,16673,16691,16693,16699,16703,16729,16741,16747,16759,16763,16787,16811,16823,16829,16831,16843,16871,16879,16883,16889,16901,16903,16921,16927,16931,16937,16943,16963,16979,16981,16987,16993,17011,17021,17027,17029,17033,17041,17047,17053,17077,17093,17099,17107,17117,17123,17137,17159,17167,17183,17189,17191,17203,17207,17209,17231,17239,17257,17291,17293,17299,17317,17321,17327,17333,17341,17351,17359,17377,17383,17387,17389,17393,17401,17417,17419,17431,17443,17449,17467,17471,17477,17483,17489,17491,17497,17509,17519,17539,17551,17569,17573,17579,17581,17597,17599,17609,17623,17627,17657,17659,17669,17681,17683,17707,17713,17729,17737,17747,17749,17761,17783,17789,17791,17807,17827,17837,17839,17851,17863};
class Ffl_greyholeSIG0 {
  private:
	int iFfl_greyholeSIG0Wave0_idx;
  public:
	int getNumInputsFfl_greyholeSIG0() {
		return 0;
	}
	int getNumOutputsFfl_greyholeSIG0() {
		return 1;
	}
	void instanceInitFfl_greyholeSIG0(int sample_rate) {
		iFfl_greyholeSIG0Wave0_idx = 0;
	}
	void fillFfl_greyholeSIG0(int count, int* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			table[i1] = iFfl_greyholeSIG0Wave0[iFfl_greyholeSIG0Wave0_idx];
			iFfl_greyholeSIG0Wave0_idx = (1 + iFfl_greyholeSIG0Wave0_idx) % 2048;
		}
	}
};
static Ffl_greyholeSIG0* newFfl_greyholeSIG0() { return (Ffl_greyholeSIG0*)new Ffl_greyholeSIG0(); }
static void deleteFfl_greyholeSIG0(Ffl_greyholeSIG0* dsp) { delete dsp; }
static int itbl0Ffl_greyholeSIG0[2048];
class Ffl_greyhole : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	int iVec1[2];
	int IOTA0;
	FAUSTFLOAT fHslider1;
	float fVec2[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec5[2];
	float fRec6[2];
	FAUSTFLOAT fHslider2;
	float fVec3[2];
	float fConst2;
	float fVec4[131072];
	FAUSTFLOAT fHslider3;
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	FAUSTFLOAT fHslider4;
	float fVec5[2];
	FAUSTFLOAT fHslider5;
	float fRec23[2];
	float fVec6[16384];
	float fVec7[2];
	float fRec22[2];
	float fRec20[2];
	float fRec25[2];
	float fVec8[131072];
	float fVec9[16384];
	float fVec10[2];
	float fRec24[2];
	float fRec21[2];
	float fVec11[16384];
	float fRec26[2];
	float fVec12[2];
	float fRec19[2];
	float fRec17[2];
	float fRec28[2];
	float fVec13[16384];
	float fVec14[2];
	float fRec27[2];
	float fRec18[2];
	float fVec15[16384];
	float fRec29[2];
	float fVec16[2];
	float fRec16[2];
	float fRec14[2];
	float fRec31[2];
	float fVec17[16384];
	float fVec18[2];
	float fRec30[2];
	float fRec15[2];
	float fVec19[16384];
	float fRec32[2];
	float fVec20[2];
	float fRec13[2];
	float fRec11[2];
	float fRec34[2];
	float fVec21[16384];
	float fVec22[2];
	float fRec33[2];
	float fRec12[2];
	float fRec47[2];
	float fVec23[16384];
	float fVec24[2];
	float fRec46[2];
	float fRec44[2];
	float fRec49[2];
	float fVec25[16384];
	float fVec26[2];
	float fRec48[2];
	float fRec45[2];
	float fVec27[16384];
	float fRec50[2];
	float fVec28[2];
	float fRec43[2];
	float fRec41[2];
	float fRec52[2];
	float fVec29[16384];
	float fVec30[2];
	float fRec51[2];
	float fRec42[2];
	float fVec31[16384];
	float fRec53[2];
	float fVec32[2];
	float fRec40[2];
	float fRec38[2];
	float fRec55[2];
	float fVec33[16384];
	float fVec34[2];
	float fRec54[2];
	float fRec39[2];
	float fVec35[16384];
	float fRec56[2];
	float fVec36[2];
	float fRec37[2];
	float fRec35[2];
	float fRec58[2];
	float fVec37[16384];
	float fVec38[2];
	float fRec57[2];
	float fRec36[2];
	float fRec68[2];
	float fVec39[16384];
	float fVec40[2];
	float fRec67[2];
	float fRec65[2];
	float fRec70[2];
	float fVec41[16384];
	float fVec42[2];
	float fRec69[2];
	float fRec66[2];
	float fVec43[16384];
	float fRec71[2];
	float fVec44[2];
	float fRec64[2];
	float fRec62[2];
	float fRec73[2];
	float fVec45[16384];
	float fVec46[2];
	float fRec72[2];
	float fRec63[2];
	float fVec47[16384];
	float fRec74[2];
	float fVec48[2];
	float fRec61[2];
	float fRec59[2];
	float fRec76[2];
	float fVec49[16384];
	float fVec50[2];
	float fRec75[2];
	float fRec60[2];
	float fVec51[16384];
	float fRec77[2];
	float fVec52[2];
	float fRec4[2];
	float fRec2[2];
	float fRec79[2];
	float fVec53[16384];
	float fVec54[2];
	float fRec78[2];
	float fRec3[2];
	float fVec55[2];
	FAUSTFLOAT fHslider6;
	float fVec56[2];
	float fRec80[2];
	float fRec0[1024];
	float fVec57[2];
	float fRec81[2];
	float fRec1[1024];
	FAUSTFLOAT fHslider7;
 public:
	Ffl_greyhole() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffl_greyholeSIG0* sig0 = newFfl_greyholeSIG0();
		sig0->instanceInitFfl_greyholeSIG0(sample_rate);
		sig0->fillFfl_greyholeSIG0(2048, itbl0Ffl_greyholeSIG0);
		deleteFfl_greyholeSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 3.1415927f / fConst0;
		fConst2 = 0.00056689343f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(0.2f);
		fHslider3 = FAUSTFLOAT(0.25f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(1.2f);
		fHslider6 = FAUSTFLOAT(0.2f);
		fHslider7 = FAUSTFLOAT(0.45f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		IOTA0 = 0;
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec5[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 131072; l6 = l6 + 1) {
			fVec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec7[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec8[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec9[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec10[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec23[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 16384; l13 = l13 + 1) {
			fVec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fVec7[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec22[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec20[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec25[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 131072; l18 = l18 + 1) {
			fVec8[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 16384; l19 = l19 + 1) {
			fVec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fVec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec24[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec21[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 16384; l23 = l23 + 1) {
			fVec11[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec26[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fVec12[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec19[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec17[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec28[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 16384; l29 = l29 + 1) {
			fVec13[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fVec14[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec27[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec18[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 16384; l33 = l33 + 1) {
			fVec15[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec29[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fVec16[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec16[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec14[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec31[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 16384; l39 = l39 + 1) {
			fVec17[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fVec18[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec30[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec15[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 16384; l43 = l43 + 1) {
			fVec19[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec32[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fVec20[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec13[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec11[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec34[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 16384; l49 = l49 + 1) {
			fVec21[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fVec22[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec33[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec12[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec47[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 16384; l54 = l54 + 1) {
			fVec23[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fVec24[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec46[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec44[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec49[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 16384; l59 = l59 + 1) {
			fVec25[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fVec26[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec48[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec45[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 16384; l63 = l63 + 1) {
			fVec27[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec50[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fVec28[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec43[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec41[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec52[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 16384; l69 = l69 + 1) {
			fVec29[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fVec30[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec51[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec42[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 16384; l73 = l73 + 1) {
			fVec31[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec53[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fVec32[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec40[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec38[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec55[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 16384; l79 = l79 + 1) {
			fVec33[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fVec34[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec54[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec39[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 16384; l83 = l83 + 1) {
			fVec35[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec56[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fVec36[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec37[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec35[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec58[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 16384; l89 = l89 + 1) {
			fVec37[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fVec38[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec57[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec36[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec68[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 16384; l94 = l94 + 1) {
			fVec39[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fVec40[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			fRec67[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			fRec65[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			fRec70[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 16384; l99 = l99 + 1) {
			fVec41[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = l100 + 1) {
			fVec42[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = l101 + 1) {
			fRec69[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = l102 + 1) {
			fRec66[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 16384; l103 = l103 + 1) {
			fVec43[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			fRec71[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = l105 + 1) {
			fVec44[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = l106 + 1) {
			fRec64[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec62[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = l108 + 1) {
			fRec73[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 16384; l109 = l109 + 1) {
			fVec45[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 2; l110 = l110 + 1) {
			fVec46[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = l111 + 1) {
			fRec72[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			fRec63[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 16384; l113 = l113 + 1) {
			fVec47[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 2; l114 = l114 + 1) {
			fRec74[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 2; l115 = l115 + 1) {
			fVec48[l115] = 0.0f;
		}
		for (int l116 = 0; l116 < 2; l116 = l116 + 1) {
			fRec61[l116] = 0.0f;
		}
		for (int l117 = 0; l117 < 2; l117 = l117 + 1) {
			fRec59[l117] = 0.0f;
		}
		for (int l118 = 0; l118 < 2; l118 = l118 + 1) {
			fRec76[l118] = 0.0f;
		}
		for (int l119 = 0; l119 < 16384; l119 = l119 + 1) {
			fVec49[l119] = 0.0f;
		}
		for (int l120 = 0; l120 < 2; l120 = l120 + 1) {
			fVec50[l120] = 0.0f;
		}
		for (int l121 = 0; l121 < 2; l121 = l121 + 1) {
			fRec75[l121] = 0.0f;
		}
		for (int l122 = 0; l122 < 2; l122 = l122 + 1) {
			fRec60[l122] = 0.0f;
		}
		for (int l123 = 0; l123 < 16384; l123 = l123 + 1) {
			fVec51[l123] = 0.0f;
		}
		for (int l124 = 0; l124 < 2; l124 = l124 + 1) {
			fRec77[l124] = 0.0f;
		}
		for (int l125 = 0; l125 < 2; l125 = l125 + 1) {
			fVec52[l125] = 0.0f;
		}
		for (int l126 = 0; l126 < 2; l126 = l126 + 1) {
			fRec4[l126] = 0.0f;
		}
		for (int l127 = 0; l127 < 2; l127 = l127 + 1) {
			fRec2[l127] = 0.0f;
		}
		for (int l128 = 0; l128 < 2; l128 = l128 + 1) {
			fRec79[l128] = 0.0f;
		}
		for (int l129 = 0; l129 < 16384; l129 = l129 + 1) {
			fVec53[l129] = 0.0f;
		}
		for (int l130 = 0; l130 < 2; l130 = l130 + 1) {
			fVec54[l130] = 0.0f;
		}
		for (int l131 = 0; l131 < 2; l131 = l131 + 1) {
			fRec78[l131] = 0.0f;
		}
		for (int l132 = 0; l132 < 2; l132 = l132 + 1) {
			fRec3[l132] = 0.0f;
		}
		for (int l133 = 0; l133 < 2; l133 = l133 + 1) {
			fVec55[l133] = 0.0f;
		}
		for (int l134 = 0; l134 < 2; l134 = l134 + 1) {
			fVec56[l134] = 0.0f;
		}
		for (int l135 = 0; l135 < 2; l135 = l135 + 1) {
			fRec80[l135] = 0.0f;
		}
		for (int l136 = 0; l136 < 1024; l136 = l136 + 1) {
			fRec0[l136] = 0.0f;
		}
		for (int l137 = 0; l137 < 2; l137 = l137 + 1) {
			fVec57[l137] = 0.0f;
		}
		for (int l138 = 0; l138 < 2; l138 = l138 + 1) {
			fRec81[l138] = 0.0f;
		}
		for (int l139 = 0; l139 < 1024; l139 = l139 + 1) {
			fRec1[l139] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_greyhole* clone() {
		return new Ffl_greyhole();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider7, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider7, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Delay", &fHslider3, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.00118f));
		ui_interface->declare(&fHslider6, "3", "");
		ui_interface->addHorizontalSlider("Damping", &fHslider6, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider5, "4", "");
		ui_interface->addHorizontalSlider("Size", &fHslider5, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.5f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0025f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Diffusion", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0009f));
		ui_interface->declare(&fHslider4, "6", "");
		ui_interface->addHorizontalSlider("Feedback", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider2, "7", "");
		ui_interface->addHorizontalSlider("Swirl", &fHslider2, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "8", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Swirl speed", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0049f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = float(fHslider2);
		float fSlow3 = std::floor(std::min<float>(65533.0f, fConst0 * float(fHslider3)));
		float fSlow4 = float(fHslider4);
		float fSlow5 = float(fHslider5);
		int iSlow6 = itbl0Ffl_greyholeSIG0[int(49.0f * fSlow5)];
		float fSlow7 = 0.0001f * float(iSlow6);
		int iSlow8 = itbl0Ffl_greyholeSIG0[int(59.0f * fSlow5)];
		float fSlow9 = 0.0001f * float(iSlow8);
		int iSlow10 = itbl0Ffl_greyholeSIG0[int(36.0f * fSlow5)];
		float fSlow11 = 0.0001f * float(iSlow10);
		int iSlow12 = itbl0Ffl_greyholeSIG0[int(46.0f * fSlow5)];
		float fSlow13 = 0.0001f * float(iSlow12);
		int iSlow14 = itbl0Ffl_greyholeSIG0[int(23.0f * fSlow5)];
		float fSlow15 = 0.0001f * float(iSlow14);
		int iSlow16 = itbl0Ffl_greyholeSIG0[int(33.0f * fSlow5)];
		float fSlow17 = 0.0001f * float(iSlow16);
		int iSlow18 = itbl0Ffl_greyholeSIG0[int(1e+01f * fSlow5)];
		float fSlow19 = 0.0001f * float(iSlow18);
		int iSlow20 = itbl0Ffl_greyholeSIG0[int(2e+01f * fSlow5)];
		float fSlow21 = 0.0001f * float(iSlow20);
		int iSlow22 = itbl0Ffl_greyholeSIG0[int(68.0f * fSlow5)];
		float fSlow23 = 0.0001f * float(iSlow22);
		int iSlow24 = itbl0Ffl_greyholeSIG0[int(78.0f * fSlow5)];
		float fSlow25 = 0.0001f * float(iSlow24);
		int iSlow26 = itbl0Ffl_greyholeSIG0[int(55.0f * fSlow5)];
		float fSlow27 = 0.0001f * float(iSlow26);
		int iSlow28 = itbl0Ffl_greyholeSIG0[int(65.0f * fSlow5)];
		float fSlow29 = 0.0001f * float(iSlow28);
		int iSlow30 = itbl0Ffl_greyholeSIG0[int(42.0f * fSlow5)];
		float fSlow31 = 0.0001f * float(iSlow30);
		int iSlow32 = itbl0Ffl_greyholeSIG0[int(52.0f * fSlow5)];
		float fSlow33 = 0.0001f * float(iSlow32);
		int iSlow34 = itbl0Ffl_greyholeSIG0[int(29.0f * fSlow5)];
		float fSlow35 = 0.0001f * float(iSlow34);
		int iSlow36 = itbl0Ffl_greyholeSIG0[int(39.0f * fSlow5)];
		float fSlow37 = 0.0001f * float(iSlow36);
		int iSlow38 = itbl0Ffl_greyholeSIG0[int(87.0f * fSlow5)];
		float fSlow39 = 0.0001f * float(iSlow38);
		int iSlow40 = itbl0Ffl_greyholeSIG0[int(97.0f * fSlow5)];
		float fSlow41 = 0.0001f * float(iSlow40);
		int iSlow42 = itbl0Ffl_greyholeSIG0[int(74.0f * fSlow5)];
		float fSlow43 = 0.0001f * float(iSlow42);
		int iSlow44 = itbl0Ffl_greyholeSIG0[int(84.0f * fSlow5)];
		float fSlow45 = 0.0001f * float(iSlow44);
		int iSlow46 = itbl0Ffl_greyholeSIG0[int(61.0f * fSlow5)];
		float fSlow47 = 0.0001f * float(iSlow46);
		int iSlow48 = itbl0Ffl_greyholeSIG0[int(71.0f * fSlow5)];
		float fSlow49 = 0.0001f * float(iSlow48);
		int iSlow50 = itbl0Ffl_greyholeSIG0[int(48.0f * fSlow5)];
		float fSlow51 = 0.0001f * float(iSlow50);
		int iSlow52 = itbl0Ffl_greyholeSIG0[int(58.0f * fSlow5)];
		float fSlow53 = 0.0001f * float(iSlow52);
		float fSlow54 = float(fHslider6);
		float fSlow55 = float(fHslider7);
		float fSlow56 = 1.0f - fSlow55;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iVec1[0] = 1;
			float fTemp0 = fSlow0 + fVec0[1];
			float fTemp1 = 0.5f * fTemp0;
			float fTemp2 = std::cos(fTemp1);
			float fTemp3 = std::sin(fTemp1);
			fVec2[0] = fSlow1;
			float fTemp4 = fConst1 * (fSlow1 + fVec2[1]);
			float fTemp5 = std::cos(fTemp4);
			float fTemp6 = std::sin(fTemp4);
			fRec5[0] = fRec6[1] * fTemp6 + fRec5[1] * fTemp5;
			int iTemp7 = 1 - iVec1[1];
			fRec6[0] = float(iTemp7) + fRec6[1] * fTemp5 - fTemp6 * fRec5[1];
			fVec3[0] = fSlow2;
			float fTemp8 = fSlow2 + fVec3[1];
			float fTemp9 = fConst2 * fTemp8 * (fRec5[0] + 1.0f);
			float fTemp10 = fTemp9 + 8.500005f;
			int iTemp11 = int(std::min<float>(516.0f, std::max<float>(-4.0f, fTemp10)));
			float fTemp12 = std::floor(fTemp10);
			float fTemp13 = fTemp9 + (7.0f - fTemp12);
			float fTemp14 = fTemp9 + (8.0f - fTemp12);
			float fTemp15 = fTemp9 + (9.0f - fTemp12);
			float fTemp16 = fTemp9 + (1e+01f - fTemp12);
			float fTemp17 = fTemp16 * fTemp15;
			float fTemp18 = fTemp17 * fTemp14;
			float fTemp19 = (fTemp9 + (6.0f - fTemp12)) * (fTemp13 * (fTemp14 * (0.041666668f * fRec1[(IOTA0 - (std::min<int>(516, std::max<int>(0, iTemp11)) + 1)) & 1023] * fTemp15 - 0.16666667f * fTemp16 * fRec1[(IOTA0 - (std::min<int>(516, std::max<int>(0, iTemp11 + 1)) + 1)) & 1023]) + 0.25f * fTemp17 * fRec1[(IOTA0 - (std::min<int>(516, std::max<int>(0, iTemp11 + 2)) + 1)) & 1023]) - 0.16666667f * fTemp18 * fRec1[(IOTA0 - (std::min<int>(516, std::max<int>(0, iTemp11 + 3)) + 1)) & 1023]) + 0.041666668f * fTemp18 * fTemp13 * fRec1[(IOTA0 - (std::min<int>(516, std::max<int>(0, iTemp11 + 4)) + 1)) & 1023];
			fVec4[IOTA0 & 131071] = fTemp19;
			float fTemp20 = ((fRec7[1] != 0.0f) ? (((fRec8[1] > 0.0f) & (fRec8[1] < 1.0f)) ? fRec7[1] : 0.0f) : (((fRec8[1] == 0.0f) & (fSlow3 != fRec9[1])) ? 4.5351473e-05f : (((fRec8[1] == 1.0f) & (fSlow3 != fRec10[1])) ? -4.5351473e-05f : 0.0f)));
			fRec7[0] = fTemp20;
			fRec8[0] = std::max<float>(0.0f, std::min<float>(1.0f, fRec8[1] + fTemp20));
			fRec9[0] = (((fRec8[1] >= 1.0f) & (fRec10[1] != fSlow3)) ? fSlow3 : fRec9[1]);
			fRec10[0] = (((fRec8[1] <= 0.0f) & (fRec9[1] != fSlow3)) ? fSlow3 : fRec10[1]);
			int iTemp21 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fRec9[0])));
			float fTemp22 = fVec4[(IOTA0 - iTemp21) & 131071];
			int iTemp23 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fRec10[0])));
			fVec5[0] = fSlow4;
			float fTemp24 = fSlow4 + fVec5[1];
			float fTemp25 = float(input1[i0]);
			float fTemp26 = fTemp25 + 0.5f * fTemp24 * (fTemp22 + fRec8[0] * (fVec4[(IOTA0 - iTemp23) & 131071] - fTemp22));
			float fTemp27 = fTemp2 * fTemp26 - fTemp3 * fRec12[1];
			float fTemp28 = fTemp2 * fTemp27 - fTemp3 * fRec15[1];
			float fTemp29 = fTemp2 * fTemp28 - fTemp3 * fRec18[1];
			fRec23[0] = 0.9999f * (fRec23[1] + float(iTemp7 * iSlow6)) + fSlow7;
			float fTemp30 = fRec23[0] + -1.49999f;
			float fTemp31 = std::floor(fTemp30);
			fVec6[IOTA0 & 16383] = fTemp3 * fRec21[1] - fTemp2 * fTemp29;
			float fTemp32 = fVec6[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp30)))))) & 16383];
			fVec7[0] = fTemp32;
			fRec22[0] = fVec7[1] - (fTemp31 + (2.0f - fRec23[0])) * (fRec22[1] - fTemp32) / (fRec23[0] - fTemp31);
			fRec20[0] = fRec22[0];
			fRec25[0] = 0.9999f * (fRec25[1] + float(iTemp7 * iSlow8)) + fSlow9;
			float fTemp33 = fRec25[0] + -1.49999f;
			float fTemp34 = std::floor(fTemp33);
			float fTemp35 = fConst2 * fTemp8 * (fRec6[0] + 1.0f);
			float fTemp36 = fTemp35 + 8.500005f;
			int iTemp37 = int(std::min<float>(516.0f, std::max<float>(-4.0f, fTemp36)));
			float fTemp38 = std::floor(fTemp36);
			float fTemp39 = fTemp35 + (7.0f - fTemp38);
			float fTemp40 = fTemp35 + (8.0f - fTemp38);
			float fTemp41 = fTemp35 + (9.0f - fTemp38);
			float fTemp42 = fTemp35 + (1e+01f - fTemp38);
			float fTemp43 = fTemp42 * fTemp41;
			float fTemp44 = fTemp43 * fTemp40;
			float fTemp45 = (fTemp35 + (6.0f - fTemp38)) * (fTemp39 * (fTemp40 * (0.041666668f * fRec0[(IOTA0 - (std::min<int>(516, std::max<int>(0, iTemp37)) + 1)) & 1023] * fTemp41 - 0.16666667f * fTemp42 * fRec0[(IOTA0 - (std::min<int>(516, std::max<int>(0, iTemp37 + 1)) + 1)) & 1023]) + 0.25f * fTemp43 * fRec0[(IOTA0 - (std::min<int>(516, std::max<int>(0, iTemp37 + 2)) + 1)) & 1023]) - 0.16666667f * fTemp44 * fRec0[(IOTA0 - (std::min<int>(516, std::max<int>(0, iTemp37 + 3)) + 1)) & 1023]) + 0.041666668f * fTemp44 * fTemp39 * fRec0[(IOTA0 - (std::min<int>(516, std::max<int>(0, iTemp37 + 4)) + 1)) & 1023];
			fVec8[IOTA0 & 131071] = fTemp45;
			float fTemp46 = fVec8[(IOTA0 - iTemp21) & 131071];
			float fTemp47 = float(input0[i0]);
			float fTemp48 = fTemp47 + 0.5f * (fTemp46 + fRec8[0] * (fVec8[(IOTA0 - iTemp23) & 131071] - fTemp46)) * fTemp24;
			float fTemp49 = fTemp48 * fTemp2 - fTemp3 * fRec11[1];
			float fTemp50 = fTemp2 * fTemp49 - fTemp3 * fRec14[1];
			float fTemp51 = fTemp2 * fTemp50 - fTemp3 * fRec17[1];
			fVec9[IOTA0 & 16383] = fTemp2 * fTemp51 - fTemp3 * fRec20[1];
			float fTemp52 = fVec9[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp33)))))) & 16383];
			fVec10[0] = fTemp52;
			fRec24[0] = fVec10[1] - (fTemp34 + (2.0f - fRec25[0])) * (fRec24[1] - fTemp52) / (fRec25[0] - fTemp34);
			fRec21[0] = fRec24[0];
			fVec11[IOTA0 & 16383] = fTemp2 * fRec21[1] + fTemp3 * fTemp29;
			fRec26[0] = 0.9999f * (fRec26[1] + float(iTemp7 * iSlow10)) + fSlow11;
			float fTemp53 = fRec26[0] + -1.49999f;
			float fTemp54 = fVec11[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp53)))))) & 16383];
			fVec12[0] = fTemp54;
			float fTemp55 = std::floor(fTemp53);
			float fTemp56 = fRec26[0] - fTemp55;
			float fTemp57 = fTemp55 + (2.0f - fRec26[0]);
			fRec19[0] = -(fRec19[1] * fTemp57 / fTemp56 + fTemp57 * fTemp54 / fTemp56 + fVec12[1]);
			fRec17[0] = fRec19[0];
			fRec28[0] = 0.9999f * (fRec28[1] + float(iTemp7 * iSlow12)) + fSlow13;
			float fTemp58 = fRec28[0] + -1.49999f;
			float fTemp59 = std::floor(fTemp58);
			fVec13[IOTA0 & 16383] = fRec20[1] * fTemp2 + fTemp3 * fTemp51;
			float fTemp60 = fVec13[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp58)))))) & 16383];
			fVec14[0] = fTemp60;
			fRec27[0] = fVec14[1] - (fTemp59 + (2.0f - fRec28[0])) * (fRec27[1] - fTemp60) / (fRec28[0] - fTemp59);
			fRec18[0] = fRec27[0];
			fVec15[IOTA0 & 16383] = fTemp2 * fRec18[1] + fTemp3 * fTemp28;
			fRec29[0] = 0.9999f * (fRec29[1] + float(iTemp7 * iSlow14)) + fSlow15;
			float fTemp61 = fRec29[0] + -1.49999f;
			float fTemp62 = fVec15[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp61)))))) & 16383];
			fVec16[0] = fTemp62;
			float fTemp63 = std::floor(fTemp61);
			float fTemp64 = fRec29[0] - fTemp63;
			float fTemp65 = fTemp63 + (2.0f - fRec29[0]);
			fRec16[0] = -(fRec16[1] * fTemp65 / fTemp64 + fTemp65 * fTemp62 / fTemp64 + fVec16[1]);
			fRec14[0] = fRec16[0];
			fRec31[0] = 0.9999f * (fRec31[1] + float(iTemp7 * iSlow16)) + fSlow17;
			float fTemp66 = fRec31[0] + -1.49999f;
			float fTemp67 = std::floor(fTemp66);
			fVec17[IOTA0 & 16383] = fRec17[1] * fTemp2 + fTemp3 * fTemp50;
			float fTemp68 = fVec17[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp66)))))) & 16383];
			fVec18[0] = fTemp68;
			fRec30[0] = fVec18[1] - (fTemp67 + (2.0f - fRec31[0])) * (fRec30[1] - fTemp68) / (fRec31[0] - fTemp67);
			fRec15[0] = fRec30[0];
			fVec19[IOTA0 & 16383] = fTemp2 * fRec15[1] + fTemp3 * fTemp27;
			fRec32[0] = 0.9999f * (fRec32[1] + float(iTemp7 * iSlow18)) + fSlow19;
			float fTemp69 = fRec32[0] + -1.49999f;
			float fTemp70 = fVec19[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp69)))))) & 16383];
			fVec20[0] = fTemp70;
			float fTemp71 = std::floor(fTemp69);
			float fTemp72 = fRec32[0] - fTemp71;
			float fTemp73 = fTemp71 + (2.0f - fRec32[0]);
			fRec13[0] = -(fRec13[1] * fTemp73 / fTemp72 + fTemp73 * fTemp70 / fTemp72 + fVec20[1]);
			fRec11[0] = fRec13[0];
			fRec34[0] = 0.9999f * (fRec34[1] + float(iTemp7 * iSlow20)) + fSlow21;
			float fTemp74 = fRec34[0] + -1.49999f;
			float fTemp75 = std::floor(fTemp74);
			fVec21[IOTA0 & 16383] = fRec14[1] * fTemp2 + fTemp3 * fTemp49;
			float fTemp76 = fVec21[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp74)))))) & 16383];
			fVec22[0] = fTemp76;
			fRec33[0] = fVec22[1] - (fTemp75 + (2.0f - fRec34[0])) * (fRec33[1] - fTemp76) / (fRec34[0] - fTemp75);
			fRec12[0] = fRec33[0];
			float fTemp77 = fTemp2 * fRec12[1] + fTemp3 * fTemp26;
			float fTemp78 = -0.5f * fTemp0;
			float fTemp79 = std::sin(fTemp78);
			float fTemp80 = std::cos(fTemp78);
			float fTemp81 = fTemp80 * fTemp77 - fTemp79 * fRec36[1];
			float fTemp82 = fTemp80 * fTemp81 - fTemp79 * fRec39[1];
			float fTemp83 = fTemp80 * fTemp82 - fTemp79 * fRec42[1];
			fRec47[0] = 0.9999f * (fRec47[1] + float(iTemp7 * iSlow22)) + fSlow23;
			float fTemp84 = fRec47[0] + -1.49999f;
			float fTemp85 = std::floor(fTemp84);
			fVec23[IOTA0 & 16383] = fTemp79 * fRec45[1] - fTemp80 * fTemp83;
			float fTemp86 = fVec23[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp84)))))) & 16383];
			fVec24[0] = fTemp86;
			fRec46[0] = fVec24[1] - (fTemp85 + (2.0f - fRec47[0])) * (fRec46[1] - fTemp86) / (fRec47[0] - fTemp85);
			fRec44[0] = fRec46[0];
			fRec49[0] = 0.9999f * (fRec49[1] + float(iTemp7 * iSlow24)) + fSlow25;
			float fTemp87 = fRec49[0] + -1.49999f;
			float fTemp88 = std::floor(fTemp87);
			float fTemp89 = fRec11[1] * fTemp2 + fTemp3 * fTemp48;
			float fTemp90 = fTemp89 * fTemp80 - fTemp79 * fRec35[1];
			float fTemp91 = fTemp80 * fTemp90 - fTemp79 * fRec38[1];
			float fTemp92 = fTemp80 * fTemp91 - fTemp79 * fRec41[1];
			fVec25[IOTA0 & 16383] = fTemp80 * fTemp92 - fRec44[1] * fTemp79;
			float fTemp93 = fVec25[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp87)))))) & 16383];
			fVec26[0] = fTemp93;
			fRec48[0] = fVec26[1] - (fTemp88 + (2.0f - fRec49[0])) * (fRec48[1] - fTemp93) / (fRec49[0] - fTemp88);
			fRec45[0] = fRec48[0];
			fVec27[IOTA0 & 16383] = fTemp80 * fRec45[1] + fTemp79 * fTemp83;
			fRec50[0] = 0.9999f * (fRec50[1] + float(iTemp7 * iSlow26)) + fSlow27;
			float fTemp94 = fRec50[0] + -1.49999f;
			float fTemp95 = fVec27[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp94)))))) & 16383];
			fVec28[0] = fTemp95;
			float fTemp96 = std::floor(fTemp94);
			float fTemp97 = fRec50[0] - fTemp96;
			float fTemp98 = fTemp96 + (2.0f - fRec50[0]);
			fRec43[0] = -(fRec43[1] * fTemp98 / fTemp97 + fTemp98 * fTemp95 / fTemp97 + fVec28[1]);
			fRec41[0] = fRec43[0];
			fRec52[0] = 0.9999f * (fRec52[1] + float(iTemp7 * iSlow28)) + fSlow29;
			float fTemp99 = fRec52[0] + -1.49999f;
			float fTemp100 = std::floor(fTemp99);
			fVec29[IOTA0 & 16383] = fRec44[1] * fTemp80 + fTemp79 * fTemp92;
			float fTemp101 = fVec29[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp99)))))) & 16383];
			fVec30[0] = fTemp101;
			fRec51[0] = fVec30[1] - (fTemp100 + (2.0f - fRec52[0])) * (fRec51[1] - fTemp101) / (fRec52[0] - fTemp100);
			fRec42[0] = fRec51[0];
			fVec31[IOTA0 & 16383] = fTemp80 * fRec42[1] + fTemp79 * fTemp82;
			fRec53[0] = 0.9999f * (fRec53[1] + float(iTemp7 * iSlow30)) + fSlow31;
			float fTemp102 = fRec53[0] + -1.49999f;
			float fTemp103 = fVec31[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp102)))))) & 16383];
			fVec32[0] = fTemp103;
			float fTemp104 = std::floor(fTemp102);
			float fTemp105 = fRec53[0] - fTemp104;
			float fTemp106 = fTemp104 + (2.0f - fRec53[0]);
			fRec40[0] = -(fRec40[1] * fTemp106 / fTemp105 + fTemp106 * fTemp103 / fTemp105 + fVec32[1]);
			fRec38[0] = fRec40[0];
			fRec55[0] = 0.9999f * (fRec55[1] + float(iTemp7 * iSlow32)) + fSlow33;
			float fTemp107 = fRec55[0] + -1.49999f;
			float fTemp108 = std::floor(fTemp107);
			fVec33[IOTA0 & 16383] = fRec41[1] * fTemp80 + fTemp79 * fTemp91;
			float fTemp109 = fVec33[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp107)))))) & 16383];
			fVec34[0] = fTemp109;
			fRec54[0] = fVec34[1] - (fTemp108 + (2.0f - fRec55[0])) * (fRec54[1] - fTemp109) / (fRec55[0] - fTemp108);
			fRec39[0] = fRec54[0];
			fVec35[IOTA0 & 16383] = fTemp80 * fRec39[1] + fTemp79 * fTemp81;
			fRec56[0] = 0.9999f * (fRec56[1] + float(iTemp7 * iSlow34)) + fSlow35;
			float fTemp110 = fRec56[0] + -1.49999f;
			float fTemp111 = fVec35[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp110)))))) & 16383];
			fVec36[0] = fTemp111;
			float fTemp112 = std::floor(fTemp110);
			float fTemp113 = fRec56[0] - fTemp112;
			float fTemp114 = fTemp112 + (2.0f - fRec56[0]);
			fRec37[0] = -(fRec37[1] * fTemp114 / fTemp113 + fTemp114 * fTemp111 / fTemp113 + fVec36[1]);
			fRec35[0] = fRec37[0];
			fRec58[0] = 0.9999f * (fRec58[1] + float(iTemp7 * iSlow36)) + fSlow37;
			float fTemp115 = fRec58[0] + -1.49999f;
			float fTemp116 = std::floor(fTemp115);
			fVec37[IOTA0 & 16383] = fRec38[1] * fTemp80 + fTemp79 * fTemp90;
			float fTemp117 = fVec37[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp115)))))) & 16383];
			fVec38[0] = fTemp117;
			fRec57[0] = fVec38[1] - (fTemp116 + (2.0f - fRec58[0])) * (fRec57[1] - fTemp117) / (fRec58[0] - fTemp116);
			fRec36[0] = fRec57[0];
			float fTemp118 = fTemp80 * fRec36[1] + fTemp79 * fTemp77;
			float fTemp119 = fTemp2 * fTemp118 - fTemp3 * fRec3[1];
			float fTemp120 = fTemp2 * fTemp119 - fTemp3 * fRec60[1];
			float fTemp121 = fTemp2 * fTemp120 - fTemp3 * fRec63[1];
			fRec68[0] = 0.9999f * (fRec68[1] + float(iTemp7 * iSlow38)) + fSlow39;
			float fTemp122 = fRec68[0] + -1.49999f;
			float fTemp123 = std::floor(fTemp122);
			fVec39[IOTA0 & 16383] = fTemp3 * fRec66[1] - fTemp2 * fTemp121;
			float fTemp124 = fVec39[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp122)))))) & 16383];
			fVec40[0] = fTemp124;
			fRec67[0] = fVec40[1] - (fTemp123 + (2.0f - fRec68[0])) * (fRec67[1] - fTemp124) / (fRec68[0] - fTemp123);
			fRec65[0] = fRec67[0];
			fRec70[0] = 0.9999f * (fRec70[1] + float(iTemp7 * iSlow40)) + fSlow41;
			float fTemp125 = fRec70[0] + -1.49999f;
			float fTemp126 = std::floor(fTemp125);
			float fTemp127 = fRec35[1] * fTemp80 + fTemp79 * fTemp89;
			float fTemp128 = fTemp2 * fTemp127 - fTemp3 * fRec2[1];
			float fTemp129 = fTemp2 * fTemp128 - fTemp3 * fRec59[1];
			float fTemp130 = fTemp2 * fTemp129 - fTemp3 * fRec62[1];
			fVec41[IOTA0 & 16383] = fTemp2 * fTemp130 - fRec65[1] * fTemp3;
			float fTemp131 = fVec41[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp125)))))) & 16383];
			fVec42[0] = fTemp131;
			fRec69[0] = fVec42[1] - (fTemp126 + (2.0f - fRec70[0])) * (fRec69[1] - fTemp131) / (fRec70[0] - fTemp126);
			fRec66[0] = fRec69[0];
			fVec43[IOTA0 & 16383] = fTemp2 * fRec66[1] + fTemp3 * fTemp121;
			fRec71[0] = 0.9999f * (fRec71[1] + float(iTemp7 * iSlow42)) + fSlow43;
			float fTemp132 = fRec71[0] + -1.49999f;
			float fTemp133 = fVec43[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp132)))))) & 16383];
			fVec44[0] = fTemp133;
			float fTemp134 = std::floor(fTemp132);
			float fTemp135 = fRec71[0] - fTemp134;
			float fTemp136 = fTemp134 + (2.0f - fRec71[0]);
			fRec64[0] = -(fRec64[1] * fTemp136 / fTemp135 + fTemp136 * fTemp133 / fTemp135 + fVec44[1]);
			fRec62[0] = fRec64[0];
			fRec73[0] = 0.9999f * (fRec73[1] + float(iTemp7 * iSlow44)) + fSlow45;
			float fTemp137 = fRec73[0] + -1.49999f;
			float fTemp138 = std::floor(fTemp137);
			fVec45[IOTA0 & 16383] = fRec65[1] * fTemp2 + fTemp3 * fTemp130;
			float fTemp139 = fVec45[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp137)))))) & 16383];
			fVec46[0] = fTemp139;
			fRec72[0] = fVec46[1] - (fTemp138 + (2.0f - fRec73[0])) * (fRec72[1] - fTemp139) / (fRec73[0] - fTemp138);
			fRec63[0] = fRec72[0];
			fVec47[IOTA0 & 16383] = fTemp2 * fRec63[1] + fTemp3 * fTemp120;
			fRec74[0] = 0.9999f * (fRec74[1] + float(iTemp7 * iSlow46)) + fSlow47;
			float fTemp140 = fRec74[0] + -1.49999f;
			float fTemp141 = fVec47[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp140)))))) & 16383];
			fVec48[0] = fTemp141;
			float fTemp142 = std::floor(fTemp140);
			float fTemp143 = fRec74[0] - fTemp142;
			float fTemp144 = fTemp142 + (2.0f - fRec74[0]);
			fRec61[0] = -(fRec61[1] * fTemp144 / fTemp143 + fTemp144 * fTemp141 / fTemp143 + fVec48[1]);
			fRec59[0] = fRec61[0];
			fRec76[0] = 0.9999f * (fRec76[1] + float(iTemp7 * iSlow48)) + fSlow49;
			float fTemp145 = fRec76[0] + -1.49999f;
			float fTemp146 = std::floor(fTemp145);
			fVec49[IOTA0 & 16383] = fRec62[1] * fTemp2 + fTemp3 * fTemp129;
			float fTemp147 = fVec49[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp145)))))) & 16383];
			fVec50[0] = fTemp147;
			fRec75[0] = fVec50[1] - (fTemp146 + (2.0f - fRec76[0])) * (fRec75[1] - fTemp147) / (fRec76[0] - fTemp146);
			fRec60[0] = fRec75[0];
			fVec51[IOTA0 & 16383] = fTemp2 * fRec60[1] + fTemp3 * fTemp119;
			fRec77[0] = 0.9999f * (fRec77[1] + float(iTemp7 * iSlow50)) + fSlow51;
			float fTemp148 = fRec77[0] + -1.49999f;
			float fTemp149 = fVec51[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp148)))))) & 16383];
			fVec52[0] = fTemp149;
			float fTemp150 = std::floor(fTemp148);
			float fTemp151 = fRec77[0] - fTemp150;
			float fTemp152 = fTemp150 + (2.0f - fRec77[0]);
			fRec4[0] = -(fRec4[1] * fTemp152 / fTemp151 + fTemp152 * fTemp149 / fTemp151 + fVec52[1]);
			fRec2[0] = fRec4[0];
			fRec79[0] = 0.9999f * (fRec79[1] + float(iTemp7 * iSlow52)) + fSlow53;
			float fTemp153 = fRec79[0] + -1.49999f;
			float fTemp154 = std::floor(fTemp153);
			fVec53[IOTA0 & 16383] = fRec59[1] * fTemp2 + fTemp3 * fTemp128;
			float fTemp155 = fVec53[(IOTA0 - std::min<int>(8192, std::max<int>(0, int(std::min<float>(8192.0f, std::max<float>(0.0f, fTemp153)))))) & 16383];
			fVec54[0] = fTemp155;
			fRec78[0] = fVec54[1] - (fTemp154 + (2.0f - fRec79[0])) * (fRec78[1] - fTemp155) / (fRec79[0] - fTemp154);
			fRec3[0] = fRec78[0];
			float fTemp156 = fRec2[1] * fTemp2;
			float fTemp157 = fTemp3 * fTemp127;
			float fTemp158 = fTemp156 + fTemp157;
			fVec55[0] = fTemp158;
			fVec56[0] = fSlow54;
			float fTemp159 = fSlow54 + fVec56[1];
			fRec80[0] = 0.5f * fTemp159 * (fRec80[1] + std::min<float>(3.4028235e+38f, fVec55[1] - fTemp158));
			fRec0[IOTA0 & 1023] = fTemp157 + fRec80[0] + fTemp156;
			float fTemp160 = fTemp2 * fRec3[1];
			float fTemp161 = fTemp3 * fTemp118;
			float fTemp162 = fTemp160 + fTemp161;
			fVec57[0] = fTemp162;
			fRec81[0] = 0.5f * fTemp159 * (fRec81[1] + std::min<float>(3.4028235e+38f, fVec57[1] - fTemp162));
			fRec1[IOTA0 & 1023] = fTemp161 + fRec81[0] + fTemp160;
			output0[i0] = FAUSTFLOAT(fSlow56 * fTemp47 + fSlow55 * fRec0[IOTA0 & 1023]);
			output1[i0] = FAUSTFLOAT(fSlow56 * fTemp25 + fSlow55 * fRec1[IOTA0 & 1023]);
			fVec0[1] = fVec0[0];
			iVec1[1] = iVec1[0];
			IOTA0 = IOTA0 + 1;
			fVec2[1] = fVec2[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fVec3[1] = fVec3[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fVec5[1] = fVec5[0];
			fRec23[1] = fRec23[0];
			fVec7[1] = fVec7[0];
			fRec22[1] = fRec22[0];
			fRec20[1] = fRec20[0];
			fRec25[1] = fRec25[0];
			fVec10[1] = fVec10[0];
			fRec24[1] = fRec24[0];
			fRec21[1] = fRec21[0];
			fRec26[1] = fRec26[0];
			fVec12[1] = fVec12[0];
			fRec19[1] = fRec19[0];
			fRec17[1] = fRec17[0];
			fRec28[1] = fRec28[0];
			fVec14[1] = fVec14[0];
			fRec27[1] = fRec27[0];
			fRec18[1] = fRec18[0];
			fRec29[1] = fRec29[0];
			fVec16[1] = fVec16[0];
			fRec16[1] = fRec16[0];
			fRec14[1] = fRec14[0];
			fRec31[1] = fRec31[0];
			fVec18[1] = fVec18[0];
			fRec30[1] = fRec30[0];
			fRec15[1] = fRec15[0];
			fRec32[1] = fRec32[0];
			fVec20[1] = fVec20[0];
			fRec13[1] = fRec13[0];
			fRec11[1] = fRec11[0];
			fRec34[1] = fRec34[0];
			fVec22[1] = fVec22[0];
			fRec33[1] = fRec33[0];
			fRec12[1] = fRec12[0];
			fRec47[1] = fRec47[0];
			fVec24[1] = fVec24[0];
			fRec46[1] = fRec46[0];
			fRec44[1] = fRec44[0];
			fRec49[1] = fRec49[0];
			fVec26[1] = fVec26[0];
			fRec48[1] = fRec48[0];
			fRec45[1] = fRec45[0];
			fRec50[1] = fRec50[0];
			fVec28[1] = fVec28[0];
			fRec43[1] = fRec43[0];
			fRec41[1] = fRec41[0];
			fRec52[1] = fRec52[0];
			fVec30[1] = fVec30[0];
			fRec51[1] = fRec51[0];
			fRec42[1] = fRec42[0];
			fRec53[1] = fRec53[0];
			fVec32[1] = fVec32[0];
			fRec40[1] = fRec40[0];
			fRec38[1] = fRec38[0];
			fRec55[1] = fRec55[0];
			fVec34[1] = fVec34[0];
			fRec54[1] = fRec54[0];
			fRec39[1] = fRec39[0];
			fRec56[1] = fRec56[0];
			fVec36[1] = fVec36[0];
			fRec37[1] = fRec37[0];
			fRec35[1] = fRec35[0];
			fRec58[1] = fRec58[0];
			fVec38[1] = fVec38[0];
			fRec57[1] = fRec57[0];
			fRec36[1] = fRec36[0];
			fRec68[1] = fRec68[0];
			fVec40[1] = fVec40[0];
			fRec67[1] = fRec67[0];
			fRec65[1] = fRec65[0];
			fRec70[1] = fRec70[0];
			fVec42[1] = fVec42[0];
			fRec69[1] = fRec69[0];
			fRec66[1] = fRec66[0];
			fRec71[1] = fRec71[0];
			fVec44[1] = fVec44[0];
			fRec64[1] = fRec64[0];
			fRec62[1] = fRec62[0];
			fRec73[1] = fRec73[0];
			fVec46[1] = fVec46[0];
			fRec72[1] = fRec72[0];
			fRec63[1] = fRec63[0];
			fRec74[1] = fRec74[0];
			fVec48[1] = fVec48[0];
			fRec61[1] = fRec61[0];
			fRec59[1] = fRec59[0];
			fRec76[1] = fRec76[0];
			fVec50[1] = fVec50[0];
			fRec75[1] = fRec75[0];
			fRec60[1] = fRec60[0];
			fRec77[1] = fRec77[0];
			fVec52[1] = fVec52[0];
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
			fRec79[1] = fRec79[0];
			fVec54[1] = fVec54[0];
			fRec78[1] = fRec78[0];
			fRec3[1] = fRec3[0];
			fVec55[1] = fVec55[0];
			fVec56[1] = fVec56[0];
			fRec80[1] = fRec80[0];
			fVec57[1] = fVec57[0];
			fRec81[1] = fRec81[0];
		}
	}
};
dsp* makeFfl_greyhole()    { return new Ffl_greyhole(); }

class Ffl_kbromSIG0 {
  private:
	int iVec11[2];
	int iRec44[2];
  public:
	int getNumInputsFfl_kbromSIG0() {
		return 0;
	}
	int getNumOutputsFfl_kbromSIG0() {
		return 1;
	}
	void instanceInitFfl_kbromSIG0(int sample_rate) {
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iVec11[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec44[l20] = 0;
		}
	}
	void fillFfl_kbromSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec11[0] = 1;
			iRec44[0] = (iVec11[1] + iRec44[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec44[0]));
			iVec11[1] = iVec11[0];
			iRec44[1] = iRec44[0];
		}
	}
};
static Ffl_kbromSIG0* newFfl_kbromSIG0() { return (Ffl_kbromSIG0*)new Ffl_kbromSIG0(); }
static void deleteFfl_kbromSIG0(Ffl_kbromSIG0* dsp) { delete dsp; }
static float ftbl0Ffl_kbromSIG0[65536];
class Ffl_kbrom : public dsp {
 private:
	int IOTA0;
	float fVec0[32768];
	int fSampleRate;
	int iConst1;
	int iVec1[2];
	float fVec2[2048];
	int iConst2;
	float fRec22[2];
	float fVec3[2048];
	int iConst3;
	float fRec20[2];
	float fVec4[2048];
	int iConst4;
	float fRec18[2];
	float fVec5[4096];
	int iConst5;
	float fRec16[2];
	float fVec6[1024];
	int iConst6;
	float fRec42[2];
	float fVec7[2048];
	int iConst7;
	float fRec40[2];
	float fVec8[2048];
	int iConst8;
	float fRec38[2];
	float fVec9[4096];
	int iConst9;
	float fRec36[2];
	int iConst10;
	FAUSTFLOAT fHslider0;
	float fVec10[8192];
	float fConst11;
	float fConst12;
	float fConst13;
	int iConst17;
	int iConst18;
	int iRec45[2];
	int iRec46[2];
	float fVec12[32768];
	float fRec34[2];
	float fVec13[16384];
	int iConst19;
	float fRec32[2];
	FAUSTFLOAT fHslider1;
	float fRec31[2];
	float fRec30[65536];
	int iConst20;
	float fVec14[16384];
	int iConst21;
	float fRec28[2];
	float fVec15[8192];
	int iConst22;
	float fRec26[2];
	float fRec25[2];
	float fRec24[32768];
	int iConst23;
	float fVec16[16384];
	float fConst24;
	float fConst25;
	float fRec14[2];
	float fVec17[16384];
	int iConst26;
	float fRec12[2];
	float fRec11[2];
	float fRec10[32768];
	int iConst27;
	float fVec18[8192];
	int iConst28;
	float fRec8[2];
	float fVec19[8192];
	int iConst29;
	float fRec6[2];
	float fRec5[2];
	float fRec4[2];
	float fRec0[32768];
	int iConst30;
	float fVec20[16384];
	int iConst31;
	float fVec21[32768];
	int iConst32;
	FAUSTFLOAT fHslider2;
	int iConst33;
	int iConst34;
	int iConst35;
	int iConst36;
 public:
	Ffl_kbrom() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffl_kbromSIG0* sig0 = newFfl_kbromSIG0();
		sig0->instanceInitFfl_kbromSIG0(sample_rate);
		sig0->fillFfl_kbromSIG0(65536, ftbl0Ffl_kbromSIG0);
		deleteFfl_kbromSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		iConst1 = int(std::max<float>(1.1920929e-07f, float(int(0.059295654f * fConst0))));
		iConst2 = int(std::max<float>(1.1920929e-07f, float(int(0.0056762695f * fConst0))) + -1.0f);
		iConst3 = int(std::max<float>(1.1920929e-07f, float(int(0.0077209473f * fConst0))) + -1.0f);
		iConst4 = int(std::max<float>(1.1920929e-07f, float(int(0.009216309f * fConst0))) + -1.0f);
		iConst5 = int(std::max<float>(1.1920929e-07f, float(int(0.015197754f * fConst0))) + -1.0f);
		iConst6 = int(std::max<float>(1.1920929e-07f, float(int(0.004760742f * fConst0))) + -1.0f);
		iConst7 = int(std::max<float>(1.1920929e-07f, float(int(0.00680542f * fConst0))) + -1.0f);
		iConst8 = int(std::max<float>(1.1920929e-07f, float(int(0.010131836f * fConst0))) + -1.0f);
		iConst9 = int(std::max<float>(1.1920929e-07f, float(int(0.016723633f * fConst0))) + -1.0f);
		iConst10 = int(std::max<float>(1.1920929e-07f, float(int(0.1394043f * fConst0))) + -1.0f) + 1;
		fConst11 = std::max<float>(1.1920929e-07f, float(int(0.00061035156f * fConst0)));
		fConst12 = std::max<float>(1.1920929e-07f, float(int(0.03817749f * fConst0)));
		fConst13 = fConst12 + fConst11;
		float fConst14 = 0.5f / fConst0;
		float fConst15 = 1.0737418e+09f * (fConst14 - std::rint(fConst14));
		float fConst16 = std::floor(fConst15);
		iConst17 = int(16777216.0f * (fConst15 - fConst16));
		iConst18 = int(fConst16);
		iConst19 = int(std::max<float>(1.1920929e-07f, float(int(0.05343628f * fConst0))) + -1.0f);
		iConst20 = int(std::max<float>(1.1920929e-07f, float(int(0.17880249f * fConst0))));
		iConst21 = int(std::max<float>(1.1920929e-07f, float(int(0.044036865f * fConst0))) + -1.0f);
		iConst22 = int(std::max<float>(1.1920929e-07f, float(int(0.040985107f * fConst0))) + -1.0f);
		iConst23 = int(std::max<float>(1.1920929e-07f, float(int(0.12649536f * fConst0))));
		fConst24 = std::max<float>(1.1920929e-07f, float(int(0.04827881f * fConst0)));
		fConst25 = fConst11 + fConst24;
		iConst26 = int(std::max<float>(1.1920929e-07f, float(int(0.060455322f * fConst0))) + -1.0f);
		iConst27 = int(std::max<float>(1.1920929e-07f, float(int(0.1060791f * fConst0))));
		iConst28 = int(std::max<float>(1.1920929e-07f, float(int(0.038879395f * fConst0))) + -1.0f);
		iConst29 = int(std::max<float>(1.1920929e-07f, float(int(0.042175293f * fConst0))) + -1.0f);
		iConst30 = int(std::max<float>(1.1920929e-07f, float(int(0.09765625f * fConst0))));
		iConst31 = int(std::max<float>(1.1920929e-07f, float(int(0.08026123f * fConst0))));
		iConst32 = int(std::max<float>(1.1920929e-07f, float(int(0.122558594f * fConst0))));
		iConst33 = int(std::max<float>(1.1920929e-07f, float(int(0.08029175f * fConst0))));
		iConst34 = int(std::max<float>(1.1920929e-07f, float(int(0.035491943f * fConst0))));
		iConst35 = int(std::max<float>(1.1920929e-07f, float(int(0.07385254f * fConst0))));
		iConst36 = int(std::max<float>(1.1920929e-07f, float(int(0.101623535f * fConst0))));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(5e+03f);
		fHslider2 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 32768; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2048; l2 = l2 + 1) {
			fVec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec22[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2048; l4 = l4 + 1) {
			fVec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec20[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2048; l6 = l6 + 1) {
			fVec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec18[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 4096; l8 = l8 + 1) {
			fVec5[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec16[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 1024; l10 = l10 + 1) {
			fVec6[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec42[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2048; l12 = l12 + 1) {
			fVec7[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec40[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2048; l14 = l14 + 1) {
			fVec8[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec38[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 4096; l16 = l16 + 1) {
			fVec9[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec36[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 8192; l18 = l18 + 1) {
			fVec10[l18] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec45[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iRec46[l22] = 0;
		}
		for (int l23 = 0; l23 < 32768; l23 = l23 + 1) {
			fVec12[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec34[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 16384; l25 = l25 + 1) {
			fVec13[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec32[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec31[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 65536; l28 = l28 + 1) {
			fRec30[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 16384; l29 = l29 + 1) {
			fVec14[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec28[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 8192; l31 = l31 + 1) {
			fVec15[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec26[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec25[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 32768; l34 = l34 + 1) {
			fRec24[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 16384; l35 = l35 + 1) {
			fVec16[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec14[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 16384; l37 = l37 + 1) {
			fVec17[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec12[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec11[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 32768; l40 = l40 + 1) {
			fRec10[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 8192; l41 = l41 + 1) {
			fVec18[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec8[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 8192; l43 = l43 + 1) {
			fVec19[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec6[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec5[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec4[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 32768; l47 = l47 + 1) {
			fRec0[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 16384; l48 = l48 + 1) {
			fVec20[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 32768; l49 = l49 + 1) {
			fVec21[l49] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_kbrom* clone() {
		return new Ffl_kbrom();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Decay", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.1f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00085f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Damping", &fHslider1, FAUSTFLOAT(5e+03f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(13.2f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = 1.0f - std::fabs(fSlow1);
		float fSlow3 = float(fHslider2);
		float fSlow4 = 1.0f - fSlow3;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[IOTA0 & 32767] = 1.2f;
			iVec1[0] = 1;
			float fTemp0 = float(input1[i0]);
			float fTemp1 = fTemp0 + 0.5f * fRec22[1];
			fVec2[IOTA0 & 2047] = fTemp1;
			fRec22[0] = fVec2[(IOTA0 - iConst2) & 2047];
			float fRec23 = -(0.5f * fTemp1);
			float fTemp2 = fRec22[1] + fRec23 + 0.5f * fRec20[1];
			fVec3[IOTA0 & 2047] = fTemp2;
			fRec20[0] = fVec3[(IOTA0 - iConst3) & 2047];
			float fRec21 = -(0.5f * fTemp2);
			float fTemp3 = fRec20[1] + fRec21 + 0.5f * fRec18[1];
			fVec4[IOTA0 & 2047] = fTemp3;
			fRec18[0] = fVec4[(IOTA0 - iConst4) & 2047];
			float fRec19 = -(0.5f * fTemp3);
			float fTemp4 = fRec18[1] + fRec19 + 0.5f * fRec16[1];
			fVec5[IOTA0 & 4095] = fTemp4;
			fRec16[0] = fVec5[(IOTA0 - iConst5) & 4095];
			float fRec17 = -(0.5f * fTemp4);
			float fTemp5 = float(input0[i0]);
			float fTemp6 = fTemp5 + 0.5f * fRec42[1];
			fVec6[IOTA0 & 1023] = fTemp6;
			fRec42[0] = fVec6[(IOTA0 - iConst6) & 1023];
			float fRec43 = -(0.5f * fTemp6);
			float fTemp7 = fRec42[1] + fRec43 + 0.5f * fRec40[1];
			fVec7[IOTA0 & 2047] = fTemp7;
			fRec40[0] = fVec7[(IOTA0 - iConst7) & 2047];
			float fRec41 = -(0.5f * fTemp7);
			float fTemp8 = fRec40[1] + fRec41 + 0.5f * fRec38[1];
			fVec8[IOTA0 & 2047] = fTemp8;
			fRec38[0] = fVec8[(IOTA0 - iConst8) & 2047];
			float fRec39 = -(0.5f * fTemp8);
			float fTemp9 = fRec38[1] + fRec39 + 0.5f * fRec36[1];
			fVec9[IOTA0 & 4095] = fTemp9;
			fRec36[0] = fVec9[(IOTA0 - iConst9) & 4095];
			float fRec37 = -(0.5f * fTemp9);
			float fTemp10 = fRec36[1] + fSlow0 * fRec0[(IOTA0 - iConst10) & 32767] + fRec37 + 0.6f * fRec34[1];
			fVec10[IOTA0 & 8191] = fTemp10;
			int iTemp11 = 1 - iVec1[1];
			int iTemp12 = iConst17 + iRec46[1];
			iRec45[0] = ((iTemp11) ? 0 : (iConst18 + iRec45[1] + (iTemp12 >> 24)) & 1073741823);
			iRec46[0] = ((iTemp11) ? 0 : iTemp12 & 16777215);
			float fTemp13 = fConst11 * ftbl0Ffl_kbromSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec45[0] >> 6)), 65535))] + -1.0f;
			float fTemp14 = std::max<float>(0.0f, fConst12 + fTemp13);
			int iTemp15 = int(std::min<float>(fConst13, fTemp14));
			float fTemp16 = std::floor(fTemp14);
			fVec12[IOTA0 & 32767] = 1.0f;
			fRec34[0] = fVec10[(IOTA0 - int(std::min<float>(fConst13, float(std::max<int>(0, iTemp15))))) & 8191] * (fTemp16 + (1.0f - fTemp14)) + (fTemp14 - fTemp16) * fVec10[(IOTA0 - int(std::min<float>(fConst13, float(std::max<int>(0, iTemp15 + 1))))) & 8191];
			float fRec35 = -(0.6f * fTemp10);
			float fTemp17 = fRec34[1] + fRec35 + 0.6f * fRec32[1];
			fVec13[IOTA0 & 16383] = fTemp17;
			fRec32[0] = fVec13[(IOTA0 - iConst19) & 16383];
			float fRec33 = -(0.6f * fTemp17);
			fRec31[0] = fSlow1 * fRec31[1] + fSlow2 * (fRec33 + fRec32[1]);
			fRec30[IOTA0 & 65535] = 0.95f * fRec31[0] - 0.05f * fRec30[(IOTA0 - 1) & 65535];
			float fTemp18 = 0.6f * fRec28[1] + fSlow0 * fRec30[(IOTA0 - iConst20) & 65535];
			fVec14[IOTA0 & 16383] = fTemp18;
			fRec28[0] = fVec14[(IOTA0 - iConst21) & 16383];
			float fRec29 = -(0.6f * fTemp18);
			float fTemp19 = fRec28[1] + fRec29 + 0.6f * fRec26[1];
			fVec15[IOTA0 & 8191] = fTemp19;
			fRec26[0] = fVec15[(IOTA0 - iConst22) & 8191];
			float fRec27 = -(0.6f * fTemp19);
			fRec25[0] = fSlow1 * fRec25[1] + fSlow2 * (fRec27 + fRec26[1]);
			fRec24[IOTA0 & 32767] = 0.95f * fRec25[0] - 0.05f * fRec24[(IOTA0 - 1) & 32767];
			float fTemp20 = fRec16[1] + fSlow0 * fRec24[(IOTA0 - iConst23) & 32767] + fRec17 + 0.6f * fRec14[1];
			fVec16[IOTA0 & 16383] = fTemp20;
			float fTemp21 = std::max<float>(0.0f, fConst24 + fTemp13);
			int iTemp22 = int(std::min<float>(fConst25, fTemp21));
			float fTemp23 = std::floor(fTemp21);
			fRec14[0] = fVec16[(IOTA0 - int(std::min<float>(fConst25, float(std::max<int>(0, iTemp22))))) & 16383] * (fTemp23 + (1.0f - fTemp21)) + (fTemp21 - fTemp23) * fVec16[(IOTA0 - int(std::min<float>(fConst25, float(std::max<int>(0, iTemp22 + 1))))) & 16383];
			float fRec15 = -(0.6f * fTemp20);
			float fTemp24 = fRec14[1] + fRec15 + 0.6f * fRec12[1];
			fVec17[IOTA0 & 16383] = fTemp24;
			fRec12[0] = fVec17[(IOTA0 - iConst26) & 16383];
			float fRec13 = -(0.6f * fTemp24);
			fRec11[0] = fSlow1 * fRec11[1] + fSlow2 * (fRec13 + fRec12[1]);
			fRec10[IOTA0 & 32767] = 0.95f * fRec11[0] - 0.05f * fRec10[(IOTA0 - 1) & 32767];
			float fTemp25 = 0.6f * fRec8[1] + fSlow0 * fRec10[(IOTA0 - iConst27) & 32767];
			fVec18[IOTA0 & 8191] = fTemp25;
			fRec8[0] = fVec18[(IOTA0 - iConst28) & 8191];
			float fRec9 = -(0.6f * fTemp25);
			float fTemp26 = fRec8[1] + fRec9 + 0.6f * fRec6[1];
			fVec19[IOTA0 & 8191] = fTemp26;
			fRec6[0] = fVec19[(IOTA0 - iConst29) & 8191];
			float fRec7 = -(0.6f * fTemp26);
			fRec5[0] = fSlow1 * fRec5[1] + fSlow2 * (fRec7 + fRec6[1]);
			fRec4[0] = 0.95f * fRec5[0] - 0.05f * fRec4[1];
			fRec0[IOTA0 & 32767] = fRec4[0];
			float fRec1 = fRec10[IOTA0 & 32767];
			float fRec2 = fRec24[IOTA0 & 32767];
			float fRec3 = fRec30[IOTA0 & 65535];
			fVec20[IOTA0 & 16383] = 1.5f;
			fVec21[IOTA0 & 32767] = 0.8f;
			float fTemp27 = fRec0[IOTA0 & 32767];
			output0[i0] = FAUSTFLOAT(fSlow4 * fTemp5 + fSlow3 * (fTemp27 * fVec21[(IOTA0 - iConst32) & 32767] + fRec3 * fVec20[(IOTA0 - iConst31) & 16383] + fRec1 * fVec12[(IOTA0 - iConst30) & 32767] + fRec2 * fVec0[(IOTA0 - iConst1) & 32767]));
			output1[i0] = FAUSTFLOAT(fSlow4 * fTemp0 + fSlow3 * (fTemp27 * fVec0[(IOTA0 - iConst36) & 32767] + fRec3 * fVec12[(IOTA0 - iConst35) & 32767] + fRec1 * fVec20[(IOTA0 - iConst34) & 16383] + fRec2 * fVec21[(IOTA0 - iConst33) & 32767]));
			IOTA0 = IOTA0 + 1;
			iVec1[1] = iVec1[0];
			fRec22[1] = fRec22[0];
			fRec20[1] = fRec20[0];
			fRec18[1] = fRec18[0];
			fRec16[1] = fRec16[0];
			fRec42[1] = fRec42[0];
			fRec40[1] = fRec40[0];
			fRec38[1] = fRec38[0];
			fRec36[1] = fRec36[0];
			iRec45[1] = iRec45[0];
			iRec46[1] = iRec46[0];
			fRec34[1] = fRec34[0];
			fRec32[1] = fRec32[0];
			fRec31[1] = fRec31[0];
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec25[1] = fRec25[0];
			fRec14[1] = fRec14[0];
			fRec12[1] = fRec12[0];
			fRec11[1] = fRec11[0];
			fRec8[1] = fRec8[0];
			fRec6[1] = fRec6[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
		}
	}
};
dsp* makeFfl_kbrom()    { return new Ffl_kbrom(); }

static float Ffl_spring_faustpower2_f(float value) {
	return value * value;
}
class Ffl_spring : public dsp {
 private:
	int IOTA0;
	float fVec0[8192];
	int fSampleRate;
	float fConst0;
	int iConst3;
	int iConst4;
	int iConst5;
	int iConst6;
	int iConst7;
	int iConst8;
	int iConst9;
	int iConst10;
	float fVec1[8192];
	int iConst11;
	float fVec2[4096];
	int iConst12;
	float fVec3[8192];
	int iConst13;
	float fVec4[4096];
	int iConst14;
	float fVec5[8192];
	int iConst15;
	float fVec6[4096];
	int iConst16;
	float fVec7[4096];
	int iConst17;
	float fVec8[2048];
	int iConst18;
	float fVec9[8192];
	int iConst19;
	float fVec10[4096];
	int iConst20;
	float fVec11[4096];
	int iConst21;
	float fVec12[4096];
	int iConst22;
	float fVec13[4096];
	int iConst23;
	float fVec14[4096];
	int iConst24;
	float fVec15[4096];
	int iConst25;
	float fVec16[2048];
	int iConst26;
	float fVec17[2048];
	FAUSTFLOAT fHslider0;
	float fVec18[16384];
	float fConst27;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst28;
	float fRec10[2];
	float fRec11[2];
	float fRec2[2];
	float fVec19[4096];
	float fVec20[16384];
	float fRec12[2];
	float fRec13[2];
	float fRec3[2];
	float fVec21[4096];
	int iConst29;
	float fVec22[16384];
	float fRec14[2];
	float fRec15[2];
	float fRec4[2];
	float fVec23[4096];
	int iConst30;
	float fVec24[16384];
	float fRec16[2];
	float fRec17[2];
	float fRec5[2];
	float fVec25[4096];
	int iConst31;
	float fVec26[16384];
	float fRec18[2];
	float fRec19[2];
	float fRec6[2];
	float fVec27[8192];
	int iConst32;
	float fVec28[16384];
	float fRec20[2];
	float fRec21[2];
	float fRec7[2];
	float fVec29[8192];
	int iConst33;
	float fVec30[16384];
	float fRec22[2];
	float fRec23[2];
	float fRec8[2];
	float fVec31[8192];
	int iConst34;
	float fVec32[16384];
	float fRec24[2];
	float fRec25[2];
	float fRec9[2];
	float fConst36;
	float fConst37;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fVec33[8192];
	float fVec34[8192];
	float fVec35[4096];
	float fVec36[8192];
	float fVec37[4096];
	float fVec38[8192];
	float fVec39[4096];
	float fVec40[4096];
	float fVec41[2048];
	float fVec42[8192];
	float fVec43[4096];
	float fVec44[4096];
	float fVec45[4096];
	float fVec46[4096];
	float fVec47[4096];
	float fVec48[4096];
	float fVec49[2048];
	float fVec50[2048];
	float fVec51[16384];
	float fRec36[2];
	float fRec37[2];
	float fRec28[2];
	float fVec52[4096];
	float fVec53[16384];
	float fRec38[2];
	float fRec39[2];
	float fRec29[2];
	float fVec54[4096];
	float fVec55[16384];
	float fRec40[2];
	float fRec41[2];
	float fRec30[2];
	float fVec56[4096];
	float fVec57[16384];
	float fRec42[2];
	float fRec43[2];
	float fRec31[2];
	float fVec58[4096];
	float fVec59[16384];
	float fRec44[2];
	float fRec45[2];
	float fRec32[2];
	float fVec60[8192];
	float fVec61[16384];
	float fRec46[2];
	float fRec47[2];
	float fRec33[2];
	float fVec62[8192];
	float fVec63[16384];
	float fRec48[2];
	float fRec49[2];
	float fRec34[2];
	float fVec64[8192];
	float fVec65[16384];
	float fRec50[2];
	float fRec51[2];
	float fRec35[2];
	float fRec26[2];
 public:
	Ffl_spring() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = std::round(0.035f * fConst0);
		float fConst2 = std::max<float>(0.0f, fConst1);
		iConst3 = int(std::min<float>(std::round(0.02375f * fConst0), fConst2));
		iConst4 = int(std::min<float>(std::round(0.03875f * fConst0), fConst2));
		iConst5 = int(std::min<float>(std::round(0.03125f * fConst0), fConst2));
		iConst6 = int(std::min<float>(std::round(0.04625f * fConst0), fConst2));
		iConst7 = int(std::min<float>(std::round(0.0275f * fConst0), fConst2));
		iConst8 = int(std::min<float>(std::round(0.0425f * fConst0), fConst2));
		iConst9 = int(std::min<float>(fConst1, fConst2));
		iConst10 = int(std::min<float>(std::round(0.05f * fConst0), fConst2));
		iConst11 = int(std::min<float>(std::round(0.027375f * fConst0), fConst2));
		iConst12 = int(std::min<float>(std::round(0.016875f * fConst0), fConst2));
		iConst13 = int(std::min<float>(std::round(0.022125f * fConst0), fConst2));
		iConst14 = int(std::min<float>(std::round(0.011625f * fConst0), fConst2));
		iConst15 = int(std::min<float>(std::round(0.02475f * fConst0), fConst2));
		iConst16 = int(std::min<float>(std::round(0.01425f * fConst0), fConst2));
		iConst17 = int(std::min<float>(std::round(0.0195f * fConst0), fConst2));
		iConst18 = int(std::min<float>(std::round(0.009f * fConst0), fConst2));
		iConst19 = int(std::min<float>(std::round(0.023125f * fConst0), fConst2));
		iConst20 = int(std::min<float>(std::round(0.015625f * fConst0), fConst2));
		iConst21 = int(std::min<float>(std::round(0.019375f * fConst0), fConst2));
		iConst22 = int(std::min<float>(std::round(0.011875f * fConst0), fConst2));
		iConst23 = int(std::min<float>(std::round(0.02125f * fConst0), fConst2));
		iConst24 = int(std::min<float>(std::round(0.01375f * fConst0), fConst2));
		iConst25 = int(std::min<float>(std::round(0.0175f * fConst0), fConst2));
		iConst26 = int(std::min<float>(std::round(0.01f * fConst0), fConst2));
		fConst27 = std::round(0.08f * fConst0);
		fConst28 = 3.1415927f / fConst0;
		iConst29 = int(std::min<float>(std::round(0.01475f * fConst0), fConst2));
		iConst30 = int(std::min<float>(std::round(0.017625f * fConst0), fConst2));
		iConst31 = int(std::min<float>(std::round(0.0205f * fConst0), fConst2));
		iConst32 = int(std::min<float>(std::round(0.023375f * fConst0), fConst2));
		iConst33 = int(std::min<float>(std::round(0.02625f * fConst0), fConst2));
		iConst34 = int(std::min<float>(std::round(0.029125f * fConst0), fConst2));
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(471.2389f / fConst0, 1.5676547f)));
		fConst36 = std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst35 * fConst36;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 8192; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 8192; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 4096; l2 = l2 + 1) {
			fVec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 8192; l3 = l3 + 1) {
			fVec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 4096; l4 = l4 + 1) {
			fVec4[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 8192; l5 = l5 + 1) {
			fVec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 4096; l6 = l6 + 1) {
			fVec6[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 4096; l7 = l7 + 1) {
			fVec7[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2048; l8 = l8 + 1) {
			fVec8[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 8192; l9 = l9 + 1) {
			fVec9[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 4096; l10 = l10 + 1) {
			fVec10[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 4096; l11 = l11 + 1) {
			fVec11[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 4096; l12 = l12 + 1) {
			fVec12[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 4096; l13 = l13 + 1) {
			fVec13[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 4096; l14 = l14 + 1) {
			fVec14[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 4096; l15 = l15 + 1) {
			fVec15[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2048; l16 = l16 + 1) {
			fVec16[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2048; l17 = l17 + 1) {
			fVec17[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 16384; l18 = l18 + 1) {
			fVec18[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec10[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec11[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec2[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 4096; l22 = l22 + 1) {
			fVec19[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 16384; l23 = l23 + 1) {
			fVec20[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec12[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec13[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec3[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 4096; l27 = l27 + 1) {
			fVec21[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 16384; l28 = l28 + 1) {
			fVec22[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec14[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec15[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec4[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 4096; l32 = l32 + 1) {
			fVec23[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 16384; l33 = l33 + 1) {
			fVec24[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec16[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec17[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec5[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 4096; l37 = l37 + 1) {
			fVec25[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 16384; l38 = l38 + 1) {
			fVec26[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec18[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec19[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec6[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 8192; l42 = l42 + 1) {
			fVec27[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 16384; l43 = l43 + 1) {
			fVec28[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec20[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec21[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec7[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 8192; l47 = l47 + 1) {
			fVec29[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 16384; l48 = l48 + 1) {
			fVec30[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec22[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec23[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec8[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 8192; l52 = l52 + 1) {
			fVec31[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 16384; l53 = l53 + 1) {
			fVec32[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec24[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec25[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec9[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec0[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 8192; l58 = l58 + 1) {
			fVec33[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 8192; l59 = l59 + 1) {
			fVec34[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 4096; l60 = l60 + 1) {
			fVec35[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 8192; l61 = l61 + 1) {
			fVec36[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 4096; l62 = l62 + 1) {
			fVec37[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 8192; l63 = l63 + 1) {
			fVec38[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 4096; l64 = l64 + 1) {
			fVec39[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 4096; l65 = l65 + 1) {
			fVec40[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2048; l66 = l66 + 1) {
			fVec41[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 8192; l67 = l67 + 1) {
			fVec42[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 4096; l68 = l68 + 1) {
			fVec43[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 4096; l69 = l69 + 1) {
			fVec44[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 4096; l70 = l70 + 1) {
			fVec45[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 4096; l71 = l71 + 1) {
			fVec46[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 4096; l72 = l72 + 1) {
			fVec47[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 4096; l73 = l73 + 1) {
			fVec48[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2048; l74 = l74 + 1) {
			fVec49[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2048; l75 = l75 + 1) {
			fVec50[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 16384; l76 = l76 + 1) {
			fVec51[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec36[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec37[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec28[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 4096; l80 = l80 + 1) {
			fVec52[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 16384; l81 = l81 + 1) {
			fVec53[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec38[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec39[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec29[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 4096; l85 = l85 + 1) {
			fVec54[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 16384; l86 = l86 + 1) {
			fVec55[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec40[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec41[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec30[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 4096; l90 = l90 + 1) {
			fVec56[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 16384; l91 = l91 + 1) {
			fVec57[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec42[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec43[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec31[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 4096; l95 = l95 + 1) {
			fVec58[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 16384; l96 = l96 + 1) {
			fVec59[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			fRec44[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			fRec45[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 2; l99 = l99 + 1) {
			fRec32[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 8192; l100 = l100 + 1) {
			fVec60[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 16384; l101 = l101 + 1) {
			fVec61[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = l102 + 1) {
			fRec46[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 2; l103 = l103 + 1) {
			fRec47[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			fRec33[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 8192; l105 = l105 + 1) {
			fVec62[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 16384; l106 = l106 + 1) {
			fVec63[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec48[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = l108 + 1) {
			fRec49[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 2; l109 = l109 + 1) {
			fRec34[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 8192; l110 = l110 + 1) {
			fVec64[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 16384; l111 = l111 + 1) {
			fVec65[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			fRec50[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = l113 + 1) {
			fRec51[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 2; l114 = l114 + 1) {
			fRec35[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 2; l115 = l115 + 1) {
			fRec26[l115] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_spring* clone() {
		return new Ffl_spring();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider4, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Dwell", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Blend", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "5", "");
		ui_interface->addHorizontalSlider("Tension", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::max<float>(0.0f, std::min<float>(1e+01f, 1e+01f * float(fHslider0)));
		float fSlow1 = fSlow0 * (0.013f - 0.0006f * fSlow0) + 0.26f;
		float fSlow2 = std::max<float>(0.0f, std::min<float>(1e+01f, 1e+01f * float(fHslider1)));
		float fSlow3 = fSlow2 * (0.00032f * fSlow2 + -0.0072f);
		int iSlow4 = int(std::min<float>(fConst27, std::max<float>(0.0f, std::round(fConst0 * (fSlow3 + 0.070028f)))));
		float fSlow5 = std::max<float>(0.0f, std::min<float>(1e+01f, 1e+01f * float(fHslider2)));
		float fSlow6 = fSlow5 * (1.9e+02f * fSlow5 + 5e+01f) + 1.5e+03f;
		float fSlow7 = std::tan(std::max<float>(0.0f, std::min<float>(fConst28 * fSlow6, 1.5676547f)));
		float fSlow8 = fSlow7 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow7 + 1.0f));
		float fSlow9 = 2.0f * fSlow8;
		int iSlow10 = int(std::min<float>(fConst27, std::max<float>(0.0f, std::round(fConst0 * (fSlow3 + 0.070056f)))));
		int iSlow11 = int(std::min<float>(fConst27, std::max<float>(0.0f, std::round(fConst0 * (fSlow3 + 0.070084f)))));
		int iSlow12 = int(std::min<float>(fConst27, std::max<float>(0.0f, std::round(fConst0 * (fSlow3 + 0.07014f)))));
		int iSlow13 = int(std::min<float>(fConst27, std::max<float>(0.0f, std::round(fConst0 * (fSlow3 + 0.070196f)))));
		int iSlow14 = int(std::min<float>(fConst27, std::max<float>(0.0f, std::round(fConst0 * (fSlow3 + 0.070308f)))));
		int iSlow15 = int(std::min<float>(fConst27, std::max<float>(0.0f, std::round(fConst0 * (fSlow3 + 0.070364f)))));
		int iSlow16 = int(std::min<float>(fConst27, std::max<float>(0.0f, std::round(fConst0 * (fSlow3 + 0.070476f)))));
		float fSlow17 = 0.04f * std::max<float>(0.0f, std::min<float>(1e+01f, 1e+01f * float(fHslider3))) * std::min<float>(5.0f, 2e+03f / fSlow6 + 1.0f);
		float fSlow18 = float(fHslider4);
		float fSlow19 = 1.0f - fSlow18;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[IOTA0 & 8191] = fTemp0;
			float fTemp1 = fVec0[(IOTA0 - iConst3) & 8191];
			float fTemp2 = fVec0[(IOTA0 - iConst4) & 8191];
			float fTemp3 = fTemp2 - fTemp1;
			float fTemp4 = fVec0[(IOTA0 - iConst5) & 8191];
			float fTemp5 = fVec0[(IOTA0 - iConst6) & 8191];
			float fTemp6 = fTemp5 - fTemp4;
			float fTemp7 = fTemp6 - fTemp3;
			float fTemp8 = fVec0[(IOTA0 - iConst7) & 8191];
			float fTemp9 = fVec0[(IOTA0 - iConst8) & 8191];
			float fTemp10 = fTemp9 - fTemp8;
			float fTemp11 = fVec0[(IOTA0 - iConst9) & 8191];
			float fTemp12 = fVec0[(IOTA0 - iConst10) & 8191];
			float fTemp13 = fTemp12 - fTemp11;
			float fTemp14 = fTemp13 - fTemp10;
			fVec1[IOTA0 & 8191] = fTemp14 - fTemp7;
			float fTemp15 = fVec1[(IOTA0 - iConst11) & 8191];
			float fTemp16 = fTemp2 + fTemp1;
			float fTemp17 = fTemp5 + fTemp4;
			float fTemp18 = fTemp17 - fTemp16;
			float fTemp19 = fTemp9 + fTemp8;
			float fTemp20 = fTemp12 + fTemp11;
			float fTemp21 = fTemp20 - fTemp19;
			fVec2[IOTA0 & 4095] = fTemp21 - fTemp18;
			float fTemp22 = fVec2[(IOTA0 - iConst12) & 4095];
			float fTemp23 = fTemp22 + fTemp15;
			float fTemp24 = fTemp6 + fTemp3;
			float fTemp25 = fTemp13 + fTemp10;
			fVec3[IOTA0 & 8191] = fTemp25 - fTemp24;
			float fTemp26 = fVec3[(IOTA0 - iConst13) & 8191];
			float fTemp27 = fTemp17 + fTemp16;
			float fTemp28 = fTemp20 + fTemp19;
			fVec4[IOTA0 & 4095] = fTemp28 - fTemp27;
			float fTemp29 = fVec4[(IOTA0 - iConst14) & 4095];
			float fTemp30 = fTemp29 + fTemp26;
			float fTemp31 = fTemp30 + fTemp23;
			fVec5[IOTA0 & 8191] = fTemp14 + fTemp7;
			float fTemp32 = fVec5[(IOTA0 - iConst15) & 8191];
			fVec6[IOTA0 & 4095] = fTemp21 + fTemp18;
			float fTemp33 = fVec6[(IOTA0 - iConst16) & 4095];
			float fTemp34 = fTemp33 + fTemp32;
			fVec7[IOTA0 & 4095] = fTemp25 + fTemp24;
			float fTemp35 = fVec7[(IOTA0 - iConst17) & 4095];
			fVec8[IOTA0 & 2047] = fTemp28 + fTemp27;
			float fTemp36 = fVec8[(IOTA0 - iConst18) & 2047];
			float fTemp37 = fTemp36 + fTemp35;
			float fTemp38 = fTemp37 - fTemp34;
			fVec9[IOTA0 & 8191] = fTemp38 + fTemp31;
			float fTemp39 = fVec9[(IOTA0 - iConst19) & 8191];
			float fTemp40 = fTemp22 - fTemp15;
			float fTemp41 = fTemp29 - fTemp26;
			float fTemp42 = fTemp41 + fTemp40;
			float fTemp43 = fTemp33 - fTemp32;
			float fTemp44 = fTemp36 - fTemp35;
			float fTemp45 = fTemp44 - fTemp43;
			fVec10[IOTA0 & 4095] = fTemp45 + fTemp42;
			float fTemp46 = fVec10[(IOTA0 - iConst20) & 4095];
			float fTemp47 = fTemp46 + fTemp39;
			float fTemp48 = fTemp30 - fTemp23;
			float fTemp49 = fTemp37 + fTemp34;
			fVec11[IOTA0 & 4095] = fTemp49 + fTemp48;
			float fTemp50 = fVec11[(IOTA0 - iConst21) & 4095];
			float fTemp51 = fTemp41 - fTemp40;
			float fTemp52 = fTemp44 + fTemp43;
			fVec12[IOTA0 & 4095] = fTemp52 + fTemp51;
			float fTemp53 = fVec12[(IOTA0 - iConst22) & 4095];
			float fTemp54 = fTemp53 + fTemp50;
			float fTemp55 = fTemp54 - fTemp47;
			fVec13[IOTA0 & 4095] = fTemp38 - fTemp31;
			float fTemp56 = fVec13[(IOTA0 - iConst23) & 4095];
			fVec14[IOTA0 & 4095] = fTemp45 - fTemp42;
			float fTemp57 = fVec14[(IOTA0 - iConst24) & 4095];
			float fTemp58 = fTemp57 + fTemp56;
			fVec15[IOTA0 & 4095] = fTemp49 - fTemp48;
			float fTemp59 = fVec15[(IOTA0 - iConst25) & 4095];
			fVec16[IOTA0 & 2047] = fTemp52 - fTemp51;
			float fTemp60 = fVec16[(IOTA0 - iConst26) & 2047];
			float fTemp61 = fTemp60 - fTemp59;
			float fTemp62 = fTemp61 - fTemp58;
			fVec17[IOTA0 & 2047] = fTemp62 - fTemp55;
			float fTemp63 = fRec2[1] + fRec6[1];
			float fTemp64 = fRec8[1] + fTemp63 + fRec4[1];
			fVec18[IOTA0 & 16383] = fSlow1 * (fRec9[1] + fRec5[1] + fRec7[1] + fTemp64 + fRec3[1]) - 0.01f * fVec17[(IOTA0 - iConst18) & 2047];
			float fTemp65 = fVec18[(IOTA0 - iSlow4) & 16383] - fRec10[1];
			fRec10[0] = fRec10[1] + fSlow9 * fTemp65;
			fRec11[0] = fRec10[1] + fSlow8 * fTemp65;
			float fTemp66 = fRec11[0] - fRec11[1];
			fRec2[0] = ((std::fabs(fTemp66) <= 0.001f) ? std::max<float>(-1.0f, std::min<float>(1.0f, 0.5f * (fRec11[0] + fRec11[1]))) : ((((fRec11[0] <= 1.0f) & (fRec11[0] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec11[0]) : fRec11[0] * float((fRec11[0] > 0.0f) - (fRec11[0] < 0.0f)) + -0.5f) - (((fRec11[1] <= 1.0f) & (fRec11[1] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec11[1]) : fRec11[1] * float((fRec11[1] > 0.0f) - (fRec11[1] < 0.0f)) + -0.5f)) / fTemp66);
			fVec19[IOTA0 & 4095] = fTemp62 + fTemp55;
			fVec20[IOTA0 & 16383] = fSlow1 * (fTemp64 - (fRec9[1] + fRec3[1] + fRec7[1] + fRec5[1])) + 0.01f * fVec19[(IOTA0 - iConst22) & 4095];
			float fTemp67 = fVec20[(IOTA0 - iSlow10) & 16383] - fRec12[1];
			fRec12[0] = fRec12[1] + fSlow9 * fTemp67;
			fRec13[0] = fRec12[1] + fSlow8 * fTemp67;
			float fTemp68 = fRec13[0] - fRec13[1];
			fRec3[0] = ((std::fabs(fTemp68) <= 0.001f) ? std::max<float>(-1.0f, std::min<float>(1.0f, 0.5f * (fRec13[0] + fRec13[1]))) : ((((fRec13[0] <= 1.0f) & (fRec13[0] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec13[0]) : fRec13[0] * float((fRec13[0] > 0.0f) - (fRec13[0] < 0.0f)) + -0.5f) - (((fRec13[1] <= 1.0f) & (fRec13[1] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec13[1]) : fRec13[1] * float((fRec13[1] > 0.0f) - (fRec13[1] < 0.0f)) + -0.5f)) / fTemp68);
			float fTemp69 = fTemp54 + fTemp47;
			float fTemp70 = fTemp61 + fTemp58;
			fVec21[IOTA0 & 4095] = fTemp70 - fTemp69;
			float fTemp71 = fRec4[1] + fRec8[1];
			fVec22[IOTA0 & 16383] = fSlow1 * (fRec7[1] + fTemp63 + fRec3[1] - (fRec9[1] + fTemp71 + fRec5[1])) + 0.01f * fVec21[(IOTA0 - iConst29) & 4095];
			float fTemp72 = fVec22[(IOTA0 - iSlow11) & 16383] - fRec14[1];
			fRec14[0] = fRec14[1] + fSlow9 * fTemp72;
			fRec15[0] = fRec14[1] + fSlow8 * fTemp72;
			float fTemp73 = fRec15[0] - fRec15[1];
			fRec4[0] = ((std::fabs(fTemp73) <= 0.001f) ? std::max<float>(-1.0f, std::min<float>(1.0f, 0.5f * (fRec15[0] + fRec15[1]))) : ((((fRec15[0] <= 1.0f) & (fRec15[0] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec15[0]) : fRec15[0] * float((fRec15[0] > 0.0f) - (fRec15[0] < 0.0f)) + -0.5f) - (((fRec15[1] <= 1.0f) & (fRec15[1] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec15[1]) : fRec15[1] * float((fRec15[1] > 0.0f) - (fRec15[1] < 0.0f)) + -0.5f)) / fTemp73);
			fVec23[IOTA0 & 4095] = fTemp70 + fTemp69;
			fVec24[IOTA0 & 16383] = fSlow1 * (fRec9[1] + fTemp63 + fRec5[1] - (fRec7[1] + fTemp71 + fRec3[1])) - 0.01f * fVec23[(IOTA0 - iConst30) & 4095];
			float fTemp74 = fVec24[(IOTA0 - iSlow12) & 16383] - fRec16[1];
			fRec16[0] = fRec16[1] + fSlow9 * fTemp74;
			fRec17[0] = fRec16[1] + fSlow8 * fTemp74;
			float fTemp75 = fRec17[0] - fRec17[1];
			fRec5[0] = ((std::fabs(fTemp75) <= 0.001f) ? std::max<float>(-1.0f, std::min<float>(1.0f, 0.5f * (fRec17[0] + fRec17[1]))) : ((((fRec17[0] <= 1.0f) & (fRec17[0] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec17[0]) : fRec17[0] * float((fRec17[0] > 0.0f) - (fRec17[0] < 0.0f)) + -0.5f) - (((fRec17[1] <= 1.0f) & (fRec17[1] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec17[1]) : fRec17[1] * float((fRec17[1] > 0.0f) - (fRec17[1] < 0.0f)) + -0.5f)) / fTemp75);
			float fTemp76 = fTemp46 - fTemp39;
			float fTemp77 = fTemp53 - fTemp50;
			float fTemp78 = fTemp77 - fTemp76;
			float fTemp79 = fTemp57 - fTemp56;
			float fTemp80 = fTemp60 + fTemp59;
			float fTemp81 = fTemp80 - fTemp79;
			fVec25[IOTA0 & 4095] = fTemp81 - fTemp78;
			float fTemp82 = fRec6[1] + fRec8[1];
			float fTemp83 = fRec2[1] + fRec4[1];
			fVec26[IOTA0 & 16383] = fSlow1 * (fRec5[1] + fRec3[1] + fTemp83 - (fRec9[1] + fRec7[1] + fTemp82)) - 0.01f * fVec25[(IOTA0 - iConst31) & 4095];
			float fTemp84 = fVec26[(IOTA0 - iSlow13) & 16383] - fRec18[1];
			fRec18[0] = fRec18[1] + fSlow9 * fTemp84;
			fRec19[0] = fRec18[1] + fSlow8 * fTemp84;
			float fTemp85 = fRec19[0] - fRec19[1];
			fRec6[0] = ((std::fabs(fTemp85) <= 0.001f) ? std::max<float>(-1.0f, std::min<float>(1.0f, 0.5f * (fRec19[0] + fRec19[1]))) : ((((fRec19[0] <= 1.0f) & (fRec19[0] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec19[0]) : fRec19[0] * float((fRec19[0] > 0.0f) - (fRec19[0] < 0.0f)) + -0.5f) - (((fRec19[1] <= 1.0f) & (fRec19[1] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec19[1]) : fRec19[1] * float((fRec19[1] > 0.0f) - (fRec19[1] < 0.0f)) + -0.5f)) / fTemp85);
			fVec27[IOTA0 & 8191] = fTemp81 + fTemp78;
			fVec28[IOTA0 & 16383] = fSlow1 * (fRec9[1] + fRec7[1] + fTemp83 - (fRec5[1] + fRec3[1] + fTemp82)) - 0.01f * fVec27[(IOTA0 - iConst32) & 8191];
			float fTemp86 = fVec28[(IOTA0 - iSlow14) & 16383] - fRec20[1];
			fRec20[0] = fRec20[1] + fSlow9 * fTemp86;
			fRec21[0] = fRec20[1] + fSlow8 * fTemp86;
			float fTemp87 = fRec21[0] - fRec21[1];
			fRec7[0] = ((std::fabs(fTemp87) <= 0.001f) ? std::max<float>(-1.0f, std::min<float>(1.0f, 0.5f * (fRec21[0] + fRec21[1]))) : ((((fRec21[0] <= 1.0f) & (fRec21[0] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec21[0]) : fRec21[0] * float((fRec21[0] > 0.0f) - (fRec21[0] < 0.0f)) + -0.5f) - (((fRec21[1] <= 1.0f) & (fRec21[1] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec21[1]) : fRec21[1] * float((fRec21[1] > 0.0f) - (fRec21[1] < 0.0f)) + -0.5f)) / fTemp87);
			float fTemp88 = fTemp77 + fTemp76;
			float fTemp89 = fTemp80 + fTemp79;
			fVec29[IOTA0 & 8191] = fTemp89 - fTemp88;
			float fTemp90 = fRec6[1] + fRec4[1];
			float fTemp91 = fRec2[1] + fRec8[1];
			fVec30[IOTA0 & 16383] = fSlow1 * (fRec9[1] + fRec3[1] + fTemp91 - (fRec5[1] + fRec7[1] + fTemp90)) + 0.01f * fVec29[(IOTA0 - iConst33) & 8191];
			float fTemp92 = fVec30[(IOTA0 - iSlow15) & 16383] - fRec22[1];
			fRec22[0] = fRec22[1] + fSlow9 * fTemp92;
			fRec23[0] = fRec22[1] + fSlow8 * fTemp92;
			float fTemp93 = fRec23[0] - fRec23[1];
			fRec8[0] = ((std::fabs(fTemp93) <= 0.001f) ? std::max<float>(-1.0f, std::min<float>(1.0f, 0.5f * (fRec23[0] + fRec23[1]))) : ((((fRec23[0] <= 1.0f) & (fRec23[0] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec23[0]) : fRec23[0] * float((fRec23[0] > 0.0f) - (fRec23[0] < 0.0f)) + -0.5f) - (((fRec23[1] <= 1.0f) & (fRec23[1] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec23[1]) : fRec23[1] * float((fRec23[1] > 0.0f) - (fRec23[1] < 0.0f)) + -0.5f)) / fTemp93);
			fVec31[IOTA0 & 8191] = fTemp89 + fTemp88;
			fVec32[IOTA0 & 16383] = fSlow1 * (fRec5[1] + fRec7[1] + fTemp91 - (fRec9[1] + fRec3[1] + fTemp90)) - 0.01f * fVec31[(IOTA0 - iConst34) & 8191];
			float fTemp94 = fVec32[(IOTA0 - iSlow16) & 16383] - fRec24[1];
			fRec24[0] = fRec24[1] + fSlow9 * fTemp94;
			fRec25[0] = fRec24[1] + fSlow8 * fTemp94;
			float fTemp95 = fRec25[0] - fRec25[1];
			fRec9[0] = ((std::fabs(fTemp95) <= 0.001f) ? std::max<float>(-1.0f, std::min<float>(1.0f, 0.5f * (fRec25[0] + fRec25[1]))) : ((((fRec25[0] <= 1.0f) & (fRec25[0] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec25[0]) : fRec25[0] * float((fRec25[0] > 0.0f) - (fRec25[0] < 0.0f)) + -0.5f) - (((fRec25[1] <= 1.0f) & (fRec25[1] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec25[1]) : fRec25[1] * float((fRec25[1] > 0.0f) - (fRec25[1] < 0.0f)) + -0.5f)) / fTemp95);
			float fTemp96 = fRec2[0] + fRec3[0] + fRec4[0] + fRec5[0] + fRec6[0] + fRec7[0] + fRec8[0] + fRec9[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fConst37 * fTemp96;
			float fRec1 = fConst36 * fTemp96;
			output0[i0] = FAUSTFLOAT(fSlow19 * fTemp0 + fSlow18 * (fTemp0 + fSlow17 * fRec1));
			float fTemp97 = float(input1[i0]);
			fVec33[IOTA0 & 8191] = fTemp97;
			float fTemp98 = fVec33[(IOTA0 - iConst3) & 8191];
			float fTemp99 = fVec33[(IOTA0 - iConst4) & 8191];
			float fTemp100 = fTemp99 - fTemp98;
			float fTemp101 = fVec33[(IOTA0 - iConst5) & 8191];
			float fTemp102 = fVec33[(IOTA0 - iConst6) & 8191];
			float fTemp103 = fTemp102 - fTemp101;
			float fTemp104 = fTemp103 - fTemp100;
			float fTemp105 = fVec33[(IOTA0 - iConst7) & 8191];
			float fTemp106 = fVec33[(IOTA0 - iConst8) & 8191];
			float fTemp107 = fTemp106 - fTemp105;
			float fTemp108 = fVec33[(IOTA0 - iConst9) & 8191];
			float fTemp109 = fVec33[(IOTA0 - iConst10) & 8191];
			float fTemp110 = fTemp109 - fTemp108;
			float fTemp111 = fTemp110 - fTemp107;
			fVec34[IOTA0 & 8191] = fTemp111 - fTemp104;
			float fTemp112 = fVec34[(IOTA0 - iConst11) & 8191];
			float fTemp113 = fTemp99 + fTemp98;
			float fTemp114 = fTemp102 + fTemp101;
			float fTemp115 = fTemp114 - fTemp113;
			float fTemp116 = fTemp106 + fTemp105;
			float fTemp117 = fTemp109 + fTemp108;
			float fTemp118 = fTemp117 - fTemp116;
			fVec35[IOTA0 & 4095] = fTemp118 - fTemp115;
			float fTemp119 = fVec35[(IOTA0 - iConst12) & 4095];
			float fTemp120 = fTemp119 + fTemp112;
			float fTemp121 = fTemp103 + fTemp100;
			float fTemp122 = fTemp110 + fTemp107;
			fVec36[IOTA0 & 8191] = fTemp122 - fTemp121;
			float fTemp123 = fVec36[(IOTA0 - iConst13) & 8191];
			float fTemp124 = fTemp114 + fTemp113;
			float fTemp125 = fTemp117 + fTemp116;
			fVec37[IOTA0 & 4095] = fTemp125 - fTemp124;
			float fTemp126 = fVec37[(IOTA0 - iConst14) & 4095];
			float fTemp127 = fTemp126 + fTemp123;
			float fTemp128 = fTemp127 + fTemp120;
			fVec38[IOTA0 & 8191] = fTemp111 + fTemp104;
			float fTemp129 = fVec38[(IOTA0 - iConst15) & 8191];
			fVec39[IOTA0 & 4095] = fTemp118 + fTemp115;
			float fTemp130 = fVec39[(IOTA0 - iConst16) & 4095];
			float fTemp131 = fTemp130 + fTemp129;
			fVec40[IOTA0 & 4095] = fTemp122 + fTemp121;
			float fTemp132 = fVec40[(IOTA0 - iConst17) & 4095];
			fVec41[IOTA0 & 2047] = fTemp125 + fTemp124;
			float fTemp133 = fVec41[(IOTA0 - iConst18) & 2047];
			float fTemp134 = fTemp133 + fTemp132;
			float fTemp135 = fTemp134 - fTemp131;
			fVec42[IOTA0 & 8191] = fTemp135 + fTemp128;
			float fTemp136 = fVec42[(IOTA0 - iConst19) & 8191];
			float fTemp137 = fTemp119 - fTemp112;
			float fTemp138 = fTemp126 - fTemp123;
			float fTemp139 = fTemp138 + fTemp137;
			float fTemp140 = fTemp130 - fTemp129;
			float fTemp141 = fTemp133 - fTemp132;
			float fTemp142 = fTemp141 - fTemp140;
			fVec43[IOTA0 & 4095] = fTemp142 + fTemp139;
			float fTemp143 = fVec43[(IOTA0 - iConst20) & 4095];
			float fTemp144 = fTemp143 + fTemp136;
			float fTemp145 = fTemp127 - fTemp120;
			float fTemp146 = fTemp134 + fTemp131;
			fVec44[IOTA0 & 4095] = fTemp146 + fTemp145;
			float fTemp147 = fVec44[(IOTA0 - iConst21) & 4095];
			float fTemp148 = fTemp138 - fTemp137;
			float fTemp149 = fTemp141 + fTemp140;
			fVec45[IOTA0 & 4095] = fTemp149 + fTemp148;
			float fTemp150 = fVec45[(IOTA0 - iConst22) & 4095];
			float fTemp151 = fTemp150 + fTemp147;
			float fTemp152 = fTemp151 - fTemp144;
			fVec46[IOTA0 & 4095] = fTemp135 - fTemp128;
			float fTemp153 = fVec46[(IOTA0 - iConst23) & 4095];
			fVec47[IOTA0 & 4095] = fTemp142 - fTemp139;
			float fTemp154 = fVec47[(IOTA0 - iConst24) & 4095];
			float fTemp155 = fTemp154 + fTemp153;
			fVec48[IOTA0 & 4095] = fTemp146 - fTemp145;
			float fTemp156 = fVec48[(IOTA0 - iConst25) & 4095];
			fVec49[IOTA0 & 2047] = fTemp149 - fTemp148;
			float fTemp157 = fVec49[(IOTA0 - iConst26) & 2047];
			float fTemp158 = fTemp157 - fTemp156;
			float fTemp159 = fTemp158 - fTemp155;
			fVec50[IOTA0 & 2047] = fTemp159 - fTemp152;
			float fTemp160 = fRec28[1] + fRec32[1];
			float fTemp161 = fRec34[1] + fTemp160 + fRec30[1];
			fVec51[IOTA0 & 16383] = fSlow1 * (fRec35[1] + fRec31[1] + fRec33[1] + fTemp161 + fRec29[1]) - 0.01f * fVec50[(IOTA0 - iConst18) & 2047];
			float fTemp162 = fVec51[(IOTA0 - iSlow4) & 16383] - fRec36[1];
			fRec36[0] = fRec36[1] + fSlow9 * fTemp162;
			fRec37[0] = fRec36[1] + fSlow8 * fTemp162;
			float fTemp163 = fRec37[0] - fRec37[1];
			fRec28[0] = ((std::fabs(fTemp163) <= 0.001f) ? std::max<float>(-1.0f, std::min<float>(1.0f, 0.5f * (fRec37[0] + fRec37[1]))) : ((((fRec37[0] <= 1.0f) & (fRec37[0] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec37[0]) : fRec37[0] * float((fRec37[0] > 0.0f) - (fRec37[0] < 0.0f)) + -0.5f) - (((fRec37[1] <= 1.0f) & (fRec37[1] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec37[1]) : fRec37[1] * float((fRec37[1] > 0.0f) - (fRec37[1] < 0.0f)) + -0.5f)) / fTemp163);
			fVec52[IOTA0 & 4095] = fTemp159 + fTemp152;
			fVec53[IOTA0 & 16383] = fSlow1 * (fTemp161 - (fRec35[1] + fRec29[1] + fRec33[1] + fRec31[1])) + 0.01f * fVec52[(IOTA0 - iConst22) & 4095];
			float fTemp164 = fVec53[(IOTA0 - iSlow10) & 16383] - fRec38[1];
			fRec38[0] = fRec38[1] + fSlow9 * fTemp164;
			fRec39[0] = fRec38[1] + fSlow8 * fTemp164;
			float fTemp165 = fRec39[0] - fRec39[1];
			fRec29[0] = ((std::fabs(fTemp165) <= 0.001f) ? std::max<float>(-1.0f, std::min<float>(1.0f, 0.5f * (fRec39[0] + fRec39[1]))) : ((((fRec39[0] <= 1.0f) & (fRec39[0] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec39[0]) : fRec39[0] * float((fRec39[0] > 0.0f) - (fRec39[0] < 0.0f)) + -0.5f) - (((fRec39[1] <= 1.0f) & (fRec39[1] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec39[1]) : fRec39[1] * float((fRec39[1] > 0.0f) - (fRec39[1] < 0.0f)) + -0.5f)) / fTemp165);
			float fTemp166 = fTemp151 + fTemp144;
			float fTemp167 = fTemp158 + fTemp155;
			fVec54[IOTA0 & 4095] = fTemp167 - fTemp166;
			float fTemp168 = fRec30[1] + fRec34[1];
			fVec55[IOTA0 & 16383] = fSlow1 * (fRec33[1] + fTemp160 + fRec29[1] - (fRec35[1] + fTemp168 + fRec31[1])) + 0.01f * fVec54[(IOTA0 - iConst29) & 4095];
			float fTemp169 = fVec55[(IOTA0 - iSlow11) & 16383] - fRec40[1];
			fRec40[0] = fRec40[1] + fSlow9 * fTemp169;
			fRec41[0] = fRec40[1] + fSlow8 * fTemp169;
			float fTemp170 = fRec41[0] - fRec41[1];
			fRec30[0] = ((std::fabs(fTemp170) <= 0.001f) ? std::max<float>(-1.0f, std::min<float>(1.0f, 0.5f * (fRec41[0] + fRec41[1]))) : ((((fRec41[0] <= 1.0f) & (fRec41[0] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec41[0]) : fRec41[0] * float((fRec41[0] > 0.0f) - (fRec41[0] < 0.0f)) + -0.5f) - (((fRec41[1] <= 1.0f) & (fRec41[1] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec41[1]) : fRec41[1] * float((fRec41[1] > 0.0f) - (fRec41[1] < 0.0f)) + -0.5f)) / fTemp170);
			fVec56[IOTA0 & 4095] = fTemp167 + fTemp166;
			fVec57[IOTA0 & 16383] = fSlow1 * (fRec35[1] + fTemp160 + fRec31[1] - (fRec33[1] + fTemp168 + fRec29[1])) - 0.01f * fVec56[(IOTA0 - iConst30) & 4095];
			float fTemp171 = fVec57[(IOTA0 - iSlow12) & 16383] - fRec42[1];
			fRec42[0] = fRec42[1] + fSlow9 * fTemp171;
			fRec43[0] = fRec42[1] + fSlow8 * fTemp171;
			float fTemp172 = fRec43[0] - fRec43[1];
			fRec31[0] = ((std::fabs(fTemp172) <= 0.001f) ? std::max<float>(-1.0f, std::min<float>(1.0f, 0.5f * (fRec43[0] + fRec43[1]))) : ((((fRec43[0] <= 1.0f) & (fRec43[0] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec43[0]) : fRec43[0] * float((fRec43[0] > 0.0f) - (fRec43[0] < 0.0f)) + -0.5f) - (((fRec43[1] <= 1.0f) & (fRec43[1] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec43[1]) : fRec43[1] * float((fRec43[1] > 0.0f) - (fRec43[1] < 0.0f)) + -0.5f)) / fTemp172);
			float fTemp173 = fTemp143 - fTemp136;
			float fTemp174 = fTemp150 - fTemp147;
			float fTemp175 = fTemp174 - fTemp173;
			float fTemp176 = fTemp154 - fTemp153;
			float fTemp177 = fTemp157 + fTemp156;
			float fTemp178 = fTemp177 - fTemp176;
			fVec58[IOTA0 & 4095] = fTemp178 - fTemp175;
			float fTemp179 = fRec32[1] + fRec34[1];
			float fTemp180 = fRec28[1] + fRec30[1];
			fVec59[IOTA0 & 16383] = fSlow1 * (fRec31[1] + fRec29[1] + fTemp180 - (fRec35[1] + fRec33[1] + fTemp179)) - 0.01f * fVec58[(IOTA0 - iConst31) & 4095];
			float fTemp181 = fVec59[(IOTA0 - iSlow13) & 16383] - fRec44[1];
			fRec44[0] = fRec44[1] + fSlow9 * fTemp181;
			fRec45[0] = fRec44[1] + fSlow8 * fTemp181;
			float fTemp182 = fRec45[0] - fRec45[1];
			fRec32[0] = ((std::fabs(fTemp182) <= 0.001f) ? std::max<float>(-1.0f, std::min<float>(1.0f, 0.5f * (fRec45[0] + fRec45[1]))) : ((((fRec45[0] <= 1.0f) & (fRec45[0] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec45[0]) : fRec45[0] * float((fRec45[0] > 0.0f) - (fRec45[0] < 0.0f)) + -0.5f) - (((fRec45[1] <= 1.0f) & (fRec45[1] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec45[1]) : fRec45[1] * float((fRec45[1] > 0.0f) - (fRec45[1] < 0.0f)) + -0.5f)) / fTemp182);
			fVec60[IOTA0 & 8191] = fTemp178 + fTemp175;
			fVec61[IOTA0 & 16383] = fSlow1 * (fRec35[1] + fRec33[1] + fTemp180 - (fRec31[1] + fRec29[1] + fTemp179)) - 0.01f * fVec60[(IOTA0 - iConst32) & 8191];
			float fTemp183 = fVec61[(IOTA0 - iSlow14) & 16383] - fRec46[1];
			fRec46[0] = fRec46[1] + fSlow9 * fTemp183;
			fRec47[0] = fRec46[1] + fSlow8 * fTemp183;
			float fTemp184 = fRec47[0] - fRec47[1];
			fRec33[0] = ((std::fabs(fTemp184) <= 0.001f) ? std::max<float>(-1.0f, std::min<float>(1.0f, 0.5f * (fRec47[0] + fRec47[1]))) : ((((fRec47[0] <= 1.0f) & (fRec47[0] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec47[0]) : fRec47[0] * float((fRec47[0] > 0.0f) - (fRec47[0] < 0.0f)) + -0.5f) - (((fRec47[1] <= 1.0f) & (fRec47[1] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec47[1]) : fRec47[1] * float((fRec47[1] > 0.0f) - (fRec47[1] < 0.0f)) + -0.5f)) / fTemp184);
			float fTemp185 = fTemp174 + fTemp173;
			float fTemp186 = fTemp177 + fTemp176;
			fVec62[IOTA0 & 8191] = fTemp186 - fTemp185;
			float fTemp187 = fRec32[1] + fRec30[1];
			float fTemp188 = fRec28[1] + fRec34[1];
			fVec63[IOTA0 & 16383] = fSlow1 * (fRec35[1] + fRec29[1] + fTemp188 - (fRec31[1] + fRec33[1] + fTemp187)) + 0.01f * fVec62[(IOTA0 - iConst33) & 8191];
			float fTemp189 = fVec63[(IOTA0 - iSlow15) & 16383] - fRec48[1];
			fRec48[0] = fRec48[1] + fSlow9 * fTemp189;
			fRec49[0] = fRec48[1] + fSlow8 * fTemp189;
			float fTemp190 = fRec49[0] - fRec49[1];
			fRec34[0] = ((std::fabs(fTemp190) <= 0.001f) ? std::max<float>(-1.0f, std::min<float>(1.0f, 0.5f * (fRec49[0] + fRec49[1]))) : ((((fRec49[0] <= 1.0f) & (fRec49[0] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec49[0]) : fRec49[0] * float((fRec49[0] > 0.0f) - (fRec49[0] < 0.0f)) + -0.5f) - (((fRec49[1] <= 1.0f) & (fRec49[1] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec49[1]) : fRec49[1] * float((fRec49[1] > 0.0f) - (fRec49[1] < 0.0f)) + -0.5f)) / fTemp190);
			fVec64[IOTA0 & 8191] = fTemp186 + fTemp185;
			fVec65[IOTA0 & 16383] = fSlow1 * (fRec31[1] + fRec33[1] + fTemp188 - (fRec35[1] + fRec29[1] + fTemp187)) - 0.01f * fVec64[(IOTA0 - iConst34) & 8191];
			float fTemp191 = fVec65[(IOTA0 - iSlow16) & 16383] - fRec50[1];
			fRec50[0] = fRec50[1] + fSlow9 * fTemp191;
			fRec51[0] = fRec50[1] + fSlow8 * fTemp191;
			float fTemp192 = fRec51[0] - fRec51[1];
			fRec35[0] = ((std::fabs(fTemp192) <= 0.001f) ? std::max<float>(-1.0f, std::min<float>(1.0f, 0.5f * (fRec51[0] + fRec51[1]))) : ((((fRec51[0] <= 1.0f) & (fRec51[0] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec51[0]) : fRec51[0] * float((fRec51[0] > 0.0f) - (fRec51[0] < 0.0f)) + -0.5f) - (((fRec51[1] <= 1.0f) & (fRec51[1] >= -1.0f)) ? 0.5f * Ffl_spring_faustpower2_f(fRec51[1]) : fRec51[1] * float((fRec51[1] > 0.0f) - (fRec51[1] < 0.0f)) + -0.5f)) / fTemp192);
			float fTemp193 = fRec28[0] + fRec29[0] + fRec30[0] + fRec31[0] + fRec32[0] + fRec33[0] + fRec34[0] + fRec35[0] - fRec26[1];
			fRec26[0] = fRec26[1] + fConst37 * fTemp193;
			float fRec27 = fConst36 * fTemp193;
			output1[i0] = FAUSTFLOAT(fSlow19 * fTemp97 + fSlow18 * (fTemp97 + fSlow17 * fRec27));
			IOTA0 = IOTA0 + 1;
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec2[1] = fRec2[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec3[1] = fRec3[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec4[1] = fRec4[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec5[1] = fRec5[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec6[1] = fRec6[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec7[1] = fRec7[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec8[1] = fRec8[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec9[1] = fRec9[0];
			fRec0[1] = fRec0[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec28[1] = fRec28[0];
			fRec38[1] = fRec38[0];
			fRec39[1] = fRec39[0];
			fRec29[1] = fRec29[0];
			fRec40[1] = fRec40[0];
			fRec41[1] = fRec41[0];
			fRec30[1] = fRec30[0];
			fRec42[1] = fRec42[0];
			fRec43[1] = fRec43[0];
			fRec31[1] = fRec31[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
			fRec32[1] = fRec32[0];
			fRec46[1] = fRec46[0];
			fRec47[1] = fRec47[0];
			fRec33[1] = fRec33[0];
			fRec48[1] = fRec48[0];
			fRec49[1] = fRec49[0];
			fRec34[1] = fRec34[0];
			fRec50[1] = fRec50[0];
			fRec51[1] = fRec51[0];
			fRec35[1] = fRec35[0];
			fRec26[1] = fRec26[0];
		}
	}
};
dsp* makeFfl_spring()    { return new Ffl_spring(); }

static float Ffl_super_faustpower2_f(float value) {
	return value * value;
}
static float Ffl_super_faustpower3_f(float value) {
	return value * value * value;
}
static float Ffl_super_faustpower4_f(float value) {
	return value * value * value * value;
}
static float Ffl_super_faustpower5_f(float value) {
	return value * value * value * value * value;
}
static float Ffl_super_faustpower6_f(float value) {
	return value * value * value * value * value * value;
}
static float Ffl_super_faustpower7_f(float value) {
	return value * value * value * value * value * value * value;
}
static float Ffl_super_faustpower8_f(float value) {
	return value * value * value * value * value * value * value * value;
}
class Ffl_super : public dsp {
 private:
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	int iRec21[2];
	float fConst4;
	float fConst5;
	float fRec19[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	int IOTA0;
	float fVec1[524288];
	int iConst6;
	float fRec18[2];
	float fRec2[2];
	float fRec23[2];
	FAUSTFLOAT fHslider5;
	float fVec2[2];
	float fVec3[524288];
	float fRec22[2];
	float fRec3[2];
	float fVec4[524288];
	float fRec25[2];
	float fRec4[2];
	float fVec5[524288];
	float fRec26[2];
	float fRec5[2];
	float fVec6[524288];
	float fRec27[2];
	float fRec6[2];
	float fVec7[524288];
	float fRec28[2];
	float fRec7[2];
	float fVec8[524288];
	float fRec29[2];
	float fRec8[2];
	float fVec9[524288];
	float fRec30[2];
	float fRec9[2];
	float fVec10[524288];
	float fRec31[2];
	float fRec10[2];
	float fVec11[524288];
	float fRec32[2];
	float fRec11[2];
	float fVec12[524288];
	float fRec33[2];
	float fRec12[2];
	float fVec13[524288];
	float fRec34[2];
	float fRec13[2];
	float fVec14[524288];
	float fRec35[2];
	float fRec14[2];
	float fVec15[524288];
	float fRec36[2];
	float fRec15[2];
	float fVec16[524288];
	float fRec37[2];
	float fRec16[2];
	float fVec17[524288];
	float fRec38[2];
	float fRec17[2];
	float fVec18[2];
	FAUSTFLOAT fHslider6;
	float fConst7;
	float fRec1[2];
	FAUSTFLOAT fHslider7;
	float fRec0[2];
	FAUSTFLOAT fHslider8;
	float fVec19[2];
	float fRec40[2];
	float fRec39[2];
	FAUSTFLOAT fHslider9;
 public:
	Ffl_super() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 2.09f * fConst0;
		fConst2 = 1.0737418e+09f / fConst0;
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(0.7853982f / fConst0, 1.5676547f)));
		fConst4 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = 2.0f * fConst4;
		iConst6 = int(2.1f * fConst0);
		fConst7 = 6.2831855f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(0.3f);
		fHslider3 = FAUSTFLOAT(0.6f);
		fHslider4 = FAUSTFLOAT(0.7f);
		fHslider5 = FAUSTFLOAT(0.5f);
		fHslider6 = FAUSTFLOAT(6e+01f);
		fHslider7 = FAUSTFLOAT(9e+03f);
		fHslider8 = FAUSTFLOAT(1.0f);
		fHslider9 = FAUSTFLOAT(0.45f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec21[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec19[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		IOTA0 = 0;
		for (int l3 = 0; l3 < 524288; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec18[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec23[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 524288; l8 = l8 + 1) {
			fVec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec22[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 524288; l11 = l11 + 1) {
			fVec4[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec25[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec4[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 524288; l14 = l14 + 1) {
			fVec5[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec26[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec5[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 524288; l17 = l17 + 1) {
			fVec6[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec27[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec6[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 524288; l20 = l20 + 1) {
			fVec7[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec28[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec7[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 524288; l23 = l23 + 1) {
			fVec8[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec29[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec8[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 524288; l26 = l26 + 1) {
			fVec9[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec30[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec9[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 524288; l29 = l29 + 1) {
			fVec10[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec31[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec10[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 524288; l32 = l32 + 1) {
			fVec11[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec32[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec11[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 524288; l35 = l35 + 1) {
			fVec12[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec33[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec12[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 524288; l38 = l38 + 1) {
			fVec13[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec34[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec13[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 524288; l41 = l41 + 1) {
			fVec14[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec35[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec14[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 524288; l44 = l44 + 1) {
			fVec15[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec36[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec15[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 524288; l47 = l47 + 1) {
			fVec16[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec37[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec16[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 524288; l50 = l50 + 1) {
			fVec17[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec38[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec17[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fVec18[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec1[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec0[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fVec19[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec40[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec39[l58] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_super* clone() {
		return new Ffl_super();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "10", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider9, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider9, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Delay", &fHslider2, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00098f));
		ui_interface->declare(&fHslider5, "3", "");
		ui_interface->addHorizontalSlider("Warp", &fHslider5, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Feedback", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Density", &fHslider4, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider8, "6", "");
		ui_interface->addHorizontalSlider("Width", &fHslider8, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider6, "7", "");
		ui_interface->declare(&fHslider6, "scale", "log");
		ui_interface->declare(&fHslider6, "unit", "Hz");
		ui_interface->addHorizontalSlider("Low cut", &fHslider6, FAUSTFLOAT(6e+01f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.98f));
		ui_interface->declare(&fHslider7, "8", "");
		ui_interface->declare(&fHslider7, "scale", "log");
		ui_interface->declare(&fHslider7, "unit", "Hz");
		ui_interface->addHorizontalSlider("High cut", &fHslider7, FAUSTFLOAT(9e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(17.0f));
		ui_interface->declare(&fHslider0, "9", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.02f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00498f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		int iSlow0 = int(fConst2 * std::max<float>(0.01f, std::min<float>(1e+01f, float(fHslider0))) + 0.5f);
		float fSlow1 = Ffl_super_faustpower2_f(std::max<float>(0.0f, std::min<float>(1.0f, float(fHslider1))));
		float fSlow2 = 0.010416667f * fSlow1;
		float fSlow3 = std::max<float>(0.0f, std::min<float>(2e+03f, float(fHslider2)));
		float fSlow4 = 0.001f * fSlow3;
		float fSlow5 = std::min<float>(0.9995f, std::sqrt(std::max<float>(0.0f, std::min<float>(1.0f, float(fHslider3)))));
		float fSlow6 = std::sqrt(std::min<float>(1.0f, 0.2f / std::max<float>(1e-06f, fSlow5)));
		float fSlow7 = 0.7853982f * std::max<float>(0.0f, std::min<float>(1.0f, float(fHslider4)));
		float fSlow8 = std::sin(fSlow7);
		float fSlow9 = std::cos(fSlow7);
		float fSlow10 = 1.0f - 0.35355338f * Ffl_super_faustpower3_f(std::max<float>(0.0f, std::min<float>(1.0f, float(fHslider5))));
		float fSlow11 = 0.001f * fSlow3 * fSlow10;
		float fSlow12 = 0.001f * fSlow3 * Ffl_super_faustpower2_f(fSlow10);
		float fSlow13 = 0.001f * fSlow3 * Ffl_super_faustpower3_f(fSlow10);
		float fSlow14 = 0.001f * fSlow3 * Ffl_super_faustpower4_f(fSlow10);
		float fSlow15 = 0.001f * fSlow3 * Ffl_super_faustpower5_f(fSlow10);
		float fSlow16 = 0.001f * fSlow3 * Ffl_super_faustpower6_f(fSlow10);
		float fSlow17 = 0.001f * fSlow3 * Ffl_super_faustpower7_f(fSlow10);
		float fSlow18 = 0.001f * fSlow3 * Ffl_super_faustpower8_f(fSlow10);
		float fSlow19 = 0.001f * fSlow3 * std::pow(fSlow10, 9.0f);
		float fSlow20 = 0.001f * fSlow3 * std::pow(fSlow10, 1e+01f);
		float fSlow21 = 0.001f * fSlow3 * std::pow(fSlow10, 11.0f);
		float fSlow22 = 0.001f * fSlow3 * std::pow(fSlow10, 12.0f);
		float fSlow23 = 0.001f * fSlow3 * std::pow(fSlow10, 13.0f);
		float fSlow24 = 0.001f * fSlow3 * std::pow(fSlow10, 14.0f);
		float fSlow25 = 0.001f * fSlow3 * std::pow(fSlow10, 15.0f);
		float fSlow26 = std::exp(-(fConst7 * std::max<float>(1e+01f, std::min<float>(2e+03f, float(fHslider6)))));
		float fSlow27 = std::exp(-(fConst7 * std::max<float>(2e+02f, std::min<float>(2e+04f, float(fHslider7)))));
		float fSlow28 = 1.0f - fSlow27;
		float fSlow29 = 0.7853982f * (1.0f - std::max<float>(-1.0f, std::min<float>(1.0f, float(fHslider8))));
		float fSlow30 = std::sin(fSlow29);
		float fSlow31 = std::cos(fSlow29);
		float fSlow32 = 1.5707964f * std::max<float>(0.0f, std::min<float>(1.0f, float(fHslider9)));
		float fSlow33 = std::sin(fSlow32);
		float fSlow34 = std::cos(fSlow32);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iRec21[0] = (iSlow0 + iRec21[1]) % 1073741824;
			float fTemp0 = 5.8516725e-09f * float(iRec21[0]);
			float fTemp1 = std::sin(fTemp0) - fRec19[1];
			fRec19[0] = fRec19[1] + fConst5 * fTemp1;
			float fRec20 = fRec19[1] + fConst4 * fTemp1;
			float fTemp2 = fSlow2 * fRec20;
			float fTemp3 = std::max<float>(2.0f, std::min<float>(fConst1, fConst0 * (fSlow4 + fTemp2) + 32.0f));
			int iTemp4 = int(fTemp3 + -0.49999f);
			float fTemp5 = float(iTemp4);
			float fTemp6 = float(input0[i0]);
			fVec0[0] = fTemp6;
			float fTemp7 = fSlow6 * fVec0[1];
			float fTemp8 = fSlow9 * fRec16[1] - fSlow8 * fRec17[1];
			float fTemp9 = fSlow9 * fRec14[1] - fSlow8 * fRec15[1];
			float fTemp10 = fSlow9 * fTemp9 - fSlow8 * fTemp8;
			float fTemp11 = fSlow9 * fRec12[1] - fSlow8 * fRec13[1];
			float fTemp12 = fSlow9 * fRec10[1] - fSlow8 * fRec11[1];
			float fTemp13 = fSlow9 * fTemp12 - fSlow8 * fTemp11;
			float fTemp14 = fSlow9 * fTemp13 - fSlow8 * fTemp10;
			float fTemp15 = fSlow9 * fRec8[1] - fSlow8 * fRec9[1];
			float fTemp16 = fSlow9 * fRec6[1] - fSlow8 * fRec7[1];
			float fTemp17 = fSlow9 * fTemp16 - fSlow8 * fTemp15;
			float fTemp18 = fSlow9 * fRec4[1] - fSlow8 * fRec5[1];
			float fTemp19 = fSlow9 * fRec2[1] - fSlow8 * fRec3[1];
			float fTemp20 = fSlow9 * fTemp19 - fSlow8 * fTemp18;
			float fTemp21 = fSlow9 * fTemp20 - fSlow8 * fTemp17;
			float fTemp22 = fSlow5 * (fSlow9 * fTemp21 - fSlow8 * fTemp14) + fTemp7;
			fVec1[IOTA0 & 524287] = fTemp22;
			fRec18[0] = fVec1[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp4 + 1))) & 524287] - (fTemp5 + (1.0f - fTemp3)) * (fRec18[1] - fVec1[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp4))) & 524287]) / (fTemp3 + (1.0f - fTemp5));
			fRec2[0] = fRec18[0];
			float fTemp23 = std::cos(fTemp0) - fRec23[1];
			fRec23[0] = fRec23[1] + fConst5 * fTemp23;
			float fRec24 = fRec23[1] + fConst4 * fTemp23;
			float fTemp24 = 0.009623745f * fRec20;
			float fTemp25 = std::max<float>(2.0f, std::min<float>(fConst1, fConst0 * (fSlow11 + fSlow1 * (fTemp24 + 0.0039862855f * fRec24)) + 32.0f));
			int iTemp26 = int(fTemp25 + -0.49999f);
			float fTemp27 = float(iTemp26);
			float fTemp28 = float(input1[i0]);
			fVec2[0] = fTemp28;
			float fTemp29 = fSlow6 * fVec2[1];
			float fTemp30 = fSlow8 * fRec16[1] + fSlow9 * fRec17[1];
			float fTemp31 = fSlow8 * fRec14[1] + fSlow9 * fRec15[1];
			float fTemp32 = fSlow9 * fTemp31 - fSlow8 * fTemp30;
			float fTemp33 = fSlow8 * fRec12[1] + fSlow9 * fRec13[1];
			float fTemp34 = fSlow8 * fRec10[1] + fSlow9 * fRec11[1];
			float fTemp35 = fSlow9 * fTemp34 - fSlow8 * fTemp33;
			float fTemp36 = fSlow9 * fTemp35 - fSlow8 * fTemp32;
			float fTemp37 = fSlow8 * fRec8[1] + fSlow9 * fRec9[1];
			float fTemp38 = fSlow8 * fRec6[1] + fSlow9 * fRec7[1];
			float fTemp39 = fSlow9 * fTemp38 - fSlow8 * fTemp37;
			float fTemp40 = fSlow8 * fRec4[1] + fSlow9 * fRec5[1];
			float fTemp41 = fSlow8 * fRec2[1] + fSlow9 * fRec3[1];
			float fTemp42 = fSlow9 * fTemp41 - fSlow8 * fTemp40;
			float fTemp43 = fSlow9 * fTemp42 - fSlow8 * fTemp39;
			float fTemp44 = fSlow5 * (fSlow9 * fTemp43 - fSlow8 * fTemp36) + fTemp29;
			fVec3[IOTA0 & 524287] = fTemp44;
			fRec22[0] = fVec3[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp26 + 1))) & 524287] - (fTemp27 + (1.0f - fTemp25)) * (fRec22[1] - fVec3[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp26))) & 524287]) / (fTemp25 + (1.0f - fTemp27));
			fRec3[0] = fRec22[0];
			float fTemp45 = 0.0073656957f * fRec24;
			float fTemp46 = std::max<float>(2.0f, std::min<float>(fConst1, fConst0 * (fSlow12 + fSlow1 * (0.0073656957f * fRec20 + fTemp45)) + 32.0f));
			int iTemp47 = int(fTemp46 + -0.49999f);
			float fTemp48 = float(iTemp47);
			float fTemp49 = fSlow8 * fTemp9 + fSlow9 * fTemp8;
			float fTemp50 = fSlow8 * fTemp12 + fSlow9 * fTemp11;
			float fTemp51 = fSlow9 * fTemp50 - fSlow8 * fTemp49;
			float fTemp52 = fSlow8 * fTemp16 + fSlow9 * fTemp15;
			float fTemp53 = fSlow8 * fTemp19 + fSlow9 * fTemp18;
			float fTemp54 = fSlow9 * fTemp53 - fSlow8 * fTemp52;
			float fTemp55 = fTemp7 + fSlow5 * (fSlow9 * fTemp54 - fSlow8 * fTemp51);
			fVec4[IOTA0 & 524287] = fTemp55;
			fRec25[0] = fVec4[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp47 + 1))) & 524287] - (fTemp48 + (1.0f - fTemp46)) * (fRec25[1] - fVec4[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp47))) & 524287]) / (fTemp46 + (1.0f - fTemp48));
			fRec4[0] = fRec25[0];
			float fTemp56 = 0.009623745f * fRec24;
			float fTemp57 = std::max<float>(2.0f, std::min<float>(fConst1, fConst0 * (fSlow13 + fSlow1 * (0.0039862855f * fRec20 + fTemp56)) + 32.0f));
			int iTemp58 = int(fTemp57 + -0.49999f);
			float fTemp59 = float(iTemp58);
			float fTemp60 = fSlow8 * fTemp31 + fSlow9 * fTemp30;
			float fTemp61 = fSlow8 * fTemp34 + fSlow9 * fTemp33;
			float fTemp62 = fSlow9 * fTemp61 - fSlow8 * fTemp60;
			float fTemp63 = fSlow8 * fTemp38 + fSlow9 * fTemp37;
			float fTemp64 = fSlow8 * fTemp41 + fSlow9 * fTemp40;
			float fTemp65 = fSlow9 * fTemp64 - fSlow8 * fTemp63;
			float fTemp66 = fTemp29 + fSlow5 * (fSlow9 * fTemp65 - fSlow8 * fTemp62);
			fVec5[IOTA0 & 524287] = fTemp66;
			fRec26[0] = fVec5[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp58 + 1))) & 524287] - (fTemp59 + (1.0f - fTemp57)) * (fRec26[1] - fVec5[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp58))) & 524287]) / (fTemp57 + (1.0f - fTemp59));
			fRec5[0] = fRec26[0];
			float fTemp67 = fSlow2 * fRec24;
			float fTemp68 = std::max<float>(2.0f, std::min<float>(fConst1, fConst0 * (fSlow14 + fTemp67) + 32.0f));
			int iTemp69 = int(fTemp68 + -0.49999f);
			float fTemp70 = float(iTemp69);
			float fTemp71 = fSlow8 * fTemp13 + fSlow9 * fTemp10;
			float fTemp72 = fSlow8 * fTemp20 + fSlow9 * fTemp17;
			float fTemp73 = fTemp7 + fSlow5 * (fSlow9 * fTemp72 - fSlow8 * fTemp71);
			fVec6[IOTA0 & 524287] = fTemp73;
			fRec27[0] = fVec6[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp69 + 1))) & 524287] - (fTemp70 + (1.0f - fTemp68)) * (fRec27[1] - fVec6[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp69))) & 524287]) / (fTemp68 + (1.0f - fTemp70));
			fRec6[0] = fRec27[0];
			float fTemp74 = std::max<float>(2.0f, std::min<float>(fConst1, fConst0 * (fSlow15 + fSlow1 * (fTemp56 - 0.0039862855f * fRec20)) + 32.0f));
			int iTemp75 = int(fTemp74 + -0.49999f);
			float fTemp76 = float(iTemp75);
			float fTemp77 = fSlow8 * fTemp35 + fSlow9 * fTemp32;
			float fTemp78 = fSlow8 * fTemp42 + fSlow9 * fTemp39;
			float fTemp79 = fTemp29 + fSlow5 * (fSlow9 * fTemp78 - fSlow8 * fTemp77);
			fVec7[IOTA0 & 524287] = fTemp79;
			fRec28[0] = fVec7[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp75 + 1))) & 524287] - (fTemp76 + (1.0f - fTemp74)) * (fRec28[1] - fVec7[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp75))) & 524287]) / (fTemp74 + (1.0f - fTemp76));
			fRec7[0] = fRec28[0];
			float fTemp80 = std::max<float>(2.0f, std::min<float>(fConst1, fConst0 * (fSlow16 + fSlow1 * (0.0073656957f * fRec24 - 0.0073656957f * fRec20)) + 32.0f));
			int iTemp81 = int(fTemp80 + -0.49999f);
			float fTemp82 = float(iTemp81);
			float fTemp83 = fSlow8 * fTemp50 + fSlow9 * fTemp49;
			float fTemp84 = fSlow8 * fTemp53 + fSlow9 * fTemp52;
			float fTemp85 = fTemp7 + fSlow5 * (fSlow9 * fTemp84 - fSlow8 * fTemp83);
			fVec8[IOTA0 & 524287] = fTemp85;
			fRec29[0] = fVec8[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp81 + 1))) & 524287] - (fTemp82 + (1.0f - fTemp80)) * (fRec29[1] - fVec8[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp81))) & 524287]) / (fTemp80 + (1.0f - fTemp82));
			fRec8[0] = fRec29[0];
			float fTemp86 = std::max<float>(2.0f, std::min<float>(fConst1, fConst0 * (fSlow17 + fSlow1 * (0.0039862855f * fRec24 - fTemp24)) + 32.0f));
			int iTemp87 = int(fTemp86 + -0.49999f);
			float fTemp88 = float(iTemp87);
			float fTemp89 = fSlow8 * fTemp61 + fSlow9 * fTemp60;
			float fTemp90 = fSlow8 * fTemp64 + fSlow9 * fTemp63;
			float fTemp91 = fTemp29 + fSlow5 * (fSlow9 * fTemp90 - fSlow8 * fTemp89);
			fVec9[IOTA0 & 524287] = fTemp91;
			fRec30[0] = fVec9[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp87 + 1))) & 524287] - (fTemp88 + (1.0f - fTemp86)) * (fRec30[1] - fVec9[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp87))) & 524287]) / (fTemp86 + (1.0f - fTemp88));
			fRec9[0] = fRec30[0];
			float fTemp92 = std::max<float>(2.0f, std::min<float>(fConst1, fConst0 * (fSlow18 - fTemp2) + 32.0f));
			int iTemp93 = int(fTemp92 + -0.49999f);
			float fTemp94 = float(iTemp93);
			float fTemp95 = fTemp7 + fSlow5 * (fSlow8 * fTemp21 + fSlow9 * fTemp14);
			fVec10[IOTA0 & 524287] = fTemp95;
			fRec31[0] = fVec10[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp93 + 1))) & 524287] - (fTemp94 + (1.0f - fTemp92)) * (fRec31[1] - fVec10[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp93))) & 524287]) / (fTemp92 + (1.0f - fTemp94));
			fRec10[0] = fRec31[0];
			float fTemp96 = std::max<float>(2.0f, std::min<float>(fConst1, fConst0 * (fSlow19 - fSlow1 * (0.009623745f * fRec20 + 0.0039862855f * fRec24)) + 32.0f));
			int iTemp97 = int(fTemp96 + -0.49999f);
			float fTemp98 = float(iTemp97);
			float fTemp99 = fTemp29 + fSlow5 * (fSlow8 * fTemp43 + fSlow9 * fTemp36);
			fVec11[IOTA0 & 524287] = fTemp99;
			fRec32[0] = fVec11[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp97 + 1))) & 524287] - (fTemp98 + (1.0f - fTemp96)) * (fRec32[1] - fVec11[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp97))) & 524287]) / (fTemp96 + (1.0f - fTemp98));
			fRec11[0] = fRec32[0];
			float fTemp100 = std::max<float>(2.0f, std::min<float>(fConst1, fConst0 * (fSlow20 - fSlow1 * (fTemp45 + 0.0073656957f * fRec20)) + 32.0f));
			int iTemp101 = int(fTemp100 + -0.49999f);
			float fTemp102 = float(iTemp101);
			float fTemp103 = fTemp7 + fSlow5 * (fSlow8 * fTemp54 + fSlow9 * fTemp51);
			fVec12[IOTA0 & 524287] = fTemp103;
			fRec33[0] = fVec12[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp101 + 1))) & 524287] - (fTemp102 + (1.0f - fTemp100)) * (fRec33[1] - fVec12[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp101))) & 524287]) / (fTemp100 + (1.0f - fTemp102));
			fRec12[0] = fRec33[0];
			float fTemp104 = std::max<float>(2.0f, std::min<float>(fConst1, fConst0 * (fSlow21 - fSlow1 * (0.0039862855f * fRec20 + 0.009623745f * fRec24)) + 32.0f));
			int iTemp105 = int(fTemp104 + -0.49999f);
			float fTemp106 = float(iTemp105);
			float fTemp107 = fTemp29 + fSlow5 * (fSlow8 * fTemp65 + fSlow9 * fTemp62);
			fVec13[IOTA0 & 524287] = fTemp107;
			fRec34[0] = fVec13[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp105 + 1))) & 524287] - (fTemp106 + (1.0f - fTemp104)) * (fRec34[1] - fVec13[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp105))) & 524287]) / (fTemp104 + (1.0f - fTemp106));
			fRec13[0] = fRec34[0];
			float fTemp108 = std::max<float>(2.0f, std::min<float>(fConst1, fConst0 * (fSlow22 - fTemp67) + 32.0f));
			int iTemp109 = int(fTemp108 + -0.49999f);
			float fTemp110 = float(iTemp109);
			float fTemp111 = fTemp7 + fSlow5 * (fSlow8 * fTemp72 + fSlow9 * fTemp71);
			fVec14[IOTA0 & 524287] = fTemp111;
			fRec35[0] = fVec14[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp109 + 1))) & 524287] - (fTemp110 + (1.0f - fTemp108)) * (fRec35[1] - fVec14[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp109))) & 524287]) / (fTemp108 + (1.0f - fTemp110));
			fRec14[0] = fRec35[0];
			float fTemp112 = std::max<float>(2.0f, std::min<float>(fConst1, fConst0 * (fSlow23 + fSlow1 * (0.0039862855f * fRec20 - fTemp56)) + 32.0f));
			int iTemp113 = int(fTemp112 + -0.49999f);
			float fTemp114 = float(iTemp113);
			float fTemp115 = fTemp29 + fSlow5 * (fSlow8 * fTemp78 + fSlow9 * fTemp77);
			fVec15[IOTA0 & 524287] = fTemp115;
			fRec36[0] = fVec15[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp113 + 1))) & 524287] - (fTemp114 + (1.0f - fTemp112)) * (fRec36[1] - fVec15[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp113))) & 524287]) / (fTemp112 + (1.0f - fTemp114));
			fRec15[0] = fRec36[0];
			float fTemp116 = std::max<float>(2.0f, std::min<float>(fConst1, fConst0 * (fSlow24 + fSlow1 * (0.0073656957f * fRec20 - 0.0073656957f * fRec24)) + 32.0f));
			int iTemp117 = int(fTemp116 + -0.49999f);
			float fTemp118 = float(iTemp117);
			float fTemp119 = fTemp7 + fSlow5 * (fSlow8 * fTemp84 + fSlow9 * fTemp83);
			fVec16[IOTA0 & 524287] = fTemp119;
			fRec37[0] = fVec16[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp117 + 1))) & 524287] - (fTemp118 + (1.0f - fTemp116)) * (fRec37[1] - fVec16[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp117))) & 524287]) / (fTemp116 + (1.0f - fTemp118));
			fRec16[0] = fRec37[0];
			float fTemp120 = std::max<float>(2.0f, std::min<float>(fConst1, fConst0 * (fSlow25 + fSlow1 * (0.009623745f * fRec20 - 0.0039862855f * fRec24)) + 32.0f));
			int iTemp121 = int(fTemp120 + -0.49999f);
			float fTemp122 = float(iTemp121);
			float fTemp123 = fTemp29 + fSlow5 * (fSlow8 * fTemp90 + fSlow9 * fTemp89);
			fVec17[IOTA0 & 524287] = fTemp123;
			fRec38[0] = fVec17[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp121 + 1))) & 524287] - (fTemp122 + (1.0f - fTemp120)) * (fRec38[1] - fVec17[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp121))) & 524287]) / (fTemp120 + (1.0f - fTemp122));
			fRec17[0] = fRec38[0];
			float fTemp124 = fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0] + fRec11[0] + fRec13[0] + fRec15[0] + fRec17[0];
			fVec18[0] = fTemp124;
			fRec1[0] = fSlow26 * fRec1[1] + 0.35355338f * (fTemp124 - fVec18[1]);
			fRec0[0] = fSlow27 * fRec0[1] + fSlow28 * fRec1[0];
			float fTemp125 = fRec2[0] + fRec4[0] + fRec6[0] + fRec8[0] + fRec10[0] + fRec12[0] + fRec14[0] + fRec16[0];
			fVec19[0] = fTemp125;
			fRec40[0] = fSlow26 * fRec40[1] + 0.35355338f * (fTemp125 - fVec19[1]);
			fRec39[0] = fSlow27 * fRec39[1] + fSlow28 * fRec40[0];
			output0[i0] = FAUSTFLOAT(fSlow34 * fTemp6 + fSlow33 * (fSlow31 * fRec39[0] + fSlow30 * fRec0[0]));
			output1[i0] = FAUSTFLOAT(fSlow34 * fTemp28 + fSlow33 * (fSlow31 * fRec0[0] + fSlow30 * fRec39[0]));
			iRec21[1] = iRec21[0];
			fRec19[1] = fRec19[0];
			fVec0[1] = fVec0[0];
			IOTA0 = IOTA0 + 1;
			fRec18[1] = fRec18[0];
			fRec2[1] = fRec2[0];
			fRec23[1] = fRec23[0];
			fVec2[1] = fVec2[0];
			fRec22[1] = fRec22[0];
			fRec3[1] = fRec3[0];
			fRec25[1] = fRec25[0];
			fRec4[1] = fRec4[0];
			fRec26[1] = fRec26[0];
			fRec5[1] = fRec5[0];
			fRec27[1] = fRec27[0];
			fRec6[1] = fRec6[0];
			fRec28[1] = fRec28[0];
			fRec7[1] = fRec7[0];
			fRec29[1] = fRec29[0];
			fRec8[1] = fRec8[0];
			fRec30[1] = fRec30[0];
			fRec9[1] = fRec9[0];
			fRec31[1] = fRec31[0];
			fRec10[1] = fRec10[0];
			fRec32[1] = fRec32[0];
			fRec11[1] = fRec11[0];
			fRec33[1] = fRec33[0];
			fRec12[1] = fRec12[0];
			fRec34[1] = fRec34[0];
			fRec13[1] = fRec13[0];
			fRec35[1] = fRec35[0];
			fRec14[1] = fRec14[0];
			fRec36[1] = fRec36[0];
			fRec15[1] = fRec15[0];
			fRec37[1] = fRec37[0];
			fRec16[1] = fRec16[0];
			fRec38[1] = fRec38[0];
			fRec17[1] = fRec17[0];
			fVec18[1] = fVec18[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
			fVec19[1] = fVec19[0];
			fRec40[1] = fRec40[0];
			fRec39[1] = fRec39[0];
		}
	}
};
dsp* makeFfl_super()    { return new Ffl_super(); }

static float Ffl_comp_ff_faustpower2_f(float value) {
	return value * value;
}
class Ffl_comp_ff : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider3;
	float fRec0[2];
	FAUSTFLOAT fHslider4;
	float fRec1[2];
	FAUSTFLOAT fHslider5;
 public:
	Ffl_comp_ff() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = 1.0f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(6.0f);
		fHslider1 = FAUSTFLOAT(-24.0f);
		fHslider2 = FAUSTFLOAT(0.12f);
		fHslider3 = FAUSTFLOAT(0.008f);
		fHslider4 = FAUSTFLOAT(4.0f);
		fHslider5 = FAUSTFLOAT(6.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_comp_ff* clone() {
		return new Ffl_comp_ff();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Threshold", &fHslider1, FAUSTFLOAT(-24.0f), FAUSTFLOAT(-5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider3, FAUSTFLOAT(0.008f), FAUSTFLOAT(0.0005f), FAUSTFLOAT(0.1f), FAUSTFLOAT(9.95e-05f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider2, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00098f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Knee", &fHslider0, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Ratio", &fHslider4, FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.019f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Makeup", &fHslider5, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.024f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 0.5f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = fSlow2 + fSlow1;
		float fSlow4 = float(fHslider2);
		int iSlow5 = std::fabs(fSlow4) < 1.1920929e-07f;
		float fSlow6 = ((iSlow5) ? 0.0f : std::exp(-(fConst0 / ((iSlow5) ? 1.0f : fSlow4))));
		float fSlow7 = float(fHslider3);
		int iSlow8 = std::fabs(fSlow7) < 1.1920929e-07f;
		float fSlow9 = ((iSlow8) ? 0.0f : std::exp(-(fConst0 / ((iSlow8) ? 1.0f : fSlow7))));
		float fSlow10 = fSlow2 - fSlow1;
		float fSlow11 = 0.5f / std::max<float>(1.1920929e-07f, fSlow0);
		float fSlow12 = 1.0f - 1.0f / float(fHslider4);
		float fSlow13 = std::pow(1e+01f, 0.05f * float(fHslider5));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? fSlow9 : fSlow6);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			float fTemp3 = 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec0[0]));
			int iTemp4 = (fTemp3 > fSlow10) + (fTemp3 > fSlow3);
			float fTemp5 = fTemp3 - fSlow2;
			float fTemp6 = float(input1[i0]);
			float fTemp7 = std::fabs(fTemp6);
			float fTemp8 = ((fTemp7 > fRec1[1]) ? fSlow9 : fSlow6);
			fRec1[0] = fTemp7 * (1.0f - fTemp8) + fRec1[1] * fTemp8;
			float fTemp9 = 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec1[0]));
			int iTemp10 = (fTemp9 > fSlow10) + (fTemp9 > fSlow3);
			float fTemp11 = fTemp9 - fSlow2;
			float fTemp12 = std::pow(1e+01f, 0.05f * std::min<float>(-(fSlow12 * std::max<float>(0.0f, ((iTemp4 == 0) ? 0.0f : ((iTemp4 == 1) ? fSlow11 * Ffl_comp_ff_faustpower2_f(fSlow1 + fTemp5) : fTemp5)))), -(fSlow12 * std::max<float>(0.0f, ((iTemp10 == 0) ? 0.0f : ((iTemp10 == 1) ? fSlow11 * Ffl_comp_ff_faustpower2_f(fSlow1 + fTemp11) : fTemp11))))));
			output0[i0] = FAUSTFLOAT(fSlow13 * fTemp0 * fTemp12);
			output1[i0] = FAUSTFLOAT(fSlow13 * fTemp6 * fTemp12);
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFfl_comp_ff()    { return new Ffl_comp_ff(); }

static float Ffl_comp_fb_faustpower2_f(float value) {
	return value * value;
}
class Ffl_comp_fb : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider3;
	float fRec2[2];
	FAUSTFLOAT fHslider4;
	float fRec3[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider5;
 public:
	Ffl_comp_fb() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = 1.0f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(6.0f);
		fHslider1 = FAUSTFLOAT(-24.0f);
		fHslider2 = FAUSTFLOAT(0.15f);
		fHslider3 = FAUSTFLOAT(0.01f);
		fHslider4 = FAUSTFLOAT(4.0f);
		fHslider5 = FAUSTFLOAT(6.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec2[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec3[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec1[l3] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_comp_fb* clone() {
		return new Ffl_comp_fb();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Ratio", &fHslider4, FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.019f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Threshold", &fHslider1, FAUSTFLOAT(-24.0f), FAUSTFLOAT(-5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider3, FAUSTFLOAT(0.01f), FAUSTFLOAT(0.0005f), FAUSTFLOAT(0.1f), FAUSTFLOAT(9.95e-05f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider2, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00098f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Knee", &fHslider0, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Makeup", &fHslider5, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.024f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 0.5f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = fSlow2 + fSlow1;
		float fSlow4 = float(fHslider2);
		int iSlow5 = std::fabs(fSlow4) < 1.1920929e-07f;
		float fSlow6 = ((iSlow5) ? 0.0f : std::exp(-(fConst0 / ((iSlow5) ? 1.0f : fSlow4))));
		float fSlow7 = float(fHslider3);
		int iSlow8 = std::fabs(fSlow7) < 1.1920929e-07f;
		float fSlow9 = ((iSlow8) ? 0.0f : std::exp(-(fConst0 / ((iSlow8) ? 1.0f : fSlow7))));
		float fSlow10 = fSlow2 - fSlow1;
		float fSlow11 = 0.5f / std::max<float>(1.1920929e-07f, fSlow0);
		float fSlow12 = 1.0f - 1.0f / float(fHslider4);
		float fSlow13 = std::pow(1e+01f, 0.05f * float(fHslider5));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = std::fabs(fRec0[1]);
			float fTemp1 = ((fTemp0 > fRec2[1]) ? fSlow9 : fSlow6);
			fRec2[0] = fTemp0 * (1.0f - fTemp1) + fRec2[1] * fTemp1;
			float fTemp2 = 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec2[0]));
			int iTemp3 = (fTemp2 > fSlow10) + (fTemp2 > fSlow3);
			float fTemp4 = fTemp2 - fSlow2;
			float fTemp5 = std::fabs(fRec1[1]);
			float fTemp6 = ((fTemp5 > fRec3[1]) ? fSlow9 : fSlow6);
			fRec3[0] = fTemp5 * (1.0f - fTemp6) + fRec3[1] * fTemp6;
			float fTemp7 = 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec3[0]));
			int iTemp8 = (fTemp7 > fSlow10) + (fTemp7 > fSlow3);
			float fTemp9 = fTemp7 - fSlow2;
			float fTemp10 = std::pow(1e+01f, 0.05f * std::min<float>(-(fSlow12 * std::max<float>(0.0f, ((iTemp3 == 0) ? 0.0f : ((iTemp3 == 1) ? fSlow11 * Ffl_comp_fb_faustpower2_f(fSlow1 + fTemp4) : fTemp4)))), -(fSlow12 * std::max<float>(0.0f, ((iTemp8 == 0) ? 0.0f : ((iTemp8 == 1) ? fSlow11 * Ffl_comp_fb_faustpower2_f(fSlow1 + fTemp9) : fTemp9))))));
			fRec0[0] = float(input0[i0]) * fTemp10;
			fRec1[0] = float(input1[i0]) * fTemp10;
			output0[i0] = FAUSTFLOAT(fSlow13 * fRec0[0]);
			output1[i0] = FAUSTFLOAT(fSlow13 * fRec1[0]);
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFfl_comp_fb()    { return new Ffl_comp_fb(); }

class Ffl_1176 : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	float fVec0[2];
	float fConst3;
	float fRec1[2];
 public:
	Ffl_1176() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = std::exp(-(2.0f / fConst0));
		fConst2 = std::exp(-(1.25e+03f / fConst0));
		fConst3 = std::exp(-(2.5e+03f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(14.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec1[l2] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_1176* clone() {
		return new Ffl_1176();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Input", &fHslider0, FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(36.0f), FAUSTFLOAT(0.036f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = std::fabs(std::fabs(fSlow0 * fTemp1) + std::fabs(fSlow0 * fTemp0));
			float fTemp3 = ((fTemp2 > fRec0[1]) ? fConst2 : fConst1);
			fRec0[0] = fTemp2 * (1.0f - fTemp3) + fRec0[1] * fTemp3;
			float fTemp4 = std::max<float>(2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec0[0])) + 6.0f, 0.0f);
			fVec0[0] = fTemp4;
			fRec1[0] = fConst3 * (fRec1[1] + std::min<float>(3.4028235e+38f, 0.75f * (fTemp4 - fVec0[1])));
			float fTemp5 = std::pow(1e+01f, 0.05f * (fRec1[0] - 0.75f * fTemp4));
			output0[i0] = FAUSTFLOAT(fSlow0 * fTemp1 * fTemp5);
			output1[i0] = FAUSTFLOAT(fSlow0 * fTemp0 * fTemp5);
			fRec0[1] = fRec0[0];
			fVec0[1] = fVec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFfl_1176()    { return new Ffl_1176(); }

static float Ffl_expander_faustpower2_f(float value) {
	return value * value;
}
class Ffl_expander : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	float fVec0[2];
	float fVec1[3];
	float fVec2[7];
	float fVec3[15];
	int IOTA0;
	float fVec4[32];
	float fVec5[64];
	float fVec6[128];
	float fVec7[256];
	float fVec8[512];
	float fVec9[1024];
	float fVec10[2048];
	FAUSTFLOAT fHslider2;
	float fConst1;
	FAUSTFLOAT fHslider3;
	float fRec0[2];
	FAUSTFLOAT fHslider4;
	float fVec11[2];
	float fVec12[3];
	float fVec13[7];
	float fVec14[15];
	float fVec15[32];
	float fVec16[64];
	float fVec17[128];
	float fVec18[256];
	float fVec19[512];
	float fVec20[1024];
	float fVec21[2048];
	float fRec1[2];
 public:
	Ffl_expander() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(-3e+01f);
		fHslider1 = FAUSTFLOAT(0.05f);
		fHslider2 = FAUSTFLOAT(0.15f);
		fHslider3 = FAUSTFLOAT(0.005f);
		fHslider4 = FAUSTFLOAT(2.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 3; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 7; l2 = l2 + 1) {
			fVec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 15; l3 = l3 + 1) {
			fVec3[l3] = 0.0f;
		}
		IOTA0 = 0;
		for (int l4 = 0; l4 < 32; l4 = l4 + 1) {
			fVec4[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 64; l5 = l5 + 1) {
			fVec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 128; l6 = l6 + 1) {
			fVec6[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 256; l7 = l7 + 1) {
			fVec7[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 512; l8 = l8 + 1) {
			fVec8[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 1024; l9 = l9 + 1) {
			fVec9[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2048; l10 = l10 + 1) {
			fVec10[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec0[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec11[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 3; l13 = l13 + 1) {
			fVec12[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 7; l14 = l14 + 1) {
			fVec13[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 15; l15 = l15 + 1) {
			fVec14[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 32; l16 = l16 + 1) {
			fVec15[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 64; l17 = l17 + 1) {
			fVec16[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 128; l18 = l18 + 1) {
			fVec17[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 256; l19 = l19 + 1) {
			fVec18[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 512; l20 = l20 + 1) {
			fVec19[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 1024; l21 = l21 + 1) {
			fVec20[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2048; l22 = l22 + 1) {
			fVec21[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec1[l23] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_expander* clone() {
		return new Ffl_expander();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Strength", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Threshold", &fHslider0, FAUSTFLOAT(-3e+01f), FAUSTFLOAT(-6e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.06f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider3, FAUSTFLOAT(0.005f), FAUSTFLOAT(0.0005f), FAUSTFLOAT(0.1f), FAUSTFLOAT(9.95e-05f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Hold", &fHslider1, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0005f));
		ui_interface->declare(&fHslider2, "5", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider2, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00098f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fSlow0 + 3.0f;
		float fSlow2 = std::max<float>(1.0f, fConst0 * float(fHslider1));
		int iSlow3 = int(std::floor(fSlow2)) % 2;
		int iSlow4 = int(std::floor(0.5f * fSlow2)) % 2;
		int iSlow5 = int(std::floor(0.25f * fSlow2)) % 2;
		int iSlow6 = iSlow3 + 2 * iSlow4;
		int iSlow7 = int(std::floor(0.125f * fSlow2)) % 2;
		int iSlow8 = iSlow6 + 4 * iSlow5;
		int iSlow9 = int(std::floor(0.0625f * fSlow2)) % 2;
		int iSlow10 = iSlow8 + 8 * iSlow7;
		int iSlow11 = int(std::floor(0.03125f * fSlow2)) % 2;
		int iSlow12 = iSlow10 + 16 * iSlow9;
		int iSlow13 = int(std::floor(0.015625f * fSlow2)) % 2;
		int iSlow14 = iSlow12 + 32 * iSlow11;
		int iSlow15 = int(std::floor(0.0078125f * fSlow2)) % 2;
		int iSlow16 = iSlow14 + 64 * iSlow13;
		int iSlow17 = int(std::floor(0.00390625f * fSlow2)) % 2;
		int iSlow18 = iSlow16 + 128 * iSlow15;
		int iSlow19 = int(std::floor(0.001953125f * fSlow2)) % 2;
		int iSlow20 = iSlow18 + 256 * iSlow17;
		int iSlow21 = int(std::floor(0.0009765625f * fSlow2)) % 2;
		int iSlow22 = iSlow20 + 512 * iSlow19;
		float fSlow23 = float(fHslider2);
		int iSlow24 = std::fabs(fSlow23) < 1.1920929e-07f;
		float fSlow25 = ((iSlow24) ? 0.0f : std::exp(-(fConst1 / ((iSlow24) ? 1.0f : fSlow23))));
		float fSlow26 = float(fHslider3);
		int iSlow27 = std::fabs(fSlow26) < 1.1920929e-07f;
		float fSlow28 = ((iSlow27) ? 0.0f : std::exp(-(fConst1 / ((iSlow27) ? 1.0f : fSlow26))));
		float fSlow29 = fSlow0 + -3.0f;
		float fSlow30 = float(fHslider4);
		float fSlow31 = std::fabs(fSlow30);
		float fSlow32 = float(2 * (fSlow30 > 0.0f) + -1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = std::fabs(fTemp0);
			fVec0[0] = fTemp1;
			float fTemp2 = std::max<float>(fTemp1, fVec0[1]);
			fVec1[0] = fTemp2;
			float fTemp3 = std::max<float>(fTemp2, fVec1[2]);
			fVec2[0] = fTemp3;
			float fTemp4 = std::max<float>(fTemp3, fVec2[4]);
			fVec3[0] = fTemp4;
			float fTemp5 = std::max<float>(fTemp4, fVec3[8]);
			fVec4[IOTA0 & 31] = fTemp5;
			float fTemp6 = std::max<float>(fTemp5, fVec4[(IOTA0 - 16) & 31]);
			fVec5[IOTA0 & 63] = fTemp6;
			float fTemp7 = std::max<float>(fTemp6, fVec5[(IOTA0 - 32) & 63]);
			fVec6[IOTA0 & 127] = fTemp7;
			float fTemp8 = std::max<float>(fTemp7, fVec6[(IOTA0 - 64) & 127]);
			fVec7[IOTA0 & 255] = fTemp8;
			float fTemp9 = std::max<float>(fTemp8, fVec7[(IOTA0 - 128) & 255]);
			fVec8[IOTA0 & 511] = fTemp9;
			float fTemp10 = std::max<float>(fTemp9, fVec8[(IOTA0 - 256) & 511]);
			fVec9[IOTA0 & 1023] = fTemp10;
			fVec10[IOTA0 & 2047] = std::max<float>(fTemp10, fVec9[(IOTA0 - 512) & 1023]);
			float fTemp11 = std::max<float>(std::max<float>(std::max<float>(std::max<float>(std::max<float>(std::max<float>(std::max<float>(std::max<float>(std::max<float>(std::max<float>(((iSlow3) ? fTemp1 : -3.4028235e+38f), ((iSlow4) ? fVec1[iSlow3] : -3.4028235e+38f)), ((iSlow5) ? fVec2[iSlow6] : -3.4028235e+38f)), ((iSlow7) ? fVec3[iSlow8] : -3.4028235e+38f)), ((iSlow9) ? fVec4[(IOTA0 - iSlow10) & 31] : -3.4028235e+38f)), ((iSlow11) ? fVec5[(IOTA0 - iSlow12) & 63] : -3.4028235e+38f)), ((iSlow13) ? fVec6[(IOTA0 - iSlow14) & 127] : -3.4028235e+38f)), ((iSlow15) ? fVec7[(IOTA0 - iSlow16) & 255] : -3.4028235e+38f)), ((iSlow17) ? fVec8[(IOTA0 - iSlow18) & 511] : -3.4028235e+38f)), ((iSlow19) ? fVec9[(IOTA0 - iSlow20) & 1023] : -3.4028235e+38f)), ((iSlow21) ? fVec10[(IOTA0 - iSlow22) & 2047] : -3.4028235e+38f));
			float fTemp12 = ((fTemp11 > fRec0[1]) ? fSlow28 : fSlow25);
			fRec0[0] = fTemp11 * (1.0f - fTemp12) + fRec0[1] * fTemp12;
			float fTemp13 = 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec0[0]));
			int iTemp14 = (fTemp13 > fSlow29) + (fTemp13 > fSlow1);
			float fTemp15 = float(input1[i0]);
			float fTemp16 = std::fabs(fTemp15);
			fVec11[0] = fTemp16;
			float fTemp17 = std::max<float>(fTemp16, fVec11[1]);
			fVec12[0] = fTemp17;
			float fTemp18 = std::max<float>(fTemp17, fVec12[2]);
			fVec13[0] = fTemp18;
			float fTemp19 = std::max<float>(fTemp18, fVec13[4]);
			fVec14[0] = fTemp19;
			float fTemp20 = std::max<float>(fTemp19, fVec14[8]);
			fVec15[IOTA0 & 31] = fTemp20;
			float fTemp21 = std::max<float>(fTemp20, fVec15[(IOTA0 - 16) & 31]);
			fVec16[IOTA0 & 63] = fTemp21;
			float fTemp22 = std::max<float>(fTemp21, fVec16[(IOTA0 - 32) & 63]);
			fVec17[IOTA0 & 127] = fTemp22;
			float fTemp23 = std::max<float>(fTemp22, fVec17[(IOTA0 - 64) & 127]);
			fVec18[IOTA0 & 255] = fTemp23;
			float fTemp24 = std::max<float>(fTemp23, fVec18[(IOTA0 - 128) & 255]);
			fVec19[IOTA0 & 511] = fTemp24;
			float fTemp25 = std::max<float>(fTemp24, fVec19[(IOTA0 - 256) & 511]);
			fVec20[IOTA0 & 1023] = fTemp25;
			fVec21[IOTA0 & 2047] = std::max<float>(fTemp25, fVec20[(IOTA0 - 512) & 1023]);
			float fTemp26 = std::max<float>(std::max<float>(std::max<float>(std::max<float>(std::max<float>(std::max<float>(std::max<float>(std::max<float>(std::max<float>(std::max<float>(((iSlow3) ? fTemp16 : -3.4028235e+38f), ((iSlow4) ? fVec12[iSlow3] : -3.4028235e+38f)), ((iSlow5) ? fVec13[iSlow6] : -3.4028235e+38f)), ((iSlow7) ? fVec14[iSlow8] : -3.4028235e+38f)), ((iSlow9) ? fVec15[(IOTA0 - iSlow10) & 31] : -3.4028235e+38f)), ((iSlow11) ? fVec16[(IOTA0 - iSlow12) & 63] : -3.4028235e+38f)), ((iSlow13) ? fVec17[(IOTA0 - iSlow14) & 127] : -3.4028235e+38f)), ((iSlow15) ? fVec18[(IOTA0 - iSlow16) & 255] : -3.4028235e+38f)), ((iSlow17) ? fVec19[(IOTA0 - iSlow18) & 511] : -3.4028235e+38f)), ((iSlow19) ? fVec20[(IOTA0 - iSlow20) & 1023] : -3.4028235e+38f)), ((iSlow21) ? fVec21[(IOTA0 - iSlow22) & 2047] : -3.4028235e+38f));
			float fTemp27 = ((fTemp26 > fRec1[1]) ? fSlow28 : fSlow25);
			fRec1[0] = fTemp26 * (1.0f - fTemp27) + fRec1[1] * fTemp27;
			float fTemp28 = 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec1[0]));
			int iTemp29 = (fTemp28 > fSlow29) + (fTemp28 > fSlow1);
			float fTemp30 = std::pow(1e+01f, 0.05f * std::max<float>(fSlow32 * std::max<float>(-6e+01f, fSlow31 * ((iTemp14 == 0) ? fTemp13 - fSlow0 : ((iTemp14 == 1) ? -0.083333336f * Ffl_expander_faustpower2_f(fTemp13 + -3.0f - fSlow0) : 0.0f))), fSlow32 * std::max<float>(-6e+01f, fSlow31 * ((iTemp29 == 0) ? fTemp28 - fSlow0 : ((iTemp29 == 1) ? -0.083333336f * Ffl_expander_faustpower2_f(fTemp28 + -3.0f - fSlow0) : 0.0f)))));
			output0[i0] = FAUSTFLOAT(fTemp0 * fTemp30);
			output1[i0] = FAUSTFLOAT(fTemp15 * fTemp30);
			fVec0[1] = fVec0[0];
			fVec1[2] = fVec1[1];
			fVec1[1] = fVec1[0];
			for (int j0 = 6; j0 > 0; j0 = j0 - 1) {
				fVec2[j0] = fVec2[j0 - 1];
			}
			for (int j1 = 14; j1 > 0; j1 = j1 - 1) {
				fVec3[j1] = fVec3[j1 - 1];
			}
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
			fVec11[1] = fVec11[0];
			fVec12[2] = fVec12[1];
			fVec12[1] = fVec12[0];
			for (int j2 = 6; j2 > 0; j2 = j2 - 1) {
				fVec13[j2] = fVec13[j2 - 1];
			}
			for (int j3 = 14; j3 > 0; j3 = j3 - 1) {
				fVec14[j3] = fVec14[j3 - 1];
			}
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFfl_expander()    { return new Ffl_expander(); }

class Ffl_tapestop : public dsp {
 private:
	FAUSTFLOAT fEntry0;
	float fVec0[2];
	int iRec3[2];
	FAUSTFLOAT fHslider0;
	float fRec0[2];
	int IOTA0;
	float fVec1[131072];
	float fRec4[2];
	float fVec2[131072];
	int fSampleRate;
 public:
	Ffl_tapestop() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
	}
	virtual void instanceResetUserInterface() {
		fEntry0 = FAUSTFLOAT(1.0f);
		fHslider0 = FAUSTFLOAT(2.4e+04f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec3[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		IOTA0 = 0;
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec4[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 131072; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_tapestop* clone() {
		return new Ffl_tapestop();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Time", &fHslider0, FAUSTFLOAT(2.4e+04f), FAUSTFLOAT(4.8e+03f), FAUSTFLOAT(6e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fEntry0, "2", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Off':0;'On':1}");
		ui_interface->addNumEntry("Stop", &fEntry0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fEntry0);
		int iSlow1 = int(fSlow0);
		float fSlow2 = 1.0f / float(fHslider0);
		float fSlow3 = float(fSlow0 >= 1.0f);
		float fSlow4 = 1.0f / float(((iSlow1) ? 0 : 441));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			int iTemp0 = iSlow1 & int(1.0f - fVec0[1]);
			iRec3[0] = iRec3[1] * ((iTemp0) ? 0 : 1) + 1;
			float fTemp1 = std::max<float>(0.0f, 1.0f - fSlow2 * float(iRec3[0] + -1));
			float fTemp2 = ((iTemp0) ? 0.5f : fRec0[1]) + (1.0f - fTemp1);
			fRec0[0] = fTemp2;
			float fTemp3 = float(input0[i0]);
			fVec1[IOTA0 & 131071] = fTemp3;
			float fTemp4 = std::max<float>(fTemp2, 0.5f);
			float fTemp5 = fTemp4 + -0.499995f;
			int iTemp6 = int(std::min<float>(65538.0f, std::max<float>(-2.0f, fTemp5)));
			int iTemp7 = std::min<int>(65538, std::max<int>(0, iTemp6 + 2));
			float fTemp8 = std::floor(fTemp5);
			float fTemp9 = fTemp4 + (-1.0f - fTemp8);
			float fTemp10 = fTemp4 - fTemp8;
			float fTemp11 = fTemp10 * fTemp9;
			int iTemp12 = std::min<int>(65538, std::max<int>(0, iTemp6 + 1));
			int iTemp13 = std::min<int>(65538, std::max<int>(0, iTemp6));
			float fTemp14 = fTemp4 + (-2.0f - fTemp8);
			float fTemp15 = fSlow4 + fRec4[1];
			float fTemp16 = fRec4[1] - fSlow4;
			fRec4[0] = ((fTemp15 < fSlow3) ? fTemp15 : ((fTemp16 > fSlow3) ? fTemp16 : fSlow3));
			float fTemp17 = fRec4[0] * fTemp1;
			float fTemp18 = 1.0f - fRec4[0];
			float fRec1 = fTemp18 * (0.375f * fTemp3 + 0.75f * fVec1[(IOTA0 - 1) & 131071] - 0.125f * fVec1[(IOTA0 - 2) & 131071]) + fTemp17 * (fTemp14 * (0.5f * fVec1[(IOTA0 - iTemp13) & 131071] * fTemp9 - fTemp10 * fVec1[(IOTA0 - iTemp12) & 131071]) + 0.5f * fTemp11 * fVec1[(IOTA0 - iTemp7) & 131071]);
			float fTemp19 = float(input1[i0]);
			fVec2[IOTA0 & 131071] = fTemp19;
			float fRec2 = fTemp18 * (0.375f * fTemp19 + 0.75f * fVec2[(IOTA0 - 1) & 131071] - 0.125f * fVec2[(IOTA0 - 2) & 131071]) + fTemp17 * (fTemp14 * (0.5f * fTemp9 * fVec2[(IOTA0 - iTemp13) & 131071] - fTemp10 * fVec2[(IOTA0 - iTemp12) & 131071]) + 0.5f * fTemp11 * fVec2[(IOTA0 - iTemp7) & 131071]);
			output0[i0] = FAUSTFLOAT(fRec1);
			output1[i0] = FAUSTFLOAT(fRec2);
			fVec0[1] = fVec0[0];
			iRec3[1] = iRec3[0];
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
			fRec4[1] = fRec4[0];
		}
	}
};
dsp* makeFfl_tapestop()    { return new Ffl_tapestop(); }

static float Ffl_exciter_faustpower3_f(float value) {
	return value * value * value;
}
class Ffl_exciter : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fCheckbox0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	int fSampleRate;
	float fConst1;
	float fRec2[2];
	float fRec3[2];
	float fConst2;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fRec1[2];
	FAUSTFLOAT fHslider5;
	float fVec0[2];
	float fRec6[2];
	float fRec0[2];
	float fVec1[2];
	float fRec7[2];
	FAUSTFLOAT fHbargraph0;
	FAUSTFLOAT fHslider6;
 public:
	Ffl_exciter() {}
	virtual int getNumInputs() {
		return 1;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 3.1415927f / fConst0;
		fConst2 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fCheckbox0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(-3e+01f);
		fHslider2 = FAUSTFLOAT(5e+03f);
		fHslider3 = FAUSTFLOAT(5e+02f);
		fHslider4 = FAUSTFLOAT(5e+01f);
		fHslider5 = FAUSTFLOAT(5.0f);
		fHslider6 = FAUSTFLOAT(2e+01f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec2[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec3[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec0[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec7[l7] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_exciter* clone() {
		return new Ffl_exciter();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(0, "tooltip", "Reference:             http://en.wikipedia.org/wiki/Dynamic_range_compression");
		ui_interface->openVerticalBox("COMPRESSOR");
		ui_interface->declare(0, "0", "");
		ui_interface->openHorizontalBox("0x00");
		ui_interface->declare(&fCheckbox0, "0", "");
		ui_interface->declare(&fCheckbox0, "tooltip", "When this is checked,         the compressor has no effect");
		ui_interface->addCheckButton("Bypass", &fCheckbox0);
		ui_interface->declare(&fHbargraph0, "1", "");
		ui_interface->declare(&fHbargraph0, "tooltip", "Current gain         of the compressor in dB");
		ui_interface->declare(&fHbargraph0, "unit", "dB");
		ui_interface->addHorizontalBargraph("Compressor Gain", &fHbargraph0, FAUSTFLOAT(-5e+01f), FAUSTFLOAT(1e+01f));
		ui_interface->closeBox();
		ui_interface->declare(0, "1", "");
		ui_interface->openHorizontalBox("0x00");
		ui_interface->declare(0, "3", "");
		ui_interface->openHorizontalBox("Compression Control");
		ui_interface->declare(&fHslider5, "0", "");
		ui_interface->declare(&fHslider5, "style", "knob");
		ui_interface->declare(&fHslider5, "tooltip", "A compression Ratio     of N means that for each N dB increase in input signal level above Threshold, the     output level goes up 1 dB");
		ui_interface->addHorizontalSlider("Ratio", &fHslider5, FAUSTFLOAT(5.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "style", "knob");
		ui_interface->declare(&fHslider1, "tooltip", "When the signal level exceeds the Threshold (in dB), its level is compressed     according to the Ratio");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Threshold", &fHslider1, FAUSTFLOAT(-3e+01f), FAUSTFLOAT(-1e+02f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.1f));
		ui_interface->closeBox();
		ui_interface->declare(0, "4", "");
		ui_interface->openHorizontalBox("Compression Response");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->declare(&fHslider4, "style", "knob");
		ui_interface->declare(&fHslider4, "tooltip", "Time constant in ms (1/e smoothing time) for the compression gain to approach     (exponentially) a new lower target level (the compression `kicking in')");
		ui_interface->declare(&fHslider4, "unit", "ms");
		ui_interface->addHorizontalSlider("Attack", &fHslider4, FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "style", "knob");
		ui_interface->declare(&fHslider3, "tooltip", "Time constant in ms (1/e smoothing time) for the compression gain to approach     (exponentially) a new higher target level (the compression 'releasing')");
		ui_interface->declare(&fHslider3, "unit", "ms");
		ui_interface->addHorizontalSlider("Release", &fHslider3, FAUSTFLOAT(5e+02f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.1f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->declare(0, "tooltip", "Reference: Patent US4150253 A");
		ui_interface->openHorizontalBox("EXCITER");
		ui_interface->declare(&fHslider2, "0", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "style", "knob");
		ui_interface->declare(&fHslider2, "tooltip", "Cutoff frequency for highpassed components to be excited");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Cutoff Frequency", &fHslider2, FAUSTFLOAT(5e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(1e+04f), FAUSTFLOAT(1e+02f));
		ui_interface->declare(&fHslider6, "1", "");
		ui_interface->declare(&fHslider6, "style", "knob");
		ui_interface->declare(&fHslider6, "tooltip", "Percentage of harmonics generated");
		ui_interface->declare(&fHslider6, "unit", "percent");
		ui_interface->addHorizontalSlider("Harmonics", &fHslider6, FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.1920929e-07f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "style", "knob");
		ui_interface->declare(&fHslider0, "tooltip", "Dry/Wet mix of original signal         to excited signal");
		ui_interface->addHorizontalSlider("Mix", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 1.0f - fSlow0;
		int iSlow2 = int(float(fCheckbox0));
		float fSlow3 = float(fHslider1);
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider2), 1.5676547f)));
		float fSlow5 = fSlow4 + 1.4142135f;
		float fSlow6 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 * fSlow5 + 1.0f));
		float fSlow7 = 2.0f * fSlow6;
		float fSlow8 = 2.0f * fSlow4;
		float fSlow9 = std::max<float>(fConst2, 0.001f * float(fHslider3));
		int iSlow10 = std::fabs(fSlow9) < 1.1920929e-07f;
		float fSlow11 = ((iSlow10) ? 0.0f : std::exp(-(fConst2 / ((iSlow10) ? 1.0f : fSlow9))));
		float fSlow12 = std::max<float>(fConst2, 0.001f * float(fHslider4));
		int iSlow13 = std::fabs(fSlow12) < 1.1920929e-07f;
		float fSlow14 = ((iSlow13) ? 0.0f : std::exp(-(fConst2 / ((iSlow13) ? 1.0f : fSlow12))));
		float fSlow15 = 1.0f / std::max<float>(1.1920929e-07f, float(fHslider5)) + -1.0f;
		float fSlow16 = 0.5f * fSlow12;
		int iSlow17 = std::fabs(fSlow16) < 1.1920929e-07f;
		float fSlow18 = ((iSlow17) ? 0.0f : std::exp(-(fConst2 / ((iSlow17) ? 1.0f : fSlow16))));
		float fSlow19 = float(fHslider6);
		float fSlow20 = 0.01f * fSlow19;
		float fSlow21 = 1e+02f * (fSlow0 / fSlow19);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - (fSlow5 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fSlow7 * fTemp1;
			float fTemp2 = fRec2[1] + fSlow6 * fTemp1;
			fRec3[0] = fRec3[1] + fSlow8 * fTemp2;
			float fRec4 = fTemp2;
			float fRec5 = fRec3[1] + fSlow4 * fTemp2;
			float fTemp3 = fTemp0 - (fRec5 + 1.4142135f * fRec4);
			float fTemp4 = ((iSlow2) ? 0.0f : fTemp3);
			float fTemp5 = std::fabs(fTemp4);
			float fTemp6 = ((fTemp5 > fRec1[1]) ? fSlow14 : fSlow11);
			fRec1[0] = fTemp5 * (1.0f - fTemp6) + fRec1[1] * fTemp6;
			float fTemp7 = fSlow15 * std::max<float>(2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec1[0])) - fSlow3, 0.0f);
			fVec0[0] = fTemp7;
			fRec6[0] = fSlow18 * (fRec6[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp7));
			float fTemp8 = fTemp4 * std::pow(1e+01f, 0.05f * (fRec6[0] + fTemp7));
			float fTemp9 = std::fabs(fTemp8);
			float fTemp10 = ((fTemp9 > fRec0[1]) ? fSlow14 : fSlow11);
			fRec0[0] = fTemp9 * (1.0f - fTemp10) + fRec0[1] * fTemp10;
			float fTemp11 = fSlow15 * std::max<float>(2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec0[0])) - fSlow3, 0.0f);
			fVec1[0] = fTemp11;
			fRec7[0] = fSlow18 * (fRec7[1] + std::min<float>(3.4028235e+38f, fVec1[1] - fTemp11));
			fHbargraph0 = FAUSTFLOAT(2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::pow(1e+01f, 0.05f * (fRec7[0] + fTemp11)))));
			float fTemp12 = ((iSlow2) ? fTemp3 : fTemp8);
			float fTemp13 = fSlow20 * fTemp12;
			output0[i0] = FAUSTFLOAT(fSlow21 * (fSlow20 * fTemp12 * float(fTemp13 < 0.0f) + float((fTemp13 >= 0.0f) * (fTemp13 <= 1.0f)) * (fTemp13 - 0.33333334f * Ffl_exciter_faustpower3_f(fTemp13)) + 0.33333334f * float(2 * (fTemp13 > 1.0f))) + fSlow1 * fTemp0);
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec1[1] = fRec1[0];
			fVec0[1] = fVec0[0];
			fRec6[1] = fRec6[0];
			fRec0[1] = fRec0[0];
			fVec1[1] = fVec1[0];
			fRec7[1] = fRec7[0];
		}
	}
};
dsp* makeFfl_exciter()    { return new Ffl_exciter(); }

class Ffl_quantchordsSIG0 {
  private:
	int iVec2[2];
	int iRec1[2];
  public:
	int getNumInputsFfl_quantchordsSIG0() {
		return 0;
	}
	int getNumOutputsFfl_quantchordsSIG0() {
		return 1;
	}
	void instanceInitFfl_quantchordsSIG0(int sample_rate) {
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iVec2[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec1[l4] = 0;
		}
	}
	void fillFfl_quantchordsSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec1[0] = (iVec2[1] + iRec1[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec1[0]));
			iVec2[1] = iVec2[0];
			iRec1[1] = iRec1[0];
		}
	}
};
static Ffl_quantchordsSIG0* newFfl_quantchordsSIG0() { return (Ffl_quantchordsSIG0*)new Ffl_quantchordsSIG0(); }
static void deleteFfl_quantchordsSIG0(Ffl_quantchordsSIG0* dsp) { delete dsp; }
class Ffl_quantchordsSIG1 {
  private:
	int iRec6[2];
  public:
	int getNumInputsFfl_quantchordsSIG1() {
		return 0;
	}
	int getNumOutputsFfl_quantchordsSIG1() {
		return 1;
	}
	void instanceInitFfl_quantchordsSIG1(int sample_rate) {
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec6[l7] = 0;
		}
	}
	void fillFfl_quantchordsSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iRec6[0] = iRec6[1] + 1;
			table[i2] = 0.33988172f * std::atan(0.019550342f * float(std::max<int>(0, std::min<int>(iRec6[1], 1023))) + -1e+01f) + 0.5f;
			iRec6[1] = iRec6[0];
		}
	}
};
static Ffl_quantchordsSIG1* newFfl_quantchordsSIG1() { return (Ffl_quantchordsSIG1*)new Ffl_quantchordsSIG1(); }
static void deleteFfl_quantchordsSIG1(Ffl_quantchordsSIG1* dsp) { delete dsp; }
static float ftbl0Ffl_quantchordsSIG0[65536];
static float ftbl1Ffl_quantchordsSIG1[1024];
class Ffl_quantchords : public dsp {
 private:
	FAUSTFLOAT fVslider0;
	float fVec0[2];
	int iVec1[2];
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	int iConst5;
	int iConst6;
	int iRec4[2];
	int iRec5[2];
	FAUSTFLOAT fEntry0;
	float fConst7;
	int iRec2[2];
	int iRec3[2];
	int iRec7[2];
	int iRec8[2];
	int iRec9[2];
	int iRec10[2];
 public:
	Ffl_quantchords() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffl_quantchordsSIG0* sig0 = newFfl_quantchordsSIG0();
		sig0->instanceInitFfl_quantchordsSIG0(sample_rate);
		sig0->fillFfl_quantchordsSIG0(65536, ftbl0Ffl_quantchordsSIG0);
		Ffl_quantchordsSIG1* sig1 = newFfl_quantchordsSIG1();
		sig1->instanceInitFfl_quantchordsSIG1(sample_rate);
		sig1->fillFfl_quantchordsSIG1(1024, ftbl1Ffl_quantchordsSIG1);
		deleteFfl_quantchordsSIG0(sig0);
		deleteFfl_quantchordsSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f - 44.1f / fConst0;
		float fConst2 = 0.15f / fConst0;
		float fConst3 = 1.0737418e+09f * (fConst2 - std::rint(fConst2));
		float fConst4 = std::floor(fConst3);
		iConst5 = int(16777216.0f * (fConst3 - fConst4));
		iConst6 = int(fConst4);
		fConst7 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fVslider0 = FAUSTFLOAT(-1e+01f);
		fEntry0 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec4[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec5[l6] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec2[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec3[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec7[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec8[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec9[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec10[l13] = 0;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_quantchords* clone() {
		return new Ffl_quantchords();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("quantizedChords");
		ui_interface->addVerticalSlider("gain", &fVslider0, FAUSTFLOAT(-1e+01f), FAUSTFLOAT(-6e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fEntry0, "style", "radio{'Normal':0;'Smoothed':1;'Off':2}");
		ui_interface->addNumEntry("quantization", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fVslider0));
		float fSlow1 = float(fEntry0);
		float fSlow2 = float(fSlow1 == 2.0f);
		float fSlow3 = 1.3333334f * fSlow2;
		float fSlow4 = float(fSlow1 == 1.0f);
		float fSlow5 = float(fSlow1 == 0.0f);
		float fSlow6 = 1.5f * fSlow2;
		float fSlow7 = 2.0f * fSlow2;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iVec1[0] = 1;
			fRec0[0] = fConst1 * (fRec0[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0));
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iConst5 + iRec5[1];
			iRec4[0] = ((iTemp0) ? 0 : (iConst6 + iRec4[1] + (iTemp1 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 1e+02f * ftbl0Ffl_quantchordsSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec4[0] >> 6)), 65535))] + 3e+02f;
			float fTemp3 = std::pow(2.0f, std::floor(1.442695f * std::log(0.006666667f * fTemp2)));
			float fTemp4 = 0.006666667f * (fTemp2 / fTemp3);
			float fTemp5 = 9113.475f * (fTemp4 + -1.8877486f);
			int iTemp6 = int(fTemp5);
			float fTemp7 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp6 + -1, 1023))];
			float fTemp8 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp6 + 2, 1023))];
			float fTemp9 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp6, 1023))];
			float fTemp10 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp6 + 1, 1023))];
			float fTemp11 = fTemp5 - float(iTemp6);
			float fTemp12 = 4967.0854f * (fTemp4 + -1.6817929f);
			int iTemp13 = int(fTemp12);
			float fTemp14 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp13 + -1, 1023))];
			float fTemp15 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp13 + 2, 1023))];
			float fTemp16 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp13, 1023))];
			float fTemp17 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp13 + 1, 1023))];
			float fTemp18 = fTemp12 - float(iTemp13);
			float fTemp19 = 5575.3647f * (fTemp4 + -1.4983071f);
			int iTemp20 = int(fTemp19);
			float fTemp21 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp20 + -1, 1023))];
			float fTemp22 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp20 + 2, 1023))];
			float fTemp23 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp20, 1023))];
			float fTemp24 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp20 + 1, 1023))];
			float fTemp25 = fTemp19 - float(iTemp20);
			float fTemp26 = 6258.1353f * (fTemp4 + -1.3348398f);
			int iTemp27 = int(fTemp26);
			float fTemp28 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp27 + -1, 1023))];
			float fTemp29 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp27 + 2, 1023))];
			float fTemp30 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp27, 1023))];
			float fTemp31 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp27 + 1, 1023))];
			float fTemp32 = fTemp26 - float(iTemp27);
			float fTemp33 = 13654.783f * (fTemp4 + -1.2599211f);
			int iTemp34 = int(fTemp33);
			float fTemp35 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp34 + -1, 1023))];
			float fTemp36 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp34 + 2, 1023))];
			float fTemp37 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp34, 1023))];
			float fTemp38 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp34 + 1, 1023))];
			float fTemp39 = fTemp33 - float(iTemp34);
			float fTemp40 = 7442.219f * (fTemp4 + -1.122462f);
			int iTemp41 = int(fTemp40);
			float fTemp42 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp41 + -1, 1023))];
			float fTemp43 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp41 + 2, 1023))];
			float fTemp44 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp41, 1023))];
			float fTemp45 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp41 + 1, 1023))];
			float fTemp46 = fTemp40 - float(iTemp41);
			float fTemp47 = 8353.608f * (fTemp4 + -1.0f);
			int iTemp48 = int(fTemp47);
			float fTemp49 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp48 + -1, 1023))];
			float fTemp50 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp48 + 2, 1023))];
			float fTemp51 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp48, 1023))];
			float fTemp52 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp48 + 1, 1023))];
			float fTemp53 = fTemp47 - float(iTemp48);
			float fTemp54 = fConst7 * (2e+02f * fTemp3 * (fSlow5 * ((fTemp4 < 1.8877486f) ? ((fTemp4 < 1.6817929f) ? ((fTemp4 < 1.4983071f) ? ((fTemp4 < 1.3348398f) ? ((fTemp4 < 1.2599211f) ? ((fTemp4 < 1.122462f) ? 1.0f : 1.122462f) : 1.2599211f) : 1.3348398f) : 1.4983071f) : 1.6817929f) : 1.8877486f) + fSlow4 * ((fTemp4 <= 1.8877486f) ? ((fTemp4 <= 1.6817929f) ? ((fTemp4 <= 1.4983071f) ? ((fTemp4 <= 1.3348398f) ? ((fTemp4 <= 1.2599211f) ? ((fTemp4 <= 1.122462f) ? 0.12246205f * (fTemp51 + 0.5f * fTemp53 * (fTemp52 + fTemp53 * (2.0f * fTemp49 + 4.0f * fTemp52 + fTemp53 * (fTemp50 + 3.0f * (fTemp51 - fTemp52) - fTemp49) - (5.0f * fTemp51 + fTemp50)) - fTemp49)) + 1.0f : 0.137459f * (fTemp44 + 0.5f * fTemp46 * (fTemp45 + fTemp46 * (2.0f * fTemp42 + 4.0f * fTemp45 + fTemp46 * (fTemp43 + 3.0f * (fTemp44 - fTemp45) - fTemp42) - (5.0f * fTemp44 + fTemp43)) - fTemp42)) + 1.122462f) : 0.07491881f * (fTemp37 + 0.5f * fTemp39 * (fTemp38 + fTemp39 * (2.0f * fTemp35 + 4.0f * fTemp38 + fTemp39 * (fTemp36 + 3.0f * (fTemp37 - fTemp38) - fTemp35) - (5.0f * fTemp37 + fTemp36)) - fTemp35)) + 1.2599211f) : 0.16346723f * (fTemp30 + 0.5f * fTemp32 * (fTemp31 + fTemp32 * (2.0f * fTemp28 + 4.0f * fTemp31 + fTemp32 * (fTemp29 + 3.0f * (fTemp30 - fTemp31) - fTemp28) - (5.0f * fTemp30 + fTemp29)) - fTemp28)) + 1.3348398f) : 0.18348575f * (fTemp23 + 0.5f * fTemp25 * (fTemp24 + fTemp25 * (2.0f * fTemp21 + 4.0f * fTemp24 + fTemp25 * (fTemp22 + 3.0f * (fTemp23 - fTemp24) - fTemp21) - (5.0f * fTemp23 + fTemp22)) - fTemp21)) + 1.4983071f) : 0.20595579f * (fTemp16 + 0.5f * fTemp18 * (fTemp17 + fTemp18 * (2.0f * fTemp14 + 4.0f * fTemp17 + fTemp18 * (fTemp15 + 3.0f * (fTemp16 - fTemp17) - fTemp14) - (5.0f * fTemp16 + fTemp15)) - fTemp14)) + 1.6817929f) : 0.11225137f * (fTemp9 + 0.5f * fTemp11 * (fTemp10 + fTemp11 * (2.0f * fTemp7 + 4.0f * fTemp10 + fTemp11 * (fTemp8 + 3.0f * (fTemp9 - fTemp10) - fTemp7) - (5.0f * fTemp9 + fTemp8)) - fTemp7)) + 1.8877486f)) + fSlow3 * fTemp2);
			float fTemp55 = 1.0737418e+09f * (fTemp54 - std::rint(fTemp54));
			float fTemp56 = std::floor(fTemp55);
			int iTemp57 = iRec3[1] + int(16777216.0f * (fTemp55 - fTemp56));
			iRec2[0] = ((iTemp0) ? 0 : (iRec2[1] + int(fTemp56) + (iTemp57 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp0) ? 0 : iTemp57 & 16777215);
			float fTemp58 = std::pow(2.0f, std::floor(1.442695f * std::log(0.0075f * fTemp2)));
			float fTemp59 = 0.0075f * (fTemp2 / fTemp58);
			float fTemp60 = 9113.475f * (fTemp59 + -1.8877486f);
			int iTemp61 = int(fTemp60);
			float fTemp62 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp61 + -1, 1023))];
			float fTemp63 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp61 + 2, 1023))];
			float fTemp64 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp61, 1023))];
			float fTemp65 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp61 + 1, 1023))];
			float fTemp66 = fTemp60 - float(iTemp61);
			float fTemp67 = 4967.0854f * (fTemp59 + -1.6817929f);
			int iTemp68 = int(fTemp67);
			float fTemp69 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp68 + -1, 1023))];
			float fTemp70 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp68 + 2, 1023))];
			float fTemp71 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp68, 1023))];
			float fTemp72 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp68 + 1, 1023))];
			float fTemp73 = fTemp67 - float(iTemp68);
			float fTemp74 = 5575.3647f * (fTemp59 + -1.4983071f);
			int iTemp75 = int(fTemp74);
			float fTemp76 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp75 + -1, 1023))];
			float fTemp77 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp75 + 2, 1023))];
			float fTemp78 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp75, 1023))];
			float fTemp79 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp75 + 1, 1023))];
			float fTemp80 = fTemp74 - float(iTemp75);
			float fTemp81 = 6258.1353f * (fTemp59 + -1.3348398f);
			int iTemp82 = int(fTemp81);
			float fTemp83 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp82 + -1, 1023))];
			float fTemp84 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp82 + 2, 1023))];
			float fTemp85 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp82, 1023))];
			float fTemp86 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp82 + 1, 1023))];
			float fTemp87 = fTemp81 - float(iTemp82);
			float fTemp88 = 13654.783f * (fTemp59 + -1.2599211f);
			int iTemp89 = int(fTemp88);
			float fTemp90 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp89 + -1, 1023))];
			float fTemp91 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp89 + 2, 1023))];
			float fTemp92 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp89, 1023))];
			float fTemp93 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp89 + 1, 1023))];
			float fTemp94 = fTemp88 - float(iTemp89);
			float fTemp95 = 7442.219f * (fTemp59 + -1.122462f);
			int iTemp96 = int(fTemp95);
			float fTemp97 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp96 + -1, 1023))];
			float fTemp98 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp96 + 2, 1023))];
			float fTemp99 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp96, 1023))];
			float fTemp100 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp96 + 1, 1023))];
			float fTemp101 = fTemp95 - float(iTemp96);
			float fTemp102 = 8353.608f * (fTemp59 + -1.0f);
			int iTemp103 = int(fTemp102);
			float fTemp104 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp103 + -1, 1023))];
			float fTemp105 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp103 + 2, 1023))];
			float fTemp106 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp103, 1023))];
			float fTemp107 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp103 + 1, 1023))];
			float fTemp108 = fTemp102 - float(iTemp103);
			float fTemp109 = fConst7 * (2e+02f * fTemp58 * (fSlow5 * ((fTemp59 < 1.8877486f) ? ((fTemp59 < 1.6817929f) ? ((fTemp59 < 1.4983071f) ? ((fTemp59 < 1.3348398f) ? ((fTemp59 < 1.2599211f) ? ((fTemp59 < 1.122462f) ? 1.0f : 1.122462f) : 1.2599211f) : 1.3348398f) : 1.4983071f) : 1.6817929f) : 1.8877486f) + fSlow4 * ((fTemp59 <= 1.8877486f) ? ((fTemp59 <= 1.6817929f) ? ((fTemp59 <= 1.4983071f) ? ((fTemp59 <= 1.3348398f) ? ((fTemp59 <= 1.2599211f) ? ((fTemp59 <= 1.122462f) ? 0.12246205f * (fTemp106 + 0.5f * fTemp108 * (fTemp107 + fTemp108 * (2.0f * fTemp104 + 4.0f * fTemp107 + fTemp108 * (fTemp105 + 3.0f * (fTemp106 - fTemp107) - fTemp104) - (5.0f * fTemp106 + fTemp105)) - fTemp104)) + 1.0f : 0.137459f * (fTemp99 + 0.5f * fTemp101 * (fTemp100 + fTemp101 * (2.0f * fTemp97 + 4.0f * fTemp100 + fTemp101 * (fTemp98 + 3.0f * (fTemp99 - fTemp100) - fTemp97) - (5.0f * fTemp99 + fTemp98)) - fTemp97)) + 1.122462f) : 0.07491881f * (fTemp92 + 0.5f * fTemp94 * (fTemp93 + fTemp94 * (2.0f * fTemp90 + 4.0f * fTemp93 + fTemp94 * (fTemp91 + 3.0f * (fTemp92 - fTemp93) - fTemp90) - (5.0f * fTemp92 + fTemp91)) - fTemp90)) + 1.2599211f) : 0.16346723f * (fTemp85 + 0.5f * fTemp87 * (fTemp86 + fTemp87 * (2.0f * fTemp83 + 4.0f * fTemp86 + fTemp87 * (fTemp84 + 3.0f * (fTemp85 - fTemp86) - fTemp83) - (5.0f * fTemp85 + fTemp84)) - fTemp83)) + 1.3348398f) : 0.18348575f * (fTemp78 + 0.5f * fTemp80 * (fTemp79 + fTemp80 * (2.0f * fTemp76 + 4.0f * fTemp79 + fTemp80 * (fTemp77 + 3.0f * (fTemp78 - fTemp79) - fTemp76) - (5.0f * fTemp78 + fTemp77)) - fTemp76)) + 1.4983071f) : 0.20595579f * (fTemp71 + 0.5f * fTemp73 * (fTemp72 + fTemp73 * (2.0f * fTemp69 + 4.0f * fTemp72 + fTemp73 * (fTemp70 + 3.0f * (fTemp71 - fTemp72) - fTemp69) - (5.0f * fTemp71 + fTemp70)) - fTemp69)) + 1.6817929f) : 0.11225137f * (fTemp64 + 0.5f * fTemp66 * (fTemp65 + fTemp66 * (2.0f * fTemp62 + 4.0f * fTemp65 + fTemp66 * (fTemp63 + 3.0f * (fTemp64 - fTemp65) - fTemp62) - (5.0f * fTemp64 + fTemp63)) - fTemp62)) + 1.8877486f)) + fSlow6 * fTemp2);
			float fTemp110 = 1.0737418e+09f * (fTemp109 - std::rint(fTemp109));
			float fTemp111 = std::floor(fTemp110);
			int iTemp112 = iRec8[1] + int(16777216.0f * (fTemp110 - fTemp111));
			iRec7[0] = ((iTemp0) ? 0 : (iRec7[1] + int(fTemp111) + (iTemp112 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp0) ? 0 : iTemp112 & 16777215);
			float fTemp113 = std::pow(2.0f, std::floor(1.442695f * std::log(0.01f * fTemp2)));
			float fTemp114 = 0.01f * (fTemp2 / fTemp113);
			float fTemp115 = 9113.475f * (fTemp114 + -1.8877486f);
			int iTemp116 = int(fTemp115);
			float fTemp117 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp116 + -1, 1023))];
			float fTemp118 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp116 + 2, 1023))];
			float fTemp119 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp116, 1023))];
			float fTemp120 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp116 + 1, 1023))];
			float fTemp121 = fTemp115 - float(iTemp116);
			float fTemp122 = 4967.0854f * (fTemp114 + -1.6817929f);
			int iTemp123 = int(fTemp122);
			float fTemp124 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp123 + -1, 1023))];
			float fTemp125 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp123 + 2, 1023))];
			float fTemp126 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp123, 1023))];
			float fTemp127 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp123 + 1, 1023))];
			float fTemp128 = fTemp122 - float(iTemp123);
			float fTemp129 = 5575.3647f * (fTemp114 + -1.4983071f);
			int iTemp130 = int(fTemp129);
			float fTemp131 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp130 + -1, 1023))];
			float fTemp132 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp130 + 2, 1023))];
			float fTemp133 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp130, 1023))];
			float fTemp134 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp130 + 1, 1023))];
			float fTemp135 = fTemp129 - float(iTemp130);
			float fTemp136 = 6258.1353f * (fTemp114 + -1.3348398f);
			int iTemp137 = int(fTemp136);
			float fTemp138 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp137 + -1, 1023))];
			float fTemp139 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp137 + 2, 1023))];
			float fTemp140 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp137, 1023))];
			float fTemp141 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp137 + 1, 1023))];
			float fTemp142 = fTemp136 - float(iTemp137);
			float fTemp143 = 13654.783f * (fTemp114 + -1.2599211f);
			int iTemp144 = int(fTemp143);
			float fTemp145 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp144 + -1, 1023))];
			float fTemp146 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp144 + 2, 1023))];
			float fTemp147 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp144, 1023))];
			float fTemp148 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp144 + 1, 1023))];
			float fTemp149 = fTemp143 - float(iTemp144);
			float fTemp150 = 7442.219f * (fTemp114 + -1.122462f);
			int iTemp151 = int(fTemp150);
			float fTemp152 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp151 + -1, 1023))];
			float fTemp153 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp151 + 2, 1023))];
			float fTemp154 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp151, 1023))];
			float fTemp155 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp151 + 1, 1023))];
			float fTemp156 = fTemp150 - float(iTemp151);
			float fTemp157 = 8353.608f * (fTemp114 + -1.0f);
			int iTemp158 = int(fTemp157);
			float fTemp159 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp158 + -1, 1023))];
			float fTemp160 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp158 + 2, 1023))];
			float fTemp161 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp158, 1023))];
			float fTemp162 = ftbl1Ffl_quantchordsSIG1[std::max<int>(0, std::min<int>(iTemp158 + 1, 1023))];
			float fTemp163 = fTemp157 - float(iTemp158);
			float fTemp164 = fConst7 * (2e+02f * fTemp113 * (fSlow5 * ((fTemp114 < 1.8877486f) ? ((fTemp114 < 1.6817929f) ? ((fTemp114 < 1.4983071f) ? ((fTemp114 < 1.3348398f) ? ((fTemp114 < 1.2599211f) ? ((fTemp114 < 1.122462f) ? 1.0f : 1.122462f) : 1.2599211f) : 1.3348398f) : 1.4983071f) : 1.6817929f) : 1.8877486f) + fSlow4 * ((fTemp114 <= 1.8877486f) ? ((fTemp114 <= 1.6817929f) ? ((fTemp114 <= 1.4983071f) ? ((fTemp114 <= 1.3348398f) ? ((fTemp114 <= 1.2599211f) ? ((fTemp114 <= 1.122462f) ? 0.12246205f * (fTemp161 + 0.5f * fTemp163 * (fTemp162 + fTemp163 * (2.0f * fTemp159 + 4.0f * fTemp162 + fTemp163 * (fTemp160 + 3.0f * (fTemp161 - fTemp162) - fTemp159) - (5.0f * fTemp161 + fTemp160)) - fTemp159)) + 1.0f : 0.137459f * (fTemp154 + 0.5f * fTemp156 * (fTemp155 + fTemp156 * (2.0f * fTemp152 + 4.0f * fTemp155 + fTemp156 * (fTemp153 + 3.0f * (fTemp154 - fTemp155) - fTemp152) - (5.0f * fTemp154 + fTemp153)) - fTemp152)) + 1.122462f) : 0.07491881f * (fTemp147 + 0.5f * fTemp149 * (fTemp148 + fTemp149 * (2.0f * fTemp145 + 4.0f * fTemp148 + fTemp149 * (fTemp146 + 3.0f * (fTemp147 - fTemp148) - fTemp145) - (5.0f * fTemp147 + fTemp146)) - fTemp145)) + 1.2599211f) : 0.16346723f * (fTemp140 + 0.5f * fTemp142 * (fTemp141 + fTemp142 * (2.0f * fTemp138 + 4.0f * fTemp141 + fTemp142 * (fTemp139 + 3.0f * (fTemp140 - fTemp141) - fTemp138) - (5.0f * fTemp140 + fTemp139)) - fTemp138)) + 1.3348398f) : 0.18348575f * (fTemp133 + 0.5f * fTemp135 * (fTemp134 + fTemp135 * (2.0f * fTemp131 + 4.0f * fTemp134 + fTemp135 * (fTemp132 + 3.0f * (fTemp133 - fTemp134) - fTemp131) - (5.0f * fTemp133 + fTemp132)) - fTemp131)) + 1.4983071f) : 0.20595579f * (fTemp126 + 0.5f * fTemp128 * (fTemp127 + fTemp128 * (2.0f * fTemp124 + 4.0f * fTemp127 + fTemp128 * (fTemp125 + 3.0f * (fTemp126 - fTemp127) - fTemp124) - (5.0f * fTemp126 + fTemp125)) - fTemp124)) + 1.6817929f) : 0.11225137f * (fTemp119 + 0.5f * fTemp121 * (fTemp120 + fTemp121 * (2.0f * fTemp117 + 4.0f * fTemp120 + fTemp121 * (fTemp118 + 3.0f * (fTemp119 - fTemp120) - fTemp117) - (5.0f * fTemp119 + fTemp118)) - fTemp117)) + 1.8877486f)) + fSlow7 * fTemp2);
			float fTemp165 = 1.0737418e+09f * (fTemp164 - std::rint(fTemp164));
			float fTemp166 = std::floor(fTemp165);
			int iTemp167 = iRec10[1] + int(16777216.0f * (fTemp165 - fTemp166));
			iRec9[0] = ((iTemp0) ? 0 : (iRec9[1] + int(fTemp166) + (iTemp167 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp0) ? 0 : iTemp167 & 16777215);
			float fTemp168 = 0.33333334f * (ftbl0Ffl_quantchordsSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec9[0] >> 6)), 65535))] + ftbl0Ffl_quantchordsSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec7[0] >> 6)), 65535))] + ftbl0Ffl_quantchordsSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec2[0] >> 6)), 65535))]) * (fSlow0 + fRec0[0]);
			output0[i0] = FAUSTFLOAT(fTemp168);
			output1[i0] = FAUSTFLOAT(fTemp168);
			fVec0[1] = fVec0[0];
			iVec1[1] = iVec1[0];
			fRec0[1] = fRec0[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
		}
	}
};
dsp* makeFfl_quantchords()    { return new Ffl_quantchords(); }

class Ffl_tapiir : public dsp {
 private:
	FAUSTFLOAT fVslider0;
	FAUSTFLOAT fVslider1;
	FAUSTFLOAT fVslider2;
	FAUSTFLOAT fVslider3;
	FAUSTFLOAT fVslider4;
	FAUSTFLOAT fVslider5;
	FAUSTFLOAT fVslider6;
	FAUSTFLOAT fVslider7;
	FAUSTFLOAT fVslider8;
	FAUSTFLOAT fVslider9;
	FAUSTFLOAT fVslider10;
	int IOTA0;
	float fVec0[1048576];
	FAUSTFLOAT fVslider11;
	int fSampleRate;
	float fConst0;
	float fRec0[2];
	FAUSTFLOAT fVslider12;
	FAUSTFLOAT fVslider13;
	FAUSTFLOAT fVslider14;
	FAUSTFLOAT fVslider15;
	FAUSTFLOAT fVslider16;
	FAUSTFLOAT fVslider17;
	FAUSTFLOAT fVslider18;
	FAUSTFLOAT fVslider19;
	FAUSTFLOAT fVslider20;
	float fVec1[1048576];
	FAUSTFLOAT fVslider21;
	float fRec1[2];
	FAUSTFLOAT fVslider22;
	FAUSTFLOAT fVslider23;
	FAUSTFLOAT fVslider24;
	FAUSTFLOAT fVslider25;
	FAUSTFLOAT fVslider26;
	FAUSTFLOAT fVslider27;
	FAUSTFLOAT fVslider28;
	FAUSTFLOAT fVslider29;
	FAUSTFLOAT fVslider30;
	float fVec2[1048576];
	FAUSTFLOAT fVslider31;
	float fRec2[2];
	FAUSTFLOAT fVslider32;
	FAUSTFLOAT fVslider33;
	FAUSTFLOAT fVslider34;
	FAUSTFLOAT fVslider35;
	FAUSTFLOAT fVslider36;
	FAUSTFLOAT fVslider37;
	FAUSTFLOAT fVslider38;
	FAUSTFLOAT fVslider39;
	FAUSTFLOAT fVslider40;
	float fVec3[1048576];
	FAUSTFLOAT fVslider41;
	float fRec3[2];
	FAUSTFLOAT fVslider42;
	FAUSTFLOAT fVslider43;
	FAUSTFLOAT fVslider44;
	FAUSTFLOAT fVslider45;
	FAUSTFLOAT fVslider46;
	FAUSTFLOAT fVslider47;
	FAUSTFLOAT fVslider48;
	FAUSTFLOAT fVslider49;
	FAUSTFLOAT fVslider50;
	float fVec4[1048576];
	FAUSTFLOAT fVslider51;
	float fRec4[2];
	FAUSTFLOAT fVslider52;
	FAUSTFLOAT fVslider53;
	FAUSTFLOAT fVslider54;
	FAUSTFLOAT fVslider55;
	FAUSTFLOAT fVslider56;
	FAUSTFLOAT fVslider57;
	FAUSTFLOAT fVslider58;
	FAUSTFLOAT fVslider59;
	FAUSTFLOAT fVslider60;
	float fVec5[1048576];
	FAUSTFLOAT fVslider61;
	float fRec5[2];
	FAUSTFLOAT fVslider62;
	FAUSTFLOAT fVslider63;
	FAUSTFLOAT fVslider64;
	FAUSTFLOAT fVslider65;
	FAUSTFLOAT fVslider66;
	FAUSTFLOAT fVslider67;
	FAUSTFLOAT fVslider68;
	FAUSTFLOAT fVslider69;
	FAUSTFLOAT fVslider70;
	FAUSTFLOAT fVslider71;
	FAUSTFLOAT fVslider72;
	FAUSTFLOAT fVslider73;
	FAUSTFLOAT fVslider74;
	FAUSTFLOAT fVslider75;
	FAUSTFLOAT fVslider76;
	FAUSTFLOAT fVslider77;
 public:
	Ffl_tapiir() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
	}
	virtual void instanceResetUserInterface() {
		fVslider0 = FAUSTFLOAT(1.0f);
		fVslider1 = FAUSTFLOAT(1.0f);
		fVslider2 = FAUSTFLOAT(1.0f);
		fVslider3 = FAUSTFLOAT(1.0f);
		fVslider4 = FAUSTFLOAT(0.0f);
		fVslider5 = FAUSTFLOAT(0.0f);
		fVslider6 = FAUSTFLOAT(0.0f);
		fVslider7 = FAUSTFLOAT(0.0f);
		fVslider8 = FAUSTFLOAT(0.0f);
		fVslider9 = FAUSTFLOAT(0.0f);
		fVslider10 = FAUSTFLOAT(1.0f);
		fVslider11 = FAUSTFLOAT(0.0f);
		fVslider12 = FAUSTFLOAT(1.0f);
		fVslider13 = FAUSTFLOAT(1.0f);
		fVslider14 = FAUSTFLOAT(0.0f);
		fVslider15 = FAUSTFLOAT(0.0f);
		fVslider16 = FAUSTFLOAT(0.0f);
		fVslider17 = FAUSTFLOAT(0.0f);
		fVslider18 = FAUSTFLOAT(0.0f);
		fVslider19 = FAUSTFLOAT(0.0f);
		fVslider20 = FAUSTFLOAT(1.0f);
		fVslider21 = FAUSTFLOAT(0.0f);
		fVslider22 = FAUSTFLOAT(1.0f);
		fVslider23 = FAUSTFLOAT(1.0f);
		fVslider24 = FAUSTFLOAT(0.0f);
		fVslider25 = FAUSTFLOAT(0.0f);
		fVslider26 = FAUSTFLOAT(0.0f);
		fVslider27 = FAUSTFLOAT(0.0f);
		fVslider28 = FAUSTFLOAT(0.0f);
		fVslider29 = FAUSTFLOAT(0.0f);
		fVslider30 = FAUSTFLOAT(1.0f);
		fVslider31 = FAUSTFLOAT(0.0f);
		fVslider32 = FAUSTFLOAT(1.0f);
		fVslider33 = FAUSTFLOAT(1.0f);
		fVslider34 = FAUSTFLOAT(0.0f);
		fVslider35 = FAUSTFLOAT(0.0f);
		fVslider36 = FAUSTFLOAT(0.0f);
		fVslider37 = FAUSTFLOAT(0.0f);
		fVslider38 = FAUSTFLOAT(0.0f);
		fVslider39 = FAUSTFLOAT(0.0f);
		fVslider40 = FAUSTFLOAT(1.0f);
		fVslider41 = FAUSTFLOAT(0.0f);
		fVslider42 = FAUSTFLOAT(1.0f);
		fVslider43 = FAUSTFLOAT(1.0f);
		fVslider44 = FAUSTFLOAT(0.0f);
		fVslider45 = FAUSTFLOAT(0.0f);
		fVslider46 = FAUSTFLOAT(0.0f);
		fVslider47 = FAUSTFLOAT(0.0f);
		fVslider48 = FAUSTFLOAT(0.0f);
		fVslider49 = FAUSTFLOAT(0.0f);
		fVslider50 = FAUSTFLOAT(1.0f);
		fVslider51 = FAUSTFLOAT(0.0f);
		fVslider52 = FAUSTFLOAT(1.0f);
		fVslider53 = FAUSTFLOAT(1.0f);
		fVslider54 = FAUSTFLOAT(0.0f);
		fVslider55 = FAUSTFLOAT(0.0f);
		fVslider56 = FAUSTFLOAT(0.0f);
		fVslider57 = FAUSTFLOAT(0.0f);
		fVslider58 = FAUSTFLOAT(0.0f);
		fVslider59 = FAUSTFLOAT(0.0f);
		fVslider60 = FAUSTFLOAT(1.0f);
		fVslider61 = FAUSTFLOAT(0.0f);
		fVslider62 = FAUSTFLOAT(0.0f);
		fVslider63 = FAUSTFLOAT(0.0f);
		fVslider64 = FAUSTFLOAT(0.0f);
		fVslider65 = FAUSTFLOAT(0.0f);
		fVslider66 = FAUSTFLOAT(0.0f);
		fVslider67 = FAUSTFLOAT(0.0f);
		fVslider68 = FAUSTFLOAT(1.0f);
		fVslider69 = FAUSTFLOAT(1.0f);
		fVslider70 = FAUSTFLOAT(1.0f);
		fVslider71 = FAUSTFLOAT(0.0f);
		fVslider72 = FAUSTFLOAT(0.0f);
		fVslider73 = FAUSTFLOAT(0.0f);
		fVslider74 = FAUSTFLOAT(0.0f);
		fVslider75 = FAUSTFLOAT(0.0f);
		fVslider76 = FAUSTFLOAT(0.0f);
		fVslider77 = FAUSTFLOAT(1.0f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 1048576; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 1048576; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 1048576; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 1048576; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 1048576; l8 = l8 + 1) {
			fVec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 1048576; l10 = l10 + 1) {
			fVec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec5[l11] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_tapiir* clone() {
		return new Ffl_tapiir();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("Tapiir");
		ui_interface->openTabBox("0x00");
		ui_interface->openHorizontalBox("Tap 0");
		ui_interface->addVerticalSlider("delay (sec)", &fVslider11, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.01f));
		ui_interface->addVerticalSlider("gain", &fVslider10, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("input 0", &fVslider3, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("input 1", &fVslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 0", &fVslider9, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 1", &fVslider8, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 2", &fVslider7, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 3", &fVslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 4", &fVslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 5", &fVslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Tap 1");
		ui_interface->addVerticalSlider("delay (sec)", &fVslider21, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.01f));
		ui_interface->addVerticalSlider("gain", &fVslider20, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("input 0", &fVslider13, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("input 1", &fVslider12, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 0", &fVslider19, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 1", &fVslider18, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 2", &fVslider17, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 3", &fVslider16, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 4", &fVslider15, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 5", &fVslider14, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Tap 2");
		ui_interface->addVerticalSlider("delay (sec)", &fVslider31, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.01f));
		ui_interface->addVerticalSlider("gain", &fVslider30, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("input 0", &fVslider23, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("input 1", &fVslider22, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 0", &fVslider29, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 1", &fVslider28, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 2", &fVslider27, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 3", &fVslider26, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 4", &fVslider25, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 5", &fVslider24, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Tap 3");
		ui_interface->addVerticalSlider("delay (sec)", &fVslider41, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.01f));
		ui_interface->addVerticalSlider("gain", &fVslider40, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("input 0", &fVslider33, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("input 1", &fVslider32, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 0", &fVslider39, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 1", &fVslider38, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 2", &fVslider37, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 3", &fVslider36, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 4", &fVslider35, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 5", &fVslider34, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Tap 4");
		ui_interface->addVerticalSlider("delay (sec)", &fVslider51, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.01f));
		ui_interface->addVerticalSlider("gain", &fVslider50, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("input 0", &fVslider43, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("input 1", &fVslider42, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 0", &fVslider49, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 1", &fVslider48, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 2", &fVslider47, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 3", &fVslider46, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 4", &fVslider45, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 5", &fVslider44, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Tap 5");
		ui_interface->addVerticalSlider("delay (sec)", &fVslider61, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.01f));
		ui_interface->addVerticalSlider("gain", &fVslider60, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("input 0", &fVslider53, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("input 1", &fVslider52, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 0", &fVslider59, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 1", &fVslider58, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 2", &fVslider57, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 3", &fVslider56, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 4", &fVslider55, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 5", &fVslider54, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openVerticalBox("outputs");
		ui_interface->openHorizontalBox("output 0");
		ui_interface->addVerticalSlider("gain", &fVslider68, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("input 0", &fVslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("input 1", &fVslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 0", &fVslider67, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 1", &fVslider66, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 2", &fVslider65, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 3", &fVslider64, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 4", &fVslider63, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 5", &fVslider62, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("output 1");
		ui_interface->addVerticalSlider("gain", &fVslider77, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("input 0", &fVslider70, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("input 1", &fVslider69, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 0", &fVslider76, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 1", &fVslider75, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 2", &fVslider74, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 3", &fVslider73, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 4", &fVslider72, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->addVerticalSlider("tap 5", &fVslider71, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fVslider0);
		float fSlow1 = float(fVslider1);
		float fSlow2 = float(fVslider2);
		float fSlow3 = float(fVslider3);
		float fSlow4 = float(fVslider4);
		float fSlow5 = float(fVslider5);
		float fSlow6 = float(fVslider6);
		float fSlow7 = float(fVslider7);
		float fSlow8 = float(fVslider8);
		float fSlow9 = float(fVslider9);
		float fSlow10 = float(fVslider10);
		int iSlow11 = int(std::min<float>(524288.0f, std::max<float>(0.0f, fConst0 * float(fVslider11))));
		float fSlow12 = float(fVslider12);
		float fSlow13 = float(fVslider13);
		float fSlow14 = float(fVslider14);
		float fSlow15 = float(fVslider15);
		float fSlow16 = float(fVslider16);
		float fSlow17 = float(fVslider17);
		float fSlow18 = float(fVslider18);
		float fSlow19 = float(fVslider19);
		float fSlow20 = float(fVslider20);
		int iSlow21 = int(std::min<float>(524288.0f, std::max<float>(0.0f, fConst0 * float(fVslider21))));
		float fSlow22 = float(fVslider22);
		float fSlow23 = float(fVslider23);
		float fSlow24 = float(fVslider24);
		float fSlow25 = float(fVslider25);
		float fSlow26 = float(fVslider26);
		float fSlow27 = float(fVslider27);
		float fSlow28 = float(fVslider28);
		float fSlow29 = float(fVslider29);
		float fSlow30 = float(fVslider30);
		int iSlow31 = int(std::min<float>(524288.0f, std::max<float>(0.0f, fConst0 * float(fVslider31))));
		float fSlow32 = float(fVslider32);
		float fSlow33 = float(fVslider33);
		float fSlow34 = float(fVslider34);
		float fSlow35 = float(fVslider35);
		float fSlow36 = float(fVslider36);
		float fSlow37 = float(fVslider37);
		float fSlow38 = float(fVslider38);
		float fSlow39 = float(fVslider39);
		float fSlow40 = float(fVslider40);
		int iSlow41 = int(std::min<float>(524288.0f, std::max<float>(0.0f, fConst0 * float(fVslider41))));
		float fSlow42 = float(fVslider42);
		float fSlow43 = float(fVslider43);
		float fSlow44 = float(fVslider44);
		float fSlow45 = float(fVslider45);
		float fSlow46 = float(fVslider46);
		float fSlow47 = float(fVslider47);
		float fSlow48 = float(fVslider48);
		float fSlow49 = float(fVslider49);
		float fSlow50 = float(fVslider50);
		int iSlow51 = int(std::min<float>(524288.0f, std::max<float>(0.0f, fConst0 * float(fVslider51))));
		float fSlow52 = float(fVslider52);
		float fSlow53 = float(fVslider53);
		float fSlow54 = float(fVslider54);
		float fSlow55 = float(fVslider55);
		float fSlow56 = float(fVslider56);
		float fSlow57 = float(fVslider57);
		float fSlow58 = float(fVslider58);
		float fSlow59 = float(fVslider59);
		float fSlow60 = float(fVslider60);
		int iSlow61 = int(std::min<float>(524288.0f, std::max<float>(0.0f, fConst0 * float(fVslider61))));
		float fSlow62 = float(fVslider62);
		float fSlow63 = float(fVslider63);
		float fSlow64 = float(fVslider64);
		float fSlow65 = float(fVslider65);
		float fSlow66 = float(fVslider66);
		float fSlow67 = float(fVslider67);
		float fSlow68 = float(fVslider68);
		float fSlow69 = float(fVslider69);
		float fSlow70 = float(fVslider70);
		float fSlow71 = float(fVslider71);
		float fSlow72 = float(fVslider72);
		float fSlow73 = float(fVslider73);
		float fSlow74 = float(fVslider74);
		float fSlow75 = float(fVslider75);
		float fSlow76 = float(fVslider76);
		float fSlow77 = float(fVslider77);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			fVec0[IOTA0 & 1048575] = fSlow10 * (fSlow9 * fRec0[1] + fSlow8 * fRec1[1] + fSlow7 * fRec2[1] + fSlow6 * fRec3[1] + fSlow5 * fRec4[1] + fSlow4 * fRec5[1] + fSlow3 * fTemp1 + fSlow2 * fTemp0);
			fRec0[0] = fVec0[(IOTA0 - iSlow11) & 1048575];
			fVec1[IOTA0 & 1048575] = fSlow20 * (fSlow19 * fRec0[1] + fSlow18 * fRec1[1] + fSlow17 * fRec2[1] + fSlow16 * fRec3[1] + fSlow15 * fRec4[1] + fSlow14 * fRec5[1] + fSlow13 * fTemp1 + fSlow12 * fTemp0);
			fRec1[0] = fVec1[(IOTA0 - iSlow21) & 1048575];
			fVec2[IOTA0 & 1048575] = fSlow30 * (fSlow29 * fRec0[1] + fSlow28 * fRec1[1] + fSlow27 * fRec2[1] + fSlow26 * fRec3[1] + fSlow25 * fRec4[1] + fSlow24 * fRec5[1] + fSlow23 * fTemp1 + fSlow22 * fTemp0);
			fRec2[0] = fVec2[(IOTA0 - iSlow31) & 1048575];
			fVec3[IOTA0 & 1048575] = fSlow40 * (fSlow39 * fRec0[1] + fSlow38 * fRec1[1] + fSlow37 * fRec2[1] + fSlow36 * fRec3[1] + fSlow35 * fRec4[1] + fSlow34 * fRec5[1] + fSlow33 * fTemp1 + fSlow32 * fTemp0);
			fRec3[0] = fVec3[(IOTA0 - iSlow41) & 1048575];
			fVec4[IOTA0 & 1048575] = fSlow50 * (fSlow49 * fRec0[1] + fSlow48 * fRec1[1] + fSlow47 * fRec2[1] + fSlow46 * fRec3[1] + fSlow45 * fRec4[1] + fSlow44 * fRec5[1] + fSlow43 * fTemp1 + fSlow42 * fTemp0);
			fRec4[0] = fVec4[(IOTA0 - iSlow51) & 1048575];
			fVec5[IOTA0 & 1048575] = fSlow60 * (fSlow59 * fRec0[1] + fSlow58 * fRec1[1] + fSlow57 * fRec2[1] + fSlow56 * fRec3[1] + fSlow55 * fRec4[1] + fSlow54 * fRec5[1] + fSlow53 * fTemp1 + fSlow52 * fTemp0);
			fRec5[0] = fVec5[(IOTA0 - iSlow61) & 1048575];
			output0[i0] = FAUSTFLOAT(fSlow68 * (fSlow67 * fRec0[0] + fSlow66 * fRec1[0] + fSlow65 * fRec2[0] + fSlow64 * fRec3[0] + fSlow63 * fRec4[0] + fSlow62 * fRec5[0] + fSlow1 * fTemp1 + fSlow0 * fTemp0));
			output1[i0] = FAUSTFLOAT(fSlow77 * (fSlow76 * fRec0[0] + fSlow75 * fRec1[0] + fSlow74 * fRec2[0] + fSlow73 * fRec3[0] + fSlow72 * fRec4[0] + fSlow71 * fRec5[0] + fSlow70 * fTemp1 + fSlow69 * fTemp0));
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFfl_tapiir()    { return new Ffl_tapiir(); }

/* link with : "" */
static float Ffl_ja_faustpower2_f(float value) {
	return value * value;
}
class Ffl_ja : public dsp {
 private:
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fVec0[3];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fRec3[2];
	float fConst3;
	float fConst4;
	float fRec0[2];
	float fConst5;
	float fRec1[2];
	float fConst6;
	FAUSTFLOAT fHslider4;
	float fVec1[3];
	float fRec7[2];
	float fRec4[2];
	float fRec5[2];
 public:
	Ffl_ja() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::tan(21.991148f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate))));
		fConst1 = fConst0 + 1.4142271f;
		float fConst2 = fConst0 * fConst1 + 1.0f;
		fConst3 = fConst0 / fConst2;
		fConst4 = 2.0f * fConst3;
		fConst5 = 2.0f * fConst0;
		fConst6 = 1.0f / fConst2;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(2.8e+05f);
		fHslider2 = FAUSTFLOAT(1e+04f);
		fHslider3 = FAUSTFLOAT(0.4f);
		fHslider4 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 3; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec3[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 3; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
	}
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	virtual Ffl_ja* clone() {
		return new Ffl_ja();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Saturation", &fHslider1, FAUSTFLOAT(2.8e+05f), FAUSTFLOAT(1e+05f), FAUSTFLOAT(5e+05f), FAUSTFLOAT(4e+02f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Shape", &fHslider2, FAUSTFLOAT(1e+04f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(6e+04f), FAUSTFLOAT(58.0f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Memory", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.1f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0008f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider0, FAUSTFLOAT(0.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Output", &fHslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.036f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 0.0031622776f * fSlow0;
		float fSlow2 = 0.00049410586f * fSlow0;
		float fSlow3 = float(fHslider1);
		float fSlow4 = std::max<float>(fSlow3, 1e-06f);
		float fSlow5 = float(fHslider2);
		float fSlow6 = std::max<float>(fSlow5 / fSlow4, 1e-09f);
		float fSlow7 = 1.0f / fSlow6;
		float fSlow8 = 1e-06f / fSlow6;
		float fSlow9 = float(fHslider3) / fSlow4;
		float fSlow10 = 0.1f / fSlow6;
		float fSlow11 = 0.0015811388f * fSlow0;
		float fSlow12 = 0.001087033f * fSlow0;
		float fSlow13 = 0.002668172f * fSlow0;
		float fSlow14 = 0.001087033f * fSlow0;
		float fSlow15 = 0.00049410586f * fSlow0;
		float fSlow16 = fSlow5 / std::max<float>(0.01f, 0.1f * fSlow3);
		float fSlow17 = 316.22775f * (float(fHslider4) / std::max<float>(0.001f, fSlow0));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fSlow1 * fTemp0;
			fVec0[0] = fTemp1;
			float fTemp2 = fTemp1 - fVec0[1];
			float fTemp3 = 0.140625f * fTemp2;
			float fTemp4 = 0.046875f * fTemp2;
			float fTemp5 = fSlow2 * fTemp0;
			float fTemp6 = fVec0[1] - fVec0[2];
			float fTemp7 = 0.140625f * fTemp6;
			float fTemp8 = tanhf(fSlow7 * (fTemp7 + 0.84375f * fVec0[1] + fTemp5 + 1e-05f * fRec3[1] - fTemp4));
			float fTemp9 = 1.0f - Ffl_ja_faustpower2_f(fTemp8);
			float fTemp10 = fTemp8 - fRec3[1];
			float fTemp11 = 3.0f * std::fabs(fTemp10) + 1.0f;
			float fTemp12 = 0.15625f * fVec0[1];
			float fTemp13 = fTemp7 + fTemp5 - (fTemp4 + fTemp12);
			float fTemp14 = std::max<float>(-1.0f, std::min<float>(1.0f, fRec3[1] + fTemp13 * (fSlow10 * fTemp9 + fTemp10 / (fTemp11 * (fSlow9 * ((fTemp13 >= 0.0f) ? 1.0f : -1.0f) + (0.001f - 1e-05f * (fTemp10 / fTemp11))))) / (1.0f - fSlow8 * fTemp9)));
			float fTemp15 = 0.125f * (fTemp6 - fTemp2);
			float fTemp16 = tanhf(fSlow7 * (fTemp15 + 0.5f * fVec0[1] + fSlow11 * fTemp0 + 1e-05f * fTemp14));
			float fTemp17 = 1.0f - Ffl_ja_faustpower2_f(fTemp16);
			float fTemp18 = fTemp16 - fTemp14;
			float fTemp19 = 3.0f * std::fabs(fTemp18) + 1.0f;
			float fTemp20 = 0.34375f * fVec0[1];
			float fTemp21 = fTemp15 + fTemp4 + fSlow12 * fTemp0 - (fTemp7 + fTemp20);
			float fTemp22 = std::max<float>(-1.0f, std::min<float>(1.0f, fTemp14 + fTemp21 * (fSlow10 * fTemp17 + fTemp18 / (fTemp19 * (fSlow9 * ((fTemp21 >= 0.0f) ? 1.0f : -1.0f) + (0.001f - 1e-05f * (fTemp18 / fTemp19))))) / (1.0f - fSlow8 * fTemp17)));
			float fTemp23 = 0.046875f * fTemp6;
			float fTemp24 = tanhf(fSlow7 * (fTemp23 + fTemp12 + fSlow13 * fTemp0 + 1e-05f * fTemp22 - fTemp3));
			float fTemp25 = 1.0f - Ffl_ja_faustpower2_f(fTemp24);
			float fTemp26 = fTemp24 - fTemp22;
			float fTemp27 = 3.0f * std::fabs(fTemp26) + 1.0f;
			float fTemp28 = fTemp23 + fSlow14 * fTemp0 - (fTemp15 + fTemp20 + fTemp3);
			float fTemp29 = std::max<float>(-1.0f, std::min<float>(1.0f, fTemp22 + fTemp28 * (fSlow10 * fTemp25 + fTemp26 / (fTemp27 * (fSlow9 * ((fTemp28 >= 0.0f) ? 1.0f : -1.0f) + (0.001f - 1e-05f * (fTemp26 / fTemp27))))) / (1.0f - fSlow8 * fTemp25)));
			float fTemp30 = tanhf(fSlow7 * (fTemp1 + 1e-05f * fTemp29));
			float fTemp31 = 1.0f - Ffl_ja_faustpower2_f(fTemp30);
			float fTemp32 = fTemp30 - fTemp29;
			float fTemp33 = 3.0f * std::fabs(fTemp32) + 1.0f;
			float fTemp34 = fTemp3 + fSlow15 * fTemp0 - (fTemp12 + fTemp23);
			fRec3[0] = std::max<float>(-1.0f, std::min<float>(1.0f, fTemp29 + fTemp34 * (fSlow10 * fTemp31 + fTemp32 / (fTemp33 * (fSlow9 * ((fTemp34 >= 0.0f) ? 1.0f : -1.0f) + (0.001f - 1e-05f * (fTemp32 / fTemp33))))) / (1.0f - fSlow8 * fTemp31)));
			float fTemp35 = fSlow16 * fRec3[0];
			float fTemp36 = fTemp35 - (fConst1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst4 * fTemp36;
			float fTemp37 = fRec0[1] + fConst3 * fTemp36;
			fRec1[0] = fRec1[1] + fConst5 * fTemp37;
			float fTemp38 = fConst6 * fTemp36;
			float fRec2 = fTemp38;
			output0[i0] = FAUSTFLOAT(fSlow17 * fRec2);
			float fTemp39 = float(input1[i0]);
			float fTemp40 = fSlow1 * fTemp39;
			fVec1[0] = fTemp40;
			float fTemp41 = fTemp40 - fVec1[1];
			float fTemp42 = 0.140625f * fTemp41;
			float fTemp43 = 0.046875f * fTemp41;
			float fTemp44 = fSlow2 * fTemp39;
			float fTemp45 = fVec1[1] - fVec1[2];
			float fTemp46 = 0.140625f * fTemp45;
			float fTemp47 = tanhf(fSlow7 * (fTemp46 + 0.84375f * fVec1[1] + fTemp44 + 1e-05f * fRec7[1] - fTemp43));
			float fTemp48 = 1.0f - Ffl_ja_faustpower2_f(fTemp47);
			float fTemp49 = fTemp47 - fRec7[1];
			float fTemp50 = 3.0f * std::fabs(fTemp49) + 1.0f;
			float fTemp51 = 0.15625f * fVec1[1];
			float fTemp52 = fTemp46 + fTemp44 - (fTemp43 + fTemp51);
			float fTemp53 = std::max<float>(-1.0f, std::min<float>(1.0f, fRec7[1] + fTemp52 * (fSlow10 * fTemp48 + fTemp49 / (fTemp50 * (fSlow9 * ((fTemp52 >= 0.0f) ? 1.0f : -1.0f) + (0.001f - 1e-05f * (fTemp49 / fTemp50))))) / (1.0f - fSlow8 * fTemp48)));
			float fTemp54 = 0.125f * (fTemp45 - fTemp41);
			float fTemp55 = tanhf(fSlow7 * (fTemp54 + 0.5f * fVec1[1] + fSlow11 * fTemp39 + 1e-05f * fTemp53));
			float fTemp56 = 1.0f - Ffl_ja_faustpower2_f(fTemp55);
			float fTemp57 = fTemp55 - fTemp53;
			float fTemp58 = 3.0f * std::fabs(fTemp57) + 1.0f;
			float fTemp59 = 0.34375f * fVec1[1];
			float fTemp60 = fTemp54 + fTemp43 + fSlow12 * fTemp39 - (fTemp46 + fTemp59);
			float fTemp61 = std::max<float>(-1.0f, std::min<float>(1.0f, fTemp53 + fTemp60 * (fSlow10 * fTemp56 + fTemp57 / (fTemp58 * (fSlow9 * ((fTemp60 >= 0.0f) ? 1.0f : -1.0f) + (0.001f - 1e-05f * (fTemp57 / fTemp58))))) / (1.0f - fSlow8 * fTemp56)));
			float fTemp62 = 0.046875f * fTemp45;
			float fTemp63 = tanhf(fSlow7 * (fTemp62 + fTemp51 + fSlow13 * fTemp39 + 1e-05f * fTemp61 - fTemp42));
			float fTemp64 = 1.0f - Ffl_ja_faustpower2_f(fTemp63);
			float fTemp65 = fTemp63 - fTemp61;
			float fTemp66 = 3.0f * std::fabs(fTemp65) + 1.0f;
			float fTemp67 = fTemp62 + fSlow14 * fTemp39 - (fTemp54 + fTemp59 + fTemp42);
			float fTemp68 = std::max<float>(-1.0f, std::min<float>(1.0f, fTemp61 + fTemp67 * (fSlow10 * fTemp64 + fTemp65 / (fTemp66 * (fSlow9 * ((fTemp67 >= 0.0f) ? 1.0f : -1.0f) + (0.001f - 1e-05f * (fTemp65 / fTemp66))))) / (1.0f - fSlow8 * fTemp64)));
			float fTemp69 = tanhf(fSlow7 * (fTemp40 + 1e-05f * fTemp68));
			float fTemp70 = 1.0f - Ffl_ja_faustpower2_f(fTemp69);
			float fTemp71 = fTemp69 - fTemp68;
			float fTemp72 = 3.0f * std::fabs(fTemp71) + 1.0f;
			float fTemp73 = fTemp42 + fSlow15 * fTemp39 - (fTemp51 + fTemp62);
			fRec7[0] = std::max<float>(-1.0f, std::min<float>(1.0f, fTemp68 + fTemp73 * (fSlow10 * fTemp70 + fTemp71 / (fTemp72 * (fSlow9 * ((fTemp73 >= 0.0f) ? 1.0f : -1.0f) + (0.001f - 1e-05f * (fTemp71 / fTemp72))))) / (1.0f - fSlow8 * fTemp70)));
			float fTemp74 = fSlow16 * fRec7[0];
			float fTemp75 = fTemp74 - (fConst1 * fRec4[1] + fRec5[1]);
			fRec4[0] = fRec4[1] + fConst4 * fTemp75;
			float fTemp76 = fRec4[1] + fConst3 * fTemp75;
			fRec5[0] = fRec5[1] + fConst5 * fTemp76;
			float fTemp77 = fConst6 * fTemp75;
			float fRec6 = fTemp77;
			output1[i0] = FAUSTFLOAT(fSlow17 * fRec6);
			fVec0[2] = fVec0[1];
			fVec0[1] = fVec0[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fVec1[2] = fVec1[1];
			fVec1[1] = fVec1[0];
			fRec7[1] = fRec7[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFfl_ja()    { return new Ffl_ja(); }
