// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

class Fc_fmself : public dsp {
 private:
	int IOTA0;
	float fVec0[2048];
	int fSampleRate;
	int iConst2;
	float fConst3;
	FAUSTFLOAT fHslider0;
	float fConst4;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	float fConst6;
	float fVec1[2048];
	float fRec2[2];
 public:
	Fc_fmself() {}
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
		float fConst1 = 0.5f * fConst0;
		iConst2 = int(fConst1) + 1;
		fConst3 = float(iConst2);
		fConst4 = 3.1415927f / fConst0;
		fConst5 = 0.004f * fConst0;
		fConst6 = fConst1 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(9e+02f);
		fHslider1 = FAUSTFLOAT(0.35f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2048; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2048; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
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
	virtual Fc_fmself* clone() {
		return new Fc_fmself();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Focus", &fHslider0, FAUSTFLOAT(9e+02f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(6e+03f), FAUSTFLOAT(5.9f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Burn", &fHslider1, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 + 1.0f));
		float fSlow2 = 2.0f * fSlow1;
		float fSlow3 = 3.0f * float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[IOTA0 & 2047] = fTemp0;
			float fTemp1 = fTemp0 - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow2 * fTemp1;
			float fRec1 = fRec0[1] + fSlow1 * fTemp1;
			float fTemp2 = std::max<float>(0.0f, std::min<float>(fConst5 * (std::max<float>(-0.98f, std::min<float>(0.98f, fSlow3 * fRec1)) + 1.0f), fConst6));
			int iTemp3 = int(std::min<float>(fConst3, fTemp2));
			float fTemp4 = std::floor(fTemp2);
			output0[i0] = FAUSTFLOAT(fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp3))) & 2047] * (fTemp4 + (1.0f - fTemp2)) + (fTemp2 - fTemp4) * fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp3 + 1))) & 2047]);
			float fTemp5 = float(input1[i0]);
			fVec1[IOTA0 & 2047] = fTemp5;
			float fTemp6 = fTemp5 - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow2 * fTemp6;
			float fRec3 = fRec2[1] + fSlow1 * fTemp6;
			float fTemp7 = std::max<float>(0.0f, std::min<float>(fConst5 * (std::max<float>(-0.98f, std::min<float>(0.98f, fSlow3 * fRec3)) + 1.0f), fConst6));
			int iTemp8 = int(std::min<float>(fConst3, fTemp7));
			float fTemp9 = std::floor(fTemp7);
			output1[i0] = FAUSTFLOAT(fVec1[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp8))) & 2047] * (fTemp9 + (1.0f - fTemp7)) + (fTemp7 - fTemp9) * fVec1[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp8 + 1))) & 2047]);
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFc_fmself()    { return new Fc_fmself(); }

class Fc_logic : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	int fSampleRate;
	float fConst0;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	float fVec1[2];
	float fRec1[2];
 public:
	Fc_logic() {}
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
		fConst0 = std::pow(0.995f, 4.41e+04f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate))));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(4e+01f);
		fHslider1 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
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
	virtual Fc_logic* clone() {
		return new Fc_logic();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Mask", &fHslider0, FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(127.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		int iSlow0 = int(float(fHslider0));
		float fSlow1 = float(fHslider1);
		float fSlow2 = 1.0f - fSlow1;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = float((int(127.0f * fTemp0) ^ iSlow0) - iSlow0);
			fVec0[0] = fTemp1;
			fRec0[0] = fConst0 * fRec0[1] + 0.007874016f * (fTemp1 - fVec0[1]);
			output0[i0] = FAUSTFLOAT(fSlow2 * fTemp0 + fSlow1 * fRec0[0]);
			float fTemp2 = float(input1[i0]);
			float fTemp3 = float((int(127.0f * fTemp2) ^ iSlow0) - iSlow0);
			fVec1[0] = fTemp3;
			fRec1[0] = fConst0 * fRec1[1] + 0.007874016f * (fTemp3 - fVec1[1]);
			output1[i0] = FAUSTFLOAT(fSlow2 * fTemp2 + fSlow1 * fRec1[0]);
			fVec0[1] = fVec0[0];
			fRec0[1] = fRec0[0];
			fVec1[1] = fVec1[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFc_logic()    { return new Fc_logic(); }

class Fc_square : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fConst3;
	float fRec3[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	int iVec0[2];
	float fRec4[2];
	float fRec0[2];
	float fRec1[2];
	float fRec8[2];
	int iVec1[2];
	float fRec9[2];
	float fRec5[2];
	float fRec6[2];
 public:
	Fc_square() {}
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
		fConst3 = std::exp(-(333.33334f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(4.5e+03f);
		fHslider1 = FAUSTFLOAT(0.12f);
		fHslider2 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.01f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec0[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec4[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec8[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iVec1[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec9[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec5[l8] = 0.0f;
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
	virtual Fc_square* clone() {
		return new Fc_square();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Sustain", &fHslider1, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00098f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Width", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-0.8f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0016f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Gate", &fHslider3, FAUSTFLOAT(0.01f), FAUSTFLOAT(0.001f), FAUSTFLOAT(0.1f), FAUSTFLOAT(9.9e-05f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(4.5e+03f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(13.4f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.4142135f;
		float fSlow2 = float(fHslider1);
		int iSlow3 = std::fabs(fSlow2) < 1.1920929e-07f;
		float fSlow4 = ((iSlow3) ? 0.0f : std::exp(-(fConst2 / ((iSlow3) ? 1.0f : fSlow2))));
		float fSlow5 = float(fHslider2);
		float fSlow6 = float(fHslider3);
		float fSlow7 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow8 = 2.0f * fSlow7;
		float fSlow9 = 2.0f * fSlow0;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec3[1]) ? fConst3 : fSlow4);
			fRec3[0] = fTemp1 * (1.0f - fTemp2) + fRec3[1] * fTemp2;
			float fTemp3 = fTemp0 - fSlow5 * fRec3[0];
			int iTemp4 = (fRec3[0] > fSlow6) * ((fTemp3 > 0.0f) - (fTemp3 < 0.0f));
			iVec0[0] = iTemp4;
			fRec4[0] = 0.3f * (fRec4[1] + std::min<float>(3.4028235e+38f, float(iVec0[1] - iTemp4)));
			float fTemp5 = (fRec4[0] + float(iTemp4)) * std::min<float>(1.0f, 4.0f * fRec3[0]);
			float fTemp6 = fTemp5 - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow8 * fTemp6;
			float fTemp7 = fRec0[1] + fSlow7 * fTemp6;
			fRec1[0] = fRec1[1] + fSlow9 * fTemp7;
			float fRec2 = fRec1[1] + fSlow0 * fTemp7;
			output0[i0] = FAUSTFLOAT(0.4f * fRec2);
			float fTemp8 = float(input1[i0]);
			float fTemp9 = std::fabs(fTemp8);
			float fTemp10 = ((fTemp9 > fRec8[1]) ? fConst3 : fSlow4);
			fRec8[0] = fTemp9 * (1.0f - fTemp10) + fRec8[1] * fTemp10;
			float fTemp11 = fTemp8 - fSlow5 * fRec8[0];
			int iTemp12 = (fRec8[0] > fSlow6) * ((fTemp11 > 0.0f) - (fTemp11 < 0.0f));
			iVec1[0] = iTemp12;
			fRec9[0] = 0.3f * (fRec9[1] + std::min<float>(3.4028235e+38f, float(iVec1[1] - iTemp12)));
			float fTemp13 = (fRec9[0] + float(iTemp12)) * std::min<float>(1.0f, 4.0f * fRec8[0]);
			float fTemp14 = fTemp13 - (fSlow1 * fRec5[1] + fRec6[1]);
			fRec5[0] = fRec5[1] + fSlow8 * fTemp14;
			float fTemp15 = fRec5[1] + fSlow7 * fTemp14;
			fRec6[0] = fRec6[1] + fSlow9 * fTemp15;
			float fRec7 = fRec6[1] + fSlow0 * fTemp15;
			output1[i0] = FAUSTFLOAT(0.4f * fRec7);
			fRec3[1] = fRec3[0];
			iVec0[1] = iVec0[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec8[1] = fRec8[0];
			iVec1[1] = iVec1[0];
			fRec9[1] = fRec9[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFc_square()    { return new Fc_square(); }

class Fc_tapeharm : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	float fConst6;
	float fConst7;
	float fConst8;
	float fRec5[2];
	FAUSTFLOAT fHslider2;
	float fRec7[2];
	FAUSTFLOAT fHslider3;
	float fRec3[2];
	float fRec9[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider4;
	float fRec16[2];
	float fRec18[2];
	float fRec14[2];
	float fRec20[2];
	float fRec11[2];
	float fRec12[2];
 public:
	Fc_tapeharm() {}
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
		fConst3 = 376.99112f / fConst0;
		fConst4 = 3.1415927f / fConst0;
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(10995.574f / fConst0, 1.5676547f)));
		fConst6 = std::min<float>(3.4028235e+38f, 1.0f / (fConst5 + 1.0f));
		fConst7 = fConst5 * fConst6;
		fConst8 = 2.0f * fConst7;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.0f);
		fHslider1 = FAUSTFLOAT(7e+01f);
		fHslider2 = FAUSTFLOAT(9.0f);
		fHslider3 = FAUSTFLOAT(1e+01f);
		fHslider4 = FAUSTFLOAT(-5.0f);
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
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec16[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec18[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec14[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec20[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec11[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec12[l11] = 0.0f;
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
	virtual Fc_tapeharm* clone() {
		return new Fc_tapeharm();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider3, FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Head bump", &fHslider0, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.009f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Bump at", &fHslider1, FAUSTFLOAT(7e+01f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.16f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Output", &fHslider4, FAUSTFLOAT(-5.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider2, "5", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Emphasis", &fHslider2, FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.015f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = std::max<float>(0.001f, std::min<float>(float(fHslider1), fConst1));
		float fSlow3 = std::sin(fConst2 * fSlow2);
		float fSlow4 = fConst3 * (std::pow(1e+01f, 0.05f * std::fabs(fSlow0)) / fSlow3);
		float fSlow5 = fConst3 / fSlow3;
		float fSlow6 = ((iSlow1) ? fSlow5 : fSlow4);
		float fSlow7 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * fSlow2, 1.5676547f)));
		float fSlow8 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow7 * (fSlow7 + fSlow6) + 1.0f));
		float fSlow9 = std::max<float>(std::fabs(fSlow6), 1.0f);
		float fSlow10 = 0.05f * float(fHslider2);
		float fSlow11 = std::pow(1e+01f, fSlow10);
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = std::pow(1e+01f, -fSlow10);
		float fSlow14 = ((iSlow1) ? fSlow4 : fSlow5);
		float fSlow15 = std::pow(1e+01f, 0.05f * float(fHslider4));
		float fSlow16 = fSlow9 * fSlow8;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - fRec5[1];
			fRec5[0] = fRec5[1] + fConst8 * fTemp1;
			float fRec6 = fConst6 * fTemp1;
			float fTemp2 = fTemp0 - fRec7[1];
			fRec7[0] = fRec7[1] + fConst8 * fTemp2;
			float fRec8 = fRec7[1] + fConst7 * fTemp2;
			float fTemp3 = fRec8 + fSlow11 * fRec6;
			float fTemp4 = fSlow12 * (fTemp3 / std::pow(std::pow(std::fabs(fSlow12 * fTemp3), 1.6f) + 1.0f, 0.625f));
			float fTemp5 = fTemp4 - fRec3[1];
			fRec3[0] = fRec3[1] + fConst8 * fTemp5;
			float fRec4 = fConst6 * fTemp5;
			float fTemp6 = fTemp4 - fRec9[1];
			fRec9[0] = fRec9[1] + fConst8 * fTemp6;
			float fRec10 = fRec9[1] + fConst7 * fTemp6;
			float fTemp7 = fRec10 + fSlow13 * fRec4 - (fSlow6 * fRec0[1] + (fSlow7 * fSlow9 * fRec0[1] + fRec1[1]) / fSlow9) / fSlow9;
			float fTemp8 = fRec0[1] + fSlow7 * fSlow9 * fTemp7 * fSlow8;
			fRec0[0] = 2.0f * fTemp8 - fRec0[1];
			float fTemp9 = fRec1[1] + fSlow7 * fSlow9 * fTemp8;
			fRec1[0] = 2.0f * fTemp9 - fRec1[1];
			float fRec2 = fTemp7 * fSlow8 + (fTemp8 * fSlow14 + fTemp9 / fSlow9) / fSlow9;
			output0[i0] = FAUSTFLOAT(fSlow15 * fRec2);
			float fTemp10 = float(input1[i0]);
			float fTemp11 = fTemp10 - fRec16[1];
			fRec16[0] = fRec16[1] + fConst8 * fTemp11;
			float fRec17 = fConst6 * fTemp11;
			float fTemp12 = fTemp10 - fRec18[1];
			fRec18[0] = fRec18[1] + fConst8 * fTemp12;
			float fRec19 = fRec18[1] + fConst7 * fTemp12;
			float fTemp13 = fRec19 + fSlow11 * fRec17;
			float fTemp14 = fSlow12 * (fTemp13 / std::pow(std::pow(std::fabs(fSlow12 * fTemp13), 1.6f) + 1.0f, 0.625f));
			float fTemp15 = fTemp14 - fRec14[1];
			fRec14[0] = fRec14[1] + fConst8 * fTemp15;
			float fRec15 = fConst6 * fTemp15;
			float fTemp16 = fTemp14 - fRec20[1];
			fRec20[0] = fRec20[1] + fConst8 * fTemp16;
			float fRec21 = fRec20[1] + fConst7 * fTemp16;
			float fTemp17 = fRec21 + fSlow13 * fRec15 - (fSlow6 * fRec11[1] + (fSlow7 * fSlow9 * fRec11[1] + fRec12[1]) / fSlow9) / fSlow9;
			float fTemp18 = fRec11[1] + fSlow7 * fSlow16 * fTemp17;
			fRec11[0] = 2.0f * fTemp18 - fRec11[1];
			float fTemp19 = fRec12[1] + fSlow7 * fSlow9 * fTemp18;
			fRec12[0] = 2.0f * fTemp19 - fRec12[1];
			float fRec13 = fSlow8 * fTemp17 + (fSlow14 * fTemp18 + fTemp19 / fSlow9) / fSlow9;
			output1[i0] = FAUSTFLOAT(fSlow15 * fRec13);
			fRec5[1] = fRec5[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec9[1] = fRec9[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec16[1] = fRec16[0];
			fRec18[1] = fRec18[0];
			fRec14[1] = fRec14[0];
			fRec20[1] = fRec20[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
		}
	}
};
dsp* makeFc_tapeharm()    { return new Fc_tapeharm(); }

/* link with : "" */
class Fc_speakerrip : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	float fConst3;
	FAUSTFLOAT fHslider1;
	float fRec3[2];
	float fRec4[2];
	float fConst4;
	float fConst5;
	float fRec0[2];
	float fConst6;
	float fRec1[2];
	float fRec9[2];
	float fRec10[2];
	float fRec6[2];
	float fRec7[2];
 public:
	Fc_speakerrip() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 1.4142135f;
		fConst3 = 3.1415927f / fConst0;
		fConst4 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst5 = 2.0f * fConst4;
		fConst6 = 2.0f * fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.8e+03f);
		fHslider1 = FAUSTFLOAT(24.0f);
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
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec9[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec10[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec6[l6] = 0.0f;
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
	virtual Fc_speakerrip* clone() {
		return new Fc_speakerrip();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Tear", &fHslider1, FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rattle", &fHslider0, FAUSTFLOAT(1.8e+03f), FAUSTFLOAT(4e+02f), FAUSTFLOAT(6e+03f), FAUSTFLOAT(5.6f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * float(fHslider0), 1.5676547f)));
		float fSlow1 = -0.5f - fSlow0;
		float fSlow2 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow3 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * (fSlow0 + 0.5f) + 1.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fRec3[1] + fSlow3 * (tanhf(fSlow2 * fTemp0 * float(fTemp0 > 0.0f)) + fSlow1 * fRec3[1] - fRec4[1]);
			fRec3[0] = 2.0f * fTemp1 - fRec3[1];
			fRec4[0] = 2.0f * (fRec4[1] + fSlow0 * fTemp1) - fRec4[1];
			float fRec5 = fTemp1;
			float fTemp2 = fTemp0 + 0.5f * fRec5;
			float fTemp3 = fTemp2 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst5 * fTemp3;
			float fTemp4 = fRec0[1] + fConst4 * fTemp3;
			fRec1[0] = fRec1[1] + fConst6 * fTemp4;
			float fRec2 = fRec1[1] + fConst1 * fTemp4;
			output0[i0] = FAUSTFLOAT(fRec2);
			float fTemp5 = float(input1[i0]);
			float fTemp6 = fRec9[1] + fSlow3 * (tanhf(fSlow2 * fTemp5 * float(fTemp5 > 0.0f)) + fSlow1 * fRec9[1] - fRec10[1]);
			fRec9[0] = 2.0f * fTemp6 - fRec9[1];
			fRec10[0] = 2.0f * (fRec10[1] + fSlow0 * fTemp6) - fRec10[1];
			float fRec11 = fTemp6;
			float fTemp7 = fTemp5 + 0.5f * fRec11;
			float fTemp8 = fTemp7 - (fConst2 * fRec6[1] + fRec7[1]);
			fRec6[0] = fRec6[1] + fConst5 * fTemp8;
			float fTemp9 = fRec6[1] + fConst4 * fTemp8;
			fRec7[0] = fRec7[1] + fConst6 * fTemp9;
			float fRec8 = fRec7[1] + fConst1 * fTemp9;
			output1[i0] = FAUSTFLOAT(fRec8);
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
		}
	}
};
dsp* makeFc_speakerrip()    { return new Fc_speakerrip(); }

class Fc_noisemod : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider1;
	int iRec3[2];
	float fConst2;
	float fConst3;
	float fRec4[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	float fRec8[2];
	float fRec5[2];
	float fRec6[2];
 public:
	Fc_noisemod() {}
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
		fConst2 = std::exp(-(2e+01f / fConst0));
		fConst3 = std::exp(-(333.33334f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.5e+03f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec3[l0] = 0;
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
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec8[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec6[l6] = 0.0f;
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
	virtual Fc_noisemod* clone() {
		return new Fc_noisemod();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Grit at", &fHslider0, FAUSTFLOAT(3.5e+03f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.7f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.3f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0057f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Amount", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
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
		float fSlow5 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * (fSlow1 + fSlow0) + 1.0f));
		float fSlow6 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iRec3[0] = 1103515245 * iRec3[1] + 12345;
			float fTemp0 = float(iRec3[0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = std::fabs(fTemp1);
			float fTemp3 = ((fTemp2 > fRec4[1]) ? fConst3 : fConst2);
			fRec4[0] = fTemp2 * (1.0f - fTemp3) + fRec4[1] * fTemp3;
			float fTemp4 = fRec0[1] + fSlow5 * (4.656613e-10f * fRec4[0] * fTemp0 - fSlow4 * (fSlow1 * fRec0[1] + fSlow4 * (fSlow3 * fRec0[1] + fRec1[1])));
			fRec0[0] = 2.0f * fTemp4 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow3 * fTemp4) - fRec1[1];
			float fRec2 = fSlow4 * fTemp4;
			output0[i0] = FAUSTFLOAT(fTemp1 + fSlow6 * fRec2);
			float fTemp5 = float(input1[i0]);
			float fTemp6 = std::fabs(fTemp5);
			float fTemp7 = ((fTemp6 > fRec8[1]) ? fConst3 : fConst2);
			fRec8[0] = fTemp6 * (1.0f - fTemp7) + fRec8[1] * fTemp7;
			float fTemp8 = fRec5[1] + fSlow5 * (4.656613e-10f * fRec8[0] * fTemp0 - fSlow4 * (fSlow1 * fRec5[1] + fSlow4 * (fSlow3 * fRec5[1] + fRec6[1])));
			fRec5[0] = 2.0f * fTemp8 - fRec5[1];
			fRec6[0] = 2.0f * (fRec6[1] + fSlow3 * fTemp8) - fRec6[1];
			float fRec7 = fSlow4 * fTemp8;
			output1[i0] = FAUSTFLOAT(fTemp5 + fSlow6 * fRec7);
			iRec3[1] = iRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec8[1] = fRec8[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFc_noisemod()    { return new Fc_noisemod(); }

/* link with : "" */
class Fc_lowdrive : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec4[2];
	float fRec5[2];
	float fRec0[2];
	float fRec1[2];
	float fRec10[2];
	float fRec11[2];
	FAUSTFLOAT fHslider1;
	float fConst3;
	float fConst4;
	float fRec8[2];
	FAUSTFLOAT fHslider2;
	float fRec17[2];
	float fRec18[2];
	float fRec13[2];
	float fRec14[2];
	float fRec23[2];
	float fRec24[2];
	float fRec21[2];
 public:
	Fc_lowdrive() {}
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
		float fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(7853.9814f / fConst0, 1.5676547f)));
		fConst3 = fConst2 * std::min<float>(3.4028235e+38f, 1.0f / (fConst2 + 1.0f));
		fConst4 = 2.0f * fConst3;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.8e+02f);
		fHslider1 = FAUSTFLOAT(2e+01f);
		fHslider2 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec4[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec5[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec10[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec11[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec8[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec17[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec18[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec13[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec14[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec23[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec24[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec21[l13] = 0.0f;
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
	virtual Fc_lowdrive* clone() {
		return new Fc_lowdrive();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Split", &fHslider0, FAUSTFLOAT(1.8e+02f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(0.74f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider1, FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.04f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Heat", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.4142135f;
		float fSlow2 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = 2.0f * fSlow0;
		float fSlow5 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow6 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - (fSlow1 * fRec4[1] + fRec5[1]);
			fRec4[0] = fRec4[1] + fSlow3 * fTemp1;
			float fTemp2 = fRec4[1] + fSlow2 * fTemp1;
			fRec5[0] = fRec5[1] + fSlow4 * fTemp2;
			float fRec6 = fTemp2;
			float fRec7 = fRec5[1] + fSlow0 * fTemp2;
			float fTemp3 = fRec7 + 1.4142135f * fRec6;
			float fTemp4 = fTemp0 - (fTemp3 + fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow3 * fTemp4;
			float fTemp5 = fRec0[1] + fSlow2 * fTemp4;
			fRec1[0] = fRec1[1] + fSlow4 * fTemp5;
			float fRec2 = fTemp5;
			float fRec3 = fRec1[1] + fSlow0 * fTemp5;
			float fTemp6 = fRec7 - (fSlow1 * fRec10[1] + fRec11[1]);
			fRec10[0] = fRec10[1] + fSlow3 * fTemp6;
			float fTemp7 = fRec10[1] + fSlow2 * fTemp6;
			fRec11[0] = fRec11[1] + fSlow4 * fTemp7;
			float fRec12 = fRec11[1] + fSlow0 * fTemp7;
			float fTemp8 = tanhf(fSlow5 * fRec12) - fRec8[1];
			fRec8[0] = fRec8[1] + fConst4 * fTemp8;
			float fRec9 = fRec8[1] + fConst3 * fTemp8;
			output0[i0] = FAUSTFLOAT(fTemp0 + fSlow6 * fRec9 - (1.4142135f * (fRec6 + fRec2) + fRec7 + fRec3));
			float fTemp9 = float(input1[i0]);
			float fTemp10 = fTemp9 - (fSlow1 * fRec17[1] + fRec18[1]);
			fRec17[0] = fRec17[1] + fSlow3 * fTemp10;
			float fTemp11 = fRec17[1] + fSlow2 * fTemp10;
			fRec18[0] = fRec18[1] + fSlow4 * fTemp11;
			float fRec19 = fTemp11;
			float fRec20 = fRec18[1] + fSlow0 * fTemp11;
			float fTemp12 = fRec20 + 1.4142135f * fRec19;
			float fTemp13 = fTemp9 - (fTemp12 + fSlow1 * fRec13[1] + fRec14[1]);
			fRec13[0] = fRec13[1] + fSlow3 * fTemp13;
			float fTemp14 = fRec13[1] + fSlow2 * fTemp13;
			fRec14[0] = fRec14[1] + fSlow4 * fTemp14;
			float fRec15 = fTemp14;
			float fRec16 = fRec14[1] + fSlow0 * fTemp14;
			float fTemp15 = fRec20 - (fSlow1 * fRec23[1] + fRec24[1]);
			fRec23[0] = fRec23[1] + fSlow3 * fTemp15;
			float fTemp16 = fRec23[1] + fSlow2 * fTemp15;
			fRec24[0] = fRec24[1] + fSlow4 * fTemp16;
			float fRec25 = fRec24[1] + fSlow0 * fTemp16;
			float fTemp17 = tanhf(fSlow5 * fRec25) - fRec21[1];
			fRec21[0] = fRec21[1] + fConst4 * fTemp17;
			float fRec22 = fRec21[1] + fConst3 * fTemp17;
			output1[i0] = FAUSTFLOAT(fTemp9 + fSlow6 * fRec22 - (1.4142135f * (fRec19 + fRec15) + fRec20 + fRec16));
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec8[1] = fRec8[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec21[1] = fRec21[0];
		}
	}
};
dsp* makeFc_lowdrive()    { return new Fc_lowdrive(); }

/* link with : "" */
class Fc_airburn : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec4[2];
	float fRec5[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fRec8[2];
	float fRec9[2];
	float fRec15[2];
	float fRec16[2];
	float fRec11[2];
	float fRec12[2];
	float fRec19[2];
	float fRec20[2];
 public:
	Fc_airburn() {}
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
		fHslider0 = FAUSTFLOAT(4e+03f);
		fHslider1 = FAUSTFLOAT(24.0f);
		fHslider2 = FAUSTFLOAT(0.35f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec4[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec5[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec8[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec9[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec15[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec16[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec11[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec12[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec19[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec20[l11] = 0.0f;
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
	virtual Fc_airburn* clone() {
		return new Fc_airburn();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Split", &fHslider0, FAUSTFLOAT(4e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(1e+04f), FAUSTFLOAT(9.0f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider1, FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Heat", &fHslider2, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.4142135f;
		float fSlow2 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = 2.0f * fSlow0;
		float fSlow5 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow6 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - (fSlow1 * fRec4[1] + fRec5[1]);
			fRec4[0] = fRec4[1] + fSlow3 * fTemp1;
			float fTemp2 = fRec4[1] + fSlow2 * fTemp1;
			fRec5[0] = fRec5[1] + fSlow4 * fTemp2;
			float fRec6 = fTemp2;
			float fRec7 = fRec5[1] + fSlow0 * fTemp2;
			float fTemp3 = fRec7 + 1.4142135f * fRec6;
			float fTemp4 = fTemp0 - (fTemp3 + fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow3 * fTemp4;
			float fTemp5 = fRec0[1] + fSlow2 * fTemp4;
			fRec1[0] = fRec1[1] + fSlow4 * fTemp5;
			float fRec2 = fTemp5;
			float fRec3 = fRec1[1] + fSlow0 * fTemp5;
			float fTemp6 = fRec7 - (fSlow1 * fRec8[1] + fRec9[1]);
			fRec8[0] = fRec8[1] + fSlow3 * fTemp6;
			float fTemp7 = fRec8[1] + fSlow2 * fTemp6;
			fRec9[0] = fRec9[1] + fSlow4 * fTemp7;
			float fRec10 = fRec9[1] + fSlow0 * fTemp7;
			output0[i0] = FAUSTFLOAT(fRec10 + fSlow6 * tanhf(fSlow5 * (fTemp0 - (1.4142135f * (fRec6 + fRec2) + fRec7 + fRec3))));
			float fTemp8 = float(input1[i0]);
			float fTemp9 = fTemp8 - (fSlow1 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fSlow3 * fTemp9;
			float fTemp10 = fRec15[1] + fSlow2 * fTemp9;
			fRec16[0] = fRec16[1] + fSlow4 * fTemp10;
			float fRec17 = fTemp10;
			float fRec18 = fRec16[1] + fSlow0 * fTemp10;
			float fTemp11 = fRec18 + 1.4142135f * fRec17;
			float fTemp12 = fTemp8 - (fTemp11 + fSlow1 * fRec11[1] + fRec12[1]);
			fRec11[0] = fRec11[1] + fSlow3 * fTemp12;
			float fTemp13 = fRec11[1] + fSlow2 * fTemp12;
			fRec12[0] = fRec12[1] + fSlow4 * fTemp13;
			float fRec13 = fTemp13;
			float fRec14 = fRec12[1] + fSlow0 * fTemp13;
			float fTemp14 = fRec18 - (fSlow1 * fRec19[1] + fRec20[1]);
			fRec19[0] = fRec19[1] + fSlow3 * fTemp14;
			float fTemp15 = fRec19[1] + fSlow2 * fTemp14;
			fRec20[0] = fRec20[1] + fSlow4 * fTemp15;
			float fRec21 = fRec20[1] + fSlow0 * fTemp15;
			output1[i0] = FAUSTFLOAT(fRec21 + fSlow6 * tanhf(fSlow5 * (fTemp8 - (1.4142135f * (fRec17 + fRec13) + fRec18 + fRec14))));
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
		}
	}
};
dsp* makeFc_airburn()    { return new Fc_airburn(); }

/* link with : "" */
class Fc_ott_drive : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst3;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	float fRec5[2];
	float fRec3[2];
 public:
	Fc_ott_drive() {}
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
		fConst2 = std::exp(-(5e+02f / fConst0));
		fConst3 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.12f);
		fHslider1 = FAUSTFLOAT(6.0f);
		fHslider2 = FAUSTFLOAT(8e+03f);
		fHslider3 = FAUSTFLOAT(-4.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec2[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec5[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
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
	virtual Fc_ott_drive* clone() {
		return new Fc_ott_drive();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00098f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider1, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(8e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(17.0f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Output", &fHslider3, FAUSTFLOAT(-4.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.036f));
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
		float fSlow3 = 0.35f * std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * float(fHslider2), 1.5676547f)));
		float fSlow5 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 + 1.0f));
		float fSlow6 = 2.0f * fSlow5;
		float fSlow7 = std::pow(1e+01f, 0.05f * float(fHslider3));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec2[1]) ? fConst2 : fSlow2);
			fRec2[0] = fTemp1 * (1.0f - fTemp2) + fRec2[1] * fTemp2;
			float fTemp3 = tanhf(fSlow3 * (fTemp0 / (fRec2[0] + 0.05f))) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow6 * fTemp3;
			float fRec1 = fRec0[1] + fSlow5 * fTemp3;
			output0[i0] = FAUSTFLOAT(fSlow7 * fRec1);
			float fTemp4 = float(input1[i0]);
			float fTemp5 = std::fabs(fTemp4);
			float fTemp6 = ((fTemp5 > fRec5[1]) ? fConst2 : fSlow2);
			fRec5[0] = fTemp5 * (1.0f - fTemp6) + fRec5[1] * fTemp6;
			float fTemp7 = tanhf(fSlow3 * (fTemp4 / (fRec5[0] + 0.05f))) - fRec3[1];
			fRec3[0] = fRec3[1] + fSlow6 * fTemp7;
			float fRec4 = fRec3[1] + fSlow5 * fTemp7;
			output1[i0] = FAUSTFLOAT(fSlow7 * fRec4);
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFc_ott_drive()    { return new Fc_ott_drive(); }

static float Fl_dialup_faustpower2_f(float value) {
	return value * value;
}
static float Fl_dialup_faustpower4_f(float value) {
	return value * value * value * value;
}
class Fl_dialup : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	float fVec1[2];
	float fConst15;
	float fConst17;
	float fConst18;
	float fConst19;
	float fConst21;
	float fConst22;
	float fConst23;
	float fConst24;
	float fRec6[2];
	float fRec7[2];
	float fRec3[2];
	float fRec4[2];
	FAUSTFLOAT fHslider1;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fRec13[2];
	float fRec14[2];
	float fRec10[2];
	float fRec11[2];
	float fRec9[2];
 public:
	Fl_dialup() {}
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
		float fConst2 = fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(10681.415f / fConst0, 1.5676547f)));
		float fConst3 = 2.0f * fConst2;
		float fConst4 = std::sqrt(2.0f * fConst2 * std::min<float>(fConst3, 2.0f * fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(879.64594f / fConst0, 1.5676547f)))));
		float fConst5 = std::max<float>(std::max<float>(0.0f, fConst3 - Fl_dialup_faustpower2_f(fConst4) / std::max<float>(fConst3, 1.1754944e-38f)), 0.0005f * fConst4);
		float fConst6 = std::max<float>(1.1754944e-38f, std::max<float>(fConst5, fConst4));
		float fConst7 = std::min<float>(1.0f, fConst5 / fConst6);
		float fConst8 = Fl_dialup_faustpower2_f(fConst7);
		float fConst9 = 2.220446e-16f * fConst8 + 4.0f * Fl_dialup_faustpower2_f(std::min<float>(1.0f, fConst4 / fConst6));
		int iConst10 = -fConst9 < 0.0f;
		float fConst11 = std::max<float>(1.1754944e-38f, std::sqrt(0.5f * (std::sqrt(Fl_dialup_faustpower2_f(fConst9) + Fl_dialup_faustpower4_f(fConst7)) + std::fabs(-fConst9))));
		float fConst12 = ((iConst10) ? 0.5f * (std::fabs(-fConst8) / fConst11) : fConst11);
		float fConst13 = ((iConst10) ? ((-fConst8 < 0.0f) ? -fConst11 : fConst11) : -(0.5f * (fConst8 / fConst11)));
		float fConst14 = float((((fConst7 * (0.70710677f * fConst13 - 0.70710677f * fConst12)) < 0.0f) ? -1 : 1));
		fConst15 = std::max<float>(1.1754944e-38f, fConst6 * std::max<float>(1.1754944e-38f, std::sqrt(0.25f * (Fl_dialup_faustpower2_f(fConst12 * fConst14 - 0.70710677f * fConst7) + Fl_dialup_faustpower2_f(0.70710677f * fConst7 + fConst13 * fConst14)))));
		float fConst16 = Fl_dialup_faustpower2_f(std::min<float>(1.0f, fConst4 / fConst15));
		fConst17 = fConst15 * fConst16;
		fConst18 = 0.5f / fConst0;
		fConst19 = std::min<float>(3.4028235e+38f, fConst5 / fConst15);
		float fConst20 = 1.4142135f * (fConst19 / (fConst16 + 1.0f));
		fConst21 = fConst20 + fConst18 * fConst17;
		fConst22 = fConst18 * fConst17 * fConst21 + 1.0f;
		fConst23 = fConst18 * fConst15 + fConst20;
		fConst24 = fConst18 * fConst15 * fConst23 + 1.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(8e+03f);
		fHslider1 = FAUSTFLOAT(6.0f);
		fHslider2 = FAUSTFLOAT(7.0f);
		fHslider3 = FAUSTFLOAT(-3.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec0[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec13[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec14[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec11[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec9[l13] = 0.0f;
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
	virtual Fl_dialup* clone() {
		return new Fl_dialup();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider1, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider0, FAUSTFLOAT(8e+03f), FAUSTFLOAT(3e+03f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(13.0f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Bits", &fHslider2, FAUSTFLOAT(7.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.009f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Output", &fHslider3, FAUSTFLOAT(-3.0f), FAUSTFLOAT(-18.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.03f));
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
		float fSlow5 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow6 = std::pow(2.0f, float(fHslider2) + -1.0f);
		float fSlow7 = 0.18033688f * fSlow6;
		float fSlow8 = 1.0f / fSlow6;
		float fSlow9 = 0.003921569f * std::pow(1e+01f, 0.05f * float(fHslider3));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec1[0] >> 6);
			fVec1[0] = fTemp2;
			int iTemp3 = float((5.9604645e-08f * (fTemp2 - fVec1[1])) < 0.0f) > 0.5f;
			float fTemp4 = float(input0[i0]) * fConst19 - (fConst23 * fRec6[1] + fRec7[1]);
			float fTemp5 = fConst15 * fTemp4 / fConst24;
			fRec6[0] = fRec6[1] + fConst1 * fTemp5;
			float fTemp6 = fRec6[1] + fConst18 * fTemp5;
			float fTemp7 = fConst15 * fTemp6;
			fRec7[0] = fRec7[1] + fConst1 * fTemp7;
			float fRec8 = fRec7[1] + fConst18 * fTemp7;
			float fTemp8 = fRec8 * fConst19 - (fConst21 * fRec3[1] + fRec4[1]);
			float fTemp9 = fConst17 * fTemp8 / fConst22;
			fRec3[0] = fRec3[1] + fConst1 * fTemp9;
			float fTemp10 = fRec3[1] + fConst18 * fTemp9;
			float fTemp11 = fConst17 * fTemp10;
			fRec4[0] = fRec4[1] + fConst1 * fTemp11;
			float fRec5 = fTemp8 / fConst22;
			fRec0[0] = ((iTemp3) ? fSlow5 * fRec5 : fRec0[1]);
			float fTemp12 = fSlow8 * std::floor(fSlow7 * float((fRec0[0] > 0.0f) - (fRec0[0] < 0.0f)) * std::log(255.0f * std::min<float>(1.0f, std::fabs(fRec0[0])) + 1.0f) + 0.5f);
			output0[i0] = FAUSTFLOAT(fSlow9 * float((fTemp12 > 0.0f) - (fTemp12 < 0.0f)) * (std::pow(256.0f, std::fabs(fTemp12)) + -1.0f));
			float fTemp13 = float(input1[i0]) * fConst19 - (fConst23 * fRec13[1] + fRec14[1]);
			float fTemp14 = fConst15 * fTemp13 / fConst24;
			fRec13[0] = fRec13[1] + fConst1 * fTemp14;
			float fTemp15 = fRec13[1] + fConst18 * fTemp14;
			float fTemp16 = fConst15 * fTemp15;
			fRec14[0] = fRec14[1] + fConst1 * fTemp16;
			float fRec15 = fRec14[1] + fConst18 * fTemp16;
			float fTemp17 = fRec15 * fConst19 - (fConst21 * fRec10[1] + fRec11[1]);
			float fTemp18 = fConst17 * fTemp17 / fConst22;
			fRec10[0] = fRec10[1] + fConst1 * fTemp18;
			float fTemp19 = fRec10[1] + fConst18 * fTemp18;
			float fTemp20 = fConst17 * fTemp19;
			fRec11[0] = fRec11[1] + fConst1 * fTemp20;
			float fRec12 = fTemp17 / fConst22;
			fRec9[0] = ((iTemp3) ? fSlow5 * fRec12 : fRec9[1]);
			float fTemp21 = fSlow8 * std::floor(fSlow7 * float((fRec9[0] > 0.0f) - (fRec9[0] < 0.0f)) * std::log(255.0f * std::min<float>(1.0f, std::fabs(fRec9[0])) + 1.0f) + 0.5f);
			output1[i0] = FAUSTFLOAT(fSlow9 * float((fTemp21 > 0.0f) - (fTemp21 < 0.0f)) * (std::pow(256.0f, std::fabs(fTemp21)) + -1.0f));
			iVec0[1] = iVec0[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fVec1[1] = fVec1[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFl_dialup()    { return new Fl_dialup(); }

/* link with : "" */
class Fl_waxSIG0 {
  private:
	int iVec2[2];
	int iRec7[2];
  public:
	int getNumInputsFl_waxSIG0() {
		return 0;
	}
	int getNumOutputsFl_waxSIG0() {
		return 1;
	}
	void instanceInitFl_waxSIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec7[l3] = 0;
		}
	}
	void fillFl_waxSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec7[0] = (iVec2[1] + iRec7[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec7[0]));
			iVec2[1] = iVec2[0];
			iRec7[1] = iRec7[0];
		}
	}
};
static Fl_waxSIG0* newFl_waxSIG0() { return (Fl_waxSIG0*)new Fl_waxSIG0(); }
static void deleteFl_waxSIG0(Fl_waxSIG0* dsp) { delete dsp; }
static float Fl_wax_faustpower2_f(float value) {
	return value * value;
}
static float Fl_wax_faustpower4_f(float value) {
	return value * value * value * value;
}
static float ftbl0Fl_waxSIG0[65536];
class Fl_wax : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	int IOTA0;
	float fVec1[4096];
	int iConst6;
	float fConst7;
	int iConst11;
	int iConst12;
	int iRec8[2];
	int iRec9[2];
	int iConst16;
	int iConst17;
	int iRec10[2];
	int iRec11[2];
	FAUSTFLOAT fHslider1;
	float fConst18;
	float fConst19;
	float fRec4[2];
	float fRec5[2];
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	float fConst20;
	float fConst21;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	int iRec15[2];
	int iRec16[2];
	float fVec3[2];
	float fVec4[2];
	int iRec17[2];
	float fRec14[2];
	int iRec18[2];
	FAUSTFLOAT fHslider4;
	float fConst23;
	float fConst24;
	float fRec12[2];
 public:
	Fl_wax() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fl_waxSIG0* sig0 = newFl_waxSIG0();
		sig0->instanceInitFl_waxSIG0(sample_rate);
		sig0->fillFl_waxSIG0(65536, ftbl0Fl_waxSIG0);
		deleteFl_waxSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 3.1415927f / fConst0;
		fConst2 = 2.0f * fConst0;
		fConst3 = 2.0f * fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(1413.7167f / fConst0, 1.5676547f)));
		fConst4 = 0.5f / fConst0;
		float fConst5 = 0.5f * fConst0;
		iConst6 = int(fConst5) + 1;
		fConst7 = float(iConst6);
		float fConst8 = 2.9f / fConst0;
		float fConst9 = 1.0737418e+09f * (fConst8 - std::rint(fConst8));
		float fConst10 = std::floor(fConst9);
		iConst11 = int(16777216.0f * (fConst9 - fConst10));
		iConst12 = int(fConst10);
		float fConst13 = 1.3f / fConst0;
		float fConst14 = 1.0737418e+09f * (fConst13 - std::rint(fConst13));
		float fConst15 = std::floor(fConst14);
		iConst16 = int(16777216.0f * (fConst14 - fConst15));
		iConst17 = int(fConst15);
		fConst18 = fConst5 + -2.0f;
		fConst19 = 1.0f / fConst0;
		fConst20 = std::exp(-(1.6666666f / fConst0));
		fConst21 = std::exp(-(1e+02f / fConst0));
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(12566.371f / fConst0, 1.5676547f)));
		fConst23 = fConst22 * std::min<float>(3.4028235e+38f, 1.0f / (fConst22 + 1.0f));
		fConst24 = 2.0f * fConst23;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.6e+03f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(1e+01f);
		fHslider3 = FAUSTFLOAT(14.0f);
		fHslider4 = FAUSTFLOAT(0.12f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 4096; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec8[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec9[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec10[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec11[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec5[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec1[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec2[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec0[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec15[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec16[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fVec3[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fVec4[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec17[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec14[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec18[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec12[l20] = 0.0f;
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
	virtual Fl_wax* clone() {
		return new Fl_wax();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Wobble", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Horn", &fHslider0, FAUSTFLOAT(2.6e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(5e+03f), FAUSTFLOAT(3.8f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider2, FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Scratches", &fHslider3, FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.06f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Dirt", &fHslider4, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0006f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fConst2 * fSlow0;
		float fSlow2 = std::sqrt(fConst2 * fSlow0 * std::min<float>(fSlow1, fConst3));
		float fSlow3 = std::max<float>(std::max<float>(0.0f, fSlow1 - Fl_wax_faustpower2_f(fSlow2) / std::max<float>(fSlow1, 1.1754944e-38f)), 0.0005f * fSlow2);
		float fSlow4 = std::max<float>(1.1754944e-38f, std::max<float>(fSlow3, fSlow2));
		float fSlow5 = std::min<float>(1.0f, fSlow3 / fSlow4);
		float fSlow6 = Fl_wax_faustpower2_f(fSlow5);
		float fSlow7 = 2.220446e-16f * fSlow6 + 4.0f * Fl_wax_faustpower2_f(std::min<float>(1.0f, fSlow2 / fSlow4));
		int iSlow8 = -fSlow7 < 0.0f;
		float fSlow9 = std::max<float>(1.1754944e-38f, std::sqrt(0.5f * (std::sqrt(Fl_wax_faustpower2_f(fSlow7) + Fl_wax_faustpower4_f(fSlow5)) + std::fabs(-fSlow7))));
		float fSlow10 = ((iSlow8) ? 0.5f * (std::fabs(-fSlow6) / fSlow9) : fSlow9);
		float fSlow11 = ((iSlow8) ? ((-fSlow6 < 0.0f) ? -fSlow9 : fSlow9) : -(0.5f * (fSlow6 / fSlow9)));
		float fSlow12 = float((((fSlow5 * (0.70710677f * fSlow11 - 0.70710677f * fSlow10)) < 0.0f) ? -1 : 1));
		float fSlow13 = std::max<float>(1.1754944e-38f, fSlow4 * std::max<float>(1.1754944e-38f, std::sqrt(0.25f * (Fl_wax_faustpower2_f(fSlow10 * fSlow12 - 0.70710677f * fSlow5) + Fl_wax_faustpower2_f(0.70710677f * fSlow5 + fSlow11 * fSlow12)))));
		float fSlow14 = Fl_wax_faustpower2_f(std::min<float>(1.0f, fSlow2 / fSlow13));
		float fSlow15 = fSlow13 * fSlow14;
		float fSlow16 = std::min<float>(3.4028235e+38f, fSlow3 / fSlow13);
		float fSlow17 = 1.4142135f * (fSlow16 / (fSlow14 + 1.0f));
		float fSlow18 = fSlow17 + fConst4 * fSlow15;
		float fSlow19 = fConst4 * fSlow15 * fSlow18 + 1.0f;
		float fSlow20 = fConst4 * fSlow13 + fSlow17;
		float fSlow21 = fConst4 * fSlow13 * fSlow20 + 1.0f;
		float fSlow22 = 0.008f * float(fHslider1);
		float fSlow23 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow24 = fConst19 * float(fHslider3);
		float fSlow25 = 1.0737418e+09f * (fSlow24 - std::rint(fSlow24));
		float fSlow26 = std::floor(fSlow25);
		int iSlow27 = int(16777216.0f * (fSlow25 - fSlow26));
		int iSlow28 = int(fSlow26);
		float fSlow29 = 4.656613e-10f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			fVec1[IOTA0 & 4095] = fTemp0;
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iConst11 + iRec9[1];
			iRec8[0] = ((iTemp1) ? 0 : (iConst12 + iRec8[1] + (iTemp2 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			int iTemp3 = iConst16 + iRec11[1];
			iRec10[0] = ((iTemp1) ? 0 : (iConst17 + iRec10[1] + (iTemp3 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp1) ? 0 : iTemp3 & 16777215);
			float fTemp4 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow22 * (ftbl0Fl_waxSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec10[0] >> 6)), 65535))] + 0.3f * ftbl0Fl_waxSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec8[0] >> 6)), 65535))]) + 0.01f), fConst18));
			int iTemp5 = int(std::min<float>(fConst7, fTemp4));
			float fTemp6 = std::floor(fTemp4);
			float fTemp7 = 0.5f * (fVec1[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp5))) & 4095] * (fTemp6 + (1.0f - fTemp4)) + (fTemp4 - fTemp6) * fVec1[(IOTA0 - std::min<int>(iConst6, std::max<int>(0, iTemp5 + 1))) & 4095]) * fSlow16 - (fSlow20 * fRec4[1] + fRec5[1]);
			float fTemp8 = fSlow13 * fTemp7 / fSlow21;
			fRec4[0] = fRec4[1] + fConst19 * fTemp8;
			float fTemp9 = fRec4[1] + fConst4 * fTemp8;
			float fTemp10 = fSlow13 * fTemp9;
			fRec5[0] = fRec5[1] + fConst19 * fTemp10;
			float fRec6 = fRec5[1] + fConst4 * fTemp10;
			float fTemp11 = fRec6 * fSlow16 - (fSlow18 * fRec1[1] + fRec2[1]);
			float fTemp12 = fSlow15 * fTemp11 / fSlow19;
			fRec1[0] = fRec1[1] + fConst19 * fTemp12;
			float fTemp13 = fRec1[1] + fConst4 * fTemp12;
			float fTemp14 = fSlow15 * fTemp13;
			fRec2[0] = fRec2[1] + fConst19 * fTemp14;
			float fRec3 = fTemp11 / fSlow19;
			float fTemp15 = tanhf(fSlow23 * fRec3);
			float fTemp16 = std::fabs(fTemp15);
			float fTemp17 = ((fTemp16 > fRec0[1]) ? fConst21 : fConst20);
			fRec0[0] = fTemp16 * (1.0f - fTemp17) + fRec0[1] * fTemp17;
			int iTemp18 = iSlow27 + iRec16[1];
			iRec15[0] = ((iTemp1) ? 0 : (iSlow28 + iRec15[1] + (iTemp18 >> 24)) & 1073741823);
			iRec16[0] = ((iTemp1) ? 0 : iTemp18 & 16777215);
			float fTemp19 = float(iRec15[0] >> 6);
			fVec3[0] = fTemp19;
			float fTemp20 = fTemp19 - fVec3[1];
			fVec4[0] = fTemp20;
			iRec17[0] = 1103515245 * iRec17[1] + 12345;
			fRec14[0] = ((((5.9604645e-08f * fVec4[1]) <= 0.0f) & ((5.9604645e-08f * fTemp20) > 0.0f)) ? 4.656613e-10f * float(iRec17[0]) : fRec14[1]);
			float fTemp21 = 0.5f * (fRec14[0] + 1.0f);
			int iTemp22 = 1103515245 * (iRec18[1] + 12345);
			iRec18[0] = 1103515245 * (iTemp22 + 12345);
			int iRec19 = iTemp22;
			float fTemp23 = fSlow29 * float(iRec19) * float(((5.9604645e-08f * fTemp19) >= fTemp21) * ((5.9604645e-08f * fVec3[1]) < fTemp21)) - fRec12[1];
			fRec12[0] = fRec12[1] + fConst24 * fTemp23;
			float fRec13 = fRec12[1] + fConst23 * fTemp23;
			float fTemp24 = fTemp15 + fRec13 * std::min<float>(1.0f, 2e+01f * fRec0[0]);
			output0[i0] = FAUSTFLOAT(fTemp24);
			output1[i0] = FAUSTFLOAT(fTemp24);
			iVec0[1] = iVec0[0];
			IOTA0 = IOTA0 + 1;
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			iRec15[1] = iRec15[0];
			iRec16[1] = iRec16[0];
			fVec3[1] = fVec3[0];
			fVec4[1] = fVec4[0];
			iRec17[1] = iRec17[0];
			fRec14[1] = fRec14[0];
			iRec18[1] = iRec18[0];
			fRec12[1] = fRec12[0];
		}
	}
};
dsp* makeFl_wax()    { return new Fl_wax(); }

static float Fl_shortwave_faustpower2_f(float value) {
	return value * value;
}
static float Fl_shortwave_faustpower4_f(float value) {
	return value * value * value * value;
}
class Fl_shortwave : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec8[2];
	float fRec9[2];
	int iRec10[2];
	float fRec7[2];
	float fRec4[2];
	float fRec5[2];
	FAUSTFLOAT fHslider1;
	float fConst16;
	float fConst18;
	float fConst19;
	float fConst20;
	float fConst22;
	float fConst23;
	float fConst24;
	float fConst25;
	float fConst26;
	float fRec14[2];
	float fRec15[2];
	float fRec11[2];
	float fRec12[2];
	float fRec3[3];
	float fRec2[3];
	float fRec1[3];
	float fRec0[3];
	FAUSTFLOAT fHslider2;
	float fRec17[2];
	float fRec18[2];
	float fRec23[3];
	float fRec22[3];
	float fRec21[3];
	float fRec20[3];
	float fVec1[2];
	float fConst27;
	float fConst28;
	float fRec19[2];
	FAUSTFLOAT fHslider3;
	float fRec31[2];
	float fRec32[2];
	float fRec28[2];
	float fRec29[2];
	float fRec27[3];
	float fRec26[3];
	float fRec25[3];
	float fRec24[3];
	float fRec38[3];
	float fRec37[3];
	float fRec36[3];
	float fRec35[3];
	float fVec2[2];
	float fRec34[2];
 public:
	Fl_shortwave() {}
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
		fConst2 = 6.2831855f / fConst0;
		float fConst3 = fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(8796.459f / fConst0, 1.5676547f)));
		float fConst4 = 2.0f * fConst3;
		float fConst5 = std::sqrt(2.0f * fConst3 * std::min<float>(fConst4, 2.0f * fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(942.4778f / fConst0, 1.5676547f)))));
		float fConst6 = std::max<float>(std::max<float>(0.0f, fConst4 - Fl_shortwave_faustpower2_f(fConst5) / std::max<float>(fConst4, 1.1754944e-38f)), 0.0005f * fConst5);
		float fConst7 = std::max<float>(1.1754944e-38f, std::max<float>(fConst6, fConst5));
		float fConst8 = std::min<float>(1.0f, fConst6 / fConst7);
		float fConst9 = Fl_shortwave_faustpower2_f(fConst8);
		float fConst10 = 2.220446e-16f * fConst9 + 4.0f * Fl_shortwave_faustpower2_f(std::min<float>(1.0f, fConst5 / fConst7));
		int iConst11 = -fConst10 < 0.0f;
		float fConst12 = std::max<float>(1.1754944e-38f, std::sqrt(0.5f * (std::sqrt(Fl_shortwave_faustpower2_f(fConst10) + Fl_shortwave_faustpower4_f(fConst8)) + std::fabs(-fConst10))));
		float fConst13 = ((iConst11) ? 0.5f * (std::fabs(-fConst9) / fConst12) : fConst12);
		float fConst14 = ((iConst11) ? ((-fConst9 < 0.0f) ? -fConst12 : fConst12) : -(0.5f * (fConst9 / fConst12)));
		float fConst15 = float((((fConst8 * (0.70710677f * fConst14 - 0.70710677f * fConst13)) < 0.0f) ? -1 : 1));
		fConst16 = std::max<float>(1.1754944e-38f, fConst7 * std::max<float>(1.1754944e-38f, std::sqrt(0.25f * (Fl_shortwave_faustpower2_f(fConst13 * fConst15 - 0.70710677f * fConst8) + Fl_shortwave_faustpower2_f(0.70710677f * fConst8 + fConst14 * fConst15)))));
		float fConst17 = Fl_shortwave_faustpower2_f(std::min<float>(1.0f, fConst5 / fConst16));
		fConst18 = fConst16 * fConst17;
		fConst19 = 0.5f / fConst0;
		fConst20 = std::min<float>(3.4028235e+38f, fConst6 / fConst16);
		float fConst21 = 1.4142135f * (fConst20 / (fConst17 + 1.0f));
		fConst22 = fConst21 + fConst19 * fConst18;
		fConst23 = fConst19 * fConst18 * fConst22 + 1.0f;
		fConst24 = fConst19 * fConst16 + fConst21;
		fConst25 = fConst19 * fConst16 * fConst24 + 1.0f;
		fConst26 = 1.0f / fConst0;
		fConst27 = std::exp(-(1.6666666f / fConst0));
		fConst28 = std::exp(-(1e+02f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(12.0f);
		fHslider3 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec8[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec9[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec10[l3] = 0;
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
			fRec14[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec15[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec11[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec12[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 3; l11 = l11 + 1) {
			fRec3[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 3; l12 = l12 + 1) {
			fRec2[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 3; l13 = l13 + 1) {
			fRec1[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 3; l14 = l14 + 1) {
			fRec0[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec17[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec18[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 3; l17 = l17 + 1) {
			fRec23[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 3; l18 = l18 + 1) {
			fRec22[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 3; l19 = l19 + 1) {
			fRec21[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 3; l20 = l20 + 1) {
			fRec20[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fVec1[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec19[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec31[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec32[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec28[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec29[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 3; l27 = l27 + 1) {
			fRec27[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 3; l28 = l28 + 1) {
			fRec26[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 3; l29 = l29 + 1) {
			fRec25[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 3; l30 = l30 + 1) {
			fRec24[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 3; l31 = l31 + 1) {
			fRec38[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 3; l32 = l32 + 1) {
			fRec37[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 3; l33 = l33 + 1) {
			fRec36[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 3; l34 = l34 + 1) {
			fRec35[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fVec2[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec34[l36] = 0.0f;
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
	virtual Fl_shortwave* clone() {
		return new Fl_shortwave();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Fading", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Drift", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.1f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0039f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Mistuned", &fHslider2, FAUSTFLOAT(12.0f), FAUSTFLOAT(-1.5e+02f), FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(0.3f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Static", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow0, 1.5676547f)));
		float fSlow2 = fSlow1 + 1.4142135f;
		float fSlow3 = fConst2 * fSlow0;
		float fSlow4 = std::cos(fSlow3);
		float fSlow5 = std::sin(fSlow3);
		float fSlow6 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 * fSlow2 + 1.0f));
		float fSlow7 = 2.0f * fSlow6;
		float fSlow8 = 2.0f * fSlow1;
		float fSlow9 = 0.5f * float(fHslider1);
		float fSlow10 = fConst2 * float(fHslider2);
		float fSlow11 = std::cos(fSlow10);
		float fSlow12 = std::sin(fSlow10);
		float fSlow13 = 9.3132255e-12f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fRec8[0] = fSlow5 * fRec9[1] + fSlow4 * fRec8[1];
			float fTemp0 = float(1 - iVec0[1]);
			fRec9[0] = fTemp0 + fSlow4 * fRec9[1] - fSlow5 * fRec8[1];
			iRec10[0] = 1103515245 * iRec10[1] + 12345;
			float fTemp1 = float(iRec10[0]);
			fRec7[0] = (((fRec8[1] <= 0.0f) & (fRec8[0] > 0.0f)) ? 4.656613e-10f * fTemp1 : fRec7[1]);
			float fTemp2 = fRec7[0] - (fSlow2 * fRec4[1] + fRec5[1]);
			fRec4[0] = fRec4[1] + fSlow7 * fTemp2;
			float fTemp3 = fRec4[1] + fSlow6 * fTemp2;
			fRec5[0] = fRec5[1] + fSlow8 * fTemp3;
			float fRec6 = fRec5[1] + fSlow1 * fTemp3;
			float fTemp4 = 0.6f * (1.0f - fSlow9 * (fRec6 + 1.0f)) + 0.4f;
			float fTemp5 = float(input0[i0]) * fConst20 - (fConst24 * fRec14[1] + fRec15[1]);
			float fTemp6 = fConst16 * fTemp5 / fConst25;
			fRec14[0] = fRec14[1] + fConst26 * fTemp6;
			float fTemp7 = fRec14[1] + fConst19 * fTemp6;
			float fTemp8 = fConst16 * fTemp7;
			fRec15[0] = fRec15[1] + fConst26 * fTemp8;
			float fRec16 = fRec15[1] + fConst19 * fTemp8;
			float fTemp9 = fRec16 * fConst20 - (fConst22 * fRec11[1] + fRec12[1]);
			float fTemp10 = fConst18 * fTemp9 / fConst23;
			fRec11[0] = fRec11[1] + fConst26 * fTemp10;
			float fTemp11 = fRec11[1] + fConst19 * fTemp10;
			float fTemp12 = fConst18 * fTemp11;
			fRec12[0] = fRec12[1] + fConst26 * fTemp12;
			float fRec13 = fTemp9 / fConst23;
			float fTemp13 = fRec13 * fTemp4;
			fRec3[0] = fTemp13 + 0.1617585f * fRec3[2];
			fRec2[0] = 0.1617585f * fRec3[0] + 0.73302895f * fRec2[2] - fRec3[2];
			fRec1[0] = 0.73302895f * fRec2[0] + 0.9453497f * fRec1[2] - fRec2[2];
			fRec0[0] = 0.9453497f * fRec1[0] + 0.99059916f * fRec0[2] - fRec1[2];
			fRec17[0] = fSlow12 * fRec18[1] + fSlow11 * fRec17[1];
			fRec18[0] = fTemp0 + fSlow11 * fRec18[1] - fSlow12 * fRec17[1];
			float fTemp14 = fRec18[0] * (0.99059916f * fRec0[0] - fRec0[2]);
			fRec23[0] = fTemp13 + 0.47940087f * fRec23[2];
			fRec22[0] = 0.47940087f * fRec23[0] + 0.8762185f * fRec22[2] - fRec23[2];
			fRec21[0] = 0.8762185f * fRec22[0] + 0.9765976f * fRec21[2] - fRec22[2];
			fRec20[0] = 0.9765976f * fRec21[0] + 0.9974992f * fRec20[2] - fRec21[2];
			fVec1[0] = 0.9974992f * fRec20[0] - fRec20[2];
			float fTemp15 = fRec17[0] * fVec1[1];
			float fTemp16 = std::fabs(fTemp15 - fTemp14);
			float fTemp17 = ((fTemp16 > fRec19[1]) ? fConst28 : fConst27);
			fRec19[0] = fTemp16 * (1.0f - fTemp17) + fRec19[1] * fTemp17;
			output0[i0] = FAUSTFLOAT(fTemp15 + fSlow13 * fTemp1 * std::min<float>(1.0f, 2e+01f * fRec19[0]) - fTemp14);
			float fTemp18 = float(input1[i0]) * fConst20 - (fConst24 * fRec31[1] + fRec32[1]);
			float fTemp19 = fConst16 * fTemp18 / fConst25;
			fRec31[0] = fRec31[1] + fConst26 * fTemp19;
			float fTemp20 = fRec31[1] + fConst19 * fTemp19;
			float fTemp21 = fConst16 * fTemp20;
			fRec32[0] = fRec32[1] + fConst26 * fTemp21;
			float fRec33 = fRec32[1] + fConst19 * fTemp21;
			float fTemp22 = fRec33 * fConst20 - (fConst22 * fRec28[1] + fRec29[1]);
			float fTemp23 = fConst18 * fTemp22 / fConst23;
			fRec28[0] = fRec28[1] + fConst26 * fTemp23;
			float fTemp24 = fRec28[1] + fConst19 * fTemp23;
			float fTemp25 = fConst18 * fTemp24;
			fRec29[0] = fRec29[1] + fConst26 * fTemp25;
			float fRec30 = fTemp22 / fConst23;
			float fTemp26 = fRec30 * fTemp4;
			fRec27[0] = fTemp26 + 0.1617585f * fRec27[2];
			fRec26[0] = 0.1617585f * fRec27[0] + 0.73302895f * fRec26[2] - fRec27[2];
			fRec25[0] = 0.73302895f * fRec26[0] + 0.9453497f * fRec25[2] - fRec26[2];
			fRec24[0] = 0.9453497f * fRec25[0] + 0.99059916f * fRec24[2] - fRec25[2];
			float fTemp27 = fRec18[0] * (0.99059916f * fRec24[0] - fRec24[2]);
			fRec38[0] = fTemp26 + 0.47940087f * fRec38[2];
			fRec37[0] = 0.47940087f * fRec38[0] + 0.8762185f * fRec37[2] - fRec38[2];
			fRec36[0] = 0.8762185f * fRec37[0] + 0.9765976f * fRec36[2] - fRec37[2];
			fRec35[0] = 0.9765976f * fRec36[0] + 0.9974992f * fRec35[2] - fRec36[2];
			fVec2[0] = 0.9974992f * fRec35[0] - fRec35[2];
			float fTemp28 = fRec17[0] * fVec2[1];
			float fTemp29 = std::fabs(fTemp28 - fTemp27);
			float fTemp30 = ((fTemp29 > fRec34[1]) ? fConst28 : fConst27);
			fRec34[0] = fTemp29 * (1.0f - fTemp30) + fRec34[1] * fTemp30;
			output1[i0] = FAUSTFLOAT(fTemp28 + fSlow13 * fTemp1 * std::min<float>(1.0f, 2e+01f * fRec34[0]) - fTemp27);
			iVec0[1] = iVec0[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			iRec10[1] = iRec10[0];
			fRec7[1] = fRec7[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec3[2] = fRec3[1];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec23[2] = fRec23[1];
			fRec23[1] = fRec23[0];
			fRec22[2] = fRec22[1];
			fRec22[1] = fRec22[0];
			fRec21[2] = fRec21[1];
			fRec21[1] = fRec21[0];
			fRec20[2] = fRec20[1];
			fRec20[1] = fRec20[0];
			fVec1[1] = fVec1[0];
			fRec19[1] = fRec19[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec27[2] = fRec27[1];
			fRec27[1] = fRec27[0];
			fRec26[2] = fRec26[1];
			fRec26[1] = fRec26[0];
			fRec25[2] = fRec25[1];
			fRec25[1] = fRec25[0];
			fRec24[2] = fRec24[1];
			fRec24[1] = fRec24[0];
			fRec38[2] = fRec38[1];
			fRec38[1] = fRec38[0];
			fRec37[2] = fRec37[1];
			fRec37[1] = fRec37[0];
			fRec36[2] = fRec36[1];
			fRec36[1] = fRec36[0];
			fRec35[2] = fRec35[1];
			fRec35[1] = fRec35[0];
			fVec2[1] = fVec2[0];
			fRec34[1] = fRec34[0];
		}
	}
};
dsp* makeFl_shortwave()    { return new Fl_shortwave(); }

class Fl_vhsSIG0 {
  private:
	int iVec2[2];
	int iRec5[2];
  public:
	int getNumInputsFl_vhsSIG0() {
		return 0;
	}
	int getNumOutputsFl_vhsSIG0() {
		return 1;
	}
	void instanceInitFl_vhsSIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec5[l3] = 0;
		}
	}
	void fillFl_vhsSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec5[0] = (iVec2[1] + iRec5[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec2[1] = iVec2[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fl_vhsSIG0* newFl_vhsSIG0() { return (Fl_vhsSIG0*)new Fl_vhsSIG0(); }
static void deleteFl_vhsSIG0(Fl_vhsSIG0* dsp) { delete dsp; }
static float ftbl0Fl_vhsSIG0[65536];
class Fl_vhs : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int IOTA0;
	float fVec1[131072];
	int iConst3;
	float fConst4;
	int iConst8;
	int iConst9;
	int iRec6[2];
	int iRec7[2];
	float fConst10;
	float fConst11;
	float fConst13;
	float fConst14;
	float fRec12[2];
	float fRec13[2];
	int iRec14[2];
	float fRec11[2];
	float fConst15;
	float fConst16;
	float fRec8[2];
	float fConst17;
	float fRec9[2];
	FAUSTFLOAT fHslider1;
	float fConst18;
	float fRec3[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	float fVec3[131072];
	float fRec18[2];
	float fRec15[2];
	float fRec16[2];
 public:
	Fl_vhs() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fl_vhsSIG0* sig0 = newFl_vhsSIG0();
		sig0->instanceInitFl_vhsSIG0(sample_rate);
		sig0->fillFl_vhsSIG0(65536, ftbl0Fl_vhsSIG0);
		deleteFl_vhsSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 3.1415927f / fConst0;
		float fConst2 = 0.5f * fConst0;
		iConst3 = int(fConst2) + 1;
		fConst4 = float(iConst3);
		float fConst5 = 0.4f / fConst0;
		float fConst6 = 1.0737418e+09f * (fConst5 - std::rint(fConst5));
		float fConst7 = std::floor(fConst6);
		iConst8 = int(16777216.0f * (fConst6 - fConst7));
		iConst9 = int(fConst7);
		fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(12.566371f / fConst0, 1.5676547f)));
		fConst11 = fConst10 + 1.4142135f;
		float fConst12 = 25.132742f / fConst0;
		fConst13 = std::cos(fConst12);
		fConst14 = std::sin(fConst12);
		fConst15 = fConst10 * std::min<float>(3.4028235e+38f, 1.0f / (fConst10 * fConst11 + 1.0f));
		fConst16 = 2.0f * fConst15;
		fConst17 = 2.0f * fConst10;
		fConst18 = fConst2 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(6.5e+03f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.6f);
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
			iRec6[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec7[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec12[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec13[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec14[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec11[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec8[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec9[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec3[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec0[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec1[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 131072; l15 = l15 + 1) {
			fVec3[l15] = 0.0f;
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
	virtual Fl_vhs* clone() {
		return new Fl_vhs();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Waver", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(6.5e+03f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(1e+01f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Squash", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.0f;
		float fSlow2 = 0.0035f * float(fHslider1);
		float fSlow3 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 + 1.0f));
		float fSlow4 = 2.0f * fSlow3;
		float fSlow5 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow6 = 2.0f * fSlow5;
		float fSlow7 = 2.0f * fSlow0;
		float fSlow8 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = float(input0[i0]);
			fVec1[IOTA0 & 131071] = fTemp0;
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iConst8 + iRec7[1];
			iRec6[0] = ((iTemp1) ? 0 : (iConst9 + iRec6[1] + (iTemp2 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			fRec12[0] = fConst14 * fRec13[1] + fConst13 * fRec12[1];
			fRec13[0] = float(iTemp1) + fConst13 * fRec13[1] - fConst14 * fRec12[1];
			iRec14[0] = 1103515245 * iRec14[1] + 12345;
			fRec11[0] = (((fRec12[1] <= 0.0f) & (fRec12[0] > 0.0f)) ? 4.656613e-10f * float(iRec14[0]) : fRec11[1]);
			float fTemp3 = fRec11[0] - (fConst11 * fRec8[1] + fRec9[1]);
			fRec8[0] = fRec8[1] + fConst16 * fTemp3;
			float fTemp4 = fRec8[1] + fConst15 * fTemp3;
			fRec9[0] = fRec9[1] + fConst17 * fTemp4;
			float fRec10 = fRec9[1] + fConst10 * fTemp4;
			float fTemp5 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow2 * (fRec10 + 0.6f * ftbl0Fl_vhsSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))]) + 0.015f), fConst18));
			int iTemp6 = int(std::min<float>(fConst4, fTemp5));
			int iTemp7 = std::min<int>(iConst3, std::max<int>(0, iTemp6 + 1));
			float fTemp8 = std::floor(fTemp5);
			float fTemp9 = fTemp5 - fTemp8;
			float fTemp10 = fTemp8 + (1.0f - fTemp5);
			int iTemp11 = std::min<int>(iConst3, std::max<int>(0, iTemp6));
			float fTemp12 = fVec1[(IOTA0 - iTemp11) & 131071] * fTemp10 + fTemp9 * fVec1[(IOTA0 - iTemp7) & 131071] - fRec3[1];
			fRec3[0] = fRec3[1] + fSlow4 * fTemp12;
			float fRec4 = fRec3[1] + fSlow3 * fTemp12;
			float fTemp13 = fRec4 - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow6 * fTemp13;
			float fTemp14 = fRec0[1] + fSlow5 * fTemp13;
			fRec1[0] = fRec1[1] + fSlow7 * fTemp14;
			float fRec2 = fRec1[1] + fSlow0 * fTemp14;
			output0[i0] = FAUSTFLOAT(fRec2 / (fSlow8 * std::fabs(fRec2) + 1.0f));
			float fTemp15 = float(input1[i0]);
			fVec3[IOTA0 & 131071] = fTemp15;
			float fTemp16 = fTemp10 * fVec3[(IOTA0 - iTemp11) & 131071] + fTemp9 * fVec3[(IOTA0 - iTemp7) & 131071] - fRec18[1];
			fRec18[0] = fRec18[1] + fSlow4 * fTemp16;
			float fRec19 = fRec18[1] + fSlow3 * fTemp16;
			float fTemp17 = fRec19 - (fSlow1 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fSlow6 * fTemp17;
			float fTemp18 = fRec15[1] + fSlow5 * fTemp17;
			fRec16[0] = fRec16[1] + fSlow7 * fTemp18;
			float fRec17 = fRec16[1] + fSlow0 * fTemp18;
			output1[i0] = FAUSTFLOAT(fRec17 / (fSlow8 * std::fabs(fRec17) + 1.0f));
			iVec0[1] = iVec0[0];
			IOTA0 = IOTA0 + 1;
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			iRec14[1] = iRec14[0];
			fRec11[1] = fRec11[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec18[1] = fRec18[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
		}
	}
};
dsp* makeFl_vhs()    { return new Fl_vhs(); }

class Fl_sp12 : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	int iRec7[2];
	int iRec8[2];
	float fVec1[2];
	FAUSTFLOAT fHslider2;
	float fRec6[2];
	float fRec3[2];
	float fRec4[2];
	float fRec0[2];
	float fRec1[2];
	float fRec15[2];
	float fRec12[2];
	float fRec13[2];
	float fRec9[2];
	float fRec10[2];
 public:
	Fl_sp12() {}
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
		fHslider0 = FAUSTFLOAT(1.1e+04f);
		fHslider1 = FAUSTFLOAT(2.604e+04f);
		fHslider2 = FAUSTFLOAT(3.0f);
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
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec0[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec1[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec15[l9] = 0.0f;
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
	virtual Fl_sp12* clone() {
		return new Fl_sp12();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Input", &fHslider2, FAUSTFLOAT(3.0f), FAUSTFLOAT(-6.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider1, FAUSTFLOAT(2.604e+04f), FAUSTFLOAT(6e+03f), FAUSTFLOAT(3.2e+04f), FAUSTFLOAT(26.0f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Filter", &fHslider0, FAUSTFLOAT(1.1e+04f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(14.5f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 0.76536685f;
		float fSlow2 = fSlow0 + 1.847759f;
		float fSlow3 = fConst2 * float(fHslider1);
		float fSlow4 = 1.0737418e+09f * (fSlow3 - std::rint(fSlow3));
		float fSlow5 = std::floor(fSlow4);
		int iSlow6 = int(16777216.0f * (fSlow4 - fSlow5));
		int iSlow7 = int(fSlow5);
		float fSlow8 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow9 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow2 + 1.0f));
		float fSlow10 = 2.0f * fSlow9;
		float fSlow11 = 2.0f * fSlow0;
		float fSlow12 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow13 = 2.0f * fSlow12;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow6 + iRec8[1];
			iRec7[0] = ((iTemp0) ? 0 : (iSlow7 + iRec7[1] + (iTemp1 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec7[0] >> 6);
			fVec1[0] = fTemp2;
			int iTemp3 = float((5.9604645e-08f * (fTemp2 - fVec1[1])) < 0.0f) > 0.5f;
			fRec6[0] = ((iTemp3) ? fSlow8 * float(input0[i0]) : fRec6[1]);
			float fTemp4 = std::max<float>(-1.0f, std::min<float>(1.0f, 0.00048828125f * std::floor(2048.0f * fRec6[0] + 0.5f)));
			float fTemp5 = fTemp4 - (fSlow2 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow10 * fTemp5;
			float fTemp6 = fRec3[1] + fSlow9 * fTemp5;
			fRec4[0] = fRec4[1] + fSlow11 * fTemp6;
			float fRec5 = fRec4[1] + fSlow0 * fTemp6;
			float fTemp7 = fRec5 - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow13 * fTemp7;
			float fTemp8 = fRec0[1] + fSlow12 * fTemp7;
			fRec1[0] = fRec1[1] + fSlow11 * fTemp8;
			float fRec2 = fRec1[1] + fSlow0 * fTemp8;
			output0[i0] = FAUSTFLOAT(fRec2);
			fRec15[0] = ((iTemp3) ? fSlow8 * float(input1[i0]) : fRec15[1]);
			float fTemp9 = std::max<float>(-1.0f, std::min<float>(1.0f, 0.00048828125f * std::floor(2048.0f * fRec15[0] + 0.5f)));
			float fTemp10 = fTemp9 - (fSlow2 * fRec12[1] + fRec13[1]);
			fRec12[0] = fRec12[1] + fSlow10 * fTemp10;
			float fTemp11 = fRec12[1] + fSlow9 * fTemp10;
			fRec13[0] = fRec13[1] + fSlow11 * fTemp11;
			float fRec14 = fRec13[1] + fSlow0 * fTemp11;
			float fTemp12 = fRec14 - (fSlow1 * fRec9[1] + fRec10[1]);
			fRec9[0] = fRec9[1] + fSlow13 * fTemp12;
			float fTemp13 = fRec9[1] + fSlow12 * fTemp12;
			fRec10[0] = fRec10[1] + fSlow11 * fTemp13;
			float fRec11 = fRec10[1] + fSlow0 * fTemp13;
			output1[i0] = FAUSTFLOAT(fRec11);
			iVec0[1] = iVec0[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			fVec1[1] = fVec1[0];
			fRec6[1] = fRec6[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec15[1] = fRec15[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
		}
	}
};
dsp* makeFl_sp12()    { return new Fl_sp12(); }

class Fl_fourbit : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec3[2];
	int iRec4[2];
	float fVec1[2];
	FAUSTFLOAT fHslider1;
	float fRec2[2];
	float fConst3;
	float fConst4;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	float fRec7[2];
	float fRec5[2];
 public:
	Fl_fourbit() {}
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
		float fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(37699.113f / fConst0, 1.5676547f)));
		fConst3 = fConst2 * std::min<float>(3.4028235e+38f, 1.0f / (fConst2 + 1.0f));
		fConst4 = 2.0f * fConst3;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.1e+04f);
		fHslider1 = FAUSTFLOAT(6.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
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
			fRec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec0[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec7[l6] = 0.0f;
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
	virtual Fl_fourbit* clone() {
		return new Fl_fourbit();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Input", &fHslider1, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider0, FAUSTFLOAT(1.1e+04f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(2.2e+04f), FAUSTFLOAT(2e+01f));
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
		float fSlow5 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow6 = float(fHslider2);
		float fSlow7 = 1.0f - fSlow6;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow4 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec3[0] >> 6);
			fVec1[0] = fTemp2;
			int iTemp3 = float((5.9604645e-08f * (fTemp2 - fVec1[1])) < 0.0f) > 0.5f;
			float fTemp4 = float(input0[i0]);
			fRec2[0] = ((iTemp3) ? fSlow5 * fTemp4 : fRec2[1]);
			float fTemp5 = 0.125f * std::floor(8.0f * std::max<float>(-1.0f, std::min<float>(0.99f, fRec2[0])) + 0.5f) - fRec0[1];
			fRec0[0] = fRec0[1] + fConst4 * fTemp5;
			float fRec1 = fRec0[1] + fConst3 * fTemp5;
			output0[i0] = FAUSTFLOAT(fSlow7 * fTemp4 + fSlow6 * fRec1);
			float fTemp6 = float(input1[i0]);
			fRec7[0] = ((iTemp3) ? fSlow5 * fTemp6 : fRec7[1]);
			float fTemp7 = 0.125f * std::floor(8.0f * std::max<float>(-1.0f, std::min<float>(0.99f, fRec7[0])) + 0.5f) - fRec5[1];
			fRec5[0] = fRec5[1] + fConst4 * fTemp7;
			float fRec6 = fRec5[1] + fConst3 * fTemp7;
			output1[i0] = FAUSTFLOAT(fSlow7 * fTemp6 + fSlow6 * fRec6);
			iVec0[1] = iVec0[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec7[1] = fRec7[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFl_fourbit()    { return new Fl_fourbit(); }

class Fl_dropout : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec3[2];
	float fRec4[2];
	int iRec5[2];
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	float fVec1[2];
	float fRec6[2];
	int IOTA0;
	float fVec2[131072];
	int iConst3;
	float fConst4;
	float fConst5;
	float fConst6;
	float fConst8;
	float fConst9;
	float fRec11[2];
	float fRec12[2];
	float fRec10[2];
	float fConst10;
	float fConst11;
	float fRec7[2];
	float fConst12;
	float fRec8[2];
	FAUSTFLOAT fHslider2;
	float fConst13;
	float fConst15;
	float fConst16;
	float fRec0[2];
	float fVec3[131072];
	float fRec13[2];
 public:
	Fl_dropout() {}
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
		fConst1 = 6.2831855f / fConst0;
		float fConst2 = 0.5f * fConst0;
		iConst3 = int(fConst2) + 1;
		fConst4 = float(iConst3);
		fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(4.712389f / fConst0, 1.5676547f)));
		fConst6 = fConst5 + 1.4142135f;
		float fConst7 = 9.424778f / fConst0;
		fConst8 = std::cos(fConst7);
		fConst9 = std::sin(fConst7);
		fConst10 = fConst5 * std::min<float>(3.4028235e+38f, 1.0f / (fConst5 * fConst6 + 1.0f));
		fConst11 = 2.0f * fConst10;
		fConst12 = 2.0f * fConst5;
		fConst13 = fConst2 + -2.0f;
		float fConst14 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst15 = fConst14 * std::min<float>(3.4028235e+38f, 1.0f / (fConst14 + 1.0f));
		fConst16 = 2.0f * fConst15;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5.0f);
		fHslider1 = FAUSTFLOAT(0.7f);
		fHslider2 = FAUSTFLOAT(0.3f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec3[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec4[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec5[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec6[l6] = 0.0f;
		}
		IOTA0 = 0;
		for (int l7 = 0; l7 < 131072; l7 = l7 + 1) {
			fVec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec11[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec12[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec10[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec7[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec8[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec0[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 131072; l14 = l14 + 1) {
			fVec3[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec13[l15] = 0.0f;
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
	virtual Fl_dropout* clone() {
		return new Fl_dropout();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Slip", &fHslider2, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Holes", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider0, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0195f));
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
		float fSlow3 = float(fHslider1);
		float fSlow4 = 0.018f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fRec3[0] = fSlow2 * fRec4[1] + fSlow1 * fRec3[1];
			float fTemp0 = float(1 - iVec0[1]);
			fRec4[0] = fTemp0 + fSlow1 * fRec4[1] - fSlow2 * fRec3[1];
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp1 = 4.656613e-10f * float(iRec5[0]);
			fRec2[0] = (((fRec3[1] <= 0.0f) & (fRec3[0] > 0.0f)) ? fTemp1 : fRec2[1]);
			float fTemp2 = fSlow3 * float(fRec2[0] > 0.45f);
			float fTemp3 = 1.0f - fTemp2;
			fVec1[0] = fTemp3;
			fRec6[0] = 0.998f * (fRec6[1] + std::min<float>(3.4028235e+38f, fTemp2 + fVec1[1] + -1.0f));
			float fTemp4 = fRec6[0] + fTemp3;
			float fTemp5 = float(input0[i0]);
			fVec2[IOTA0 & 131071] = fTemp5;
			fRec11[0] = fConst9 * fRec12[1] + fConst8 * fRec11[1];
			fRec12[0] = fTemp0 + fConst8 * fRec12[1] - fConst9 * fRec11[1];
			fRec10[0] = (((fRec11[1] <= 0.0f) & (fRec11[0] > 0.0f)) ? fTemp1 : fRec10[1]);
			float fTemp6 = fRec10[0] - (fConst6 * fRec7[1] + fRec8[1]);
			fRec7[0] = fRec7[1] + fConst11 * fTemp6;
			float fTemp7 = fRec7[1] + fConst10 * fTemp6;
			fRec8[0] = fRec8[1] + fConst12 * fTemp7;
			float fRec9 = fRec8[1] + fConst5 * fTemp7;
			float fTemp8 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow4 * std::max<float>(0.0f, fRec9) + 0.02f), fConst13));
			int iTemp9 = int(std::min<float>(fConst4, fTemp8));
			int iTemp10 = std::min<int>(iConst3, std::max<int>(0, iTemp9 + 1));
			float fTemp11 = std::floor(fTemp8);
			float fTemp12 = fTemp8 - fTemp11;
			float fTemp13 = fTemp11 + (1.0f - fTemp8);
			int iTemp14 = std::min<int>(iConst3, std::max<int>(0, iTemp9));
			float fTemp15 = (fVec2[(IOTA0 - iTemp14) & 131071] * fTemp13 + fTemp12 * fVec2[(IOTA0 - iTemp10) & 131071]) * fTemp4 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst16 * fTemp15;
			float fRec1 = fRec0[1] + fConst15 * fTemp15;
			output0[i0] = FAUSTFLOAT(fRec1);
			float fTemp16 = float(input1[i0]);
			fVec3[IOTA0 & 131071] = fTemp16;
			float fTemp17 = fTemp4 * (fTemp13 * fVec3[(IOTA0 - iTemp14) & 131071] + fTemp12 * fVec3[(IOTA0 - iTemp10) & 131071]) - fRec13[1];
			fRec13[0] = fRec13[1] + fConst16 * fTemp17;
			float fRec14 = fRec13[1] + fConst15 * fTemp17;
			output1[i0] = FAUSTFLOAT(fRec14);
			iVec0[1] = iVec0[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			iRec5[1] = iRec5[0];
			fRec2[1] = fRec2[0];
			fVec1[1] = fVec1[0];
			fRec6[1] = fRec6[0];
			IOTA0 = IOTA0 + 1;
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec10[1] = fRec10[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec0[1] = fRec0[0];
			fRec13[1] = fRec13[0];
		}
	}
};
dsp* makeFl_dropout()    { return new Fl_dropout(); }

/* link with : "" */
class Fl_walkman : public dsp {
 private:
	int iRec1[2];
	float fRec0[4];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst4;
	float fConst7;
	float fConst8;
	float fConst9;
	float fConst10;
	float fRec6[2];
	float fRec7[2];
	float fConst11;
	float fRec3[2];
	float fRec4[2];
	FAUSTFLOAT fHslider1;
	float fConst12;
	float fConst13;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	float fRec13[2];
	float fRec14[2];
	float fRec10[2];
	float fRec11[2];
	float fRec9[2];
 public:
	Fl_walkman() {}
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
		float fConst2 = std::max<float>(0.001f, std::min<float>(1.1e+02f, 0.499f * fConst0)) / fConst0;
		float fConst3 = fConst0 * std::sin(6.2831855f * fConst2);
		fConst4 = 565.4867f / fConst3;
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst2, 1.5676547f)));
		float fConst6 = std::max<float>(std::fabs(fConst4), 1.0f);
		fConst7 = fConst6 * fConst5;
		fConst8 = 1.0f / fConst6;
		fConst9 = std::min<float>(3.4028235e+38f, 1.0f / (fConst5 * (fConst4 + fConst5) + 1.0f));
		fConst10 = fConst7 * fConst9;
		fConst11 = 896.23596f / fConst3;
		fConst12 = std::exp(-(1.6666666f / fConst0));
		fConst13 = std::exp(-(1e+02f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(8.5e+03f);
		fHslider1 = FAUSTFLOAT(6.0f);
		fHslider2 = FAUSTFLOAT(0.15f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec1[l0] = 0;
		}
		for (int l1 = 0; l1 < 4; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec6[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec7[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec13[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec14[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec10[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec11[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec9[l11] = 0.0f;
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
	virtual Fl_walkman* clone() {
		return new Fl_walkman();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(8.5e+03f), FAUSTFLOAT(2.5e+03f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(11.5f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider1, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.02f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Hiss", &fHslider2, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.4142135f;
		float fSlow2 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = 2.0f * fSlow0;
		float fSlow5 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow6 = 0.05f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iRec1[0] = 1103515245 * iRec1[1] + 12345;
			fRec0[0] = 0.5221894f * fRec0[3] + 4.656613e-10f * float(iRec1[0]) + 2.494956f * fRec0[1] - 2.0172658f * fRec0[2];
			float fTemp0 = 0.049922034f * fRec0[0] + 0.0506127f * fRec0[2] - (0.095993534f * fRec0[1] + 0.004408786f * fRec0[3]);
			float fTemp1 = float(input0[i0]) - fConst8 * (fConst8 * (fConst7 * fRec6[1] + fRec7[1]) + fConst4 * fRec6[1]);
			float fTemp2 = fRec6[1] + fConst10 * fTemp1;
			fRec6[0] = 2.0f * fTemp2 - fRec6[1];
			float fTemp3 = fRec7[1] + fConst7 * fTemp2;
			fRec7[0] = 2.0f * fTemp3 - fRec7[1];
			float fRec8 = fConst9 * fTemp1 + fConst8 * (fConst8 * fTemp3 + fConst11 * fTemp2);
			float fTemp4 = fRec8 - (fSlow1 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow3 * fTemp4;
			float fTemp5 = fRec3[1] + fSlow2 * fTemp4;
			fRec4[0] = fRec4[1] + fSlow4 * fTemp5;
			float fRec5 = fRec4[1] + fSlow0 * fTemp5;
			float fTemp6 = 0.7f * tanhf(fSlow5 * fRec5);
			float fTemp7 = std::fabs(fTemp6);
			float fTemp8 = ((fTemp7 > fRec2[1]) ? fConst13 : fConst12);
			fRec2[0] = fTemp7 * (1.0f - fTemp8) + fRec2[1] * fTemp8;
			output0[i0] = FAUSTFLOAT(fTemp6 + fSlow6 * std::min<float>(1.0f, 2e+01f * fRec2[0]) * fTemp0);
			float fTemp9 = float(input1[i0]) - fConst8 * (fConst8 * (fConst7 * fRec13[1] + fRec14[1]) + fConst4 * fRec13[1]);
			float fTemp10 = fRec13[1] + fConst10 * fTemp9;
			fRec13[0] = 2.0f * fTemp10 - fRec13[1];
			float fTemp11 = fRec14[1] + fConst7 * fTemp10;
			fRec14[0] = 2.0f * fTemp11 - fRec14[1];
			float fRec15 = fConst9 * fTemp9 + fConst8 * (fConst8 * fTemp11 + fConst11 * fTemp10);
			float fTemp12 = fRec15 - (fSlow1 * fRec10[1] + fRec11[1]);
			fRec10[0] = fRec10[1] + fSlow3 * fTemp12;
			float fTemp13 = fRec10[1] + fSlow2 * fTemp12;
			fRec11[0] = fRec11[1] + fSlow4 * fTemp13;
			float fRec12 = fRec11[1] + fSlow0 * fTemp13;
			float fTemp14 = 0.7f * tanhf(fSlow5 * fRec12);
			float fTemp15 = std::fabs(fTemp14);
			float fTemp16 = ((fTemp15 > fRec9[1]) ? fConst13 : fConst12);
			fRec9[0] = fTemp15 * (1.0f - fTemp16) + fRec9[1] * fTemp16;
			output1[i0] = FAUSTFLOAT(fTemp14 + fSlow6 * fTemp0 * std::min<float>(1.0f, 2e+01f * fRec9[0]));
			iRec1[1] = iRec1[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec0[j0] = fRec0[j0 - 1];
			}
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFl_walkman()    { return new Fl_walkman(); }

class Fl_aliaser : public dsp {
 private:
	int iVec0[2];
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec3[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst3;
	int iRec1[2];
	int iRec2[2];
	float fVec1[2];
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	float fRec7[2];
	int iRec5[2];
	int iRec6[2];
	float fVec2[2];
	float fRec4[2];
 public:
	Fl_aliaser() {}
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
		fConst1 = std::exp(-(6.6666665f / fConst0));
		fConst2 = std::exp(-(5e+02f / fConst0));
		fConst3 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.0f);
		fHslider1 = FAUSTFLOAT(3.5e+03f);
		fHslider2 = FAUSTFLOAT(0.7f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec3[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec1[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec2[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec0[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec7[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec5[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec6[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fVec2[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec4[l10] = 0.0f;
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
	virtual Fl_aliaser* clone() {
		return new Fl_aliaser();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider2, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider1, FAUSTFLOAT(3.5e+03f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(17.7f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Touch", &fHslider0, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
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
		float fSlow3 = 1.0f - fSlow2;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			float fTemp1 = float(input0[i0]);
			float fTemp2 = std::fabs(fTemp1);
			float fTemp3 = ((fTemp2 > fRec3[1]) ? fConst2 : fConst1);
			fRec3[0] = fTemp2 * (1.0f - fTemp3) + fRec3[1] * fTemp3;
			float fTemp4 = fConst3 * std::max<float>(2e+02f, fSlow1 * (fSlow0 * fRec3[0] + 1.0f));
			float fTemp5 = 1.0737418e+09f * (fTemp4 - std::rint(fTemp4));
			float fTemp6 = std::floor(fTemp5);
			int iTemp7 = iRec2[1] + int(16777216.0f * (fTemp5 - fTemp6));
			iRec1[0] = ((iTemp0) ? 0 : (iRec1[1] + int(fTemp6) + (iTemp7 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp7 & 16777215);
			float fTemp8 = float(iRec1[0] >> 6);
			fVec1[0] = fTemp8;
			fRec0[0] = ((float((5.9604645e-08f * (fTemp8 - fVec1[1])) < 0.0f) > 0.5f) ? fTemp1 : fRec0[1]);
			output0[i0] = FAUSTFLOAT(fSlow3 * fTemp1 + fSlow2 * fRec0[0]);
			float fTemp9 = float(input1[i0]);
			float fTemp10 = std::fabs(fTemp9);
			float fTemp11 = ((fTemp10 > fRec7[1]) ? fConst2 : fConst1);
			fRec7[0] = fTemp10 * (1.0f - fTemp11) + fRec7[1] * fTemp11;
			float fTemp12 = fConst3 * std::max<float>(2e+02f, fSlow1 * (fSlow0 * fRec7[0] + 1.0f));
			float fTemp13 = 1.0737418e+09f * (fTemp12 - std::rint(fTemp12));
			float fTemp14 = std::floor(fTemp13);
			int iTemp15 = iRec6[1] + int(16777216.0f * (fTemp13 - fTemp14));
			iRec5[0] = ((iTemp0) ? 0 : (iRec5[1] + int(fTemp14) + (iTemp15 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp0) ? 0 : iTemp15 & 16777215);
			float fTemp16 = float(iRec5[0] >> 6);
			fVec2[0] = fTemp16;
			fRec4[0] = ((float((5.9604645e-08f * (fTemp16 - fVec2[1])) < 0.0f) > 0.5f) ? fTemp9 : fRec4[1]);
			output1[i0] = FAUSTFLOAT(fSlow3 * fTemp9 + fSlow2 * fRec4[0]);
			iVec0[1] = iVec0[0];
			fRec3[1] = fRec3[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fVec1[1] = fVec1[0];
			fRec0[1] = fRec0[0];
			fRec7[1] = fRec7[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			fVec2[1] = fVec2[0];
			fRec4[1] = fRec4[0];
		}
	}
};
dsp* makeFl_aliaser()    { return new Fl_aliaser(); }

class Fl_codec : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst2;
	float fRec5[2];
	float fRec6[2];
	int iRec7[2];
	float fRec4[2];
	int IOTA0;
	int iConst4;
	float fConst5;
	FAUSTFLOAT fHslider3;
	float fConst6;
	float fRec3[65536];
	float fRec0[2];
	float fRec1[2];
	float fRec11[65536];
	float fRec8[2];
	float fRec9[2];
 public:
	Fl_codec() {}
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
		fConst2 = 6.2831855f / fConst0;
		float fConst3 = 0.5f * fConst0;
		iConst4 = int(fConst3) + 1;
		fConst5 = float(iConst4);
		fConst6 = fConst3 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(7e+03f);
		fHslider1 = FAUSTFLOAT(0.35f);
		fHslider2 = FAUSTFLOAT(9.0f);
		fHslider3 = FAUSTFLOAT(0.04f);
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
		IOTA0 = 0;
		for (int l5 = 0; l5 < 65536; l5 = l5 + 1) {
			fRec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec1[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 65536; l8 = l8 + 1) {
			fRec11[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec8[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec9[l10] = 0.0f;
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
	virtual Fl_codec* clone() {
		return new Fl_codec();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Loop", &fHslider3, FAUSTFLOAT(0.04f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.00019f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(7e+03f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(14.0f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider2, FAUSTFLOAT(9.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.029f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Drops", &fHslider1, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0009f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.4142135f;
		float fSlow2 = float(fHslider1);
		float fSlow3 = fConst2 * float(fHslider2);
		float fSlow4 = std::cos(fSlow3);
		float fSlow5 = std::sin(fSlow3);
		float fSlow6 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider3), fConst6));
		int iSlow7 = int(std::min<float>(fConst5, fSlow6));
		int iSlow8 = std::min<int>(iConst4, std::max<int>(0, iSlow7 + 1)) + 1;
		float fSlow9 = std::floor(fSlow6);
		float fSlow10 = fSlow6 - fSlow9;
		int iSlow11 = std::min<int>(iConst4, std::max<int>(0, iSlow7)) + 1;
		float fSlow12 = fSlow9 + (1.0f - fSlow6);
		float fSlow13 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow14 = 2.0f * fSlow13;
		float fSlow15 = 2.0f * fSlow0;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fRec5[0] = fSlow5 * fRec6[1] + fSlow4 * fRec5[1];
			fRec6[0] = float(1 - iVec0[1]) + fSlow4 * fRec6[1] - fSlow5 * fRec5[1];
			iRec7[0] = 1103515245 * iRec7[1] + 12345;
			fRec4[0] = (((fRec5[1] <= 0.0f) & (fRec5[0] > 0.0f)) ? 4.656613e-10f * float(iRec7[0]) : fRec4[1]);
			int iTemp0 = (0.5f * (fRec4[0] + 1.0f)) < fSlow2;
			fRec3[IOTA0 & 65535] = ((iTemp0) ? float(input0[i0]) : fSlow12 * fRec3[(IOTA0 - iSlow11) & 65535] + fSlow10 * fRec3[(IOTA0 - iSlow8) & 65535]);
			float fTemp1 = fRec3[IOTA0 & 65535];
			float fTemp2 = fTemp1 - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow14 * fTemp2;
			float fTemp3 = fRec0[1] + fSlow13 * fTemp2;
			fRec1[0] = fRec1[1] + fSlow15 * fTemp3;
			float fRec2 = fRec1[1] + fSlow0 * fTemp3;
			output0[i0] = FAUSTFLOAT(fRec2);
			fRec11[IOTA0 & 65535] = ((iTemp0) ? float(input1[i0]) : fSlow12 * fRec11[(IOTA0 - iSlow11) & 65535] + fSlow10 * fRec11[(IOTA0 - iSlow8) & 65535]);
			float fTemp4 = fRec11[IOTA0 & 65535];
			float fTemp5 = fTemp4 - (fSlow1 * fRec8[1] + fRec9[1]);
			fRec8[0] = fRec8[1] + fSlow14 * fTemp5;
			float fTemp6 = fRec8[1] + fSlow13 * fTemp5;
			fRec9[0] = fRec9[1] + fSlow15 * fTemp6;
			float fRec10 = fRec9[1] + fSlow0 * fTemp6;
			output1[i0] = FAUSTFLOAT(fRec10);
			iVec0[1] = iVec0[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			iRec7[1] = iRec7[0];
			fRec4[1] = fRec4[0];
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFl_codec()    { return new Fl_codec(); }

class Fg_repeat : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int iVec0[2];
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	int IOTA0;
	int iConst3;
	float fConst4;
	float fConst5;
	FAUSTFLOAT fHslider2;
	float fConst6;
	float fRec0[131072];
	float fRec3[131072];
 public:
	Fg_repeat() {}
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
		float fConst2 = 0.5f * fConst0;
		iConst3 = int(fConst2) + 1;
		fConst4 = float(iConst3);
		fConst5 = 1.1f / fConst0;
		fConst6 = fConst2 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(1.5f);
		fHslider2 = FAUSTFLOAT(0.12f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec2[l2] = 0;
		}
		IOTA0 = 0;
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fRec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 131072; l4 = l4 + 1) {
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
	virtual Fg_repeat* clone() {
		return new Fg_repeat();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Slice", &fHslider2, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.00078f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Every", &fHslider1, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.3f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0057f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Part", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = 1.0f - float(fHslider0);
		float fSlow1 = fConst1 / float(fHslider1);
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = std::max<float>(0.0f, std::min<float>(fConst0 * (std::max<float>(fConst5, float(fHslider2)) - fConst1), fConst6));
		int iSlow7 = int(std::min<float>(fConst4, fSlow6));
		int iSlow8 = std::min<int>(iConst3, std::max<int>(0, iSlow7 + 1)) + 1;
		float fSlow9 = std::floor(fSlow6);
		float fSlow10 = fSlow6 - fSlow9;
		int iSlow11 = std::min<int>(iConst3, std::max<int>(0, iSlow7)) + 1;
		float fSlow12 = fSlow9 + (1.0f - fSlow6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow5 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = (5.9604645e-08f * float(iRec1[0] >> 6)) > fSlow0;
			fRec0[IOTA0 & 131071] = ((iTemp2) ? float(input0[i0]) : fSlow12 * fRec0[(IOTA0 - iSlow11) & 131071] + fSlow10 * fRec0[(IOTA0 - iSlow8) & 131071]);
			output0[i0] = FAUSTFLOAT(fRec0[IOTA0 & 131071]);
			fRec3[IOTA0 & 131071] = ((iTemp2) ? float(input1[i0]) : fSlow12 * fRec3[(IOTA0 - iSlow11) & 131071] + fSlow10 * fRec3[(IOTA0 - iSlow8) & 131071]);
			output1[i0] = FAUSTFLOAT(fRec3[IOTA0 & 131071]);
			iVec0[1] = iVec0[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFg_repeat()    { return new Fg_repeat(); }

static float Fg_grainspray_faustpower2_f(float value) {
	return value * value;
}
class Fg_grainspray : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec0[2];
	int iRec1[2];
	float fVec1[2];
	int IOTA0;
	float fVec2[131072];
	int iRec3[2];
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fRec11[2];
	FAUSTFLOAT fHslider3;
	float fVec3[2];
	float fRec12[2];
	float fRec13[2];
	float fVec4[2];
	float fRec14[2];
	float fRec15[2];
	float fVec5[2];
	float fRec16[2];
	float fRec17[2];
	FAUSTFLOAT fHslider4;
	float fVec6[2];
	float fRec18[2];
	float fRec19[2];
	float fVec7[2];
	float fRec20[2];
	float fRec21[2];
	float fVec8[2];
	float fRec22[2];
	float fRec23[2];
	float fVec9[2];
	float fRec24[2];
	float fRec25[2];
 public:
	Fg_grainspray() {}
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
		fHslider0 = FAUSTFLOAT(0.09f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.4f);
		fHslider4 = FAUSTFLOAT(0.6f);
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
		IOTA0 = 0;
		for (int l4 = 0; l4 < 131072; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec3[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec11[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec12[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec13[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec4[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec14[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec15[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fVec5[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec16[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec17[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fVec6[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec18[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec19[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fVec7[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec20[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec21[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fVec8[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec22[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec23[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fVec9[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec24[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec25[l28] = 0.0f;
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
	virtual Fg_grainspray* clone() {
		return new Fg_grainspray();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Size", &fHslider0, FAUSTFLOAT(0.09f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.4f), FAUSTFLOAT(0.00039f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Scatter", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->declare(&fHslider2, "unit", "st");
		ui_interface->addHorizontalSlider("Pitch", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider1, "5", "");
		ui_interface->addHorizontalSlider("Spray", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0005f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst1 / fSlow0;
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = float(fHslider1);
		float fSlow7 = std::pow(2.0f, 0.083333336f * float(fHslider2));
		float fSlow8 = 0.5f * float(fHslider3);
		float fSlow9 = float(fHslider4);
		float fSlow10 = 0.3f * fSlow9;
		float fSlow11 = 1.0f - fSlow9;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow5 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec0[0] >> 6);
			float fTemp3 = fTemp2 + (0.75f - std::floor(fTemp2 + 0.75f));
			fVec1[0] = fTemp3;
			float fTemp4 = float(input1[i0]);
			float fTemp5 = float(input0[i0]);
			float fTemp6 = fTemp5 + fTemp4;
			fVec2[IOTA0 & 131071] = fTemp6;
			int iTemp7 = fTemp3 < fVec1[1];
			int iTemp8 = 1103515245 * (iRec3[1] + 12345);
			int iTemp9 = 1103515245 * (iTemp8 + 12345);
			int iTemp10 = 1103515245 * (iTemp9 + 12345);
			int iTemp11 = 1103515245 * (iTemp10 + 12345);
			int iTemp12 = 1103515245 * (iTemp11 + 12345);
			int iTemp13 = 1103515245 * (iTemp12 + 12345);
			int iTemp14 = 1103515245 * (iTemp13 + 12345);
			iRec3[0] = 1103515245 * (iTemp14 + 12345);
			int iRec4 = iTemp14;
			int iRec5 = iTemp13;
			int iRec6 = iTemp12;
			int iRec7 = iTemp11;
			int iRec8 = iTemp10;
			int iRec9 = iTemp9;
			int iRec10 = iTemp8;
			float fTemp15 = 4.656613e-10f * float(iRec7);
			fRec2[0] = ((iTemp7) ? fTemp15 : fRec2[1]);
			float fTemp16 = 4.656613e-10f * float(iRec6);
			fRec11[0] = ((iTemp7) ? fTemp16 : fRec11[1]);
			float fTemp17 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow8 * (fRec11[0] + 1.0f) + fSlow0 * (fTemp3 * (1.0f - fSlow7 * (fSlow6 * fRec2[0] + 1.0f)) + 1.0f) + 0.02f), 1.31e+05f));
			int iTemp18 = int(std::min<float>(131073.0f, fTemp17));
			float fTemp19 = std::floor(fTemp17);
			float fTemp20 = fTemp2 + (0.5f - std::floor(fTemp2 + 0.5f));
			fVec3[0] = fTemp20;
			int iTemp21 = fTemp20 < fVec3[1];
			float fTemp22 = 4.656613e-10f * float(iRec8);
			fRec12[0] = ((iTemp21) ? fTemp22 : fRec12[1]);
			float fTemp23 = 4.656613e-10f * float(iRec5);
			fRec13[0] = ((iTemp21) ? fTemp23 : fRec13[1]);
			float fTemp24 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow8 * (fRec13[0] + 1.0f) + fSlow0 * (fTemp20 * (1.0f - fSlow7 * (fSlow6 * fRec12[0] + 1.0f)) + 1.0f) + 0.02f), 1.31e+05f));
			int iTemp25 = int(std::min<float>(131073.0f, fTemp24));
			float fTemp26 = std::floor(fTemp24);
			float fTemp27 = fTemp2 + (0.25f - std::floor(fTemp2 + 0.25f));
			fVec4[0] = fTemp27;
			int iTemp28 = fTemp27 < fVec4[1];
			float fTemp29 = 4.656613e-10f * float(iRec9);
			fRec14[0] = ((iTemp28) ? fTemp29 : fRec14[1]);
			float fTemp30 = 4.656613e-10f * float(iRec4);
			fRec15[0] = ((iTemp28) ? fTemp30 : fRec15[1]);
			float fTemp31 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow8 * (fRec15[0] + 1.0f) + fSlow0 * (fTemp27 * (1.0f - fSlow7 * (fSlow6 * fRec14[0] + 1.0f)) + 1.0f) + 0.02f), 1.31e+05f));
			int iTemp32 = int(std::min<float>(131073.0f, fTemp31));
			float fTemp33 = std::floor(fTemp31);
			float fTemp34 = fTemp2 - std::floor(fTemp2);
			fVec5[0] = fTemp34;
			int iTemp35 = fTemp34 < fVec5[1];
			float fTemp36 = 4.656613e-10f * float(iRec10);
			fRec16[0] = ((iTemp35) ? fTemp36 : fRec16[1]);
			float fTemp37 = 4.656613e-10f * float(iRec3[0]);
			fRec17[0] = ((iTemp35) ? fTemp37 : fRec17[1]);
			float fTemp38 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow8 * (fRec17[0] + 1.0f) + fSlow0 * (fTemp34 * (1.0f - fSlow7 * (fSlow6 * fRec16[0] + 1.0f)) + 1.0f) + 0.02f), 1.31e+05f));
			int iTemp39 = int(std::min<float>(131073.0f, fTemp38));
			float fTemp40 = std::floor(fTemp38);
			output0[i0] = FAUSTFLOAT(fSlow11 * fTemp5 + fSlow10 * ((fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp39))) & 131071] * (fTemp40 + (1.0f - fTemp38)) + (fTemp38 - fTemp40) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp39 + 1))) & 131071]) * Fg_grainspray_faustpower2_f(std::sin(3.1415927f * fTemp34)) + (fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp32))) & 131071] * (fTemp33 + (1.0f - fTemp31)) + (fTemp31 - fTemp33) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp32 + 1))) & 131071]) * Fg_grainspray_faustpower2_f(std::sin(3.1415927f * fTemp27)) + (fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp25))) & 131071] * (fTemp26 + (1.0f - fTemp24)) + (fTemp24 - fTemp26) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp25 + 1))) & 131071]) * Fg_grainspray_faustpower2_f(std::sin(3.1415927f * fTemp20)) + (fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp18))) & 131071] * (fTemp19 + (1.0f - fTemp17)) + (fTemp17 - fTemp19) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp18 + 1))) & 131071]) * Fg_grainspray_faustpower2_f(std::sin(3.1415927f * fTemp3))));
			float fTemp41 = fTemp2 + (0.875f - std::floor(fTemp2 + 0.875f));
			fVec6[0] = fTemp41;
			int iTemp42 = fTemp41 < fVec6[1];
			fRec18[0] = ((iTemp42) ? fTemp37 : fRec18[1]);
			fRec19[0] = ((iTemp42) ? fTemp36 : fRec19[1]);
			float fTemp43 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow8 * (fRec19[0] + 1.0f) + fSlow0 * (fTemp41 * (1.0f - fSlow7 * (fSlow6 * fRec18[0] + 1.0f)) + 1.0f) + 0.02f), 1.31e+05f));
			int iTemp44 = int(std::min<float>(131073.0f, fTemp43));
			float fTemp45 = std::floor(fTemp43);
			float fTemp46 = fTemp2 + (0.625f - std::floor(fTemp2 + 0.625f));
			fVec7[0] = fTemp46;
			int iTemp47 = fTemp46 < fVec7[1];
			fRec20[0] = ((iTemp47) ? fTemp30 : fRec20[1]);
			fRec21[0] = ((iTemp47) ? fTemp29 : fRec21[1]);
			float fTemp48 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow8 * (fRec21[0] + 1.0f) + fSlow0 * (fTemp46 * (1.0f - fSlow7 * (fSlow6 * fRec20[0] + 1.0f)) + 1.0f) + 0.02f), 1.31e+05f));
			int iTemp49 = int(std::min<float>(131073.0f, fTemp48));
			float fTemp50 = std::floor(fTemp48);
			float fTemp51 = fTemp2 + (0.375f - std::floor(fTemp2 + 0.375f));
			fVec8[0] = fTemp51;
			int iTemp52 = fTemp51 < fVec8[1];
			fRec22[0] = ((iTemp52) ? fTemp23 : fRec22[1]);
			fRec23[0] = ((iTemp52) ? fTemp22 : fRec23[1]);
			float fTemp53 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow8 * (fRec23[0] + 1.0f) + fSlow0 * (fTemp51 * (1.0f - fSlow7 * (fSlow6 * fRec22[0] + 1.0f)) + 1.0f) + 0.02f), 1.31e+05f));
			int iTemp54 = int(std::min<float>(131073.0f, fTemp53));
			float fTemp55 = std::floor(fTemp53);
			float fTemp56 = fTemp2 + (0.125f - std::floor(fTemp2 + 0.125f));
			fVec9[0] = fTemp56;
			int iTemp57 = fTemp56 < fVec9[1];
			fRec24[0] = ((iTemp57) ? fTemp16 : fRec24[1]);
			fRec25[0] = ((iTemp57) ? fTemp15 : fRec25[1]);
			float fTemp58 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow8 * (fRec25[0] + 1.0f) + fSlow0 * (fTemp56 * (1.0f - fSlow7 * (fSlow6 * fRec24[0] + 1.0f)) + 1.0f) + 0.02f), 1.31e+05f));
			int iTemp59 = int(std::min<float>(131073.0f, fTemp58));
			float fTemp60 = std::floor(fTemp58);
			output1[i0] = FAUSTFLOAT(fSlow11 * fTemp4 + fSlow10 * ((fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp59))) & 131071] * (fTemp60 + (1.0f - fTemp58)) + (fTemp58 - fTemp60) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp59 + 1))) & 131071]) * Fg_grainspray_faustpower2_f(std::sin(3.1415927f * fTemp56)) + (fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp54))) & 131071] * (fTemp55 + (1.0f - fTemp53)) + (fTemp53 - fTemp55) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp54 + 1))) & 131071]) * Fg_grainspray_faustpower2_f(std::sin(3.1415927f * fTemp51)) + (fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp49))) & 131071] * (fTemp50 + (1.0f - fTemp48)) + (fTemp48 - fTemp50) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp49 + 1))) & 131071]) * Fg_grainspray_faustpower2_f(std::sin(3.1415927f * fTemp46)) + (fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp44))) & 131071] * (fTemp45 + (1.0f - fTemp43)) + (fTemp43 - fTemp45) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp44 + 1))) & 131071]) * Fg_grainspray_faustpower2_f(std::sin(3.1415927f * fTemp41))));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			fVec1[1] = fVec1[0];
			IOTA0 = IOTA0 + 1;
			iRec3[1] = iRec3[0];
			fRec2[1] = fRec2[0];
			fRec11[1] = fRec11[0];
			fVec3[1] = fVec3[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fVec4[1] = fVec4[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fVec5[1] = fVec5[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fVec6[1] = fVec6[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fVec7[1] = fVec7[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fVec8[1] = fVec8[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fVec9[1] = fVec9[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
		}
	}
};
dsp* makeFg_grainspray()    { return new Fg_grainspray(); }

class Fg_reverser : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec0[2];
	int iRec1[2];
	FAUSTFLOAT fHslider1;
	int IOTA0;
	float fVec1[131072];
	float fConst2;
	FAUSTFLOAT fHslider2;
	float fVec2[131072];
 public:
	Fg_reverser() {}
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
		fConst2 = 2.0f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.8f);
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
		IOTA0 = 0;
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 131072; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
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
	virtual Fg_reverser* clone() {
		return new Fg_reverser();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Edge", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0019f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Slice", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.00115f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst1 / fSlow0;
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = float(fHslider1);
		float fSlow7 = fConst2 * fSlow0;
		float fSlow8 = float(fHslider2);
		float fSlow9 = 1.0f - fSlow8;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow5 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec0[0] >> 6);
			float fTemp3 = fTemp2 + (0.5f - std::floor(fTemp2 + 0.5f));
			float fTemp4 = std::pow(std::sin(3.1415927f * fTemp3), fSlow6);
			float fTemp5 = float(input0[i0]);
			fVec1[IOTA0 & 131071] = fTemp5;
			float fTemp6 = std::max<float>(0.0f, std::min<float>(fSlow7 * fTemp3, 1.31e+05f));
			int iTemp7 = int(std::min<float>(131073.0f, fTemp6));
			int iTemp8 = std::min<int>(131073, std::max<int>(0, iTemp7 + 1));
			float fTemp9 = std::floor(fTemp6);
			float fTemp10 = fTemp6 - fTemp9;
			float fTemp11 = fTemp9 + (1.0f - fTemp6);
			int iTemp12 = std::min<int>(131073, std::max<int>(0, iTemp7));
			float fTemp13 = fTemp2 - std::floor(fTemp2);
			float fTemp14 = std::pow(std::sin(3.1415927f * fTemp13), fSlow6);
			float fTemp15 = std::max<float>(0.0f, std::min<float>(fSlow7 * fTemp13, 1.31e+05f));
			int iTemp16 = int(std::min<float>(131073.0f, fTemp15));
			int iTemp17 = std::min<int>(131073, std::max<int>(0, iTemp16 + 1));
			float fTemp18 = std::floor(fTemp15);
			float fTemp19 = fTemp15 - fTemp18;
			float fTemp20 = fTemp18 + (1.0f - fTemp15);
			int iTemp21 = std::min<int>(131073, std::max<int>(0, iTemp16));
			output0[i0] = FAUSTFLOAT(fSlow9 * fTemp5 + fSlow8 * ((fVec1[(IOTA0 - iTemp21) & 131071] * fTemp20 + fTemp19 * fVec1[(IOTA0 - iTemp17) & 131071]) * fTemp14 + (fVec1[(IOTA0 - iTemp12) & 131071] * fTemp11 + fTemp10 * fVec1[(IOTA0 - iTemp8) & 131071]) * fTemp4));
			float fTemp22 = float(input1[i0]);
			fVec2[IOTA0 & 131071] = fTemp22;
			output1[i0] = FAUSTFLOAT(fSlow9 * fTemp22 + fSlow8 * (fTemp14 * (fTemp20 * fVec2[(IOTA0 - iTemp21) & 131071] + fTemp19 * fVec2[(IOTA0 - iTemp17) & 131071]) + fTemp4 * (fTemp11 * fVec2[(IOTA0 - iTemp12) & 131071] + fTemp10 * fVec2[(IOTA0 - iTemp8) & 131071])));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFg_reverser()    { return new Fg_reverser(); }

class Fg_halftime : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec0[2];
	int iRec1[2];
	int IOTA0;
	float fVec1[131072];
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fVec2[131072];
 public:
	Fg_halftime() {}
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
		fConst2 = 0.5f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(1.0f);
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
		IOTA0 = 0;
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 131072; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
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
	virtual Fg_halftime* clone() {
		return new Fg_halftime();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Window", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0019f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst1 / fSlow0;
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = fConst2 * fSlow0;
		float fSlow7 = float(fHslider1);
		float fSlow8 = 0.6f * fSlow7;
		float fSlow9 = 1.0f - fSlow7;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow5 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec0[0] >> 6);
			float fTemp3 = std::floor(fTemp2 + 0.5f);
			float fTemp4 = fTemp2 + (0.5f - fTemp3);
			float fTemp5 = std::min<float>(1.0f, 2e+01f * std::min<float>(fTemp4, fTemp3 + (0.5f - fTemp2)));
			float fTemp6 = float(input0[i0]);
			fVec1[IOTA0 & 131071] = fTemp6;
			float fTemp7 = std::max<float>(0.0f, std::min<float>(fSlow6 * fTemp4, 1.31e+05f));
			int iTemp8 = int(std::min<float>(131073.0f, fTemp7));
			int iTemp9 = std::min<int>(131073, std::max<int>(0, iTemp8 + 1));
			float fTemp10 = std::floor(fTemp7);
			float fTemp11 = fTemp7 - fTemp10;
			float fTemp12 = fTemp10 + (1.0f - fTemp7);
			int iTemp13 = std::min<int>(131073, std::max<int>(0, iTemp8));
			float fTemp14 = std::floor(fTemp2);
			float fTemp15 = fTemp2 - fTemp14;
			float fTemp16 = std::min<float>(1.0f, 2e+01f * std::min<float>(fTemp15, fTemp14 + (1.0f - fTemp2)));
			float fTemp17 = std::max<float>(0.0f, std::min<float>(fSlow6 * fTemp15, 1.31e+05f));
			int iTemp18 = int(std::min<float>(131073.0f, fTemp17));
			int iTemp19 = std::min<int>(131073, std::max<int>(0, iTemp18 + 1));
			float fTemp20 = std::floor(fTemp17);
			float fTemp21 = fTemp17 - fTemp20;
			float fTemp22 = fTemp20 + (1.0f - fTemp17);
			int iTemp23 = std::min<int>(131073, std::max<int>(0, iTemp18));
			output0[i0] = FAUSTFLOAT(fSlow9 * fTemp6 + fSlow8 * ((fVec1[(IOTA0 - iTemp23) & 131071] * fTemp22 + fTemp21 * fVec1[(IOTA0 - iTemp19) & 131071]) * fTemp16 + (fVec1[(IOTA0 - iTemp13) & 131071] * fTemp12 + fTemp11 * fVec1[(IOTA0 - iTemp9) & 131071]) * fTemp5));
			float fTemp24 = float(input1[i0]);
			fVec2[IOTA0 & 131071] = fTemp24;
			output1[i0] = FAUSTFLOAT(fSlow9 * fTemp24 + fSlow8 * (fTemp16 * (fTemp22 * fVec2[(IOTA0 - iTemp23) & 131071] + fTemp21 * fVec2[(IOTA0 - iTemp19) & 131071]) + fTemp5 * (fTemp12 * fVec2[(IOTA0 - iTemp13) & 131071] + fTemp11 * fVec2[(IOTA0 - iTemp9) & 131071])));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFg_halftime()    { return new Fg_halftime(); }

class Fg_scratchSIG0 {
  private:
	int iVec2[2];
	int iRec2[2];
  public:
	int getNumInputsFg_scratchSIG0() {
		return 0;
	}
	int getNumOutputsFg_scratchSIG0() {
		return 1;
	}
	void instanceInitFg_scratchSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
		}
	}
	void fillFg_scratchSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec2[0] = (iVec2[1] + iRec2[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec2[0]));
			iVec2[1] = iVec2[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fg_scratchSIG0* newFg_scratchSIG0() { return (Fg_scratchSIG0*)new Fg_scratchSIG0(); }
static void deleteFg_scratchSIG0(Fg_scratchSIG0* dsp) { delete dsp; }
static float ftbl0Fg_scratchSIG0[65536];
class Fg_scratch : public dsp {
 private:
	int IOTA0;
	float fVec0[131072];
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec0[2];
	int iRec1[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider3;
	float fVec3[131072];
 public:
	Fg_scratch() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fg_scratchSIG0* sig0 = newFg_scratchSIG0();
		sig0->instanceInitFg_scratchSIG0(sample_rate);
		sig0->fillFg_scratchSIG0(65536, ftbl0Fg_scratchSIG0);
		deleteFg_scratchSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.3f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(1.7f);
		fHslider3 = FAUSTFLOAT(0.18f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 131072; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec0[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec1[l3] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec3[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec4[l7] = 0;
		}
		for (int l8 = 0; l8 < 131072; l8 = l8 + 1) {
			fVec3[l8] = 0.0f;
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
	virtual Fg_scratch* clone() {
		return new Fg_scratch();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Throw", &fHslider3, FAUSTFLOAT(0.18f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.00059f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider2, FAUSTFLOAT(1.7f), FAUSTFLOAT(0.2f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0088f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Turn", &fHslider0, FAUSTFLOAT(3.3f), FAUSTFLOAT(0.2f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0088f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Style", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow6 = fConst1 * float(fHslider2);
		float fSlow7 = 1.0737418e+09f * (fSlow6 - std::rint(fSlow6));
		float fSlow8 = std::floor(fSlow7);
		int iSlow9 = int(16777216.0f * (fSlow7 - fSlow8));
		int iSlow10 = int(fSlow8);
		float fSlow11 = 1.0f - fSlow5;
		float fSlow12 = 0.5f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[IOTA0 & 131071] = fTemp0;
			iVec1[0] = 1;
			int iTemp1 = 1 - iVec1[1];
			int iTemp2 = iSlow3 + iRec1[1];
			iRec0[0] = ((iTemp1) ? 0 : (iSlow4 + iRec0[1] + (iTemp2 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			int iTemp3 = iSlow9 + iRec4[1];
			iRec3[0] = ((iTemp1) ? 0 : (iSlow10 + iRec3[1] + (iTemp3 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp1) ? 0 : iTemp3 & 16777215);
			float fTemp4 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow12 * (fSlow11 * ftbl0Fg_scratchSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))] + fSlow5 * (2.0f * (1.0f - std::fabs(1.1920929e-07f * float(iRec0[0] >> 6) + -1.0f)) + -1.0f) + 1.0f) + 0.02f), 1.31e+05f));
			int iTemp5 = int(std::min<float>(131073.0f, fTemp4));
			int iTemp6 = std::min<int>(131073, std::max<int>(0, iTemp5 + 1));
			float fTemp7 = std::floor(fTemp4);
			float fTemp8 = fTemp4 - fTemp7;
			float fTemp9 = fTemp7 + (1.0f - fTemp4);
			int iTemp10 = std::min<int>(131073, std::max<int>(0, iTemp5));
			output0[i0] = FAUSTFLOAT(fVec0[(IOTA0 - iTemp10) & 131071] * fTemp9 + fTemp8 * fVec0[(IOTA0 - iTemp6) & 131071]);
			float fTemp11 = float(input1[i0]);
			fVec3[IOTA0 & 131071] = fTemp11;
			output1[i0] = FAUSTFLOAT(fTemp9 * fVec3[(IOTA0 - iTemp10) & 131071] + fTemp8 * fVec3[(IOTA0 - iTemp6) & 131071]);
			IOTA0 = IOTA0 + 1;
			iVec1[1] = iVec1[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
		}
	}
};
dsp* makeFg_scratch()    { return new Fg_scratch(); }
