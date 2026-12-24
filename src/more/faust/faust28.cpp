// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

class Fc_limit : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	float fRec1[2];
 public:
	Fc_limit() {}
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
		fConst2 = std::exp(-(3333.3333f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(8.0f);
		fHslider1 = FAUSTFLOAT(0.1f);
		fHslider2 = FAUSTFLOAT(0.6f);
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
	virtual Fc_limit* clone() {
		return new Fc_limit();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Input", &fHslider0, FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider1, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.00079f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Ceiling", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0009f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		int iSlow2 = std::fabs(fSlow1) < 1.1920929e-07f;
		float fSlow3 = ((iSlow2) ? 0.0f : std::exp(-(fConst1 / ((iSlow2) ? 1.0f : fSlow1))));
		float fSlow4 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = std::fabs(fSlow0 * fTemp0);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? fConst2 : fSlow3);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			output0[i0] = FAUSTFLOAT(std::min<float>(1.0f, std::max<float>(-1.0f, fSlow0 * fTemp0 * std::min<float>(1.0f, fSlow4 / std::max<float>(0.0001f, fRec0[0])))));
			float fTemp3 = float(input1[i0]);
			float fTemp4 = std::fabs(fSlow0 * fTemp3);
			float fTemp5 = ((fTemp4 > fRec1[1]) ? fConst2 : fSlow3);
			fRec1[0] = fTemp4 * (1.0f - fTemp5) + fRec1[1] * fTemp5;
			output1[i0] = FAUSTFLOAT(std::min<float>(1.0f, std::max<float>(-1.0f, fSlow0 * fTemp3 * std::min<float>(1.0f, fSlow4 / std::max<float>(0.0001f, fRec1[0])))));
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFc_limit()    { return new Fc_limit(); }

class Fo_down : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec3[2];
	float fRec4[2];
	float fConst2;
	float fConst3;
	float fRec2[2];
	int iVec0[2];
	int iRec8[2];
	float fConst5;
	float fConst6;
	float fRec6[2];
	FAUSTFLOAT fHslider1;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
 public:
	Fo_down() {}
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
		fConst2 = std::exp(-(16.666666f / fConst0));
		fConst3 = std::exp(-(5e+02f / fConst0));
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(2827.4333f / fConst0, 1.5676547f)));
		fConst5 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 + 1.0f));
		fConst6 = 2.0f * fConst5;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(4.5e+02f);
		fHslider1 = FAUSTFLOAT(7e+02f);
		fHslider2 = FAUSTFLOAT(0.8f);
		fHslider3 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec4[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iVec0[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec8[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec6[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec0[l6] = 0.0f;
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
	virtual Fo_down* clone() {
		return new Fo_down();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Dry", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Track", &fHslider0, FAUSTFLOAT(4.5e+02f), FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.35f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(7e+02f), FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(3.85f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Octave", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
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
		float fSlow5 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider1), 1.5676547f)));
		float fSlow6 = fSlow5 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow5 + 1.0f));
		float fSlow7 = 2.0f * fSlow6;
		float fSlow8 = float(fHslider2);
		float fSlow9 = 0.5f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = 0.5f * fTemp0;
			float fTemp2 = fTemp1 - (fSlow1 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow3 * fTemp2;
			float fTemp3 = fRec3[1] + fSlow2 * fTemp2;
			fRec4[0] = fRec4[1] + fSlow4 * fTemp3;
			float fRec5 = fRec4[1] + fSlow0 * fTemp3;
			float fTemp4 = std::fabs(fRec5);
			float fTemp5 = ((fTemp4 > fRec2[1]) ? fConst3 : fConst2);
			fRec2[0] = fTemp4 * (1.0f - fTemp5) + fRec2[1] * fTemp5;
			int iTemp6 = fRec5 > 0.0f;
			iVec0[0] = iTemp6;
			iRec8[0] = std::abs((iTemp6 > iVec0[1]) - iRec8[1]);
			float fTemp7 = float(2 * iRec8[0] + -1) - fRec6[1];
			fRec6[0] = fRec6[1] + fConst6 * fTemp7;
			float fRec7 = fRec6[1] + fConst5 * fTemp7;
			float fTemp8 = 1.8f * fRec7 * fRec2[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow7 * fTemp8;
			float fRec1 = fRec0[1] + fSlow6 * fTemp8;
			float fTemp9 = fSlow9 * fTemp0 + fSlow8 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp9);
			output1[i0] = FAUSTFLOAT(fTemp9);
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
			iVec0[1] = iVec0[0];
			iRec8[1] = iRec8[0];
			fRec6[1] = fRec6[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFo_down()    { return new Fo_down(); }

class Fo_twodown : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	float fConst2;
	int IOTA0;
	float fVec0[131072];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fRec3[2];
	FAUSTFLOAT fHslider2;
	float fConst4;
	float fConst5;
	float fRec1[2];
 public:
	Fo_twodown() {}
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
		fConst1 = float(int(0.06f * fConst0));
		fConst2 = 1.0f / float(int(0.03f * fConst0));
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(3769.9111f / fConst0, 1.5676547f)));
		fConst4 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = 2.0f * fConst4;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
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
	virtual Fo_twodown* clone() {
		return new Fo_twodown();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Dry", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("One down", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Two down", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = 0.5f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = std::fmod(fConst1 + fRec0[1] + 0.5f, fConst1);
			float fTemp0 = std::min<float>(fConst2 * fRec0[0], 1.0f);
			float fTemp1 = float(input0[i0]) + float(input1[i0]);
			fVec0[IOTA0 & 131071] = fTemp1;
			float fTemp2 = std::max<float>(0.0f, fConst1 + fRec0[0]);
			int iTemp3 = int(std::min<float>(65537.0f, fTemp2));
			float fTemp4 = std::floor(fTemp2);
			float fTemp5 = std::max<float>(0.0f, fRec0[0]);
			int iTemp6 = int(std::min<float>(65537.0f, fTemp5));
			float fTemp7 = std::floor(fTemp5);
			fRec3[0] = std::fmod(fConst1 + fRec3[1] + 0.75f, fConst1);
			float fTemp8 = std::min<float>(fConst2 * fRec3[0], 1.0f);
			float fTemp9 = std::max<float>(0.0f, fConst1 + fRec3[0]);
			int iTemp10 = int(std::min<float>(65537.0f, fTemp9));
			float fTemp11 = std::floor(fTemp9);
			float fTemp12 = std::max<float>(0.0f, fRec3[0]);
			int iTemp13 = int(std::min<float>(65537.0f, fTemp12));
			float fTemp14 = std::floor(fTemp12);
			float fTemp15 = fSlow2 * ((fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp13))) & 131071] * (fTemp14 + (1.0f - fTemp12)) + (fTemp12 - fTemp14) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp13 + 1))) & 131071]) * fTemp8 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp10))) & 131071] * (fTemp11 + (1.0f - fTemp9)) + (fTemp9 - fTemp11) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp10 + 1))) & 131071]) * (1.0f - fTemp8)) - fRec1[1];
			fRec1[0] = fRec1[1] + fConst5 * fTemp15;
			float fRec2 = fRec1[1] + fConst4 * fTemp15;
			float fTemp16 = fRec2 + 0.5f * (fSlow1 * fTemp1 + fSlow0 * ((fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6))) & 131071] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6 + 1))) & 131071]) * fTemp0 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3))) & 131071] * (fTemp4 + (1.0f - fTemp2)) + (fTemp2 - fTemp4) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3 + 1))) & 131071]) * (1.0f - fTemp0)));
			output0[i0] = FAUSTFLOAT(fTemp16);
			output1[i0] = FAUSTFLOAT(fTemp16);
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
			fRec3[1] = fRec3[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFo_twodown()    { return new Fo_twodown(); }

class Fo_up : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fRec3[2];
	float fVec0[2];
	float fConst4;
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst5;
	float fRec0[2];
 public:
	Fo_up() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		fConst4 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst5 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(4.5e+03f);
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
	virtual Fo_up* clone() {
		return new Fo_up();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Dry", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Up", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(4.5e+03f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.2f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = 0.5f * float(fHslider0);
		float fSlow1 = 2.4f * float(fHslider1);
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider2), 1.5676547f)));
		float fSlow3 = fSlow2 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 + 1.0f));
		float fSlow4 = 2.0f * fSlow3;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = 0.5f * fTemp0 - fRec3[1];
			fRec3[0] = fRec3[1] + fConst3 * fTemp1;
			float fRec4 = fConst2 * fTemp1;
			float fTemp2 = std::fabs(fRec4);
			fVec0[0] = fTemp2;
			fRec2[0] = fTemp2 + fConst4 * fRec2[1] - fVec0[1];
			float fTemp3 = fSlow1 * fRec2[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow4 * fTemp3;
			float fRec1 = fRec0[1] + fSlow3 * fTemp3;
			float fTemp4 = fRec1 + fSlow0 * fTemp0;
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			fRec3[1] = fRec3[0];
			fVec0[1] = fVec0[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFo_up()    { return new Fo_up(); }

class Fo_twelve : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	float fConst2;
	int IOTA0;
	float fVec0[131072];
	FAUSTFLOAT fHslider0;
	float fConst3;
	float fRec3[2];
	float fConst4;
	float fConst6;
	float fConst7;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	float fRec4[2];
	float fRec7[2];
	float fRec5[2];
 public:
	Fo_twelve() {}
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
		fConst1 = float(int(0.06f * fConst0));
		fConst2 = 1.0f / float(int(0.03f * fConst0));
		fConst3 = float(int(0.025f * fConst0));
		fConst4 = 1.0f / float(int(0.012f * fConst0));
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(20420.352f / fConst0, 1.5676547f)));
		fConst6 = fConst5 * std::min<float>(3.4028235e+38f, 1.0f / (fConst5 + 1.0f));
		fConst7 = 2.0f * fConst6;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.45f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec4[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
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
	virtual Fo_twelve* clone() {
		return new Fo_twelve();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Octaves", &fHslider1, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Doubles", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
			fRec0[0] = std::fmod(fConst1 + fRec0[1] + -0.004051544f, fConst1);
			float fTemp0 = std::min<float>(fConst2 * fRec0[0], 1.0f);
			float fTemp1 = float(input0[i0]) + float(input1[i0]);
			fVec0[IOTA0 & 131071] = fTemp1;
			float fTemp2 = std::max<float>(0.0f, fConst1 + fRec0[0]);
			int iTemp3 = int(std::min<float>(65537.0f, fTemp2));
			float fTemp4 = std::floor(fTemp2);
			float fTemp5 = std::max<float>(0.0f, fRec0[0]);
			int iTemp6 = int(std::min<float>(65537.0f, fTemp5));
			float fTemp7 = std::floor(fTemp5);
			fRec3[0] = std::fmod(fConst3 + fRec3[1] + -1.0034688f, fConst3);
			float fTemp8 = std::min<float>(fConst4 * fRec3[0], 1.0f);
			float fTemp9 = std::max<float>(0.0f, fConst3 + fRec3[0]);
			int iTemp10 = int(std::min<float>(65537.0f, fTemp9));
			float fTemp11 = std::floor(fTemp9);
			float fTemp12 = std::max<float>(0.0f, fRec3[0]);
			int iTemp13 = int(std::min<float>(65537.0f, fTemp12));
			float fTemp14 = std::floor(fTemp12);
			float fTemp15 = 0.5f * ((fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp13))) & 131071] * (fTemp14 + (1.0f - fTemp12)) + (fTemp12 - fTemp14) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp13 + 1))) & 131071]) * fTemp8 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp10))) & 131071] * (fTemp11 + (1.0f - fTemp9)) + (fTemp9 - fTemp11) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp10 + 1))) & 131071]) * (1.0f - fTemp8)) - fRec1[1];
			fRec1[0] = fRec1[1] + fConst7 * fTemp15;
			float fRec2 = fRec1[1] + fConst6 * fTemp15;
			output0[i0] = FAUSTFLOAT(0.7f * (fSlow1 * fRec2 + 0.5f * (fTemp1 + fSlow0 * ((fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6))) & 131071] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6 + 1))) & 131071]) * fTemp0 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3))) & 131071] * (fTemp4 + (1.0f - fTemp2)) + (fTemp2 - fTemp4) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3 + 1))) & 131071]) * (1.0f - fTemp0)))));
			fRec4[0] = std::fmod(fConst1 + fRec4[1] + 0.0034597372f, fConst1);
			float fTemp16 = std::min<float>(fConst2 * fRec4[0], 1.0f);
			float fTemp17 = std::max<float>(0.0f, fConst1 + fRec4[0]);
			int iTemp18 = int(std::min<float>(65537.0f, fTemp17));
			float fTemp19 = std::floor(fTemp17);
			float fTemp20 = std::max<float>(0.0f, fRec4[0]);
			int iTemp21 = int(std::min<float>(65537.0f, fTemp20));
			float fTemp22 = std::floor(fTemp20);
			fRec7[0] = std::fmod(fConst3 + fRec7[1] + -0.99769086f, fConst3);
			float fTemp23 = std::min<float>(fConst4 * fRec7[0], 1.0f);
			float fTemp24 = std::max<float>(0.0f, fConst3 + fRec7[0]);
			int iTemp25 = int(std::min<float>(65537.0f, fTemp24));
			float fTemp26 = std::floor(fTemp24);
			float fTemp27 = std::max<float>(0.0f, fRec7[0]);
			int iTemp28 = int(std::min<float>(65537.0f, fTemp27));
			float fTemp29 = std::floor(fTemp27);
			float fTemp30 = 0.5f * ((fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp28))) & 131071] * (fTemp29 + (1.0f - fTemp27)) + (fTemp27 - fTemp29) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp28 + 1))) & 131071]) * fTemp23 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp25))) & 131071] * (fTemp26 + (1.0f - fTemp24)) + (fTemp24 - fTemp26) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp25 + 1))) & 131071]) * (1.0f - fTemp23)) - fRec5[1];
			fRec5[0] = fRec5[1] + fConst7 * fTemp30;
			float fRec6 = fRec5[1] + fConst6 * fTemp30;
			output1[i0] = FAUSTFLOAT(0.7f * (fSlow1 * fRec6 + 0.5f * (fTemp1 + fSlow0 * ((fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp21))) & 131071] * (fTemp22 + (1.0f - fTemp20)) + (fTemp20 - fTemp22) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp21 + 1))) & 131071]) * fTemp16 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp18))) & 131071] * (fTemp19 + (1.0f - fTemp17)) + (fTemp17 - fTemp19) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp18 + 1))) & 131071]) * (1.0f - fTemp16)))));
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
			fRec3[1] = fRec3[0];
			fRec1[1] = fRec1[0];
			fRec4[1] = fRec4[0];
			fRec7[1] = fRec7[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFo_twelve()    { return new Fo_twelve(); }

class Fo_harm3 : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	float fConst2;
	int IOTA0;
	float fVec0[131072];
	float fVec1[2048];
	int iConst7;
	float fConst9;
	int iConst10;
	float fConst11;
	FAUSTFLOAT fHslider1;
 public:
	Fo_harm3() {}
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
		fConst1 = float(int(0.06f * fConst0));
		fConst2 = 1.0f / float(int(0.03f * fConst0));
		float fConst3 = 0.5f * fConst0;
		int iConst4 = int(fConst3) + 1;
		float fConst5 = std::max<float>(0.0f, std::min<float>(0.008f * fConst0, fConst3 + -2.0f));
		int iConst6 = int(std::min<float>(float(iConst4), fConst5));
		iConst7 = std::min<int>(iConst4, std::max<int>(0, iConst6 + 1));
		float fConst8 = std::floor(fConst5);
		fConst9 = fConst5 - fConst8;
		iConst10 = std::min<int>(iConst4, std::max<int>(0, iConst6));
		fConst11 = fConst8 + (1.0f - fConst5);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(4.0f);
		fHslider1 = FAUSTFLOAT(0.7f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2048; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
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
	virtual Fo_harm3* clone() {
		return new Fo_harm3();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Interval", &fHslider0, FAUSTFLOAT(4.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Harmony", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(2.0f, 0.083333336f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = std::fmod(fConst1 + (fRec0[1] + 1.0f - fSlow0), fConst1);
			float fTemp0 = std::min<float>(fConst2 * fRec0[0], 1.0f);
			float fTemp1 = float(input0[i0]) + float(input1[i0]);
			fVec0[IOTA0 & 131071] = fTemp1;
			float fTemp2 = std::max<float>(0.0f, fConst1 + fRec0[0]);
			int iTemp3 = int(std::min<float>(65537.0f, fTemp2));
			float fTemp4 = std::floor(fTemp2);
			float fTemp5 = std::max<float>(0.0f, fRec0[0]);
			int iTemp6 = int(std::min<float>(65537.0f, fTemp5));
			float fTemp7 = std::floor(fTemp5);
			float fTemp8 = (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6))) & 131071] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6 + 1))) & 131071]) * fTemp0 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3))) & 131071] * (fTemp4 + (1.0f - fTemp2)) + (fTemp2 - fTemp4) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3 + 1))) & 131071]) * (1.0f - fTemp0);
			fVec1[IOTA0 & 2047] = fTemp8;
			float fTemp9 = 0.4f * (fTemp1 + fSlow1 * (fConst11 * fVec1[(IOTA0 - iConst10) & 2047] + fConst9 * fVec1[(IOTA0 - iConst7) & 2047]));
			output0[i0] = FAUSTFLOAT(fTemp9);
			output1[i0] = FAUSTFLOAT(fTemp9);
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFo_harm3()    { return new Fo_harm3(); }

class Fo_whammy : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fVec0[2];
	float fRec1[2];
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	float fConst2;
	int IOTA0;
	float fVec1[131072];
 public:
	Fo_whammy() {}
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
		fConst1 = float(int(0.025f * fConst0));
		fConst2 = 1.0f / float(int(0.012f * fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(12.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		IOTA0 = 0;
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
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
	virtual Fo_whammy* clone() {
		return new Fo_whammy();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Pedal", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Reach", &fHslider1, FAUSTFLOAT(12.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider1) * float(fHslider0);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			fRec1[0] = 0.999f * (std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0) + fRec1[1]);
			fRec0[0] = std::fmod(fConst1 + fRec0[1] + (1.0f - std::pow(2.0f, 0.083333336f * (fSlow0 + fRec1[0]))), fConst1);
			float fTemp0 = std::min<float>(fConst2 * fRec0[0], 1.0f);
			float fTemp1 = float(input0[i0]) + float(input1[i0]);
			fVec1[IOTA0 & 131071] = fTemp1;
			float fTemp2 = std::max<float>(0.0f, fConst1 + fRec0[0]);
			int iTemp3 = int(std::min<float>(65537.0f, fTemp2));
			float fTemp4 = std::floor(fTemp2);
			float fTemp5 = std::max<float>(0.0f, fRec0[0]);
			int iTemp6 = int(std::min<float>(65537.0f, fTemp5));
			float fTemp7 = std::floor(fTemp5);
			float fTemp8 = 0.5f * ((fVec1[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6))) & 131071] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fVec1[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6 + 1))) & 131071]) * fTemp0 + (fVec1[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3))) & 131071] * (fTemp4 + (1.0f - fTemp2)) + (fTemp2 - fTemp4) * fVec1[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3 + 1))) & 131071]) * (1.0f - fTemp0));
			output0[i0] = FAUSTFLOAT(fTemp8);
			output1[i0] = FAUSTFLOAT(fTemp8);
			fVec0[1] = fVec0[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFo_whammy()    { return new Fo_whammy(); }

/* link with : "" */
class Fo_bassify : public dsp {
 private:
	float fConst0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider1;
	float fConst5;
	float fConst6;
	float fRec6[2];
	float fConst7;
	int IOTA0;
	float fVec0[131072];
	float fRec3[2];
	float fRec4[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider2;
 public:
	Fo_bassify() {}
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
		float fConst2 = std::max<float>(0.001f, std::min<float>(9e+01f, 0.499f * fConst1)) / fConst1;
		fConst3 = 502.65482f / (fConst1 * std::sin(6.2831855f * fConst2));
		fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst2, 1.5676547f)));
		fConst5 = 3.1415927f / fConst1;
		fConst6 = float(int(0.06f * fConst1));
		fConst7 = 1.0f / float(int(0.03f * fConst1));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(6.0f);
		fHslider1 = FAUSTFLOAT(9e+02f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec6[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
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
	virtual Fo_bassify* clone() {
		return new Fo_bassify();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(9e+02f), FAUSTFLOAT(2.5e+02f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(3.75f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Thump", &fHslider0, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.014f));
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
		float fSlow2 = fConst3 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0));
		float fSlow3 = ((iSlow1) ? fConst3 : fSlow2);
		float fSlow4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * (fConst4 + fSlow3) + 1.0f));
		float fSlow5 = std::max<float>(std::fabs(fSlow3), 1.0f);
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider1), 1.5676547f)));
		float fSlow7 = fSlow6 + 1.4142135f;
		float fSlow8 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 * fSlow7 + 1.0f));
		float fSlow9 = 2.0f * fSlow8;
		float fSlow10 = 2.0f * fSlow6;
		float fSlow11 = ((iSlow1) ? fSlow2 : fConst3);
		float fSlow12 = std::pow(1e+01f, 0.05f * (float(fHslider2) + 4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec6[0] = std::fmod(fConst6 + fRec6[1] + 0.5f, fConst6);
			float fTemp0 = std::min<float>(fConst7 * fRec6[0], 1.0f);
			float fTemp1 = float(input0[i0]) + float(input1[i0]);
			fVec0[IOTA0 & 131071] = fTemp1;
			float fTemp2 = std::max<float>(0.0f, fConst6 + fRec6[0]);
			int iTemp3 = int(std::min<float>(65537.0f, fTemp2));
			float fTemp4 = std::floor(fTemp2);
			float fTemp5 = std::max<float>(0.0f, fRec6[0]);
			int iTemp6 = int(std::min<float>(65537.0f, fTemp5));
			float fTemp7 = std::floor(fTemp5);
			float fTemp8 = 0.5f * ((fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6))) & 131071] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6 + 1))) & 131071]) * fTemp0 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3))) & 131071] * (fTemp4 + (1.0f - fTemp2)) + (fTemp2 - fTemp4) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3 + 1))) & 131071]) * (1.0f - fTemp0));
			float fTemp9 = fTemp8 - (fSlow7 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow9 * fTemp9;
			float fTemp10 = fRec3[1] + fSlow8 * fTemp9;
			fRec4[0] = fRec4[1] + fSlow10 * fTemp10;
			float fRec5 = fRec4[1] + fSlow6 * fTemp10;
			float fTemp11 = fRec5 - (fSlow3 * fRec0[1] + (fConst4 * fSlow5 * fRec0[1] + fRec1[1]) / fSlow5) / fSlow5;
			float fTemp12 = fRec0[1] + fConst4 * fSlow5 * fTemp11 * fSlow4;
			fRec0[0] = 2.0f * fTemp12 - fRec0[1];
			float fTemp13 = fRec1[1] + fConst4 * fSlow5 * fTemp12;
			fRec1[0] = 2.0f * fTemp13 - fRec1[1];
			float fRec2 = fTemp11 * fSlow4 + (fTemp12 * fSlow11 + fTemp13 / fSlow5) / fSlow5;
			float fTemp14 = fSlow12 * (tanhf(fRec2 + 0.1f) - fConst0);
			output0[i0] = FAUSTFLOAT(fTemp14);
			output1[i0] = FAUSTFLOAT(fTemp14);
			fRec6[1] = fRec6[0];
			IOTA0 = IOTA0 + 1;
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFo_bassify()    { return new Fo_bassify(); }

class Fo_dropd : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec2[2];
	float fConst2;
	int IOTA0;
	float fVec0[131072];
	float fConst4;
	float fConst5;
	float fConst6;
	float fRec0[2];
	float fRec3[2];
 public:
	Fo_dropd() {}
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
		fConst1 = float(int(0.025f * fConst0));
		fConst2 = 1.0f / float(int(0.012f * fConst0));
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(12566.371f / fConst0, 1.5676547f)));
		fConst4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = fConst3 * fConst4;
		fConst6 = 2.0f * fConst5;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(-2.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec2[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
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
	virtual Fo_dropd* clone() {
		return new Fo_dropd();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Semitones", &fHslider0, FAUSTFLOAT(-2.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(2.0f, 0.083333336f * float(fHslider0));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec2[0] = std::fmod(fConst1 + (fRec2[1] + 1.0f - fSlow0), fConst1);
			float fTemp0 = std::min<float>(fConst2 * fRec2[0], 1.0f);
			float fTemp1 = float(input0[i0]) + float(input1[i0]);
			fVec0[IOTA0 & 131071] = fTemp1;
			float fTemp2 = std::max<float>(0.0f, fConst1 + fRec2[0]);
			int iTemp3 = int(std::min<float>(65537.0f, fTemp2));
			float fTemp4 = std::floor(fTemp2);
			float fTemp5 = std::max<float>(0.0f, fRec2[0]);
			int iTemp6 = int(std::min<float>(65537.0f, fTemp5));
			float fTemp7 = std::floor(fTemp5);
			float fTemp8 = 0.5f * ((fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6))) & 131071] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6 + 1))) & 131071]) * fTemp0 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3))) & 131071] * (fTemp4 + (1.0f - fTemp2)) + (fTemp2 - fTemp4) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3 + 1))) & 131071]) * (1.0f - fTemp0));
			float fTemp9 = fTemp8 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst6 * fTemp9;
			float fRec1 = fConst4 * fTemp9;
			float fTemp10 = fTemp8 - fRec3[1];
			fRec3[0] = fRec3[1] + fConst6 * fTemp10;
			float fRec4 = fRec3[1] + fConst5 * fTemp10;
			float fTemp11 = fRec4 + 1.2589254f * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp11);
			output1[i0] = FAUSTFLOAT(fTemp11);
			fRec2[1] = fRec2[0];
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFo_dropd()    { return new Fo_dropd(); }

class Fo_organSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFo_organSIG0() {
		return 0;
	}
	int getNumOutputsFo_organSIG0() {
		return 1;
	}
	void instanceInitFo_organSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFo_organSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fo_organSIG0* newFo_organSIG0() { return (Fo_organSIG0*)new Fo_organSIG0(); }
static void deleteFo_organSIG0(Fo_organSIG0* dsp) { delete dsp; }
static float ftbl0Fo_organSIG0[65536];
class Fo_organ : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	float fConst2;
	float fConst3;
	float fConst4;
	float fRec6[2];
	float fConst5;
	float fConst6;
	float fConst7;
	float fRec7[2];
	int IOTA0;
	float fVec2[131072];
	FAUSTFLOAT fHslider1;
	float fRec8[2];
	FAUSTFLOAT fHslider2;
	float fConst8;
	float fRec9[2];
	float fConst9;
	FAUSTFLOAT fHslider3;
	float fConst10;
	float fConst11;
	float fRec3[2];
	float fConst12;
	float fRec4[2];
	float fVec3[512];
	int iConst14;
	float fConst15;
	float fConst16;
 public:
	Fo_organ() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fo_organSIG0* sig0 = newFo_organSIG0();
		sig0->instanceInitFo_organSIG0(sample_rate);
		sig0->fillFo_organSIG0(65536, ftbl0Fo_organSIG0);
		deleteFo_organSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst3 = fConst2 + 1.4142135f;
		fConst4 = float(int(0.025f * fConst0));
		fConst5 = 1.0f / float(int(0.012f * fConst0));
		fConst6 = std::exp(-(4.0f / fConst0));
		fConst7 = std::exp(-(5e+02f / fConst0));
		fConst8 = float(int(0.06f * fConst0));
		fConst9 = 1.0f / float(int(0.03f * fConst0));
		fConst10 = fConst2 * std::min<float>(3.4028235e+38f, 1.0f / (fConst2 * fConst3 + 1.0f));
		fConst11 = 2.0f * fConst10;
		fConst12 = 2.0f * fConst2;
		float fConst13 = 0.5f * fConst0;
		iConst14 = int(fConst13) + 1;
		fConst15 = float(iConst14);
		fConst16 = fConst13 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(6.3f);
		fHslider1 = FAUSTFLOAT(0.2f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fHslider3 = FAUSTFLOAT(0.5f);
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
			fRec6[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec7[l6] = 0.0f;
		}
		IOTA0 = 0;
		for (int l7 = 0; l7 < 131072; l7 = l7 + 1) {
			fVec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec8[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec9[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec4[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 512; l12 = l12 + 1) {
			fVec3[l12] = 0.0f;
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
	virtual Fo_organ* clone() {
		return new Fo_organ();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Low pipe", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("High pipe", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Quint", &fHslider1, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rotor", &fHslider0, FAUSTFLOAT(6.3f), FAUSTFLOAT(0.6f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0074f));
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
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = ftbl0Fo_organSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))];
			fRec6[0] = std::fmod(fConst4 + fRec6[1] + -1.9966141f, fConst4);
			float fTemp3 = std::min<float>(fConst5 * fRec6[0], 1.0f);
			float fTemp4 = float(input0[i0]) + float(input1[i0]);
			float fTemp5 = std::fabs(0.5f * fTemp4);
			float fTemp6 = ((fTemp5 > fRec7[1]) ? fConst7 : fConst6);
			fRec7[0] = fTemp5 * (1.0f - fTemp6) + fRec7[1] * fTemp6;
			float fTemp7 = fTemp4 / (fRec7[0] + 0.03f);
			fVec2[IOTA0 & 131071] = fTemp7;
			float fTemp8 = std::max<float>(0.0f, fConst4 + fRec6[0]);
			int iTemp9 = int(std::min<float>(65537.0f, fTemp8));
			float fTemp10 = std::floor(fTemp8);
			float fTemp11 = std::max<float>(0.0f, fRec6[0]);
			int iTemp12 = int(std::min<float>(65537.0f, fTemp11));
			float fTemp13 = std::floor(fTemp11);
			fRec8[0] = std::fmod(fConst4 + fRec8[1] + -1.0f, fConst4);
			float fTemp14 = std::min<float>(fConst5 * fRec8[0], 1.0f);
			float fTemp15 = std::max<float>(0.0f, fConst4 + fRec8[0]);
			int iTemp16 = int(std::min<float>(65537.0f, fTemp15));
			float fTemp17 = std::floor(fTemp15);
			float fTemp18 = std::max<float>(0.0f, fRec8[0]);
			int iTemp19 = int(std::min<float>(65537.0f, fTemp18));
			float fTemp20 = std::floor(fTemp18);
			fRec9[0] = std::fmod(fConst8 + fRec9[1] + 0.5f, fConst8);
			float fTemp21 = std::min<float>(fConst9 * fRec9[0], 1.0f);
			float fTemp22 = std::max<float>(0.0f, fConst8 + fRec9[0]);
			int iTemp23 = int(std::min<float>(65537.0f, fTemp22));
			float fTemp24 = std::floor(fTemp22);
			float fTemp25 = std::max<float>(0.0f, fRec9[0]);
			int iTemp26 = int(std::min<float>(65537.0f, fTemp25));
			float fTemp27 = std::floor(fTemp25);
			float fTemp28 = 0.105f * fTemp7 + 0.15f * (fSlow7 * ((fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp26))) & 131071] * (fTemp27 + (1.0f - fTemp25)) + (fTemp25 - fTemp27) * fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp26 + 1))) & 131071]) * fTemp21 + (fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp23))) & 131071] * (fTemp24 + (1.0f - fTemp22)) + (fTemp22 - fTemp24) * fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp23 + 1))) & 131071]) * (1.0f - fTemp21)) + fSlow6 * ((fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp19))) & 131071] * (fTemp20 + (1.0f - fTemp18)) + (fTemp18 - fTemp20) * fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp19 + 1))) & 131071]) * fTemp14 + (fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp16))) & 131071] * (fTemp17 + (1.0f - fTemp15)) + (fTemp15 - fTemp17) * fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp16 + 1))) & 131071]) * (1.0f - fTemp14)) + fSlow5 * ((fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp12))) & 131071] * (fTemp13 + (1.0f - fTemp11)) + (fTemp11 - fTemp13) * fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp12 + 1))) & 131071]) * fTemp3 + (fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp9))) & 131071] * (fTemp10 + (1.0f - fTemp8)) + (fTemp8 - fTemp10) * fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp9 + 1))) & 131071]) * (1.0f - fTemp3)));
			float fTemp29 = fTemp28 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst11 * fTemp29;
			float fTemp30 = fRec3[1] + fConst10 * fTemp29;
			fRec4[0] = fRec4[1] + fConst12 * fTemp30;
			float fRec5 = fRec4[1] + fConst2 * fTemp30;
			float fTemp31 = fRec5 * (0.25f * fTemp2 + 1.0f);
			fVec3[IOTA0 & 511] = fTemp31;
			float fTemp32 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.0006f * fTemp2 + 0.002f), fConst16));
			int iTemp33 = int(std::min<float>(fConst15, fTemp32));
			float fTemp34 = std::floor(fTemp32);
			float fTemp35 = 0.6f * (fVec3[(IOTA0 - std::min<int>(iConst14, std::max<int>(0, iTemp33))) & 511] * (fTemp34 + (1.0f - fTemp32)) + (fTemp32 - fTemp34) * fVec3[(IOTA0 - std::min<int>(iConst14, std::max<int>(0, iTemp33 + 1))) & 511]);
			output0[i0] = FAUSTFLOAT(fTemp35);
			output1[i0] = FAUSTFLOAT(fTemp35);
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			IOTA0 = IOTA0 + 1;
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
		}
	}
};
dsp* makeFo_organ()    { return new Fo_organ(); }

static float Fo_synthg_faustpower4_f(float value) {
	return value * value * value * value;
}
class Fo_synthg : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	float fRec6[2];
	float fConst5;
	float fRec7[2];
	FAUSTFLOAT fHslider0;
	float fConst6;
	float fConst7;
	float fRec5[2];
	FAUSTFLOAT fHslider1;
	float fConst8;
	FAUSTFLOAT fHslider2;
	float fRec0[2];
	float fRec1[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider3;
 public:
	Fo_synthg() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(3769.9111f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 1.4142135f;
		fConst3 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst4 = 2.0f * fConst3;
		fConst5 = 2.0f * fConst1;
		fConst6 = 1.0f / fConst0;
		fConst7 = std::exp(-(2.5e+02f / fConst0));
		fConst8 = 6.2831855f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.2f);
		fHslider1 = FAUSTFLOAT(2.0f);
		fHslider2 = FAUSTFLOAT(6.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec6[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec7[l1] = 0.0f;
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
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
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
	virtual Fo_synthg* clone() {
		return new Fo_synthg();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Fall", &fHslider0, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00148f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Sweep", &fHslider1, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.006f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Edge", &fHslider2, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(16.0f), FAUSTFLOAT(0.0153f));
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
		int iSlow1 = std::fabs(fSlow0) < 1.1920929e-07f;
		float fSlow2 = ((iSlow1) ? 0.0f : std::exp(-(fConst6 / ((iSlow1) ? 1.0f : fSlow0))));
		float fSlow3 = float(fHslider1);
		float fSlow4 = 0.1646572f * (float(fHslider2) + -0.70710677f);
		float fSlow5 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = fTemp0 - (fConst2 * fRec6[1] + fRec7[1]);
			fRec6[0] = fRec6[1] + fConst4 * fTemp1;
			float fTemp2 = fRec6[1] + fConst3 * fTemp1;
			fRec7[0] = fRec7[1] + fConst5 * fTemp2;
			float fRec8 = fRec7[1] + fConst1 * fTemp2;
			float fTemp3 = std::fabs(fRec8);
			float fTemp4 = ((fTemp3 > fRec5[1]) ? fConst7 : fSlow2);
			fRec5[0] = fTemp3 * (1.0f - fTemp4) + fRec5[1] * fTemp4;
			float fTemp5 = std::tan(fConst8 * std::pow(1e+01f, 3.0f * std::min<float>(0.88f, fSlow3 * fRec5[0] + 0.1f) + 1.0f));
			float fTemp6 = fTemp5 + 1.0f;
			float fTemp7 = fTemp5 * ((float(2 * (fRec8 > 0.0f) + -1) * std::min<float>(1.0f, 12.0f * fRec5[0]) - fSlow4 * (1.0f - fTemp5 / fTemp6) * (fRec3[1] + fTemp5 * (fRec2[1] + fTemp5 * (fRec1[1] + fTemp5 * fRec0[1] / fTemp6) / fTemp6) / fTemp6)) / (fSlow4 * (Fo_synthg_faustpower4_f(fTemp5) / Fo_synthg_faustpower4_f(fTemp6)) + 1.0f) - fRec0[1]) / fTemp6;
			fRec0[0] = fRec0[1] + 2.0f * fTemp7;
			float fTemp8 = fTemp5 * (fRec0[1] + fTemp7 - fRec1[1]) / fTemp6;
			fRec1[0] = fRec1[1] + 2.0f * fTemp8;
			float fTemp9 = fTemp5 * (fRec1[1] + fTemp8 - fRec2[1]) / fTemp6;
			fRec2[0] = fRec2[1] + 2.0f * fTemp9;
			float fTemp10 = fTemp5 * (fRec2[1] + fTemp9 - fRec3[1]) / fTemp6;
			fRec3[0] = fRec3[1] + 2.0f * fTemp10;
			float fRec4 = fRec3[1] + fTemp10;
			float fTemp11 = fSlow5 * fRec4;
			output0[i0] = FAUSTFLOAT(fTemp11);
			output1[i0] = FAUSTFLOAT(fTemp11);
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec5[1] = fRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFo_synthg()    { return new Fo_synthg(); }
