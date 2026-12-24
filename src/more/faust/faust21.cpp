// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

class Fu_synth : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fRec4[2];
	float fRec5[2];
	float fConst2;
	float fConst3;
	float fRec3[2];
	int iVec0[2];
	int iRec7[2];
	FAUSTFLOAT fHslider2;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider3;
 public:
	Fu_synth() {}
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
		fConst2 = std::exp(-(8.333333f / fConst0));
		fConst3 = std::exp(-(5e+02f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.6e+03f);
		fHslider1 = FAUSTFLOAT(9e+02f);
		fHslider2 = FAUSTFLOAT(0.4f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec4[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec5[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iVec0[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec7[l4] = 0;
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
	virtual Fu_synth* clone() {
		return new Fu_synth();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Track", &fHslider1, FAUSTFLOAT(9e+02f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(3e+03f), FAUSTFLOAT(2.8f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(2.6e+03f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(1e+04f), FAUSTFLOAT(9.8f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Sub", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.4142135f;
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider1), 1.5676547f)));
		float fSlow3 = fSlow2 + 1.4142135f;
		float fSlow4 = fSlow2 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 * fSlow3 + 1.0f));
		float fSlow5 = 2.0f * fSlow4;
		float fSlow6 = 2.0f * fSlow2;
		float fSlow7 = float(fHslider2);
		float fSlow8 = 1.0f - fSlow7;
		float fSlow9 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow10 = 2.0f * fSlow9;
		float fSlow11 = 2.0f * fSlow0;
		float fSlow12 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -9.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = fTemp0 - (fSlow3 * fRec4[1] + fRec5[1]);
			fRec4[0] = fRec4[1] + fSlow5 * fTemp1;
			float fTemp2 = fRec4[1] + fSlow4 * fTemp1;
			fRec5[0] = fRec5[1] + fSlow6 * fTemp2;
			float fRec6 = fRec5[1] + fSlow2 * fTemp2;
			float fTemp3 = std::fabs(fRec6);
			float fTemp4 = ((fTemp3 > fRec3[1]) ? fConst3 : fConst2);
			fRec3[0] = fTemp3 * (1.0f - fTemp4) + fRec3[1] * fTemp4;
			int iTemp5 = fRec6 > 0.0f;
			iVec0[0] = iTemp5;
			iRec7[0] = std::abs((iTemp5 > iVec0[1]) - iRec7[1]);
			float fTemp6 = (fSlow8 * float(2 * iTemp5 + -1) + fSlow7 * float(2 * iRec7[0] + -1)) * std::min<float>(1.0f, 2e+01f * fRec3[0]);
			float fTemp7 = fTemp6 - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow10 * fTemp7;
			float fTemp8 = fRec0[1] + fSlow9 * fTemp7;
			fRec1[0] = fRec1[1] + fSlow11 * fTemp8;
			float fRec2 = fRec1[1] + fSlow0 * fTemp8;
			float fTemp9 = fSlow12 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp9);
			output1[i0] = FAUSTFLOAT(fTemp9);
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
			iVec0[1] = iVec0[0];
			iRec7[1] = iRec7[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFu_synth()    { return new Fu_synth(); }

class Fu_bassfuzz : public dsp {
 private:
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fRec2[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst4;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	float fConst5;
	float fConst6;
	float fConst7;
	float fConst8;
	float fRec4[2];
	float fConst9;
	float fRec5[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
 public:
	Fu_bassfuzz() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(188.49556f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		fConst4 = 3.1415927f / fConst0;
		fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(471.2389f / fConst0, 1.5676547f)));
		fConst6 = fConst5 + 1.4142135f;
		fConst7 = fConst5 * std::min<float>(3.4028235e+38f, 1.0f / (fConst5 * fConst6 + 1.0f));
		fConst8 = 2.0f * fConst7;
		fConst9 = 2.0f * fConst5;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(34.0f);
		fHslider1 = FAUSTFLOAT(1.8e+03f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fHslider3 = FAUSTFLOAT(1.0f);
		fHslider4 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec2[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec4[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec5[l3] = 0.0f;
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
	virtual Fu_bassfuzz* clone() {
		return new Fu_bassfuzz();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Clean low", &fHslider3, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Fuzz", &fHslider0, FAUSTFLOAT(34.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(56.0f), FAUSTFLOAT(0.056f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(1.8e+03f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(7e+03f), FAUSTFLOAT(6.7f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Wool", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0012f));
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
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * float(fHslider1), 1.5676547f)));
		float fSlow2 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = float(fHslider2);
		float fSlow5 = float(fHslider3);
		float fSlow6 = std::pow(1e+01f, 0.05f * (float(fHslider4) + -3.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = fTemp0 - fRec2[1];
			fRec2[0] = fRec2[1] + fConst3 * fTemp1;
			float fRec3 = fConst2 * fTemp1;
			float fTemp2 = fSlow0 * fRec3;
			float fTemp3 = 1.0024849f * float((fTemp2 > 0.0f) - (fTemp2 < 0.0f)) * (1.0f - std::exp(-(6.0f * std::fabs(fTemp2)))) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow3 * fTemp3;
			float fRec1 = fRec0[1] + fSlow2 * fTemp3;
			float fTemp4 = fTemp0 - (fConst6 * fRec4[1] + fRec5[1]);
			fRec4[0] = fRec4[1] + fConst8 * fTemp4;
			float fTemp5 = fRec4[1] + fConst7 * fTemp4;
			fRec5[0] = fRec5[1] + fConst9 * fTemp5;
			float fRec6 = fRec5[1] + fConst5 * fTemp5;
			float fTemp6 = fSlow6 * (fSlow5 * fRec6 + fSlow4 * fRec1);
			output0[i0] = FAUSTFLOAT(fTemp6);
			output1[i0] = FAUSTFLOAT(fTemp6);
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFu_bassfuzz()    { return new Fu_bassfuzz(); }

class Fu_tonebend : public dsp {
 private:
	int fSampleRate;
	float fConst3;
	float fConst6;
	float fConst7;
	float fConst9;
	float fConst10;
	float fRec7[2];
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	float fConst11;
	float fRec6[2];
	float fVec1[2];
	float fRec5[2];
	float fConst12;
	float fConst13;
	float fRec2[2];
	float fRec3[2];
	float fConst14;
	FAUSTFLOAT fHslider1;
	float fConst15;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
 public:
	Fu_tonebend() {}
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
		float fConst1 = std::max<float>(0.001f, std::min<float>(1.3e+03f, 0.499f * fConst0)) / fConst0;
		float fConst2 = fConst0 * std::sin(6.2831855f * fConst1);
		fConst3 = 5654.8667f / fConst2;
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst1, 1.5676547f)));
		float fConst5 = std::max<float>(std::fabs(fConst3), 1.0f);
		fConst6 = fConst5 * fConst4;
		fConst7 = 1.0f / fConst5;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(565.4867f / fConst0, 1.5676547f)));
		fConst9 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 + 1.0f));
		fConst10 = 2.0f * fConst8 * fConst9;
		fConst11 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst12 = std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * (fConst3 + fConst4) + 1.0f));
		fConst13 = fConst6 * fConst12;
		fConst14 = 10055.934f / fConst2;
		fConst15 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(38.0f);
		fHslider1 = FAUSTFLOAT(5.5e+03f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec7[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec6[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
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
	virtual Fu_tonebend* clone() {
		return new Fu_tonebend();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Attack", &fHslider0, FAUSTFLOAT(38.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(58.0f), FAUSTFLOAT(0.058f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(5.5e+03f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.1f));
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
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst15 * float(fHslider1), 1.5676547f)));
		float fSlow2 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = std::pow(1e+01f, 0.05f * (float(fHslider2) + -7.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec7[1];
			fRec7[0] = fRec7[1] + fConst10 * fTemp0;
			float fRec8 = fConst9 * fTemp0;
			float fTemp1 = std::min<float>(0.5f, std::max<float>(-0.8f, fSlow0 * fRec8));
			fVec0[0] = fTemp1;
			fRec6[0] = fConst11 * fRec6[1] + fTemp1 - fVec0[1];
			float fTemp2 = std::min<float>(0.9f, std::max<float>(-0.5f, 3.0f * fRec6[0]));
			fVec1[0] = fTemp2;
			fRec5[0] = fConst11 * fRec5[1] + fTemp2 - fVec1[1];
			float fTemp3 = fRec5[0] - fConst7 * (fConst7 * (fConst6 * fRec2[1] + fRec3[1]) + fConst3 * fRec2[1]);
			float fTemp4 = fRec2[1] + fConst13 * fTemp3;
			fRec2[0] = 2.0f * fTemp4 - fRec2[1];
			float fTemp5 = fRec3[1] + fConst6 * fTemp4;
			fRec3[0] = 2.0f * fTemp5 - fRec3[1];
			float fRec4 = fConst12 * fTemp3 + fConst7 * (fConst7 * fTemp5 + fConst14 * fTemp4);
			float fTemp6 = fRec4 - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow3 * fTemp6;
			float fRec1 = fRec0[1] + fSlow2 * fTemp6;
			float fTemp7 = fSlow4 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp7);
			output1[i0] = FAUSTFLOAT(fTemp7);
			fRec7[1] = fRec7[0];
			fVec0[1] = fVec0[0];
			fRec6[1] = fRec6[0];
			fVec1[1] = fVec1[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFu_tonebend()    { return new Fu_tonebend(); }

/* link with : "" */
static float Fu_oscfuzz_faustpower2_f(float value) {
	return value * value;
}
class Fu_oscfuzz : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int IOTA0;
	int iConst3;
	float fConst4;
	float fConst5;
	FAUSTFLOAT fHslider2;
	float fRec4[2];
	float fRec5[2];
	float fRec3[4096];
	float fConst6;
	float fConst7;
	float fRec2[2];
	float fVec0[2];
	float fRec7[2];
	FAUSTFLOAT fHslider3;
	float fRec0[2];
	FAUSTFLOAT fHslider4;
 public:
	Fu_oscfuzz() {}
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
		fConst6 = std::exp(-(12.5f / fConst0));
		fConst7 = std::exp(-(1e+03f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(34.0f);
		fHslider1 = FAUSTFLOAT(6.2e+02f);
		fHslider2 = FAUSTFLOAT(0.9f);
		fHslider3 = FAUSTFLOAT(5e+03f);
		fHslider4 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec4[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec5[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 4096; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec0[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec7[l5] = 0.0f;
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
	virtual Fu_oscfuzz* clone() {
		return new Fu_oscfuzz();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Fuzz", &fHslider0, FAUSTFLOAT(34.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(56.0f), FAUSTFLOAT(0.056f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Squeal", &fHslider1, FAUSTFLOAT(6.2e+02f), FAUSTFLOAT(8e+01f), FAUSTFLOAT(3e+03f), FAUSTFLOAT(2.92f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Feedback", &fHslider2, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.4f), FAUSTFLOAT(0.0014f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider3, FAUSTFLOAT(5e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(1.1e+04f), FAUSTFLOAT(10.3f));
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
		float fSlow0 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow1, 1.5676547f)));
		float fSlow3 = -0.5f - fSlow2;
		float fSlow4 = std::max<float>(0.0f, std::min<float>(fConst0 / fSlow1, fConst5));
		int iSlow5 = int(std::min<float>(fConst4, fSlow4));
		int iSlow6 = std::min<int>(iConst3, std::max<int>(0, iSlow5 + 1)) + 1;
		float fSlow7 = std::floor(fSlow4);
		float fSlow8 = fSlow4 - fSlow7;
		int iSlow9 = std::min<int>(iConst3, std::max<int>(0, iSlow5)) + 1;
		float fSlow10 = fSlow7 + (1.0f - fSlow4);
		float fSlow11 = float(fHslider2);
		float fSlow12 = fSlow2 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 * (fSlow2 + 0.5f) + 1.0f));
		float fSlow13 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider3), 1.5676547f)));
		float fSlow14 = fSlow13 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow13 + 1.0f));
		float fSlow15 = 2.0f * fSlow14;
		float fSlow16 = std::pow(1e+01f, 0.05f * (float(fHslider4) + -8.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fRec4[1] + fSlow12 * (fSlow11 * (fSlow10 * fRec3[(IOTA0 - iSlow9) & 4095] + fSlow8 * fRec3[(IOTA0 - iSlow6) & 4095]) + fSlow3 * fRec4[1] - fRec5[1]);
			fRec4[0] = 2.0f * fTemp0 - fRec4[1];
			fRec5[0] = 2.0f * (fRec5[1] + fSlow2 * fTemp0) - fRec5[1];
			float fRec6 = fTemp0;
			fRec3[IOTA0 & 4095] = tanhf(fRec6 + fSlow0 * (float(input0[i0]) + float(input1[i0])));
			float fTemp1 = fRec3[IOTA0 & 4095];
			float fTemp2 = float((fTemp1 > 0.0f) - (fTemp1 < 0.0f)) * (1.0f - std::exp(-(4.0f * std::fabs(fTemp1))));
			float fTemp3 = std::fabs(0.9167916f * fTemp2);
			float fTemp4 = ((fTemp3 > fRec2[1]) ? fConst7 : fConst6);
			fRec2[0] = fTemp3 * (1.0f - fTemp4) + fRec2[1] * fTemp4;
			float fTemp5 = Fu_oscfuzz_faustpower2_f(std::min<float>(1.0f, 1e+04f * fRec2[0]));
			fVec0[0] = fTemp5;
			fRec7[0] = 0.98f * (fRec7[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp5));
			float fTemp6 = 0.9167916f * fTemp2 * (fRec7[0] + fTemp5) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow15 * fTemp6;
			float fRec1 = fRec0[1] + fSlow14 * fTemp6;
			float fTemp7 = fSlow16 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp7);
			output1[i0] = FAUSTFLOAT(fTemp7);
			IOTA0 = IOTA0 + 1;
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fVec0[1] = fVec0[0];
			fRec7[1] = fRec7[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFu_oscfuzz()    { return new Fu_oscfuzz(); }

class Fu_bitfuzz : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec3[2];
	int iRec4[2];
	float fVec1[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fRec2[2];
	float fConst3;
	float fConst4;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fu_bitfuzz() {}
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
		float fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(23561.945f / fConst0, 1.5676547f)));
		fConst3 = fConst2 * std::min<float>(3.4028235e+38f, 1.0f / (fConst2 + 1.0f));
		fConst4 = 2.0f * fConst3;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(9e+03f);
		fHslider1 = FAUSTFLOAT(24.0f);
		fHslider2 = FAUSTFLOAT(3.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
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
	virtual Fu_bitfuzz* clone() {
		return new Fu_bitfuzz();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Fuzz", &fHslider1, FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Steps", &fHslider2, FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(16.0f), FAUSTFLOAT(0.015f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider0, FAUSTFLOAT(9e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(3e+04f), FAUSTFLOAT(29.3f));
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
		float fSlow0 = fConst1 * float(fHslider0);
		float fSlow1 = 1.0737418e+09f * (fSlow0 - std::rint(fSlow0));
		float fSlow2 = std::floor(fSlow1);
		int iSlow3 = int(16777216.0f * (fSlow1 - fSlow2));
		int iSlow4 = int(fSlow2);
		float fSlow5 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow6 = float(fHslider2);
		float fSlow7 = 1.0f / fSlow6;
		float fSlow8 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -7.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow4 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec3[0] >> 6);
			fVec1[0] = fTemp2;
			fRec2[0] = ((float((5.9604645e-08f * (fTemp2 - fVec1[1])) < 0.0f) > 0.5f) ? fSlow7 * std::rint(fSlow6 * std::max<float>(-1.0f, std::min<float>(1.0f, fSlow5 * (float(input0[i0]) + float(input1[i0]))))) : fRec2[1]);
			float fTemp3 = fRec2[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fConst4 * fTemp3;
			float fRec1 = fRec0[1] + fConst3 * fTemp3;
			float fTemp4 = fSlow8 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			iVec0[1] = iVec0[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFu_bitfuzz()    { return new Fu_bitfuzz(); }

class Fu_waveshape : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fVec0[2];
	int fSampleRate;
	float fConst1;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fu_waveshape() {}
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
		fConst1 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst2 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.2f);
		fHslider1 = FAUSTFLOAT(2e+01f);
		fHslider2 = FAUSTFLOAT(4.5e+03f);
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
	virtual Fu_waveshape* clone() {
		return new Fu_waveshape();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Folds", &fHslider1, FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.04f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Skew", &fHslider0, FAUSTFLOAT(0.2f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(4.5e+03f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.4f));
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
		float fSlow1 = std::fabs(0.25f * (fSlow0 + 1.0f) - std::floor(0.25f * fSlow0 + 0.75f)) + -0.25f;
		float fSlow2 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider2), 1.5676547f)));
		float fSlow4 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 + 1.0f));
		float fSlow5 = 2.0f * fSlow4;
		float fSlow6 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -2.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow0 + fSlow2 * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = std::fabs(0.25f * (fTemp0 + 1.0f) - std::floor(0.25f * fTemp0 + 0.75f)) + -0.25f - fSlow1;
			fVec0[0] = fTemp1;
			fRec2[0] = fConst1 * fRec2[1] + 4.0f * (fTemp1 - fVec0[1]);
			float fTemp2 = fRec2[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow5 * fTemp2;
			float fRec1 = fRec0[1] + fSlow4 * fTemp2;
			float fTemp3 = fSlow6 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp3);
			output1[i0] = FAUSTFLOAT(fTemp3);
			fVec0[1] = fVec0[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFu_waveshape()    { return new Fu_waveshape(); }

class Fu_shimfuzz : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fRec12[2];
	int IOTA0;
	float fVec0[512];
	int iConst4;
	float fConst6;
	int iConst7;
	float fConst8;
	float fRec10[2];
	float fVec1[8192];
	int iConst11;
	float fConst13;
	int iConst14;
	float fConst15;
	float fConst17;
	float fConst18;
	float fRec8[2];
	FAUSTFLOAT fHslider2;
	float fVec2[1024];
	int iConst21;
	float fConst23;
	int iConst24;
	float fConst25;
	float fRec16[2];
	float fVec3[8192];
	int iConst28;
	float fConst30;
	int iConst31;
	float fConst32;
	float fRec14[2];
	float fVec4[1024];
	int iConst35;
	float fConst37;
	int iConst38;
	float fConst39;
	float fRec20[2];
	float fVec5[16384];
	int iConst42;
	float fConst44;
	int iConst45;
	float fConst46;
	float fRec18[2];
	float fVec6[256];
	int iConst49;
	float fConst51;
	int iConst52;
	float fConst53;
	float fRec24[2];
	float fVec7[8192];
	int iConst56;
	float fConst58;
	int iConst59;
	float fConst60;
	float fRec22[2];
	float fVec8[2048];
	int iConst63;
	float fConst65;
	int iConst66;
	float fConst67;
	float fRec28[2];
	float fVec9[16384];
	int iConst70;
	float fConst72;
	int iConst73;
	float fConst74;
	float fRec26[2];
	float fVec10[2048];
	int iConst77;
	float fConst79;
	int iConst80;
	float fConst81;
	float fRec32[2];
	float fVec11[16384];
	int iConst84;
	float fConst86;
	int iConst87;
	float fConst88;
	float fRec30[2];
	float fVec12[1024];
	int iConst91;
	float fConst93;
	int iConst94;
	float fConst95;
	float fRec36[2];
	float fVec13[16384];
	int iConst98;
	float fConst100;
	int iConst101;
	float fConst102;
	float fRec34[2];
	float fVec14[2048];
	int iConst105;
	float fConst107;
	int iConst108;
	float fConst109;
	float fRec40[2];
	float fVec15[32768];
	int iConst112;
	float fConst114;
	int iConst115;
	float fConst116;
	float fRec38[2];
	float fRec0[2];
	float fRec1[2];
	float fRec2[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
 public:
	Fu_shimfuzz() {}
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
		float fConst2 = std::max<float>(0.0f, 0.001875f * fConst0 + -1.0f);
		int iConst3 = int(std::min<float>(4097.0f, fConst2));
		iConst4 = std::min<int>(4097, std::max<int>(0, iConst3 + 1));
		float fConst5 = std::floor(fConst2);
		fConst6 = fConst2 - fConst5;
		iConst7 = std::min<int>(4097, std::max<int>(0, iConst3));
		fConst8 = fConst5 + (1.0f - fConst2);
		float fConst9 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.036418103f * fConst0));
		int iConst10 = int(std::min<float>(65537.0f, fConst9));
		iConst11 = std::min<int>(65537, std::max<int>(0, iConst10 + 1));
		float fConst12 = std::floor(fConst9);
		fConst13 = fConst9 - fConst12;
		iConst14 = std::min<int>(65537, std::max<int>(0, iConst10));
		fConst15 = fConst12 + (1.0f - fConst9);
		float fConst16 = std::tan(std::max<float>(0.0f, std::min<float>(10995.574f / fConst0, 1.5676547f)));
		fConst17 = fConst16 * std::min<float>(3.4028235e+38f, 1.0f / (fConst16 + 1.0f));
		fConst18 = 2.0f * fConst17;
		float fConst19 = std::max<float>(0.0f, 0.0029791666f * fConst0 + -1.0f);
		int iConst20 = int(std::min<float>(4097.0f, fConst19));
		iConst21 = std::min<int>(4097, std::max<int>(0, iConst20 + 1));
		float fConst22 = std::floor(fConst19);
		fConst23 = fConst19 - fConst22;
		iConst24 = std::min<int>(4097, std::max<int>(0, iConst20));
		fConst25 = fConst22 + (1.0f - fConst19);
		float fConst26 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.042129766f * fConst0));
		int iConst27 = int(std::min<float>(65537.0f, fConst26));
		iConst28 = std::min<int>(65537, std::max<int>(0, iConst27 + 1));
		float fConst29 = std::floor(fConst26);
		fConst30 = fConst26 - fConst29;
		iConst31 = std::min<int>(65537, std::max<int>(0, iConst27));
		fConst32 = fConst29 + (1.0f - fConst26);
		float fConst33 = std::max<float>(0.0f, 0.0051875f * fConst0 + -1.0f);
		int iConst34 = int(std::min<float>(4097.0f, fConst33));
		iConst35 = std::min<int>(4097, std::max<int>(0, iConst34 + 1));
		float fConst36 = std::floor(fConst33);
		fConst37 = fConst33 - fConst36;
		iConst38 = std::min<int>(4097, std::max<int>(0, iConst34));
		fConst39 = fConst36 + (1.0f - fConst33);
		float fConst40 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.05807688f * fConst0));
		int iConst41 = int(std::min<float>(65537.0f, fConst40));
		iConst42 = std::min<int>(65537, std::max<int>(0, iConst41 + 1));
		float fConst43 = std::floor(fConst40);
		fConst44 = fConst40 - fConst43;
		iConst45 = std::min<int>(65537, std::max<int>(0, iConst41));
		fConst46 = fConst43 + (1.0f - fConst40);
		float fConst47 = std::max<float>(0.0f, 0.00077083334f * fConst0 + -1.0f);
		int iConst48 = int(std::min<float>(4097.0f, fConst47));
		iConst49 = std::min<int>(4097, std::max<int>(0, iConst48 + 1));
		float fConst50 = std::floor(fConst47);
		fConst51 = fConst47 - fConst50;
		iConst52 = std::min<int>(4097, std::max<int>(0, iConst48));
		fConst53 = fConst50 + (1.0f - fConst47);
		float fConst54 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.03056f * fConst0));
		int iConst55 = int(std::min<float>(65537.0f, fConst54));
		iConst56 = std::min<int>(65537, std::max<int>(0, iConst55 + 1));
		float fConst57 = std::floor(fConst54);
		fConst58 = fConst54 - fConst57;
		iConst59 = std::min<int>(65537, std::max<int>(0, iConst55));
		fConst60 = fConst57 + (1.0f - fConst54);
		float fConst61 = std::max<float>(0.0f, 0.0073958333f * fConst0 + -1.0f);
		int iConst62 = int(std::min<float>(4097.0f, fConst61));
		iConst63 = std::min<int>(4097, std::max<int>(0, iConst62 + 1));
		float fConst64 = std::floor(fConst61);
		fConst65 = fConst61 - fConst64;
		iConst66 = std::min<int>(4097, std::max<int>(0, iConst62));
		fConst67 = fConst64 + (1.0f - fConst61);
		float fConst68 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.08005645f * fConst0));
		int iConst69 = int(std::min<float>(65537.0f, fConst68));
		iConst70 = std::min<int>(65537, std::max<int>(0, iConst69 + 1));
		float fConst71 = std::floor(fConst68);
		fConst72 = fConst68 - fConst71;
		iConst73 = std::min<int>(65537, std::max<int>(0, iConst69));
		fConst74 = fConst71 + (1.0f - fConst68);
		float fConst75 = std::max<float>(0.0f, 0.0062916665f * fConst0 + -1.0f);
		int iConst76 = int(std::min<float>(4097.0f, fConst75));
		iConst77 = std::min<int>(4097, std::max<int>(0, iConst76 + 1));
		float fConst78 = std::floor(fConst75);
		fConst79 = fConst75 - fConst78;
		iConst80 = std::min<int>(4097, std::max<int>(0, iConst76));
		fConst81 = fConst78 + (1.0f - fConst75);
		float fConst82 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.067182116f * fConst0));
		int iConst83 = int(std::min<float>(65537.0f, fConst82));
		iConst84 = std::min<int>(65537, std::max<int>(0, iConst83 + 1));
		float fConst85 = std::floor(fConst82);
		fConst86 = fConst82 - fConst85;
		iConst87 = std::min<int>(65537, std::max<int>(0, iConst83));
		fConst88 = fConst85 + (1.0f - fConst82);
		float fConst89 = std::max<float>(0.0f, 0.0040833335f * fConst0 + -1.0f);
		int iConst90 = int(std::min<float>(4097.0f, fConst89));
		iConst91 = std::min<int>(4097, std::max<int>(0, iConst90 + 1));
		float fConst92 = std::floor(fConst89);
		fConst93 = fConst89 - fConst92;
		iConst94 = std::min<int>(4097, std::max<int>(0, iConst90));
		fConst95 = fConst92 + (1.0f - fConst89);
		float fConst96 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.05019927f * fConst0));
		int iConst97 = int(std::min<float>(65537.0f, fConst96));
		iConst98 = std::min<int>(65537, std::max<int>(0, iConst97 + 1));
		float fConst99 = std::floor(fConst96);
		fConst100 = fConst96 - fConst99;
		iConst101 = std::min<int>(65537, std::max<int>(0, iConst97));
		fConst102 = fConst99 + (1.0f - fConst96);
		float fConst103 = std::max<float>(0.0f, 0.0085f * fConst0 + -1.0f);
		int iConst104 = int(std::min<float>(4097.0f, fConst103));
		iConst105 = std::min<int>(4097, std::max<int>(0, iConst104 + 1));
		float fConst106 = std::floor(fConst103);
		fConst107 = fConst103 - fConst106;
		iConst108 = std::min<int>(4097, std::max<int>(0, iConst104));
		fConst109 = fConst106 + (1.0f - fConst103);
		float fConst110 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.09261496f * fConst0));
		int iConst111 = int(std::min<float>(65537.0f, fConst110));
		iConst112 = std::min<int>(65537, std::max<int>(0, iConst111 + 1));
		float fConst113 = std::floor(fConst110);
		fConst114 = fConst110 - fConst113;
		iConst115 = std::min<int>(65537, std::max<int>(0, iConst111));
		fConst116 = fConst113 + (1.0f - fConst110);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3e+01f);
		fHslider1 = FAUSTFLOAT(3.2e+03f);
		fHslider2 = FAUSTFLOAT(3.0f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(-3.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec12[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 512; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec10[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 8192; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec8[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 1024; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec16[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 8192; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec14[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 1024; l9 = l9 + 1) {
			fVec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec20[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 16384; l11 = l11 + 1) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec18[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 256; l13 = l13 + 1) {
			fVec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec24[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 8192; l15 = l15 + 1) {
			fVec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec22[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2048; l17 = l17 + 1) {
			fVec8[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec28[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 16384; l19 = l19 + 1) {
			fVec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec26[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2048; l21 = l21 + 1) {
			fVec10[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec32[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 16384; l23 = l23 + 1) {
			fVec11[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec30[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 1024; l25 = l25 + 1) {
			fVec12[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec36[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 16384; l27 = l27 + 1) {
			fVec13[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec34[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2048; l29 = l29 + 1) {
			fVec14[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec40[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 32768; l31 = l31 + 1) {
			fVec15[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec38[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec0[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec1[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec2[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec3[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec4[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec5[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec6[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec7[l40] = 0.0f;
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
	virtual Fu_shimfuzz* clone() {
		return new Fu_shimfuzz();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Fuzz", &fHslider0, FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(54.0f), FAUSTFLOAT(0.054f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(3.2e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.5f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Hall", &fHslider2, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.4f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0116f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider4, FAUSTFLOAT(-3.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->declare(&fHslider3, "5", "");
		ui_interface->addHorizontalSlider("Distance", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider1), 1.5676547f)));
		float fSlow2 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = float(fHslider2);
		float fSlow5 = std::pow(0.001f, 0.036418103f / fSlow4);
		float fSlow6 = std::pow(0.001f, 0.042129766f / fSlow4);
		float fSlow7 = std::pow(0.001f, 0.05807688f / fSlow4);
		float fSlow8 = std::pow(0.001f, 0.03056f / fSlow4);
		float fSlow9 = std::pow(0.001f, 0.08005645f / fSlow4);
		float fSlow10 = std::pow(0.001f, 0.067182116f / fSlow4);
		float fSlow11 = std::pow(0.001f, 0.05019927f / fSlow4);
		float fSlow12 = std::pow(0.001f, 0.09261496f / fSlow4);
		float fSlow13 = float(fHslider3);
		float fSlow14 = std::pow(1e+01f, 0.05f * float(fHslider4));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow0 * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = 1.0186573f * float((fTemp0 > 0.0f) - (fTemp0 < 0.0f)) * (1.0f - std::exp(-(4.0f * std::fabs(fTemp0)))) - fRec12[1];
			fRec12[0] = fRec12[1] + fSlow3 * fTemp1;
			float fRec13 = fRec12[1] + fSlow2 * fTemp1;
			float fTemp2 = 0.25f * fRec13;
			float fTemp3 = fTemp2 - 0.6f * fRec10[1];
			fVec0[IOTA0 & 511] = fTemp3;
			fRec10[0] = fConst8 * fVec0[(IOTA0 - iConst7) & 511] + fConst6 * fVec0[(IOTA0 - iConst4) & 511];
			float fRec11 = 0.6f * fTemp3;
			float fTemp4 = fRec10[1] + fRec11 + fRec1[1];
			fVec1[IOTA0 & 8191] = fTemp4;
			float fTemp5 = fConst15 * fVec1[(IOTA0 - iConst14) & 8191] + fConst13 * fVec1[(IOTA0 - iConst11) & 8191] - fRec8[1];
			fRec8[0] = fRec8[1] + fConst18 * fTemp5;
			float fRec9 = fRec8[1] + fConst17 * fTemp5;
			float fTemp6 = fSlow5 * fRec9;
			float fTemp7 = fTemp2 - 0.6f * fRec16[1];
			fVec2[IOTA0 & 1023] = fTemp7;
			fRec16[0] = fConst25 * fVec2[(IOTA0 - iConst24) & 1023] + fConst23 * fVec2[(IOTA0 - iConst21) & 1023];
			float fRec17 = 0.6f * fTemp7;
			float fTemp8 = fRec16[1] + fRec17 + fRec2[1];
			fVec3[IOTA0 & 8191] = fTemp8;
			float fTemp9 = fConst32 * fVec3[(IOTA0 - iConst31) & 8191] + fConst30 * fVec3[(IOTA0 - iConst28) & 8191] - fRec14[1];
			fRec14[0] = fRec14[1] + fConst18 * fTemp9;
			float fRec15 = fRec14[1] + fConst17 * fTemp9;
			float fTemp10 = fSlow6 * fRec15;
			float fTemp11 = fTemp2 - 0.6f * fRec20[1];
			fVec4[IOTA0 & 1023] = fTemp11;
			fRec20[0] = fConst39 * fVec4[(IOTA0 - iConst38) & 1023] + fConst37 * fVec4[(IOTA0 - iConst35) & 1023];
			float fRec21 = 0.6f * fTemp11;
			float fTemp12 = fRec20[1] + fRec21 + fRec4[1];
			fVec5[IOTA0 & 16383] = fTemp12;
			float fTemp13 = fConst46 * fVec5[(IOTA0 - iConst45) & 16383] + fConst44 * fVec5[(IOTA0 - iConst42) & 16383] - fRec18[1];
			fRec18[0] = fRec18[1] + fConst18 * fTemp13;
			float fRec19 = fRec18[1] + fConst17 * fTemp13;
			float fTemp14 = fSlow7 * fRec19;
			float fTemp15 = fTemp2 - 0.6f * fRec24[1];
			fVec6[IOTA0 & 255] = fTemp15;
			fRec24[0] = fConst53 * fVec6[(IOTA0 - iConst52) & 255] + fConst51 * fVec6[(IOTA0 - iConst49) & 255];
			float fRec25 = 0.6f * fTemp15;
			float fTemp16 = fRec24[1] + fRec25 + fRec0[1];
			fVec7[IOTA0 & 8191] = fTemp16;
			float fTemp17 = fConst60 * fVec7[(IOTA0 - iConst59) & 8191] + fConst58 * fVec7[(IOTA0 - iConst56) & 8191] - fRec22[1];
			fRec22[0] = fRec22[1] + fConst18 * fTemp17;
			float fRec23 = fRec22[1] + fConst17 * fTemp17;
			float fTemp18 = fSlow8 * fRec23;
			float fTemp19 = fTemp18 + fTemp14;
			float fTemp20 = fTemp2 - 0.6f * fRec28[1];
			fVec8[IOTA0 & 2047] = fTemp20;
			fRec28[0] = fConst67 * fVec8[(IOTA0 - iConst66) & 2047] + fConst65 * fVec8[(IOTA0 - iConst63) & 2047];
			float fRec29 = 0.6f * fTemp20;
			float fTemp21 = fRec28[1] + fRec29 + fRec6[1];
			fVec9[IOTA0 & 16383] = fTemp21;
			float fTemp22 = fConst74 * fVec9[(IOTA0 - iConst73) & 16383] + fConst72 * fVec9[(IOTA0 - iConst70) & 16383] - fRec26[1];
			fRec26[0] = fRec26[1] + fConst18 * fTemp22;
			float fRec27 = fRec26[1] + fConst17 * fTemp22;
			float fTemp23 = fSlow9 * fRec27;
			float fTemp24 = fTemp23 + fTemp19 + fTemp10;
			float fTemp25 = fTemp2 - 0.6f * fRec32[1];
			fVec10[IOTA0 & 2047] = fTemp25;
			fRec32[0] = fConst81 * fVec10[(IOTA0 - iConst80) & 2047] + fConst79 * fVec10[(IOTA0 - iConst77) & 2047];
			float fRec33 = 0.6f * fTemp25;
			float fTemp26 = fRec32[1] + fRec33 + fRec5[1];
			fVec11[IOTA0 & 16383] = fTemp26;
			float fTemp27 = fConst88 * fVec11[(IOTA0 - iConst87) & 16383] + fConst86 * fVec11[(IOTA0 - iConst84) & 16383] - fRec30[1];
			fRec30[0] = fRec30[1] + fConst18 * fTemp27;
			float fRec31 = fRec30[1] + fConst17 * fTemp27;
			float fTemp28 = fSlow10 * fRec31;
			float fTemp29 = fTemp2 - 0.6f * fRec36[1];
			fVec12[IOTA0 & 1023] = fTemp29;
			fRec36[0] = fConst95 * fVec12[(IOTA0 - iConst94) & 1023] + fConst93 * fVec12[(IOTA0 - iConst91) & 1023];
			float fRec37 = 0.6f * fTemp29;
			float fTemp30 = fRec36[1] + fRec37 + fRec3[1];
			fVec13[IOTA0 & 16383] = fTemp30;
			float fTemp31 = fConst102 * fVec13[(IOTA0 - iConst101) & 16383] + fConst100 * fVec13[(IOTA0 - iConst98) & 16383] - fRec34[1];
			fRec34[0] = fRec34[1] + fConst18 * fTemp31;
			float fRec35 = fRec34[1] + fConst17 * fTemp31;
			float fTemp32 = fSlow11 * fRec35;
			float fTemp33 = fTemp2 - 0.6f * fRec40[1];
			fVec14[IOTA0 & 2047] = fTemp33;
			fRec40[0] = fConst109 * fVec14[(IOTA0 - iConst108) & 2047] + fConst107 * fVec14[(IOTA0 - iConst105) & 2047];
			float fRec41 = 0.6f * fTemp33;
			float fTemp34 = fRec40[1] + fRec41 + fRec7[1];
			fVec15[IOTA0 & 32767] = fTemp34;
			float fTemp35 = fConst116 * fVec15[(IOTA0 - iConst115) & 32767] + fConst114 * fVec15[(IOTA0 - iConst112) & 32767] - fRec38[1];
			fRec38[0] = fRec38[1] + fConst18 * fTemp35;
			float fRec39 = fRec38[1] + fConst17 * fTemp35;
			float fTemp36 = fSlow12 * fRec39;
			fRec0[0] = 0.35355338f * (fTemp36 + fTemp32 + fTemp28 + fTemp24 + fTemp6);
			fRec1[0] = 0.35355338f * (fTemp24 - (fTemp36 + fTemp6 + fTemp28 + fTemp32));
			float fTemp37 = fTemp10 + fTemp23;
			fRec2[0] = 0.35355338f * (fTemp28 + fTemp19 + fTemp6 - (fTemp36 + fTemp37 + fTemp32));
			fRec3[0] = 0.35355338f * (fTemp36 + fTemp19 + fTemp32 - (fTemp28 + fTemp37 + fTemp6));
			float fTemp38 = fTemp14 + fTemp23;
			float fTemp39 = fTemp18 + fTemp10;
			fRec4[0] = 0.35355338f * (fTemp32 + fTemp6 + fTemp39 - (fTemp36 + fTemp28 + fTemp38));
			fRec5[0] = 0.35355338f * (fTemp36 + fTemp28 + fTemp39 - (fTemp32 + fTemp6 + fTemp38));
			float fTemp40 = fTemp14 + fTemp10;
			float fTemp41 = fTemp18 + fTemp23;
			fRec6[0] = 0.35355338f * (fTemp36 + fTemp6 + fTemp41 - (fTemp32 + fTemp28 + fTemp40));
			fRec7[0] = 0.35355338f * (fTemp32 + fTemp28 + fTemp41 - (fTemp36 + fTemp6 + fTemp40));
			output0[i0] = FAUSTFLOAT(fSlow14 * (fTemp2 + fSlow13 * (fRec0[0] + fRec2[0] + fRec4[0] + fRec6[0])));
			output1[i0] = FAUSTFLOAT(fSlow14 * (fTemp2 + fSlow13 * (fRec1[0] + fRec3[0] + fRec5[0] + fRec7[0])));
			fRec12[1] = fRec12[0];
			IOTA0 = IOTA0 + 1;
			fRec10[1] = fRec10[0];
			fRec8[1] = fRec8[0];
			fRec16[1] = fRec16[0];
			fRec14[1] = fRec14[0];
			fRec20[1] = fRec20[0];
			fRec18[1] = fRec18[0];
			fRec24[1] = fRec24[0];
			fRec22[1] = fRec22[0];
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec32[1] = fRec32[0];
			fRec30[1] = fRec30[0];
			fRec36[1] = fRec36[0];
			fRec34[1] = fRec34[0];
			fRec40[1] = fRec40[0];
			fRec38[1] = fRec38[0];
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
dsp* makeFu_shimfuzz()    { return new Fu_shimfuzz(); }

/* link with : "" */
class Fx_vowelsSIG0 {
  private:
	int iVec1[2];
	int iRec3[2];
  public:
	int getNumInputsFx_vowelsSIG0() {
		return 0;
	}
	int getNumOutputsFx_vowelsSIG0() {
		return 1;
	}
	void instanceInitFx_vowelsSIG0(int sample_rate) {
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec3[l2] = 0;
		}
	}
	void fillFx_vowelsSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec3[0] = (iVec1[1] + iRec3[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec3[0]));
			iVec1[1] = iVec1[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Fx_vowelsSIG0* newFx_vowelsSIG0() { return (Fx_vowelsSIG0*)new Fx_vowelsSIG0(); }
static void deleteFx_vowelsSIG0(Fx_vowelsSIG0* dsp) { delete dsp; }
static float ftbl0Fx_vowelsSIG0[65536];
class Fx_vowels : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec4[2];
	int iRec5[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst2;
	FAUSTFLOAT fHslider3;
	float fConst3;
	float fVec2[2];
	float fConst4;
	float fRec6[2];
	float fRec0[2];
	float fRec1[2];
	float fConst5;
	float fRec7[2];
	float fRec8[2];
	float fConst6;
	float fRec10[2];
	float fRec11[2];
	FAUSTFLOAT fHslider4;
 public:
	Fx_vowels() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fx_vowelsSIG0* sig0 = newFx_vowelsSIG0();
		sig0->instanceInitFx_vowelsSIG0(sample_rate);
		sig0->fillFx_vowelsSIG0(65536, ftbl0Fx_vowelsSIG0);
		deleteFx_vowelsSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 7853.9814f / fConst0;
		fConst3 = tanhf(0.2f);
		fConst4 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst5 = 2199.1147f / fConst0;
		fConst6 = 1130.9734f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.8f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fHslider3 = FAUSTFLOAT(8.0f);
		fHslider4 = FAUSTFLOAT(0.0f);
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
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec6[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec0[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec1[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec7[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec8[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec11[l12] = 0.0f;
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
	virtual Fx_vowels* clone() {
		return new Fx_vowels();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Mouth", &fHslider3, FAUSTFLOAT(8.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.017f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Shape", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Sway", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.05f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00795f));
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
		float fSlow6 = float(fHslider2);
		float fSlow7 = 1.0f / float(fHslider3);
		float fSlow8 = std::max<float>(std::fabs(fSlow7), 1.0f);
		float fSlow9 = 1.0f / fSlow8;
		float fSlow10 = 0.6363636f / fSlow8;
		float fSlow11 = 0.875f / fSlow8;
		float fSlow12 = 1.4f / fSlow8;
		float fSlow13 = std::pow(1e+01f, 0.05f * (float(fHslider4) + -2.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec5[1];
			iRec4[0] = ((iTemp0) ? 0 : (iSlow4 + iRec4[1] + (iTemp1 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = std::min<float>(1.0f, std::max<float>(0.0f, fSlow6 + fSlow5 * ftbl0Fx_vowelsSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec4[0] >> 6)), 65535))]));
			float fTemp3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * std::pow(0.98f, fTemp2), 1.5676547f)));
			float fTemp4 = tanhf(1.5f * (float(input0[i0]) + float(input1[i0])) + 0.2f);
			fVec2[0] = fTemp4 - fConst3;
			fRec6[0] = fConst4 * fRec6[1] + fTemp4 - fVec2[1] - fConst3;
			float fTemp5 = fRec0[1] + fSlow8 * fTemp3 * (fRec6[0] - fSlow9 * (fSlow7 * fRec0[1] + fSlow9 * (fSlow8 * fTemp3 * fRec0[1] + fRec1[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp3 * (fSlow7 + fTemp3) + 1.0f));
			fRec0[0] = 2.0f * fTemp5 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow8 * fTemp3 * fTemp5) - fRec1[1];
			float fRec2 = fSlow10 * fTemp5;
			float fTemp6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * std::pow(1.65f, fTemp2), 1.5676547f)));
			float fTemp7 = fRec7[1] + fSlow8 * fTemp6 * (fRec6[0] - fSlow9 * (fSlow7 * fRec7[1] + fSlow9 * (fSlow8 * fTemp6 * fRec7[1] + fRec8[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp6 * (fSlow7 + fTemp6) + 1.0f));
			fRec7[0] = 2.0f * fTemp7 - fRec7[1];
			fRec8[0] = 2.0f * (fRec8[1] + fSlow8 * fTemp6 * fTemp7) - fRec8[1];
			float fRec9 = fSlow11 * fTemp7;
			float fTemp8 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * std::pow(2.1f, fTemp2), 1.5676547f)));
			float fTemp9 = fRec10[1] + fSlow8 * fTemp8 * (fRec6[0] - fSlow9 * (fSlow7 * fRec10[1] + fSlow9 * (fSlow8 * fTemp8 * fRec10[1] + fRec11[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp8 * (fSlow7 + fTemp8) + 1.0f));
			fRec10[0] = 2.0f * fTemp9 - fRec10[1];
			fRec11[0] = 2.0f * (fRec11[1] + fSlow8 * fTemp8 * fTemp9) - fRec11[1];
			float fRec12 = fSlow12 * fTemp9;
			float fTemp10 = fSlow13 * (fRec12 + fRec9 + fRec2);
			output0[i0] = FAUSTFLOAT(fTemp10);
			output1[i0] = FAUSTFLOAT(fTemp10);
			iVec0[1] = iVec0[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			fVec2[1] = fVec2[0];
			fRec6[1] = fRec6[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
		}
	}
};
dsp* makeFx_vowels()    { return new Fx_vowels(); }

static float Fx_seqwah_faustpower2_f(float value) {
	return value * value;
}
class Fx_seqwah : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fVec1[2];
	float fRec5[2];
	float fConst2;
	FAUSTFLOAT fHslider3;
	float fRec0[2];
	float fRec1[2];
 public:
	Fx_seqwah() {}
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
		fConst2 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(3.0f);
		fHslider2 = FAUSTFLOAT(2.4e+03f);
		fHslider3 = FAUSTFLOAT(6.0f);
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
	virtual Fx_seqwah* clone() {
		return new Fx_seqwah();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Bite", &fHslider3, FAUSTFLOAT(6.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.019f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0039f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Range", &fHslider2, FAUSTFLOAT(2.4e+03f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(6e+03f), FAUSTFLOAT(5.8f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Pattern", &fHslider1, FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(16.0f), FAUSTFLOAT(1.0f));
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
		float fSlow5 = 0.6180339f * float(fHslider1);
		float fSlow6 = float(fHslider2);
		float fSlow7 = 1.0f / float(fHslider3);
		float fSlow8 = std::max<float>(std::fabs(fSlow7), 1.0f);
		float fSlow9 = 1.0f / fSlow8;
		float fSlow10 = 1.0f / Fx_seqwah_faustpower2_f(fSlow8);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow4 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = fSlow5 * float(int(4.7683716e-07f * float(iRec3[0] >> 6)) + 1);
			float fTemp3 = fSlow6 * (fTemp2 - std::floor(fTemp2));
			fVec1[0] = fTemp3 + 2e+02f;
			fRec5[0] = 0.997f * (fRec5[1] + std::min<float>(3.4028235e+38f, fVec1[1] + (-2e+02f - fTemp3)));
			float fTemp4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (fRec5[0] + fTemp3 + 2e+02f), 1.5676547f)));
			float fTemp5 = fRec0[1] + fSlow8 * fTemp4 * (0.5f * (float(input0[i0]) + float(input1[i0])) - fSlow9 * (fSlow7 * fRec0[1] + fSlow9 * (fSlow8 * fTemp4 * fRec0[1] + fRec1[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp4 * (fSlow7 + fTemp4) + 1.0f));
			fRec0[0] = 2.0f * fTemp5 - fRec0[1];
			float fTemp6 = fRec1[1] + fSlow8 * fTemp4 * fTemp5;
			fRec1[0] = 2.0f * fTemp6 - fRec1[1];
			float fRec2 = fSlow10 * fTemp6;
			float fTemp7 = 0.7f * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp7);
			output1[i0] = FAUSTFLOAT(fTemp7);
			iVec0[1] = iVec0[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec1[1] = fVec1[0];
			fRec5[1] = fRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFx_seqwah()    { return new Fx_seqwah(); }

class Fx_tilted : public dsp {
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
	Fx_tilted() {}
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
		float fConst1 = std::max<float>(0.001f, std::min<float>(4e+02f, 0.499f * fConst0)) / fConst0;
		fConst2 = 2513.2742f / (fConst0 * std::sin(6.2831855f * fConst1));
		fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst1, 1.5676547f)));
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(2827.4333f / fConst0, 1.5676547f)));
		fConst5 = std::min<float>(3.4028235e+38f, 1.0f / (fConst4 + 1.0f));
		fConst6 = fConst4 * fConst5;
		fConst7 = 2.0f * fConst6;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.0f);
		fHslider1 = FAUSTFLOAT(4.0f);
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
	virtual Fx_tilted* clone() {
		return new Fx_tilted();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Tilt", &fHslider1, FAUSTFLOAT(4.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Body", &fHslider0, FAUSTFLOAT(2.0f), FAUSTFLOAT(-9.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.018f));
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
		float fSlow10 = std::pow(1e+01f, 0.05f * (float(fHslider2) + -1.0f));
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
dsp* makeFx_tilted()    { return new Fx_tilted(); }

class Fx_crybass : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	float fRec4[2];
	float fConst5;
	float fRec5[2];
	float fConst6;
	float fConst7;
	float fRec3[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst8;
	FAUSTFLOAT fHslider2;
	float fRec0[2];
	float fRec1[2];
	float fConst9;
	float fConst10;
	float fRec8[2];
	FAUSTFLOAT fHslider3;
 public:
	Fx_crybass() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(439.82297f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 1.4142135f;
		fConst3 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst4 = 2.0f * fConst3;
		fConst5 = 2.0f * fConst1;
		fConst6 = std::exp(-(5.0f / fConst0));
		fConst7 = std::exp(-(2e+02f / fConst0));
		fConst8 = 785.3982f / fConst0;
		fConst9 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst10 = 2.0f * fConst9;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.35f);
		fHslider2 = FAUSTFLOAT(4.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec4[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec5[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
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
	virtual Fx_crybass* clone() {
		return new Fx_crybass();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Pedal", &fHslider1, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Auto", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Bite", &fHslider2, FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.011f));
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
		float fSlow1 = float(fHslider1);
		float fSlow2 = 1.0f / float(fHslider2);
		float fSlow3 = std::max<float>(std::fabs(fSlow2), 1.0f);
		float fSlow4 = 1.0f / fSlow3;
		float fSlow5 = 1.8f / fSlow3;
		float fSlow6 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -1.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = fTemp0 - (fConst2 * fRec4[1] + fRec5[1]);
			fRec4[0] = fRec4[1] + fConst4 * fTemp1;
			float fTemp2 = fRec4[1] + fConst3 * fTemp1;
			fRec5[0] = fRec5[1] + fConst5 * fTemp2;
			float fRec6 = fTemp2;
			float fRec7 = fRec5[1] + fConst1 * fTemp2;
			float fTemp3 = fRec7 + 1.4142135f * fRec6;
			float fTemp4 = std::fabs(fTemp0 - fTemp3);
			float fTemp5 = ((fTemp4 > fRec3[1]) ? fConst7 : fConst6);
			fRec3[0] = fTemp4 * (1.0f - fTemp5) + fRec3[1] * fTemp5;
			float fTemp6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst8 * std::pow(8.0f, std::min<float>(1.0f, fSlow1 + fSlow0 * std::min<float>(1.0f, 6.0f * fRec3[0]))), 1.5676547f)));
			float fTemp7 = fRec0[1] + fSlow3 * fTemp6 * (fTemp0 - (fTemp3 + fSlow4 * (fSlow2 * fRec0[1] + fSlow4 * (fSlow3 * fTemp6 * fRec0[1] + fRec1[1])))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp6 * (fSlow2 + fTemp6) + 1.0f));
			fRec0[0] = 2.0f * fTemp7 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow3 * fTemp6 * fTemp7) - fRec1[1];
			float fRec2 = fSlow5 * fTemp7;
			float fTemp8 = fTemp0 - fRec8[1];
			fRec8[0] = fRec8[1] + fConst10 * fTemp8;
			float fRec9 = fRec8[1] + fConst9 * fTemp8;
			float fTemp9 = fSlow6 * (fRec9 + fRec2);
			output0[i0] = FAUSTFLOAT(fTemp9);
			output1[i0] = FAUSTFLOAT(fTemp9);
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec8[1] = fRec8[0];
		}
	}
};
dsp* makeFx_crybass()    { return new Fx_crybass(); }

class Fx_ladderphase : public dsp {
 private:
	int iVec0[2];
	float fRec9[3];
	float fRec8[3];
	float fRec7[3];
	float fRec6[3];
	float fVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec10[2];
	float fRec11[2];
	float fRec15[3];
	float fRec14[3];
	float fRec13[3];
	float fRec12[3];
	float fVec2[2];
	float fRec5[2];
	float fRec4[2];
	float fRec3[2];
	float fRec2[2];
	float fRec1[2];
	float fRec0[2];
	FAUSTFLOAT fHslider1;
 public:
	Fx_ladderphase() {}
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
		fHslider0 = FAUSTFLOAT(0.7f);
		fHslider1 = FAUSTFLOAT(0.9f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 3; l1 = l1 + 1) {
			fRec9[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 3; l2 = l2 + 1) {
			fRec8[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 3; l3 = l3 + 1) {
			fRec7[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 3; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec10[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec11[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 3; l8 = l8 + 1) {
			fRec15[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 3; l9 = l9 + 1) {
			fRec14[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 3; l10 = l10 + 1) {
			fRec13[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 3; l11 = l11 + 1) {
			fRec12[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec2[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec5[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec4[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec3[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec2[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec1[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec0[l18] = 0.0f;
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
	virtual Fx_ladderphase* clone() {
		return new Fx_ladderphase();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Climb", &fHslider0, FAUSTFLOAT(0.7f), FAUSTFLOAT(-4.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow3 = float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			fRec9[0] = fTemp0 + 0.47940087f * fRec9[2];
			fRec8[0] = 0.47940087f * fRec9[0] + 0.8762185f * fRec8[2] - fRec9[2];
			fRec7[0] = 0.8762185f * fRec8[0] + 0.9765976f * fRec7[2] - fRec8[2];
			fRec6[0] = 0.9765976f * fRec7[0] + 0.9974992f * fRec6[2] - fRec7[2];
			fVec1[0] = 0.9974992f * fRec6[0] - fRec6[2];
			fRec10[0] = fSlow2 * fRec11[1] + fSlow1 * fRec10[1];
			fRec11[0] = float(1 - iVec0[1]) + fSlow1 * fRec11[1] - fSlow2 * fRec10[1];
			float fTemp1 = fRec10[0] * fVec1[1];
			fRec15[0] = fTemp0 + 0.1617585f * fRec15[2];
			fRec14[0] = 0.1617585f * fRec15[0] + 0.73302895f * fRec14[2] - fRec15[2];
			fRec13[0] = 0.73302895f * fRec14[0] + 0.9453497f * fRec13[2] - fRec14[2];
			fRec12[0] = 0.9453497f * fRec13[0] + 0.99059916f * fRec12[2] - fRec13[2];
			float fTemp2 = fRec11[0] * (0.99059916f * fRec12[0] - fRec12[2]);
			fVec2[0] = fTemp1 - fTemp2;
			fRec5[0] = fVec2[1] + 0.6f * (fRec5[1] + (fTemp2 - fTemp1));
			fRec4[0] = fRec5[1] - 0.5f * (fRec5[0] - fRec4[1]);
			fRec3[0] = fRec4[1] - 0.4f * (fRec4[0] - fRec3[1]);
			fRec2[0] = fRec3[1] - 0.3f * (fRec3[0] - fRec2[1]);
			fRec1[0] = fRec2[1] - 0.2f * (fRec2[0] - fRec1[1]);
			fRec0[0] = fRec1[1] - 0.1f * (fRec1[0] - fRec0[1]);
			float fTemp3 = 0.7f * (fTemp0 + fSlow3 * fRec0[0]);
			output0[i0] = FAUSTFLOAT(fTemp3);
			output1[i0] = FAUSTFLOAT(fTemp3);
			iVec0[1] = iVec0[0];
			fRec9[2] = fRec9[1];
			fRec9[1] = fRec9[0];
			fRec8[2] = fRec8[1];
			fRec8[1] = fRec8[0];
			fRec7[2] = fRec7[1];
			fRec7[1] = fRec7[0];
			fRec6[2] = fRec6[1];
			fRec6[1] = fRec6[0];
			fVec1[1] = fVec1[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec15[2] = fRec15[1];
			fRec15[1] = fRec15[0];
			fRec14[2] = fRec14[1];
			fRec14[1] = fRec14[0];
			fRec13[2] = fRec13[1];
			fRec13[1] = fRec13[0];
			fRec12[2] = fRec12[1];
			fRec12[1] = fRec12[0];
			fVec2[1] = fVec2[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fRec2[1] = fRec2[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFx_ladderphase()    { return new Fx_ladderphase(); }

class Fx_drunk : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	float fVec1[2];
	int iRec3[2];
	float fConst2;
	float fRec0[2];
	float fConst3;
	float fConst4;
	float fRec4[2];
	FAUSTFLOAT fHslider1;
	float fConst6;
	int IOTA0;
	float fVec2[131072];
	int iConst7;
	float fConst8;
	int iRec6[2];
	int iRec7[2];
	float fVec3[2];
	float fRec5[2];
	float fRec8[2];
 public:
	Fx_drunk() {}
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
		fConst2 = 2.3283064e-12f * fConst0;
		fConst3 = 2e+02f / fConst0;
		fConst4 = std::exp(-(8.333333f / fConst0));
		float fConst5 = 0.5f * fConst0;
		fConst6 = fConst5 + -2.0f;
		iConst7 = int(fConst5) + 1;
		fConst8 = float(iConst7);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.0f);
		fHslider1 = FAUSTFLOAT(0.6f);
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
			iRec3[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec0[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec4[l6] = 0.0f;
		}
		IOTA0 = 0;
		for (int l7 = 0; l7 < 131072; l7 = l7 + 1) {
			fVec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec6[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec7[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec8[l12] = 0.0f;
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
	virtual Fx_drunk* clone() {
		return new Fx_drunk();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Wander", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0117f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst1 * fSlow0;
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = 0.007f * float(fHslider1);
		float fSlow7 = fConst1 * (fSlow0 + 0.37f);
		float fSlow8 = 1.0737418e+09f * (fSlow7 - std::rint(fSlow7));
		float fSlow9 = std::floor(fSlow8);
		int iSlow10 = int(16777216.0f * (fSlow8 - fSlow9));
		int iSlow11 = int(fSlow9);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow5 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec1[0] >> 6);
			fVec1[0] = fTemp2;
			iRec3[0] = 1103515245 * iRec3[1] + 12345;
			float fTemp3 = fConst2 * float(iRec3[0]);
			fRec0[0] = (((5.9604645e-08f * (fTemp2 - fVec1[1])) < 0.0f) ? fTemp3 : fRec0[1]);
			fRec4[0] = fConst4 * (fRec4[1] + std::min<float>(3.4028235e+38f, -(fConst3 * (fRec0[0] - fRec0[1]))));
			float fTemp4 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (fRec4[0] + fConst3 * fRec0[0]) + 0.012f), fConst6));
			float fTemp5 = std::floor(fTemp4);
			float fTemp6 = float(input0[i0]) + float(input1[i0]);
			fVec2[IOTA0 & 131071] = fTemp6;
			int iTemp7 = int(std::min<float>(fConst8, fTemp4));
			output0[i0] = FAUSTFLOAT(0.35f * ((fTemp4 - fTemp5) * fVec2[(IOTA0 - std::min<int>(iConst7, std::max<int>(0, iTemp7 + 1))) & 131071] + fTemp6 + fVec2[(IOTA0 - std::min<int>(iConst7, std::max<int>(0, iTemp7))) & 131071] * (fTemp5 + (1.0f - fTemp4))));
			int iTemp8 = iSlow10 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow11 + iRec6[1] + (iTemp8 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp8 & 16777215);
			float fTemp9 = float(iRec6[0] >> 6);
			fVec3[0] = fTemp9;
			fRec5[0] = (((5.9604645e-08f * (fTemp9 - fVec3[1])) < 0.0f) ? fTemp3 : fRec5[1]);
			fRec8[0] = fConst4 * (fRec8[1] + std::min<float>(3.4028235e+38f, -(fConst3 * (fRec5[0] - fRec5[1]))));
			float fTemp10 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (fRec8[0] + fConst3 * fRec5[0]) + 0.012f), fConst6));
			float fTemp11 = std::floor(fTemp10);
			int iTemp12 = int(std::min<float>(fConst8, fTemp10));
			output1[i0] = FAUSTFLOAT(0.35f * ((fTemp10 - fTemp11) * fVec2[(IOTA0 - std::min<int>(iConst7, std::max<int>(0, iTemp12 + 1))) & 131071] + fTemp6 + fVec2[(IOTA0 - std::min<int>(iConst7, std::max<int>(0, iTemp12))) & 131071] * (fTemp11 + (1.0f - fTemp10))));
			iVec0[1] = iVec0[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fVec1[1] = fVec1[0];
			iRec3[1] = iRec3[0];
			fRec0[1] = fRec0[0];
			fRec4[1] = fRec4[0];
			IOTA0 = IOTA0 + 1;
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fVec3[1] = fVec3[0];
			fRec5[1] = fRec5[0];
			fRec8[1] = fRec8[0];
		}
	}
};
dsp* makeFx_drunk()    { return new Fx_drunk(); }

class Fx_trembroken : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	int iRec2[2];
	int iRec3[2];
	float fVec1[2];
	int iRec4[2];
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
 public:
	Fx_trembroken() {}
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
		fHslider0 = FAUSTFLOAT(7.0f);
		fHslider1 = FAUSTFLOAT(0.012f);
		fHslider2 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec2[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec3[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec4[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec1[l5] = 0.0f;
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
	virtual Fx_trembroken* clone() {
		return new Fx_trembroken();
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
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(7.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0195f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Smooth", &fHslider1, FAUSTFLOAT(0.012f), FAUSTFLOAT(0.001f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.000199f));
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
		int iSlow6 = std::fabs(fSlow5) < 1.1920929e-07f;
		float fSlow7 = ((iSlow6) ? 0.0f : std::exp(-(fConst0 / ((iSlow6) ? 1.0f : fSlow5))));
		float fSlow8 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec3[1];
			iRec2[0] = ((iTemp0) ? 0 : (iSlow4 + iRec2[1] + (iTemp1 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec2[0] >> 6);
			fVec1[0] = fTemp2;
			iRec4[0] = 1103515245 * iRec4[1] + 12345;
			fRec1[0] = (((5.9604645e-08f * (fTemp2 - fVec1[1])) < 0.0f) ? 2.3283064e-10f * float(iRec4[0]) + 0.5f : fRec1[1]);
			fRec0[0] = fSlow7 * (fRec0[1] + std::min<float>(3.4028235e+38f, fRec1[1] - fRec1[0]));
			float fTemp3 = 0.65f * (float(input0[i0]) + float(input1[i0])) * (1.0f - fSlow8 * (fRec1[0] + fRec0[0]));
			output0[i0] = FAUSTFLOAT(fTemp3);
			output1[i0] = FAUSTFLOAT(fTemp3);
			iVec0[1] = iVec0[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			fVec1[1] = fVec1[0];
			iRec4[1] = iRec4[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFx_trembroken()    { return new Fx_trembroken(); }

class Fx_barberSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFx_barberSIG0() {
		return 0;
	}
	int getNumOutputsFx_barberSIG0() {
		return 1;
	}
	void instanceInitFx_barberSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFx_barberSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fx_barberSIG0* newFx_barberSIG0() { return (Fx_barberSIG0*)new Fx_barberSIG0(); }
static void deleteFx_barberSIG0(Fx_barberSIG0* dsp) { delete dsp; }
static float ftbl0Fx_barberSIG0[65536];
class Fx_barber : public dsp {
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
	float fRec7[2];
	float fRec8[2];
	float fRec3[2];
	float fRec4[2];
	FAUSTFLOAT fHslider3;
	int iRec11[2];
	int iRec12[2];
	float fRec13[2];
	float fRec14[2];
 public:
	Fx_barber() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fx_barberSIG0* sig0 = newFx_barberSIG0();
		sig0->instanceInitFx_barberSIG0(sample_rate);
		sig0->fillFx_barberSIG0(65536, ftbl0Fx_barberSIG0);
		deleteFx_barberSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5.5f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(7e+02f);
		fHslider3 = FAUSTFLOAT(2.2f);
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
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec8[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec11[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec12[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec13[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec14[l12] = 0.0f;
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
	virtual Fx_barber* clone() {
		return new Fx_barber();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Split", &fHslider2, FAUSTFLOAT(7e+02f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(3e+03f), FAUSTFLOAT(2.8f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Low speed", &fHslider3, FAUSTFLOAT(2.2f), FAUSTFLOAT(0.2f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0098f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("High speed", &fHslider0, FAUSTFLOAT(5.5f), FAUSTFLOAT(0.2f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0138f));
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
		float fSlow7 = fSlow6 + 1.4142135f;
		float fSlow8 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 * fSlow7 + 1.0f));
		float fSlow9 = 2.0f * fSlow8;
		float fSlow10 = 2.0f * fSlow6;
		float fSlow11 = fConst1 * float(fHslider3);
		float fSlow12 = 1.0737418e+09f * (fSlow11 - std::rint(fSlow11));
		float fSlow13 = std::floor(fSlow12);
		int iSlow14 = int(16777216.0f * (fSlow12 - fSlow13));
		int iSlow15 = int(fSlow13);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = ftbl0Fx_barberSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))];
			float fTemp3 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp4 = fTemp3 - (fSlow7 * fRec7[1] + fRec8[1]);
			fRec7[0] = fRec7[1] + fSlow9 * fTemp4;
			float fTemp5 = fRec7[1] + fSlow8 * fTemp4;
			fRec8[0] = fRec8[1] + fSlow10 * fTemp5;
			float fRec9 = fTemp5;
			float fRec10 = fRec8[1] + fSlow6 * fTemp5;
			float fTemp6 = fRec10 + 1.4142135f * fRec9;
			float fTemp7 = fTemp3 - (fTemp6 + fSlow7 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow9 * fTemp7;
			float fTemp8 = fRec3[1] + fSlow8 * fTemp7;
			fRec4[0] = fRec4[1] + fSlow10 * fTemp8;
			float fRec5 = fTemp8;
			float fRec6 = fRec4[1] + fSlow6 * fTemp8;
			float fTemp9 = fTemp3 - (1.4142135f * (fRec9 + fRec5) + fRec10 + fRec6);
			int iTemp10 = iSlow14 + iRec12[1];
			iRec11[0] = ((iTemp0) ? 0 : (iSlow15 + iRec11[1] + (iTemp10 >> 24)) & 1073741823);
			iRec12[0] = ((iTemp0) ? 0 : iTemp10 & 16777215);
			float fTemp11 = ftbl0Fx_barberSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec11[0] >> 6)), 65535))];
			float fTemp12 = fRec10 - (fSlow7 * fRec13[1] + fRec14[1]);
			fRec13[0] = fRec13[1] + fSlow9 * fTemp12;
			float fTemp13 = fRec13[1] + fSlow8 * fTemp12;
			fRec14[0] = fRec14[1] + fSlow10 * fTemp13;
			float fRec15 = fRec14[1] + fSlow6 * fTemp13;
			output0[i0] = FAUSTFLOAT(1.2f * (fRec15 * (1.0f - fSlow5 * (fTemp11 + 1.0f)) + fTemp9 * (1.0f - fSlow5 * (1.0f - fTemp2))));
			output1[i0] = FAUSTFLOAT(1.2f * (fRec15 * (1.0f - fSlow5 * (1.0f - fTemp11)) + fTemp9 * (1.0f - fSlow5 * (fTemp2 + 1.0f))));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
		}
	}
};
dsp* makeFx_barber()    { return new Fx_barber(); }

class Fx_ringtremSIG0 {
  private:
	int iVec1[2];
	int iRec2[2];
  public:
	int getNumInputsFx_ringtremSIG0() {
		return 0;
	}
	int getNumOutputsFx_ringtremSIG0() {
		return 1;
	}
	void instanceInitFx_ringtremSIG0(int sample_rate) {
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec2[l2] = 0;
		}
	}
	void fillFx_ringtremSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec2[0] = (iVec1[1] + iRec2[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec2[0]));
			iVec1[1] = iVec1[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fx_ringtremSIG0* newFx_ringtremSIG0() { return (Fx_ringtremSIG0*)new Fx_ringtremSIG0(); }
static void deleteFx_ringtremSIG0(Fx_ringtremSIG0* dsp) { delete dsp; }
static float ftbl0Fx_ringtremSIG0[65536];
class Fx_ringtrem : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
 public:
	Fx_ringtrem() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fx_ringtremSIG0* sig0 = newFx_ringtremSIG0();
		sig0->instanceInitFx_ringtremSIG0(sample_rate);
		sig0->fillFx_ringtremSIG0(65536, ftbl0Fx_ringtremSIG0);
		deleteFx_ringtremSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(34.0f);
		fHslider1 = FAUSTFLOAT(5e+03f);
		fHslider2 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec3[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec4[l4] = 0;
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
	virtual Fx_ringtrem* clone() {
		return new Fx_ringtrem();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider0, FAUSTFLOAT(34.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.999f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(5e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.5f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow5 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider1), 1.5676547f)));
		float fSlow6 = fSlow5 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow5 + 1.0f));
		float fSlow7 = 2.0f * fSlow6;
		float fSlow8 = float(fHslider2);
		float fSlow9 = 1.5f * fSlow8;
		float fSlow10 = 0.5f * (1.0f - fSlow8);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow4 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(input0[i0]) + float(input1[i0]);
			float fTemp3 = 0.5f * fTemp2 * ftbl0Fx_ringtremSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow7 * fTemp3;
			float fRec1 = fRec0[1] + fSlow6 * fTemp3;
			float fTemp4 = fSlow10 * fTemp2 + fSlow9 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			iVec0[1] = iVec0[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFx_ringtrem()    { return new Fx_ringtrem(); }

class Fx_split : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec5[2];
	float fRec6[2];
	float fRec1[2];
	float fRec2[2];
	int IOTA0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fRec0[131072];
	FAUSTFLOAT fHslider3;
	float fRec10[2];
	float fRec11[2];
	float fRec9[131072];
	FAUSTFLOAT fHslider4;
 public:
	Fx_split() {}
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
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(6e+02f);
		fHslider1 = FAUSTFLOAT(0.19f);
		fHslider2 = FAUSTFLOAT(0.45f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec5[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec6[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
		}
		IOTA0 = 0;
		for (int l4 = 0; l4 < 131072; l4 = l4 + 1) {
			fRec0[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec10[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec11[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 131072; l7 = l7 + 1) {
			fRec9[l7] = 0.0f;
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
	virtual Fx_split* clone() {
		return new Fx_split();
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
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Low time", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00145f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider2, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.93f), FAUSTFLOAT(0.00093f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("High time", &fHslider1, FAUSTFLOAT(0.19f), FAUSTFLOAT(0.03f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00097f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Level", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0012f));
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
		float fSlow5 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider1), 1.31e+05f));
		int iSlow6 = int(std::min<float>(131073.0f, fSlow5));
		int iSlow7 = std::min<int>(131073, std::max<int>(0, iSlow6 + 1));
		int iSlow8 = iSlow7 + 1;
		float fSlow9 = std::floor(fSlow5);
		float fSlow10 = fSlow5 - fSlow9;
		int iSlow11 = std::min<int>(131073, std::max<int>(0, iSlow6));
		int iSlow12 = iSlow11 + 1;
		float fSlow13 = fSlow9 + (1.0f - fSlow5);
		float fSlow14 = float(fHslider2);
		float fSlow15 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider3), 1.31e+05f));
		int iSlow16 = int(std::min<float>(131073.0f, fSlow15));
		int iSlow17 = std::min<int>(131073, std::max<int>(0, iSlow16 + 1));
		int iSlow18 = iSlow17 + 1;
		float fSlow19 = std::floor(fSlow15);
		float fSlow20 = fSlow15 - fSlow19;
		int iSlow21 = std::min<int>(131073, std::max<int>(0, iSlow16));
		int iSlow22 = iSlow21 + 1;
		float fSlow23 = fSlow19 + (1.0f - fSlow15);
		float fSlow24 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = 0.5f * (fTemp1 + fTemp0);
			float fTemp3 = fTemp2 - (fSlow1 * fRec5[1] + fRec6[1]);
			fRec5[0] = fRec5[1] + fSlow3 * fTemp3;
			float fTemp4 = fRec5[1] + fSlow2 * fTemp3;
			fRec6[0] = fRec6[1] + fSlow4 * fTemp4;
			float fRec7 = fTemp4;
			float fRec8 = fRec6[1] + fSlow0 * fTemp4;
			float fTemp5 = fRec8 + 1.4142135f * fRec7;
			float fTemp6 = fTemp2 - (fTemp5 + fSlow1 * fRec1[1] + fRec2[1]);
			fRec1[0] = fRec1[1] + fSlow3 * fTemp6;
			float fTemp7 = fRec1[1] + fSlow2 * fTemp6;
			fRec2[0] = fRec2[1] + fSlow4 * fTemp7;
			float fRec3 = fTemp7;
			float fRec4 = fRec2[1] + fSlow0 * fTemp7;
			fRec0[IOTA0 & 131071] = fTemp2 + fSlow14 * (fSlow13 * fRec0[(IOTA0 - iSlow12) & 131071] + fSlow10 * fRec0[(IOTA0 - iSlow8) & 131071]) - (1.4142135f * (fRec7 + fRec3) + fRec8 + fRec4);
			float fTemp8 = fSlow13 * fRec0[(IOTA0 - iSlow11) & 131071] + fSlow10 * fRec0[(IOTA0 - iSlow7) & 131071];
			float fTemp9 = fRec8 - (fSlow1 * fRec10[1] + fRec11[1]);
			fRec10[0] = fRec10[1] + fSlow3 * fTemp9;
			float fTemp10 = fRec10[1] + fSlow2 * fTemp9;
			fRec11[0] = fRec11[1] + fSlow4 * fTemp10;
			float fRec12 = fRec11[1] + fSlow0 * fTemp10;
			fRec9[IOTA0 & 131071] = fRec12 + fSlow14 * (fSlow23 * fRec9[(IOTA0 - iSlow22) & 131071] + fSlow20 * fRec9[(IOTA0 - iSlow18) & 131071]);
			float fTemp11 = fSlow23 * fRec9[(IOTA0 - iSlow21) & 131071] + fSlow20 * fRec9[(IOTA0 - iSlow17) & 131071];
			output0[i0] = FAUSTFLOAT(fTemp1 + fSlow24 * (0.8f * fTemp11 + 0.35f * fTemp8));
			output1[i0] = FAUSTFLOAT(fTemp0 + fSlow24 * (0.35f * fTemp11 + 0.8f * fTemp8));
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			IOTA0 = IOTA0 + 1;
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
		}
	}
};
dsp* makeFx_split()    { return new Fx_split(); }

class Fx_wahechoSIG0 {
  private:
	int iVec1[2];
	int iRec4[2];
  public:
	int getNumInputsFx_wahechoSIG0() {
		return 0;
	}
	int getNumOutputsFx_wahechoSIG0() {
		return 1;
	}
	void instanceInitFx_wahechoSIG0(int sample_rate) {
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec4[l2] = 0;
		}
	}
	void fillFx_wahechoSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec4[0] = (iVec1[1] + iRec4[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec4[0]));
			iVec1[1] = iVec1[0];
			iRec4[1] = iRec4[0];
		}
	}
};
static Fx_wahechoSIG0* newFx_wahechoSIG0() { return (Fx_wahechoSIG0*)new Fx_wahechoSIG0(); }
static void deleteFx_wahechoSIG0(Fx_wahechoSIG0* dsp) { delete dsp; }
static float ftbl0Fx_wahechoSIG0[65536];
class Fx_wahecho : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec5[2];
	int iRec6[2];
	float fConst2;
	FAUSTFLOAT fHslider1;
	int IOTA0;
	FAUSTFLOAT fHslider2;
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider3;
	float fRec0[131072];
	FAUSTFLOAT fHslider4;
 public:
	Fx_wahecho() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fx_wahechoSIG0* sig0 = newFx_wahechoSIG0();
		sig0->instanceInitFx_wahechoSIG0(sample_rate);
		sig0->fillFx_wahechoSIG0(65536, ftbl0Fx_wahechoSIG0);
		deleteFx_wahechoSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 1099.5574f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.35f);
		fHslider1 = FAUSTFLOAT(1.6f);
		fHslider2 = FAUSTFLOAT(0.36f);
		fHslider3 = FAUSTFLOAT(0.6f);
		fHslider4 = FAUSTFLOAT(0.9f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec5[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec6[l4] = 0;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 131072; l7 = l7 + 1) {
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
	virtual Fx_wahecho* clone() {
		return new Fx_wahecho();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider2, FAUSTFLOAT(0.36f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.4f), FAUSTFLOAT(0.00135f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.92f), FAUSTFLOAT(0.00092f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Sway", &fHslider0, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.03f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00497f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Bite", &fHslider1, FAUSTFLOAT(1.6f), FAUSTFLOAT(0.7f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0043f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Level", &fHslider4, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.6f), FAUSTFLOAT(0.0016f));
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
		float fSlow5 = 1.0f / float(fHslider1);
		float fSlow6 = std::max<float>(std::fabs(fSlow5), 1.0f);
		float fSlow7 = 1.0f / fSlow6;
		float fSlow8 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider2), 1.31e+05f));
		int iSlow9 = int(std::min<float>(131073.0f, fSlow8));
		int iSlow10 = std::min<int>(131073, std::max<int>(0, iSlow9 + 1));
		int iSlow11 = iSlow10 + 1;
		float fSlow12 = std::floor(fSlow8);
		float fSlow13 = fSlow8 - fSlow12;
		int iSlow14 = std::min<int>(131073, std::max<int>(0, iSlow9));
		int iSlow15 = iSlow14 + 1;
		float fSlow16 = fSlow12 + (1.0f - fSlow8);
		float fSlow17 = 1.05f / fSlow6;
		float fSlow18 = float(fHslider3);
		float fSlow19 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			iVec0[0] = 1;
			int iTemp2 = 1 - iVec0[1];
			int iTemp3 = iSlow3 + iRec6[1];
			iRec5[0] = ((iTemp2) ? 0 : (iSlow4 + iRec5[1] + (iTemp3 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp2) ? 0 : iTemp3 & 16777215);
			float fTemp4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * std::pow(6.0f, 0.5f * (ftbl0Fx_wahechoSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec5[0] >> 6)), 65535))] + 1.0f)), 1.5676547f)));
			float fTemp5 = fRec1[1] + fSlow6 * fTemp4 * (fSlow16 * fRec0[(IOTA0 - iSlow15) & 131071] + fSlow13 * fRec0[(IOTA0 - iSlow11) & 131071] - fSlow7 * (fSlow5 * fRec1[1] + fSlow7 * (fSlow6 * fTemp4 * fRec1[1] + fRec2[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp4 * (fSlow5 + fTemp4) + 1.0f));
			fRec1[0] = 2.0f * fTemp5 - fRec1[1];
			fRec2[0] = 2.0f * (fRec2[1] + fSlow6 * fTemp4 * fTemp5) - fRec2[1];
			float fRec3 = fSlow17 * fTemp5;
			fRec0[IOTA0 & 131071] = fSlow18 * fRec3 + 0.5f * (fTemp1 + fTemp0);
			float fTemp6 = fSlow19 * (fSlow16 * fRec0[(IOTA0 - iSlow14) & 131071] + fSlow13 * fRec0[(IOTA0 - iSlow10) & 131071]);
			output0[i0] = FAUSTFLOAT(fTemp1 + fTemp6);
			output1[i0] = FAUSTFLOAT(fTemp0 + fTemp6);
			iVec0[1] = iVec0[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFx_wahecho()    { return new Fx_wahecho(); }

static float Fx_spray_faustpower8_f(float value) {
	return value * value * value * value * value * value * value * value;
}
static float Fx_spray_faustpower7_f(float value) {
	return value * value * value * value * value * value * value;
}
static float Fx_spray_faustpower6_f(float value) {
	return value * value * value * value * value * value;
}
static float Fx_spray_faustpower5_f(float value) {
	return value * value * value * value * value;
}
static float Fx_spray_faustpower4_f(float value) {
	return value * value * value * value;
}
static float Fx_spray_faustpower3_f(float value) {
	return value * value * value;
}
static float Fx_spray_faustpower2_f(float value) {
	return value * value;
}
class Fx_spray : public dsp {
 private:
	int IOTA0;
	float fVec0[131072];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
 public:
	Fx_spray() {}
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
		fHslider0 = FAUSTFLOAT(0.78f);
		fHslider1 = FAUSTFLOAT(0.42f);
		fHslider2 = FAUSTFLOAT(0.78f);
		fHslider3 = FAUSTFLOAT(0.7f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 131072; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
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
	virtual Fx_spray* clone() {
		return new Fx_spray();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Throw", &fHslider1, FAUSTFLOAT(0.42f), FAUSTFLOAT(0.08f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.00072f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Fade", &fHslider2, FAUSTFLOAT(0.78f), FAUSTFLOAT(0.3f), FAUSTFLOAT(0.97f), FAUSTFLOAT(0.00067f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0012f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Bounce", &fHslider0, FAUSTFLOAT(0.78f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.93f), FAUSTFLOAT(0.00043f));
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
		float fSlow3 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow2 * (1.0f - std::pow(fSlow0, 9.0f)) / fSlow1), 1.31e+05f));
		int iSlow4 = int(std::min<float>(131073.0f, fSlow3));
		int iSlow5 = std::min<int>(131073, std::max<int>(0, iSlow4 + 1));
		float fSlow6 = std::floor(fSlow3);
		float fSlow7 = fSlow3 - fSlow6;
		int iSlow8 = std::min<int>(131073, std::max<int>(0, iSlow4));
		float fSlow9 = fSlow6 + (1.0f - fSlow3);
		float fSlow10 = float(fHslider2);
		float fSlow11 = Fx_spray_faustpower8_f(fSlow10);
		float fSlow12 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow2 * (1.0f - Fx_spray_faustpower7_f(fSlow0)) / fSlow1), 1.31e+05f));
		int iSlow13 = int(std::min<float>(131073.0f, fSlow12));
		int iSlow14 = std::min<int>(131073, std::max<int>(0, iSlow13 + 1));
		float fSlow15 = std::floor(fSlow12);
		float fSlow16 = fSlow12 - fSlow15;
		int iSlow17 = std::min<int>(131073, std::max<int>(0, iSlow13));
		float fSlow18 = fSlow15 + (1.0f - fSlow12);
		float fSlow19 = Fx_spray_faustpower6_f(fSlow10);
		float fSlow20 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow2 * (1.0f - Fx_spray_faustpower5_f(fSlow0)) / fSlow1), 1.31e+05f));
		int iSlow21 = int(std::min<float>(131073.0f, fSlow20));
		int iSlow22 = std::min<int>(131073, std::max<int>(0, iSlow21 + 1));
		float fSlow23 = std::floor(fSlow20);
		float fSlow24 = fSlow20 - fSlow23;
		int iSlow25 = std::min<int>(131073, std::max<int>(0, iSlow21));
		float fSlow26 = fSlow23 + (1.0f - fSlow20);
		float fSlow27 = Fx_spray_faustpower4_f(fSlow10);
		float fSlow28 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow2 * (1.0f - Fx_spray_faustpower3_f(fSlow0)) / fSlow1), 1.31e+05f));
		int iSlow29 = int(std::min<float>(131073.0f, fSlow28));
		int iSlow30 = std::min<int>(131073, std::max<int>(0, iSlow29 + 1));
		float fSlow31 = std::floor(fSlow28);
		float fSlow32 = fSlow28 - fSlow31;
		int iSlow33 = std::min<int>(131073, std::max<int>(0, iSlow29));
		float fSlow34 = fSlow31 + (1.0f - fSlow28);
		float fSlow35 = Fx_spray_faustpower2_f(fSlow10);
		float fSlow36 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow2, 1.31e+05f));
		int iSlow37 = int(std::min<float>(131073.0f, fSlow36));
		int iSlow38 = std::min<int>(131073, std::max<int>(0, iSlow37 + 1));
		float fSlow39 = std::floor(fSlow36);
		float fSlow40 = fSlow36 - fSlow39;
		int iSlow41 = std::min<int>(131073, std::max<int>(0, iSlow37));
		float fSlow42 = fSlow39 + (1.0f - fSlow36);
		float fSlow43 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow2 * (1.0f - Fx_spray_faustpower8_f(fSlow0)) / fSlow1), 1.31e+05f));
		int iSlow44 = int(std::min<float>(131073.0f, fSlow43));
		int iSlow45 = std::min<int>(131073, std::max<int>(0, iSlow44 + 1));
		float fSlow46 = std::floor(fSlow43);
		float fSlow47 = fSlow43 - fSlow46;
		int iSlow48 = std::min<int>(131073, std::max<int>(0, iSlow44));
		float fSlow49 = fSlow46 + (1.0f - fSlow43);
		float fSlow50 = Fx_spray_faustpower7_f(fSlow10);
		float fSlow51 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow2 * (1.0f - Fx_spray_faustpower6_f(fSlow0)) / fSlow1), 1.31e+05f));
		int iSlow52 = int(std::min<float>(131073.0f, fSlow51));
		int iSlow53 = std::min<int>(131073, std::max<int>(0, iSlow52 + 1));
		float fSlow54 = std::floor(fSlow51);
		float fSlow55 = fSlow51 - fSlow54;
		int iSlow56 = std::min<int>(131073, std::max<int>(0, iSlow52));
		float fSlow57 = fSlow54 + (1.0f - fSlow51);
		float fSlow58 = Fx_spray_faustpower5_f(fSlow10);
		float fSlow59 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow2 * (1.0f - Fx_spray_faustpower4_f(fSlow0)) / fSlow1), 1.31e+05f));
		int iSlow60 = int(std::min<float>(131073.0f, fSlow59));
		int iSlow61 = std::min<int>(131073, std::max<int>(0, iSlow60 + 1));
		float fSlow62 = std::floor(fSlow59);
		float fSlow63 = fSlow59 - fSlow62;
		int iSlow64 = std::min<int>(131073, std::max<int>(0, iSlow60));
		float fSlow65 = fSlow62 + (1.0f - fSlow59);
		float fSlow66 = Fx_spray_faustpower3_f(fSlow10);
		float fSlow67 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow2 * (1.0f - Fx_spray_faustpower2_f(fSlow0)) / fSlow1), 1.31e+05f));
		int iSlow68 = int(std::min<float>(131073.0f, fSlow67));
		int iSlow69 = std::min<int>(131073, std::max<int>(0, iSlow68 + 1));
		float fSlow70 = std::floor(fSlow67);
		float fSlow71 = fSlow67 - fSlow70;
		int iSlow72 = std::min<int>(131073, std::max<int>(0, iSlow68));
		float fSlow73 = fSlow70 + (1.0f - fSlow67);
		float fSlow74 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = fTemp1 + fTemp0;
			fVec0[IOTA0 & 131071] = fTemp2;
			float fTemp3 = fSlow42 * fVec0[(IOTA0 - iSlow41) & 131071] + fSlow40 * fVec0[(IOTA0 - iSlow38) & 131071] + fSlow35 * (fSlow34 * fVec0[(IOTA0 - iSlow33) & 131071] + fSlow32 * fVec0[(IOTA0 - iSlow30) & 131071]) + fSlow27 * (fSlow26 * fVec0[(IOTA0 - iSlow25) & 131071] + fSlow24 * fVec0[(IOTA0 - iSlow22) & 131071]) + fSlow19 * (fSlow18 * fVec0[(IOTA0 - iSlow17) & 131071] + fSlow16 * fVec0[(IOTA0 - iSlow14) & 131071]) + fSlow11 * (fSlow9 * fVec0[(IOTA0 - iSlow8) & 131071] + fSlow7 * fVec0[(IOTA0 - iSlow5) & 131071]);
			float fTemp4 = fSlow10 * (fSlow73 * fVec0[(IOTA0 - iSlow72) & 131071] + fSlow71 * fVec0[(IOTA0 - iSlow69) & 131071]) + fSlow66 * (fSlow65 * fVec0[(IOTA0 - iSlow64) & 131071] + fSlow63 * fVec0[(IOTA0 - iSlow61) & 131071]) + fSlow58 * (fSlow57 * fVec0[(IOTA0 - iSlow56) & 131071] + fSlow55 * fVec0[(IOTA0 - iSlow53) & 131071]) + fSlow50 * (fSlow49 * fVec0[(IOTA0 - iSlow48) & 131071] + fSlow47 * fVec0[(IOTA0 - iSlow45) & 131071]);
			output0[i0] = FAUSTFLOAT(fTemp1 + fSlow74 * (0.15f * fTemp4 + 0.5f * fTemp3));
			output1[i0] = FAUSTFLOAT(fTemp0 + fSlow74 * (0.5f * fTemp4 + 0.15f * fTemp3));
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFx_spray()    { return new Fx_spray(); }

class Fx_fifthecho : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec3[2];
	float fConst2;
	int IOTA0;
	FAUSTFLOAT fHslider1;
	float fVec0[131072];
	float fConst4;
	float fConst5;
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	float fRec0[131072];
	FAUSTFLOAT fHslider3;
	float fVec1[4096];
	int iConst10;
	float fConst12;
	int iConst13;
	float fConst14;
 public:
	Fx_fifthecho() {}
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
		fConst1 = float(int(0.06f * fConst0));
		fConst2 = 1.0f / float(int(0.03f * fConst0));
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(15707.963f / fConst0, 1.5676547f)));
		fConst4 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = 2.0f * fConst4;
		float fConst6 = 0.5f * fConst0;
		int iConst7 = int(fConst6) + 1;
		float fConst8 = std::max<float>(0.0f, std::min<float>(0.013f * fConst0, fConst6 + -2.0f));
		int iConst9 = int(std::min<float>(float(iConst7), fConst8));
		iConst10 = std::min<int>(iConst7, std::max<int>(0, iConst9));
		float fConst11 = std::floor(fConst8);
		fConst12 = fConst11 + (1.0f - fConst8);
		iConst13 = std::min<int>(iConst7, std::max<int>(0, iConst9 + 1));
		fConst14 = fConst8 - fConst11;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(7.0f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fHslider3 = FAUSTFLOAT(0.6f);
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
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fRec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 4096; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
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
	virtual Fx_fifthecho* clone() {
		return new Fx_fifthecho();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.4f), FAUSTFLOAT(0.0013f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.85f), FAUSTFLOAT(0.00085f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Step", &fHslider0, FAUSTFLOAT(7.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0012f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(2.0f, 0.083333336f * float(fHslider0));
		float fSlow1 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider1), 1.31e+05f));
		int iSlow2 = int(std::min<float>(131073.0f, fSlow1));
		int iSlow3 = std::min<int>(131073, std::max<int>(0, iSlow2 + 1));
		int iSlow4 = iSlow3 + 1;
		float fSlow5 = std::floor(fSlow1);
		float fSlow6 = fSlow1 - fSlow5;
		int iSlow7 = std::min<int>(131073, std::max<int>(0, iSlow2));
		int iSlow8 = iSlow7 + 1;
		float fSlow9 = fSlow5 + (1.0f - fSlow1);
		float fSlow10 = float(fHslider2);
		float fSlow11 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			fRec3[0] = std::fmod(fConst1 + (fRec3[1] + 1.0f - fSlow0), fConst1);
			float fTemp2 = std::min<float>(fConst2 * fRec3[0], 1.0f);
			float fTemp3 = fSlow9 * fRec0[(IOTA0 - iSlow8) & 131071] + fSlow6 * fRec0[(IOTA0 - iSlow4) & 131071];
			fVec0[IOTA0 & 131071] = fTemp3;
			float fTemp4 = std::max<float>(0.0f, fConst1 + fRec3[0]);
			int iTemp5 = int(std::min<float>(65537.0f, fTemp4));
			float fTemp6 = std::floor(fTemp4);
			float fTemp7 = std::max<float>(0.0f, fRec3[0]);
			int iTemp8 = int(std::min<float>(65537.0f, fTemp7));
			float fTemp9 = std::floor(fTemp7);
			float fTemp10 = (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp8))) & 131071] * (fTemp9 + (1.0f - fTemp7)) + (fTemp7 - fTemp9) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp8 + 1))) & 131071]) * fTemp2 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp5))) & 131071] * (fTemp6 + (1.0f - fTemp4)) + (fTemp4 - fTemp6) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp5 + 1))) & 131071]) * (1.0f - fTemp2) - fRec1[1];
			fRec1[0] = fRec1[1] + fConst5 * fTemp10;
			float fRec2 = fRec1[1] + fConst4 * fTemp10;
			fRec0[IOTA0 & 131071] = fSlow10 * fRec2 + 0.5f * (fTemp1 + fTemp0);
			float fTemp11 = fSlow11 * (fSlow9 * fRec0[(IOTA0 - iSlow7) & 131071] + fSlow6 * fRec0[(IOTA0 - iSlow3) & 131071]);
			fVec1[IOTA0 & 4095] = fTemp11;
			output0[i0] = FAUSTFLOAT(fTemp1 + fTemp11);
			output1[i0] = FAUSTFLOAT(fConst14 * fVec1[(IOTA0 - iConst13) & 4095] + fTemp0 + fConst12 * fVec1[(IOTA0 - iConst10) & 4095]);
			fRec3[1] = fRec3[0];
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFx_fifthecho()    { return new Fx_fifthecho(); }

class Fx_well : public dsp {
 private:
	int IOTA0;
	int fSampleRate;
	float fConst0;
	int iConst2;
	float fConst3;
	FAUSTFLOAT fHslider0;
	float fConst4;
	float fConst5;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst6;
	float fRec3[2];
	float fRec2[16384];
	float fConst7;
	float fRec6[2];
	float fRec5[16384];
	float fConst8;
	float fRec9[2];
	float fRec8[8192];
	float fRec12[2];
	float fRec11[8192];
	float fVec0[1024];
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	float fVec1[2048];
	float fRec14[2];
 public:
	Fx_well() {}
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
		fConst4 = 2.52f * fConst0;
		fConst5 = fConst1 + -2.0f;
		fConst6 = 3.1415927f / fConst0;
		fConst7 = 2.0f * fConst0;
		fConst8 = 1.498f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(98.0f);
		fHslider1 = FAUSTFLOAT(0.93f);
		fHslider2 = FAUSTFLOAT(3.5e+03f);
		fHslider3 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 16384; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec6[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 16384; l3 = l3 + 1) {
			fRec5[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec9[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 8192; l5 = l5 + 1) {
			fRec8[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec12[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 8192; l7 = l7 + 1) {
			fRec11[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 1024; l8 = l8 + 1) {
			fVec0[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec0[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2048; l10 = l10 + 1) {
			fVec1[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec14[l11] = 0.0f;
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
	virtual Fx_well* clone() {
		return new Fx_well();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Damp", &fHslider2, FAUSTFLOAT(3.5e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.5f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Note", &fHslider0, FAUSTFLOAT(98.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(0.26f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(0.93f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.985f), FAUSTFLOAT(0.000485f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::max<float>(0.0f, std::min<float>(fConst4 / fSlow0, fConst5));
		int iSlow2 = int(std::min<float>(fConst3, fSlow1));
		int iSlow3 = std::min<int>(iConst2, std::max<int>(0, iSlow2 + 1)) + 1;
		float fSlow4 = std::floor(fSlow1);
		float fSlow5 = fSlow1 - fSlow4;
		int iSlow6 = std::min<int>(iConst2, std::max<int>(0, iSlow2)) + 1;
		float fSlow7 = fSlow4 + (1.0f - fSlow1);
		float fSlow8 = float(fHslider1);
		float fSlow9 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * float(fHslider2), 1.5676547f)));
		float fSlow10 = fSlow9 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow9 + 1.0f));
		float fSlow11 = 2.0f * fSlow10;
		float fSlow12 = std::max<float>(0.0f, std::min<float>(fConst7 / fSlow0, fConst5));
		int iSlow13 = int(std::min<float>(fConst3, fSlow12));
		int iSlow14 = std::min<int>(iConst2, std::max<int>(0, iSlow13 + 1)) + 1;
		float fSlow15 = std::floor(fSlow12);
		float fSlow16 = fSlow12 - fSlow15;
		int iSlow17 = std::min<int>(iConst2, std::max<int>(0, iSlow13)) + 1;
		float fSlow18 = fSlow15 + (1.0f - fSlow12);
		float fSlow19 = std::max<float>(0.0f, std::min<float>(fConst8 / fSlow0, fConst5));
		int iSlow20 = int(std::min<float>(fConst3, fSlow19));
		int iSlow21 = std::min<int>(iConst2, std::max<int>(0, iSlow20 + 1)) + 1;
		float fSlow22 = std::floor(fSlow19);
		float fSlow23 = fSlow19 - fSlow22;
		int iSlow24 = std::min<int>(iConst2, std::max<int>(0, iSlow20)) + 1;
		float fSlow25 = fSlow22 + (1.0f - fSlow19);
		float fSlow26 = std::max<float>(0.0f, std::min<float>(fConst0 / fSlow0, fConst5));
		int iSlow27 = int(std::min<float>(fConst3, fSlow26));
		int iSlow28 = std::min<int>(iConst2, std::max<int>(0, iSlow27 + 1)) + 1;
		float fSlow29 = std::floor(fSlow26);
		float fSlow30 = fSlow26 - fSlow29;
		int iSlow31 = std::min<int>(iConst2, std::max<int>(0, iSlow27)) + 1;
		float fSlow32 = fSlow29 + (1.0f - fSlow26);
		float fSlow33 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = 0.5f * (fTemp1 + fTemp0);
			float fTemp3 = fTemp2 + fSlow8 * (fSlow7 * fRec2[(IOTA0 - iSlow6) & 16383] + fSlow5 * fRec2[(IOTA0 - iSlow3) & 16383]) - fRec3[1];
			fRec3[0] = fRec3[1] + fSlow11 * fTemp3;
			float fRec4 = fRec3[1] + fSlow10 * fTemp3;
			fRec2[IOTA0 & 16383] = fRec4;
			float fTemp4 = fTemp2 + fSlow8 * (fSlow18 * fRec5[(IOTA0 - iSlow17) & 16383] + fSlow16 * fRec5[(IOTA0 - iSlow14) & 16383]) - fRec6[1];
			fRec6[0] = fRec6[1] + fSlow11 * fTemp4;
			float fRec7 = fRec6[1] + fSlow10 * fTemp4;
			fRec5[IOTA0 & 16383] = fRec7;
			float fTemp5 = fTemp2 + fSlow8 * (fSlow25 * fRec8[(IOTA0 - iSlow24) & 8191] + fSlow23 * fRec8[(IOTA0 - iSlow21) & 8191]) - fRec9[1];
			fRec9[0] = fRec9[1] + fSlow11 * fTemp5;
			float fRec10 = fRec9[1] + fSlow10 * fTemp5;
			fRec8[IOTA0 & 8191] = fRec10;
			float fTemp6 = fSlow8 * (fSlow32 * fRec11[(IOTA0 - iSlow31) & 8191] + fSlow30 * fRec11[(IOTA0 - iSlow28) & 8191]) + fTemp2 - fRec12[1];
			fRec12[0] = fRec12[1] + fSlow11 * fTemp6;
			float fRec13 = fRec12[1] + fSlow10 * fTemp6;
			fRec11[IOTA0 & 8191] = fRec13;
			float fTemp7 = 0.16f * (fRec11[IOTA0 & 8191] + fRec8[IOTA0 & 8191] + fRec5[IOTA0 & 16383] + fRec2[IOTA0 & 16383]);
			float fTemp8 = fTemp7 - 0.6f * fRec0[1];
			fVec0[IOTA0 & 1023] = fTemp8;
			fRec0[0] = fVec0[(IOTA0 - 1012) & 1023];
			float fRec1 = 0.6f * fTemp8;
			output0[i0] = FAUSTFLOAT(fTemp1 + fSlow33 * (fRec1 + fRec0[1]));
			float fTemp9 = fTemp7 - 0.6f * fRec14[1];
			fVec1[IOTA0 & 2047] = fTemp9;
			fRec14[0] = fVec1[(IOTA0 - 1360) & 2047];
			float fRec15 = 0.6f * fTemp9;
			output1[i0] = FAUSTFLOAT(fTemp0 + fSlow33 * (fRec15 + fRec14[1]));
			IOTA0 = IOTA0 + 1;
			fRec3[1] = fRec3[0];
			fRec6[1] = fRec6[0];
			fRec9[1] = fRec9[0];
			fRec12[1] = fRec12[0];
			fRec0[1] = fRec0[0];
			fRec14[1] = fRec14[0];
		}
	}
};
dsp* makeFx_well()    { return new Fx_well(); }

class Fx_tiles : public dsp {
 private:
	int IOTA0;
	float fVec0[512];
	int fSampleRate;
	int iConst3;
	float fConst5;
	int iConst6;
	float fConst7;
	float fRec12[2];
	float fVec1[1024];
	int iConst10;
	float fConst12;
	int iConst13;
	float fConst14;
	FAUSTFLOAT fHslider0;
	float fConst15;
	float fRec10[2];
	FAUSTFLOAT fHslider1;
	float fVec2[1024];
	int iConst18;
	float fConst20;
	int iConst21;
	float fConst22;
	float fRec16[2];
	float fVec3[2048];
	int iConst25;
	float fConst27;
	int iConst28;
	float fConst29;
	float fRec14[2];
	float fVec4[1024];
	int iConst32;
	float fConst34;
	int iConst35;
	float fConst36;
	float fRec20[2];
	float fVec5[2048];
	int iConst39;
	float fConst41;
	int iConst42;
	float fConst43;
	float fRec18[2];
	float fVec6[256];
	int iConst46;
	float fConst48;
	int iConst49;
	float fConst50;
	float fRec24[2];
	float fVec7[1024];
	int iConst53;
	float fConst55;
	int iConst56;
	float fConst57;
	float fRec22[2];
	float fVec8[2048];
	int iConst60;
	float fConst62;
	int iConst63;
	float fConst64;
	float fRec28[2];
	float fVec9[4096];
	int iConst67;
	float fConst69;
	int iConst70;
	float fConst71;
	float fRec26[2];
	float fVec10[2048];
	int iConst74;
	float fConst76;
	int iConst77;
	float fConst78;
	float fRec32[2];
	float fVec11[2048];
	int iConst81;
	float fConst83;
	int iConst84;
	float fConst85;
	float fRec30[2];
	float fVec12[1024];
	int iConst88;
	float fConst90;
	int iConst91;
	float fConst92;
	float fRec36[2];
	float fVec13[2048];
	int iConst95;
	float fConst97;
	int iConst98;
	float fConst99;
	float fRec34[2];
	float fVec14[2048];
	int iConst102;
	float fConst104;
	int iConst105;
	float fConst106;
	float fRec40[2];
	float fVec15[4096];
	int iConst109;
	float fConst111;
	int iConst112;
	float fConst113;
	float fRec38[2];
	float fRec2[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	float fConst115;
	float fConst116;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	float fRec42[2];
 public:
	Fx_tiles() {}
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
		float fConst1 = std::max<float>(0.0f, 0.001875f * fConst0 + -1.0f);
		int iConst2 = int(std::min<float>(4097.0f, fConst1));
		iConst3 = std::min<int>(4097, std::max<int>(0, iConst2 + 1));
		float fConst4 = std::floor(fConst1);
		fConst5 = fConst1 - fConst4;
		iConst6 = std::min<int>(4097, std::max<int>(0, iConst2));
		fConst7 = fConst4 + (1.0f - fConst1);
		float fConst8 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.005007489f * fConst0));
		int iConst9 = int(std::min<float>(65537.0f, fConst8));
		iConst10 = std::min<int>(65537, std::max<int>(0, iConst9 + 1));
		float fConst11 = std::floor(fConst8);
		fConst12 = fConst8 - fConst11;
		iConst13 = std::min<int>(65537, std::max<int>(0, iConst9));
		fConst14 = fConst11 + (1.0f - fConst8);
		fConst15 = 3.1415927f / fConst0;
		float fConst16 = std::max<float>(0.0f, 0.0029791666f * fConst0 + -1.0f);
		int iConst17 = int(std::min<float>(4097.0f, fConst16));
		iConst18 = std::min<int>(4097, std::max<int>(0, iConst17 + 1));
		float fConst19 = std::floor(fConst16);
		fConst20 = fConst16 - fConst19;
		iConst21 = std::min<int>(4097, std::max<int>(0, iConst17));
		fConst22 = fConst19 + (1.0f - fConst16);
		float fConst23 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.0057928427f * fConst0));
		int iConst24 = int(std::min<float>(65537.0f, fConst23));
		iConst25 = std::min<int>(65537, std::max<int>(0, iConst24 + 1));
		float fConst26 = std::floor(fConst23);
		fConst27 = fConst23 - fConst26;
		iConst28 = std::min<int>(65537, std::max<int>(0, iConst24));
		fConst29 = fConst26 + (1.0f - fConst23);
		float fConst30 = std::max<float>(0.0f, 0.0051875f * fConst0 + -1.0f);
		int iConst31 = int(std::min<float>(4097.0f, fConst30));
		iConst32 = std::min<int>(4097, std::max<int>(0, iConst31 + 1));
		float fConst33 = std::floor(fConst30);
		fConst34 = fConst30 - fConst33;
		iConst35 = std::min<int>(4097, std::max<int>(0, iConst31));
		fConst36 = fConst33 + (1.0f - fConst30);
		float fConst37 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.007985571f * fConst0));
		int iConst38 = int(std::min<float>(65537.0f, fConst37));
		iConst39 = std::min<int>(65537, std::max<int>(0, iConst38 + 1));
		float fConst40 = std::floor(fConst37);
		fConst41 = fConst37 - fConst40;
		iConst42 = std::min<int>(65537, std::max<int>(0, iConst38));
		fConst43 = fConst40 + (1.0f - fConst37);
		float fConst44 = std::max<float>(0.0f, 0.00077083334f * fConst0 + -1.0f);
		int iConst45 = int(std::min<float>(4097.0f, fConst44));
		iConst46 = std::min<int>(4097, std::max<int>(0, iConst45 + 1));
		float fConst47 = std::floor(fConst44);
		fConst48 = fConst44 - fConst47;
		iConst49 = std::min<int>(4097, std::max<int>(0, iConst45));
		fConst50 = fConst47 + (1.0f - fConst44);
		float fConst51 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.004202f * fConst0));
		int iConst52 = int(std::min<float>(65537.0f, fConst51));
		iConst53 = std::min<int>(65537, std::max<int>(0, iConst52 + 1));
		float fConst54 = std::floor(fConst51);
		fConst55 = fConst51 - fConst54;
		iConst56 = std::min<int>(65537, std::max<int>(0, iConst52));
		fConst57 = fConst54 + (1.0f - fConst51);
		float fConst58 = std::max<float>(0.0f, 0.0073958333f * fConst0 + -1.0f);
		int iConst59 = int(std::min<float>(4097.0f, fConst58));
		iConst60 = std::min<int>(4097, std::max<int>(0, iConst59 + 1));
		float fConst61 = std::floor(fConst58);
		fConst62 = fConst58 - fConst61;
		iConst63 = std::min<int>(4097, std::max<int>(0, iConst59));
		fConst64 = fConst61 + (1.0f - fConst58);
		float fConst65 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.0110077625f * fConst0));
		int iConst66 = int(std::min<float>(65537.0f, fConst65));
		iConst67 = std::min<int>(65537, std::max<int>(0, iConst66 + 1));
		float fConst68 = std::floor(fConst65);
		fConst69 = fConst65 - fConst68;
		iConst70 = std::min<int>(65537, std::max<int>(0, iConst66));
		fConst71 = fConst68 + (1.0f - fConst65);
		float fConst72 = std::max<float>(0.0f, 0.0062916665f * fConst0 + -1.0f);
		int iConst73 = int(std::min<float>(4097.0f, fConst72));
		iConst74 = std::min<int>(4097, std::max<int>(0, iConst73 + 1));
		float fConst75 = std::floor(fConst72);
		fConst76 = fConst72 - fConst75;
		iConst77 = std::min<int>(4097, std::max<int>(0, iConst73));
		fConst78 = fConst75 + (1.0f - fConst72);
		float fConst79 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.009237541f * fConst0));
		int iConst80 = int(std::min<float>(65537.0f, fConst79));
		iConst81 = std::min<int>(65537, std::max<int>(0, iConst80 + 1));
		float fConst82 = std::floor(fConst79);
		fConst83 = fConst79 - fConst82;
		iConst84 = std::min<int>(65537, std::max<int>(0, iConst80));
		fConst85 = fConst82 + (1.0f - fConst79);
		float fConst86 = std::max<float>(0.0f, 0.0040833335f * fConst0 + -1.0f);
		int iConst87 = int(std::min<float>(4097.0f, fConst86));
		iConst88 = std::min<int>(4097, std::max<int>(0, iConst87 + 1));
		float fConst89 = std::floor(fConst86);
		fConst90 = fConst86 - fConst89;
		iConst91 = std::min<int>(4097, std::max<int>(0, iConst87));
		fConst92 = fConst89 + (1.0f - fConst86);
		float fConst93 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.0069024f * fConst0));
		int iConst94 = int(std::min<float>(65537.0f, fConst93));
		iConst95 = std::min<int>(65537, std::max<int>(0, iConst94 + 1));
		float fConst96 = std::floor(fConst93);
		fConst97 = fConst93 - fConst96;
		iConst98 = std::min<int>(65537, std::max<int>(0, iConst94));
		fConst99 = fConst96 + (1.0f - fConst93);
		float fConst100 = std::max<float>(0.0f, 0.0085f * fConst0 + -1.0f);
		int iConst101 = int(std::min<float>(4097.0f, fConst100));
		iConst102 = std::min<int>(4097, std::max<int>(0, iConst101 + 1));
		float fConst103 = std::floor(fConst100);
		fConst104 = fConst100 - fConst103;
		iConst105 = std::min<int>(4097, std::max<int>(0, iConst101));
		fConst106 = fConst103 + (1.0f - fConst100);
		float fConst107 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.0127345575f * fConst0));
		int iConst108 = int(std::min<float>(65537.0f, fConst107));
		iConst109 = std::min<int>(65537, std::max<int>(0, iConst108 + 1));
		float fConst110 = std::floor(fConst107);
		fConst111 = fConst107 - fConst110;
		iConst112 = std::min<int>(65537, std::max<int>(0, iConst108));
		fConst113 = fConst110 + (1.0f - fConst107);
		float fConst114 = std::tan(std::max<float>(0.0f, std::min<float>(691.1504f / fConst0, 1.5676547f)));
		fConst115 = std::min<float>(3.4028235e+38f, 1.0f / (fConst114 + 1.0f));
		fConst116 = 2.0f * fConst114 * fConst115;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(9e+03f);
		fHslider1 = FAUSTFLOAT(0.7f);
		fHslider2 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 512; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec12[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 1024; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec10[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 1024; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec16[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2048; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec14[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 1024; l8 = l8 + 1) {
			fVec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec20[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2048; l10 = l10 + 1) {
			fVec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec18[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 256; l12 = l12 + 1) {
			fVec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec24[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 1024; l14 = l14 + 1) {
			fVec7[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec22[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2048; l16 = l16 + 1) {
			fVec8[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec28[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 4096; l18 = l18 + 1) {
			fVec9[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec26[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2048; l20 = l20 + 1) {
			fVec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec32[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2048; l22 = l22 + 1) {
			fVec11[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec30[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 1024; l24 = l24 + 1) {
			fVec12[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec36[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2048; l26 = l26 + 1) {
			fVec13[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec34[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2048; l28 = l28 + 1) {
			fVec14[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec40[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 4096; l30 = l30 + 1) {
			fVec15[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec38[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec2[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec3[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec4[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec5[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec6[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec7[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec8[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec9[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec0[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec42[l41] = 0.0f;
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
	virtual Fx_tiles* clone() {
		return new Fx_tiles();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.15f), FAUSTFLOAT(2.5f), FAUSTFLOAT(0.00235f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tiles", &fHslider0, FAUSTFLOAT(9e+03f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(14.0f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Level", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst15 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 + 1.0f));
		float fSlow2 = 2.0f * fSlow1;
		float fSlow3 = float(fHslider1);
		float fSlow4 = std::pow(0.001f, 0.005007489f / fSlow3);
		float fSlow5 = std::pow(0.001f, 0.0057928427f / fSlow3);
		float fSlow6 = std::pow(0.001f, 0.007985571f / fSlow3);
		float fSlow7 = std::pow(0.001f, 0.004202f / fSlow3);
		float fSlow8 = std::pow(0.001f, 0.0110077625f / fSlow3);
		float fSlow9 = std::pow(0.001f, 0.009237541f / fSlow3);
		float fSlow10 = std::pow(0.001f, 0.0069024f / fSlow3);
		float fSlow11 = std::pow(0.001f, 0.0127345575f / fSlow3);
		float fSlow12 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = fTemp0 - 0.6f * fRec12[1];
			fVec0[IOTA0 & 511] = fTemp1;
			fRec12[0] = fConst7 * fVec0[(IOTA0 - iConst6) & 511] + fConst5 * fVec0[(IOTA0 - iConst3) & 511];
			float fRec13 = 0.6f * fTemp1;
			float fTemp2 = fRec12[1] + fRec13 + fRec3[1];
			fVec1[IOTA0 & 1023] = fTemp2;
			float fTemp3 = fConst14 * fVec1[(IOTA0 - iConst13) & 1023] + fConst12 * fVec1[(IOTA0 - iConst10) & 1023] - fRec10[1];
			fRec10[0] = fRec10[1] + fSlow2 * fTemp3;
			float fRec11 = fRec10[1] + fSlow1 * fTemp3;
			float fTemp4 = fSlow4 * fRec11;
			float fTemp5 = float(input0[i0]);
			float fTemp6 = fTemp5 - 0.6f * fRec16[1];
			fVec2[IOTA0 & 1023] = fTemp6;
			fRec16[0] = fConst22 * fVec2[(IOTA0 - iConst21) & 1023] + fConst20 * fVec2[(IOTA0 - iConst18) & 1023];
			float fRec17 = 0.6f * fTemp6;
			float fTemp7 = fRec16[1] + fRec17 + fRec4[1];
			fVec3[IOTA0 & 2047] = fTemp7;
			float fTemp8 = fConst29 * fVec3[(IOTA0 - iConst28) & 2047] + fConst27 * fVec3[(IOTA0 - iConst25) & 2047] - fRec14[1];
			fRec14[0] = fRec14[1] + fSlow2 * fTemp8;
			float fRec15 = fRec14[1] + fSlow1 * fTemp8;
			float fTemp9 = fSlow5 * fRec15;
			float fTemp10 = fTemp5 - 0.6f * fRec20[1];
			fVec4[IOTA0 & 1023] = fTemp10;
			fRec20[0] = fConst36 * fVec4[(IOTA0 - iConst35) & 1023] + fConst34 * fVec4[(IOTA0 - iConst32) & 1023];
			float fRec21 = 0.6f * fTemp10;
			float fTemp11 = fRec20[1] + fRec21 + fRec6[1];
			fVec5[IOTA0 & 2047] = fTemp11;
			float fTemp12 = fConst43 * fVec5[(IOTA0 - iConst42) & 2047] + fConst41 * fVec5[(IOTA0 - iConst39) & 2047] - fRec18[1];
			fRec18[0] = fRec18[1] + fSlow2 * fTemp12;
			float fRec19 = fRec18[1] + fSlow1 * fTemp12;
			float fTemp13 = fSlow6 * fRec19;
			float fTemp14 = fTemp5 - 0.6f * fRec24[1];
			fVec6[IOTA0 & 255] = fTemp14;
			fRec24[0] = fConst50 * fVec6[(IOTA0 - iConst49) & 255] + fConst48 * fVec6[(IOTA0 - iConst46) & 255];
			float fRec25 = 0.6f * fTemp14;
			float fTemp15 = fRec24[1] + fRec25 + fRec2[1];
			fVec7[IOTA0 & 1023] = fTemp15;
			float fTemp16 = fConst57 * fVec7[(IOTA0 - iConst56) & 1023] + fConst55 * fVec7[(IOTA0 - iConst53) & 1023] - fRec22[1];
			fRec22[0] = fRec22[1] + fSlow2 * fTemp16;
			float fRec23 = fRec22[1] + fSlow1 * fTemp16;
			float fTemp17 = fSlow7 * fRec23;
			float fTemp18 = fTemp17 + fTemp13;
			float fTemp19 = fTemp5 - 0.6f * fRec28[1];
			fVec8[IOTA0 & 2047] = fTemp19;
			fRec28[0] = fConst64 * fVec8[(IOTA0 - iConst63) & 2047] + fConst62 * fVec8[(IOTA0 - iConst60) & 2047];
			float fRec29 = 0.6f * fTemp19;
			float fTemp20 = fRec28[1] + fRec29 + fRec8[1];
			fVec9[IOTA0 & 4095] = fTemp20;
			float fTemp21 = fConst71 * fVec9[(IOTA0 - iConst70) & 4095] + fConst69 * fVec9[(IOTA0 - iConst67) & 4095] - fRec26[1];
			fRec26[0] = fRec26[1] + fSlow2 * fTemp21;
			float fRec27 = fRec26[1] + fSlow1 * fTemp21;
			float fTemp22 = fSlow8 * fRec27;
			float fTemp23 = fTemp22 + fTemp18 + fTemp9;
			float fTemp24 = fTemp0 - 0.6f * fRec32[1];
			fVec10[IOTA0 & 2047] = fTemp24;
			fRec32[0] = fConst78 * fVec10[(IOTA0 - iConst77) & 2047] + fConst76 * fVec10[(IOTA0 - iConst74) & 2047];
			float fRec33 = 0.6f * fTemp24;
			float fTemp25 = fRec32[1] + fRec33 + fRec7[1];
			fVec11[IOTA0 & 2047] = fTemp25;
			float fTemp26 = fConst85 * fVec11[(IOTA0 - iConst84) & 2047] + fConst83 * fVec11[(IOTA0 - iConst81) & 2047] - fRec30[1];
			fRec30[0] = fRec30[1] + fSlow2 * fTemp26;
			float fRec31 = fRec30[1] + fSlow1 * fTemp26;
			float fTemp27 = fSlow9 * fRec31;
			float fTemp28 = fTemp0 - 0.6f * fRec36[1];
			fVec12[IOTA0 & 1023] = fTemp28;
			fRec36[0] = fConst92 * fVec12[(IOTA0 - iConst91) & 1023] + fConst90 * fVec12[(IOTA0 - iConst88) & 1023];
			float fRec37 = 0.6f * fTemp28;
			float fTemp29 = fRec36[1] + fRec37 + fRec5[1];
			fVec13[IOTA0 & 2047] = fTemp29;
			float fTemp30 = fConst99 * fVec13[(IOTA0 - iConst98) & 2047] + fConst97 * fVec13[(IOTA0 - iConst95) & 2047] - fRec34[1];
			fRec34[0] = fRec34[1] + fSlow2 * fTemp30;
			float fRec35 = fRec34[1] + fSlow1 * fTemp30;
			float fTemp31 = fSlow10 * fRec35;
			float fTemp32 = fTemp0 - 0.6f * fRec40[1];
			fVec14[IOTA0 & 2047] = fTemp32;
			fRec40[0] = fConst106 * fVec14[(IOTA0 - iConst105) & 2047] + fConst104 * fVec14[(IOTA0 - iConst102) & 2047];
			float fRec41 = 0.6f * fTemp32;
			float fTemp33 = fRec40[1] + fRec41 + fRec9[1];
			fVec15[IOTA0 & 4095] = fTemp33;
			float fTemp34 = fConst113 * fVec15[(IOTA0 - iConst112) & 4095] + fConst111 * fVec15[(IOTA0 - iConst109) & 4095] - fRec38[1];
			fRec38[0] = fRec38[1] + fSlow2 * fTemp34;
			float fRec39 = fRec38[1] + fSlow1 * fTemp34;
			float fTemp35 = fSlow11 * fRec39;
			fRec2[0] = 0.35355338f * (fTemp35 + fTemp31 + fTemp27 + fTemp23 + fTemp4);
			fRec3[0] = 0.35355338f * (fTemp23 - (fTemp35 + fTemp4 + fTemp27 + fTemp31));
			float fTemp36 = fTemp9 + fTemp22;
			fRec4[0] = 0.35355338f * (fTemp27 + fTemp18 + fTemp4 - (fTemp35 + fTemp36 + fTemp31));
			fRec5[0] = 0.35355338f * (fTemp35 + fTemp18 + fTemp31 - (fTemp27 + fTemp36 + fTemp4));
			float fTemp37 = fTemp13 + fTemp22;
			float fTemp38 = fTemp17 + fTemp9;
			fRec6[0] = 0.35355338f * (fTemp31 + fTemp4 + fTemp38 - (fTemp35 + fTemp27 + fTemp37));
			fRec7[0] = 0.35355338f * (fTemp35 + fTemp27 + fTemp38 - (fTemp31 + fTemp4 + fTemp37));
			float fTemp39 = fTemp13 + fTemp9;
			float fTemp40 = fTemp17 + fTemp22;
			fRec8[0] = 0.35355338f * (fTemp35 + fTemp4 + fTemp40 - (fTemp31 + fTemp27 + fTemp39));
			fRec9[0] = 0.35355338f * (fTemp31 + fTemp27 + fTemp40 - (fTemp35 + fTemp4 + fTemp39));
			float fTemp41 = fRec2[0] + fRec4[0] + fRec6[0] + fRec8[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fConst116 * fTemp41;
			float fRec1 = fConst115 * fTemp41;
			output0[i0] = FAUSTFLOAT(fTemp5 + fSlow12 * fRec1);
			float fTemp42 = fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0] - fRec42[1];
			fRec42[0] = fRec42[1] + fConst116 * fTemp42;
			float fRec43 = fConst115 * fTemp42;
			output1[i0] = FAUSTFLOAT(fTemp0 + fSlow12 * fRec43);
			IOTA0 = IOTA0 + 1;
			fRec12[1] = fRec12[0];
			fRec10[1] = fRec10[0];
			fRec16[1] = fRec16[0];
			fRec14[1] = fRec14[0];
			fRec20[1] = fRec20[0];
			fRec18[1] = fRec18[0];
			fRec24[1] = fRec24[0];
			fRec22[1] = fRec22[0];
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec32[1] = fRec32[0];
			fRec30[1] = fRec30[0];
			fRec36[1] = fRec36[0];
			fRec34[1] = fRec34[0];
			fRec40[1] = fRec40[0];
			fRec38[1] = fRec38[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec0[1] = fRec0[0];
			fRec42[1] = fRec42[0];
		}
	}
};
dsp* makeFx_tiles()    { return new Fx_tiles(); }

/* link with : "" */
class Fx_wetdirt : public dsp {
 private:
	float fConst0;
	int IOTA0;
	float fVec0[512];
	int fSampleRate;
	int iConst4;
	float fConst6;
	int iConst7;
	float fConst8;
	float fRec13[2];
	float fVec1[8192];
	int iConst11;
	float fConst13;
	int iConst14;
	float fConst15;
	float fConst17;
	float fConst18;
	float fRec11[2];
	FAUSTFLOAT fHslider0;
	float fVec2[1024];
	int iConst21;
	float fConst23;
	int iConst24;
	float fConst25;
	float fRec17[2];
	float fVec3[8192];
	int iConst28;
	float fConst30;
	int iConst31;
	float fConst32;
	float fRec15[2];
	float fVec4[1024];
	int iConst35;
	float fConst37;
	int iConst38;
	float fConst39;
	float fRec21[2];
	float fVec5[16384];
	int iConst42;
	float fConst44;
	int iConst45;
	float fConst46;
	float fRec19[2];
	float fVec6[256];
	int iConst49;
	float fConst51;
	int iConst52;
	float fConst53;
	float fRec25[2];
	float fVec7[8192];
	int iConst56;
	float fConst58;
	int iConst59;
	float fConst60;
	float fRec23[2];
	float fVec8[2048];
	int iConst63;
	float fConst65;
	int iConst66;
	float fConst67;
	float fRec29[2];
	float fVec9[16384];
	int iConst70;
	float fConst72;
	int iConst73;
	float fConst74;
	float fRec27[2];
	float fVec10[2048];
	int iConst77;
	float fConst79;
	int iConst80;
	float fConst81;
	float fRec33[2];
	float fVec11[16384];
	int iConst84;
	float fConst86;
	int iConst87;
	float fConst88;
	float fRec31[2];
	float fVec12[1024];
	int iConst91;
	float fConst93;
	int iConst94;
	float fConst95;
	float fRec37[2];
	float fVec13[16384];
	int iConst98;
	float fConst100;
	int iConst101;
	float fConst102;
	float fRec35[2];
	float fVec14[2048];
	int iConst105;
	float fConst107;
	int iConst108;
	float fConst109;
	float fRec41[2];
	float fVec15[32768];
	int iConst112;
	float fConst114;
	int iConst115;
	float fConst116;
	float fRec39[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	FAUSTFLOAT fHslider1;
	float fVec16[2];
	float fConst117;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	float fConst118;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	float fVec17[2];
	float fRec45[2];
	float fRec43[2];
 public:
	Fx_wetdirt() {}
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
		float fConst2 = std::max<float>(0.0f, 0.001875f * fConst1 + -1.0f);
		int iConst3 = int(std::min<float>(4097.0f, fConst2));
		iConst4 = std::min<int>(4097, std::max<int>(0, iConst3 + 1));
		float fConst5 = std::floor(fConst2);
		fConst6 = fConst2 - fConst5;
		iConst7 = std::min<int>(4097, std::max<int>(0, iConst3));
		fConst8 = fConst5 + (1.0f - fConst2);
		float fConst9 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.03414197f * fConst1));
		int iConst10 = int(std::min<float>(65537.0f, fConst9));
		iConst11 = std::min<int>(65537, std::max<int>(0, iConst10 + 1));
		float fConst12 = std::floor(fConst9);
		fConst13 = fConst9 - fConst12;
		iConst14 = std::min<int>(65537, std::max<int>(0, iConst10));
		fConst15 = fConst12 + (1.0f - fConst9);
		float fConst16 = std::tan(std::max<float>(0.0f, std::min<float>(15707.963f / fConst1, 1.5676547f)));
		fConst17 = fConst16 * std::min<float>(3.4028235e+38f, 1.0f / (fConst16 + 1.0f));
		fConst18 = 2.0f * fConst17;
		float fConst19 = std::max<float>(0.0f, 0.0029791666f * fConst1 + -1.0f);
		int iConst20 = int(std::min<float>(4097.0f, fConst19));
		iConst21 = std::min<int>(4097, std::max<int>(0, iConst20 + 1));
		float fConst22 = std::floor(fConst19);
		fConst23 = fConst19 - fConst22;
		iConst24 = std::min<int>(4097, std::max<int>(0, iConst20));
		fConst25 = fConst22 + (1.0f - fConst19);
		float fConst26 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.039496657f * fConst1));
		int iConst27 = int(std::min<float>(65537.0f, fConst26));
		iConst28 = std::min<int>(65537, std::max<int>(0, iConst27 + 1));
		float fConst29 = std::floor(fConst26);
		fConst30 = fConst26 - fConst29;
		iConst31 = std::min<int>(65537, std::max<int>(0, iConst27));
		fConst32 = fConst29 + (1.0f - fConst26);
		float fConst33 = std::max<float>(0.0f, 0.0051875f * fConst1 + -1.0f);
		int iConst34 = int(std::min<float>(4097.0f, fConst33));
		iConst35 = std::min<int>(4097, std::max<int>(0, iConst34 + 1));
		float fConst36 = std::floor(fConst33);
		fConst37 = fConst33 - fConst36;
		iConst38 = std::min<int>(4097, std::max<int>(0, iConst34));
		fConst39 = fConst36 + (1.0f - fConst33);
		float fConst40 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.054447073f * fConst1));
		int iConst41 = int(std::min<float>(65537.0f, fConst40));
		iConst42 = std::min<int>(65537, std::max<int>(0, iConst41 + 1));
		float fConst43 = std::floor(fConst40);
		fConst44 = fConst40 - fConst43;
		iConst45 = std::min<int>(65537, std::max<int>(0, iConst41));
		fConst46 = fConst43 + (1.0f - fConst40);
		float fConst47 = std::max<float>(0.0f, 0.00077083334f * fConst1 + -1.0f);
		int iConst48 = int(std::min<float>(4097.0f, fConst47));
		iConst49 = std::min<int>(4097, std::max<int>(0, iConst48 + 1));
		float fConst50 = std::floor(fConst47);
		fConst51 = fConst47 - fConst50;
		iConst52 = std::min<int>(4097, std::max<int>(0, iConst48));
		fConst53 = fConst50 + (1.0f - fConst47);
		float fConst54 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.02865f * fConst1));
		int iConst55 = int(std::min<float>(65537.0f, fConst54));
		iConst56 = std::min<int>(65537, std::max<int>(0, iConst55 + 1));
		float fConst57 = std::floor(fConst54);
		fConst58 = fConst54 - fConst57;
		iConst59 = std::min<int>(65537, std::max<int>(0, iConst55));
		fConst60 = fConst57 + (1.0f - fConst54);
		float fConst61 = std::max<float>(0.0f, 0.0073958333f * fConst1 + -1.0f);
		int iConst62 = int(std::min<float>(4097.0f, fConst61));
		iConst63 = std::min<int>(4097, std::max<int>(0, iConst62 + 1));
		float fConst64 = std::floor(fConst61);
		fConst65 = fConst61 - fConst64;
		iConst66 = std::min<int>(4097, std::max<int>(0, iConst62));
		fConst67 = fConst64 + (1.0f - fConst61);
		float fConst68 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.075052924f * fConst1));
		int iConst69 = int(std::min<float>(65537.0f, fConst68));
		iConst70 = std::min<int>(65537, std::max<int>(0, iConst69 + 1));
		float fConst71 = std::floor(fConst68);
		fConst72 = fConst68 - fConst71;
		iConst73 = std::min<int>(65537, std::max<int>(0, iConst69));
		fConst74 = fConst71 + (1.0f - fConst68);
		float fConst75 = std::max<float>(0.0f, 0.0062916665f * fConst1 + -1.0f);
		int iConst76 = int(std::min<float>(4097.0f, fConst75));
		iConst77 = std::min<int>(4097, std::max<int>(0, iConst76 + 1));
		float fConst78 = std::floor(fConst75);
		fConst79 = fConst75 - fConst78;
		iConst80 = std::min<int>(4097, std::max<int>(0, iConst76));
		fConst81 = fConst78 + (1.0f - fConst75);
		float fConst82 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.06298323f * fConst1));
		int iConst83 = int(std::min<float>(65537.0f, fConst82));
		iConst84 = std::min<int>(65537, std::max<int>(0, iConst83 + 1));
		float fConst85 = std::floor(fConst82);
		fConst86 = fConst82 - fConst85;
		iConst87 = std::min<int>(65537, std::max<int>(0, iConst83));
		fConst88 = fConst85 + (1.0f - fConst82);
		float fConst89 = std::max<float>(0.0f, 0.0040833335f * fConst1 + -1.0f);
		int iConst90 = int(std::min<float>(4097.0f, fConst89));
		iConst91 = std::min<int>(4097, std::max<int>(0, iConst90 + 1));
		float fConst92 = std::floor(fConst89);
		fConst93 = fConst89 - fConst92;
		iConst94 = std::min<int>(4097, std::max<int>(0, iConst90));
		fConst95 = fConst92 + (1.0f - fConst89);
		float fConst96 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.047061816f * fConst1));
		int iConst97 = int(std::min<float>(65537.0f, fConst96));
		iConst98 = std::min<int>(65537, std::max<int>(0, iConst97 + 1));
		float fConst99 = std::floor(fConst96);
		fConst100 = fConst96 - fConst99;
		iConst101 = std::min<int>(65537, std::max<int>(0, iConst97));
		fConst102 = fConst99 + (1.0f - fConst96);
		float fConst103 = std::max<float>(0.0f, 0.0085f * fConst1 + -1.0f);
		int iConst104 = int(std::min<float>(4097.0f, fConst103));
		iConst105 = std::min<int>(4097, std::max<int>(0, iConst104 + 1));
		float fConst106 = std::floor(fConst103);
		fConst107 = fConst103 - fConst106;
		iConst108 = std::min<int>(4097, std::max<int>(0, iConst104));
		fConst109 = fConst106 + (1.0f - fConst103);
		float fConst110 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.086826526f * fConst1));
		int iConst111 = int(std::min<float>(65537.0f, fConst110));
		iConst112 = std::min<int>(65537, std::max<int>(0, iConst111 + 1));
		float fConst113 = std::floor(fConst110);
		fConst114 = fConst110 - fConst113;
		iConst115 = std::min<int>(65537, std::max<int>(0, iConst111));
		fConst116 = fConst113 + (1.0f - fConst110);
		fConst117 = std::pow(0.995f, 4.41e+04f / fConst1);
		fConst118 = 3.1415927f / fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.5f);
		fHslider1 = FAUSTFLOAT(22.0f);
		fHslider2 = FAUSTFLOAT(2.6e+03f);
		fHslider3 = FAUSTFLOAT(0.5f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 512; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec13[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 8192; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec11[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 1024; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec17[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 8192; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec15[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 1024; l8 = l8 + 1) {
			fVec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec21[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 16384; l10 = l10 + 1) {
			fVec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec19[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 256; l12 = l12 + 1) {
			fVec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec25[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 8192; l14 = l14 + 1) {
			fVec7[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec23[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2048; l16 = l16 + 1) {
			fVec8[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec29[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 16384; l18 = l18 + 1) {
			fVec9[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec27[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2048; l20 = l20 + 1) {
			fVec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec33[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 16384; l22 = l22 + 1) {
			fVec11[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec31[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 1024; l24 = l24 + 1) {
			fVec12[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec37[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 16384; l26 = l26 + 1) {
			fVec13[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec35[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2048; l28 = l28 + 1) {
			fVec14[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec41[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 32768; l30 = l30 + 1) {
			fVec15[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec39[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec3[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec4[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec5[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec6[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec7[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec8[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec9[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec10[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fVec16[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec2[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec0[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fVec17[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec45[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec43[l45] = 0.0f;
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
	virtual Fx_wetdirt* clone() {
		return new Fx_wetdirt();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider0, FAUSTFLOAT(3.5f), FAUSTFLOAT(0.5f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0115f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Dirt", &fHslider1, FAUSTFLOAT(22.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.04f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(2.6e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(7.5f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::pow(0.001f, 0.03414197f / fSlow0);
		float fSlow2 = std::pow(0.001f, 0.039496657f / fSlow0);
		float fSlow3 = std::pow(0.001f, 0.054447073f / fSlow0);
		float fSlow4 = std::pow(0.001f, 0.02865f / fSlow0);
		float fSlow5 = std::pow(0.001f, 0.075052924f / fSlow0);
		float fSlow6 = std::pow(0.001f, 0.06298323f / fSlow0);
		float fSlow7 = std::pow(0.001f, 0.047061816f / fSlow0);
		float fSlow8 = std::pow(0.001f, 0.086826526f / fSlow0);
		float fSlow9 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow10 = std::tan(std::max<float>(0.0f, std::min<float>(fConst118 * float(fHslider2), 1.5676547f)));
		float fSlow11 = fSlow10 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow10 + 1.0f));
		float fSlow12 = 2.0f * fSlow11;
		float fSlow13 = float(fHslider3);
		float fSlow14 = 0.35f * fSlow13;
		float fSlow15 = 1.0f - 0.4f * fSlow13;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = fTemp0 - 0.6f * fRec13[1];
			fVec0[IOTA0 & 511] = fTemp1;
			fRec13[0] = fConst8 * fVec0[(IOTA0 - iConst7) & 511] + fConst6 * fVec0[(IOTA0 - iConst4) & 511];
			float fRec14 = 0.6f * fTemp1;
			float fTemp2 = fRec13[1] + fRec14 + fRec4[1];
			fVec1[IOTA0 & 8191] = fTemp2;
			float fTemp3 = fConst15 * fVec1[(IOTA0 - iConst14) & 8191] + fConst13 * fVec1[(IOTA0 - iConst11) & 8191] - fRec11[1];
			fRec11[0] = fRec11[1] + fConst18 * fTemp3;
			float fRec12 = fRec11[1] + fConst17 * fTemp3;
			float fTemp4 = fSlow1 * fRec12;
			float fTemp5 = float(input0[i0]);
			float fTemp6 = fTemp5 - 0.6f * fRec17[1];
			fVec2[IOTA0 & 1023] = fTemp6;
			fRec17[0] = fConst25 * fVec2[(IOTA0 - iConst24) & 1023] + fConst23 * fVec2[(IOTA0 - iConst21) & 1023];
			float fRec18 = 0.6f * fTemp6;
			float fTemp7 = fRec17[1] + fRec18 + fRec5[1];
			fVec3[IOTA0 & 8191] = fTemp7;
			float fTemp8 = fConst32 * fVec3[(IOTA0 - iConst31) & 8191] + fConst30 * fVec3[(IOTA0 - iConst28) & 8191] - fRec15[1];
			fRec15[0] = fRec15[1] + fConst18 * fTemp8;
			float fRec16 = fRec15[1] + fConst17 * fTemp8;
			float fTemp9 = fSlow2 * fRec16;
			float fTemp10 = fTemp5 - 0.6f * fRec21[1];
			fVec4[IOTA0 & 1023] = fTemp10;
			fRec21[0] = fConst39 * fVec4[(IOTA0 - iConst38) & 1023] + fConst37 * fVec4[(IOTA0 - iConst35) & 1023];
			float fRec22 = 0.6f * fTemp10;
			float fTemp11 = fRec21[1] + fRec22 + fRec7[1];
			fVec5[IOTA0 & 16383] = fTemp11;
			float fTemp12 = fConst46 * fVec5[(IOTA0 - iConst45) & 16383] + fConst44 * fVec5[(IOTA0 - iConst42) & 16383] - fRec19[1];
			fRec19[0] = fRec19[1] + fConst18 * fTemp12;
			float fRec20 = fRec19[1] + fConst17 * fTemp12;
			float fTemp13 = fSlow3 * fRec20;
			float fTemp14 = fTemp5 - 0.6f * fRec25[1];
			fVec6[IOTA0 & 255] = fTemp14;
			fRec25[0] = fConst53 * fVec6[(IOTA0 - iConst52) & 255] + fConst51 * fVec6[(IOTA0 - iConst49) & 255];
			float fRec26 = 0.6f * fTemp14;
			float fTemp15 = fRec25[1] + fRec26 + fRec3[1];
			fVec7[IOTA0 & 8191] = fTemp15;
			float fTemp16 = fConst60 * fVec7[(IOTA0 - iConst59) & 8191] + fConst58 * fVec7[(IOTA0 - iConst56) & 8191] - fRec23[1];
			fRec23[0] = fRec23[1] + fConst18 * fTemp16;
			float fRec24 = fRec23[1] + fConst17 * fTemp16;
			float fTemp17 = fSlow4 * fRec24;
			float fTemp18 = fTemp17 + fTemp13;
			float fTemp19 = fTemp5 - 0.6f * fRec29[1];
			fVec8[IOTA0 & 2047] = fTemp19;
			fRec29[0] = fConst67 * fVec8[(IOTA0 - iConst66) & 2047] + fConst65 * fVec8[(IOTA0 - iConst63) & 2047];
			float fRec30 = 0.6f * fTemp19;
			float fTemp20 = fRec29[1] + fRec30 + fRec9[1];
			fVec9[IOTA0 & 16383] = fTemp20;
			float fTemp21 = fConst74 * fVec9[(IOTA0 - iConst73) & 16383] + fConst72 * fVec9[(IOTA0 - iConst70) & 16383] - fRec27[1];
			fRec27[0] = fRec27[1] + fConst18 * fTemp21;
			float fRec28 = fRec27[1] + fConst17 * fTemp21;
			float fTemp22 = fSlow5 * fRec28;
			float fTemp23 = fTemp22 + fTemp18 + fTemp9;
			float fTemp24 = fTemp0 - 0.6f * fRec33[1];
			fVec10[IOTA0 & 2047] = fTemp24;
			fRec33[0] = fConst81 * fVec10[(IOTA0 - iConst80) & 2047] + fConst79 * fVec10[(IOTA0 - iConst77) & 2047];
			float fRec34 = 0.6f * fTemp24;
			float fTemp25 = fRec33[1] + fRec34 + fRec8[1];
			fVec11[IOTA0 & 16383] = fTemp25;
			float fTemp26 = fConst88 * fVec11[(IOTA0 - iConst87) & 16383] + fConst86 * fVec11[(IOTA0 - iConst84) & 16383] - fRec31[1];
			fRec31[0] = fRec31[1] + fConst18 * fTemp26;
			float fRec32 = fRec31[1] + fConst17 * fTemp26;
			float fTemp27 = fSlow6 * fRec32;
			float fTemp28 = fTemp0 - 0.6f * fRec37[1];
			fVec12[IOTA0 & 1023] = fTemp28;
			fRec37[0] = fConst95 * fVec12[(IOTA0 - iConst94) & 1023] + fConst93 * fVec12[(IOTA0 - iConst91) & 1023];
			float fRec38 = 0.6f * fTemp28;
			float fTemp29 = fRec37[1] + fRec38 + fRec6[1];
			fVec13[IOTA0 & 16383] = fTemp29;
			float fTemp30 = fConst102 * fVec13[(IOTA0 - iConst101) & 16383] + fConst100 * fVec13[(IOTA0 - iConst98) & 16383] - fRec35[1];
			fRec35[0] = fRec35[1] + fConst18 * fTemp30;
			float fRec36 = fRec35[1] + fConst17 * fTemp30;
			float fTemp31 = fSlow7 * fRec36;
			float fTemp32 = fTemp0 - 0.6f * fRec41[1];
			fVec14[IOTA0 & 2047] = fTemp32;
			fRec41[0] = fConst109 * fVec14[(IOTA0 - iConst108) & 2047] + fConst107 * fVec14[(IOTA0 - iConst105) & 2047];
			float fRec42 = 0.6f * fTemp32;
			float fTemp33 = fRec41[1] + fRec42 + fRec10[1];
			fVec15[IOTA0 & 32767] = fTemp33;
			float fTemp34 = fConst116 * fVec15[(IOTA0 - iConst115) & 32767] + fConst114 * fVec15[(IOTA0 - iConst112) & 32767] - fRec39[1];
			fRec39[0] = fRec39[1] + fConst18 * fTemp34;
			float fRec40 = fRec39[1] + fConst17 * fTemp34;
			float fTemp35 = fSlow8 * fRec40;
			fRec3[0] = 0.35355338f * (fTemp35 + fTemp31 + fTemp27 + fTemp23 + fTemp4);
			fRec4[0] = 0.35355338f * (fTemp23 - (fTemp35 + fTemp4 + fTemp27 + fTemp31));
			float fTemp36 = fTemp9 + fTemp22;
			fRec5[0] = 0.35355338f * (fTemp27 + fTemp18 + fTemp4 - (fTemp35 + fTemp36 + fTemp31));
			fRec6[0] = 0.35355338f * (fTemp35 + fTemp18 + fTemp31 - (fTemp27 + fTemp36 + fTemp4));
			float fTemp37 = fTemp13 + fTemp22;
			float fTemp38 = fTemp17 + fTemp9;
			fRec7[0] = 0.35355338f * (fTemp31 + fTemp4 + fTemp38 - (fTemp35 + fTemp27 + fTemp37));
			fRec8[0] = 0.35355338f * (fTemp35 + fTemp27 + fTemp38 - (fTemp31 + fTemp4 + fTemp37));
			float fTemp39 = fTemp13 + fTemp9;
			float fTemp40 = fTemp17 + fTemp22;
			fRec9[0] = 0.35355338f * (fTemp35 + fTemp4 + fTemp40 - (fTemp31 + fTemp27 + fTemp39));
			fRec10[0] = 0.35355338f * (fTemp31 + fTemp27 + fTemp40 - (fTemp35 + fTemp4 + fTemp39));
			float fTemp41 = tanhf(fSlow9 * (fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0]) + 0.2f);
			fVec16[0] = fTemp41 - fConst0;
			fRec2[0] = fConst117 * fRec2[1] + fTemp41 - fVec16[1] - fConst0;
			float fTemp42 = fRec2[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow12 * fTemp42;
			float fRec1 = fRec0[1] + fSlow11 * fTemp42;
			output0[i0] = FAUSTFLOAT(fSlow15 * fTemp5 + fSlow14 * fRec1);
			float fTemp43 = tanhf(fSlow9 * (fRec4[0] + fRec6[0] + fRec8[0] + fRec10[0]) + 0.2f);
			fVec17[0] = fTemp43 - fConst0;
			fRec45[0] = fConst117 * fRec45[1] + fTemp43 - fVec17[1] - fConst0;
			float fTemp44 = fRec45[0] - fRec43[1];
			fRec43[0] = fRec43[1] + fSlow12 * fTemp44;
			float fRec44 = fRec43[1] + fSlow11 * fTemp44;
			output1[i0] = FAUSTFLOAT(fSlow15 * fTemp0 + fSlow14 * fRec44);
			IOTA0 = IOTA0 + 1;
			fRec13[1] = fRec13[0];
			fRec11[1] = fRec11[0];
			fRec17[1] = fRec17[0];
			fRec15[1] = fRec15[0];
			fRec21[1] = fRec21[0];
			fRec19[1] = fRec19[0];
			fRec25[1] = fRec25[0];
			fRec23[1] = fRec23[0];
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec33[1] = fRec33[0];
			fRec31[1] = fRec31[0];
			fRec37[1] = fRec37[0];
			fRec35[1] = fRec35[0];
			fRec41[1] = fRec41[0];
			fRec39[1] = fRec39[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fVec16[1] = fVec16[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fVec17[1] = fVec17[0];
			fRec45[1] = fRec45[0];
			fRec43[1] = fRec43[0];
		}
	}
};
dsp* makeFx_wetdirt()    { return new Fx_wetdirt(); }

/* link with : "" */
class Fx_threeway : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst6;
	float fRec6[2];
	float fConst7;
	float fRec7[2];
	float fRec3[2];
	float fRec4[2];
	float fConst8;
	float fConst9;
	float fRec0[2];
	float fConst10;
	float fRec1[2];
	FAUSTFLOAT fHslider0;
	float fRec12[2];
	float fRec13[2];
	float fRec16[2];
	float fRec17[2];
	float fRec20[2];
	float fRec21[2];
	FAUSTFLOAT fHslider1;
	float fConst12;
	float fConst13;
	float fRec10[2];
	float fConst14;
	float fRec27[2];
	float fRec28[2];
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fConst15;
	float fRec26[2];
	float fConst17;
	float fConst18;
	float fRec24[2];
	FAUSTFLOAT fHslider3;
 public:
	Fx_threeway() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(5654.8667f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 1.4142135f;
		fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(691.1504f / fConst0, 1.5676547f)));
		fConst4 = fConst3 + 1.4142135f;
		fConst5 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 * fConst4 + 1.0f));
		fConst6 = 2.0f * fConst5;
		fConst7 = 2.0f * fConst3;
		fConst8 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst9 = 2.0f * fConst8;
		fConst10 = 2.0f * fConst1;
		float fConst11 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst12 = fConst11 * std::min<float>(3.4028235e+38f, 1.0f / (fConst11 + 1.0f));
		fConst13 = 2.0f * fConst12;
		fConst14 = tanhf(0.3f);
		fConst15 = std::pow(0.995f, 4.41e+04f / fConst0);
		float fConst16 = std::tan(std::max<float>(0.0f, std::min<float>(14137.167f / fConst0, 1.5676547f)));
		fConst17 = fConst16 * std::min<float>(3.4028235e+38f, 1.0f / (fConst16 + 1.0f));
		fConst18 = 2.0f * fConst17;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1e+01f);
		fHslider1 = FAUSTFLOAT(2e+01f);
		fHslider2 = FAUSTFLOAT(24.0f);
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
			fRec12[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec13[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec16[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec17[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec20[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec21[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec10[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec27[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec28[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fVec0[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec26[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec24[l17] = 0.0f;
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
	virtual Fx_threeway* clone() {
		return new Fx_threeway();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.04f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Middle", &fHslider2, FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Treble", &fHslider1, FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.05f));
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
		float fSlow1 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow2 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow3 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = fTemp0 - (fConst4 * fRec6[1] + fRec7[1]);
			fRec6[0] = fRec6[1] + fConst6 * fTemp1;
			float fTemp2 = fRec6[1] + fConst5 * fTemp1;
			fRec7[0] = fRec7[1] + fConst7 * fTemp2;
			float fRec8 = fTemp2;
			float fRec9 = fRec7[1] + fConst3 * fTemp2;
			float fTemp3 = fRec9 - (fConst4 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst6 * fTemp3;
			float fTemp4 = fRec3[1] + fConst5 * fTemp3;
			fRec4[0] = fRec4[1] + fConst7 * fTemp4;
			float fRec5 = fRec4[1] + fConst3 * fTemp4;
			float fTemp5 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst9 * fTemp5;
			float fTemp6 = fRec0[1] + fConst8 * fTemp5;
			fRec1[0] = fRec1[1] + fConst10 * fTemp6;
			float fRec2 = fTemp6;
			float fTemp7 = fSlow0 * (fRec5 - 2.828427f * fRec2);
			float fTemp8 = fRec9 + 1.4142135f * fRec8;
			float fTemp9 = fTemp0 - (fTemp8 + fConst4 * fRec12[1] + fRec13[1]);
			fRec12[0] = fRec12[1] + fConst6 * fTemp9;
			float fTemp10 = fRec12[1] + fConst5 * fTemp9;
			fRec13[0] = fRec13[1] + fConst7 * fTemp10;
			float fRec14 = fTemp10;
			float fRec15 = fRec13[1] + fConst3 * fTemp10;
			float fTemp11 = fRec9 + fRec15;
			float fTemp12 = fRec8 + fRec14;
			float fTemp13 = 1.4142135f * fTemp12 + fTemp11;
			float fTemp14 = fTemp0 - (fTemp13 + fConst2 * fRec16[1] + fRec17[1]);
			fRec16[0] = fRec16[1] + fConst9 * fTemp14;
			float fTemp15 = fRec16[1] + fConst8 * fTemp14;
			fRec17[0] = fRec17[1] + fConst10 * fTemp15;
			float fRec18 = fTemp15;
			float fRec19 = fRec17[1] + fConst1 * fTemp15;
			float fTemp16 = fRec19 + fTemp11;
			float fTemp17 = fRec18 + fTemp12;
			float fTemp18 = 1.4142135f * fTemp17 + fTemp16;
			float fTemp19 = fTemp0 - (fTemp18 + fConst2 * fRec20[1] + fRec21[1]);
			fRec20[0] = fRec20[1] + fConst9 * fTemp19;
			float fTemp20 = fRec20[1] + fConst8 * fTemp19;
			fRec21[0] = fRec21[1] + fConst10 * fTemp20;
			float fRec22 = fTemp20;
			float fRec23 = fRec21[1] + fConst1 * fTemp20;
			float fTemp21 = fSlow1 * (fTemp0 - (1.4142135f * (fRec22 + fTemp17) + fRec23 + fTemp16));
			float fTemp22 = 1.0523957f * float((fTemp21 > 0.0f) - (fTemp21 < 0.0f)) * (1.0f - std::exp(-(3.0f * std::fabs(fTemp21)))) - fRec10[1];
			fRec10[0] = fRec10[1] + fConst13 * fTemp22;
			float fRec11 = fRec10[1] + fConst12 * fTemp22;
			float fTemp23 = fRec19 - (fConst2 * fRec27[1] + fRec28[1]);
			fRec27[0] = fRec27[1] + fConst9 * fTemp23;
			float fTemp24 = fRec27[1] + fConst8 * fTemp23;
			fRec28[0] = fRec28[1] + fConst10 * fTemp24;
			float fRec29 = fRec28[1] + fConst1 * fTemp24;
			float fTemp25 = tanhf(fSlow2 * fRec29 + 0.3f);
			fVec0[0] = fTemp25 - fConst14;
			fRec26[0] = fConst15 * fRec26[1] + fTemp25 - fVec0[1] - fConst14;
			float fTemp26 = fRec26[0] - fRec24[1];
			fRec24[0] = fRec24[1] + fConst18 * fTemp26;
			float fRec25 = fRec24[1] + fConst17 * fTemp26;
			float fTemp27 = fSlow3 * (fRec25 + 0.6f * fRec11 + 1.0297736f * float((fTemp7 > 0.0f) - (fTemp7 < 0.0f)) * (1.0f - std::exp(-1.5f * std::fabs(fTemp7))));
			output0[i0] = FAUSTFLOAT(fTemp27);
			output1[i0] = FAUSTFLOAT(fTemp27);
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec10[1] = fRec10[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fVec0[1] = fVec0[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
		}
	}
};
dsp* makeFx_threeway()    { return new Fx_threeway(); }
