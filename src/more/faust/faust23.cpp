// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

class Fm_tremstutter : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int iVec0[2];
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	int iRec0[2];
	int iRec1[2];
	int iVec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider2;
 public:
	Fm_tremstutter() {}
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
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(7.0f);
		fHslider2 = FAUSTFLOAT(1.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec1[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iVec1[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec2[l4] = 0.0f;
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
	virtual Fm_tremstutter* clone() {
		return new Fm_tremstutter();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider1, FAUSTFLOAT(7.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0235f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Duty", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0008f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst0 * float(fHslider1);
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow5 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = (5.9604645e-08f * float(iRec0[0] >> 6)) < fSlow0;
			iVec1[0] = iTemp2;
			fRec2[0] = 0.99f * (fRec2[1] + std::min<float>(3.4028235e+38f, float(iVec1[1] - iTemp2)));
			float fTemp3 = 1.0f - fSlow6 * (1.0f - (fRec2[0] + float(iTemp2)));
			output0[i0] = FAUSTFLOAT(float(input0[i0]) * fTemp3);
			output1[i0] = FAUSTFLOAT(float(input1[i0]) * fTemp3);
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			iVec1[1] = iVec1[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFm_tremstutter()    { return new Fm_tremstutter(); }

class Fm_trempanSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFm_trempanSIG0() {
		return 0;
	}
	int getNumOutputsFm_trempanSIG0() {
		return 1;
	}
	void instanceInitFm_trempanSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFm_trempanSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fm_trempanSIG0* newFm_trempanSIG0() { return (Fm_trempanSIG0*)new Fm_trempanSIG0(); }
static void deleteFm_trempanSIG0(Fm_trempanSIG0* dsp) { delete dsp; }
static float ftbl0Fm_trempanSIG0[65536];
class Fm_trempan : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider1;
 public:
	Fm_trempan() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_trempanSIG0* sig0 = newFm_trempanSIG0();
		sig0->instanceInitFm_trempanSIG0(sample_rate);
		sig0->fillFm_trempanSIG0(65536, ftbl0Fm_trempanSIG0);
		deleteFm_trempanSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = 1.0f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.5f);
		fHslider1 = FAUSTFLOAT(0.9f);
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
	virtual Fm_trempan* clone() {
		return new Fm_trempan();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Width", &fHslider1, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.01195f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst0 * float(fHslider0);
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
			float fTemp2 = fSlow5 * ftbl0Fm_trempanSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))];
			float fTemp3 = float(input0[i0]) + float(input1[i0]);
			output0[i0] = FAUSTFLOAT(0.5f * fTemp3 * std::sqrt(0.5f * (fTemp2 + 1.0f) + 0.001f));
			output1[i0] = FAUSTFLOAT(0.5f * fTemp3 * std::sqrt(0.5f * (1.0f - fTemp2) + 0.001f));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
		}
	}
};
dsp* makeFm_trempan()    { return new Fm_trempan(); }

/* link with : "" */
class Fm_rotarySIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFm_rotarySIG0() {
		return 0;
	}
	int getNumOutputsFm_rotarySIG0() {
		return 1;
	}
	void instanceInitFm_rotarySIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFm_rotarySIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fm_rotarySIG0* newFm_rotarySIG0() { return (Fm_rotarySIG0*)new Fm_rotarySIG0(); }
static void deleteFm_rotarySIG0(Fm_rotarySIG0* dsp) { delete dsp; }
class Fm_rotarySIG1 {
  private:
	int iVec4[2];
	int iRec16[2];
  public:
	int getNumInputsFm_rotarySIG1() {
		return 0;
	}
	int getNumOutputsFm_rotarySIG1() {
		return 1;
	}
	void instanceInitFm_rotarySIG1(int sample_rate) {
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iVec4[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec16[l16] = 0;
		}
	}
	void fillFm_rotarySIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec4[0] = 1;
			iRec16[0] = (iVec4[1] + iRec16[1]) % 65536;
			table[i2] = std::cos(9.58738e-05f * float(iRec16[0]));
			iVec4[1] = iVec4[0];
			iRec16[1] = iRec16[0];
		}
	}
};
static Fm_rotarySIG1* newFm_rotarySIG1() { return (Fm_rotarySIG1*)new Fm_rotarySIG1(); }
static void deleteFm_rotarySIG1(Fm_rotarySIG1* dsp) { delete dsp; }
static float ftbl0Fm_rotarySIG0[65536];
static float ftbl1Fm_rotarySIG1[65536];
class Fm_rotary : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fEntry0;
	float fVec2[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec3[2];
	float fConst2;
	int iRec1[2];
	int iRec2[2];
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider0;
	float fConst5;
	float fConst6;
	float fRec7[2];
	float fConst7;
	float fRec8[2];
	float fRec4[2];
	float fRec5[2];
	float fVec3[2];
	float fConst8;
	float fRec15[2];
	int iRec13[2];
	int iRec14[2];
	float fConst9;
	float fRec17[2];
	float fRec18[2];
	int IOTA0;
	float fVec5[512];
	int iConst11;
	float fConst12;
	float fConst13;
	float fRec11[2];
	FAUSTFLOAT fHslider1;
	float fRec21[2];
 public:
	Fm_rotary() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_rotarySIG0* sig0 = newFm_rotarySIG0();
		sig0->instanceInitFm_rotarySIG0(sample_rate);
		sig0->fillFm_rotarySIG0(65536, ftbl0Fm_rotarySIG0);
		Fm_rotarySIG1* sig1 = newFm_rotarySIG1();
		sig1->instanceInitFm_rotarySIG1(sample_rate);
		sig1->fillFm_rotarySIG1(65536, ftbl1Fm_rotarySIG1);
		deleteFm_rotarySIG0(sig0);
		deleteFm_rotarySIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = std::exp(-(0.45454547f / fConst0));
		fConst2 = 1.0f / fConst0;
		fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(2513.2742f / fConst0, 1.5676547f)));
		fConst4 = fConst3 + 1.4142135f;
		fConst5 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 * fConst4 + 1.0f));
		fConst6 = 2.0f * fConst5;
		fConst7 = 2.0f * fConst3;
		fConst8 = std::exp(-(1.1111112f / fConst0));
		fConst9 = 3.1415927f / fConst0;
		float fConst10 = 0.5f * fConst0;
		iConst11 = int(fConst10) + 1;
		fConst12 = float(iConst11);
		fConst13 = fConst10 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fEntry0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(1.6f);
	}
	virtual void instanceClear() {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec1[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec1[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec2[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec7[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec8[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec3[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec15[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec13[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec14[l14] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec17[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec18[l18] = 0.0f;
		}
		IOTA0 = 0;
		for (int l19 = 0; l19 < 512; l19 = l19 + 1) {
			fVec5[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec11[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec21[l21] = 0.0f;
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
	virtual Fm_rotary* clone() {
		return new Fm_rotary();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Drive", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.006f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Mics", &fHslider1, FAUSTFLOAT(1.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.14f), FAUSTFLOAT(0.00314f));
		ui_interface->declare(&fEntry0, "3", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Slow':0;'Fast':1}");
		ui_interface->addNumEntry("Speed", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fEntry0);
		float fSlow1 = 5.0f * fSlow0;
		float fSlow2 = fSlow1 + 0.7f;
		float fSlow3 = 0.5f * (float(fHslider0) + 1.0f);
		float fSlow4 = 5.9f * fSlow0;
		float fSlow5 = fSlow4 + 0.8f;
		float fSlow6 = float(fHslider1);
		float fSlow7 = std::sin(fSlow6);
		float fSlow8 = std::cos(fSlow6);
		float fSlow9 = fSlow6 + 0.6f;
		float fSlow10 = std::sin(fSlow9);
		float fSlow11 = std::cos(fSlow9);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			fVec2[0] = fSlow2;
			fRec3[0] = fConst1 * (fRec3[1] + std::min<float>(3.4028235e+38f, fVec2[1] + -0.7f - fSlow1));
			float fTemp1 = fConst2 * (fSlow1 + fRec3[0] + 0.7f);
			float fTemp2 = 1.0737418e+09f * (fTemp1 - std::rint(fTemp1));
			float fTemp3 = std::floor(fTemp2);
			int iTemp4 = iRec2[1] + int(16777216.0f * (fTemp2 - fTemp3));
			iRec1[0] = ((iTemp0) ? 0 : (iRec1[1] + int(fTemp3) + (iTemp4 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp4 & 16777215);
			int iTemp5 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535));
			float fTemp6 = ftbl0Fm_rotarySIG0[iTemp5];
			float fTemp7 = tanhf(fSlow3 * (float(input0[i0]) + float(input1[i0])));
			float fTemp8 = fTemp7 - (fConst4 * fRec7[1] + fRec8[1]);
			fRec7[0] = fRec7[1] + fConst6 * fTemp8;
			float fTemp9 = fRec7[1] + fConst5 * fTemp8;
			fRec8[0] = fRec8[1] + fConst7 * fTemp9;
			float fRec9 = fTemp9;
			float fRec10 = fRec8[1] + fConst3 * fTemp9;
			float fTemp10 = fRec10 - (fConst4 * fRec4[1] + fRec5[1]);
			fRec4[0] = fRec4[1] + fConst6 * fTemp10;
			float fTemp11 = fRec4[1] + fConst5 * fTemp10;
			fRec5[0] = fRec5[1] + fConst7 * fTemp11;
			float fRec6 = fRec5[1] + fConst3 * fTemp11;
			fVec3[0] = fSlow5;
			fRec15[0] = fConst8 * (std::min<float>(3.4028235e+38f, fVec3[1] + -0.8f - fSlow4) + fRec15[1]);
			float fTemp12 = fConst2 * (fSlow4 + fRec15[0] + 0.8f);
			float fTemp13 = 1.0737418e+09f * (fTemp12 - std::rint(fTemp12));
			float fTemp14 = std::floor(fTemp13);
			int iTemp15 = iRec14[1] + int(16777216.0f * (fTemp13 - fTemp14));
			iRec13[0] = ((iTemp0) ? 0 : (iRec13[1] + int(fTemp14) + (iTemp15 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp0) ? 0 : iTemp15 & 16777215);
			int iTemp16 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec13[0] >> 6)), 65535));
			float fTemp17 = ftbl0Fm_rotarySIG0[iTemp16];
			float fTemp18 = std::tan(std::max<float>(0.0f, std::min<float>(fConst9 * (2.5e+03f * fTemp17 + 5e+03f), 1.5676547f)));
			float fTemp19 = ftbl1Fm_rotarySIG1[iTemp16];
			float fTemp20 = fRec10 + 1.4142135f * fRec9;
			float fTemp21 = fTemp7 - (fTemp20 + fConst4 * fRec17[1] + fRec18[1]);
			fRec17[0] = fRec17[1] + fConst6 * fTemp21;
			float fTemp22 = fRec17[1] + fConst5 * fTemp21;
			fRec18[0] = fRec18[1] + fConst7 * fTemp22;
			float fRec19 = fTemp22;
			float fRec20 = fRec18[1] + fConst3 * fTemp22;
			float fTemp23 = fTemp7 - (1.4142135f * (fRec9 + fRec19) + fRec10 + fRec20);
			fVec5[IOTA0 & 511] = fTemp23;
			float fTemp24 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.0003f * fTemp17 + 0.001f), fConst13));
			int iTemp25 = int(std::min<float>(fConst12, fTemp24));
			float fTemp26 = std::floor(fTemp24);
			float fTemp27 = fTemp18 * ((fVec5[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp25))) & 511] * (fTemp26 + (1.0f - fTemp24)) + (fTemp24 - fTemp26) * fVec5[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp25 + 1))) & 511]) * (0.45f * (0.8253356f * fTemp17 + 0.5646425f * fTemp19) + 0.7f) - fRec11[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp18 + 1.0f));
			fRec11[0] = fRec11[1] + 2.0f * fTemp27;
			float fRec12 = fRec11[1] + fTemp27;
			output0[i0] = FAUSTFLOAT(0.8f * (fRec12 + fRec6 * (0.25f * fTemp6 + 1.0f)));
			float fTemp28 = fSlow8 * fTemp17 + fSlow7 * fTemp19;
			float fTemp29 = std::tan(std::max<float>(0.0f, std::min<float>(fConst9 * (2.5e+03f * fTemp28 + 5e+03f), 1.5676547f)));
			float fTemp30 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.0003f * fTemp28 + 0.001f), fConst13));
			int iTemp31 = int(std::min<float>(fConst12, fTemp30));
			float fTemp32 = std::floor(fTemp30);
			float fTemp33 = fTemp29 * ((fVec5[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp31))) & 511] * (fTemp32 + (1.0f - fTemp30)) + (fTemp30 - fTemp32) * fVec5[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp31 + 1))) & 511]) * (0.45f * (fSlow11 * fTemp17 + fSlow10 * fTemp19) + 0.7f) - fRec21[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp29 + 1.0f));
			fRec21[0] = fRec21[1] + 2.0f * fTemp33;
			float fRec22 = fRec21[1] + fTemp33;
			output1[i0] = FAUSTFLOAT(0.8f * (fRec22 + fRec6 * (0.25f * (fSlow8 * fTemp6 + fSlow7 * ftbl1Fm_rotarySIG1[iTemp5]) + 1.0f)));
			iVec1[1] = iVec1[0];
			fVec2[1] = fVec2[0];
			fRec3[1] = fRec3[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fVec3[1] = fVec3[0];
			fRec15[1] = fRec15[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			IOTA0 = IOTA0 + 1;
			fRec11[1] = fRec11[0];
			fRec21[1] = fRec21[0];
		}
	}
};
dsp* makeFm_rotary()    { return new Fm_rotary(); }

class Fm_ringpSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFm_ringpSIG0() {
		return 0;
	}
	int getNumOutputsFm_ringpSIG0() {
		return 1;
	}
	void instanceInitFm_ringpSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFm_ringpSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fm_ringpSIG0* newFm_ringpSIG0() { return (Fm_ringpSIG0*)new Fm_ringpSIG0(); }
static void deleteFm_ringpSIG0(Fm_ringpSIG0* dsp) { delete dsp; }
static float ftbl0Fm_ringpSIG0[65536];
class Fm_ringp : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider3;
 public:
	Fm_ringp() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_ringpSIG0* sig0 = newFm_ringpSIG0();
		sig0->instanceInitFm_ringpSIG0(sample_rate);
		sig0->fillFm_ringpSIG0(65536, ftbl0Fm_ringpSIG0);
		deleteFm_ringpSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = 1.0f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.7f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec1[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec3[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec4[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec1[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec2[l6] = 0;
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
	virtual Fm_ringp* clone() {
		return new Fm_ringp();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Pitch", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(5.0f), FAUSTFLOAT(3e+03f), FAUSTFLOAT(2.995f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Sway", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0005f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.05f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.01195f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst0 * float(fHslider0);
		float fSlow1 = 1.0737418e+09f * (fSlow0 - std::rint(fSlow0));
		float fSlow2 = std::floor(fSlow1);
		int iSlow3 = int(16777216.0f * (fSlow1 - fSlow2));
		int iSlow4 = int(fSlow2);
		float fSlow5 = float(fHslider1);
		float fSlow6 = fConst0 * float(fHslider2);
		float fSlow7 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow4 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = fSlow6 * (fSlow5 * ftbl0Fm_ringpSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))] + 1.0f);
			float fTemp3 = 1.0737418e+09f * (fTemp2 - std::rint(fTemp2));
			float fTemp4 = std::floor(fTemp3);
			int iTemp5 = iRec2[1] + int(16777216.0f * (fTemp3 - fTemp4));
			iRec1[0] = ((iTemp0) ? 0 : (iRec1[1] + int(fTemp4) + (iTemp5 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp5 & 16777215);
			float fTemp6 = 1.0f - fSlow7 * (1.0f - ftbl0Fm_ringpSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))]);
			output0[i0] = FAUSTFLOAT(float(input0[i0]) * fTemp6);
			output1[i0] = FAUSTFLOAT(float(input1[i0]) * fTemp6);
			iVec1[1] = iVec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
		}
	}
};
dsp* makeFm_ringp()    { return new Fm_ringp(); }

class Fm_slicer : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	int iRec0[2];
	int iRec1[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
	float fVec1[2];
	float fRec2[2];
 public:
	Fm_slicer() {}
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
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fHslider3 = FAUSTFLOAT(0.3f);
		fHslider4 = FAUSTFLOAT(0.0f);
		fHslider5 = FAUSTFLOAT(1.0f);
		fHslider6 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec1[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec2[l4] = 0.0f;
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
	virtual Fm_slicer* clone() {
		return new Fm_slicer();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0039f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Two", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Three", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Four", &fHslider3, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Six", &fHslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->addHorizontalSlider("Seven", &fHslider5, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider6, "7", "");
		ui_interface->addHorizontalSlider("Eight", &fHslider6, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst0 * float(fHslider0);
		float fSlow1 = 1.0737418e+09f * (fSlow0 - std::rint(fSlow0));
		float fSlow2 = std::floor(fSlow1);
		int iSlow3 = int(16777216.0f * (fSlow1 - fSlow2));
		int iSlow4 = int(fSlow2);
		float fSlow5 = float(fHslider1);
		float fSlow6 = float(fHslider2);
		float fSlow7 = float(fHslider3);
		float fSlow8 = float(fHslider4);
		float fSlow9 = float(fHslider5);
		float fSlow10 = float(fHslider6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow4 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = int(4.7683716e-07f * float(iRec0[0] >> 6));
			float fTemp3 = ((iTemp2 >= 4) ? ((iTemp2 >= 6) ? ((iTemp2 >= 7) ? fSlow10 : fSlow9) : ((iTemp2 >= 5) ? fSlow8 : 1.0f)) : ((iTemp2 >= 2) ? ((iTemp2 >= 3) ? fSlow7 : fSlow6) : ((iTemp2 >= 1) ? fSlow5 : 1.0f)));
			fVec1[0] = fTemp3;
			fRec2[0] = 0.995f * (fRec2[1] + std::min<float>(3.4028235e+38f, fVec1[1] - fTemp3));
			float fTemp4 = fRec2[0] + fTemp3;
			output0[i0] = FAUSTFLOAT(float(input0[i0]) * fTemp4);
			output1[i0] = FAUSTFLOAT(float(input1[i0]) * fTemp4);
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFm_slicer()    { return new Fm_slicer(); }

class Fm_autoswell : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec1[2];
	float fConst3;
	FAUSTFLOAT fHslider1;
	float fConst4;
	float fRec0[2];
	float fRec3[2];
	float fRec2[2];
 public:
	Fm_autoswell() {}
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
		fConst1 = std::exp(-(16.666666f / fConst0));
		fConst2 = std::exp(-(1e+03f / fConst0));
		fConst3 = std::exp(-(33.333332f / fConst0));
		fConst4 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.03f);
		fHslider1 = FAUSTFLOAT(0.35f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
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
	virtual Fm_autoswell* clone() {
		return new Fm_autoswell();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Sensitivity", &fHslider0, FAUSTFLOAT(0.03f), FAUSTFLOAT(0.002f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.000198f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Swell", &fHslider1, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.03f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00297f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		int iSlow2 = std::fabs(fSlow1) < 1.1920929e-07f;
		float fSlow3 = ((iSlow2) ? 0.0f : std::exp(-(fConst4 / ((iSlow2) ? 1.0f : fSlow1))));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec1[1]) ? fConst2 : fConst1);
			fRec1[0] = fTemp1 * (1.0f - fTemp2) + fRec1[1] * fTemp2;
			float fTemp3 = float(fRec1[0] > fSlow0);
			float fTemp4 = ((fTemp3 > fRec0[1]) ? fSlow3 : fConst3);
			fRec0[0] = fTemp3 * (1.0f - fTemp4) + fRec0[1] * fTemp4;
			output0[i0] = FAUSTFLOAT(fTemp0 * fRec0[0]);
			float fTemp5 = float(input1[i0]);
			float fTemp6 = std::fabs(fTemp5);
			float fTemp7 = ((fTemp6 > fRec3[1]) ? fConst2 : fConst1);
			fRec3[0] = fTemp6 * (1.0f - fTemp7) + fRec3[1] * fTemp7;
			float fTemp8 = float(fRec3[0] > fSlow0);
			float fTemp9 = ((fTemp8 > fRec2[1]) ? fSlow3 : fConst3);
			fRec2[0] = fTemp8 * (1.0f - fTemp9) + fRec2[1] * fTemp9;
			output1[i0] = FAUSTFLOAT(fTemp5 * fRec2[0]);
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
			fRec3[1] = fRec3[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFm_autoswell()    { return new Fm_autoswell(); }

/* link with : "" */
class Fm_warbleSIG0 {
  private:
	int iVec2[2];
	int iRec3[2];
  public:
	int getNumInputsFm_warbleSIG0() {
		return 0;
	}
	int getNumOutputsFm_warbleSIG0() {
		return 1;
	}
	void instanceInitFm_warbleSIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec3[l3] = 0;
		}
	}
	void fillFm_warbleSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec3[0] = (iVec2[1] + iRec3[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec3[0]));
			iVec2[1] = iVec2[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Fm_warbleSIG0* newFm_warbleSIG0() { return (Fm_warbleSIG0*)new Fm_warbleSIG0(); }
static void deleteFm_warbleSIG0(Fm_warbleSIG0* dsp) { delete dsp; }
static float ftbl0Fm_warbleSIG0[65536];
class Fm_warble : public dsp {
 private:
	float fConst0;
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	int IOTA0;
	float fVec1[131072];
	int iConst4;
	float fConst5;
	int iConst9;
	int iConst10;
	int iRec4[2];
	int iRec5[2];
	float fConst11;
	float fConst12;
	float fConst14;
	float fConst15;
	float fRec10[2];
	float fRec11[2];
	int iRec12[2];
	float fRec9[2];
	float fConst16;
	float fConst17;
	float fRec6[2];
	float fConst18;
	float fRec7[2];
	FAUSTFLOAT fHslider1;
	int iConst22;
	int iConst23;
	int iRec13[2];
	int iRec14[2];
	float fConst24;
	float fConst25;
	float fConst27;
	float fConst28;
	float fRec19[2];
	float fRec20[2];
	float fRec18[2];
	float fConst29;
	float fConst30;
	float fRec15[2];
	float fConst31;
	float fRec16[2];
	FAUSTFLOAT fHslider2;
	float fConst32;
	float fRec0[2];
	float fRec1[2];
	float fVec3[131072];
	float fRec21[2];
	float fRec22[2];
 public:
	Fm_warble() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_warbleSIG0* sig0 = newFm_warbleSIG0();
		sig0->instanceInitFm_warbleSIG0(sample_rate);
		sig0->fillFm_warbleSIG0(65536, ftbl0Fm_warbleSIG0);
		deleteFm_warbleSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = tanhf(0.1f);
		fConst1 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst2 = 3.1415927f / fConst1;
		float fConst3 = 0.5f * fConst1;
		iConst4 = int(fConst3) + 1;
		fConst5 = float(iConst4);
		float fConst6 = 9.3f / fConst1;
		float fConst7 = 1.0737418e+09f * (fConst6 - std::rint(fConst6));
		float fConst8 = std::floor(fConst7);
		iConst9 = int(16777216.0f * (fConst7 - fConst8));
		iConst10 = int(fConst8);
		fConst11 = std::tan(std::max<float>(0.0f, std::min<float>(53.407074f / fConst1, 1.5676547f)));
		fConst12 = fConst11 + 1.4142135f;
		float fConst13 = 106.81415f / fConst1;
		fConst14 = std::cos(fConst13);
		fConst15 = std::sin(fConst13);
		fConst16 = fConst11 * std::min<float>(3.4028235e+38f, 1.0f / (fConst11 * fConst12 + 1.0f));
		fConst17 = 2.0f * fConst16;
		fConst18 = 2.0f * fConst11;
		float fConst19 = 0.9f / fConst1;
		float fConst20 = 1.0737418e+09f * (fConst19 - std::rint(fConst19));
		float fConst21 = std::floor(fConst20);
		iConst22 = int(16777216.0f * (fConst20 - fConst21));
		iConst23 = int(fConst21);
		fConst24 = std::tan(std::max<float>(0.0f, std::min<float>(5.3407073f / fConst1, 1.5676547f)));
		fConst25 = fConst24 + 1.4142135f;
		float fConst26 = 10.681415f / fConst1;
		fConst27 = std::cos(fConst26);
		fConst28 = std::sin(fConst26);
		fConst29 = fConst24 * std::min<float>(3.4028235e+38f, 1.0f / (fConst24 * fConst25 + 1.0f));
		fConst30 = 2.0f * fConst29;
		fConst31 = 2.0f * fConst24;
		fConst32 = fConst3 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5e+03f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec4[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec5[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec10[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec11[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec12[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec9[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec6[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec7[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec13[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec14[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec19[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec20[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec18[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec15[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec16[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec0[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec1[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 131072; l21 = l21 + 1) {
			fVec3[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec21[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec22[l23] = 0.0f;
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
	virtual Fm_warble* clone() {
		return new Fm_warble();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Wow", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Flutter", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(5e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(10.8f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.4142135f;
		float fSlow2 = 0.0006f * float(fHslider1);
		float fSlow3 = 0.006f * float(fHslider2);
		float fSlow4 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow5 = 2.0f * fSlow4;
		float fSlow6 = 2.0f * fSlow0;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = float(input0[i0]);
			fVec1[IOTA0 & 131071] = fTemp0;
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iConst9 + iRec5[1];
			iRec4[0] = ((iTemp1) ? 0 : (iConst10 + iRec4[1] + (iTemp2 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			fRec10[0] = fConst15 * fRec11[1] + fConst14 * fRec10[1];
			float fTemp3 = float(iTemp1);
			fRec11[0] = fTemp3 + fConst14 * fRec11[1] - fConst15 * fRec10[1];
			iRec12[0] = 1103515245 * iRec12[1] + 12345;
			float fTemp4 = 4.656613e-10f * float(iRec12[0]);
			fRec9[0] = (((fRec10[1] <= 0.0f) & (fRec10[0] > 0.0f)) ? fTemp4 : fRec9[1]);
			float fTemp5 = fRec9[0] - (fConst12 * fRec6[1] + fRec7[1]);
			fRec6[0] = fRec6[1] + fConst17 * fTemp5;
			float fTemp6 = fRec6[1] + fConst16 * fTemp5;
			fRec7[0] = fRec7[1] + fConst18 * fTemp6;
			float fRec8 = fRec7[1] + fConst11 * fTemp6;
			int iTemp7 = iConst22 + iRec14[1];
			iRec13[0] = ((iTemp1) ? 0 : (iConst23 + iRec13[1] + (iTemp7 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp1) ? 0 : iTemp7 & 16777215);
			fRec19[0] = fConst28 * fRec20[1] + fConst27 * fRec19[1];
			fRec20[0] = fTemp3 + fConst27 * fRec20[1] - fConst28 * fRec19[1];
			fRec18[0] = (((fRec19[1] <= 0.0f) & (fRec19[0] > 0.0f)) ? fTemp4 : fRec18[1]);
			float fTemp8 = fRec18[0] - (fConst25 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst30 * fTemp8;
			float fTemp9 = fRec15[1] + fConst29 * fTemp8;
			fRec16[0] = fRec16[1] + fConst31 * fTemp9;
			float fRec17 = fRec16[1] + fConst24 * fTemp9;
			float fTemp10 = std::max<float>(0.0f, std::min<float>(fConst1 * (fSlow3 * (fRec17 + 0.4f * ftbl0Fm_warbleSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec13[0] >> 6)), 65535))]) + fSlow2 * (fRec8 + ftbl0Fm_warbleSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec4[0] >> 6)), 65535))]) + 0.012f), fConst32));
			int iTemp11 = int(std::min<float>(fConst5, fTemp10));
			int iTemp12 = std::min<int>(iConst4, std::max<int>(0, iTemp11 + 1));
			float fTemp13 = std::floor(fTemp10);
			float fTemp14 = fTemp10 - fTemp13;
			float fTemp15 = fTemp13 + (1.0f - fTemp10);
			int iTemp16 = std::min<int>(iConst4, std::max<int>(0, iTemp11));
			float fTemp17 = fVec1[(IOTA0 - iTemp16) & 131071] * fTemp15 + fTemp14 * fVec1[(IOTA0 - iTemp12) & 131071];
			float fTemp18 = fTemp17 - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow5 * fTemp18;
			float fTemp19 = fRec0[1] + fSlow4 * fTemp18;
			fRec1[0] = fRec1[1] + fSlow6 * fTemp19;
			float fRec2 = fRec1[1] + fSlow0 * fTemp19;
			output0[i0] = FAUSTFLOAT(tanhf(fRec2 + 0.1f) - fConst0);
			float fTemp20 = float(input1[i0]);
			fVec3[IOTA0 & 131071] = fTemp20;
			float fTemp21 = fTemp15 * fVec3[(IOTA0 - iTemp16) & 131071] + fTemp14 * fVec3[(IOTA0 - iTemp12) & 131071];
			float fTemp22 = fTemp21 - (fSlow1 * fRec21[1] + fRec22[1]);
			fRec21[0] = fRec21[1] + fSlow5 * fTemp22;
			float fTemp23 = fRec21[1] + fSlow4 * fTemp22;
			fRec22[0] = fRec22[1] + fSlow6 * fTemp23;
			float fRec23 = fRec22[1] + fSlow0 * fTemp23;
			output1[i0] = FAUSTFLOAT(tanhf(fRec23 + 0.1f) - fConst0);
			iVec0[1] = iVec0[0];
			IOTA0 = IOTA0 + 1;
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			iRec12[1] = iRec12[0];
			fRec9[1] = fRec9[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec18[1] = fRec18[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
		}
	}
};
dsp* makeFm_warble()    { return new Fm_warble(); }

class Fm_shimchorSIG0 {
  private:
	int iVec2[2];
	int iRec0[2];
  public:
	int getNumInputsFm_shimchorSIG0() {
		return 0;
	}
	int getNumOutputsFm_shimchorSIG0() {
		return 1;
	}
	void instanceInitFm_shimchorSIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec0[l3] = 0;
		}
	}
	void fillFm_shimchorSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec0[0] = (iVec2[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec2[1] = iVec2[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fm_shimchorSIG0* newFm_shimchorSIG0() { return (Fm_shimchorSIG0*)new Fm_shimchorSIG0(); }
static void deleteFm_shimchorSIG0(Fm_shimchorSIG0* dsp) { delete dsp; }
static float ftbl0Fm_shimchorSIG0[65536];
class Fm_shimchor : public dsp {
 private:
	int IOTA0;
	float fVec0[131072];
	int iVec1[2];
	int fSampleRate;
	float fConst0;
	int iConst2;
	float fConst3;
	FAUSTFLOAT fHslider0;
	float fConst4;
	int iRec1[2];
	int iRec2[2];
	float fConst5;
	FAUSTFLOAT fHslider1;
	float fConst6;
	float fRec5[2];
	float fConst7;
	float fVec3[4096];
	float fConst9;
	float fConst10;
	float fRec3[2];
	FAUSTFLOAT fHslider2;
	float fRec6[2];
 public:
	Fm_shimchor() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_shimchorSIG0* sig0 = newFm_shimchorSIG0();
		sig0->instanceInitFm_shimchorSIG0(sample_rate);
		sig0->fillFm_shimchorSIG0(65536, ftbl0Fm_shimchorSIG0);
		deleteFm_shimchorSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = 0.5f * fConst0;
		iConst2 = int(fConst1) + 1;
		fConst3 = float(iConst2);
		fConst4 = 1.0f / fConst0;
		fConst5 = fConst1 + -2.0f;
		fConst6 = float(int(0.06f * fConst0));
		fConst7 = 1.0f / float(int(0.03f * fConst0));
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(15707.963f / fConst0, 1.5676547f)));
		fConst9 = fConst8 * std::min<float>(3.4028235e+38f, 1.0f / (fConst8 + 1.0f));
		fConst10 = 2.0f * fConst9;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(0.35f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 131072; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec1[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 4096; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec6[l9] = 0.0f;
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
	virtual Fm_shimchor* clone() {
		return new Fm_shimchor();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00495f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Stars", &fHslider2, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Water", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst4 * float(fHslider0);
		float fSlow1 = 1.0737418e+09f * (fSlow0 - std::rint(fSlow0));
		float fSlow2 = std::floor(fSlow1);
		int iSlow3 = int(16777216.0f * (fSlow1 - fSlow2));
		int iSlow4 = int(fSlow2);
		float fSlow5 = float(fHslider1);
		float fSlow6 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			fVec0[IOTA0 & 131071] = fTemp0;
			iVec1[0] = 1;
			int iTemp1 = 1 - iVec1[1];
			int iTemp2 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp1) ? 0 : (iSlow4 + iRec1[1] + (iTemp2 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = 0.004f * ftbl0Fm_shimchorSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))];
			float fTemp4 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.012f - fTemp3), fConst5));
			int iTemp5 = int(std::min<float>(fConst3, fTemp4));
			float fTemp6 = std::floor(fTemp4);
			fRec5[0] = std::fmod(fConst6 + fRec5[1] + -1.0f, fConst6);
			float fTemp7 = std::min<float>(fConst7 * fRec5[0], 1.0f);
			float fTemp8 = std::max<float>(0.0f, fConst6 + fRec5[0]);
			int iTemp9 = int(std::min<float>(65537.0f, fTemp8));
			float fTemp10 = std::floor(fTemp8);
			float fTemp11 = std::max<float>(0.0f, fRec5[0]);
			int iTemp12 = int(std::min<float>(65537.0f, fTemp11));
			float fTemp13 = std::floor(fTemp11);
			float fTemp14 = (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp12))) & 131071] * (fTemp13 + (1.0f - fTemp11)) + (fTemp11 - fTemp13) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp12 + 1))) & 131071]) * fTemp7 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp9))) & 131071] * (fTemp10 + (1.0f - fTemp8)) + (fTemp8 - fTemp10) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp9 + 1))) & 131071]) * (1.0f - fTemp7);
			fVec3[IOTA0 & 4095] = fTemp14;
			float fTemp15 = std::max<float>(0.0f, std::min<float>(fConst0 * (fTemp3 + 0.01f), fConst5));
			int iTemp16 = int(std::min<float>(fConst3, fTemp15));
			float fTemp17 = std::floor(fTemp15);
			float fTemp18 = 0.5f * (fVec3[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp16))) & 4095] * (fTemp17 + (1.0f - fTemp15)) + (fTemp15 - fTemp17) * fVec3[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp16 + 1))) & 4095]) - fRec3[1];
			fRec3[0] = fRec3[1] + fConst10 * fTemp18;
			float fRec4 = fRec3[1] + fConst9 * fTemp18;
			output0[i0] = FAUSTFLOAT(0.75f * (fSlow6 * fRec4 + 0.5f * (fTemp0 + fSlow5 * (fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp5))) & 131071] * (fTemp6 + (1.0f - fTemp4)) + (fTemp4 - fTemp6) * fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp5 + 1))) & 131071]))));
			float fTemp19 = std::max<float>(0.0f, std::min<float>(fConst0 * (fTemp3 + 0.012f), fConst5));
			int iTemp20 = int(std::min<float>(fConst3, fTemp19));
			float fTemp21 = std::floor(fTemp19);
			float fTemp22 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.01f - fTemp3), fConst5));
			int iTemp23 = int(std::min<float>(fConst3, fTemp22));
			float fTemp24 = std::floor(fTemp22);
			float fTemp25 = 0.5f * (fVec3[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp23))) & 4095] * (fTemp24 + (1.0f - fTemp22)) + (fTemp22 - fTemp24) * fVec3[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp23 + 1))) & 4095]) - fRec6[1];
			fRec6[0] = fRec6[1] + fConst10 * fTemp25;
			float fRec7 = fRec6[1] + fConst9 * fTemp25;
			output1[i0] = FAUSTFLOAT(0.75f * (fSlow6 * fRec7 + 0.5f * (fTemp0 + fSlow5 * (fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp20))) & 131071] * (fTemp21 + (1.0f - fTemp19)) + (fTemp19 - fTemp21) * fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp20 + 1))) & 131071]))));
			IOTA0 = IOTA0 + 1;
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFm_shimchor()    { return new Fm_shimchor(); }

/* link with : "" */
class Fw_wah : public dsp {
 private:
	float fConst0;
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	int fSampleRate;
	float fConst2;
	float fRec3[2];
	float fConst3;
	FAUSTFLOAT fHslider1;
	float fRec0[2];
	float fRec1[2];
 public:
	Fw_wah() {}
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
		fConst0 = tanhf(0.1f);
		float fConst1 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst2 = 1.0f - 44.1f / fConst1;
		fConst3 = 1193.8052f / fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(4.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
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
	virtual Fw_wah* clone() {
		return new Fw_wah();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Pedal", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider1, FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.011f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 1.0f / float(fHslider1);
		float fSlow2 = std::max<float>(std::fabs(fSlow1), 1.0f);
		float fSlow3 = 1.0f / fSlow2;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			fRec3[0] = fConst2 * (std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0) + fRec3[1]);
			float fTemp0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * std::pow(6.0f, fSlow0 + fRec3[0]), 1.5676547f)));
			float fTemp1 = fRec0[1] + fSlow2 * fTemp0 * (0.5f * (float(input0[i0]) + float(input1[i0])) - fSlow3 * (fSlow1 * fRec0[1] + fSlow3 * (fSlow2 * fTemp0 * fRec0[1] + fRec1[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp0 * (fSlow1 + fTemp0) + 1.0f));
			fRec0[0] = 2.0f * fTemp1 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow2 * fTemp0 * fTemp1) - fRec1[1];
			float fRec2 = fSlow3 * fTemp1;
			float fTemp2 = tanhf(2.2f * fRec2 + 0.1f) - fConst0;
			output0[i0] = FAUSTFLOAT(fTemp2);
			output1[i0] = FAUSTFLOAT(fTemp2);
			fVec0[1] = fVec0[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFw_wah()    { return new Fw_wah(); }

class Fw_autowah : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec3[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst3;
	FAUSTFLOAT fHslider4;
	float fRec0[2];
	float fRec1[2];
 public:
	Fw_autowah() {}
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
		fConst2 = std::exp(-(333.33334f / fConst0));
		fConst3 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(8.0f);
		fHslider1 = FAUSTFLOAT(0.14f);
		fHslider2 = FAUSTFLOAT(6.0f);
		fHslider3 = FAUSTFLOAT(3e+02f);
		fHslider4 = FAUSTFLOAT(5.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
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
	virtual Fw_autowah* clone() {
		return new Fw_autowah();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Fall", &fHslider1, FAUSTFLOAT(0.14f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00098f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Sensitivity", &fHslider2, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(25.0f), FAUSTFLOAT(0.025f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("From", &fHslider3, FAUSTFLOAT(3e+02f), FAUSTFLOAT(1.2e+02f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.08f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Range", &fHslider0, FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.019f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider4, FAUSTFLOAT(5.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.013f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		int iSlow2 = std::fabs(fSlow1) < 1.1920929e-07f;
		float fSlow3 = ((iSlow2) ? 0.0f : std::exp(-(fConst1 / ((iSlow2) ? 1.0f : fSlow1))));
		float fSlow4 = float(fHslider2);
		float fSlow5 = fConst3 * float(fHslider3);
		float fSlow6 = 1.0f / float(fHslider4);
		float fSlow7 = std::max<float>(std::fabs(fSlow6), 1.0f);
		float fSlow8 = 1.0f / fSlow7;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec3[1]) ? fConst2 : fSlow3);
			fRec3[0] = fTemp1 * (1.0f - fTemp2) + fRec3[1] * fTemp2;
			float fTemp3 = std::tan(std::max<float>(0.0f, std::min<float>(fSlow5 * std::pow(fSlow0, std::min<float>(1.0f, fSlow4 * fRec3[0])), 1.5676547f)));
			float fTemp4 = fRec0[1] + fSlow7 * fTemp3 * (fTemp0 - fSlow8 * (fSlow6 * fRec0[1] + fSlow8 * (fSlow7 * fTemp3 * fRec0[1] + fRec1[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp3 * (fSlow6 + fTemp3) + 1.0f));
			fRec0[0] = 2.0f * fTemp4 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow7 * fTemp3 * fTemp4) - fRec1[1];
			float fRec2 = fSlow8 * fTemp4;
			float fTemp5 = 2.2f * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp5);
			output1[i0] = FAUSTFLOAT(fTemp5);
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFw_autowah()    { return new Fw_autowah(); }

static float Fw_downwah_faustpower2_f(float value) {
	return value * value;
}
class Fw_downwah : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec3[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst3;
	FAUSTFLOAT fHslider3;
	float fRec0[2];
	float fRec1[2];
 public:
	Fw_downwah() {}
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
		fConst2 = std::exp(-(333.33334f / fConst0));
		fConst3 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.2f);
		fHslider1 = FAUSTFLOAT(6.0f);
		fHslider2 = FAUSTFLOAT(4.5e+03f);
		fHslider3 = FAUSTFLOAT(4.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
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
	virtual Fw_downwah* clone() {
		return new Fw_downwah();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Rise", &fHslider0, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00148f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Sensitivity", &fHslider1, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(25.0f), FAUSTFLOAT(0.025f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("From", &fHslider2, FAUSTFLOAT(4.5e+03f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1e+04f), FAUSTFLOAT(8.5f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider3, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.8f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0112f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = std::fabs(fSlow0) < 1.1920929e-07f;
		float fSlow2 = ((iSlow1) ? 0.0f : std::exp(-(fConst1 / ((iSlow1) ? 1.0f : fSlow0))));
		float fSlow3 = float(fHslider1);
		float fSlow4 = fConst3 * float(fHslider2);
		float fSlow5 = 1.0f / float(fHslider3);
		float fSlow6 = std::max<float>(std::fabs(fSlow5), 1.0f);
		float fSlow7 = 1.0f / fSlow6;
		float fSlow8 = 1.0f / Fw_downwah_faustpower2_f(fSlow6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec3[1]) ? fConst2 : fSlow2);
			fRec3[0] = fTemp1 * (1.0f - fTemp2) + fRec3[1] * fTemp2;
			float fTemp3 = std::tan(std::max<float>(0.0f, std::min<float>(fSlow4 * std::pow(0.05f, std::min<float>(1.0f, fSlow3 * fRec3[0])), 1.5676547f)));
			float fTemp4 = fRec0[1] + fSlow6 * fTemp3 * (fTemp0 - fSlow7 * (fSlow5 * fRec0[1] + fSlow7 * (fSlow6 * fTemp3 * fRec0[1] + fRec1[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp3 * (fSlow5 + fTemp3) + 1.0f));
			fRec0[0] = 2.0f * fTemp4 - fRec0[1];
			float fTemp5 = fRec1[1] + fSlow6 * fTemp3 * fTemp4;
			fRec1[0] = 2.0f * fTemp5 - fRec1[1];
			float fRec2 = fSlow8 * fTemp5;
			output0[i0] = FAUSTFLOAT(fRec2);
			output1[i0] = FAUSTFLOAT(fRec2);
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFw_downwah()    { return new Fw_downwah(); }

class Fw_lfowahSIG0 {
  private:
	int iVec1[2];
	int iRec3[2];
  public:
	int getNumInputsFw_lfowahSIG0() {
		return 0;
	}
	int getNumOutputsFw_lfowahSIG0() {
		return 1;
	}
	void instanceInitFw_lfowahSIG0(int sample_rate) {
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec3[l2] = 0;
		}
	}
	void fillFw_lfowahSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec3[0] = (iVec1[1] + iRec3[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec3[0]));
			iVec1[1] = iVec1[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Fw_lfowahSIG0* newFw_lfowahSIG0() { return (Fw_lfowahSIG0*)new Fw_lfowahSIG0(); }
static void deleteFw_lfowahSIG0(Fw_lfowahSIG0* dsp) { delete dsp; }
static float ftbl0Fw_lfowahSIG0[65536];
class Fw_lfowah : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec4[2];
	int iRec5[2];
	FAUSTFLOAT fHslider1;
	float fConst2;
	FAUSTFLOAT fHslider2;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider3;
 public:
	Fw_lfowah() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fw_lfowahSIG0* sig0 = newFw_lfowahSIG0();
		sig0->instanceInitFw_lfowahSIG0(sample_rate);
		sig0->fillFw_lfowahSIG0(65536, ftbl0Fw_lfowahSIG0);
		deleteFw_lfowahSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 1256.6371f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.0f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(5.0f);
		fHslider3 = FAUSTFLOAT(0.1f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec4[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec5[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec0[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec1[l6] = 0.0f;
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
	virtual Fw_lfowah* clone() {
		return new Fw_lfowah();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Dry", &fHslider3, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.1f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0119f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider2, FAUSTFLOAT(5.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.013f));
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
		float fSlow5 = 0.5f * float(fHslider1);
		float fSlow6 = 1.0f / float(fHslider2);
		float fSlow7 = std::max<float>(std::fabs(fSlow6), 1.0f);
		float fSlow8 = 1.0f / fSlow7;
		float fSlow9 = 0.5f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec5[1];
			iRec4[0] = ((iTemp0) ? 0 : (iSlow4 + iRec4[1] + (iTemp1 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * std::pow(5.5f, fSlow5 * (ftbl0Fw_lfowahSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec4[0] >> 6)), 65535))] + 1.0f)), 1.5676547f)));
			float fTemp3 = float(input0[i0]) + float(input1[i0]);
			float fTemp4 = fRec0[1] + fSlow7 * fTemp2 * (0.5f * fTemp3 - fSlow8 * (fSlow6 * fRec0[1] + fSlow8 * (fSlow7 * fTemp2 * fRec0[1] + fRec1[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp2 * (fSlow6 + fTemp2) + 1.0f));
			fRec0[0] = 2.0f * fTemp4 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow7 * fTemp2 * fTemp4) - fRec1[1];
			float fRec2 = fSlow8 * fTemp4;
			float fTemp5 = fSlow9 * fTemp3 + 2.0f * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp5);
			output1[i0] = FAUSTFLOAT(fTemp5);
			iVec0[1] = iVec0[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFw_lfowah()    { return new Fw_lfowah(); }

class Fw_cocked : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider1;
 public:
	Fw_cocked() {}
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
		fConst0 = 3.1415927f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(9.5e+02f);
		fHslider1 = FAUSTFLOAT(0.8f);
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
	virtual Fw_cocked* clone() {
		return new Fw_cocked();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Parked at", &fHslider0, FAUSTFLOAT(9.5e+02f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(2.6e+03f), FAUSTFLOAT(2.3f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Amount", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider0), 1.5676547f)));
		float fSlow1 = -0.2857143f - fSlow0;
		float fSlow2 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * (fSlow0 + 0.2857143f) + 1.0f));
		float fSlow3 = float(fHslider1);
		float fSlow4 = 2.0f * fSlow3;
		float fSlow5 = 0.5f * (1.0f - fSlow3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = fRec0[1] + fSlow2 * (0.5f * fTemp0 + fSlow1 * fRec0[1] - fRec1[1]);
			fRec0[0] = 2.0f * fTemp1 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow0 * fTemp1) - fRec1[1];
			float fRec2 = fTemp1;
			float fTemp2 = fSlow5 * fTemp0 + fSlow4 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp2);
			output1[i0] = FAUSTFLOAT(fTemp2);
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFw_cocked()    { return new Fw_cocked(); }

static float Fw_envlp_faustpower4_f(float value) {
	return value * value * value * value;
}
class Fw_envlp : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec5[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst3;
	FAUSTFLOAT fHslider3;
	float fRec0[2];
	float fRec1[2];
	float fRec2[2];
	float fRec3[2];
 public:
	Fw_envlp() {}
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
		fConst2 = std::exp(-(2.5e+02f / fConst0));
		fConst3 = 6.2831855f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.18f);
		fHslider1 = FAUSTFLOAT(5.0f);
		fHslider2 = FAUSTFLOAT(0.9f);
		fHslider3 = FAUSTFLOAT(5.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec5[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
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
	virtual Fw_envlp* clone() {
		return new Fw_envlp();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Fall", &fHslider0, FAUSTFLOAT(0.18f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00098f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Sensitivity", &fHslider1, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(25.0f), FAUSTFLOAT(0.025f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Range", &fHslider2, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0012f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider3, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.0143f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = std::fabs(fSlow0) < 1.1920929e-07f;
		float fSlow2 = ((iSlow1) ? 0.0f : std::exp(-(fConst1 / ((iSlow1) ? 1.0f : fSlow0))));
		float fSlow3 = float(fHslider1);
		float fSlow4 = 0.6f * float(fHslider2);
		float fSlow5 = 0.1646572f * (float(fHslider3) + -0.70710677f);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec5[1]) ? fConst2 : fSlow2);
			fRec5[0] = fTemp1 * (1.0f - fTemp2) + fRec5[1] * fTemp2;
			float fTemp3 = std::tan(fConst3 * std::pow(1e+01f, 3.0f * std::min<float>(0.9f, fSlow4 * std::min<float>(1.0f, fSlow3 * fRec5[0]) + 0.12f) + 1.0f));
			float fTemp4 = fTemp3 + 1.0f;
			float fTemp5 = fTemp3 * ((fTemp0 - fSlow5 * (1.0f - fTemp3 / fTemp4) * (fRec3[1] + fTemp3 * (fRec2[1] + fTemp3 * (fRec1[1] + fTemp3 * fRec0[1] / fTemp4) / fTemp4) / fTemp4)) / (fSlow5 * (Fw_envlp_faustpower4_f(fTemp3) / Fw_envlp_faustpower4_f(fTemp4)) + 1.0f) - fRec0[1]) / fTemp4;
			fRec0[0] = fRec0[1] + 2.0f * fTemp5;
			float fTemp6 = fTemp3 * (fRec0[1] + fTemp5 - fRec1[1]) / fTemp4;
			fRec1[0] = fRec1[1] + 2.0f * fTemp6;
			float fTemp7 = fTemp3 * (fRec1[1] + fTemp6 - fRec2[1]) / fTemp4;
			fRec2[0] = fRec2[1] + 2.0f * fTemp7;
			float fTemp8 = fTemp3 * (fRec2[1] + fTemp7 - fRec3[1]) / fTemp4;
			fRec3[0] = fRec3[1] + 2.0f * fTemp8;
			float fRec4 = fRec3[1] + fTemp8;
			output0[i0] = FAUSTFLOAT(fRec4);
			output1[i0] = FAUSTFLOAT(fRec4);
			fRec5[1] = fRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFw_envlp()    { return new Fw_envlp(); }

/* link with : "" */
class Fw_talkbox : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fVec0[2];
	float fConst4;
	float fRec3[2];
	float fConst5;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider0;
	float fConst6;
	float fConst7;
	float fRec7[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst8;
	float fRec4[2];
	float fRec5[2];
	float fRec8[2];
	float fRec9[2];
 public:
	Fw_talkbox() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(9110.619f / fConst0, 1.5676547f)));
		fConst2 = -0.125f - fConst1;
		fConst3 = tanhf(0.2f);
		fConst4 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst5 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * (fConst1 + 0.125f) + 1.0f));
		fConst6 = 1.0f / fConst0;
		fConst7 = std::exp(-(2e+02f / fConst0));
		fConst8 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.2f);
		fHslider1 = FAUSTFLOAT(3.0f);
		fHslider2 = FAUSTFLOAT(1.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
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
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec7[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec8[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec9[l8] = 0.0f;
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
	virtual Fw_talkbox* clone() {
		return new Fw_talkbox();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Say time", &fHslider0, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.03f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00097f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Sensitivity", &fHslider1, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Word", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(-0.5f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.002f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = std::fabs(fSlow0) < 1.1920929e-07f;
		float fSlow2 = ((iSlow1) ? 0.0f : std::exp(-(fConst6 / ((iSlow1) ? 1.0f : fSlow0))));
		float fSlow3 = float(fHslider1);
		float fSlow4 = 1.1e+03f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(1.5f * (float(input0[i0]) + float(input1[i0])) + 0.2f);
			fVec0[0] = fTemp0 - fConst3;
			fRec3[0] = fConst4 * fRec3[1] + fTemp0 - fVec0[1] - fConst3;
			float fTemp1 = fRec0[1] + fConst5 * (fRec3[0] + fConst2 * fRec0[1] - fRec1[1]);
			fRec0[0] = 2.0f * fTemp1 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fConst1 * fTemp1) - fRec1[1];
			float fRec2 = 0.3f * fTemp1;
			float fTemp2 = std::fabs(fRec3[0]);
			float fTemp3 = ((fTemp2 > fRec7[1]) ? fConst7 : fSlow2);
			fRec7[0] = fTemp2 * (1.0f - fTemp3) + fRec7[1] * fTemp3;
			float fTemp4 = std::min<float>(1.0f, fSlow3 * fRec7[0]);
			float fTemp5 = std::tan(std::max<float>(0.0f, std::min<float>(fConst8 * (2.2e+03f - fSlow4 * fTemp4), 1.5676547f)));
			float fTemp6 = fRec4[1] + fTemp5 * (fRec3[0] + fRec4[1] * (-0.11111111f - fTemp5) - fRec5[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp5 * (fTemp5 + 0.11111111f) + 1.0f));
			fRec4[0] = 2.0f * fTemp6 - fRec4[1];
			fRec5[0] = 2.0f * (fRec5[1] + fTemp5 * fTemp6) - fRec5[1];
			float fRec6 = 0.7f * fTemp6;
			float fTemp7 = std::tan(std::max<float>(0.0f, std::min<float>(fConst8 * (5e+02f * fTemp4 + 3e+02f), 1.5676547f)));
			float fTemp8 = fRec8[1] + fTemp7 * (fRec3[0] + fRec8[1] * (-0.16666667f - fTemp7) - fRec9[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp7 * (fTemp7 + 0.16666667f) + 1.0f));
			fRec8[0] = 2.0f * fTemp8 - fRec8[1];
			fRec9[0] = 2.0f * (fRec9[1] + fTemp7 * fTemp8) - fRec9[1];
			float fRec10 = fTemp8;
			float fTemp9 = 1.6f * (fRec10 + fRec6 + fRec2);
			output0[i0] = FAUSTFLOAT(fTemp9);
			output1[i0] = FAUSTFLOAT(fTemp9);
			fVec0[1] = fVec0[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec7[1] = fRec7[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFw_talkbox()    { return new Fw_talkbox(); }

static float Fw_seqfilter_faustpower2_f(float value) {
	return value * value;
}
class Fw_seqfilter : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fVec1[2];
	float fRec5[2];
	float fConst2;
	FAUSTFLOAT fHslider6;
	float fRec0[2];
	float fRec1[2];
	float fRec6[2];
	float fRec7[2];
 public:
	Fw_seqfilter() {}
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
		fConst2 = 565.4867f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(0.3f);
		fHslider3 = FAUSTFLOAT(0.9f);
		fHslider4 = FAUSTFLOAT(0.7f);
		fHslider5 = FAUSTFLOAT(1.0f);
		fHslider6 = FAUSTFLOAT(5.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec3[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec4[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec0[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec6[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec7[l8] = 0.0f;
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
	virtual Fw_seqfilter* clone() {
		return new Fw_seqfilter();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0039f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("One", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Two", &fHslider2, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Four", &fHslider3, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Six", &fHslider4, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->addHorizontalSlider("Eight", &fHslider5, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider6, "7", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider6, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0133f));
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
		float fSlow6 = float(fHslider2);
		float fSlow7 = float(fHslider3);
		float fSlow8 = float(fHslider4);
		float fSlow9 = float(fHslider5);
		float fSlow10 = 1.0f / float(fHslider6);
		float fSlow11 = std::max<float>(std::fabs(fSlow10), 1.0f);
		float fSlow12 = 1.0f / fSlow11;
		float fSlow13 = 1.0f / Fw_seqfilter_faustpower2_f(fSlow11);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow4 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = int(4.7683716e-07f * float(iRec3[0] >> 6));
			float fTemp3 = ((iTemp2 >= 4) ? ((iTemp2 >= 6) ? ((iTemp2 >= 7) ? fSlow9 : 0.4f) : ((iTemp2 >= 5) ? fSlow8 : 0.2f)) : ((iTemp2 >= 2) ? ((iTemp2 >= 3) ? fSlow7 : 0.55f) : ((iTemp2 >= 1) ? fSlow6 : fSlow5)));
			fVec1[0] = fTemp3;
			fRec5[0] = 0.998f * (fRec5[1] + std::min<float>(3.4028235e+38f, fVec1[1] - fTemp3));
			float fTemp4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * std::pow(4e+01f, fRec5[0] + fTemp3), 1.5676547f)));
			float fTemp5 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp4 * (fSlow10 + fTemp4) + 1.0f));
			float fTemp6 = fRec0[1] + fSlow11 * fTemp4 * (float(input0[i0]) - fSlow12 * (fSlow10 * fRec0[1] + fSlow12 * (fSlow11 * fTemp4 * fRec0[1] + fRec1[1]))) * fTemp5;
			fRec0[0] = 2.0f * fTemp6 - fRec0[1];
			float fTemp7 = fRec1[1] + fSlow11 * fTemp4 * fTemp6;
			fRec1[0] = 2.0f * fTemp7 - fRec1[1];
			float fRec2 = fSlow13 * fTemp7;
			output0[i0] = FAUSTFLOAT(fRec2);
			float fTemp8 = fRec6[1] + fSlow11 * fTemp4 * fTemp5 * (float(input1[i0]) - fSlow12 * (fSlow10 * fRec6[1] + fSlow12 * (fSlow11 * fTemp4 * fRec6[1] + fRec7[1])));
			fRec6[0] = 2.0f * fTemp8 - fRec6[1];
			float fTemp9 = fRec7[1] + fSlow11 * fTemp4 * fTemp8;
			fRec7[0] = 2.0f * fTemp9 - fRec7[1];
			float fRec8 = fSlow13 * fTemp9;
			output1[i0] = FAUSTFLOAT(fRec8);
			iVec0[1] = iVec0[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec1[1] = fVec1[0];
			fRec5[1] = fRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
		}
	}
};
dsp* makeFw_seqfilter()    { return new Fw_seqfilter(); }

class Fw_randfilter : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec5[2];
	float fRec6[2];
	int iRec7[2];
	float fRec4[2];
	float fRec3[2];
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fRec0[2];
	float fRec1[2];
	float fRec8[2];
	float fRec9[2];
 public:
	Fw_randfilter() {}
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
		fConst1 = 6.2831855f / fConst0;
		fConst2 = 942.4778f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(7.0f);
		fHslider1 = FAUSTFLOAT(5.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec5[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec6[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec7[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec4[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec1[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec8[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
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
	virtual Fw_randfilter* clone() {
		return new Fw_randfilter();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(7.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0195f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider1, FAUSTFLOAT(5.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.013f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst1 * float(fHslider0);
		float fSlow1 = std::cos(fSlow0);
		float fSlow2 = std::sin(fSlow0);
		float fSlow3 = 1.0f / float(fHslider1);
		float fSlow4 = std::max<float>(std::fabs(fSlow3), 1.0f);
		float fSlow5 = 1.0f / fSlow4;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fRec5[0] = fSlow2 * fRec6[1] + fSlow1 * fRec5[1];
			fRec6[0] = float(1 - iVec0[1]) + fSlow1 * fRec6[1] - fSlow2 * fRec5[1];
			iRec7[0] = 1103515245 * iRec7[1] + 12345;
			fRec4[0] = (((fRec5[1] <= 0.0f) & (fRec5[0] > 0.0f)) ? 4.656613e-10f * float(iRec7[0]) : fRec4[1]);
			fRec3[0] = 0.997f * (fRec3[1] + std::min<float>(3.4028235e+38f, fRec4[1] - fRec4[0]));
			float fTemp0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * std::pow(9.0f, 0.5f * (fRec4[0] + fRec3[0] + 1.0f)), 1.5676547f)));
			float fTemp1 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp0 * (fSlow3 + fTemp0) + 1.0f));
			float fTemp2 = fRec0[1] + fSlow4 * fTemp0 * (float(input0[i0]) - fSlow5 * (fSlow3 * fRec0[1] + fSlow5 * (fSlow4 * fTemp0 * fRec0[1] + fRec1[1]))) * fTemp1;
			fRec0[0] = 2.0f * fTemp2 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow4 * fTemp0 * fTemp2) - fRec1[1];
			float fRec2 = fSlow5 * fTemp2;
			output0[i0] = FAUSTFLOAT(2.0f * fRec2);
			float fTemp3 = fRec8[1] + fSlow4 * fTemp0 * fTemp1 * (float(input1[i0]) - fSlow5 * (fSlow3 * fRec8[1] + fSlow5 * (fSlow4 * fTemp0 * fRec8[1] + fRec9[1])));
			fRec8[0] = 2.0f * fTemp3 - fRec8[1];
			fRec9[0] = 2.0f * (fRec9[1] + fSlow4 * fTemp0 * fTemp3) - fRec9[1];
			float fRec10 = fSlow5 * fTemp3;
			output1[i0] = FAUSTFLOAT(2.0f * fRec10);
			iVec0[1] = iVec0[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			iRec7[1] = iRec7[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFw_randfilter()    { return new Fw_randfilter(); }

class Fw_tilt : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fConst5;
	float fConst6;
	float fConst7;
	float fRec5[2];
	FAUSTFLOAT fHslider1;
	float fRec7[2];
	float fRec3[2];
	float fRec9[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider2;
 public:
	Fw_tilt() {}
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
		float fConst1 = std::max<float>(0.001f, std::min<float>(7.5e+02f, 0.499f * fConst0)) / fConst0;
		fConst2 = 3769.9111f / (fConst0 * std::sin(6.2831855f * fConst1));
		fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst1, 1.5676547f)));
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(2827.4333f / fConst0, 1.5676547f)));
		fConst5 = std::min<float>(3.4028235e+38f, 1.0f / (fConst4 + 1.0f));
		fConst6 = fConst4 * fConst5;
		fConst7 = 2.0f * fConst6;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.0f);
		fHslider1 = FAUSTFLOAT(3.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec5[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec7[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec9[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec0[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec1[l5] = 0.0f;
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
	virtual Fw_tilt* clone() {
		return new Fw_tilt();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Tilt", &fHslider1, FAUSTFLOAT(3.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Heart", &fHslider0, FAUSTFLOAT(2.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = fConst2 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0));
		float fSlow3 = ((iSlow1) ? fConst2 : fSlow2);
		float fSlow4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst3 * (fConst3 + fSlow3) + 1.0f));
		float fSlow5 = std::max<float>(std::fabs(fSlow3), 1.0f);
		float fSlow6 = 0.05f * float(fHslider1);
		float fSlow7 = std::pow(1e+01f, -fSlow6);
		float fSlow8 = std::pow(1e+01f, fSlow6);
		float fSlow9 = ((iSlow1) ? fSlow2 : fConst2);
		float fSlow10 = std::pow(1e+01f, 0.05f * float(fHslider2));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = fTemp0 - fRec5[1];
			fRec5[0] = fRec5[1] + fConst7 * fTemp1;
			float fRec6 = fRec5[1] + fConst6 * fTemp1;
			float fTemp2 = fTemp0 - fRec7[1];
			fRec7[0] = fRec7[1] + fConst7 * fTemp2;
			float fRec8 = fConst5 * fTemp2;
			float fTemp3 = fRec8 + fSlow7 * fRec6;
			float fTemp4 = fTemp3 - fRec3[1];
			fRec3[0] = fRec3[1] + fConst7 * fTemp4;
			float fRec4 = fConst5 * fTemp4;
			float fTemp5 = fTemp3 - fRec9[1];
			fRec9[0] = fRec9[1] + fConst7 * fTemp5;
			float fRec10 = fRec9[1] + fConst6 * fTemp5;
			float fTemp6 = fRec10 + fSlow8 * fRec4 - (fSlow3 * fRec0[1] + (fConst3 * fSlow5 * fRec0[1] + fRec1[1]) / fSlow5) / fSlow5;
			float fTemp7 = fRec0[1] + fConst3 * fSlow5 * fTemp6 * fSlow4;
			fRec0[0] = 2.0f * fTemp7 - fRec0[1];
			float fTemp8 = fRec1[1] + fConst3 * fSlow5 * fTemp7;
			fRec1[0] = 2.0f * fTemp8 - fRec1[1];
			float fRec2 = fTemp6 * fSlow4 + (fTemp7 * fSlow9 + fTemp8 / fSlow5) / fSlow5;
			float fTemp9 = fSlow10 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp9);
			output1[i0] = FAUSTFLOAT(fTemp9);
			fRec5[1] = fRec5[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec9[1] = fRec9[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFw_tilt()    { return new Fw_tilt(); }

class Fw_notch : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider1;
	float fConst5;
	float fRec3[2];
	float fRec4[2];
	float fConst6;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider2;
 public:
	Fw_notch() {}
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
		fConst1 = 0.499f * fConst0;
		fConst2 = 6.2831855f / fConst0;
		fConst3 = 99.34589f / fConst0;
		fConst4 = 3.1415927f / fConst0;
		fConst5 = 139.08423f / fConst0;
		fConst6 = 4.3982296f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.9e+03f);
		fHslider1 = FAUSTFLOAT(4.8e+02f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec4[l1] = 0.0f;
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
	virtual Fw_notch* clone() {
		return new Fw_notch();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("First", &fHslider1, FAUSTFLOAT(4.8e+02f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.9f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Second", &fHslider0, FAUSTFLOAT(1.9e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(7e+03f), FAUSTFLOAT(6.3f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::max<float>(0.001f, std::min<float>(fSlow0, fConst1));
		float fSlow2 = fSlow0 / std::sin(fConst2 * fSlow1);
		float fSlow3 = fConst3 * fSlow2;
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * fSlow1, 1.5676547f)));
		float fSlow5 = std::max<float>(std::fabs(fSlow3), 1.0f);
		float fSlow6 = fSlow5 * fSlow4;
		float fSlow7 = 1.0f / fSlow5;
		float fSlow8 = float(fHslider1);
		float fSlow9 = std::max<float>(0.001f, std::min<float>(fSlow8, fConst1));
		float fSlow10 = fSlow8 / std::sin(fConst2 * fSlow9);
		float fSlow11 = fConst5 * fSlow10;
		float fSlow12 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * fSlow9, 1.5676547f)));
		float fSlow13 = std::max<float>(std::fabs(fSlow11), 1.0f);
		float fSlow14 = fSlow13 * fSlow12;
		float fSlow15 = 1.0f / fSlow13;
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow12 * (fSlow11 + fSlow12) + 1.0f));
		float fSlow17 = fSlow14 * fSlow16;
		float fSlow18 = fConst6 * fSlow10;
		float fSlow19 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 * (fSlow3 + fSlow4) + 1.0f));
		float fSlow20 = fSlow6 * fSlow19;
		float fSlow21 = fConst4 * fSlow2;
		float fSlow22 = std::pow(1e+01f, 0.05f * (float(fHslider2) + 3.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fSlow15 * (fSlow15 * (fSlow14 * fRec3[1] + fRec4[1]) + fSlow11 * fRec3[1]);
			float fTemp1 = fRec3[1] + fSlow17 * fTemp0;
			fRec3[0] = 2.0f * fTemp1 - fRec3[1];
			float fTemp2 = fRec4[1] + fSlow14 * fTemp1;
			fRec4[0] = 2.0f * fTemp2 - fRec4[1];
			float fRec5 = fSlow16 * fTemp0 + fSlow15 * (fSlow15 * fTemp2 + fSlow18 * fTemp1);
			float fTemp3 = fRec5 - fSlow7 * (fSlow7 * (fSlow6 * fRec0[1] + fRec1[1]) + fSlow3 * fRec0[1]);
			float fTemp4 = fRec0[1] + fSlow20 * fTemp3;
			fRec0[0] = 2.0f * fTemp4 - fRec0[1];
			float fTemp5 = fRec1[1] + fSlow6 * fTemp4;
			fRec1[0] = 2.0f * fTemp5 - fRec1[1];
			float fRec2 = fSlow19 * fTemp3 + fSlow7 * (fSlow7 * fTemp5 + fSlow21 * fTemp4);
			float fTemp6 = fSlow22 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp6);
			output1[i0] = FAUSTFLOAT(fTemp6);
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFw_notch()    { return new Fw_notch(); }

class Fw_acoustic : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst5;
	float fConst8;
	float fConst9;
	float fConst11;
	float fConst12;
	float fRec8[2];
	float fConst13;
	float fConst14;
	float fRec5[2];
	float fRec6[2];
	float fConst15;
	float fConst16;
	float fRec2[2];
	float fRec3[2];
	float fConst17;
	float fConst18;
	float fConst19;
	float fRec10[2];
	float fRec11[2];
	float fConst20;
	float fConst21;
	float fConst22;
	float fRec13[2];
	float fRec14[2];
	float fConst23;
	float fConst24;
	float fConst25;
	float fRec16[2];
	float fRec17[2];
	FAUSTFLOAT fHslider0;
	float fConst27;
	float fConst28;
	float fConst29;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	float fRec19[2];
	FAUSTFLOAT fHslider2;
 public:
	Fw_acoustic() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(1759.2919f / fConst0, 1.5676547f)));
		fConst2 = -0.11111111f - fConst1;
		float fConst3 = std::max<float>(0.001f, std::min<float>(8.5e+02f, 0.499f * fConst0)) / fConst0;
		float fConst4 = fConst0 * std::sin(6.2831855f * fConst3);
		fConst5 = 12659.67f / fConst4;
		float fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst3, 1.5676547f)));
		float fConst7 = std::max<float>(std::fabs(fConst5), 1.0f);
		fConst8 = fConst7 * fConst6;
		fConst9 = 1.0f / fConst7;
		float fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(251.32741f / fConst0, 1.5676547f)));
		fConst11 = std::min<float>(3.4028235e+38f, 1.0f / (fConst10 + 1.0f));
		fConst12 = 2.0f * fConst10 * fConst11;
		fConst13 = std::min<float>(3.4028235e+38f, 1.0f / (fConst6 * (fConst5 + fConst6) + 1.0f));
		fConst14 = fConst8 * fConst13;
		fConst15 = 5654.8667f / fConst4;
		fConst16 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * (fConst1 + 0.11111111f) + 1.0f));
		fConst17 = std::tan(std::max<float>(0.0f, std::min<float>(1222.0796f / fConst0, 1.5676547f)));
		fConst18 = -0.11111111f - fConst17;
		fConst19 = fConst17 * std::min<float>(3.4028235e+38f, 1.0f / (fConst17 * (fConst17 + 0.11111111f) + 1.0f));
		fConst20 = std::tan(std::max<float>(0.0f, std::min<float>(618.89374f / fConst0, 1.5676547f)));
		fConst21 = -0.11111111f - fConst20;
		fConst22 = fConst20 * std::min<float>(3.4028235e+38f, 1.0f / (fConst20 * (fConst20 + 0.11111111f) + 1.0f));
		fConst23 = std::tan(std::max<float>(0.0f, std::min<float>(317.30087f / fConst0, 1.5676547f)));
		fConst24 = -0.11111111f - fConst23;
		fConst25 = fConst23 * std::min<float>(3.4028235e+38f, 1.0f / (fConst23 * (fConst23 + 0.11111111f) + 1.0f));
		float fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst27 = std::min<float>(3.4028235e+38f, 1.0f / (fConst26 + 1.0f));
		fConst28 = fConst26 * fConst27;
		fConst29 = 2.0f * fConst28;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(9.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec8[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec5[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec6[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec10[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec11[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec13[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec14[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec16[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec17[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec0[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec19[l12] = 0.0f;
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
	virtual Fw_acoustic* clone() {
		return new Fw_acoustic();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Body", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Sparkle", &fHslider1, FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.018f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow2 = std::pow(1e+01f, 0.05f * (float(fHslider2) + -2.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec8[1];
			fRec8[0] = fRec8[1] + fConst12 * fTemp0;
			float fRec9 = fConst11 * fTemp0;
			float fTemp1 = fRec9 - fConst9 * (fConst9 * (fConst8 * fRec5[1] + fRec6[1]) + fConst5 * fRec5[1]);
			float fTemp2 = fRec5[1] + fConst14 * fTemp1;
			fRec5[0] = 2.0f * fTemp2 - fRec5[1];
			float fTemp3 = fRec6[1] + fConst8 * fTemp2;
			fRec6[0] = 2.0f * fTemp3 - fRec6[1];
			float fRec7 = fConst13 * fTemp1 + fConst9 * (fConst9 * fTemp3 + fConst15 * fTemp2);
			float fTemp4 = fRec2[1] + fConst16 * (fRec7 + fConst2 * fRec2[1] - fRec3[1]);
			fRec2[0] = 2.0f * fTemp4 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fConst1 * fTemp4) - fRec3[1];
			float fRec4 = 0.3f * fTemp4;
			float fTemp5 = fRec10[1] + fConst19 * (fRec7 + fConst18 * fRec10[1] - fRec11[1]);
			fRec10[0] = 2.0f * fTemp5 - fRec10[1];
			fRec11[0] = 2.0f * (fRec11[1] + fConst17 * fTemp5) - fRec11[1];
			float fRec12 = 0.3f * fTemp5;
			float fTemp6 = fRec13[1] + fConst22 * (fRec7 + fConst21 * fRec13[1] - fRec14[1]);
			fRec13[0] = 2.0f * fTemp6 - fRec13[1];
			fRec14[0] = 2.0f * (fRec14[1] + fConst20 * fTemp6) - fRec14[1];
			float fRec15 = 0.3f * fTemp6;
			float fTemp7 = fRec16[1] + fConst25 * (fRec7 + fConst24 * fRec16[1] - fRec17[1]);
			fRec16[0] = 2.0f * fTemp7 - fRec16[1];
			fRec17[0] = 2.0f * (fRec17[1] + fConst23 * fTemp7) - fRec17[1];
			float fRec18 = 0.3f * fTemp7;
			float fTemp8 = fRec7 + fSlow0 * (fRec18 + fRec15 + fRec12 + fRec4);
			float fTemp9 = fTemp8 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst29 * fTemp9;
			float fRec1 = fConst27 * fTemp9;
			float fTemp10 = fTemp8 - fRec19[1];
			fRec19[0] = fRec19[1] + fConst29 * fTemp10;
			float fRec20 = fRec19[1] + fConst28 * fTemp10;
			float fTemp11 = fSlow2 * (fRec20 + fSlow1 * fRec1);
			output0[i0] = FAUSTFLOAT(fTemp11);
			output1[i0] = FAUSTFLOAT(fTemp11);
			fRec8[1] = fRec8[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec0[1] = fRec0[0];
			fRec19[1] = fRec19[0];
		}
	}
};
dsp* makeFw_acoustic()    { return new Fw_acoustic(); }

static float Fw_pickup_faustpower2_f(float value) {
	return value * value;
}
class Fw_pickup : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	int IOTA0;
	float fVec0[512];
	int iConst3;
	float fConst4;
	FAUSTFLOAT fHslider2;
	float fConst5;
	float fRec2[2];
	float fRec3[2];
	float fConst7;
	float fConst8;
	float fConst9;
	float fRec0[2];
	float fRec5[2];
	FAUSTFLOAT fHslider3;
 public:
	Fw_pickup() {}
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
		fConst1 = 3.1415927f / fConst0;
		float fConst2 = 0.5f * fConst0;
		iConst3 = int(fConst2) + 1;
		fConst4 = float(iConst3);
		fConst5 = fConst2 + -2.0f;
		float fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(942.4778f / fConst0, 1.5676547f)));
		fConst7 = std::min<float>(3.4028235e+38f, 1.0f / (fConst6 + 1.0f));
		fConst8 = fConst6 * fConst7;
		fConst9 = 2.0f * fConst8;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.8e+03f);
		fHslider1 = FAUSTFLOAT(2.0f);
		fHslider2 = FAUSTFLOAT(0.3f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 512; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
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
	virtual Fw_pickup* clone() {
		return new Fw_pickup();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Position", &fHslider2, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Peak", &fHslider0, FAUSTFLOAT(3.8e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(7.8f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Windings", &fHslider1, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0053f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = 1.0f / float(fHslider1);
		float fSlow2 = std::max<float>(std::fabs(fSlow1), 1.0f);
		float fSlow3 = fSlow2 * fSlow0;
		float fSlow4 = 1.0f / fSlow2;
		float fSlow5 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.0022f * float(fHslider2) + 0.0002f), fConst5));
		int iSlow6 = int(std::min<float>(fConst4, fSlow5));
		int iSlow7 = std::min<int>(iConst3, std::max<int>(0, iSlow6 + 1));
		float fSlow8 = std::floor(fSlow5);
		float fSlow9 = fSlow5 - fSlow8;
		int iSlow10 = std::min<int>(iConst3, std::max<int>(0, iSlow6));
		float fSlow11 = fSlow8 + (1.0f - fSlow5);
		float fSlow12 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * (fSlow1 + fSlow0) + 1.0f));
		float fSlow13 = 1.0f / Fw_pickup_faustpower2_f(fSlow2);
		float fSlow14 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			fVec0[IOTA0 & 511] = fTemp0;
			float fTemp1 = fRec2[1] + fSlow12 * (0.4f * (fTemp0 - (fSlow11 * fVec0[(IOTA0 - iSlow10) & 511] + fSlow9 * fVec0[(IOTA0 - iSlow7) & 511])) - fSlow4 * (fSlow1 * fRec2[1] + fSlow4 * (fSlow3 * fRec2[1] + fRec3[1])));
			fRec2[0] = 2.0f * fTemp1 - fRec2[1];
			float fTemp2 = fRec3[1] + fSlow3 * fTemp1;
			fRec3[0] = 2.0f * fTemp2 - fRec3[1];
			float fRec4 = fSlow13 * fTemp2;
			float fTemp3 = fRec4 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst9 * fTemp3;
			float fRec1 = fRec0[1] + fConst8 * fTemp3;
			float fTemp4 = fRec4 - fRec5[1];
			fRec5[0] = fRec5[1] + fConst9 * fTemp4;
			float fRec6 = fConst7 * fTemp4;
			float fTemp5 = fSlow14 * (fRec6 + 2.5118864f * fRec1);
			output0[i0] = FAUSTFLOAT(fTemp5);
			output1[i0] = FAUSTFLOAT(fTemp5);
			IOTA0 = IOTA0 + 1;
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFw_pickup()    { return new Fw_pickup(); }

/* link with : "" */
class Fs_ampinbox : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst7;
	float fConst10;
	float fConst11;
	float fConst14;
	float fConst17;
	float fConst18;
	float fConst21;
	float fConst24;
	float fConst25;
	float fConst26;
	float fConst27;
	FAUSTFLOAT fHslider0;
	float fConst29;
	float fConst30;
	float fConst31;
	float fConst32;
	FAUSTFLOAT fHslider1;
	float fConst34;
	float fConst35;
	float fRec30[2];
	float fConst37;
	float fConst38;
	float fRec28[2];
	float fConst40;
	float fConst41;
	float fRec26[2];
	float fConst43;
	float fConst44;
	float fRec24[2];
	float fRec21[2];
	float fRec22[2];
	float fConst46;
	float fConst47;
	float fConst48;
	float fRec19[2];
	FAUSTFLOAT fHslider2;
	float fRec32[2];
	float fConst49;
	float fConst50;
	float fRec15[2];
	float fConst51;
	float fRec16[2];
	float fConst52;
	float fConst53;
	float fRec12[2];
	float fRec13[2];
	float fConst54;
	float fConst55;
	float fConst56;
	float fRec9[2];
	float fRec10[2];
	float fConst57;
	float fConst58;
	float fConst59;
	float fRec6[2];
	float fRec7[2];
	float fConst60;
	float fConst61;
	float fConst62;
	float fRec3[2];
	float fConst63;
	float fRec4[2];
	float fConst64;
	float fConst65;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_ampinbox() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(14765.485f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(2.6e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 9801.77f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(468.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 3461.3418f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		float fConst19 = std::max<float>(0.001f, std::min<float>(125.0f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 628.31854f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(235.61945f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		float fConst28 = std::max<float>(0.001f, std::min<float>(7e+02f, fConst4)) / fConst0;
		fConst29 = 3769.9111f / (fConst0 * std::sin(6.2831855f * fConst28));
		fConst30 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst28, 1.5676547f)));
		fConst31 = tanhf(-0.2f);
		fConst32 = tanhf(0.25f);
		float fConst33 = std::tan(std::max<float>(0.0f, std::min<float>(219.91148f / fConst0, 1.5676547f)));
		fConst34 = std::min<float>(3.4028235e+38f, 1.0f / (fConst33 + 1.0f));
		fConst35 = 2.0f * fConst33 * fConst34;
		float fConst36 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst37 = fConst36 * std::min<float>(3.4028235e+38f, 1.0f / (fConst36 + 1.0f));
		fConst38 = 2.0f * fConst37;
		float fConst39 = std::tan(std::max<float>(0.0f, std::min<float>(251.32741f / fConst0, 1.5676547f)));
		fConst40 = std::min<float>(3.4028235e+38f, 1.0f / (fConst39 + 1.0f));
		fConst41 = 2.0f * fConst39 * fConst40;
		float fConst42 = std::tan(std::max<float>(0.0f, std::min<float>(25132.742f / fConst0, 1.5676547f)));
		fConst43 = fConst42 * std::min<float>(3.4028235e+38f, 1.0f / (fConst42 + 1.0f));
		fConst44 = 2.0f * fConst43;
		float fConst45 = std::tan(std::max<float>(0.0f, std::min<float>(7853.9814f / fConst0, 1.5676547f)));
		fConst46 = std::min<float>(3.4028235e+38f, 1.0f / (fConst45 + 1.0f));
		fConst47 = fConst45 * fConst46;
		fConst48 = 2.0f * fConst47;
		fConst49 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst50 = 2.0f * fConst49;
		fConst51 = 2.0f * fConst26;
		fConst52 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst53 = fConst24 * fConst52;
		fConst54 = 995.81775f / fConst20;
		fConst55 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst56 = fConst17 * fConst55;
		fConst57 = 2450.4424f / fConst13;
		fConst58 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst59 = fConst10 * fConst58;
		fConst60 = 17430.283f / fConst6;
		fConst61 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst62 = 2.0f * fConst61;
		fConst63 = 2.0f * fConst1;
		fConst64 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst65 = 2.0f * fConst64;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.0f);
		fHslider1 = FAUSTFLOAT(2e+01f);
		fHslider2 = FAUSTFLOAT(3.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec30[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec28[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec26[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec24[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec21[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec22[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec19[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec32[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec15[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec16[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec12[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec13[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec9[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec10[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec6[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec3[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec4[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec0[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec1[l19] = 0.0f;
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
	virtual Fs_ampinbox* clone() {
		return new Fs_ampinbox();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider1, FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Middle", &fHslider0, FAUSTFLOAT(3.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Treble", &fHslider2, FAUSTFLOAT(3.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = fConst29 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0));
		float fSlow3 = ((iSlow1) ? fConst29 : fSlow2);
		float fSlow4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst30 * (fConst30 + fSlow3) + 1.0f));
		float fSlow5 = std::max<float>(std::fabs(fSlow3), 1.0f);
		float fSlow6 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow7 = ((iSlow1) ? fSlow2 : fConst29);
		float fSlow8 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow9 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow6 * (float(input0[i0]) + float(input1[i0])) + 0.25f) - fRec30[1] - fConst32;
			fRec30[0] = fRec30[1] + fConst35 * fTemp0;
			float fRec31 = fConst34 * fTemp0;
			float fTemp1 = fRec31 - fRec28[1];
			fRec28[0] = fRec28[1] + fConst38 * fTemp1;
			float fRec29 = fRec28[1] + fConst37 * fTemp1;
			float fTemp2 = tanhf(2.5f * fRec29 + -0.2f) - fRec26[1] - fConst31;
			fRec26[0] = fRec26[1] + fConst41 * fTemp2;
			float fRec27 = fConst40 * fTemp2;
			float fTemp3 = fRec27 - fRec24[1];
			fRec24[0] = fRec24[1] + fConst44 * fTemp3;
			float fRec25 = fRec24[1] + fConst43 * fTemp3;
			float fTemp4 = fRec25 - (fSlow3 * fRec21[1] + (fConst30 * fSlow5 * fRec21[1] + fRec22[1]) / fSlow5) / fSlow5;
			float fTemp5 = fRec21[1] + fConst30 * fSlow5 * fTemp4 * fSlow4;
			fRec21[0] = 2.0f * fTemp5 - fRec21[1];
			float fTemp6 = fRec22[1] + fConst30 * fSlow5 * fTemp5;
			fRec22[0] = 2.0f * fTemp6 - fRec22[1];
			float fRec23 = fTemp4 * fSlow4 + (fTemp5 * fSlow7 + fTemp6 / fSlow5) / fSlow5;
			float fTemp7 = fRec23 - fRec19[1];
			fRec19[0] = fRec19[1] + fConst48 * fTemp7;
			float fRec20 = fConst46 * fTemp7;
			float fTemp8 = fRec23 - fRec32[1];
			fRec32[0] = fRec32[1] + fConst48 * fTemp8;
			float fRec33 = fRec32[1] + fConst47 * fTemp8;
			float fTemp9 = fRec33 + fSlow8 * fRec20;
			float fTemp10 = fTemp9 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst50 * fTemp10;
			float fTemp11 = fRec15[1] + fConst49 * fTemp10;
			fRec16[0] = fRec16[1] + fConst51 * fTemp11;
			float fRec17 = fTemp11;
			float fRec18 = fRec16[1] + fConst26 * fTemp11;
			float fTemp12 = fTemp9 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp13 = fRec12[1] + fConst53 * fTemp12;
			fRec12[0] = 2.0f * fTemp13 - fRec12[1];
			float fTemp14 = fRec13[1] + fConst24 * fTemp13;
			fRec13[0] = 2.0f * fTemp14 - fRec13[1];
			float fRec14 = fConst52 * fTemp12 + fConst25 * (fConst25 * fTemp14 + fConst54 * fTemp13);
			float fTemp15 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp16 = fRec9[1] + fConst56 * fTemp15;
			fRec9[0] = 2.0f * fTemp16 - fRec9[1];
			float fTemp17 = fRec10[1] + fConst17 * fTemp16;
			fRec10[0] = 2.0f * fTemp17 - fRec10[1];
			float fRec11 = fConst55 * fTemp15 + fConst18 * (fConst18 * fTemp17 + fConst57 * fTemp16);
			float fTemp18 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp19 = fRec6[1] + fConst59 * fTemp18;
			fRec6[0] = 2.0f * fTemp19 - fRec6[1];
			float fTemp20 = fRec7[1] + fConst10 * fTemp19;
			fRec7[0] = 2.0f * fTemp20 - fRec7[1];
			float fRec8 = fConst58 * fTemp18 + fConst11 * (fConst11 * fTemp20 + fConst60 * fTemp19);
			float fTemp21 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst62 * fTemp21;
			float fTemp22 = fRec3[1] + fConst61 * fTemp21;
			fRec4[0] = fRec4[1] + fConst63 * fTemp22;
			float fRec5 = fRec4[1] + fConst1 * fTemp22;
			float fTemp23 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst65 * fTemp23;
			float fTemp24 = fRec0[1] + fConst64 * fTemp23;
			fRec1[0] = fRec1[1] + fConst63 * fTemp24;
			float fRec2 = fRec1[1] + fConst1 * fTemp24;
			float fTemp25 = fSlow9 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp25);
			output1[i0] = FAUSTFLOAT(fTemp25);
			fRec30[1] = fRec30[0];
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec19[1] = fRec19[0];
			fRec32[1] = fRec32[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFs_ampinbox()    { return new Fs_ampinbox(); }

/* link with : "" */
class Fs_xover : public dsp {
 private:
	float fConst0;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fVec0[2];
	int fSampleRate;
	float fConst2;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	float fConst3;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_xover() {}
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
		fConst0 = tanhf(0.15f);
		float fConst1 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst2 = std::pow(0.995f, 4.41e+04f / fConst1);
		fConst3 = 3.1415927f / fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.15f);
		fHslider1 = FAUSTFLOAT(2e+01f);
		fHslider2 = FAUSTFLOAT(4.2e+03f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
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
	virtual Fs_xover* clone() {
		return new Fs_xover();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider1, FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(46.0f), FAUSTFLOAT(0.046f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Cough", &fHslider0, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0008f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(4.2e+03f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(1.1e+04f), FAUSTFLOAT(10.4f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * float(fHslider2), 1.5676547f)));
		float fSlow3 = fSlow2 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 + 1.0f));
		float fSlow4 = 2.0f * fSlow3;
		float fSlow5 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -3.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow1 * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = tanhf(float((fTemp0 > 0.0f) - (fTemp0 < 0.0f)) * std::max<float>(0.0f, std::fabs(fTemp0) - fSlow0) + 0.15f);
			fVec0[0] = fTemp1 - fConst0;
			fRec2[0] = fConst2 * fRec2[1] + fTemp1 - fVec0[1] - fConst0;
			float fTemp2 = fRec2[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow4 * fTemp2;
			float fRec1 = fRec0[1] + fSlow3 * fTemp2;
			float fTemp3 = fSlow5 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp3);
			output1[i0] = FAUSTFLOAT(fTemp3);
			fVec0[1] = fVec0[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFs_xover()    { return new Fs_xover(); }

/* link with : "" */
class Fs_bitedrive : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	float fConst3;
	float fRec7[2];
	float fRec8[2];
	float fRec3[2];
	float fRec4[2];
	FAUSTFLOAT fHslider1;
	float fConst4;
	float fConst5;
	float fRec0[2];
	float fConst6;
	float fRec1[2];
	float fConst7;
	float fRec14[2];
	float fRec15[2];
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fConst8;
	float fRec13[2];
	float fConst10;
	float fConst11;
	float fRec11[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_bitedrive() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(20420.352f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 1.4142135f;
		fConst3 = 3.1415927f / fConst0;
		fConst4 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst5 = 2.0f * fConst4;
		fConst6 = 2.0f * fConst1;
		fConst7 = tanhf(0.2f);
		fConst8 = std::pow(0.995f, 4.41e+04f / fConst0);
		float fConst9 = std::tan(std::max<float>(0.0f, std::min<float>(7853.9814f / fConst0, 1.5676547f)));
		fConst10 = fConst9 * std::min<float>(3.4028235e+38f, 1.0f / (fConst9 + 1.0f));
		fConst11 = 2.0f * fConst10;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(6e+02f);
		fHslider1 = FAUSTFLOAT(22.0f);
		fHslider2 = FAUSTFLOAT(14.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec7[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec8[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec4[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec0[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec14[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec15[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec0[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec13[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec11[l10] = 0.0f;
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
	virtual Fs_bitedrive* clone() {
		return new Fs_bitedrive();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Split", &fHslider0, FAUSTFLOAT(6e+02f), FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(2.5e+03f), FAUSTFLOAT(2.35f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Low gain", &fHslider2, FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(44.0f), FAUSTFLOAT(0.044f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("High gain", &fHslider1, FAUSTFLOAT(22.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.4142135f;
		float fSlow2 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = 2.0f * fSlow0;
		float fSlow5 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow6 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow7 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -5.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = fTemp0 - (fSlow1 * fRec7[1] + fRec8[1]);
			fRec7[0] = fRec7[1] + fSlow3 * fTemp1;
			float fTemp2 = fRec7[1] + fSlow2 * fTemp1;
			fRec8[0] = fRec8[1] + fSlow4 * fTemp2;
			float fRec9 = fTemp2;
			float fRec10 = fRec8[1] + fSlow0 * fTemp2;
			float fTemp3 = fRec10 + 1.4142135f * fRec9;
			float fTemp4 = fTemp0 - (fTemp3 + fSlow1 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow3 * fTemp4;
			float fTemp5 = fRec3[1] + fSlow2 * fTemp4;
			fRec4[0] = fRec4[1] + fSlow4 * fTemp5;
			float fRec5 = fTemp5;
			float fRec6 = fRec4[1] + fSlow0 * fTemp5;
			float fTemp6 = fSlow5 * (fTemp0 - (1.4142135f * (fRec9 + fRec5) + fRec10 + fRec6));
			float fTemp7 = 1.1565176f * float((fTemp6 > 0.0f) - (fTemp6 < 0.0f)) * (1.0f - std::exp(-(2.0f * std::fabs(fTemp6))));
			float fTemp8 = fTemp7 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst5 * fTemp8;
			float fTemp9 = fRec0[1] + fConst4 * fTemp8;
			fRec1[0] = fRec1[1] + fConst6 * fTemp9;
			float fRec2 = fRec1[1] + fConst1 * fTemp9;
			float fTemp10 = fRec10 - (fSlow1 * fRec14[1] + fRec15[1]);
			fRec14[0] = fRec14[1] + fSlow3 * fTemp10;
			float fTemp11 = fRec14[1] + fSlow2 * fTemp10;
			fRec15[0] = fRec15[1] + fSlow4 * fTemp11;
			float fRec16 = fRec15[1] + fSlow0 * fTemp11;
			float fTemp12 = tanhf(fSlow6 * fRec16 + 0.2f);
			fVec0[0] = fTemp12 - fConst7;
			fRec13[0] = fConst8 * fRec13[1] + fTemp12 - fVec0[1] - fConst7;
			float fTemp13 = fRec13[0] - fRec11[1];
			fRec11[0] = fRec11[1] + fConst11 * fTemp13;
			float fRec12 = fRec11[1] + fConst10 * fTemp13;
			float fTemp14 = fSlow7 * (fRec12 + 0.7f * fRec2);
			output0[i0] = FAUSTFLOAT(fTemp14);
			output1[i0] = FAUSTFLOAT(fTemp14);
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fVec0[1] = fVec0[0];
			fRec13[1] = fRec13[0];
			fRec11[1] = fRec11[0];
		}
	}
};
dsp* makeFs_bitedrive()    { return new Fs_bitedrive(); }
