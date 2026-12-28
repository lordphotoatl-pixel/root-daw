// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

/* link with : "" */
class Fs_twostage : public dsp {
 private:
	float fConst0;
	int fSampleRate;
	float fConst3;
	float fConst4;
	float fRec5[2];
	FAUSTFLOAT fHslider0;
	float fConst6;
	float fConst7;
	float fRec3[2];
	FAUSTFLOAT fHslider1;
	float fVec0[2];
	float fConst8;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	float fConst9;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_twostage() {}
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
		float fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(1256.6371f / fConst1, 1.5676547f)));
		fConst3 = std::min<float>(3.4028235e+38f, 1.0f / (fConst2 + 1.0f));
		fConst4 = 2.0f * fConst2 * fConst3;
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(15707.963f / fConst1, 1.5676547f)));
		fConst6 = fConst5 * std::min<float>(3.4028235e+38f, 1.0f / (fConst5 + 1.0f));
		fConst7 = 2.0f * fConst6;
		fConst8 = std::pow(0.995f, 4.41e+04f / fConst1);
		fConst9 = 3.1415927f / fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(14.0f);
		fHslider1 = FAUSTFLOAT(12.0f);
		fHslider2 = FAUSTFLOAT(4.2e+03f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec5[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec3[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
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
	virtual Fs_twostage* clone() {
		return new Fs_twostage();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("First", &fHslider0, FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(36.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Second", &fHslider1, FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(36.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(4.2e+03f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(1e+04f), FAUSTFLOAT(9.4f));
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
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst9 * float(fHslider2), 1.5676547f)));
		float fSlow3 = fSlow2 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 + 1.0f));
		float fSlow4 = 2.0f * fSlow3;
		float fSlow5 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = 0.5f * fTemp0 - fRec5[1];
			fRec5[0] = fRec5[1] + fConst4 * fTemp1;
			float fRec6 = fConst3 * fTemp1;
			float fTemp2 = fSlow0 * (0.6f * fRec6 + 0.2f * fTemp0);
			float fTemp3 = 1.2872169f * float((fTemp2 > 0.0f) - (fTemp2 < 0.0f)) * (1.0f - std::exp(-(1.5f * std::fabs(fTemp2)))) - fRec3[1];
			fRec3[0] = fRec3[1] + fConst7 * fTemp3;
			float fRec4 = fRec3[1] + fConst6 * fTemp3;
			float fTemp4 = tanhf(fSlow1 * fRec4 + 0.2f);
			fVec0[0] = fTemp4 - fConst0;
			fRec2[0] = fConst8 * fRec2[1] + fTemp4 - fVec0[1] - fConst0;
			float fTemp5 = fRec2[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow4 * fTemp5;
			float fRec1 = fRec0[1] + fSlow3 * fTemp5;
			float fTemp6 = fSlow5 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp6);
			output1[i0] = FAUSTFLOAT(fTemp6);
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
			fVec0[1] = fVec0[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFs_twostage()    { return new Fs_twostage(); }

class Fs_mosfet : public dsp {
 private:
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fRec2[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst4;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_mosfet() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(251.32741f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		fConst4 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2e+01f);
		fHslider1 = FAUSTFLOAT(2.5f);
		fHslider2 = FAUSTFLOAT(4.5e+03f);
		fHslider3 = FAUSTFLOAT(0.0f);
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
	virtual Fs_mosfet* clone() {
		return new Fs_mosfet();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider0, FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Knee", &fHslider1, FAUSTFLOAT(2.5f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.007f));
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
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		float fSlow2 = 1.0f / fSlow1;
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * float(fHslider2), 1.5676547f)));
		float fSlow4 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 + 1.0f));
		float fSlow5 = 2.0f * fSlow4;
		float fSlow6 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -5.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec2[1];
			fRec2[0] = fRec2[1] + fConst3 * fTemp0;
			float fRec3 = fConst2 * fTemp0;
			float fTemp1 = fSlow0 * (fRec3 / std::pow(std::pow(std::fabs(fSlow0 * fRec3), fSlow1) + 1.0f, fSlow2)) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow5 * fTemp1;
			float fRec1 = fRec0[1] + fSlow4 * fTemp1;
			float fTemp2 = fSlow6 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp2);
			output1[i0] = FAUSTFLOAT(fTemp2);
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFs_mosfet()    { return new Fs_mosfet(); }

class Fs_asym : public dsp {
 private:
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fRec3[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fVec0[2];
	float fConst4;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	float fConst5;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_asym() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(471.2389f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		fConst4 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst5 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(24.0f);
		fHslider1 = FAUSTFLOAT(3.0f);
		fHslider2 = FAUSTFLOAT(3.8e+03f);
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
	virtual Fs_asym* clone() {
		return new Fs_asym();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider0, FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Lean", &fHslider1, FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.007f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(3.8e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(1e+04f), FAUSTFLOAT(9.5f));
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
		float fSlow1 = float(fHslider1);
		float fSlow2 = fSlow0 / fSlow1;
		float fSlow3 = 1.0523957f * fSlow1;
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider2), 1.5676547f)));
		float fSlow5 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 + 1.0f));
		float fSlow6 = 2.0f * fSlow5;
		float fSlow7 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -9.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec3[1];
			fRec3[0] = fRec3[1] + fConst3 * fTemp0;
			float fRec4 = fConst2 * fTemp0;
			float fTemp1 = fSlow0 * fRec4;
			int iTemp2 = fTemp1 > 0.0f;
			float fTemp3 = fSlow2 * fRec4;
			float fTemp4 = ((iTemp2) ? 1.0523957f * float(iTemp2 - (fTemp1 < 0.0f)) * (1.0f - std::exp(-(3.0f * std::fabs(fTemp1)))) : fSlow3 * float((fTemp3 > 0.0f) - (fTemp3 < 0.0f)) * (1.0f - std::exp(-(3.0f * std::fabs(fTemp3)))));
			fVec0[0] = fTemp4;
			fRec2[0] = fConst4 * fRec2[1] + fTemp4 - fVec0[1];
			float fTemp5 = fRec2[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow6 * fTemp5;
			float fRec1 = fRec0[1] + fSlow5 * fTemp5;
			float fTemp6 = fSlow7 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp6);
			output1[i0] = FAUSTFLOAT(fTemp6);
			fRec3[1] = fRec3[0];
			fVec0[1] = fVec0[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFs_asym()    { return new Fs_asym(); }

/* link with : "" */
static float Fs_dyn_faustpower2_f(float value) {
	return value * value;
}
class Fs_dyn : public dsp {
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
 public:
	Fs_dyn() {}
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
		fHslider1 = FAUSTFLOAT(9.0f);
		fHslider2 = FAUSTFLOAT(5e+03f);
		fHslider3 = FAUSTFLOAT(0.0f);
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
	virtual Fs_dyn* clone() {
		return new Fs_dyn();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.00078f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Touch", &fHslider1, FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(5e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.3f));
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
		float fSlow2 = ((iSlow1) ? 0.0f : std::exp(-(fConst1 / ((iSlow1) ? 1.0f : fSlow0))));
		float fSlow3 = float(fHslider1);
		float fSlow4 = 0.8f * fSlow3;
		float fSlow5 = 8.0f * Fs_dyn_faustpower2_f(fSlow3);
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * float(fHslider2), 1.5676547f)));
		float fSlow7 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 + 1.0f));
		float fSlow8 = 2.0f * fSlow7;
		float fSlow9 = std::pow(1e+01f, 0.05f * (float(fHslider3) + 2.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec2[1]) ? fConst2 : fSlow2);
			fRec2[0] = fTemp1 * (1.0f - fTemp2) + fRec2[1] * fTemp2;
			float fTemp3 = tanhf(0.5f * fTemp0 * (fSlow5 * Fs_dyn_faustpower2_f(fRec2[0]) + 1.0f)) / (fSlow4 * fRec2[0] + 1.0f) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow8 * fTemp3;
			float fRec1 = fRec0[1] + fSlow7 * fTemp3;
			float fTemp4 = fSlow9 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFs_dyn()    { return new Fs_dyn(); }

class Fs_starve : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	float fConst3;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_starve() {}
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
		fConst1 = std::exp(-(7.142857f / fConst0));
		fConst2 = std::exp(-(2.5e+02f / fConst0));
		fConst3 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(26.0f);
		fHslider2 = FAUSTFLOAT(3.6e+03f);
		fHslider3 = FAUSTFLOAT(0.0f);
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
	virtual Fs_starve* clone() {
		return new Fs_starve();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider1, FAUSTFLOAT(26.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Starve", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(3.6e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(1e+04f), FAUSTFLOAT(9.5f));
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
		float fSlow1 = 0.5f * fSlow0;
		float fSlow2 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow3 = 6.0f * fSlow0;
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * float(fHslider2), 1.5676547f)));
		float fSlow5 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 + 1.0f));
		float fSlow6 = 2.0f * fSlow5;
		float fSlow7 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -3.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(fSlow2 * fTemp0);
			float fTemp2 = ((fTemp1 > fRec2[1]) ? fConst2 : fConst1);
			fRec2[0] = fTemp1 * (1.0f - fTemp2) + fRec2[1] * fTemp2;
			float fTemp3 = fSlow2 * (fTemp0 / (fSlow3 * fRec2[0] + 1.0f));
			float fTemp4 = float((fTemp3 > 0.0f) - (fTemp3 < 0.0f)) * std::max<float>(0.0f, std::fabs(fTemp3) - fSlow1);
			float fTemp5 = 1.0523957f * float((fTemp4 > 0.0f) - (fTemp4 < 0.0f)) * (1.0f - std::exp(-(3.0f * std::fabs(fTemp4)))) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow6 * fTemp5;
			float fRec1 = fRec0[1] + fSlow5 * fTemp5;
			float fTemp6 = fSlow7 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp6);
			output1[i0] = FAUSTFLOAT(fTemp6);
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFs_starve()    { return new Fs_starve(); }

class Fs_bassgrit : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst4;
	float fConst7;
	float fConst8;
	FAUSTFLOAT fHslider1;
	float fRec10[2];
	float fRec11[2];
	float fRec6[2];
	float fRec7[2];
	FAUSTFLOAT fHslider2;
	float fConst9;
	float fConst10;
	float fRec3[2];
	float fRec4[2];
	float fConst11;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider3;
	float fRec14[2];
	float fRec15[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
 public:
	Fs_bassgrit() {}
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
		float fConst2 = std::max<float>(0.001f, std::min<float>(9e+02f, 0.499f * fConst0)) / fConst0;
		float fConst3 = fConst0 * std::sin(6.2831855f * fConst2);
		fConst4 = 4398.2295f / fConst3;
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst2, 1.5676547f)));
		float fConst6 = std::max<float>(std::fabs(fConst4), 1.0f);
		fConst7 = fConst6 * fConst5;
		fConst8 = 1.0f / fConst6;
		fConst9 = std::min<float>(3.4028235e+38f, 1.0f / (fConst5 * (fConst4 + fConst5) + 1.0f));
		fConst10 = fConst7 * fConst9;
		fConst11 = 7821.2812f / fConst3;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(4.2e+03f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(3e+01f);
		fHslider3 = FAUSTFLOAT(0.4f);
		fHslider4 = FAUSTFLOAT(1.0f);
		fHslider5 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec10[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec11[l1] = 0.0f;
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
			fRec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec1[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec14[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec15[l9] = 0.0f;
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
	virtual Fs_bassgrit* clone() {
		return new Fs_bassgrit();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Split", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(8e+01f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(0.82f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->addHorizontalSlider("Low", &fHslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gravel", &fHslider2, FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(54.0f), FAUSTFLOAT(0.054f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Top", &fHslider0, FAUSTFLOAT(4.2e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(7.8f));
		ui_interface->declare(&fHslider3, "5", "");
		ui_interface->addHorizontalSlider("Grit", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0012f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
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
		float fSlow7 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow8 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow9 = 2.0f * fSlow8;
		float fSlow10 = 2.0f * fSlow0;
		float fSlow11 = float(fHslider3);
		float fSlow12 = float(fHslider4);
		float fSlow13 = std::pow(1e+01f, 0.05f * float(fHslider5));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = fTemp0 - (fSlow3 * fRec10[1] + fRec11[1]);
			fRec10[0] = fRec10[1] + fSlow5 * fTemp1;
			float fTemp2 = fRec10[1] + fSlow4 * fTemp1;
			fRec11[0] = fRec11[1] + fSlow6 * fTemp2;
			float fRec12 = fTemp2;
			float fRec13 = fRec11[1] + fSlow2 * fTemp2;
			float fTemp3 = fRec13 + 1.4142135f * fRec12;
			float fTemp4 = fTemp0 - (fTemp3 + fSlow3 * fRec6[1] + fRec7[1]);
			fRec6[0] = fRec6[1] + fSlow5 * fTemp4;
			float fTemp5 = fRec6[1] + fSlow4 * fTemp4;
			fRec7[0] = fRec7[1] + fSlow6 * fTemp5;
			float fRec8 = fTemp5;
			float fRec9 = fRec7[1] + fSlow2 * fTemp5;
			float fTemp6 = fSlow7 * (fTemp0 - (1.4142135f * (fRec12 + fRec8) + fRec13 + fRec9));
			float fTemp7 = 1.0186573f * float((fTemp6 > 0.0f) - (fTemp6 < 0.0f)) * (1.0f - std::exp(-(4.0f * std::fabs(fTemp6)))) - fConst8 * (fConst8 * (fConst7 * fRec3[1] + fRec4[1]) + fConst4 * fRec3[1]);
			float fTemp8 = fRec3[1] + fConst10 * fTemp7;
			fRec3[0] = 2.0f * fTemp8 - fRec3[1];
			float fTemp9 = fRec4[1] + fConst7 * fTemp8;
			fRec4[0] = 2.0f * fTemp9 - fRec4[1];
			float fRec5 = fConst9 * fTemp7 + fConst8 * (fConst8 * fTemp9 + fConst11 * fTemp8);
			float fTemp10 = fRec5 - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow9 * fTemp10;
			float fTemp11 = fRec0[1] + fSlow8 * fTemp10;
			fRec1[0] = fRec1[1] + fSlow10 * fTemp11;
			float fRec2 = fRec1[1] + fSlow0 * fTemp11;
			float fTemp12 = fRec13 - (fSlow3 * fRec14[1] + fRec15[1]);
			fRec14[0] = fRec14[1] + fSlow5 * fTemp12;
			float fTemp13 = fRec14[1] + fSlow4 * fTemp12;
			fRec15[0] = fRec15[1] + fSlow6 * fTemp13;
			float fRec16 = fRec15[1] + fSlow2 * fTemp13;
			float fTemp14 = fSlow13 * (fSlow12 * fRec16 + fSlow11 * fRec2);
			output0[i0] = FAUSTFLOAT(fTemp14);
			output1[i0] = FAUSTFLOAT(fTemp14);
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
		}
	}
};
dsp* makeFs_bassgrit()    { return new Fs_bassgrit(); }

/* link with : "" */
class Fs_bassdi : public dsp {
 private:
	int fSampleRate;
	float fConst3;
	float fConst6;
	float fConst7;
	float fConst8;
	FAUSTFLOAT fHslider0;
	float fConst9;
	float fRec6[2];
	FAUSTFLOAT fHslider1;
	float fVec0[2];
	float fConst10;
	float fRec5[2];
	float fConst12;
	float fConst13;
	float fRec3[2];
	FAUSTFLOAT fHslider2;
	float fConst15;
	float fConst16;
	float fRec8[2];
	FAUSTFLOAT fHslider3;
	float fConst17;
	float fConst18;
	float fRec0[2];
	float fRec1[2];
	float fConst19;
	FAUSTFLOAT fHslider4;
 public:
	Fs_bassdi() {}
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
		float fConst1 = std::max<float>(0.001f, std::min<float>(4.5e+02f, 0.499f * fConst0)) / fConst0;
		float fConst2 = fConst0 * std::sin(6.2831855f * fConst1);
		fConst3 = 3485.362f / fConst2;
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst1, 1.5676547f)));
		float fConst5 = std::max<float>(std::fabs(fConst3), 1.0f);
		fConst6 = fConst5 * fConst4;
		fConst7 = 1.0f / fConst5;
		fConst8 = tanhf(0.3f);
		fConst9 = 3.1415927f / fConst0;
		fConst10 = std::pow(0.995f, 4.41e+04f / fConst0);
		float fConst11 = std::tan(std::max<float>(0.0f, std::min<float>(6220.3535f / fConst0, 1.5676547f)));
		fConst12 = std::min<float>(3.4028235e+38f, 1.0f / (fConst11 + 1.0f));
		fConst13 = 2.0f * fConst11 * fConst12;
		float fConst14 = std::tan(std::max<float>(0.0f, std::min<float>(2827.4333f / fConst0, 1.5676547f)));
		fConst15 = fConst14 * std::min<float>(3.4028235e+38f, 1.0f / (fConst14 + 1.0f));
		fConst16 = 2.0f * fConst15;
		fConst17 = std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * (fConst3 + fConst4) + 1.0f));
		fConst18 = fConst6 * fConst17;
		fConst19 = 2199.1147f / fConst2;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5e+02f);
		fHslider1 = FAUSTFLOAT(34.0f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(0.6f);
		fHslider4 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec6[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec5[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec8[l4] = 0.0f;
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
	virtual Fs_bassdi* clone() {
		return new Fs_bassdi();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Clean", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Listen", &fHslider0, FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.2e+02f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.88f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider1, FAUSTFLOAT(34.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(56.0f), FAUSTFLOAT(0.056f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Bite", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst9 * float(fHslider0), 1.5676547f)));
		float fSlow1 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 + 1.0f));
		float fSlow2 = 2.0f * fSlow0 * fSlow1;
		float fSlow3 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow4 = float(fHslider2);
		float fSlow5 = 1.0f - fSlow4;
		float fSlow6 = 0.5f * float(fHslider3);
		float fSlow7 = std::pow(1e+01f, 0.05f * (float(fHslider4) + -1.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = 0.5f * fTemp0 - fRec6[1];
			fRec6[0] = fRec6[1] + fSlow2 * fTemp1;
			float fRec7 = fSlow1 * fTemp1;
			float fTemp2 = tanhf(fSlow3 * fRec7 + 0.3f);
			fVec0[0] = fTemp2 - fConst8;
			fRec5[0] = fConst10 * fRec5[1] + fTemp2 - fVec0[1] - fConst8;
			float fTemp3 = fRec5[0] - fRec3[1];
			fRec3[0] = fRec3[1] + fConst13 * fTemp3;
			float fRec4 = fConst12 * fTemp3;
			float fTemp4 = fRec5[0] - fRec8[1];
			fRec8[0] = fRec8[1] + fConst16 * fTemp4;
			float fRec9 = fRec8[1] + fConst15 * fTemp4;
			float fTemp5 = fSlow6 * fTemp0 + 1.02f * (fSlow5 * fRec9 + fSlow4 * fRec4) - fConst7 * (fConst7 * (fConst6 * fRec0[1] + fRec1[1]) + fConst3 * fRec0[1]);
			float fTemp6 = fRec0[1] + fConst18 * fTemp5;
			fRec0[0] = 2.0f * fTemp6 - fRec0[1];
			float fTemp7 = fRec1[1] + fConst6 * fTemp6;
			fRec1[0] = 2.0f * fTemp7 - fRec1[1];
			float fRec2 = fConst17 * fTemp5 + fConst7 * (fConst7 * fTemp7 + fConst19 * fTemp6);
			float fTemp8 = fSlow7 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp8);
			output1[i0] = FAUSTFLOAT(fTemp8);
			fRec6[1] = fRec6[0];
			fVec0[1] = fVec0[0];
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
			fRec8[1] = fRec8[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFs_bassdi()    { return new Fs_bassdi(); }

static float Fs_djent_faustpower2_f(float value) {
	return value * value;
}
class Fs_djent : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst6;
	float fConst9;
	float fConst12;
	float fConst13;
	float fConst16;
	float fConst19;
	float fConst20;
	FAUSTFLOAT fHslider1;
	float fConst21;
	float fConst22;
	float fRec18[2];
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fRec19[2];
	float fRec14[2];
	float fRec15[2];
	float fConst23;
	float fConst24;
	float fRec11[2];
	float fRec12[2];
	float fConst25;
	FAUSTFLOAT fHslider3;
	float fConst26;
	float fConst27;
	float fRec8[2];
	float fRec9[2];
	float fConst28;
	float fRec5[2];
	float fRec6[2];
	float fConst29;
	float fConst30;
	float fConst31;
	float fRec3[2];
	float fConst32;
	float fConst33;
	float fRec0[2];
	float fConst34;
	float fRec1[2];
	FAUSTFLOAT fHslider4;
 public:
	Fs_djent() {}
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
		fConst2 = fConst1 + 1.0f;
		fConst3 = 0.499f * fConst0;
		fConst4 = 6.2831855f / fConst0;
		fConst5 = 8796.459f / fConst0;
		fConst6 = 3.1415927f / fConst0;
		float fConst7 = std::max<float>(0.001f, std::min<float>(1.2e+02f, fConst3)) / fConst0;
		float fConst8 = fConst0 * std::sin(6.2831855f * fConst7);
		fConst9 = 439.82297f / fConst8;
		float fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst7, 1.5676547f)));
		float fConst11 = std::max<float>(std::fabs(fConst9), 1.0f);
		fConst12 = fConst11 * fConst10;
		fConst13 = 1.0f / fConst11;
		float fConst14 = std::max<float>(0.001f, std::min<float>(1.5e+03f, fConst3)) / fConst0;
		float fConst15 = fConst0 * std::sin(6.2831855f * fConst14);
		fConst16 = 6283.1855f / fConst15;
		float fConst17 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst14, 1.5676547f)));
		float fConst18 = std::max<float>(std::fabs(fConst16), 1.0f);
		fConst19 = fConst18 * fConst17;
		fConst20 = 1.0f / fConst18;
		fConst21 = std::exp(-(12.5f / fConst0));
		fConst22 = std::exp(-(1e+03f / fConst0));
		fConst23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst17 * (fConst16 + fConst17) + 1.0f));
		fConst24 = fConst19 * fConst23;
		fConst25 = 12536.603f / fConst15;
		fConst26 = std::min<float>(3.4028235e+38f, 1.0f / (fConst10 * (fConst9 + fConst10) + 1.0f));
		fConst27 = fConst12 * fConst26;
		fConst28 = 697.07245f / fConst8;
		fConst29 = 15642.5625f / fConst0;
		fConst30 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst31 = 2.0f * fConst30;
		fConst32 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst33 = 2.0f * fConst32;
		fConst34 = 2.0f * fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.8e+03f);
		fHslider1 = FAUSTFLOAT(2.6e+02f);
		fHslider2 = FAUSTFLOAT(0.02f);
		fHslider3 = FAUSTFLOAT(36.0f);
		fHslider4 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec18[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec19[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec14[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec15[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec11[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec12[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec8[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec9[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec5[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec6[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec3[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec0[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec1[l13] = 0.0f;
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
	virtual Fs_djent* clone() {
		return new Fs_djent();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Gate", &fHslider2, FAUSTFLOAT(0.02f), FAUSTFLOAT(0.001f), FAUSTFLOAT(0.15f), FAUSTFLOAT(0.000149f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tight", &fHslider1, FAUSTFLOAT(2.6e+02f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(0.64f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider3, FAUSTFLOAT(36.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(58.0f), FAUSTFLOAT(0.058f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Bite", &fHslider0, FAUSTFLOAT(2.8e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(6e+03f), FAUSTFLOAT(4.8f));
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
		float fSlow0 = std::max<float>(0.001f, std::min<float>(float(fHslider0), fConst3));
		float fSlow1 = std::sin(fConst4 * fSlow0);
		float fSlow2 = fConst5 / fSlow1;
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * fSlow0, 1.5676547f)));
		float fSlow4 = std::max<float>(std::fabs(fSlow2), 1.0f);
		float fSlow5 = fSlow4 * fSlow3;
		float fSlow6 = 1.0f / fSlow4;
		float fSlow7 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * float(fHslider1), 1.5676547f)));
		float fSlow8 = fSlow7 + 1.4142135f;
		float fSlow9 = 1.0f / float(fHslider2);
		float fSlow10 = fSlow7 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow7 * fSlow8 + 1.0f));
		float fSlow11 = 2.0f * fSlow10;
		float fSlow12 = 2.0f * fSlow7;
		float fSlow13 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow14 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 * (fSlow2 + fSlow3) + 1.0f));
		float fSlow15 = fSlow5 * fSlow14;
		float fSlow16 = fConst29 / fSlow1;
		float fSlow17 = std::pow(1e+01f, 0.05f * (float(fHslider4) + -9.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = std::fabs(0.5f * fTemp0);
			float fTemp2 = ((fTemp1 > fRec18[1]) ? fConst22 : fConst21);
			fRec18[0] = fTemp1 * (1.0f - fTemp2) + fRec18[1] * fTemp2;
			float fTemp3 = Fs_djent_faustpower2_f(std::min<float>(1.0f, fSlow9 * fRec18[0]));
			fVec0[0] = fTemp3;
			fRec19[0] = 0.98f * (fRec19[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp3));
			float fTemp4 = 0.5f * fTemp0 * (fRec19[0] + fTemp3);
			float fTemp5 = fTemp4 - (fSlow8 * fRec14[1] + fRec15[1]);
			fRec14[0] = fRec14[1] + fSlow11 * fTemp5;
			float fTemp6 = fRec14[1] + fSlow10 * fTemp5;
			fRec15[0] = fRec15[1] + fSlow12 * fTemp6;
			float fRec16 = fTemp6;
			float fRec17 = fRec15[1] + fSlow7 * fTemp6;
			float fTemp7 = fTemp4 - (fRec17 + 1.4142135f * fRec16 + fConst20 * (fConst20 * (fConst19 * fRec11[1] + fRec12[1]) + fConst16 * fRec11[1]));
			float fTemp8 = fRec11[1] + fConst24 * fTemp7;
			fRec11[0] = 2.0f * fTemp8 - fRec11[1];
			float fTemp9 = fRec12[1] + fConst19 * fTemp8;
			fRec12[0] = 2.0f * fTemp9 - fRec12[1];
			float fRec13 = fConst23 * fTemp7 + fConst20 * (fConst20 * fTemp9 + fConst25 * fTemp8);
			float fTemp10 = fSlow13 * fRec13;
			float fTemp11 = 1.0523957f * float((fTemp10 > 0.0f) - (fTemp10 < 0.0f)) * (1.0f - std::exp(-(3.0f * std::fabs(fTemp10)))) - fConst13 * (fConst13 * (fConst12 * fRec8[1] + fRec9[1]) + fConst9 * fRec8[1]);
			float fTemp12 = fRec8[1] + fConst27 * fTemp11;
			fRec8[0] = 2.0f * fTemp12 - fRec8[1];
			float fTemp13 = fRec9[1] + fConst12 * fTemp12;
			fRec9[0] = 2.0f * fTemp13 - fRec9[1];
			float fRec10 = fConst26 * fTemp11 + fConst13 * (fConst13 * fTemp13 + fConst28 * fTemp12);
			float fTemp14 = fRec10 - fSlow6 * (fSlow6 * (fSlow5 * fRec5[1] + fRec6[1]) + fSlow2 * fRec5[1]);
			float fTemp15 = fRec5[1] + fSlow15 * fTemp14;
			fRec5[0] = 2.0f * fTemp15 - fRec5[1];
			float fTemp16 = fRec6[1] + fSlow5 * fTemp15;
			fRec6[0] = 2.0f * fTemp16 - fRec6[1];
			float fRec7 = fSlow14 * fTemp14 + fSlow6 * (fSlow6 * fTemp16 + fSlow16 * fTemp15);
			float fTemp17 = fRec7 - fRec3[1];
			fRec3[0] = fRec3[1] + fConst31 * fTemp17;
			float fRec4 = fRec3[1] + fConst30 * fTemp17;
			float fTemp18 = fRec4 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst33 * fTemp18;
			float fTemp19 = fRec0[1] + fConst32 * fTemp18;
			fRec1[0] = fRec1[1] + fConst34 * fTemp19;
			float fRec2 = fRec1[1] + fConst1 * fTemp19;
			float fTemp20 = fSlow17 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp20);
			output1[i0] = FAUSTFLOAT(fTemp20);
			fRec18[1] = fRec18[0];
			fVec0[1] = fVec0[0];
			fRec19[1] = fRec19[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFs_djent()    { return new Fs_djent(); }

static float Fs_lofidrive_faustpower2_f(float value) {
	return value * value;
}
static float Fs_lofidrive_faustpower4_f(float value) {
	return value * value * value * value;
}
class Fs_lofidrive : public dsp {
 private:
	int fSampleRate;
	float fConst3;
	float fConst6;
	float fConst7;
	FAUSTFLOAT fHslider0;
	float fConst8;
	float fConst9;
	FAUSTFLOAT fHslider1;
	float fConst10;
	float fConst11;
	float fRec6[2];
	float fRec7[2];
	float fRec3[2];
	float fRec4[2];
	FAUSTFLOAT fHslider2;
	float fConst12;
	float fConst13;
	float fRec0[2];
	float fRec1[2];
	float fConst14;
	FAUSTFLOAT fHslider3;
 public:
	Fs_lofidrive() {}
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
		float fConst1 = std::max<float>(0.001f, std::min<float>(1.6e+03f, 0.499f * fConst0)) / fConst0;
		float fConst2 = fConst0 * std::sin(6.2831855f * fConst1);
		fConst3 = 3769.9111f / fConst2;
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst1, 1.5676547f)));
		float fConst5 = std::max<float>(std::fabs(fConst3), 1.0f);
		fConst6 = fConst5 * fConst4;
		fConst7 = 1.0f / fConst5;
		fConst8 = 3.1415927f / fConst0;
		fConst9 = 2.0f * fConst0;
		fConst10 = 0.5f / fConst0;
		fConst11 = 1.0f / fConst0;
		fConst12 = std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * (fConst3 + fConst4) + 1.0f));
		fConst13 = fConst6 * fConst12;
		fConst14 = 7521.962f / fConst2;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.6e+03f);
		fHslider1 = FAUSTFLOAT(4.5e+02f);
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
	virtual Fs_lofidrive* clone() {
		return new Fs_lofidrive();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Low end", &fHslider1, FAUSTFLOAT(4.5e+02f), FAUSTFLOAT(1.2e+02f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.08f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Top end", &fHslider0, FAUSTFLOAT(2.6e+03f), FAUSTFLOAT(1.4e+03f), FAUSTFLOAT(6e+03f), FAUSTFLOAT(4.6f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider2, FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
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
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst8 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fConst9 * fSlow0;
		float fSlow2 = std::sqrt(fConst9 * fSlow0 * std::min<float>(fSlow1, fConst9 * std::tan(std::max<float>(0.0f, std::min<float>(fConst8 * float(fHslider1), 1.5676547f)))));
		float fSlow3 = std::max<float>(std::max<float>(0.0f, fSlow1 - Fs_lofidrive_faustpower2_f(fSlow2) / std::max<float>(fSlow1, 1.1754944e-38f)), 0.0005f * fSlow2);
		float fSlow4 = std::max<float>(1.1754944e-38f, std::max<float>(fSlow3, fSlow2));
		float fSlow5 = std::min<float>(1.0f, fSlow3 / fSlow4);
		float fSlow6 = Fs_lofidrive_faustpower2_f(fSlow5);
		float fSlow7 = 2.220446e-16f * fSlow6 + 4.0f * Fs_lofidrive_faustpower2_f(std::min<float>(1.0f, fSlow2 / fSlow4));
		int iSlow8 = -fSlow7 < 0.0f;
		float fSlow9 = std::max<float>(1.1754944e-38f, std::sqrt(0.5f * (std::sqrt(Fs_lofidrive_faustpower2_f(fSlow7) + Fs_lofidrive_faustpower4_f(fSlow5)) + std::fabs(-fSlow7))));
		float fSlow10 = ((iSlow8) ? 0.5f * (std::fabs(-fSlow6) / fSlow9) : fSlow9);
		float fSlow11 = ((iSlow8) ? ((-fSlow6 < 0.0f) ? -fSlow9 : fSlow9) : -(0.5f * (fSlow6 / fSlow9)));
		float fSlow12 = float((((fSlow5 * (0.70710677f * fSlow11 - 0.70710677f * fSlow10)) < 0.0f) ? -1 : 1));
		float fSlow13 = std::max<float>(1.1754944e-38f, fSlow4 * std::max<float>(1.1754944e-38f, std::sqrt(0.25f * (Fs_lofidrive_faustpower2_f(fSlow10 * fSlow12 - 0.70710677f * fSlow5) + Fs_lofidrive_faustpower2_f(0.70710677f * fSlow5 + fSlow11 * fSlow12)))));
		float fSlow14 = Fs_lofidrive_faustpower2_f(std::min<float>(1.0f, fSlow2 / fSlow13));
		float fSlow15 = fSlow13 * fSlow14;
		float fSlow16 = std::min<float>(3.4028235e+38f, fSlow3 / fSlow13);
		float fSlow17 = 1.4142135f * (fSlow16 / (fSlow14 + 1.0f));
		float fSlow18 = fSlow17 + fConst10 * fSlow15;
		float fSlow19 = fConst10 * fSlow15 * fSlow18 + 1.0f;
		float fSlow20 = fConst10 * fSlow13 + fSlow17;
		float fSlow21 = fConst10 * fSlow13 * fSlow20 + 1.0f;
		float fSlow22 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow23 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -5.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) * fSlow16 - (fSlow20 * fRec6[1] + fRec7[1]);
			float fTemp1 = fSlow13 * fTemp0 / fSlow21;
			fRec6[0] = fRec6[1] + fConst11 * fTemp1;
			float fTemp2 = fRec6[1] + fConst10 * fTemp1;
			float fTemp3 = fSlow13 * fTemp2;
			fRec7[0] = fRec7[1] + fConst11 * fTemp3;
			float fRec8 = fRec7[1] + fConst10 * fTemp3;
			float fTemp4 = fRec8 * fSlow16 - (fSlow18 * fRec3[1] + fRec4[1]);
			float fTemp5 = fSlow15 * fTemp4 / fSlow19;
			fRec3[0] = fRec3[1] + fConst11 * fTemp5;
			float fTemp6 = fRec3[1] + fConst10 * fTemp5;
			float fTemp7 = fSlow15 * fTemp6;
			fRec4[0] = fRec4[1] + fConst11 * fTemp7;
			float fRec5 = fTemp4 / fSlow19;
			float fTemp8 = fSlow22 * fRec5;
			float fTemp9 = 1.0186573f * float((fTemp8 > 0.0f) - (fTemp8 < 0.0f)) * (1.0f - std::exp(-(4.0f * std::fabs(fTemp8)))) - fConst7 * (fConst7 * (fConst6 * fRec0[1] + fRec1[1]) + fConst3 * fRec0[1]);
			float fTemp10 = fRec0[1] + fConst13 * fTemp9;
			fRec0[0] = 2.0f * fTemp10 - fRec0[1];
			float fTemp11 = fRec1[1] + fConst6 * fTemp10;
			fRec1[0] = 2.0f * fTemp11 - fRec1[1];
			float fRec2 = fConst12 * fTemp9 + fConst7 * (fConst7 * fTemp11 + fConst14 * fTemp10);
			float fTemp12 = fSlow23 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp12);
			output1[i0] = FAUSTFLOAT(fTemp12);
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFs_lofidrive()    { return new Fs_lofidrive(); }

static float Fs_boostclean_faustpower6_f(float value) {
	return value * value * value * value * value * value;
}
class Fs_boostclean : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	float fRec2[2];
 public:
	Fs_boostclean() {}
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
		float fConst0 = std::tan(std::max<float>(0.0f, std::min<float>(1256.6371f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate))), 1.5676547f)));
		fConst1 = std::min<float>(3.4028235e+38f, 1.0f / (fConst0 + 1.0f));
		fConst2 = fConst0 * fConst1;
		fConst3 = 2.0f * fConst2;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(9.0f);
		fHslider1 = FAUSTFLOAT(-2.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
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
	virtual Fs_boostclean* clone() {
		return new Fs_boostclean();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Boost", &fHslider0, FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.02f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Tilt", &fHslider1, FAUSTFLOAT(-2.0f), FAUSTFLOAT(-9.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.018f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = std::pow(1e+01f, 0.05f * float(fHslider1));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow0 * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = fTemp0 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst3 * fTemp1;
			float fRec1 = fRec0[1] + fConst2 * fTemp1;
			float fTemp2 = fTemp0 - fRec2[1];
			fRec2[0] = fRec2[1] + fConst3 * fTemp2;
			float fRec3 = fConst1 * fTemp2;
			float fTemp3 = fRec3 + fSlow1 * fRec1;
			float fTemp4 = fTemp3 / std::pow(Fs_boostclean_faustpower6_f(std::fabs(0.6f * fTemp3)) + 1.0f, 0.16666667f);
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			fRec0[1] = fRec0[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFs_boostclean()    { return new Fs_boostclean(); }

/* link with : "" */
class Fs_treblebooster : public dsp {
 private:
	float fConst0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst2;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	float fVec0[2];
	float fConst3;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
 public:
	Fs_treblebooster() {}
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
		fConst0 = tanhf(0.35f);
		float fConst1 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst2 = 3.1415927f / fConst1;
		fConst3 = std::pow(0.995f, 4.41e+04f / fConst1);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.8e+03f);
		fHslider1 = FAUSTFLOAT(24.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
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
	virtual Fs_treblebooster* clone() {
		return new Fs_treblebooster();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Range", &fHslider0, FAUSTFLOAT(1.8e+03f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(3.8f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Boost", &fHslider1, FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(36.0f), FAUSTFLOAT(0.036f));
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
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider0), 1.5676547f)));
		float fSlow1 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 + 1.0f));
		float fSlow2 = 2.0f * fSlow0 * fSlow1;
		float fSlow3 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow4 = std::pow(1e+01f, 0.05f * (float(fHslider2) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec1[1];
			fRec1[0] = fRec1[1] + fSlow2 * fTemp0;
			float fRec2 = fSlow1 * fTemp0;
			float fTemp1 = tanhf(fSlow3 * fRec2 + 0.35f);
			fVec0[0] = fTemp1 - fConst0;
			fRec0[0] = fConst3 * fRec0[1] + fTemp1 - fVec0[1] - fConst0;
			float fTemp2 = fSlow4 * fRec0[0];
			output0[i0] = FAUSTFLOAT(fTemp2);
			output1[i0] = FAUSTFLOAT(fTemp2);
			fRec1[1] = fRec1[0];
			fVec0[1] = fVec0[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFs_treblebooster()    { return new Fs_treblebooster(); }

class Fs_midboost : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider2;
	float fConst3;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_midboost() {}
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
		fConst3 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(12.0f);
		fHslider1 = FAUSTFLOAT(9e+02f);
		fHslider2 = FAUSTFLOAT(7e+02f);
		fHslider3 = FAUSTFLOAT(0.0f);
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
	virtual Fs_midboost* clone() {
		return new Fs_midboost();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Boost", &fHslider0, FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.02f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Centre", &fHslider1, FAUSTFLOAT(9e+02f), FAUSTFLOAT(2.5e+02f), FAUSTFLOAT(3e+03f), FAUSTFLOAT(2.75f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Width", &fHslider2, FAUSTFLOAT(7e+02f), FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(2.5e+03f), FAUSTFLOAT(2.35f));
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
		float fSlow2 = std::max<float>(0.001f, std::min<float>(float(fHslider1), fConst1));
		float fSlow3 = std::sin(fConst2 * fSlow2);
		float fSlow4 = float(fHslider2);
		float fSlow5 = fConst2 * (fSlow4 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0)) / fSlow3);
		float fSlow6 = fConst2 * (fSlow4 / fSlow3);
		float fSlow7 = ((iSlow1) ? fSlow6 : fSlow5);
		float fSlow8 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow2, 1.5676547f)));
		float fSlow9 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow8 * (fSlow8 + fSlow7) + 1.0f));
		float fSlow10 = std::max<float>(std::fabs(fSlow7), 1.0f);
		float fSlow11 = ((iSlow1) ? fSlow5 : fSlow6);
		float fSlow12 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -2.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - (fSlow7 * fRec0[1] + (fSlow8 * fSlow10 * fRec0[1] + fRec1[1]) / fSlow10) / fSlow10;
			float fTemp1 = fRec0[1] + fSlow8 * fSlow10 * fTemp0 * fSlow9;
			fRec0[0] = 2.0f * fTemp1 - fRec0[1];
			float fTemp2 = fRec1[1] + fSlow8 * fSlow10 * fTemp1;
			fRec1[0] = 2.0f * fTemp2 - fRec1[1];
			float fRec2 = fTemp0 * fSlow9 + (fTemp1 * fSlow11 + fTemp2 / fSlow10) / fSlow10;
			float fTemp3 = fSlow12 * (fRec2 / (0.4f * std::fabs(fRec2) + 1.0f));
			output0[i0] = FAUSTFLOAT(fTemp3);
			output1[i0] = FAUSTFLOAT(fTemp3);
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFs_midboost()    { return new Fs_midboost(); }

/* link with : "" */
static float Fs_harmperc_faustpower3_f(float value) {
	return value * value * value;
}
static float Fs_harmperc_faustpower2_f(float value) {
	return value * value;
}
class Fs_harmperc : public dsp {
 private:
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fRec1[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fConst4;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_harmperc() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(314.15927f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		fConst4 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(16.0f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(0.7f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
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
	virtual Fs_harmperc* clone() {
		return new Fs_harmperc();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider0, FAUSTFLOAT(16.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.04f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Even", &fHslider2, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Odd", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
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
		float fSlow1 = Fs_harmperc_faustpower3_f(fSlow0);
		float fSlow2 = float(fHslider1);
		float fSlow3 = Fs_harmperc_faustpower2_f(fSlow0);
		float fSlow4 = float(fHslider2);
		float fSlow5 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec1[1];
			fRec1[0] = fRec1[1] + fConst3 * fTemp0;
			float fRec2 = fConst2 * fTemp0;
			float fTemp1 = fSlow2 * tanhf(fSlow1 * Fs_harmperc_faustpower3_f(fRec2));
			float fTemp2 = fSlow4 * tanhf(fSlow3 * Fs_harmperc_faustpower2_f(fRec2));
			float fTemp3 = fSlow0 * fRec2;
			fVec0[0] = fTemp3 + fTemp2 + fTemp1;
			fRec0[0] = fTemp1 + fTemp2 + fConst4 * fRec0[1] + fTemp3 - fVec0[1];
			float fTemp4 = fSlow5 * std::max<float>(-1.0f, std::min<float>(1.0f, 0.6f * fRec0[0]));
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			fRec1[1] = fRec1[0];
			fVec0[1] = fVec0[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFs_harmperc()    { return new Fs_harmperc(); }

class Fs_fuzzdrive : public dsp {
 private:
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fRec3[2];
	FAUSTFLOAT fHslider0;
	int iVec0[2];
	float fRec5[2];
	FAUSTFLOAT fHslider1;
	float fVec1[2];
	float fConst4;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	float fConst5;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_fuzzdrive() {}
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
		fConst4 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst5 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(32.0f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(3e+03f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec0[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec5[l2] = 0.0f;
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
	virtual Fs_fuzzdrive* clone() {
		return new Fs_fuzzdrive();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider0, FAUSTFLOAT(32.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(54.0f), FAUSTFLOAT(0.054f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(3e+03f), FAUSTFLOAT(4e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.6f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Fuzz", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		float fSlow2 = 0.7f * fSlow1;
		float fSlow3 = 1.4310127f * (1.0f - fSlow1);
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider2), 1.5676547f)));
		float fSlow5 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 + 1.0f));
		float fSlow6 = 2.0f * fSlow5;
		float fSlow7 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -8.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec3[1];
			fRec3[0] = fRec3[1] + fConst3 * fTemp0;
			float fRec4 = fConst2 * fTemp0;
			float fTemp1 = fSlow0 * fRec4;
			int iTemp2 = fTemp1 > 0.0f;
			int iTemp3 = 2 * iTemp2;
			int iTemp4 = iTemp3 + -1;
			iVec0[0] = iTemp4;
			fRec5[0] = 0.35f * (fRec5[1] + std::min<float>(3.4028235e+38f, float(iVec0[1] + (1 - iTemp3))));
			float fTemp5 = fSlow2 * (fRec5[0] + float(iTemp4));
			float fTemp6 = fSlow3 * float(iTemp2 - (fTemp1 < 0.0f)) * (1.0f - std::exp(-(1.2f * std::fabs(fTemp1))));
			fVec1[0] = fTemp6 + fTemp5;
			fRec2[0] = fTemp5 + fConst4 * fRec2[1] + fTemp6 - fVec1[1];
			float fTemp7 = fRec2[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow6 * fTemp7;
			float fRec1 = fRec0[1] + fSlow5 * fTemp7;
			float fTemp8 = fSlow7 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp8);
			output1[i0] = FAUSTFLOAT(fTemp8);
			fRec3[1] = fRec3[0];
			iVec0[1] = iVec0[0];
			fRec5[1] = fRec5[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFs_fuzzdrive()    { return new Fs_fuzzdrive(); }

/* link with : "" */
class Fs_tapeecho_pre : public dsp {
 private:
	int fSampleRate;
	float fConst3;
	float fConst6;
	float fConst7;
	float fConst8;
	float fConst10;
	float fConst11;
	float fRec8[2];
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	float fConst12;
	float fRec7[2];
	float fConst13;
	float fConst14;
	float fRec4[2];
	float fRec5[2];
	float fConst15;
	float fConst17;
	float fConst18;
	float fRec2[2];
	float fConst20;
	float fConst21;
	float fConst22;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	float fRec10[2];
	FAUSTFLOAT fHslider2;
 public:
	Fs_tapeecho_pre() {}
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
		float fConst1 = std::max<float>(0.001f, std::min<float>(3e+03f, 0.499f * fConst0)) / fConst0;
		float fConst2 = fConst0 * std::sin(6.2831855f * fConst1);
		fConst3 = 15707.963f / fConst2;
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst1, 1.5676547f)));
		float fConst5 = std::max<float>(std::fabs(fConst3), 1.0f);
		fConst6 = fConst5 * fConst4;
		fConst7 = 1.0f / fConst5;
		fConst8 = tanhf(0.15f);
		float fConst9 = std::tan(std::max<float>(0.0f, std::min<float>(141.37167f / fConst0, 1.5676547f)));
		fConst10 = std::min<float>(3.4028235e+38f, 1.0f / (fConst9 + 1.0f));
		fConst11 = 2.0f * fConst9 * fConst10;
		fConst12 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst13 = std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * (fConst3 + fConst4) + 1.0f));
		fConst14 = fConst6 * fConst13;
		fConst15 = 20946.906f / fConst2;
		float fConst16 = std::tan(std::max<float>(0.0f, std::min<float>(26703.537f / fConst0, 1.5676547f)));
		fConst17 = fConst16 * std::min<float>(3.4028235e+38f, 1.0f / (fConst16 + 1.0f));
		fConst18 = 2.0f * fConst17;
		float fConst19 = std::tan(std::max<float>(0.0f, std::min<float>(691.1504f / fConst0, 1.5676547f)));
		fConst20 = std::min<float>(3.4028235e+38f, 1.0f / (fConst19 + 1.0f));
		fConst21 = fConst19 * fConst20;
		fConst22 = 2.0f * fConst21;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(14.0f);
		fHslider1 = FAUSTFLOAT(2.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec8[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec7[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec4[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec10[l7] = 0.0f;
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
	virtual Fs_tapeecho_pre* clone() {
		return new Fs_tapeecho_pre();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Push", &fHslider0, FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(36.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Body", &fHslider1, FAUSTFLOAT(2.0f), FAUSTFLOAT(-6.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.015f));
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
		float fSlow1 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow2 = std::pow(1e+01f, 0.05f * (float(fHslider2) + -5.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec8[1];
			fRec8[0] = fRec8[1] + fConst11 * fTemp0;
			float fRec9 = fConst10 * fTemp0;
			float fTemp1 = tanhf(fSlow0 * fRec9 + 0.15f);
			fVec0[0] = fTemp1 - fConst8;
			fRec7[0] = fConst12 * fRec7[1] + fTemp1 - fVec0[1] - fConst8;
			float fTemp2 = fRec7[0] - fConst7 * (fConst7 * (fConst6 * fRec4[1] + fRec5[1]) + fConst3 * fRec4[1]);
			float fTemp3 = fRec4[1] + fConst14 * fTemp2;
			fRec4[0] = 2.0f * fTemp3 - fRec4[1];
			float fTemp4 = fRec5[1] + fConst6 * fTemp3;
			fRec5[0] = 2.0f * fTemp4 - fRec5[1];
			float fRec6 = fConst13 * fTemp2 + fConst7 * (fConst7 * fTemp4 + fConst15 * fTemp3);
			float fTemp5 = fRec6 - fRec2[1];
			fRec2[0] = fRec2[1] + fConst18 * fTemp5;
			float fRec3 = fRec2[1] + fConst17 * fTemp5;
			float fTemp6 = 1.2f * fRec3;
			float fTemp7 = 1.9864339f * float((fTemp6 > 0.0f) - (fTemp6 < 0.0f)) * (1.0f - std::exp(-(0.7f * std::fabs(fTemp6))));
			float fTemp8 = fTemp7 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst22 * fTemp8;
			float fRec1 = fRec0[1] + fConst21 * fTemp8;
			float fTemp9 = fTemp7 - fRec10[1];
			fRec10[0] = fRec10[1] + fConst22 * fTemp9;
			float fRec11 = fConst20 * fTemp9;
			float fTemp10 = fSlow2 * (fRec11 + fSlow1 * fRec1);
			output0[i0] = FAUSTFLOAT(fTemp10);
			output1[i0] = FAUSTFLOAT(fTemp10);
			fRec8[1] = fRec8[0];
			fVec0[1] = fVec0[0];
			fRec7[1] = fRec7[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec10[1] = fRec10[0];
		}
	}
};
dsp* makeFs_tapeecho_pre()    { return new Fs_tapeecho_pre(); }

class Fs_console : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst4;
	float fConst7;
	float fConst8;
	FAUSTFLOAT fHslider1;
	float fConst10;
	float fConst11;
	float fRec6[2];
	FAUSTFLOAT fHslider2;
	float fConst12;
	float fConst13;
	float fRec3[2];
	float fRec4[2];
	float fConst14;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_console() {}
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
		float fConst2 = std::max<float>(0.001f, std::min<float>(2.2e+03f, 0.499f * fConst0)) / fConst0;
		float fConst3 = fConst0 * std::sin(6.2831855f * fConst2);
		fConst4 = 11309.733f / fConst3;
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst2, 1.5676547f)));
		float fConst6 = std::max<float>(std::fabs(fConst4), 1.0f);
		fConst7 = fConst6 * fConst5;
		fConst8 = 1.0f / fConst6;
		float fConst9 = std::tan(std::max<float>(0.0f, std::min<float>(251.32741f / fConst0, 1.5676547f)));
		fConst10 = std::min<float>(3.4028235e+38f, 1.0f / (fConst9 + 1.0f));
		fConst11 = 2.0f * fConst9 * fConst10;
		fConst12 = std::min<float>(3.4028235e+38f, 1.0f / (fConst5 * (fConst4 + fConst5) + 1.0f));
		fConst13 = fConst7 * fConst12;
		fConst14 = 17924.719f / fConst3;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(6.5e+03f);
		fHslider1 = FAUSTFLOAT(36.0f);
		fHslider2 = FAUSTFLOAT(6.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec6[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec3[l1] = 0.0f;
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
	virtual Fs_console* clone() {
		return new Fs_console();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Channel", &fHslider1, FAUSTFLOAT(36.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.054f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Bus", &fHslider2, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Top", &fHslider0, FAUSTFLOAT(6.5e+03f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(12.0f));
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
		float fSlow1 = fSlow0 + 1.4142135f;
		float fSlow2 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow3 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow4 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow5 = 2.0f * fSlow4;
		float fSlow6 = 2.0f * fSlow0;
		float fSlow7 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -12.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = std::max<float>(-1.0f, std::min<float>(1.0f, fSlow2 * (float(input0[i0]) + float(input1[i0])))) - fRec6[1];
			fRec6[0] = fRec6[1] + fConst11 * fTemp0;
			float fRec7 = fConst10 * fTemp0;
			float fTemp1 = std::max<float>(-1.0f, std::min<float>(1.0f, fSlow3 * fRec7)) - fConst8 * (fConst8 * (fConst7 * fRec3[1] + fRec4[1]) + fConst4 * fRec3[1]);
			float fTemp2 = fRec3[1] + fConst13 * fTemp1;
			fRec3[0] = 2.0f * fTemp2 - fRec3[1];
			float fTemp3 = fRec4[1] + fConst7 * fTemp2;
			fRec4[0] = 2.0f * fTemp3 - fRec4[1];
			float fRec5 = fConst12 * fTemp1 + fConst8 * (fConst8 * fTemp3 + fConst14 * fTemp2);
			float fTemp4 = fRec5 - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow5 * fTemp4;
			float fTemp5 = fRec0[1] + fSlow4 * fTemp4;
			fRec1[0] = fRec1[1] + fSlow6 * fTemp5;
			float fRec2 = fRec1[1] + fSlow0 * fTemp5;
			float fTemp6 = fSlow7 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp6);
			output1[i0] = FAUSTFLOAT(fTemp6);
			fRec6[1] = fRec6[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFs_console()    { return new Fs_console(); }

class Fs_scream : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst6;
	FAUSTFLOAT fHslider1;
	float fConst7;
	float fConst9;
	float fConst10;
	float fRec9[2];
	FAUSTFLOAT fHslider2;
	float fRec6[2];
	float fRec7[2];
	float fConst11;
	float fRec3[2];
	float fRec4[2];
	float fConst12;
	float fConst13;
	float fConst14;
	float fRec0[2];
	float fConst15;
	float fRec1[2];
	FAUSTFLOAT fHslider3;
 public:
	Fs_scream() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(18849.557f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 1.4142135f;
		fConst3 = 0.499f * fConst0;
		fConst4 = 6.2831855f / fConst0;
		fConst5 = 3141.5928f / fConst0;
		fConst6 = 3.1415927f / fConst0;
		fConst7 = 1382.3008f / fConst0;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(785.3982f / fConst0, 1.5676547f)));
		fConst9 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 + 1.0f));
		fConst10 = 2.0f * fConst8 * fConst9;
		fConst11 = 5503.0386f / fConst0;
		fConst12 = 9934.588f / fConst0;
		fConst13 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst14 = 2.0f * fConst13;
		fConst15 = 2.0f * fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.3e+03f);
		fHslider1 = FAUSTFLOAT(7.5e+02f);
		fHslider2 = FAUSTFLOAT(32.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec9[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec6[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec7[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec4[l4] = 0.0f;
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
	virtual Fs_scream* clone() {
		return new Fs_scream();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(32.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(54.0f), FAUSTFLOAT(0.054f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Throat", &fHslider1, FAUSTFLOAT(7.5e+02f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.2f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Teeth", &fHslider0, FAUSTFLOAT(2.3e+03f), FAUSTFLOAT(1.3e+03f), FAUSTFLOAT(5e+03f), FAUSTFLOAT(3.7f));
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
		float fSlow0 = std::max<float>(0.001f, std::min<float>(float(fHslider0), fConst3));
		float fSlow1 = std::sin(fConst4 * fSlow0);
		float fSlow2 = fConst5 / fSlow1;
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * fSlow0, 1.5676547f)));
		float fSlow4 = std::max<float>(std::fabs(fSlow2), 1.0f);
		float fSlow5 = fSlow4 * fSlow3;
		float fSlow6 = 1.0f / fSlow4;
		float fSlow7 = std::max<float>(0.001f, std::min<float>(float(fHslider1), fConst3));
		float fSlow8 = std::sin(fConst4 * fSlow7);
		float fSlow9 = fConst7 / fSlow8;
		float fSlow10 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * fSlow7, 1.5676547f)));
		float fSlow11 = std::max<float>(std::fabs(fSlow9), 1.0f);
		float fSlow12 = fSlow11 * fSlow10;
		float fSlow13 = 1.0f / fSlow11;
		float fSlow14 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow15 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow10 * (fSlow9 + fSlow10) + 1.0f));
		float fSlow16 = fSlow12 * fSlow15;
		float fSlow17 = fConst11 / fSlow8;
		float fSlow18 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 * (fSlow2 + fSlow3) + 1.0f));
		float fSlow19 = fSlow5 * fSlow18;
		float fSlow20 = fConst12 / fSlow1;
		float fSlow21 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -15.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec9[1];
			fRec9[0] = fRec9[1] + fConst10 * fTemp0;
			float fRec10 = fConst9 * fTemp0;
			float fTemp1 = fSlow14 * fRec10;
			float fTemp2 = 1.0186573f * float((fTemp1 > 0.0f) - (fTemp1 < 0.0f)) * (1.0f - std::exp(-(4.0f * std::fabs(fTemp1)))) - fSlow13 * (fSlow13 * (fSlow12 * fRec6[1] + fRec7[1]) + fSlow9 * fRec6[1]);
			float fTemp3 = fRec6[1] + fSlow16 * fTemp2;
			fRec6[0] = 2.0f * fTemp3 - fRec6[1];
			float fTemp4 = fRec7[1] + fSlow12 * fTemp3;
			fRec7[0] = 2.0f * fTemp4 - fRec7[1];
			float fRec8 = fSlow15 * fTemp2 + fSlow13 * (fSlow13 * fTemp4 + fSlow17 * fTemp3);
			float fTemp5 = fRec8 - fSlow6 * (fSlow6 * (fSlow5 * fRec3[1] + fRec4[1]) + fSlow2 * fRec3[1]);
			float fTemp6 = fRec3[1] + fSlow19 * fTemp5;
			fRec3[0] = 2.0f * fTemp6 - fRec3[1];
			float fTemp7 = fRec4[1] + fSlow5 * fTemp6;
			fRec4[0] = 2.0f * fTemp7 - fRec4[1];
			float fRec5 = fSlow18 * fTemp5 + fSlow6 * (fSlow6 * fTemp7 + fSlow20 * fTemp6);
			float fTemp8 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst14 * fTemp8;
			float fTemp9 = fRec0[1] + fConst13 * fTemp8;
			fRec1[0] = fRec1[1] + fConst15 * fTemp9;
			float fRec2 = fRec1[1] + fConst1 * fTemp9;
			float fTemp10 = fSlow21 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp10);
			output1[i0] = FAUSTFLOAT(fTemp10);
			fRec9[1] = fRec9[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFs_scream()    { return new Fs_scream(); }

class Fu_round : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fRec5[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	float fConst6;
	float fRec3[2];
	float fVec0[2];
	float fConst7;
	float fRec2[2];
	float fConst9;
	float fConst10;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
 public:
	Fu_round() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(125.663704f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(18849.557f / fConst0, 1.5676547f)));
		fConst5 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 + 1.0f));
		fConst6 = 2.0f * fConst5;
		fConst7 = std::pow(0.995f, 4.41e+04f / fConst0);
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(16336.282f / fConst0, 1.5676547f)));
		fConst9 = fConst8 * std::min<float>(3.4028235e+38f, 1.0f / (fConst8 + 1.0f));
		fConst10 = 2.0f * fConst9;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(36.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec5[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec3[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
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
	virtual Fu_round* clone() {
		return new Fu_round();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Fuzz", &fHslider1, FAUSTFLOAT(36.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(56.0f), FAUSTFLOAT(0.056f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Bias", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow0 = 0.3f * float(fHslider0) + -0.35f;
		float fSlow1 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow2 = std::pow(1e+01f, 0.05f * (float(fHslider2) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec5[1];
			fRec5[0] = fRec5[1] + fConst3 * fTemp0;
			float fRec6 = fConst2 * fTemp0;
			float fTemp1 = fSlow1 * fRec6 - fRec3[1];
			fRec3[0] = fRec3[1] + fConst6 * fTemp1;
			float fRec4 = fRec3[1] + fConst5 * fTemp1;
			float fTemp2 = std::min<float>(1.0f, std::max<float>(fSlow0, fRec4));
			fVec0[0] = fTemp2;
			fRec2[0] = fConst7 * fRec2[1] + fTemp2 - fVec0[1];
			float fTemp3 = std::max<float>(-1.0f, std::min<float>(1.0f, 1.4f * fRec2[0])) - fRec0[1];
			fRec0[0] = fRec0[1] + fConst10 * fTemp3;
			float fRec1 = fRec0[1] + fConst9 * fTemp3;
			float fTemp4 = fSlow2 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
			fVec0[1] = fVec0[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFu_round()    { return new Fu_round(); }

class Fu_muff : public dsp {
 private:
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fRec4[2];
	FAUSTFLOAT fHslider0;
	float fConst5;
	float fConst6;
	float fRec2[2];
	float fConst8;
	float fConst9;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	float fConst11;
	float fConst12;
	float fRec6[2];
	FAUSTFLOAT fHslider2;
 public:
	Fu_muff() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(219.91148f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst5 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 + 1.0f));
		fConst6 = 2.0f * fConst5;
		float fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(3455.752f / fConst0, 1.5676547f)));
		fConst8 = std::min<float>(3.4028235e+38f, 1.0f / (fConst7 + 1.0f));
		fConst9 = 2.0f * fConst7 * fConst8;
		float fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(1570.7964f / fConst0, 1.5676547f)));
		fConst11 = fConst10 * std::min<float>(3.4028235e+38f, 1.0f / (fConst10 + 1.0f));
		fConst12 = 2.0f * fConst11;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(34.0f);
		fHslider1 = FAUSTFLOAT(0.45f);
		fHslider2 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec4[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec6[l3] = 0.0f;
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
	virtual Fu_muff* clone() {
		return new Fu_muff();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Sustain", &fHslider0, FAUSTFLOAT(34.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(54.0f), FAUSTFLOAT(0.054f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow1 = float(fHslider1);
		float fSlow2 = 1.0f - fSlow1;
		float fSlow3 = 1.7f * std::pow(1e+01f, 0.05f * (float(fHslider2) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec4[1];
			fRec4[0] = fRec4[1] + fConst3 * fTemp0;
			float fRec5 = fConst2 * fTemp0;
			float fTemp1 = fSlow0 * fRec5;
			float fTemp2 = 1.0186573f * float((fTemp1 > 0.0f) - (fTemp1 < 0.0f)) * (1.0f - std::exp(-(4.0f * std::fabs(fTemp1)))) - fRec2[1];
			fRec2[0] = fRec2[1] + fConst6 * fTemp2;
			float fRec3 = fRec2[1] + fConst5 * fTemp2;
			float fTemp3 = 6.0f * fRec3;
			float fTemp4 = 1.0186573f * float((fTemp3 > 0.0f) - (fTemp3 < 0.0f)) * (1.0f - std::exp(-(4.0f * std::fabs(fTemp3))));
			float fTemp5 = fTemp4 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst9 * fTemp5;
			float fRec1 = fConst8 * fTemp5;
			float fTemp6 = fTemp4 - fRec6[1];
			fRec6[0] = fRec6[1] + fConst12 * fTemp6;
			float fRec7 = fRec6[1] + fConst11 * fTemp6;
			float fTemp7 = fSlow3 * (fSlow2 * fRec7 + fSlow1 * fRec1);
			output0[i0] = FAUSTFLOAT(fTemp7);
			output1[i0] = FAUSTFLOAT(fTemp7);
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFu_muff()    { return new Fu_muff(); }

class Fu_muffmid : public dsp {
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
	float fRec7[2];
	FAUSTFLOAT fHslider2;
	float fConst9;
	float fConst10;
	float fRec5[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider3;
	float fRec0[2];
	FAUSTFLOAT fHslider4;
 public:
	Fu_muffmid() {}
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
		fConst3 = 3769.9111f / fConst0;
		fConst4 = 3.1415927f / fConst0;
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst6 = std::min<float>(3.4028235e+38f, 1.0f / (fConst5 + 1.0f));
		fConst7 = 2.0f * fConst5 * fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(11309.733f / fConst0, 1.5676547f)));
		fConst9 = fConst8 * std::min<float>(3.4028235e+38f, 1.0f / (fConst8 + 1.0f));
		fConst10 = 2.0f * fConst9;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(7.0f);
		fHslider1 = FAUSTFLOAT(8e+02f);
		fHslider2 = FAUSTFLOAT(32.0f);
		fHslider3 = FAUSTFLOAT(3.4e+03f);
		fHslider4 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec7[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec5[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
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
	virtual Fu_muffmid* clone() {
		return new Fu_muffmid();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Sustain", &fHslider2, FAUSTFLOAT(32.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(54.0f), FAUSTFLOAT(0.054f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Middle", &fHslider0, FAUSTFLOAT(7.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.027f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Middle at", &fHslider1, FAUSTFLOAT(8e+02f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.7f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider3, FAUSTFLOAT(3.4e+03f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.4f));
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
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = std::max<float>(0.001f, std::min<float>(float(fHslider1), fConst1));
		float fSlow3 = std::sin(fConst2 * fSlow2);
		float fSlow4 = fConst3 * (std::pow(1e+01f, 0.05f * std::fabs(fSlow0)) / fSlow3);
		float fSlow5 = fConst3 / fSlow3;
		float fSlow6 = ((iSlow1) ? fSlow5 : fSlow4);
		float fSlow7 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * fSlow2, 1.5676547f)));
		float fSlow8 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow7 * (fSlow7 + fSlow6) + 1.0f));
		float fSlow9 = std::max<float>(std::fabs(fSlow6), 1.0f);
		float fSlow10 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow11 = ((iSlow1) ? fSlow4 : fSlow5);
		float fSlow12 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * float(fHslider3), 1.5676547f)));
		float fSlow13 = fSlow12 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow12 + 1.0f));
		float fSlow14 = 2.0f * fSlow13;
		float fSlow15 = std::pow(1e+01f, 0.05f * (float(fHslider4) + -9.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec7[1];
			fRec7[0] = fRec7[1] + fConst7 * fTemp0;
			float fRec8 = fConst6 * fTemp0;
			float fTemp1 = fSlow10 * fRec8;
			float fTemp2 = 1.0523957f * float((fTemp1 > 0.0f) - (fTemp1 < 0.0f)) * (1.0f - std::exp(-(3.0f * std::fabs(fTemp1)))) - fRec5[1];
			fRec5[0] = fRec5[1] + fConst10 * fTemp2;
			float fRec6 = fRec5[1] + fConst9 * fTemp2;
			float fTemp3 = 5.0f * fRec6;
			float fTemp4 = 1.0067836f * float((fTemp3 > 0.0f) - (fTemp3 < 0.0f)) * (1.0f - std::exp(-(5.0f * std::fabs(fTemp3)))) - (fSlow6 * fRec2[1] + (fSlow7 * fSlow9 * fRec2[1] + fRec3[1]) / fSlow9) / fSlow9;
			float fTemp5 = fRec2[1] + fSlow7 * fSlow9 * fTemp4 * fSlow8;
			fRec2[0] = 2.0f * fTemp5 - fRec2[1];
			float fTemp6 = fRec3[1] + fSlow7 * fSlow9 * fTemp5;
			fRec3[0] = 2.0f * fTemp6 - fRec3[1];
			float fRec4 = fTemp4 * fSlow8 + (fTemp5 * fSlow11 + fTemp6 / fSlow9) / fSlow9;
			float fTemp7 = fRec4 - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow14 * fTemp7;
			float fRec1 = fRec0[1] + fSlow13 * fTemp7;
			float fTemp8 = fSlow15 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp8);
			output1[i0] = FAUSTFLOAT(fTemp8);
			fRec7[1] = fRec7[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFu_muffmid()    { return new Fu_muffmid(); }

class Fu_octave : public dsp {
 private:
	int fSampleRate;
	float fConst3;
	float fConst6;
	float fConst7;
	float fConst9;
	float fConst10;
	float fRec6[2];
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	float fConst11;
	float fRec5[2];
	FAUSTFLOAT fHslider1;
	float fConst12;
	float fConst13;
	float fRec2[2];
	float fRec3[2];
	float fConst14;
	FAUSTFLOAT fHslider2;
	float fConst15;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fu_octave() {}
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
		float fConst1 = std::max<float>(0.001f, std::min<float>(9e+02f, 0.499f * fConst0)) / fConst0;
		float fConst2 = fConst0 * std::sin(6.2831855f * fConst1);
		fConst3 = 8775.622f / fConst2;
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst1, 1.5676547f)));
		float fConst5 = std::max<float>(std::fabs(fConst3), 1.0f);
		fConst6 = fConst5 * fConst4;
		fConst7 = 1.0f / fConst5;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(471.2389f / fConst0, 1.5676547f)));
		fConst9 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 + 1.0f));
		fConst10 = 2.0f * fConst8 * fConst9;
		fConst11 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst12 = std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * (fConst3 + fConst4) + 1.0f));
		fConst13 = fConst6 * fConst12;
		fConst14 = 4398.2295f / fConst2;
		fConst15 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3e+01f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(4.5e+03f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec6[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec5[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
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
	virtual Fu_octave* clone() {
		return new Fu_octave();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Fuzz", &fHslider0, FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(54.0f), FAUSTFLOAT(0.054f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(4.5e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(1e+04f), FAUSTFLOAT(9.3f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Octave", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		float fSlow2 = 2.0f * fSlow1;
		float fSlow3 = 1.1565176f * (1.0f - fSlow1);
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst15 * float(fHslider2), 1.5676547f)));
		float fSlow5 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 + 1.0f));
		float fSlow6 = 2.0f * fSlow5;
		float fSlow7 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -8.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec6[1];
			fRec6[0] = fRec6[1] + fConst10 * fTemp0;
			float fRec7 = fConst9 * fTemp0;
			float fTemp1 = fSlow0 * fRec7;
			float fTemp2 = float((fTemp1 > 0.0f) - (fTemp1 < 0.0f)) * (1.0f - std::exp(-(2.0f * std::fabs(fTemp1))));
			float fTemp3 = std::fabs(1.1565176f * fTemp2);
			fVec0[0] = fTemp3;
			fRec5[0] = fConst11 * fRec5[1] + fTemp3 - fVec0[1];
			float fTemp4 = 3.0f * (fSlow3 * fTemp2 + fSlow2 * fRec5[0]);
			float fTemp5 = 1.0067836f * float((fTemp4 > 0.0f) - (fTemp4 < 0.0f)) * (1.0f - std::exp(-(5.0f * std::fabs(fTemp4)))) - fConst7 * (fConst7 * (fConst6 * fRec2[1] + fRec3[1]) + fConst3 * fRec2[1]);
			float fTemp6 = fRec2[1] + fConst13 * fTemp5;
			fRec2[0] = 2.0f * fTemp6 - fRec2[1];
			float fTemp7 = fRec3[1] + fConst6 * fTemp6;
			fRec3[0] = 2.0f * fTemp7 - fRec3[1];
			float fRec4 = fConst12 * fTemp5 + fConst7 * (fConst7 * fTemp7 + fConst14 * fTemp6);
			float fTemp8 = fRec4 - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow6 * fTemp8;
			float fRec1 = fRec0[1] + fSlow5 * fTemp8;
			float fTemp9 = fSlow7 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp9);
			output1[i0] = FAUSTFLOAT(fTemp9);
			fRec6[1] = fRec6[0];
			fVec0[1] = fVec0[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFu_octave()    { return new Fu_octave(); }

class Fu_gate : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fRec4[2];
	FAUSTFLOAT fHslider1;
	float fConst4;
	float fConst5;
	float fRec3[2];
	int iVec0[2];
	float fRec6[2];
	float fVec1[2];
	float fConst6;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	float fConst7;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fu_gate() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(157.07964f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		fConst4 = std::exp(-(2e+01f / fConst0));
		fConst5 = std::exp(-(1e+03f / fConst0));
		fConst6 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst7 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(4e+01f);
		fHslider2 = FAUSTFLOAT(4.8e+03f);
		fHslider3 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec4[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec3[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec0[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec6[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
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
	virtual Fu_gate* clone() {
		return new Fu_gate();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Fuzz", &fHslider1, FAUSTFLOAT(4e+01f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Stab", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00094f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(4.8e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(1.1e+04f), FAUSTFLOAT(10.3f));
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
		float fSlow0 = 4e+01f * float(fHslider0);
		float fSlow1 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst7 * float(fHslider2), 1.5676547f)));
		float fSlow3 = fSlow2 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 + 1.0f));
		float fSlow4 = 2.0f * fSlow3;
		float fSlow5 = std::pow(1e+01f, 0.05f * (float(fHslider3) + -7.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec4[1];
			fRec4[0] = fRec4[1] + fConst3 * fTemp0;
			float fRec5 = fConst2 * fTemp0;
			float fTemp1 = fSlow1 * fRec5;
			float fTemp2 = std::fabs(fTemp1);
			float fTemp3 = ((fTemp2 > fRec3[1]) ? fConst5 : fConst4);
			fRec3[0] = fTemp2 * (1.0f - fTemp3) + fRec3[1] * fTemp3;
			int iTemp4 = fRec3[0] > fSlow0;
			iVec0[0] = iTemp4;
			fRec6[0] = 0.9f * (fRec6[1] + std::min<float>(3.4028235e+38f, float(iVec0[1] - iTemp4)));
			float fTemp5 = std::max<float>(-1.0f, std::min<float>(1.0f, fTemp1 + -0.3f)) * (fRec6[0] + float(iTemp4));
			fVec1[0] = fTemp5;
			fRec2[0] = fConst6 * fRec2[1] + fTemp5 - fVec1[1];
			float fTemp6 = fRec2[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow4 * fTemp6;
			float fRec1 = fRec0[1] + fSlow3 * fTemp6;
			float fTemp7 = fSlow5 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp7);
			output1[i0] = FAUSTFLOAT(fTemp7);
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			iVec0[1] = iVec0[0];
			fRec6[1] = fRec6[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFu_gate()    { return new Fu_gate(); }

class Fu_super : public dsp {
 private:
	FAUSTFLOAT fEntry0;
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fRec1[2];
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	float fConst4;
	float fRec0[2];
	float fConst7;
	float fConst10;
	float fConst11;
	float fConst12;
	float fConst13;
	float fRec3[2];
	float fRec4[2];
	float fConst14;
	FAUSTFLOAT fHslider1;
 public:
	Fu_super() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		fConst4 = std::pow(0.995f, 4.41e+04f / fConst0);
		float fConst5 = std::max<float>(0.001f, std::min<float>(1e+03f, 0.499f * fConst0)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 39927.293f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		fConst12 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst13 = fConst10 * fConst12;
		fConst14 = 5026.5483f / fConst6;
	}
	virtual void instanceResetUserInterface() {
		fEntry0 = FAUSTFLOAT(1.0f);
		fHslider0 = FAUSTFLOAT(38.0f);
		fHslider1 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec4[l4] = 0.0f;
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
	virtual Fu_super* clone() {
		return new Fu_super();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Expander", &fHslider0, FAUSTFLOAT(38.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(58.0f), FAUSTFLOAT(0.058f));
		ui_interface->declare(&fEntry0, "2", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Full':0;'Scooped':1}");
		ui_interface->addNumEntry("Tone", &fEntry0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		int iSlow0 = int(float(fEntry0));
		float fSlow1 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow2 = std::pow(1e+01f, 0.05f * (float(fHslider1) + -8.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec1[1];
			fRec1[0] = fRec1[1] + fConst3 * fTemp0;
			float fRec2 = fConst2 * fTemp0;
			float fTemp1 = fSlow1 * fRec2;
			float fTemp2 = fTemp1 + std::fabs(fTemp1);
			fVec0[0] = fTemp2;
			fRec0[0] = fConst4 * fRec0[1] + 0.5f * (fTemp2 - fVec0[1]);
			float fTemp3 = std::fabs(fRec0[0]);
			float fTemp4 = float((fRec0[0] > 0.0f) - (fRec0[0] < 0.0f));
			float fTemp5 = 1.0009127f * fTemp4 * (1.0f - std::exp(-(7.0f * fTemp3))) - fConst11 * (fConst11 * (fConst10 * fRec3[1] + fRec4[1]) + fConst7 * fRec3[1]);
			float fTemp6 = fRec3[1] + fConst13 * fTemp5;
			fRec3[0] = 2.0f * fTemp6 - fRec3[1];
			float fTemp7 = fRec4[1] + fConst10 * fTemp6;
			fRec4[0] = 2.0f * fTemp7 - fRec4[1];
			float fRec5 = fConst12 * fTemp5 + fConst11 * (fConst11 * fTemp7 + fConst14 * fTemp6);
			float fTemp8 = fSlow2 * ((iSlow0) ? 1.6f * fRec5 : 1.0009127f * fTemp4 * (1.0f - std::exp(-7.0f * fTemp3)));
			output0[i0] = FAUSTFLOAT(fTemp8);
			output1[i0] = FAUSTFLOAT(fTemp8);
			fRec1[1] = fRec1[0];
			fVec0[1] = fVec0[0];
			fRec0[1] = fRec0[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
		}
	}
};
dsp* makeFu_super()    { return new Fu_super(); }

class Fu_silicon : public dsp {
 private:
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fRec4[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst4;
	float fRec2[2];
	FAUSTFLOAT fHslider3;
	float fRec0[2];
	FAUSTFLOAT fHslider4;
 public:
	Fu_silicon() {}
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
		fConst4 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(42.0f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(6e+01f);
		fHslider3 = FAUSTFLOAT(7e+03f);
		fHslider4 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec4[l0] = 0.0f;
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
	virtual Fu_silicon* clone() {
		return new Fu_silicon();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Fuzz", &fHslider0, FAUSTFLOAT(42.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.06f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Hard", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0025f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Low cut", &fHslider2, FAUSTFLOAT(6e+01f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(0.58f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider3, FAUSTFLOAT(7e+03f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(13.1f));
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
		float fSlow1 = 2.0f * float(fHslider1);
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * float(fHslider2), 1.5676547f)));
		float fSlow3 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 + 1.0f));
		float fSlow4 = 2.0f * fSlow2 * fSlow3;
		float fSlow5 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * float(fHslider3), 1.5676547f)));
		float fSlow6 = fSlow5 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow5 + 1.0f));
		float fSlow7 = 2.0f * fSlow6;
		float fSlow8 = std::pow(1e+01f, 0.05f * (float(fHslider4) + -8.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec4[1];
			fRec4[0] = fRec4[1] + fConst3 * fTemp0;
			float fRec5 = fConst2 * fTemp0;
			float fTemp1 = fSlow1 * std::max<float>(-1.0f, std::min<float>(1.0f, fSlow0 * fRec5));
			float fTemp2 = 1.0001234f * float((fTemp1 > 0.0f) - (fTemp1 < 0.0f)) * (1.0f - std::exp(-(9.0f * std::fabs(fTemp1)))) - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow4 * fTemp2;
			float fRec3 = fSlow3 * fTemp2;
			float fTemp3 = fRec3 - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow7 * fTemp3;
			float fRec1 = fRec0[1] + fSlow6 * fTemp3;
			float fTemp4 = fSlow8 * fRec1;
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFu_silicon()    { return new Fu_silicon(); }
