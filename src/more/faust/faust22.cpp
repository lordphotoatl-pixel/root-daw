// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

class Fx_blendlow : public dsp {
 private:
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fRec3[2];
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	float fConst4;
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	float fRec5[2];
	float fRec6[2];
	FAUSTFLOAT fHslider3;
 public:
	Fx_blendlow() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(942.4778f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		fConst4 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst5 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(28.0f);
		fHslider1 = FAUSTFLOAT(3.6e+03f);
		fHslider2 = FAUSTFLOAT(2.6e+02f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec6[l5] = 0.0f;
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
	virtual Fx_blendlow* clone() {
		return new Fx_blendlow();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Clean below", &fHslider2, FAUSTFLOAT(2.6e+02f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(0.84f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider0, FAUSTFLOAT(28.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(52.0f), FAUSTFLOAT(0.052f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(3.6e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.3f));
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
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = 0.5882353f * fSlow0;
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider1), 1.5676547f)));
		float fSlow3 = fSlow2 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 + 1.0f));
		float fSlow4 = 2.0f * fSlow3;
		float fSlow5 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider2), 1.5676547f)));
		float fSlow6 = fSlow5 + 1.4142135f;
		float fSlow7 = fSlow5 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow5 * fSlow6 + 1.0f));
		float fSlow8 = 2.0f * fSlow7;
		float fSlow9 = 2.0f * fSlow5;
		float fSlow10 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -3.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = fTemp0 - fRec3[1];
			fRec3[0] = fRec3[1] + fConst3 * fTemp1;
			float fRec4 = fConst2 * fTemp1;
			float fTemp2 = fSlow0 * fRec4;
			int iTemp3 = fTemp2 > 0.0f;
			float fTemp4 = fSlow1 * fRec4;
			float fTemp5 = ((iTemp3) ? 1.1246104f * float(iTemp3 - (fTemp2 < 0.0f)) * (1.0f - std::exp(-(2.2f * std::fabs(fTemp2)))) : 1.9118377f * float((fTemp4 > 0.0f) - (fTemp4 < 0.0f)) * (1.0f - std::exp(-(2.2f * std::fabs(fTemp4)))));
			fVec0[0] = fTemp5;
			fRec2[0] = fConst4 * fRec2[1] + fTemp5 - fVec0[1];
			float fTemp6 = fRec2[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow4 * fTemp6;
			float fRec1 = fRec0[1] + fSlow3 * fTemp6;
			float fTemp7 = fTemp0 - (fSlow6 * fRec5[1] + fRec6[1]);
			fRec5[0] = fRec5[1] + fSlow8 * fTemp7;
			float fTemp8 = fRec5[1] + fSlow7 * fTemp7;
			fRec6[0] = fRec6[1] + fSlow9 * fTemp8;
			float fRec7 = fRec6[1] + fSlow5 * fTemp8;
			float fTemp9 = fSlow10 * (1.2f * fRec7 + 0.6f * fRec1);
			output0[i0] = FAUSTFLOAT(fTemp9);
			output1[i0] = FAUSTFLOAT(fTemp9);
			fRec3[1] = fRec3[0];
			fVec0[1] = fVec0[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFx_blendlow()    { return new Fx_blendlow(); }

class Fx_slewbox : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fRec0[2];
	int fSampleRate;
 public:
	Fx_slewbox() {}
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
		fHslider0 = FAUSTFLOAT(0.03f);
		fHslider1 = FAUSTFLOAT(12.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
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
	virtual Fx_slewbox* clone() {
		return new Fx_slewbox();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Push", &fHslider1, FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(36.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.03f), FAUSTFLOAT(0.003f), FAUSTFLOAT(0.3f), FAUSTFLOAT(0.000297f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider1));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = fRec0[1] + std::max<float>(-fSlow0, std::min<float>(fSlow0, fSlow1 * (float(input0[i0]) + float(input1[i0])) - fRec0[1]));
			output0[i0] = FAUSTFLOAT(fRec0[0]);
			output1[i0] = FAUSTFLOAT(fRec0[0]);
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFx_slewbox()    { return new Fx_slewbox(); }

class Fx_bitfuzz : public dsp {
 private:
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fRec3[2];
	float fConst4;
	float fConst5;
	float fRec2[2];
	int iVec0[2];
	float fRec5[2];
	float fConst6;
	float fRec6[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst7;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
 public:
	Fx_bitfuzz() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		fConst4 = std::exp(-(1e+01f / fConst0));
		fConst5 = std::exp(-(5e+02f / fConst0));
		fConst6 = std::exp(-(8.333333f / fConst0));
		fConst7 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(1.8e+03f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec0[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec5[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec0[l5] = 0.0f;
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
	virtual Fx_bitfuzz* clone() {
		return new Fx_bitfuzz();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Follow", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(1.8e+03f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(7.7f));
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
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst7 * float(fHslider1), 1.5676547f)));
		float fSlow2 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = std::pow(1e+01f, 0.05f * (float(fHslider2) + -9.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec3[1];
			fRec3[0] = fRec3[1] + fConst3 * fTemp0;
			float fRec4 = fConst2 * fTemp0;
			float fTemp1 = std::fabs(fRec4);
			float fTemp2 = ((fTemp1 > fRec2[1]) ? fConst5 : fConst4);
			fRec2[0] = fTemp1 * (1.0f - fTemp2) + fRec2[1] * fTemp2;
			int iTemp3 = fRec2[0] > 0.003f;
			iVec0[0] = iTemp3;
			fRec5[0] = 0.99f * (fRec5[1] + std::min<float>(3.4028235e+38f, float(iVec0[1] - iTemp3)));
			float fTemp4 = ((fTemp1 > fRec6[1]) ? fConst5 : fConst6);
			fRec6[0] = fTemp1 * (1.0f - fTemp4) + fRec6[1] * fTemp4;
			float fTemp5 = std::max<float>(-1.0f, std::min<float>(1.0f, 3e+02f * fRec4)) * (1.0f - fSlow0 * (1.0f - std::min<float>(1.0f, 5.0f * fRec6[0]))) * (fRec5[0] + float(iTemp3)) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow3 * fTemp5;
			float fRec1 = fRec0[1] + fSlow2 * fTemp5;
			float fTemp6 = fSlow4 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp6);
			output1[i0] = FAUSTFLOAT(fTemp6);
			fRec3[1] = fRec3[0];
			fRec2[1] = fRec2[0];
			iVec0[1] = iVec0[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFx_bitfuzz()    { return new Fx_bitfuzz(); }

class Fx_pluckmore : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	float fConst3;
	float fRec1[2];
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	float fRec2[2];
	FAUSTFLOAT fHslider1;
 public:
	Fx_pluckmore() {}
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
		fConst2 = std::exp(-(4e+01f / fConst0));
		fConst3 = std::exp(-(1.25e+03f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5.0f);
		fHslider1 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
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
	virtual Fx_pluckmore* clone() {
		return new Fx_pluckmore();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Pick", &fHslider0, FAUSTFLOAT(5.0f), FAUSTFLOAT(-8.0f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.022f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 0.5f * std::pow(1e+01f, 0.05f * (float(fHslider1) + -3.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? fConst2 : fConst1);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			float fTemp3 = ((fTemp1 > fRec1[1]) ? fConst3 : fConst1);
			fRec1[0] = fTemp1 * (1.0f - fTemp3) + fRec1[1] * fTemp3;
			float fTemp4 = std::min<float>(4.0f, std::max<float>(0.1f, fSlow0 * (fRec1[0] - fRec0[0]) + 1.0f));
			fVec0[0] = fTemp4;
			fRec2[0] = 0.9f * (fRec2[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp4));
			float fTemp5 = fSlow1 * fTemp0 * (fRec2[0] + fTemp4);
			output0[i0] = FAUSTFLOAT(fTemp5);
			output1[i0] = FAUSTFLOAT(fTemp5);
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fVec0[1] = fVec0[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFx_pluckmore()    { return new Fx_pluckmore(); }

class Fx_longnote : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec2[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst4;
	float fConst5;
	float fRec0[2];
 public:
	Fx_longnote() {}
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
		fConst1 = std::exp(-(4.0f / fConst0));
		fConst2 = std::exp(-(2.5e+02f / fConst0));
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst4 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = 2.0f * fConst4;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(0.75f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec2[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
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
	virtual Fx_longnote* clone() {
		return new Fx_longnote();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Target", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.00055f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Sustain", &fHslider1, FAUSTFLOAT(0.75f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec2[1]) ? fConst2 : fConst1);
			fRec2[0] = fTemp1 * (1.0f - fTemp2) + fRec2[1] * fTemp2;
			float fTemp3 = 0.5f * fTemp0 * std::min<float>(24.0f, std::pow(fSlow0 / std::max<float>(0.0025f, fRec2[0]), fSlow1)) - fRec0[1];
			fRec0[0] = fRec0[1] + fConst5 * fTemp3;
			float fRec1 = fRec0[1] + fConst4 * fTemp3;
			float fTemp4 = std::max<float>(-1.0f, std::min<float>(1.0f, fRec1));
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFx_longnote()    { return new Fx_longnote(); }

/* link with : "" */
class Fx_powerbox : public dsp {
 private:
	float fConst0;
	int fSampleRate;
	float fConst2;
	float fRec3[2];
	float fConst3;
	int IOTA0;
	float fVec0[131072];
	FAUSTFLOAT fHslider0;
	float fRec4[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fVec1[2];
	float fConst4;
	float fRec2[2];
	FAUSTFLOAT fHslider3;
	float fConst5;
	float fRec0[2];
	FAUSTFLOAT fHslider4;
 public:
	Fx_powerbox() {}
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
		fConst0 = tanhf(0.2f);
		float fConst1 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst2 = float(int(0.06f * fConst1));
		fConst3 = 1.0f / float(int(0.03f * fConst1));
		fConst4 = std::pow(0.995f, 4.41e+04f / fConst1);
		fConst5 = 3.1415927f / fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(2e+01f);
		fHslider3 = FAUSTFLOAT(4e+03f);
		fHslider4 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec4[l2] = 0.0f;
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
	virtual Fx_powerbox* clone() {
		return new Fx_powerbox();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Fifth", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Octave", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider2, FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(44.0f), FAUSTFLOAT(0.044f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider3, FAUSTFLOAT(4e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.3f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider3), 1.5676547f)));
		float fSlow4 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 + 1.0f));
		float fSlow5 = 2.0f * fSlow4;
		float fSlow6 = std::pow(1e+01f, 0.05f * (float(fHslider4) + -7.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec3[0] = std::fmod(fConst2 + fRec3[1] + -1.0f, fConst2);
			float fTemp0 = std::min<float>(fConst3 * fRec3[0], 1.0f);
			float fTemp1 = float(input0[i0]) + float(input1[i0]);
			fVec0[IOTA0 & 131071] = fTemp1;
			float fTemp2 = std::max<float>(0.0f, fConst2 + fRec3[0]);
			int iTemp3 = int(std::min<float>(65537.0f, fTemp2));
			float fTemp4 = std::floor(fTemp2);
			float fTemp5 = std::max<float>(0.0f, fRec3[0]);
			int iTemp6 = int(std::min<float>(65537.0f, fTemp5));
			float fTemp7 = std::floor(fTemp5);
			fRec4[0] = std::fmod(fConst2 + fRec4[1] + -0.49830708f, fConst2);
			float fTemp8 = std::min<float>(fConst3 * fRec4[0], 1.0f);
			float fTemp9 = std::max<float>(0.0f, fConst2 + fRec4[0]);
			int iTemp10 = int(std::min<float>(65537.0f, fTemp9));
			float fTemp11 = std::floor(fTemp9);
			float fTemp12 = std::max<float>(0.0f, fRec4[0]);
			int iTemp13 = int(std::min<float>(65537.0f, fTemp12));
			float fTemp14 = std::floor(fTemp12);
			float fTemp15 = tanhf(fSlow2 * (fTemp1 + fSlow1 * ((fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp13))) & 131071] * (fTemp14 + (1.0f - fTemp12)) + (fTemp12 - fTemp14) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp13 + 1))) & 131071]) * fTemp8 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp10))) & 131071] * (fTemp11 + (1.0f - fTemp9)) + (fTemp9 - fTemp11) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp10 + 1))) & 131071]) * (1.0f - fTemp8)) + fSlow0 * ((fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6))) & 131071] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6 + 1))) & 131071]) * fTemp0 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3))) & 131071] * (fTemp4 + (1.0f - fTemp2)) + (fTemp2 - fTemp4) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3 + 1))) & 131071]) * (1.0f - fTemp0))) + 0.2f);
			fVec1[0] = fTemp15 - fConst0;
			fRec2[0] = fConst4 * fRec2[1] + fTemp15 - fVec1[1] - fConst0;
			float fTemp16 = fRec2[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow5 * fTemp16;
			float fRec1 = fRec0[1] + fSlow4 * fTemp16;
			float fTemp17 = fSlow6 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp17);
			output1[i0] = FAUSTFLOAT(fTemp17);
			fRec3[1] = fRec3[0];
			IOTA0 = IOTA0 + 1;
			fRec4[1] = fRec4[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFx_powerbox()    { return new Fx_powerbox(); }

class Fx_subsquare : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	float fConst3;
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	int iRec3[2];
	float fConst5;
	float fConst6;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
 public:
	Fx_subsquare() {}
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
		fConst1 = std::exp(-(8.333333f / fConst0));
		fConst2 = std::exp(-(2.5e+02f / fConst0));
		fConst3 = 3.1415927f / fConst0;
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(879.64594f / fConst0, 1.5676547f)));
		fConst5 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 + 1.0f));
		fConst6 = 2.0f * fConst5;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.2e+02f);
		fHslider1 = FAUSTFLOAT(1.2f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec4[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec5[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec6[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec3[l4] = 0;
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
	virtual Fx_subsquare* clone() {
		return new Fx_subsquare();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Below", &fHslider0, FAUSTFLOAT(3.2e+02f), FAUSTFLOAT(1.2e+02f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(0.58f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Sub", &fHslider1, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.5f), FAUSTFLOAT(0.0025f));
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
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.4142135f;
		float fSlow2 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = 2.0f * fSlow0;
		float fSlow5 = float(fHslider1);
		float fSlow6 = std::pow(1e+01f, 0.05f * (float(fHslider2) + -3.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? fConst2 : fConst1);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			float fTemp3 = fTemp0 - (fSlow1 * fRec4[1] + fRec5[1]);
			fRec4[0] = fRec4[1] + fSlow3 * fTemp3;
			float fTemp4 = fRec4[1] + fSlow2 * fTemp3;
			fRec5[0] = fRec5[1] + fSlow4 * fTemp4;
			fRec6[0] = fRec5[1] + fSlow0 * fTemp4;
			iRec3[0] = iRec3[1] % 2 + ((fRec6[0] > 0.0f) & (fRec6[1] <= 0.0f));
			float fTemp5 = float(2 * iRec3[0] + -1) - fRec1[1];
			fRec1[0] = fRec1[1] + fConst6 * fTemp5;
			float fRec2 = fRec1[1] + fConst5 * fTemp5;
			float fTemp6 = fSlow6 * (fTemp0 + fSlow5 * fRec2 * fRec0[0]);
			output0[i0] = FAUSTFLOAT(fTemp6);
			output1[i0] = FAUSTFLOAT(fTemp6);
			fRec0[1] = fRec0[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			iRec3[1] = iRec3[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFx_subsquare()    { return new Fx_subsquare(); }

class Fm_ce : public dsp {
 private:
	int IOTA0;
	float fVec0[2048];
	int iVec1[2];
	int fSampleRate;
	float fConst0;
	int iConst2;
	float fConst3;
	FAUSTFLOAT fHslider0;
	float fConst4;
	int iRec2[2];
	int iRec3[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	float fConst7;
	float fConst8;
	float fRec0[2];
 public:
	Fm_ce() {}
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
		float fConst1 = 0.5f * fConst0;
		iConst2 = int(fConst1) + 1;
		fConst3 = float(iConst2);
		fConst4 = 1.0f / fConst0;
		fConst5 = fConst1 + -2.0f;
		float fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(20420.352f / fConst0, 1.5676547f)));
		fConst7 = fConst6 * std::min<float>(3.4028235e+38f, 1.0f / (fConst6 + 1.0f));
		fConst8 = 2.0f * fConst7;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.9f);
		fHslider1 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2048; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec3[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec0[l4] = 0.0f;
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
	virtual Fm_ce* clone() {
		return new Fm_ce();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider0, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.1f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0079f));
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
		float fSlow5 = 0.0022f * float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			fVec0[IOTA0 & 2047] = fTemp0;
			float fTemp1 = 0.5f * fTemp0;
			iVec1[0] = 1;
			int iTemp2 = 1 - iVec1[1];
			int iTemp3 = iSlow3 + iRec3[1];
			iRec2[0] = ((iTemp2) ? 0 : (iSlow4 + iRec2[1] + (iTemp3 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp2) ? 0 : iTemp3 & 16777215);
			float fTemp4 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * (2.0f * (1.0f - std::fabs(1.1920929e-07f * float(iRec2[0] >> 6) + -1.0f)) + -1.0f) + 0.0045f), fConst5));
			int iTemp5 = int(std::min<float>(fConst3, fTemp4));
			float fTemp6 = std::floor(fTemp4);
			float fTemp7 = 0.5f * (fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp5))) & 2047] * (fTemp6 + (1.0f - fTemp4)) + (fTemp4 - fTemp6) * fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp5 + 1))) & 2047]) - fRec0[1];
			fRec0[0] = fRec0[1] + fConst8 * fTemp7;
			float fRec1 = fRec0[1] + fConst7 * fTemp7;
			output0[i0] = FAUSTFLOAT(0.7f * (fRec1 + fTemp1));
			output1[i0] = FAUSTFLOAT(0.7f * (fTemp1 - fRec1));
			IOTA0 = IOTA0 + 1;
			iVec1[1] = iVec1[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFm_ce()    { return new Fm_ce(); }

class Fm_dim : public dsp {
 private:
	int iVec0[2];
	int fSampleRate;
	float fConst0;
	float fConst2;
	float fConst3;
	float fRec0[2];
	int IOTA0;
	float fRec1[131072];
	int iConst5;
	float fConst6;
	FAUSTFLOAT fEntry0;
	float fConst7;
	int iRec2[2];
	int iRec3[2];
	float fConst8;
 public:
	Fm_dim() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		float fConst4 = 0.5f * fConst0;
		iConst5 = int(fConst4) + 1;
		fConst6 = float(iConst5);
		fConst7 = 1.0f / fConst0;
		fConst8 = fConst4 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fEntry0 = FAUSTFLOAT(1.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		IOTA0 = 0;
		for (int l2 = 0; l2 < 131072; l2 = l2 + 1) {
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec2[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec3[l4] = 0;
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
	virtual Fm_dim* clone() {
		return new Fm_dim();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "style", "menu{'One':0;'Two':1;'Three':2;'Four':3}");
		ui_interface->addNumEntry("Button", &fEntry0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fEntry0);
		int iSlow1 = fSlow0 >= 2.0f;
		int iSlow2 = fSlow0 >= 3.0f;
		float fSlow3 = ((iSlow1) ? ((iSlow2) ? 0.003f : 0.002f) : 0.0011f);
		float fSlow4 = fConst7 * ((iSlow1) ? ((iSlow2) ? 0.8f : 0.5f) : ((fSlow0 >= 1.0f) ? 0.5f : 0.25f));
		float fSlow5 = 1.0737418e+09f * (fSlow4 - std::rint(fSlow4));
		float fSlow6 = std::floor(fSlow5);
		int iSlow7 = int(16777216.0f * (fSlow5 - fSlow6));
		int iSlow8 = int(fSlow6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = 0.5f * fTemp0 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst3 * fTemp1;
			fRec1[IOTA0 & 131071] = fConst2 * fTemp1;
			int iTemp2 = 1 - iVec0[1];
			int iTemp3 = iRec3[1] + iSlow7;
			iRec2[0] = ((iTemp2) ? 0 : (iRec2[1] + iSlow8 + (iTemp3 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp2) ? 0 : iTemp3 & 16777215);
			float fTemp4 = (2.0f * (1.0f - std::fabs(1.1920929e-07f * float(iRec2[0] >> 6) + -1.0f)) + -1.0f) * fSlow3;
			float fTemp5 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.007f - fTemp4), fConst8));
			int iTemp6 = int(std::min<float>(fConst6, fTemp5));
			float fTemp7 = std::floor(fTemp5);
			float fTemp8 = fRec1[(IOTA0 - std::min<int>(iConst5, std::max<int>(0, iTemp6))) & 131071] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fRec1[(IOTA0 - std::min<int>(iConst5, std::max<int>(0, iTemp6 + 1))) & 131071];
			float fTemp9 = std::max<float>(0.0f, std::min<float>(fConst0 * (fTemp4 + 0.007f), fConst8));
			int iTemp10 = int(std::min<float>(fConst6, fTemp9));
			float fTemp11 = std::floor(fTemp9);
			float fTemp12 = fRec1[(IOTA0 - std::min<int>(iConst5, std::max<int>(0, iTemp10))) & 131071] * (fTemp11 + (1.0f - fTemp9)) + (fTemp9 - fTemp11) * fRec1[(IOTA0 - std::min<int>(iConst5, std::max<int>(0, iTemp10 + 1))) & 131071];
			output0[i0] = FAUSTFLOAT(0.7f * (fTemp12 + 0.5f * (fTemp0 - fTemp8)));
			output1[i0] = FAUSTFLOAT(0.7f * (fTemp8 + 0.5f * (fTemp0 - fTemp12)));
			iVec0[1] = iVec0[0];
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
		}
	}
};
dsp* makeFm_dim()    { return new Fm_dim(); }

class Fm_triSIG0 {
  private:
	int iVec2[2];
	int iRec2[2];
  public:
	int getNumInputsFm_triSIG0() {
		return 0;
	}
	int getNumOutputsFm_triSIG0() {
		return 1;
	}
	void instanceInitFm_triSIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec2[l3] = 0;
		}
	}
	void fillFm_triSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec2[0] = (iVec2[1] + iRec2[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec2[0]));
			iVec2[1] = iVec2[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fm_triSIG0* newFm_triSIG0() { return (Fm_triSIG0*)new Fm_triSIG0(); }
static void deleteFm_triSIG0(Fm_triSIG0* dsp) { delete dsp; }
class Fm_triSIG1 {
  private:
	int iVec3[2];
	int iRec9[2];
  public:
	int getNumInputsFm_triSIG1() {
		return 0;
	}
	int getNumOutputsFm_triSIG1() {
		return 1;
	}
	void instanceInitFm_triSIG1(int sample_rate) {
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iVec3[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec9[l10] = 0;
		}
	}
	void fillFm_triSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec3[0] = 1;
			iRec9[0] = (iVec3[1] + iRec9[1]) % 65536;
			table[i2] = std::cos(9.58738e-05f * float(iRec9[0]));
			iVec3[1] = iVec3[0];
			iRec9[1] = iRec9[0];
		}
	}
};
static Fm_triSIG1* newFm_triSIG1() { return (Fm_triSIG1*)new Fm_triSIG1(); }
static void deleteFm_triSIG1(Fm_triSIG1* dsp) { delete dsp; }
static float ftbl0Fm_triSIG0[65536];
static float ftbl1Fm_triSIG1[65536];
class Fm_tri : public dsp {
 private:
	int IOTA0;
	float fVec0[4096];
	int iVec1[2];
	int fSampleRate;
	float fConst0;
	int iConst2;
	float fConst3;
	FAUSTFLOAT fHslider0;
	float fConst4;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider1;
	int iRec5[2];
	int iRec6[2];
	FAUSTFLOAT fHslider2;
	float fConst5;
	float fConst7;
	float fConst8;
	float fRec0[2];
	float fRec7[2];
	float fRec10[2];
 public:
	Fm_tri() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_triSIG0* sig0 = newFm_triSIG0();
		sig0->instanceInitFm_triSIG0(sample_rate);
		sig0->fillFm_triSIG0(65536, ftbl0Fm_triSIG0);
		Fm_triSIG1* sig1 = newFm_triSIG1();
		sig1->instanceInitFm_triSIG1(sample_rate);
		sig1->fillFm_triSIG1(65536, ftbl1Fm_triSIG1);
		deleteFm_triSIG0(sig0);
		deleteFm_triSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = 0.5f * fConst0;
		iConst2 = int(fConst1) + 1;
		fConst3 = float(iConst2);
		fConst4 = 1.0f / fConst0;
		fConst5 = fConst1 + -2.0f;
		float fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(26703.537f / fConst0, 1.5676547f)));
		fConst7 = fConst6 * std::min<float>(3.4028235e+38f, 1.0f / (fConst6 + 1.0f));
		fConst8 = 2.0f * fConst7;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5.5f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 4096; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec3[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec4[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec5[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec6[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec0[l8] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec7[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec10[l12] = 0.0f;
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
	virtual Fm_tri* clone() {
		return new Fm_tri();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Slow", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00195f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Fast", &fHslider0, FAUSTFLOAT(5.5f), FAUSTFLOAT(2.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.007f));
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
		float fSlow5 = fConst4 * float(fHslider1);
		float fSlow6 = 1.0737418e+09f * (fSlow5 - std::rint(fSlow5));
		float fSlow7 = std::floor(fSlow6);
		int iSlow8 = int(16777216.0f * (fSlow6 - fSlow7));
		int iSlow9 = int(fSlow7);
		float fSlow10 = 0.003f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			fVec0[IOTA0 & 4095] = fTemp0;
			float fTemp1 = 0.5f * fTemp0;
			iVec1[0] = 1;
			int iTemp2 = 1 - iVec1[1];
			int iTemp3 = iSlow3 + iRec4[1];
			iRec3[0] = ((iTemp2) ? 0 : (iSlow4 + iRec3[1] + (iTemp3 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp2) ? 0 : iTemp3 & 16777215);
			int iTemp4 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535));
			float fTemp5 = ftbl0Fm_triSIG0[iTemp4];
			int iTemp6 = iSlow8 + iRec6[1];
			iRec5[0] = ((iTemp2) ? 0 : (iSlow9 + iRec5[1] + (iTemp6 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp2) ? 0 : iTemp6 & 16777215);
			int iTemp7 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec5[0] >> 6)), 65535));
			float fTemp8 = ftbl0Fm_triSIG0[iTemp7];
			float fTemp9 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow10 * (fTemp8 + 0.18f * fTemp5) + 0.009f), fConst5));
			int iTemp10 = int(std::min<float>(fConst3, fTemp9));
			float fTemp11 = std::floor(fTemp9);
			float fTemp12 = 0.5f * (fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp10))) & 4095] * (fTemp11 + (1.0f - fTemp9)) + (fTemp9 - fTemp11) * fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp10 + 1))) & 4095]) - fRec0[1];
			fRec0[0] = fRec0[1] + fConst8 * fTemp12;
			float fRec1 = fRec0[1] + fConst7 * fTemp12;
			float fTemp13 = ftbl1Fm_triSIG1[iTemp4];
			float fTemp14 = ftbl1Fm_triSIG1[iTemp7];
			float fTemp15 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow10 * (0.8682146f * fTemp14 + 0.18f * (0.8682146f * fTemp13 - 0.4961889f * fTemp5) - 0.4961889f * fTemp8) + 0.009f), fConst5));
			int iTemp16 = int(std::min<float>(fConst3, fTemp15));
			float fTemp17 = std::floor(fTemp15);
			float fTemp18 = 0.5f * (fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp16))) & 4095] * (fTemp17 + (1.0f - fTemp15)) + (fTemp15 - fTemp17) * fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp16 + 1))) & 4095]) - fRec7[1];
			fRec7[0] = fRec7[1] + fConst8 * fTemp18;
			float fRec8 = fRec7[1] + fConst7 * fTemp18;
			output0[i0] = FAUSTFLOAT(0.5f * (fRec8 + fRec1 + fTemp1));
			float fTemp19 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.009f - fSlow10 * (0.50759315f * fTemp8 + 0.8615969f * fTemp14 + 0.18f * (0.50759315f * fTemp5 + 0.8615969f * fTemp13))), fConst5));
			int iTemp20 = int(std::min<float>(fConst3, fTemp19));
			float fTemp21 = std::floor(fTemp19);
			float fTemp22 = 0.5f * (fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp20))) & 4095] * (fTemp21 + (1.0f - fTemp19)) + (fTemp19 - fTemp21) * fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp20 + 1))) & 4095]) - fRec10[1];
			fRec10[0] = fRec10[1] + fConst8 * fTemp22;
			float fRec11 = fRec10[1] + fConst7 * fTemp22;
			output1[i0] = FAUSTFLOAT(0.5f * (fRec11 + fRec8 + fTemp1));
			IOTA0 = IOTA0 + 1;
			iVec1[1] = iVec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			fRec0[1] = fRec0[0];
			fRec7[1] = fRec7[0];
			fRec10[1] = fRec10[0];
		}
	}
};
dsp* makeFm_tri()    { return new Fm_tri(); }

class Fm_basschorSIG0 {
  private:
	int iVec1[2];
	int iRec8[2];
  public:
	int getNumInputsFm_basschorSIG0() {
		return 0;
	}
	int getNumOutputsFm_basschorSIG0() {
		return 1;
	}
	void instanceInitFm_basschorSIG0(int sample_rate) {
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iVec1[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec8[l6] = 0;
		}
	}
	void fillFm_basschorSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec8[0] = (iVec1[1] + iRec8[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec8[0]));
			iVec1[1] = iVec1[0];
			iRec8[1] = iRec8[0];
		}
	}
};
static Fm_basschorSIG0* newFm_basschorSIG0() { return (Fm_basschorSIG0*)new Fm_basschorSIG0(); }
static void deleteFm_basschorSIG0(Fm_basschorSIG0* dsp) { delete dsp; }
static float ftbl0Fm_basschorSIG0[65536];
class Fm_basschor : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec4[2];
	float fRec5[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	float fConst2;
	int iRec9[2];
	int iRec10[2];
	FAUSTFLOAT fHslider2;
	float fConst4;
	int IOTA0;
	float fVec2[2048];
	int iConst5;
	float fConst6;
	float fRec11[2];
	float fRec12[2];
 public:
	Fm_basschor() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_basschorSIG0* sig0 = newFm_basschorSIG0();
		sig0->instanceInitFm_basschorSIG0(sample_rate);
		sig0->fillFm_basschorSIG0(65536, ftbl0Fm_basschorSIG0);
		deleteFm_basschorSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 3.1415927f / fConst0;
		fConst2 = 1.0f / fConst0;
		float fConst3 = 0.5f * fConst0;
		fConst4 = fConst3 + -2.0f;
		iConst5 = int(fConst3) + 1;
		fConst6 = float(iConst5);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec4[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec5[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec1[l4] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec9[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec10[l8] = 0;
		}
		IOTA0 = 0;
		for (int l9 = 0; l9 < 2048; l9 = l9 + 1) {
			fVec2[l9] = 0.0f;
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
	virtual Fm_basschor* clone() {
		return new Fm_basschor();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Split", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(8e+01f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(0.72f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.05f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00595f));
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
		float fSlow5 = fConst2 * float(fHslider1);
		float fSlow6 = 1.0737418e+09f * (fSlow5 - std::rint(fSlow5));
		float fSlow7 = std::floor(fSlow6);
		int iSlow8 = int(16777216.0f * (fSlow6 - fSlow7));
		int iSlow9 = int(fSlow7);
		float fSlow10 = 0.0025f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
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
			float fTemp6 = 1.4142135f * (fRec6 + fRec2) + fRec7 + fRec3;
			int iTemp7 = 1 - iVec0[1];
			int iTemp8 = iSlow8 + iRec10[1];
			iRec9[0] = ((iTemp7) ? 0 : (iSlow9 + iRec9[1] + (iTemp8 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp7) ? 0 : iTemp8 & 16777215);
			float fTemp9 = fSlow10 * ftbl0Fm_basschorSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec9[0] >> 6)), 65535))];
			float fTemp10 = std::max<float>(0.0f, std::min<float>(fConst0 * (fTemp9 + 0.006f), fConst4));
			float fTemp11 = std::floor(fTemp10);
			float fTemp12 = fTemp0 - fTemp6;
			fVec2[IOTA0 & 2047] = fTemp12;
			int iTemp13 = int(std::min<float>(fConst6, fTemp10));
			float fTemp14 = fRec7 - (fSlow1 * fRec11[1] + fRec12[1]);
			fRec11[0] = fRec11[1] + fSlow3 * fTemp14;
			float fTemp15 = fRec11[1] + fSlow2 * fTemp14;
			fRec12[0] = fRec12[1] + fSlow4 * fTemp15;
			float fRec13 = fRec12[1] + fSlow0 * fTemp15;
			output0[i0] = FAUSTFLOAT(fRec13 + 0.7f * ((fTemp10 - fTemp11) * fVec2[(IOTA0 - std::min<int>(iConst5, std::max<int>(0, iTemp13 + 1))) & 2047] + fTemp0 + fVec2[(IOTA0 - std::min<int>(iConst5, std::max<int>(0, iTemp13))) & 2047] * (fTemp11 + (1.0f - fTemp10)) - fTemp6));
			float fTemp16 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.006f - fTemp9), fConst4));
			float fTemp17 = std::floor(fTemp16);
			int iTemp18 = int(std::min<float>(fConst6, fTemp16));
			output1[i0] = FAUSTFLOAT(fRec13 + 0.7f * ((fTemp16 - fTemp17) * fVec2[(IOTA0 - std::min<int>(iConst5, std::max<int>(0, iTemp18 + 1))) & 2047] + fTemp0 + fVec2[(IOTA0 - std::min<int>(iConst5, std::max<int>(0, iTemp18))) & 2047] * (fTemp17 + (1.0f - fTemp16)) - fTemp6));
			iVec0[1] = iVec0[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			IOTA0 = IOTA0 + 1;
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
		}
	}
};
dsp* makeFm_basschor()    { return new Fm_basschor(); }

class Fm_vibSIG0 {
  private:
	int iVec2[2];
	int iRec2[2];
  public:
	int getNumInputsFm_vibSIG0() {
		return 0;
	}
	int getNumOutputsFm_vibSIG0() {
		return 1;
	}
	void instanceInitFm_vibSIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec2[l3] = 0;
		}
	}
	void fillFm_vibSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec2[0] = (iVec2[1] + iRec2[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec2[0]));
			iVec2[1] = iVec2[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fm_vibSIG0* newFm_vibSIG0() { return (Fm_vibSIG0*)new Fm_vibSIG0(); }
static void deleteFm_vibSIG0(Fm_vibSIG0* dsp) { delete dsp; }
static float ftbl0Fm_vibSIG0[65536];
class Fm_vib : public dsp {
 private:
	int iVec0[2];
	int IOTA0;
	float fVec1[4096];
	int fSampleRate;
	float fConst0;
	int iConst2;
	float fConst3;
	FAUSTFLOAT fHslider0;
	float fConst4;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	float fConst7;
	float fConst8;
	float fRec0[2];
	float fVec3[4096];
	float fRec5[2];
 public:
	Fm_vib() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_vibSIG0* sig0 = newFm_vibSIG0();
		sig0->instanceInitFm_vibSIG0(sample_rate);
		sig0->fillFm_vibSIG0(65536, ftbl0Fm_vibSIG0);
		deleteFm_vibSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = 0.5f * fConst0;
		iConst2 = int(fConst1) + 1;
		fConst3 = float(iConst2);
		fConst4 = 1.0f / fConst0;
		fConst5 = fConst1 + -2.0f;
		float fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst7 = fConst6 * std::min<float>(3.4028235e+38f, 1.0f / (fConst6 + 1.0f));
		fConst8 = 2.0f * fConst7;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5.0f);
		fHslider1 = FAUSTFLOAT(0.35f);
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
			iRec3[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec4[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 4096; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec5[l8] = 0.0f;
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
	virtual Fm_vib* clone() {
		return new Fm_vib();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider0, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0115f));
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
		float fSlow5 = 0.0055f * float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = float(input0[i0]);
			fVec1[IOTA0 & 4095] = fTemp0;
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow3 + iRec4[1];
			iRec3[0] = ((iTemp1) ? 0 : (iSlow4 + iRec3[1] + (iTemp2 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * ftbl0Fm_vibSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))] + 0.006f), fConst5));
			int iTemp4 = int(std::min<float>(fConst3, fTemp3));
			int iTemp5 = std::min<int>(iConst2, std::max<int>(0, iTemp4 + 1));
			float fTemp6 = std::floor(fTemp3);
			float fTemp7 = fTemp3 - fTemp6;
			float fTemp8 = fTemp6 + (1.0f - fTemp3);
			int iTemp9 = std::min<int>(iConst2, std::max<int>(0, iTemp4));
			float fTemp10 = fVec1[(IOTA0 - iTemp9) & 4095] * fTemp8 + fTemp7 * fVec1[(IOTA0 - iTemp5) & 4095] - fRec0[1];
			fRec0[0] = fRec0[1] + fConst8 * fTemp10;
			float fRec1 = fRec0[1] + fConst7 * fTemp10;
			output0[i0] = FAUSTFLOAT(fRec1);
			float fTemp11 = float(input1[i0]);
			fVec3[IOTA0 & 4095] = fTemp11;
			float fTemp12 = fTemp8 * fVec3[(IOTA0 - iTemp9) & 4095] + fTemp7 * fVec3[(IOTA0 - iTemp5) & 4095] - fRec5[1];
			fRec5[0] = fRec5[1] + fConst8 * fTemp12;
			float fRec6 = fRec5[1] + fConst7 * fTemp12;
			output1[i0] = FAUSTFLOAT(fRec6);
			iVec0[1] = iVec0[0];
			IOTA0 = IOTA0 + 1;
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fRec0[1] = fRec0[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFm_vib()    { return new Fm_vib(); }

/* link with : "" */
class Fm_vibeSIG0 {
  private:
	int iVec1[2];
	int iRec1[2];
  public:
	int getNumInputsFm_vibeSIG0() {
		return 0;
	}
	int getNumOutputsFm_vibeSIG0() {
		return 1;
	}
	void instanceInitFm_vibeSIG0(int sample_rate) {
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec1[l2] = 0;
		}
	}
	void fillFm_vibeSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec1[0] = (iVec1[1] + iRec1[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec1[0]));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
		}
	}
};
static Fm_vibeSIG0* newFm_vibeSIG0() { return (Fm_vibeSIG0*)new Fm_vibeSIG0(); }
static void deleteFm_vibeSIG0(Fm_vibeSIG0* dsp) { delete dsp; }
static float ftbl0Fm_vibeSIG0[65536];
class Fm_vibe : public dsp {
 private:
	float fConst0;
	float fVec0[2];
	FAUSTFLOAT fEntry0;
	int iVec2[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst2;
	int iRec2[2];
	int iRec3[2];
	FAUSTFLOAT fHslider1;
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst6;
	float fRec6[2];
	float fRec5[2];
	float fRec4[2];
	float fRec0[2];
 public:
	Fm_vibe() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_vibeSIG0* sig0 = newFm_vibeSIG0();
		sig0->instanceInitFm_vibeSIG0(sample_rate);
		sig0->fillFm_vibeSIG0(65536, ftbl0Fm_vibeSIG0);
		deleteFm_vibeSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = tanhf(0.1f);
		float fConst1 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst2 = 1.0f / fConst1;
		fConst3 = 4.2e+03f / fConst1;
		fConst4 = 9e+02f / fConst1;
		fConst5 = 2.3e+02f / fConst1;
		fConst6 = 65.0f / fConst1;
	}
	virtual void instanceResetUserInterface() {
		fEntry0 = FAUSTFLOAT(1.0f);
		fHslider0 = FAUSTFLOAT(1.6f);
		fHslider1 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iVec2[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec3[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec6[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec4[l8] = 0.0f;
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
	virtual Fm_vibe* clone() {
		return new Fm_vibe();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Vibrato':0;'Chorus':1}");
		ui_interface->addNumEntry("Mode", &fEntry0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(1.6f), FAUSTFLOAT(0.2f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0098f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Intensity", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = 0.5f * float(fEntry0);
		float fSlow1 = fConst2 * float(fHslider0);
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = 3.0f * float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			fVec0[0] = fTemp0;
			iVec2[0] = 1;
			int iTemp1 = 1 - iVec2[1];
			int iTemp2 = iSlow4 + iRec3[1];
			iRec2[0] = ((iTemp1) ? 0 : (iSlow5 + iRec2[1] + (iTemp2 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = fSlow6 * std::pow(0.5f * (ftbl0Fm_vibeSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec2[0] >> 6)), 65535))] + 1.0f), 1.7f) + 0.35f;
			float fTemp4 = std::tan(3.1415927f * std::min<float>(0.45f, fConst3 * fTemp3));
			float fTemp5 = std::tan(3.1415927f * std::min<float>(0.45f, fConst4 * fTemp3));
			float fTemp6 = std::tan(3.1415927f * std::min<float>(0.45f, fConst5 * fTemp3));
			float fTemp7 = std::tan(3.1415927f * std::min<float>(0.45f, fConst6 * fTemp3));
			float fTemp8 = fTemp7 + 1.0f;
			float fTemp9 = 1.0f - fTemp7;
			fRec6[0] = fRec6[1] * fTemp9 / fTemp8 - 0.5f * (fTemp0 * fTemp9 / fTemp8 - fVec0[1]);
			fRec5[0] = fRec6[1] + (1.0f - fTemp6) * (fRec5[1] - fRec6[0]) / (fTemp6 + 1.0f);
			fRec4[0] = fRec5[1] + (1.0f - fTemp5) * (fRec4[1] - fRec5[0]) / (fTemp5 + 1.0f);
			fRec0[0] = fRec4[1] + (1.0f - fTemp4) * (fRec0[1] - fRec4[0]) / (fTemp4 + 1.0f);
			float fTemp10 = tanhf(0.75f * (fRec0[0] + fSlow0 * fTemp0) + 0.1f) - fConst0;
			output0[i0] = FAUSTFLOAT(fTemp10);
			output1[i0] = FAUSTFLOAT(fTemp10);
			fVec0[1] = fVec0[0];
			iVec2[1] = iVec2[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			fRec6[1] = fRec6[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFm_vibe()    { return new Fm_vibe(); }

class Fm_ph45SIG0 {
  private:
	int iVec1[2];
	int iRec3[2];
  public:
	int getNumInputsFm_ph45SIG0() {
		return 0;
	}
	int getNumOutputsFm_ph45SIG0() {
		return 1;
	}
	void instanceInitFm_ph45SIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec1[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec3[l3] = 0;
		}
	}
	void fillFm_ph45SIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec3[0] = (iVec1[1] + iRec3[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec3[0]));
			iVec1[1] = iVec1[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Fm_ph45SIG0* newFm_ph45SIG0() { return (Fm_ph45SIG0*)new Fm_ph45SIG0(); }
static void deleteFm_ph45SIG0(Fm_ph45SIG0* dsp) { delete dsp; }
static float ftbl0Fm_ph45SIG0[65536];
class Fm_ph45 : public dsp {
 private:
	float fRec2[2];
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	int iRec4[2];
	int iRec5[2];
	FAUSTFLOAT fHslider1;
	float fRec1[2];
	float fRec0[2];
 public:
	Fm_ph45() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_ph45SIG0* sig0 = newFm_ph45SIG0();
		sig0->instanceInitFm_ph45SIG0(sample_rate);
		sig0->fillFm_ph45SIG0(65536, ftbl0Fm_ph45SIG0);
		deleteFm_ph45SIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = 1.0f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec2[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec0[l1] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec4[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec5[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec0[l7] = 0.0f;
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
	virtual Fm_ph45* clone() {
		return new Fm_ph45();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00795f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow5 = 0.375f * float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			fRec2[0] = fTemp0;
			iVec0[0] = 1;
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow3 + iRec5[1];
			iRec4[0] = ((iTemp1) ? 0 : (iSlow4 + iRec4[1] + (iTemp2 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = 0.96f - fSlow5 * (ftbl0Fm_ph45SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec4[0] >> 6)), 65535))] + 1.0f);
			fRec1[0] = fRec2[1] + fTemp3 * (fRec1[1] - fRec2[0]);
			fRec0[0] = fRec1[1] + fTemp3 * (fRec0[1] - fRec1[0]);
			float fTemp4 = 0.6f * (fRec0[0] + fTemp0);
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			fRec2[1] = fRec2[0];
			iVec0[1] = iVec0[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFm_ph45()    { return new Fm_ph45(); }

class Fm_ph90SIG0 {
  private:
	int iVec1[2];
	int iRec5[2];
  public:
	int getNumInputsFm_ph90SIG0() {
		return 0;
	}
	int getNumOutputsFm_ph90SIG0() {
		return 1;
	}
	void instanceInitFm_ph90SIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec1[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec5[l3] = 0;
		}
	}
	void fillFm_ph90SIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec5[0] = (iVec1[1] + iRec5[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec1[1] = iVec1[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fm_ph90SIG0* newFm_ph90SIG0() { return (Fm_ph90SIG0*)new Fm_ph90SIG0(); }
static void deleteFm_ph90SIG0(Fm_ph90SIG0* dsp) { delete dsp; }
static float ftbl0Fm_ph90SIG0[65536];
class Fm_ph90 : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	float fRec4[2];
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider2;
	float fRec3[2];
	float fRec2[2];
	float fRec1[2];
	float fRec0[2];
 public:
	Fm_ph90() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_ph90SIG0* sig0 = newFm_ph90SIG0();
		sig0->instanceInitFm_ph90SIG0(sample_rate);
		sig0->fillFm_ph90SIG0(65536, ftbl0Fm_ph90SIG0);
		deleteFm_ph90SIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = 1.0f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(0.9f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec4[l1] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec6[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec7[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec1[l8] = 0.0f;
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
	virtual Fm_ph90* clone() {
		return new Fm_ph90();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.00995f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider2, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Edge", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0009f));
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
		float fSlow6 = 0.375f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			iVec0[0] = 1;
			fRec4[0] = fTemp0 + fSlow0 * fRec4[1];
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow4 + iRec7[1];
			iRec6[0] = ((iTemp1) ? 0 : (iSlow5 + iRec6[1] + (iTemp2 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = 0.96f - fSlow6 * (ftbl0Fm_ph90SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))] + 1.0f);
			fRec3[0] = fRec4[1] + fTemp3 * (fRec3[1] - fRec4[0]);
			fRec2[0] = fRec3[1] + fTemp3 * (fRec2[1] - fRec3[0]);
			fRec1[0] = fRec2[1] + fTemp3 * (fRec1[1] - fRec2[0]);
			fRec0[0] = fRec1[1] + fTemp3 * (fRec0[1] - fRec1[0]);
			float fTemp4 = 0.6f * (fRec0[0] + fTemp0);
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			iVec0[1] = iVec0[0];
			fRec4[1] = fRec4[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fRec3[1] = fRec3[0];
			fRec2[1] = fRec2[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFm_ph90()    { return new Fm_ph90(); }

class Fm_ph6SIG0 {
  private:
	int iVec1[2];
	int iRec7[2];
  public:
	int getNumInputsFm_ph6SIG0() {
		return 0;
	}
	int getNumOutputsFm_ph6SIG0() {
		return 1;
	}
	void instanceInitFm_ph6SIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec1[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec7[l3] = 0;
		}
	}
	void fillFm_ph6SIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec7[0] = (iVec1[1] + iRec7[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec7[0]));
			iVec1[1] = iVec1[0];
			iRec7[1] = iRec7[0];
		}
	}
};
static Fm_ph6SIG0* newFm_ph6SIG0() { return (Fm_ph6SIG0*)new Fm_ph6SIG0(); }
static void deleteFm_ph6SIG0(Fm_ph6SIG0* dsp) { delete dsp; }
static float ftbl0Fm_ph6SIG0[65536];
class Fm_ph6 : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	float fRec6[2];
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider2;
	float fRec5[2];
	float fRec4[2];
	float fRec3[2];
	float fRec2[2];
	float fRec1[2];
	float fRec0[2];
 public:
	Fm_ph6() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_ph6SIG0* sig0 = newFm_ph6SIG0();
		sig0->instanceInitFm_ph6SIG0(sample_rate);
		sig0->fillFm_ph6SIG0(65536, ftbl0Fm_ph6SIG0);
		deleteFm_ph6SIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = 1.0f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(0.3f);
		fHslider2 = FAUSTFLOAT(0.9f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec6[l1] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec8[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec9[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec2[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec1[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec0[l11] = 0.0f;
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
	virtual Fm_ph6* clone() {
		return new Fm_ph6();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider1, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.02f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00798f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider2, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Feedback", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.92f), FAUSTFLOAT(0.00092f));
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
		float fSlow6 = 0.375f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			iVec0[0] = 1;
			fRec6[0] = fTemp0 + fSlow0 * fRec6[1];
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow4 + iRec9[1];
			iRec8[0] = ((iTemp1) ? 0 : (iSlow5 + iRec8[1] + (iTemp2 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = 0.96f - fSlow6 * (ftbl0Fm_ph6SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec8[0] >> 6)), 65535))] + 1.0f);
			fRec5[0] = fRec6[1] + fTemp3 * (fRec5[1] - fRec6[0]);
			fRec4[0] = fRec5[1] + fTemp3 * (fRec4[1] - fRec5[0]);
			fRec3[0] = fRec4[1] + fTemp3 * (fRec3[1] - fRec4[0]);
			fRec2[0] = fRec3[1] + fTemp3 * (fRec2[1] - fRec3[0]);
			fRec1[0] = fRec2[1] + fTemp3 * (fRec1[1] - fRec2[0]);
			fRec0[0] = fRec1[1] + fTemp3 * (fRec0[1] - fRec1[0]);
			float fTemp4 = 0.6f * (fRec0[0] + fTemp0);
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			iVec0[1] = iVec0[0];
			fRec6[1] = fRec6[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fRec2[1] = fRec2[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFm_ph6()    { return new Fm_ph6(); }

class Fm_ph12SIG0 {
  private:
	int iVec1[2];
	int iRec13[2];
  public:
	int getNumInputsFm_ph12SIG0() {
		return 0;
	}
	int getNumOutputsFm_ph12SIG0() {
		return 1;
	}
	void instanceInitFm_ph12SIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec1[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec13[l3] = 0;
		}
	}
	void fillFm_ph12SIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec13[0] = (iVec1[1] + iRec13[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec13[0]));
			iVec1[1] = iVec1[0];
			iRec13[1] = iRec13[0];
		}
	}
};
static Fm_ph12SIG0* newFm_ph12SIG0() { return (Fm_ph12SIG0*)new Fm_ph12SIG0(); }
static void deleteFm_ph12SIG0(Fm_ph12SIG0* dsp) { delete dsp; }
class Fm_ph12SIG1 {
  private:
	int iVec2[2];
	int iRec29[2];
  public:
	int getNumInputsFm_ph12SIG1() {
		return 0;
	}
	int getNumOutputsFm_ph12SIG1() {
		return 1;
	}
	void instanceInitFm_ph12SIG1(int sample_rate) {
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iVec2[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec29[l20] = 0;
		}
	}
	void fillFm_ph12SIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec2[0] = 1;
			iRec29[0] = (iVec2[1] + iRec29[1]) % 65536;
			table[i2] = std::cos(9.58738e-05f * float(iRec29[0]));
			iVec2[1] = iVec2[0];
			iRec29[1] = iRec29[0];
		}
	}
};
static Fm_ph12SIG1* newFm_ph12SIG1() { return (Fm_ph12SIG1*)new Fm_ph12SIG1(); }
static void deleteFm_ph12SIG1(Fm_ph12SIG1* dsp) { delete dsp; }
static float ftbl0Fm_ph12SIG0[65536];
static float ftbl1Fm_ph12SIG1[65536];
class Fm_ph12 : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	float fRec12[2];
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	int iRec14[2];
	int iRec15[2];
	FAUSTFLOAT fHslider2;
	float fRec11[2];
	float fRec10[2];
	float fRec9[2];
	float fRec8[2];
	float fRec7[2];
	float fRec6[2];
	float fRec5[2];
	float fRec4[2];
	float fRec3[2];
	float fRec2[2];
	float fRec1[2];
	float fRec0[2];
	float fRec28[2];
	FAUSTFLOAT fHslider3;
	float fRec27[2];
	float fRec26[2];
	float fRec25[2];
	float fRec24[2];
	float fRec23[2];
	float fRec22[2];
	float fRec21[2];
	float fRec20[2];
	float fRec19[2];
	float fRec18[2];
	float fRec17[2];
	float fRec16[2];
 public:
	Fm_ph12() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_ph12SIG0* sig0 = newFm_ph12SIG0();
		sig0->instanceInitFm_ph12SIG0(sample_rate);
		sig0->fillFm_ph12SIG0(65536, ftbl0Fm_ph12SIG0);
		Fm_ph12SIG1* sig1 = newFm_ph12SIG1();
		sig1->instanceInitFm_ph12SIG1(sample_rate);
		sig1->fillFm_ph12SIG1(65536, ftbl1Fm_ph12SIG1);
		deleteFm_ph12SIG0(sig0);
		deleteFm_ph12SIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = 1.0f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.15f);
		fHslider2 = FAUSTFLOAT(0.9f);
		fHslider3 = FAUSTFLOAT(1.5f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec12[l1] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec14[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec15[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec11[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec10[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec9[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec8[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec7[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec6[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec5[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec4[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec3[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec2[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec1[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec0[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec28[l18] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec27[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec26[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec25[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec24[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec23[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec22[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec21[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec20[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec19[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec18[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec17[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec16[l32] = 0.0f;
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
	virtual Fm_ph12* clone() {
		return new Fm_ph12();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider1, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00499f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider2, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Feedback", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0009f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Spread", &fHslider3, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.14f), FAUSTFLOAT(0.00314f));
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
		float fSlow6 = 0.375f * float(fHslider2);
		float fSlow7 = float(fHslider3);
		float fSlow8 = std::sin(fSlow7);
		float fSlow9 = std::cos(fSlow7);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = float(input0[i0]);
			fRec12[0] = fTemp0 + fSlow0 * fRec12[1];
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow4 + iRec15[1];
			iRec14[0] = ((iTemp1) ? 0 : (iSlow5 + iRec14[1] + (iTemp2 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			int iTemp3 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec14[0] >> 6)), 65535));
			float fTemp4 = ftbl0Fm_ph12SIG0[iTemp3];
			float fTemp5 = 0.96f - fSlow6 * (fTemp4 + 1.0f);
			fRec11[0] = fRec12[1] + fTemp5 * (fRec11[1] - fRec12[0]);
			fRec10[0] = fRec11[1] + fTemp5 * (fRec10[1] - fRec11[0]);
			fRec9[0] = fRec10[1] + fTemp5 * (fRec9[1] - fRec10[0]);
			fRec8[0] = fRec9[1] + fTemp5 * (fRec8[1] - fRec9[0]);
			fRec7[0] = fRec8[1] + fTemp5 * (fRec7[1] - fRec8[0]);
			fRec6[0] = fRec7[1] + fTemp5 * (fRec6[1] - fRec7[0]);
			fRec5[0] = fRec6[1] + fTemp5 * (fRec5[1] - fRec6[0]);
			fRec4[0] = fRec5[1] + fTemp5 * (fRec4[1] - fRec5[0]);
			fRec3[0] = fRec4[1] + fTemp5 * (fRec3[1] - fRec4[0]);
			fRec2[0] = fRec3[1] + fTemp5 * (fRec2[1] - fRec3[0]);
			fRec1[0] = fRec2[1] + fTemp5 * (fRec1[1] - fRec2[0]);
			fRec0[0] = fRec1[1] + fTemp5 * (fRec0[1] - fRec1[0]);
			output0[i0] = FAUSTFLOAT(0.6f * (fTemp0 + fRec0[0]));
			float fTemp6 = float(input1[i0]);
			fRec28[0] = fTemp6 + fSlow0 * fRec28[1];
			float fTemp7 = 0.96f - fSlow6 * (fSlow9 * fTemp4 + fSlow8 * ftbl1Fm_ph12SIG1[iTemp3] + 1.0f);
			fRec27[0] = fRec28[1] + fTemp7 * (fRec27[1] - fRec28[0]);
			fRec26[0] = fRec27[1] + fTemp7 * (fRec26[1] - fRec27[0]);
			fRec25[0] = fRec26[1] + fTemp7 * (fRec25[1] - fRec26[0]);
			fRec24[0] = fRec25[1] + fTemp7 * (fRec24[1] - fRec25[0]);
			fRec23[0] = fRec24[1] + fTemp7 * (fRec23[1] - fRec24[0]);
			fRec22[0] = fRec23[1] + fTemp7 * (fRec22[1] - fRec23[0]);
			fRec21[0] = fRec22[1] + fTemp7 * (fRec21[1] - fRec22[0]);
			fRec20[0] = fRec21[1] + fTemp7 * (fRec20[1] - fRec21[0]);
			fRec19[0] = fRec20[1] + fTemp7 * (fRec19[1] - fRec20[0]);
			fRec18[0] = fRec19[1] + fTemp7 * (fRec18[1] - fRec19[0]);
			fRec17[0] = fRec18[1] + fTemp7 * (fRec17[1] - fRec18[0]);
			fRec16[0] = fRec17[1] + fTemp7 * (fRec16[1] - fRec17[0]);
			output1[i0] = FAUSTFLOAT(0.6f * (fTemp6 + fRec16[0]));
			iVec0[1] = iVec0[0];
			fRec12[1] = fRec12[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			fRec11[1] = fRec11[0];
			fRec10[1] = fRec10[0];
			fRec9[1] = fRec9[0];
			fRec8[1] = fRec8[0];
			fRec7[1] = fRec7[0];
			fRec6[1] = fRec6[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fRec2[1] = fRec2[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
			fRec28[1] = fRec28[0];
			fRec27[1] = fRec27[0];
			fRec26[1] = fRec26[0];
			fRec25[1] = fRec25[0];
			fRec24[1] = fRec24[0];
			fRec23[1] = fRec23[0];
			fRec22[1] = fRec22[0];
			fRec21[1] = fRec21[0];
			fRec20[1] = fRec20[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			fRec17[1] = fRec17[0];
			fRec16[1] = fRec16[0];
		}
	}
};
dsp* makeFm_ph12()    { return new Fm_ph12(); }

class Fm_stepph : public dsp {
 private:
	float fVec0[2];
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec8[2];
	float fRec9[2];
	int iRec10[2];
	float fRec7[2];
	float fRec6[2];
	FAUSTFLOAT fHslider1;
	float fRec5[2];
	float fRec4[2];
	float fRec3[2];
	float fRec2[2];
	float fRec1[2];
	float fRec0[2];
 public:
	Fm_stepph() {}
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
		fConst0 = 6.2831855f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(6.0f);
		fHslider1 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec8[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec9[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec10[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec6[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec3[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec2[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec1[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec0[l12] = 0.0f;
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
	virtual Fm_stepph* clone() {
		return new Fm_stepph();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Steps", &fHslider0, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0195f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst0 * float(fHslider0);
		float fSlow1 = std::cos(fSlow0);
		float fSlow2 = std::sin(fSlow0);
		float fSlow3 = 0.45f * float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			fVec0[0] = fTemp0;
			iVec1[0] = 1;
			fRec8[0] = fSlow2 * fRec9[1] + fSlow1 * fRec8[1];
			fRec9[0] = float(1 - iVec1[1]) + fSlow1 * fRec9[1] - fSlow2 * fRec8[1];
			iRec10[0] = 1103515245 * iRec10[1] + 12345;
			fRec7[0] = (((fRec8[1] <= 0.0f) & (fRec8[0] > 0.0f)) ? 4.656613e-10f * float(iRec10[0]) : fRec7[1]);
			fRec6[0] = 0.995f * (fRec6[1] + std::min<float>(3.4028235e+38f, fRec7[1] - fRec7[0]));
			float fTemp1 = 0.95f - fSlow3 * (fRec7[0] + fRec6[0] + 1.0f);
			fRec5[0] = fTemp1 * fRec5[1] - 0.5f * (fTemp0 * fTemp1 - fVec0[1]);
			fRec4[0] = fRec5[1] + fTemp1 * (fRec4[1] - fRec5[0]);
			fRec3[0] = fRec4[1] + fTemp1 * (fRec3[1] - fRec4[0]);
			fRec2[0] = fRec3[1] + fTemp1 * (fRec2[1] - fRec3[0]);
			fRec1[0] = fRec2[1] + fTemp1 * (fRec1[1] - fRec2[0]);
			fRec0[0] = fRec1[1] + fTemp1 * (fRec0[1] - fRec1[0]);
			float fTemp2 = 0.7f * (fRec0[0] + 0.5f * fTemp0);
			output0[i0] = FAUSTFLOAT(fTemp2);
			output1[i0] = FAUSTFLOAT(fTemp2);
			fVec0[1] = fVec0[0];
			iVec1[1] = iVec1[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			iRec10[1] = iRec10[0];
			fRec7[1] = fRec7[0];
			fRec6[1] = fRec6[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fRec2[1] = fRec2[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFm_stepph()    { return new Fm_stepph(); }

class Fm_fl_jet : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec0[2];
	int iRec1[2];
	FAUSTFLOAT fHslider1;
	float fConst3;
	int IOTA0;
	int iConst4;
	float fConst5;
	FAUSTFLOAT fHslider2;
	float fRec2[2048];
	float fRec3[2048];
 public:
	Fm_fl_jet() {}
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
		fConst3 = fConst2 + -2.0f;
		iConst4 = int(fConst2) + 1;
		fConst5 = float(iConst4);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.12f);
		fHslider1 = FAUSTFLOAT(0.7f);
		fHslider2 = FAUSTFLOAT(0.7f);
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
		for (int l3 = 0; l3 < 2048; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2048; l4 = l4 + 1) {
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
	virtual Fm_fl_jet* clone() {
		return new Fm_fl_jet();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.02f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00498f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Feedback", &fHslider2, FAUSTFLOAT(0.7f), FAUSTFLOAT(-0.95f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.0019f));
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
		float fSlow5 = 0.006f * float(fHslider1);
		float fSlow6 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow4 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = fSlow5 * (1.0f - std::fabs(1.1920929e-07f * float(iRec0[0] >> 6) + -1.0f));
			float fTemp3 = std::max<float>(0.0f, std::min<float>(fConst0 * (fTemp2 + 0.0003f), fConst3));
			float fTemp4 = std::floor(fTemp3);
			float fTemp5 = fTemp4 + (1.0f - fTemp3);
			float fTemp6 = std::max<float>(0.0f, std::min<float>(fConst0 * (fTemp2 + 0.0004f), fConst3));
			int iTemp7 = int(std::min<float>(fConst5, fTemp6));
			int iTemp8 = std::min<int>(iConst4, std::max<int>(0, iTemp7 + 1)) + 1;
			float fTemp9 = std::floor(fTemp6);
			float fTemp10 = fTemp6 - fTemp9;
			float fTemp11 = fTemp9 + (1.0f - fTemp6);
			int iTemp12 = std::min<int>(iConst4, std::max<int>(0, iTemp7)) + 1;
			fRec2[IOTA0 & 2047] = float(input0[i0]) + fSlow6 * (fRec2[(IOTA0 - iTemp12) & 2047] * fTemp11 + fTemp10 * fRec2[(IOTA0 - iTemp8) & 2047]);
			int iTemp13 = int(std::min<float>(fConst5, fTemp3));
			int iTemp14 = std::min<int>(iConst4, std::max<int>(0, iTemp13));
			int iTemp15 = std::min<int>(iConst4, std::max<int>(0, iTemp13 + 1));
			float fTemp16 = fTemp3 - fTemp4;
			output0[i0] = FAUSTFLOAT(0.45f * (fTemp16 * fRec2[(IOTA0 - iTemp15) & 2047] + fRec2[IOTA0 & 2047] + fRec2[(IOTA0 - iTemp14) & 2047] * fTemp5));
			fRec3[IOTA0 & 2047] = float(input1[i0]) + fSlow6 * (fTemp11 * fRec3[(IOTA0 - iTemp12) & 2047] + fTemp10 * fRec3[(IOTA0 - iTemp8) & 2047]);
			output1[i0] = FAUSTFLOAT(0.45f * (fTemp16 * fRec3[(IOTA0 - iTemp15) & 2047] + fRec3[IOTA0 & 2047] + fTemp5 * fRec3[(IOTA0 - iTemp14) & 2047]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFm_fl_jet()    { return new Fm_fl_jet(); }

class Fm_fl_zeroSIG0 {
  private:
	int iVec2[2];
	int iRec0[2];
  public:
	int getNumInputsFm_fl_zeroSIG0() {
		return 0;
	}
	int getNumOutputsFm_fl_zeroSIG0() {
		return 1;
	}
	void instanceInitFm_fl_zeroSIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec0[l3] = 0;
		}
	}
	void fillFm_fl_zeroSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec0[0] = (iVec2[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec2[1] = iVec2[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fm_fl_zeroSIG0* newFm_fl_zeroSIG0() { return (Fm_fl_zeroSIG0*)new Fm_fl_zeroSIG0(); }
static void deleteFm_fl_zeroSIG0(Fm_fl_zeroSIG0* dsp) { delete dsp; }
static float ftbl0Fm_fl_zeroSIG0[65536];
class Fm_fl_zero : public dsp {
 private:
	int IOTA0;
	float fVec0[2048];
	int iVec1[2];
	int fSampleRate;
	float fConst0;
	int iConst2;
	float fConst3;
	FAUSTFLOAT fHslider0;
	float fConst4;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	FAUSTFLOAT fEntry0;
	int iConst8;
	float fConst10;
	int iConst11;
	float fConst12;
	float fVec3[2048];
 public:
	Fm_fl_zero() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_fl_zeroSIG0* sig0 = newFm_fl_zeroSIG0();
		sig0->instanceInitFm_fl_zeroSIG0(sample_rate);
		sig0->fillFm_fl_zeroSIG0(65536, ftbl0Fm_fl_zeroSIG0);
		deleteFm_fl_zeroSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = 0.5f * fConst0;
		iConst2 = int(fConst1) + 1;
		fConst3 = float(iConst2);
		fConst4 = 1.0f / fConst0;
		fConst5 = fConst1 + -2.0f;
		float fConst6 = std::max<float>(0.0f, std::min<float>(0.004f * fConst0, fConst5));
		int iConst7 = int(std::min<float>(fConst3, fConst6));
		iConst8 = std::min<int>(iConst2, std::max<int>(0, iConst7 + 1));
		float fConst9 = std::floor(fConst6);
		fConst10 = fConst6 - fConst9;
		iConst11 = std::min<int>(iConst2, std::max<int>(0, iConst7));
		fConst12 = fConst9 + (1.0f - fConst6);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.15f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fEntry0 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2048; l0 = l0 + 1) {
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
		for (int l6 = 0; l6 < 2048; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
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
	virtual Fm_fl_zero* clone() {
		return new Fm_fl_zero();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.02f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00398f));
		ui_interface->declare(&fEntry0, "3", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Hollow':0;'Solid':1}");
		ui_interface->addNumEntry("Phase", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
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
		float fSlow5 = 0.0039f * float(fHslider1);
		float fSlow6 = 2.0f * float(fEntry0) + -1.0f;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[IOTA0 & 2047] = fTemp0;
			iVec1[0] = 1;
			int iTemp1 = 1 - iVec1[1];
			int iTemp2 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp1) ? 0 : (iSlow4 + iRec1[1] + (iTemp2 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * ftbl0Fm_fl_zeroSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))] + 0.004f), fConst5));
			int iTemp4 = int(std::min<float>(fConst3, fTemp3));
			int iTemp5 = std::min<int>(iConst2, std::max<int>(0, iTemp4 + 1));
			float fTemp6 = std::floor(fTemp3);
			float fTemp7 = fTemp3 - fTemp6;
			float fTemp8 = fTemp6 + (1.0f - fTemp3);
			int iTemp9 = std::min<int>(iConst2, std::max<int>(0, iTemp4));
			output0[i0] = FAUSTFLOAT(0.6f * (fConst12 * fVec0[(IOTA0 - iConst11) & 2047] + fConst10 * fVec0[(IOTA0 - iConst8) & 2047] + fSlow6 * (fVec0[(IOTA0 - iTemp9) & 2047] * fTemp8 + fTemp7 * fVec0[(IOTA0 - iTemp5) & 2047])));
			float fTemp10 = float(input1[i0]);
			fVec3[IOTA0 & 2047] = fTemp10;
			output1[i0] = FAUSTFLOAT(0.6f * (fConst12 * fVec3[(IOTA0 - iConst11) & 2047] + fConst10 * fVec3[(IOTA0 - iConst8) & 2047] + fSlow6 * (fTemp8 * fVec3[(IOTA0 - iTemp9) & 2047] + fTemp7 * fVec3[(IOTA0 - iTemp5) & 2047])));
			IOTA0 = IOTA0 + 1;
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
		}
	}
};
dsp* makeFm_fl_zero()    { return new Fm_fl_zero(); }

class Fm_fl_manual : public dsp {
 private:
	int IOTA0;
	int fSampleRate;
	float fConst0;
	int iConst2;
	float fConst3;
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	float fConst4;
	float fRec1[2];
	float fConst5;
	FAUSTFLOAT fHslider1;
	float fRec0[131072];
	float fRec2[131072];
 public:
	Fm_fl_manual() {}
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
		float fConst1 = 0.5f * fConst0;
		iConst2 = int(fConst1) + 1;
		fConst3 = float(iConst2);
		fConst4 = 1.0f - 44.1f / fConst0;
		fConst5 = fConst1 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.0025f);
		fHslider1 = FAUSTFLOAT(0.75f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 131072; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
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
	virtual Fm_fl_manual* clone() {
		return new Fm_fl_manual();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Position", &fHslider0, FAUSTFLOAT(0.0025f), FAUSTFLOAT(0.0002f), FAUSTFLOAT(0.012f), FAUSTFLOAT(1.18e-05f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Feedback", &fHslider1, FAUSTFLOAT(0.75f), FAUSTFLOAT(-0.95f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.0019f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			fRec1[0] = fConst4 * (std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0) + fRec1[1]);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow0 + fRec1[0]), fConst5));
			int iTemp1 = int(std::min<float>(fConst3, fTemp0));
			int iTemp2 = std::min<int>(iConst2, std::max<int>(0, iTemp1 + 1));
			int iTemp3 = iTemp2 + 1;
			float fTemp4 = std::floor(fTemp0);
			float fTemp5 = fTemp0 - fTemp4;
			float fTemp6 = fTemp4 + (1.0f - fTemp0);
			int iTemp7 = std::min<int>(iConst2, std::max<int>(0, iTemp1));
			int iTemp8 = iTemp7 + 1;
			fRec0[IOTA0 & 131071] = float(input0[i0]) + fSlow1 * (fRec0[(IOTA0 - iTemp8) & 131071] * fTemp6 + fTemp5 * fRec0[(IOTA0 - iTemp3) & 131071]);
			output0[i0] = FAUSTFLOAT(0.45f * (fTemp5 * fRec0[(IOTA0 - iTemp2) & 131071] + fRec0[IOTA0 & 131071] + fTemp6 * fRec0[(IOTA0 - iTemp7) & 131071]));
			fRec2[IOTA0 & 131071] = float(input1[i0]) + fSlow1 * (fTemp6 * fRec2[(IOTA0 - iTemp8) & 131071] + fTemp5 * fRec2[(IOTA0 - iTemp3) & 131071]);
			output1[i0] = FAUSTFLOAT(0.45f * (fTemp5 * fRec2[(IOTA0 - iTemp2) & 131071] + fRec2[IOTA0 & 131071] + fTemp6 * fRec2[(IOTA0 - iTemp7) & 131071]));
			IOTA0 = IOTA0 + 1;
			fVec0[1] = fVec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFm_fl_manual()    { return new Fm_fl_manual(); }

/* link with : "" */
class Fm_trembiasSIG0 {
  private:
	int iVec0[2];
	int iRec1[2];
  public:
	int getNumInputsFm_trembiasSIG0() {
		return 0;
	}
	int getNumOutputsFm_trembiasSIG0() {
		return 1;
	}
	void instanceInitFm_trembiasSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec1[l1] = 0;
		}
	}
	void fillFm_trembiasSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec1[0] = (iVec0[1] + iRec1[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec1[0]));
			iVec0[1] = iVec0[0];
			iRec1[1] = iRec1[0];
		}
	}
};
static Fm_trembiasSIG0* newFm_trembiasSIG0() { return (Fm_trembiasSIG0*)new Fm_trembiasSIG0(); }
static void deleteFm_trembiasSIG0(Fm_trembiasSIG0* dsp) { delete dsp; }
static float ftbl0Fm_trembiasSIG0[65536];
class Fm_trembias : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec2[2];
	int iRec3[2];
	FAUSTFLOAT fHslider1;
	float fVec2[2];
	float fConst2;
	float fRec0[2];
	float fVec3[2];
	float fRec4[2];
 public:
	Fm_trembias() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_trembiasSIG0* sig0 = newFm_trembiasSIG0();
		sig0->instanceInitFm_trembiasSIG0(sample_rate);
		sig0->fillFm_trembiasSIG0(65536, ftbl0Fm_trembiasSIG0);
		deleteFm_trembiasSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5.0f);
		fHslider1 = FAUSTFLOAT(0.7f);
	}
	virtual void instanceClear() {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec1[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec2[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec3[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec4[l8] = 0.0f;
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
	virtual Fm_trembias* clone() {
		return new Fm_trembias();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0115f));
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
		float fSlow6 = 0.15f * fSlow5;
		float fSlow7 = 0.5f * fSlow5;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec3[1];
			iRec2[0] = ((iTemp0) ? 0 : (iSlow4 + iRec2[1] + (iTemp1 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = ftbl0Fm_trembiasSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec2[0] >> 6)), 65535))] + 1.0f;
			float fTemp3 = fSlow6 * fTemp2;
			float fTemp4 = tanhf(fTemp3);
			float fTemp5 = 1.0f - fSlow7 * fTemp2;
			float fTemp6 = tanhf(2.0f * float(input0[i0]) * fTemp5 + fTemp3);
			fVec2[0] = fTemp6 - fTemp4;
			fRec0[0] = fConst2 * fRec0[1] + fTemp6 - (fTemp4 + fVec2[1]);
			output0[i0] = FAUSTFLOAT(0.7f * fRec0[0]);
			float fTemp7 = tanhf(fTemp3 + 2.0f * float(input1[i0]) * fTemp5);
			fVec3[0] = fTemp7 - fTemp4;
			fRec4[0] = fConst2 * fRec4[1] + fTemp7 - (fTemp4 + fVec3[1]);
			output1[i0] = FAUSTFLOAT(0.7f * fRec4[0]);
			iVec1[1] = iVec1[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			fVec2[1] = fVec2[0];
			fRec0[1] = fRec0[0];
			fVec3[1] = fVec3[0];
			fRec4[1] = fRec4[0];
		}
	}
};
dsp* makeFm_trembias()    { return new Fm_trembias(); }

class Fm_brownstudySIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFm_brownstudySIG0() {
		return 0;
	}
	int getNumOutputsFm_brownstudySIG0() {
		return 1;
	}
	void instanceInitFm_brownstudySIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFm_brownstudySIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fm_brownstudySIG0* newFm_brownstudySIG0() { return (Fm_brownstudySIG0*)new Fm_brownstudySIG0(); }
static void deleteFm_brownstudySIG0(Fm_brownstudySIG0* dsp) { delete dsp; }
static float ftbl0Fm_brownstudySIG0[65536];
class Fm_brownstudy : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst2;
	float fRec3[2];
	float fRec5[2];
	float fRec7[2];
	float fRec9[2];
 public:
	Fm_brownstudy() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_brownstudySIG0* sig0 = newFm_brownstudySIG0();
		sig0->instanceInitFm_brownstudySIG0(sample_rate);
		sig0->fillFm_brownstudySIG0(65536, ftbl0Fm_brownstudySIG0);
		deleteFm_brownstudySIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(4.0f);
		fHslider1 = FAUSTFLOAT(0.9f);
		fHslider2 = FAUSTFLOAT(7e+02f);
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
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec7[l7] = 0.0f;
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
	virtual Fm_brownstudy* clone() {
		return new Fm_brownstudy();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Split", &fHslider2, FAUSTFLOAT(7e+02f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(2.5e+03f), FAUSTFLOAT(2.3f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0117f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider2), 1.5676547f)));
		float fSlow7 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 + 1.0f));
		float fSlow8 = fSlow6 * fSlow7;
		float fSlow9 = 2.0f * fSlow8;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = ftbl0Fm_brownstudySIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))];
			float fTemp3 = 1.0f - fSlow5 * (1.0f - fTemp2);
			float fTemp4 = float(input0[i0]);
			float fTemp5 = fTemp4 - fRec3[1];
			fRec3[0] = fRec3[1] + fSlow9 * fTemp5;
			float fRec4 = fSlow7 * fTemp5;
			float fTemp6 = 1.0f - fSlow5 * (fTemp2 + 1.0f);
			float fTemp7 = fTemp4 - fRec5[1];
			fRec5[0] = fRec5[1] + fSlow9 * fTemp7;
			float fRec6 = fRec5[1] + fSlow8 * fTemp7;
			output0[i0] = FAUSTFLOAT(1.3f * (fRec6 * fTemp6 + fRec4 * fTemp3));
			float fTemp8 = float(input1[i0]);
			float fTemp9 = fTemp8 - fRec7[1];
			fRec7[0] = fRec7[1] + fSlow9 * fTemp9;
			float fRec8 = fSlow7 * fTemp9;
			float fTemp10 = fTemp8 - fRec9[1];
			fRec9[0] = fRec9[1] + fSlow9 * fTemp10;
			float fRec10 = fRec9[1] + fSlow8 * fTemp10;
			output1[i0] = FAUSTFLOAT(1.3f * (fRec10 * fTemp6 + fRec8 * fTemp3));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fRec3[1] = fRec3[0];
			fRec5[1] = fRec5[0];
			fRec7[1] = fRec7[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFm_brownstudy()    { return new Fm_brownstudy(); }

class Fm_tremopto : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
 public:
	Fm_tremopto() {}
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
		fConst2 = std::exp(-(1e+02f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5.0f);
		fHslider1 = FAUSTFLOAT(0.06f);
		fHslider2 = FAUSTFLOAT(0.8f);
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
			fRec0[l3] = 0.0f;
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
	virtual Fm_tremopto* clone() {
		return new Fm_tremopto();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0135f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Glow", &fHslider1, FAUSTFLOAT(0.06f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.4f), FAUSTFLOAT(0.00039f));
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
		int iSlow6 = std::fabs(fSlow5) < 1.1920929e-07f;
		float fSlow7 = ((iSlow6) ? 0.0f : std::exp(-(fConst1 / ((iSlow6) ? 1.0f : fSlow5))));
		float fSlow8 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float((5.9604645e-08f * float(iRec1[0] >> 6)) < 0.4f);
			float fTemp3 = ((fTemp2 > fRec0[1]) ? fConst2 : fSlow7);
			fRec0[0] = fTemp2 * (1.0f - fTemp3) + fRec0[1] * fTemp3;
			float fTemp4 = 1.0f - fSlow8 * fRec0[0];
			output0[i0] = FAUSTFLOAT(float(input0[i0]) * fTemp4);
			output1[i0] = FAUSTFLOAT(float(input1[i0]) * fTemp4);
			iVec0[1] = iVec0[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFm_tremopto()    { return new Fm_tremopto(); }
