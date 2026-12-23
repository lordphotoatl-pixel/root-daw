// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

/* link with : "" */
class Ffl_aa_tan : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	FAUSTFLOAT fHslider1;
	float fVec1[2];
	int fSampleRate;
 public:
	Ffl_aa_tan() {}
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
		fHslider0 = FAUSTFLOAT(14.0f);
		fHslider1 = FAUSTFLOAT(-4.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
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
	virtual Ffl_aa_tan* clone() {
		return new Ffl_aa_tan();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider0, FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(36.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Output", &fHslider1, FAUSTFLOAT(-4.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.03f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = std::pow(1e+01f, 0.05f * float(fHslider1));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow0 * float(input0[i0]);
			fVec0[0] = fTemp0;
			float fTemp1 = fTemp0 - fVec0[1];
			output0[i0] = FAUSTFLOAT(fSlow1 * ((std::fabs(fTemp1) <= 0.001f) ? tanhf(0.5f * (fTemp0 + fVec0[1])) : (std::log(std::min<float>(3.4028235e+38f, coshf(fTemp0))) - std::log(std::min<float>(3.4028235e+38f, coshf(fVec0[1])))) / fTemp1));
			float fTemp2 = fSlow0 * float(input1[i0]);
			fVec1[0] = fTemp2;
			float fTemp3 = fTemp2 - fVec1[1];
			output1[i0] = FAUSTFLOAT(fSlow1 * ((std::fabs(fTemp3) <= 0.001f) ? tanhf(0.5f * (fTemp2 + fVec1[1])) : (std::log(std::min<float>(3.4028235e+38f, coshf(fTemp2))) - std::log(std::min<float>(3.4028235e+38f, coshf(fVec1[1])))) / fTemp3));
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
		}
	}
};
dsp* makeFfl_aa_tan()    { return new Ffl_aa_tan(); }

/* link with : "" */
static float Ffl_aa_fold_faustpower2_f(float value) {
	return value * value;
}
class Ffl_aa_fold : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fVec1[2];
	int fSampleRate;
 public:
	Ffl_aa_fold() {}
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
		fHslider0 = FAUSTFLOAT(1e+01f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fHslider3 = FAUSTFLOAT(-4.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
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
	virtual Ffl_aa_fold* clone() {
		return new Ffl_aa_fold();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider0, FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Fold at", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0009f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Knee", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Output", &fHslider3, FAUSTFLOAT(-4.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.03f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = std::max<float>(1.1920929e-07f, float(fHslider1));
		float fSlow2 = std::max<float>(1.1920929e-07f, std::min<float>(1.0f, float(fHslider2)));
		int iSlow3 = fSlow2 < 1.0f;
		float fSlow4 = 0.5f / fSlow1;
		float fSlow5 = fSlow2 + -1.0f;
		float fSlow6 = ((std::fabs(fSlow5) < 0.5f) ? 2.0f * atanhf(fSlow5 / (fSlow2 + 1.0f)) : std::log(fSlow2));
		float fSlow7 = std::max<float>(-fSlow6, 1.1754944e-38f);
		float fSlow8 = 1.0f - fSlow2;
		float fSlow9 = 0.5f * (fSlow8 / fSlow1);
		float fSlow10 = 2.0f * (fSlow2 / std::max<float>(fSlow8, 1.1754944e-38f));
		float fSlow11 = Ffl_aa_fold_faustpower2_f(fSlow1);
		float fSlow12 = 0.5f * Ffl_aa_fold_faustpower2_f(fSlow0);
		float fSlow13 = std::pow(1e+01f, 0.05f * float(fHslider3));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fSlow0 * fTemp0;
			fVec0[0] = fTemp1;
			float fTemp2 = fTemp1 - fVec0[1];
			float fTemp3 = std::fabs(fVec0[1]);
			float fTemp4 = std::max<float>(0.0f, fTemp3 - fSlow1);
			float fTemp5 = fSlow9 * fTemp4;
			float fTemp6 = ((iSlow3) ? ((std::fabs(fTemp5) < 0.5f) ? 2.0f * atanhf(fSlow9 * (fTemp4 / (fTemp5 + 2.0f))) : std::log(fTemp5 + 1.0f)) / fSlow7 : fSlow4 * fTemp4);
			float fTemp7 = std::floor(fTemp6);
			float fTemp8 = fTemp6 - fTemp7;
			float fTemp9 = 0.5f * std::max<float>(-(fSlow6 * fTemp8), -8e+01f);
			float fTemp10 = ((iSlow3) ? fSlow10 * std::exp(fTemp9) * sinhf(fTemp9) : fTemp8);
			float fTemp11 = std::fabs(fTemp1);
			float fTemp12 = std::max<float>(0.0f, fTemp11 - fSlow1);
			float fTemp13 = fSlow9 * fTemp12;
			float fTemp14 = ((iSlow3) ? ((std::fabs(fTemp13) < 0.5f) ? 2.0f * atanhf(fSlow9 * (fTemp12 / (fTemp13 + 2.0f))) : std::log(fTemp13 + 1.0f)) / fSlow7 : fSlow4 * fTemp12);
			float fTemp15 = std::floor(fTemp14);
			float fTemp16 = fTemp14 - fTemp15;
			float fTemp17 = 0.5f * std::max<float>(-(fSlow6 * fTemp16), -8e+01f);
			float fTemp18 = ((iSlow3) ? fSlow10 * std::exp(fTemp17) * sinhf(fTemp17) : fTemp16);
			float fTemp19 = 0.5f * (fTemp1 + fVec0[1]);
			float fTemp20 = std::fabs(fTemp19);
			float fTemp21 = std::max<float>(0.0f, fTemp20 - fSlow1);
			float fTemp22 = fSlow9 * fTemp21;
			float fTemp23 = ((iSlow3) ? ((std::fabs(fTemp22) < 0.5f) ? 2.0f * atanhf(fSlow9 * (fTemp21 / (fTemp22 + 2.0f))) : std::log(fTemp22 + 1.0f)) / fSlow7 : fSlow4 * fTemp21);
			float fTemp24 = std::floor(fTemp23);
			float fTemp25 = fTemp23 - fTemp24;
			float fTemp26 = 0.5f * std::max<float>(-(fSlow6 * fTemp25), -8e+01f);
			output0[i0] = FAUSTFLOAT(fSlow13 * ((std::fabs(fTemp2) <= 0.001f) ? ((fTemp20 <= fSlow1) ? fTemp19 : fSlow1 * float((fTemp19 > 0.0f) - (fTemp19 < 0.0f)) * (1.0f - 2.0f * std::fmod(fTemp24, 2.0f)) * std::sin(3.1415927f * (0.5f - ((iSlow3) ? fSlow10 * std::exp(fTemp26) * sinhf(fTemp26) : fTemp25)))) : (((fTemp11 <= fSlow1) ? fSlow12 * Ffl_aa_fold_faustpower2_f(fTemp0) : fSlow11 * (0.63661975f * (1.0f - 2.0f * std::fmod(fTemp15, 2.0f)) * std::exp(-(fSlow6 * (fTemp15 + 1.0f))) * std::sin(3.1415927f * std::min<float>(fTemp18, 1.0f - fTemp18)) + 0.5f)) - ((fTemp3 <= fSlow1) ? 0.5f * Ffl_aa_fold_faustpower2_f(fVec0[1]) : fSlow11 * (0.63661975f * (1.0f - 2.0f * std::fmod(fTemp7, 2.0f)) * std::exp(-(fSlow6 * (fTemp7 + 1.0f))) * std::sin(3.1415927f * std::min<float>(fTemp10, 1.0f - fTemp10)) + 0.5f))) / fTemp2));
			float fTemp27 = float(input1[i0]);
			float fTemp28 = fSlow0 * fTemp27;
			fVec1[0] = fTemp28;
			float fTemp29 = fTemp28 - fVec1[1];
			float fTemp30 = std::fabs(fVec1[1]);
			float fTemp31 = std::max<float>(0.0f, fTemp30 - fSlow1);
			float fTemp32 = fSlow9 * fTemp31;
			float fTemp33 = ((iSlow3) ? ((std::fabs(fTemp32) < 0.5f) ? 2.0f * atanhf(fSlow9 * (fTemp31 / (fTemp32 + 2.0f))) : std::log(fTemp32 + 1.0f)) / fSlow7 : fSlow4 * fTemp31);
			float fTemp34 = std::floor(fTemp33);
			float fTemp35 = fTemp33 - fTemp34;
			float fTemp36 = 0.5f * std::max<float>(-(fSlow6 * fTemp35), -8e+01f);
			float fTemp37 = ((iSlow3) ? fSlow10 * std::exp(fTemp36) * sinhf(fTemp36) : fTemp35);
			float fTemp38 = std::fabs(fTemp28);
			float fTemp39 = std::max<float>(0.0f, fTemp38 - fSlow1);
			float fTemp40 = fSlow9 * fTemp39;
			float fTemp41 = ((iSlow3) ? ((std::fabs(fTemp40) < 0.5f) ? 2.0f * atanhf(fSlow9 * (fTemp39 / (fTemp40 + 2.0f))) : std::log(fTemp40 + 1.0f)) / fSlow7 : fSlow4 * fTemp39);
			float fTemp42 = std::floor(fTemp41);
			float fTemp43 = fTemp41 - fTemp42;
			float fTemp44 = 0.5f * std::max<float>(-(fSlow6 * fTemp43), -8e+01f);
			float fTemp45 = ((iSlow3) ? fSlow10 * std::exp(fTemp44) * sinhf(fTemp44) : fTemp43);
			float fTemp46 = 0.5f * (fTemp28 + fVec1[1]);
			float fTemp47 = std::fabs(fTemp46);
			float fTemp48 = std::max<float>(0.0f, fTemp47 - fSlow1);
			float fTemp49 = fSlow9 * fTemp48;
			float fTemp50 = ((iSlow3) ? ((std::fabs(fTemp49) < 0.5f) ? 2.0f * atanhf(fSlow9 * (fTemp48 / (fTemp49 + 2.0f))) : std::log(fTemp49 + 1.0f)) / fSlow7 : fSlow4 * fTemp48);
			float fTemp51 = std::floor(fTemp50);
			float fTemp52 = fTemp50 - fTemp51;
			float fTemp53 = 0.5f * std::max<float>(-(fSlow6 * fTemp52), -8e+01f);
			output1[i0] = FAUSTFLOAT(fSlow13 * ((std::fabs(fTemp29) <= 0.001f) ? ((fTemp47 <= fSlow1) ? fTemp46 : fSlow1 * float((fTemp46 > 0.0f) - (fTemp46 < 0.0f)) * (1.0f - 2.0f * std::fmod(fTemp51, 2.0f)) * std::sin(3.1415927f * (0.5f - ((iSlow3) ? fSlow10 * std::exp(fTemp53) * sinhf(fTemp53) : fTemp52)))) : (((fTemp38 <= fSlow1) ? fSlow12 * Ffl_aa_fold_faustpower2_f(fTemp27) : fSlow11 * (0.63661975f * (1.0f - 2.0f * std::fmod(fTemp42, 2.0f)) * std::exp(-(fSlow6 * (fTemp42 + 1.0f))) * std::sin(3.1415927f * std::min<float>(fTemp45, 1.0f - fTemp45)) + 0.5f)) - ((fTemp30 <= fSlow1) ? 0.5f * Ffl_aa_fold_faustpower2_f(fVec1[1]) : fSlow11 * (0.63661975f * (1.0f - 2.0f * std::fmod(fTemp34, 2.0f)) * std::exp(-(fSlow6 * (fTemp34 + 1.0f))) * std::sin(3.1415927f * std::min<float>(fTemp37, 1.0f - fTemp37)) + 0.5f))) / fTemp29));
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
		}
	}
};
dsp* makeFfl_aa_fold()    { return new Ffl_aa_fold(); }

/* link with : "" */
static float Ffl_aa_tri_faustpower2_f(float value) {
	return value * value;
}
class Ffl_aa_tri : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fVec1[2];
	int fSampleRate;
 public:
	Ffl_aa_tri() {}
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
		fHslider0 = FAUSTFLOAT(1e+01f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.2f);
		fHslider3 = FAUSTFLOAT(-6.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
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
	virtual Ffl_aa_tri* clone() {
		return new Ffl_aa_tri();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider0, FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Fold at", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0009f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Knee", &fHslider2, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Output", &fHslider3, FAUSTFLOAT(-6.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.03f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = std::max<float>(1.1920929e-07f, float(fHslider1));
		float fSlow2 = std::max<float>(1.1920929e-07f, std::min<float>(1.0f, float(fHslider2)));
		int iSlow3 = fSlow2 < 1.0f;
		float fSlow4 = 0.5f / fSlow1;
		float fSlow5 = fSlow2 + -1.0f;
		float fSlow6 = ((std::fabs(fSlow5) < 0.5f) ? 2.0f * atanhf(fSlow5 / (fSlow2 + 1.0f)) : std::log(fSlow2));
		float fSlow7 = std::max<float>(-fSlow6, 1.1754944e-38f);
		float fSlow8 = 1.0f - fSlow2;
		float fSlow9 = 0.5f * (fSlow8 / fSlow1);
		float fSlow10 = 2.0f * (fSlow2 / std::max<float>(fSlow8, 1.1754944e-38f));
		float fSlow11 = Ffl_aa_tri_faustpower2_f(fSlow1);
		float fSlow12 = 0.5f * Ffl_aa_tri_faustpower2_f(fSlow0);
		float fSlow13 = std::pow(1e+01f, 0.05f * float(fHslider3));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fSlow0 * fTemp0;
			fVec0[0] = fTemp1;
			float fTemp2 = fTemp1 - fVec0[1];
			float fTemp3 = std::fabs(fVec0[1]);
			float fTemp4 = std::max<float>(0.0f, fTemp3 - fSlow1);
			float fTemp5 = fSlow9 * fTemp4;
			float fTemp6 = ((iSlow3) ? ((std::fabs(fTemp5) < 0.5f) ? 2.0f * atanhf(fSlow9 * (fTemp4 / (fTemp5 + 2.0f))) : std::log(fTemp5 + 1.0f)) / fSlow7 : fSlow4 * fTemp4);
			float fTemp7 = std::floor(fTemp6);
			float fTemp8 = fTemp6 - fTemp7;
			float fTemp9 = 0.5f * std::max<float>(-(fSlow6 * fTemp8), -8e+01f);
			float fTemp10 = ((iSlow3) ? fSlow10 * std::exp(fTemp9) * sinhf(fTemp9) : fTemp8);
			float fTemp11 = std::fabs(fTemp1);
			float fTemp12 = std::max<float>(0.0f, fTemp11 - fSlow1);
			float fTemp13 = fSlow9 * fTemp12;
			float fTemp14 = ((iSlow3) ? ((std::fabs(fTemp13) < 0.5f) ? 2.0f * atanhf(fSlow9 * (fTemp12 / (fTemp13 + 2.0f))) : std::log(fTemp13 + 1.0f)) / fSlow7 : fSlow4 * fTemp12);
			float fTemp15 = std::floor(fTemp14);
			float fTemp16 = fTemp14 - fTemp15;
			float fTemp17 = 0.5f * std::max<float>(-(fSlow6 * fTemp16), -8e+01f);
			float fTemp18 = ((iSlow3) ? fSlow10 * std::exp(fTemp17) * sinhf(fTemp17) : fTemp16);
			float fTemp19 = 0.5f * (fTemp1 + fVec0[1]);
			float fTemp20 = std::fabs(fTemp19);
			float fTemp21 = std::max<float>(0.0f, fTemp20 - fSlow1);
			float fTemp22 = fSlow9 * fTemp21;
			float fTemp23 = ((iSlow3) ? ((std::fabs(fTemp22) < 0.5f) ? 2.0f * atanhf(fSlow9 * (fTemp21 / (fTemp22 + 2.0f))) : std::log(fTemp22 + 1.0f)) / fSlow7 : fSlow4 * fTemp21);
			float fTemp24 = std::floor(fTemp23);
			float fTemp25 = fTemp23 - fTemp24;
			float fTemp26 = 0.5f * std::max<float>(-(fSlow6 * fTemp25), -8e+01f);
			output0[i0] = FAUSTFLOAT(fSlow13 * ((std::fabs(fTemp2) <= 0.001f) ? ((fTemp20 <= fSlow1) ? fTemp19 : fSlow1 * float((fTemp19 > 0.0f) - (fTemp19 < 0.0f)) * (1.0f - 2.0f * std::fmod(fTemp24, 2.0f)) * (1.0f - 2.0f * ((iSlow3) ? fSlow10 * std::exp(fTemp26) * sinhf(fTemp26) : fTemp25))) : (((fTemp11 <= fSlow1) ? fSlow12 * Ffl_aa_tri_faustpower2_f(fTemp0) : fSlow11 * (2.0f * (1.0f - 2.0f * std::fmod(fTemp15, 2.0f)) * std::exp(-(fSlow6 * (fTemp15 + 1.0f))) * fTemp18 * (1.0f - fTemp18) + 0.5f)) - ((fTemp3 <= fSlow1) ? 0.5f * Ffl_aa_tri_faustpower2_f(fVec0[1]) : fSlow11 * (2.0f * (1.0f - 2.0f * std::fmod(fTemp7, 2.0f)) * std::exp(-(fSlow6 * (fTemp7 + 1.0f))) * fTemp10 * (1.0f - fTemp10) + 0.5f))) / fTemp2));
			float fTemp27 = float(input1[i0]);
			float fTemp28 = fSlow0 * fTemp27;
			fVec1[0] = fTemp28;
			float fTemp29 = fTemp28 - fVec1[1];
			float fTemp30 = std::fabs(fVec1[1]);
			float fTemp31 = std::max<float>(0.0f, fTemp30 - fSlow1);
			float fTemp32 = fSlow9 * fTemp31;
			float fTemp33 = ((iSlow3) ? ((std::fabs(fTemp32) < 0.5f) ? 2.0f * atanhf(fSlow9 * (fTemp31 / (fTemp32 + 2.0f))) : std::log(fTemp32 + 1.0f)) / fSlow7 : fSlow4 * fTemp31);
			float fTemp34 = std::floor(fTemp33);
			float fTemp35 = fTemp33 - fTemp34;
			float fTemp36 = 0.5f * std::max<float>(-(fSlow6 * fTemp35), -8e+01f);
			float fTemp37 = ((iSlow3) ? fSlow10 * std::exp(fTemp36) * sinhf(fTemp36) : fTemp35);
			float fTemp38 = std::fabs(fTemp28);
			float fTemp39 = std::max<float>(0.0f, fTemp38 - fSlow1);
			float fTemp40 = fSlow9 * fTemp39;
			float fTemp41 = ((iSlow3) ? ((std::fabs(fTemp40) < 0.5f) ? 2.0f * atanhf(fSlow9 * (fTemp39 / (fTemp40 + 2.0f))) : std::log(fTemp40 + 1.0f)) / fSlow7 : fSlow4 * fTemp39);
			float fTemp42 = std::floor(fTemp41);
			float fTemp43 = fTemp41 - fTemp42;
			float fTemp44 = 0.5f * std::max<float>(-(fSlow6 * fTemp43), -8e+01f);
			float fTemp45 = ((iSlow3) ? fSlow10 * std::exp(fTemp44) * sinhf(fTemp44) : fTemp43);
			float fTemp46 = 0.5f * (fTemp28 + fVec1[1]);
			float fTemp47 = std::fabs(fTemp46);
			float fTemp48 = std::max<float>(0.0f, fTemp47 - fSlow1);
			float fTemp49 = fSlow9 * fTemp48;
			float fTemp50 = ((iSlow3) ? ((std::fabs(fTemp49) < 0.5f) ? 2.0f * atanhf(fSlow9 * (fTemp48 / (fTemp49 + 2.0f))) : std::log(fTemp49 + 1.0f)) / fSlow7 : fSlow4 * fTemp48);
			float fTemp51 = std::floor(fTemp50);
			float fTemp52 = fTemp50 - fTemp51;
			float fTemp53 = 0.5f * std::max<float>(-(fSlow6 * fTemp52), -8e+01f);
			output1[i0] = FAUSTFLOAT(fSlow13 * ((std::fabs(fTemp29) <= 0.001f) ? ((fTemp47 <= fSlow1) ? fTemp46 : fSlow1 * float((fTemp46 > 0.0f) - (fTemp46 < 0.0f)) * (1.0f - 2.0f * std::fmod(fTemp51, 2.0f)) * (1.0f - 2.0f * ((iSlow3) ? fSlow10 * std::exp(fTemp53) * sinhf(fTemp53) : fTemp52))) : (((fTemp38 <= fSlow1) ? fSlow12 * Ffl_aa_tri_faustpower2_f(fTemp27) : fSlow11 * (2.0f * (1.0f - 2.0f * std::fmod(fTemp42, 2.0f)) * std::exp(-(fSlow6 * (fTemp42 + 1.0f))) * fTemp45 * (1.0f - fTemp45) + 0.5f)) - ((fTemp30 <= fSlow1) ? 0.5f * Ffl_aa_tri_faustpower2_f(fVec1[1]) : fSlow11 * (2.0f * (1.0f - 2.0f * std::fmod(fTemp34, 2.0f)) * std::exp(-(fSlow6 * (fTemp34 + 1.0f))) * fTemp37 * (1.0f - fTemp37) + 0.5f))) / fTemp29));
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
		}
	}
};
dsp* makeFfl_aa_tri()    { return new Ffl_aa_tri(); }

class Ffl_aa_hyp : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	FAUSTFLOAT fHslider1;
	float fVec1[2];
	int fSampleRate;
 public:
	Ffl_aa_hyp() {}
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
		fHslider0 = FAUSTFLOAT(16.0f);
		fHslider1 = FAUSTFLOAT(-2.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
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
	virtual Ffl_aa_hyp* clone() {
		return new Ffl_aa_hyp();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider0, FAUSTFLOAT(16.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(36.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Output", &fHslider1, FAUSTFLOAT(-2.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.03f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = std::pow(1e+01f, 0.05f * float(fHslider1));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow0 * float(input0[i0]);
			fVec0[0] = fTemp0;
			float fTemp1 = fTemp0 - fVec0[1];
			float fTemp2 = std::fabs(fVec0[1]);
			float fTemp3 = std::fabs(fTemp0);
			float fTemp4 = fTemp0 + fVec0[1];
			output0[i0] = FAUSTFLOAT(fSlow1 * ((std::fabs(fTemp1) <= 0.001f) ? 0.5f * (fTemp4 / (std::fabs(0.5f * fTemp4) + 1.0f)) : (fTemp3 + std::log(fTemp2 + 1.0f) - (std::log(fTemp3 + 1.0f) + fTemp2)) / fTemp1));
			float fTemp5 = fSlow0 * float(input1[i0]);
			fVec1[0] = fTemp5;
			float fTemp6 = fTemp5 - fVec1[1];
			float fTemp7 = std::fabs(fVec1[1]);
			float fTemp8 = std::fabs(fTemp5);
			float fTemp9 = fTemp5 + fVec1[1];
			output1[i0] = FAUSTFLOAT(fSlow1 * ((std::fabs(fTemp6) <= 0.001f) ? 0.5f * (fTemp9 / (std::fabs(0.5f * fTemp9) + 1.0f)) : (fTemp8 + std::log(fTemp7 + 1.0f) - (std::log(fTemp8 + 1.0f) + fTemp7)) / fTemp6));
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
		}
	}
};
dsp* makeFfl_aa_hyp()    { return new Ffl_aa_hyp(); }

/* link with : "" */
static float Ffl_aa_asinh_faustpower2_f(float value) {
	return value * value;
}
class Ffl_aa_asinh : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	FAUSTFLOAT fHslider1;
	float fVec1[2];
	int fSampleRate;
 public:
	Ffl_aa_asinh() {}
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
		fHslider0 = FAUSTFLOAT(18.0f);
		fHslider1 = FAUSTFLOAT(-1e+01f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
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
	virtual Ffl_aa_asinh* clone() {
		return new Ffl_aa_asinh();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider0, FAUSTFLOAT(18.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.04f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Output", &fHslider1, FAUSTFLOAT(-1e+01f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.036f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = std::pow(1e+01f, 0.05f * float(fHslider1));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fSlow0 * fTemp0;
			fVec0[0] = fTemp1;
			float fTemp2 = fTemp1 - fVec0[1];
			output0[i0] = FAUSTFLOAT(fSlow1 * ((std::fabs(fTemp2) <= 0.001f) ? asinhf(0.5f * (fTemp1 + fVec0[1])) : (fSlow0 * fTemp0 * asinhf(fTemp1) + std::sqrt(Ffl_aa_asinh_faustpower2_f(fVec0[1]) + 1.0f) - (std::sqrt(Ffl_aa_asinh_faustpower2_f(fTemp1) + 1.0f) + fVec0[1] * asinhf(fVec0[1]))) / fTemp2));
			float fTemp3 = float(input1[i0]);
			float fTemp4 = fSlow0 * fTemp3;
			fVec1[0] = fTemp4;
			float fTemp5 = fTemp4 - fVec1[1];
			output1[i0] = FAUSTFLOAT(fSlow1 * ((std::fabs(fTemp5) <= 0.001f) ? asinhf(0.5f * (fTemp4 + fVec1[1])) : (fSlow0 * fTemp3 * asinhf(fTemp4) + std::sqrt(Ffl_aa_asinh_faustpower2_f(fVec1[1]) + 1.0f) - (std::sqrt(Ffl_aa_asinh_faustpower2_f(fTemp4) + 1.0f) + fVec1[1] * asinhf(fVec1[1]))) / fTemp5));
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
		}
	}
};
dsp* makeFfl_aa_asinh()    { return new Ffl_aa_asinh(); }

class Ffl_mesh : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fRec48[2];
	float fRec50[2];
	float fRec52[2];
	float fRec55[2];
	float fRec57[2];
	float fRec58[2];
	float fRec61[2];
	float fRec63[2];
	float fRec16[2];
	float fRec17[2];
	float fRec20[2];
	float fRec21[2];
	float fRec64[2];
	float fRec66[2];
	float fRec68[2];
	float fRec71[2];
	float fRec73[2];
	float fRec74[2];
	float fRec77[2];
	float fRec79[2];
	float fRec24[2];
	float fRec25[2];
	float fRec30[2];
	float fRec31[2];
	float fRec80[2];
	float fRec82[2];
	float fRec84[2];
	float fRec87[2];
	float fRec89[2];
	float fRec90[2];
	float fRec93[2];
	float fRec95[2];
	float fRec34[2];
	float fRec35[2];
	float fRec36[2];
	float fRec37[2];
	float fRec96[2];
	float fRec98[2];
	float fRec100[2];
	float fRec103[2];
	float fRec105[2];
	float fRec106[2];
	float fRec109[2];
	float fRec111[2];
	float fRec42[2];
	float fRec43[2];
	float fRec46[2];
	float fRec47[2];
	float fRec0[2];
	float fRec1[2];
	float fRec2[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	float fRec11[2];
	float fRec12[2];
	float fRec13[2];
	float fRec14[2];
	float fRec15[2];
	FAUSTFLOAT fHslider1;
	int fSampleRate;
 public:
	Ffl_mesh() {}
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
		fHslider0 = FAUSTFLOAT(0.992f);
		fHslider1 = FAUSTFLOAT(0.5f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec48[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec50[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec52[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec55[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec57[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec58[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec61[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec63[l7] = 0.0f;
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
			fRec64[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec66[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec68[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec71[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec73[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec74[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec77[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec79[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec24[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec25[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec30[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec31[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec80[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec82[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec84[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec87[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec89[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec90[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec93[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec95[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec34[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec35[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec36[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec37[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec96[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec98[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec100[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec103[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec105[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec106[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec109[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec111[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec42[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec43[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec46[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec47[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec0[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec1[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec2[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec3[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec4[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec5[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec6[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec7[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec8[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec9[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec10[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec11[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec12[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec13[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec14[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec15[l63] = 0.0f;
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
	virtual Ffl_mesh* clone() {
		return new Ffl_mesh();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Ring", &fHslider0, FAUSTFLOAT(0.992f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.9995f), FAUSTFLOAT(9.95e-05f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = 0.12f * fSlow1;
		float fSlow3 = 0.5f * (1.0f - fSlow1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			float fTemp1 = 0.5f * fTemp0;
			float fTemp2 = 0.5f * (fSlow0 * (fRec0[1] + fRec8[1]) + fTemp0 + fRec57[1] + fRec55[1]);
			fRec48[0] = fTemp2 - (fTemp1 + fSlow0 * fRec0[1]);
			float fRec49 = fTemp2 - fRec57[1];
			fRec50[0] = fTemp2 - (fTemp1 + fSlow0 * fRec8[1]);
			float fRec51 = fTemp2 - fRec55[1];
			float fTemp3 = fTemp1 + fSlow0 * fRec1[1];
			float fTemp4 = 0.5f * (fTemp3 + fRec61[1] + fRec50[1] + fRec30[1]);
			fRec52[0] = fTemp4 - fTemp3;
			float fRec53 = fTemp4 - fRec61[1];
			float fRec54 = fTemp4 - fRec50[1];
			fRec55[0] = fTemp4 - fRec30[1];
			float fTemp5 = fSlow0 * fRec9[1];
			float fTemp6 = 0.5f * (fTemp5 + fRec34[1] + fTemp1 + fRec48[1] + fRec63[1]);
			float fRec56 = fTemp6 - fRec48[1];
			fRec57[0] = fTemp6 - fRec34[1];
			fRec58[0] = fTemp6 - (fTemp1 + fTemp5);
			float fRec59 = fTemp6 - fRec63[1];
			float fTemp7 = 0.5f * (fRec52[1] + fRec35[1] + fRec58[1] + fRec31[1]);
			float fRec60 = fTemp7 - fRec52[1];
			fRec61[0] = fTemp7 - fRec35[1];
			float fRec62 = fTemp7 - fRec58[1];
			fRec63[0] = fTemp7 - fRec31[1];
			fRec16[0] = fRec56;
			fRec17[0] = fRec59;
			float fRec18 = fRec49;
			float fRec19 = fRec53;
			fRec20[0] = fRec54;
			fRec21[0] = fRec62;
			float fRec22 = fRec51;
			float fRec23 = fRec60;
			float fTemp8 = fTemp1 + fSlow0 * fRec2[1];
			float fTemp9 = 0.5f * (fTemp8 + fRec73[1] + fRec20[1] + fRec71[1]);
			fRec64[0] = fTemp9 - fTemp8;
			float fRec65 = fTemp9 - fRec73[1];
			fRec66[0] = fTemp9 - fRec20[1];
			float fRec67 = fTemp9 - fRec71[1];
			float fTemp10 = 0.5f * (fSlow0 * (fRec3[1] + fRec12[1]) + fRec66[1] + fTemp0 + fRec77[1]);
			fRec68[0] = fTemp10 - (fTemp1 + fSlow0 * fRec3[1]);
			float fRec69 = fTemp10 - fRec77[1];
			float fRec70 = fTemp10 - fRec66[1];
			fRec71[0] = fTemp10 - (fTemp1 + fSlow0 * fRec12[1]);
			float fTemp11 = 0.5f * (fRec64[1] + fRec42[1] + fRec21[1] + fRec79[1]);
			float fRec72 = fTemp11 - fRec64[1];
			fRec73[0] = fTemp11 - fRec42[1];
			fRec74[0] = fTemp11 - fRec21[1];
			float fRec75 = fTemp11 - fRec79[1];
			float fTemp12 = fSlow0 * fRec13[1];
			float fTemp13 = 0.5f * (fTemp12 + fRec74[1] + fRec43[1] + fTemp1 + fRec68[1]);
			float fRec76 = fTemp13 - fRec68[1];
			fRec77[0] = fTemp13 - fRec43[1];
			float fRec78 = fTemp13 - fRec74[1];
			fRec79[0] = fTemp13 - (fTemp1 + fTemp12);
			fRec24[0] = fRec72;
			fRec25[0] = fRec75;
			float fRec26 = fRec65;
			float fRec27 = fRec69;
			float fRec28 = fRec70;
			float fRec29 = fRec78;
			fRec30[0] = fRec67;
			fRec31[0] = fRec76;
			float fTemp14 = fSlow0 * fRec10[1];
			float fTemp15 = 0.5f * (fTemp14 + fRec89[1] + fTemp1 + fRec16[1] + fRec87[1]);
			fRec80[0] = fTemp15 - fRec16[1];
			float fRec81 = fTemp15 - fRec89[1];
			fRec82[0] = fTemp15 - (fTemp1 + fTemp14);
			float fRec83 = fTemp15 - fRec87[1];
			float fTemp16 = 0.5f * (fRec17[1] + fRec93[1] + fRec82[1] + fRec46[1]);
			fRec84[0] = fTemp16 - fRec17[1];
			float fRec85 = fTemp16 - fRec93[1];
			float fRec86 = fTemp16 - fRec82[1];
			fRec87[0] = fTemp16 - fRec46[1];
			float fTemp17 = 0.5f * (fSlow0 * (fRec4[1] + fRec11[1]) + fTemp0 + fRec80[1] + fRec95[1]);
			float fRec88 = fTemp17 - fRec80[1];
			fRec89[0] = fTemp17 - (fTemp1 + fSlow0 * fRec4[1]);
			fRec90[0] = fTemp17 - (fTemp1 + fSlow0 * fRec11[1]);
			float fRec91 = fTemp17 - fRec95[1];
			float fTemp18 = fSlow0 * fRec5[1];
			float fTemp19 = 0.5f * (fTemp18 + fTemp1 + fRec84[1] + fRec90[1] + fRec47[1]);
			float fRec92 = fTemp19 - fRec84[1];
			fRec93[0] = fTemp19 - (fTemp1 + fTemp18);
			float fRec94 = fTemp19 - fRec90[1];
			fRec95[0] = fTemp19 - fRec47[1];
			float fRec32 = fRec88;
			float fRec33 = fRec91;
			fRec34[0] = fRec81;
			fRec35[0] = fRec85;
			fRec36[0] = fRec86;
			fRec37[0] = fRec94;
			float fRec38 = fRec83;
			float fRec39 = fRec92;
			float fTemp20 = 0.5f * (fRec24[1] + fRec105[1] + fRec36[1] + fRec103[1]);
			fRec96[0] = fTemp20 - fRec24[1];
			float fRec97 = fTemp20 - fRec105[1];
			fRec98[0] = fTemp20 - fRec36[1];
			float fRec99 = fTemp20 - fRec103[1];
			float fTemp21 = fSlow0 * fRec14[1];
			float fTemp22 = 0.5f * (fTemp21 + fRec98[1] + fRec109[1] + fTemp1 + fRec25[1]);
			fRec100[0] = fTemp22 - fRec25[1];
			float fRec101 = fTemp22 - fRec109[1];
			float fRec102 = fTemp22 - fRec98[1];
			fRec103[0] = fTemp22 - (fTemp1 + fTemp21);
			float fTemp23 = fSlow0 * fRec6[1];
			float fTemp24 = 0.5f * (fTemp23 + fTemp1 + fRec96[1] + fRec37[1] + fRec111[1]);
			float fRec104 = fTemp24 - fRec96[1];
			fRec105[0] = fTemp24 - (fTemp1 + fTemp23);
			fRec106[0] = fTemp24 - fRec37[1];
			float fRec107 = fTemp24 - fRec111[1];
			float fTemp25 = 0.5f * (fSlow0 * (fRec7[1] + fRec15[1]) + fRec106[1] + fTemp0 + fRec100[1]);
			float fRec108 = fTemp25 - fRec100[1];
			fRec109[0] = fTemp25 - (fTemp1 + fSlow0 * fRec7[1]);
			float fRec110 = fTemp25 - fRec106[1];
			fRec111[0] = fTemp25 - (fTemp1 + fSlow0 * fRec15[1]);
			float fRec40 = fRec104;
			float fRec41 = fRec107;
			fRec42[0] = fRec97;
			fRec43[0] = fRec101;
			float fRec44 = fRec102;
			float fRec45 = fRec110;
			fRec46[0] = fRec99;
			fRec47[0] = fRec108;
			fRec0[0] = fRec32;
			fRec1[0] = fRec33;
			fRec2[0] = fRec38;
			fRec3[0] = fRec39;
			fRec4[0] = fRec18;
			fRec5[0] = fRec19;
			fRec6[0] = fRec26;
			fRec7[0] = fRec27;
			fRec8[0] = fRec28;
			fRec9[0] = fRec29;
			fRec10[0] = fRec44;
			fRec11[0] = fRec45;
			fRec12[0] = fRec22;
			fRec13[0] = fRec23;
			fRec14[0] = fRec40;
			fRec15[0] = fRec41;
			float fTemp26 = fSlow3 * fTemp0 + fSlow2 * (fRec0[0] + fRec1[0] + fRec2[0] + fRec3[0] + fRec4[0] + fRec5[0] + fRec6[0] + fRec7[0] + fRec8[0] + fRec9[0] + fRec10[0] + fRec11[0] + fRec12[0] + fRec13[0] + fRec14[0] + fRec15[0]);
			output0[i0] = FAUSTFLOAT(fTemp26);
			output1[i0] = FAUSTFLOAT(fTemp26);
			fRec48[1] = fRec48[0];
			fRec50[1] = fRec50[0];
			fRec52[1] = fRec52[0];
			fRec55[1] = fRec55[0];
			fRec57[1] = fRec57[0];
			fRec58[1] = fRec58[0];
			fRec61[1] = fRec61[0];
			fRec63[1] = fRec63[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec64[1] = fRec64[0];
			fRec66[1] = fRec66[0];
			fRec68[1] = fRec68[0];
			fRec71[1] = fRec71[0];
			fRec73[1] = fRec73[0];
			fRec74[1] = fRec74[0];
			fRec77[1] = fRec77[0];
			fRec79[1] = fRec79[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec80[1] = fRec80[0];
			fRec82[1] = fRec82[0];
			fRec84[1] = fRec84[0];
			fRec87[1] = fRec87[0];
			fRec89[1] = fRec89[0];
			fRec90[1] = fRec90[0];
			fRec93[1] = fRec93[0];
			fRec95[1] = fRec95[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec96[1] = fRec96[0];
			fRec98[1] = fRec98[0];
			fRec100[1] = fRec100[0];
			fRec103[1] = fRec103[0];
			fRec105[1] = fRec105[0];
			fRec106[1] = fRec106[0];
			fRec109[1] = fRec109[0];
			fRec111[1] = fRec111[0];
			fRec42[1] = fRec42[0];
			fRec43[1] = fRec43[0];
			fRec46[1] = fRec46[0];
			fRec47[1] = fRec47[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
		}
	}
};
dsp* makeFfl_mesh()    { return new Ffl_mesh(); }

static float Ffl_blower_faustpower2_f(float value) {
	return value * value;
}
class Ffl_blower : public dsp {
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
	float fVec3[2];
	float fRec4[2];
	float fVec4[2];
	float fRec5[2];
	float fVec5[2];
	float fRec6[2];
	FAUSTFLOAT fHslider2;
 public:
	Ffl_blower() {}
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
		fHslider0 = FAUSTFLOAT(0.08f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(0.6f);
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
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fVec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec6[l12] = 0.0f;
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
	virtual Ffl_blower* clone() {
		return new Ffl_blower();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Size", &fHslider0, FAUSTFLOAT(0.08f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.4f), FAUSTFLOAT(0.00039f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Scatter", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst1 / float(fHslider0);
		float fSlow1 = 1.0737418e+09f * (fSlow0 - std::rint(fSlow0));
		float fSlow2 = std::floor(fSlow1);
		int iSlow3 = int(16777216.0f * (fSlow1 - fSlow2));
		int iSlow4 = int(fSlow2);
		float fSlow5 = 0.9f * float(fHslider1);
		float fSlow6 = float(fHslider2);
		float fSlow7 = 0.35f * fSlow6;
		float fSlow8 = 0.5f * (1.0f - fSlow6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow4 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec0[0] >> 6);
			float fTemp3 = fTemp2 + (0.75f - std::floor(fTemp2 + 0.75f));
			fVec1[0] = fTemp3;
			float fTemp4 = float(input0[i0]) + float(input1[i0]);
			fVec2[IOTA0 & 131071] = fTemp4;
			iRec3[0] = 1103515245 * iRec3[1] + 12345;
			float fTemp5 = 2.3283064e-10f * float(iRec3[0]) + 0.5f;
			fRec2[0] = ((fTemp3 < fVec1[1]) ? fTemp5 : fRec2[1]);
			float fTemp6 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * fRec2[0] + 0.02f), 1.31e+05f));
			int iTemp7 = int(std::min<float>(131073.0f, fTemp6));
			float fTemp8 = std::floor(fTemp6);
			float fTemp9 = fTemp2 + (0.5f - std::floor(fTemp2 + 0.5f));
			fVec3[0] = fTemp9;
			fRec4[0] = ((fTemp9 < fVec3[1]) ? fTemp5 : fRec4[1]);
			float fTemp10 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * fRec4[0] + 0.02f), 1.31e+05f));
			int iTemp11 = int(std::min<float>(131073.0f, fTemp10));
			float fTemp12 = std::floor(fTemp10);
			float fTemp13 = fTemp2 + (0.25f - std::floor(fTemp2 + 0.25f));
			fVec4[0] = fTemp13;
			fRec5[0] = ((fTemp13 < fVec4[1]) ? fTemp5 : fRec5[1]);
			float fTemp14 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * fRec5[0] + 0.02f), 1.31e+05f));
			int iTemp15 = int(std::min<float>(131073.0f, fTemp14));
			float fTemp16 = std::floor(fTemp14);
			float fTemp17 = fTemp2 - std::floor(fTemp2);
			fVec5[0] = fTemp17;
			fRec6[0] = ((fTemp17 < fVec5[1]) ? fTemp5 : fRec6[1]);
			float fTemp18 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * fRec6[0] + 0.02f), 1.31e+05f));
			int iTemp19 = int(std::min<float>(131073.0f, fTemp18));
			float fTemp20 = std::floor(fTemp18);
			float fTemp21 = fSlow8 * fTemp4 + fSlow7 * ((fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp19))) & 131071] * (fTemp20 + (1.0f - fTemp18)) + (fTemp18 - fTemp20) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp19 + 1))) & 131071]) * Ffl_blower_faustpower2_f(std::sin(3.1415927f * fTemp17)) + (fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp15))) & 131071] * (fTemp16 + (1.0f - fTemp14)) + (fTemp14 - fTemp16) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp15 + 1))) & 131071]) * Ffl_blower_faustpower2_f(std::sin(3.1415927f * fTemp13)) + (fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp11))) & 131071] * (fTemp12 + (1.0f - fTemp10)) + (fTemp10 - fTemp12) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp11 + 1))) & 131071]) * Ffl_blower_faustpower2_f(std::sin(3.1415927f * fTemp9)) + (fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp7))) & 131071] * (fTemp8 + (1.0f - fTemp6)) + (fTemp6 - fTemp8) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp7 + 1))) & 131071]) * Ffl_blower_faustpower2_f(std::sin(3.1415927f * fTemp3)));
			output0[i0] = FAUSTFLOAT(fTemp21);
			output1[i0] = FAUSTFLOAT(fTemp21);
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			fVec1[1] = fVec1[0];
			IOTA0 = IOTA0 + 1;
			iRec3[1] = iRec3[0];
			fRec2[1] = fRec2[0];
			fVec3[1] = fVec3[0];
			fRec4[1] = fRec4[0];
			fVec4[1] = fVec4[0];
			fRec5[1] = fRec5[0];
			fVec5[1] = fVec5[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFfl_blower()    { return new Ffl_blower(); }

/* link with : "" */
const static float fFfi_logicfmSIG0Wave0[1280] = {1.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,1.0918f,0.0f,0.1213f,0.0f,0.0437f,0.0f,0.0223f,0.0f,0.0135f,0.0f,0.009f,0.0f,0.0064f,0.0f,0.0048f,0.0f,0.0038f,0.0f,0.003f,0.0f,0.0025f,0.0f,0.002f,0.0f,0.0017f,0.0f,0.0015f,0.0f,0.0013f,0.0f,0.0011f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.7261f,0.0235f,0.0169f,0.1868f,0.0206f,0.0092f,0.0847f,0.1021f,0.0293f,0.0258f,0.0444f,0.0199f,0.0134f,0.0464f,0.0252f,0.0101f,0.0059f,0.0214f,0.0199f,0.095f,0.0106f,0.0086f,0.0069f,0.003f,0.0018f,0.001f,0.0f,0.0f,0.0016f,0.0012f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.8265f,0.2712f,0.1251f,0.0348f,0.0134f,0.0169f,0.0177f,0.0598f,0.0296f,0.0787f,0.0498f,0.0245f,0.0197f,0.046f,0.0173f,0.016f,0.009f,0.0145f,0.0123f,0.02f,0.0081f,0.0241f,0.0061f,0.007f,0.0071f,0.0156f,0.006f,0.0058f,0.0068f,0.0062f,0.0067f,0.0126f,0.0062f,0.0158f,0.0071f,0.0057f,0.0063f,0.0072f,0.0065f,0.0089f,0.0061f,0.0081f,0.0063f,0.0139f,0.0066f,0.0113f,0.0057f,0.0033f,0.0066f,0.0014f,0.0049f,0.0122f,0.0067f,0.0085f,0.0046f,0.0122f,0.007f,0.008f,0.0042f,0.0035f,0.0069f,0.003f,0.0032f,0.0145f,0.007f,0.0084f,0.0033f,0.0112f,0.0076f,0.0084f,0.0032f,0.004f,0.0065f,0.0025f,0.0024f,0.0128f,0.0058f,0.0078f,0.0029f,0.0086f,0.006f,0.0066f,0.004f,0.0022f,0.0048f,0.0015f,0.0035f,0.0057f,0.0038f,0.005f,0.0033f,0.0045f,0.0036f,0.0034f,0.0033f,0.0026f,0.0033f,0.0027f,0.0031f,0.0034f,0.003f,0.003f,0.0028f,0.0029f,0.0028f,0.0024f,0.0026f,0.0024f,0.0025f,0.0023f,0.0024f,0.0025f,0.0023f,0.0022f,0.0022f,0.0022f,0.0021f,0.002f,0.002f,0.0019f,0.0018f,0.0018f,0.0018f,0.0018f,0.0017f,0.0016f,0.0016f,0.0016f,0.2705f,0.3097f,0.0724f,0.1064f,0.0136f,0.0775f,0.0422f,0.036f,0.0493f,0.0247f,0.0555f,0.0307f,0.0585f,0.0583f,0.0559f,0.0556f,0.0555f,0.0478f,0.045f,0.0396f,0.0449f,0.0322f,0.0541f,0.0205f,0.0488f,0.013f,0.034f,0.0062f,0.0265f,0.0018f,0.0198f,0.0016f,0.0119f,0.001f,0.0088f,0.0014f,0.0061f,0.0f,0.0019f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0713f,0.2731f,0.0522f,0.0075f,0.0255f,0.0297f,0.0327f,0.0654f,0.1212f,0.1166f,0.049f,0.1284f,0.0945f,0.1304f,0.1214f,0.0649f,0.0275f,0.0195f,0.0493f,0.0283f,0.0124f,0.0116f,0.0043f,0.0047f,0.0f,0.0011f,0.0021f,0.0028f,0.0022f,0.0015f,0.002f,0.0f,0.0014f,0.0067f,0.018f,0.0339f,0.0414f,0.0268f,0.0034f,0.0095f,0.008f,0.024f,0.0411f,0.0337f,0.0161f,0.0089f,0.0088f,0.0083f,0.0052f,0.0022f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0011f,0.0029f,0.0055f,0.008f,0.007f,0.0034f,0.0f,0.0019f,0.0013f,0.003f,0.0074f,0.0077f,0.0058f,0.0027f,0.0011f,0.0013f,0.0013f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0013f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.5416f,0.2485f,0.4455f,0.0f,0.0f,0.0f,0.0f,0.2146f,0.0f,0.0f,0.0f,0.0907f,0.0f,0.0f,0.0f,0.0378f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0312f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.3891f,0.097f,0.4349f,0.1264f,0.0206f,0.1983f,0.0011f,0.2657f,0.0055f,0.0076f,0.0f,0.0166f,0.0065f,0.0036f,0.0f,0.0117f,0.0016f,0.0048f,0.0039f,0.0f,0.0036f,0.003f,0.0014f,0.001f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0058f,0.0459f,0.046f,0.0304f,0.0076f,0.3976f,0.0072f,0.0341f,0.0147f,0.0337f,0.0062f,0.19f,0.008f,0.0291f,0.0084f,0.0355f,0.0052f,0.1187f,0.0081f,0.0262f,0.006f,0.0364f,0.0054f,0.0796f,0.0077f,0.0231f,0.0048f,0.0358f,0.0034f,0.0568f,0.0074f,0.0209f,0.0048f,0.0355f,0.0026f,0.0413f,0.007f,0.0179f,0.0048f,0.034f,0.0018f,0.0298f,0.0065f,0.0151f,0.0052f,0.032f,0.0018f,0.0204f,0.006f,0.012f,0.0048f,0.0294f,0.0017f,0.0134f,0.0051f,0.0092f,0.0046f,0.0256f,0.0018f,0.0084f,0.0043f,0.0066f,0.0043f,0.0215f,0.002f,0.0047f,0.0036f,0.0042f,0.004f,0.0179f,0.002f,0.0021f,0.0029f,0.0025f,0.0032f,0.014f,0.0019f,0.0f,0.0023f,0.0012f,0.0025f,0.0108f,0.0016f,0.0011f,0.0018f,0.0011f,0.0019f,0.0076f,0.0015f,0.0012f,0.0016f,0.0015f,0.0013f,0.0055f,0.0013f,0.0013f,0.0013f,0.0014f,0.001f,0.0036f,0.001f,0.0012f,0.0f,0.0014f,0.0f,0.0024f,0.0f,0.0011f,0.0f,0.0013f,0.0f,0.0018f,0.0f,0.0f,0.0f,0.0012f,0.0f,0.0013f,0.0f,0.0f,0.0f,0.0014f,0.0f,0.001f,0.0f,0.0f,0.0f,0.0f,0.3447f,0.0014f,0.0069f,0.0013f,0.0158f,0.0019f,0.0551f,0.5337f,0.0607f,0.0025f,0.023f,0.009f,0.0157f,0.0292f,0.1205f,0.0304f,0.0096f,0.01f,0.0069f,0.0058f,0.0049f,0.0031f,0.0082f,0.0041f,0.0041f,0.0017f,0.0063f,0.0035f,0.0043f,0.0032f,0.0045f,0.0019f,0.0052f,0.003f,0.0028f,0.0028f,0.0026f,0.0023f,0.0f,0.0048f,0.0014f,0.0f,0.0027f,0.0016f,0.0025f,0.0f,0.0033f,0.0012f,0.0017f,0.002f,0.0027f,0.0018f,0.0026f,0.0f,0.003f,0.0f,0.0f,0.0f,0.0017f,0.0f,0.0f,0.0f,0.0025f,0.0f,0.0023f,0.0f,0.0f,0.0f,0.0013f,0.0f,0.0f,0.0f,0.002f,0.0f,0.0016f,0.001f,0.0015f,0.0011f,0.0f,0.0f,0.0015f,0.0f,0.0011f,0.0f,0.0f,0.0f,0.0f,0.0016f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0012f,0.0f,0.001f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0011f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0025f,0.0088f,0.0019f,0.0f,0.0f,0.0012f,0.0f,0.0024f,0.0183f,0.0016f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0014f,0.0f};
class Ffi_logicfmSIG0 {
  private:
	int fFfi_logicfmSIG0Wave0_idx;
  public:
	int getNumInputsFfi_logicfmSIG0() {
		return 0;
	}
	int getNumOutputsFfi_logicfmSIG0() {
		return 1;
	}
	void instanceInitFfi_logicfmSIG0(int sample_rate) {
		fFfi_logicfmSIG0Wave0_idx = 0;
	}
	void fillFfi_logicfmSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			table[i1] = fFfi_logicfmSIG0Wave0[fFfi_logicfmSIG0Wave0_idx];
			fFfi_logicfmSIG0Wave0_idx = (1 + fFfi_logicfmSIG0Wave0_idx) % 1280;
		}
	}
};
static Ffi_logicfmSIG0* newFfi_logicfmSIG0() { return (Ffi_logicfmSIG0*)new Ffi_logicfmSIG0(); }
static void deleteFfi_logicfmSIG0(Ffi_logicfmSIG0* dsp) { delete dsp; }
static float Ffi_logicfm_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Ffi_logicfmSIG0[1280];
class Ffi_logicfm : public dsp {
 private:
	float fVec0[2];
	int iVec1[2];
	FAUSTFLOAT fButton0;
	float fVec2[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	float fRec2[2];
	int iRec3[2];
	float fConst3;
	int iRec4[2];
	int iRec5[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int iRec0[2];
	int iRec1[2];
	float fConst5;
	FAUSTFLOAT fHslider2;
	int iRec6[2];
	float fConst6;
	float fRec7[2];
	float fConst7;
	float fConst8;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
	FAUSTFLOAT fHslider7;
	FAUSTFLOAT fHslider8;
	int iRec8[2];
	int iRec9[2];
	float fConst9;
	int iRec10[2];
	int iRec11[2];
	FAUSTFLOAT fHslider9;
	int iRec12[2];
	int iRec13[2];
	int iRec14[2];
	int iRec15[2];
	int iRec16[2];
	int iRec17[2];
	FAUSTFLOAT fHslider10;
	float fConst10;
	float fConst11;
	float fConst12;
	float fRec18[2];
	int iRec19[2];
	int iRec20[2];
	int iRec21[2];
 public:
	Ffi_logicfm() {}
	virtual int getNumInputs() {
		return 17;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffi_logicfmSIG0* sig0 = newFfi_logicfmSIG0();
		sig0->instanceInitFfi_logicfmSIG0(sample_rate);
		sig0->fillFfi_logicfmSIG0(1280, ftbl0Ffi_logicfmSIG0);
		deleteFfi_logicfmSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 0.003f * fConst0;
		fConst2 = 0.001f * fConst0;
		fConst3 = 1.0f / fConst0;
		float fConst4 = 0.5f * fConst0;
		fConst5 = std::min<float>(1.7e+04f, fConst4);
		fConst6 = 1.0f / std::max<float>(1.0f, 0.3f * fConst0);
		fConst7 = std::max<float>(1.0f, 0.002f * fConst0);
		fConst8 = 1.0f / fConst7;
		fConst9 = 0.5f / fConst0;
		fConst10 = std::max<float>(1.0f, 0.004f * fConst0);
		fConst11 = 1.0f / fConst10;
		fConst12 = 0.2f / std::max<float>(1.0f, fConst4);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(2.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.6f);
		fHslider4 = FAUSTFLOAT(0.3f);
		fHslider5 = FAUSTFLOAT(0.4f);
		fHslider6 = FAUSTFLOAT(2.2e+02f);
		fHslider7 = FAUSTFLOAT(0.0f);
		fHslider8 = FAUSTFLOAT(1.0f);
		fHslider9 = FAUSTFLOAT(0.8f);
		fHslider10 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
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
			iRec0[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec1[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec6[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec7[l10] = 0.0f;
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
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec11[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec12[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec13[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec14[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec15[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec16[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec17[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec18[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iRec19[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			iRec20[l23] = 0;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			iRec21[l24] = 0;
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
	virtual Ffi_logicfm* clone() {
		return new Ffi_logicfm();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Modulator", &fHslider1, FAUSTFLOAT(2.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider8, "2", "");
		ui_interface->addHorizontalSlider("Carrier", &fHslider8, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Mod fine", &fHslider0, FAUSTFLOAT(0.0f), FAUSTFLOAT(-0.5f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider7, "4", "");
		ui_interface->addHorizontalSlider("Carrier fine", &fHslider7, FAUSTFLOAT(0.0f), FAUSTFLOAT(-0.5f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "5", "");
		ui_interface->addHorizontalSlider("FM", &fHslider5, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "6", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00395f));
		ui_interface->declare(&fHslider4, "7", "");
		ui_interface->addHorizontalSlider("Sustain", &fHslider4, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "8", "");
		ui_interface->addHorizontalSlider("Wave", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider10, "9", "");
		ui_interface->declare(&fHslider10, "scale", "log");
		ui_interface->declare(&fHslider10, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider10, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.02f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00398f));
		ui_interface->addHorizontalSlider("freq", &fHslider6, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider9, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* input2 = inputs[2];
		FAUSTFLOAT* input3 = inputs[3];
		FAUSTFLOAT* input4 = inputs[4];
		FAUSTFLOAT* input5 = inputs[5];
		FAUSTFLOAT* input6 = inputs[6];
		FAUSTFLOAT* input7 = inputs[7];
		FAUSTFLOAT* input8 = inputs[8];
		FAUSTFLOAT* input9 = inputs[9];
		FAUSTFLOAT* input10 = inputs[10];
		FAUSTFLOAT* input11 = inputs[11];
		FAUSTFLOAT* input12 = inputs[12];
		FAUSTFLOAT* input13 = inputs[13];
		FAUSTFLOAT* input14 = inputs[14];
		FAUSTFLOAT* input15 = inputs[15];
		FAUSTFLOAT* input16 = inputs[16];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fButton0);
		float fSlow1 = std::fabs(fSlow0);
		int iSlow2 = fSlow1 < 0.88f;
		int iSlow3 = fSlow1 < 0.75f;
		int iSlow4 = fSlow1 < 0.62f;
		int iSlow5 = fSlow1 < 0.5f;
		int iSlow6 = fSlow1 < 0.38f;
		int iSlow7 = fSlow1 < 0.25f;
		int iSlow8 = fSlow1 < 0.12f;
		float fSlow9 = ((iSlow2) ? ((iSlow3) ? ((iSlow4) ? ((iSlow5) ? ((iSlow6) ? ((iSlow7) ? ((iSlow8) ? ((fSlow1 < 0.0f) ? 0.0f : ((iSlow8) ? 0.054083332f * fSlow1 : 0.00649f)) : ((iSlow7) ? 0.12369231f * (fSlow1 + -0.12f) + 0.00649f : 0.02257f)) : ((iSlow6) ? 0.36069232f * (fSlow1 + -0.25f) + 0.02257f : 0.06946f)) : ((iSlow5) ? 0.69458336f * (fSlow1 + -0.38f) + 0.06946f : 0.15281f)) : ((iSlow4) ? 0.6943333f * (fSlow1 + -0.5f) + 0.15281f : 0.23613f)) : ((iSlow3) ? 0.6946923f * (fSlow1 + -0.62f) + 0.23613f : 0.32644f)) : ((iSlow2) ? 2.6173077f * (fSlow1 + -0.75f) + 0.32644f : 0.66669f)) : ((fSlow1 < 1.0f) ? 2.7775834f * (fSlow1 + -0.88f) + 0.66669f : 1.0f));
		int iSlow10 = fSlow0 > 0.0f;
		float fSlow11 = 2.2916667f * float(iSlow10 - (fSlow0 < 0.0f));
		float fSlow12 = float(fHslider1) + float(fHslider0);
		float fSlow13 = fConst3 * fSlow12;
		float fSlow14 = 128.0f * fSlow12;
		float fSlow15 = std::max<float>(0.0f, std::min<float>(9.0f, float(fHslider2)));
		int iSlow16 = int(fSlow15);
		int iSlow17 = iSlow16 + 1;
		float fSlow18 = ftbl0Ffi_logicfmSIG0[128 * iSlow17 + -1];
		int iSlow19 = std::min<int>(9, iSlow17);
		float fSlow20 = fSlow15 - float(iSlow16);
		float fSlow21 = fSlow18 + fSlow20 * (ftbl0Ffi_logicfmSIG0[128 * (iSlow19 + 1) + -1] - fSlow18);
		float fSlow22 = 126.0f * fSlow12;
		int iSlow23 = 128 * iSlow16;
		float fSlow24 = ftbl0Ffi_logicfmSIG0[iSlow23 + 125];
		int iSlow25 = 128 * iSlow19;
		float fSlow26 = fSlow24 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 125] - fSlow24);
		float fSlow27 = 124.0f * fSlow12;
		float fSlow28 = ftbl0Ffi_logicfmSIG0[iSlow23 + 123];
		float fSlow29 = fSlow28 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 123] - fSlow28);
		float fSlow30 = 122.0f * fSlow12;
		float fSlow31 = ftbl0Ffi_logicfmSIG0[iSlow23 + 121];
		float fSlow32 = fSlow31 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 121] - fSlow31);
		float fSlow33 = 1.2e+02f * fSlow12;
		float fSlow34 = ftbl0Ffi_logicfmSIG0[iSlow23 + 119];
		float fSlow35 = fSlow34 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 119] - fSlow34);
		float fSlow36 = 118.0f * fSlow12;
		float fSlow37 = ftbl0Ffi_logicfmSIG0[iSlow23 + 117];
		float fSlow38 = fSlow37 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 117] - fSlow37);
		float fSlow39 = 116.0f * fSlow12;
		float fSlow40 = ftbl0Ffi_logicfmSIG0[iSlow23 + 115];
		float fSlow41 = fSlow40 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 115] - fSlow40);
		float fSlow42 = 114.0f * fSlow12;
		float fSlow43 = ftbl0Ffi_logicfmSIG0[iSlow23 + 113];
		float fSlow44 = fSlow43 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 113] - fSlow43);
		float fSlow45 = 112.0f * fSlow12;
		float fSlow46 = ftbl0Ffi_logicfmSIG0[iSlow23 + 111];
		float fSlow47 = fSlow46 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 111] - fSlow46);
		float fSlow48 = 1.1e+02f * fSlow12;
		float fSlow49 = ftbl0Ffi_logicfmSIG0[iSlow23 + 109];
		float fSlow50 = fSlow49 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 109] - fSlow49);
		float fSlow51 = 108.0f * fSlow12;
		float fSlow52 = ftbl0Ffi_logicfmSIG0[iSlow23 + 107];
		float fSlow53 = fSlow52 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 107] - fSlow52);
		float fSlow54 = 106.0f * fSlow12;
		float fSlow55 = ftbl0Ffi_logicfmSIG0[iSlow23 + 105];
		float fSlow56 = fSlow55 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 105] - fSlow55);
		float fSlow57 = 104.0f * fSlow12;
		float fSlow58 = ftbl0Ffi_logicfmSIG0[iSlow23 + 103];
		float fSlow59 = fSlow58 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 103] - fSlow58);
		float fSlow60 = 102.0f * fSlow12;
		float fSlow61 = ftbl0Ffi_logicfmSIG0[iSlow23 + 101];
		float fSlow62 = fSlow61 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 101] - fSlow61);
		float fSlow63 = 1e+02f * fSlow12;
		float fSlow64 = ftbl0Ffi_logicfmSIG0[iSlow23 + 99];
		float fSlow65 = fSlow64 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 99] - fSlow64);
		float fSlow66 = 98.0f * fSlow12;
		float fSlow67 = ftbl0Ffi_logicfmSIG0[iSlow23 + 97];
		float fSlow68 = fSlow67 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 97] - fSlow67);
		float fSlow69 = 96.0f * fSlow12;
		float fSlow70 = ftbl0Ffi_logicfmSIG0[iSlow23 + 95];
		float fSlow71 = fSlow70 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 95] - fSlow70);
		float fSlow72 = 94.0f * fSlow12;
		float fSlow73 = ftbl0Ffi_logicfmSIG0[iSlow23 + 93];
		float fSlow74 = fSlow73 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 93] - fSlow73);
		float fSlow75 = 92.0f * fSlow12;
		float fSlow76 = ftbl0Ffi_logicfmSIG0[iSlow23 + 91];
		float fSlow77 = fSlow76 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 91] - fSlow76);
		float fSlow78 = 9e+01f * fSlow12;
		float fSlow79 = ftbl0Ffi_logicfmSIG0[iSlow23 + 89];
		float fSlow80 = fSlow79 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 89] - fSlow79);
		float fSlow81 = 88.0f * fSlow12;
		float fSlow82 = ftbl0Ffi_logicfmSIG0[iSlow23 + 87];
		float fSlow83 = fSlow82 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 87] - fSlow82);
		float fSlow84 = 86.0f * fSlow12;
		float fSlow85 = ftbl0Ffi_logicfmSIG0[iSlow23 + 85];
		float fSlow86 = fSlow85 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 85] - fSlow85);
		float fSlow87 = 84.0f * fSlow12;
		float fSlow88 = ftbl0Ffi_logicfmSIG0[iSlow23 + 83];
		float fSlow89 = fSlow88 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 83] - fSlow88);
		float fSlow90 = 82.0f * fSlow12;
		float fSlow91 = ftbl0Ffi_logicfmSIG0[iSlow23 + 81];
		float fSlow92 = fSlow91 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 81] - fSlow91);
		float fSlow93 = 8e+01f * fSlow12;
		float fSlow94 = ftbl0Ffi_logicfmSIG0[iSlow23 + 79];
		float fSlow95 = fSlow94 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 79] - fSlow94);
		float fSlow96 = 78.0f * fSlow12;
		float fSlow97 = ftbl0Ffi_logicfmSIG0[iSlow23 + 77];
		float fSlow98 = fSlow97 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 77] - fSlow97);
		float fSlow99 = 76.0f * fSlow12;
		float fSlow100 = ftbl0Ffi_logicfmSIG0[iSlow23 + 75];
		float fSlow101 = fSlow100 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 75] - fSlow100);
		float fSlow102 = 74.0f * fSlow12;
		float fSlow103 = ftbl0Ffi_logicfmSIG0[iSlow23 + 73];
		float fSlow104 = fSlow103 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 73] - fSlow103);
		float fSlow105 = 72.0f * fSlow12;
		float fSlow106 = ftbl0Ffi_logicfmSIG0[iSlow23 + 71];
		float fSlow107 = fSlow106 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 71] - fSlow106);
		float fSlow108 = 7e+01f * fSlow12;
		float fSlow109 = ftbl0Ffi_logicfmSIG0[iSlow23 + 69];
		float fSlow110 = fSlow109 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 69] - fSlow109);
		float fSlow111 = 68.0f * fSlow12;
		float fSlow112 = ftbl0Ffi_logicfmSIG0[iSlow23 + 67];
		float fSlow113 = fSlow112 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 67] - fSlow112);
		float fSlow114 = 66.0f * fSlow12;
		float fSlow115 = ftbl0Ffi_logicfmSIG0[iSlow23 + 65];
		float fSlow116 = fSlow115 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 65] - fSlow115);
		float fSlow117 = 64.0f * fSlow12;
		float fSlow118 = ftbl0Ffi_logicfmSIG0[iSlow23 + 63];
		float fSlow119 = fSlow118 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 63] - fSlow118);
		float fSlow120 = 62.0f * fSlow12;
		float fSlow121 = ftbl0Ffi_logicfmSIG0[iSlow23 + 61];
		float fSlow122 = fSlow121 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 61] - fSlow121);
		float fSlow123 = 6e+01f * fSlow12;
		float fSlow124 = ftbl0Ffi_logicfmSIG0[iSlow23 + 59];
		float fSlow125 = fSlow124 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 59] - fSlow124);
		float fSlow126 = 58.0f * fSlow12;
		float fSlow127 = ftbl0Ffi_logicfmSIG0[iSlow23 + 57];
		float fSlow128 = fSlow127 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 57] - fSlow127);
		float fSlow129 = 56.0f * fSlow12;
		float fSlow130 = ftbl0Ffi_logicfmSIG0[iSlow23 + 55];
		float fSlow131 = fSlow130 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 55] - fSlow130);
		float fSlow132 = 54.0f * fSlow12;
		float fSlow133 = ftbl0Ffi_logicfmSIG0[iSlow23 + 53];
		float fSlow134 = fSlow133 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 53] - fSlow133);
		float fSlow135 = 52.0f * fSlow12;
		float fSlow136 = ftbl0Ffi_logicfmSIG0[iSlow23 + 51];
		float fSlow137 = fSlow136 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 51] - fSlow136);
		float fSlow138 = 5e+01f * fSlow12;
		float fSlow139 = ftbl0Ffi_logicfmSIG0[iSlow23 + 49];
		float fSlow140 = fSlow139 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 49] - fSlow139);
		float fSlow141 = 48.0f * fSlow12;
		float fSlow142 = ftbl0Ffi_logicfmSIG0[iSlow23 + 47];
		float fSlow143 = fSlow142 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 47] - fSlow142);
		float fSlow144 = 46.0f * fSlow12;
		float fSlow145 = ftbl0Ffi_logicfmSIG0[iSlow23 + 45];
		float fSlow146 = fSlow145 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 45] - fSlow145);
		float fSlow147 = 44.0f * fSlow12;
		float fSlow148 = ftbl0Ffi_logicfmSIG0[iSlow23 + 43];
		float fSlow149 = fSlow148 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 43] - fSlow148);
		float fSlow150 = 42.0f * fSlow12;
		float fSlow151 = ftbl0Ffi_logicfmSIG0[iSlow23 + 41];
		float fSlow152 = fSlow151 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 41] - fSlow151);
		float fSlow153 = 4e+01f * fSlow12;
		float fSlow154 = ftbl0Ffi_logicfmSIG0[iSlow23 + 39];
		float fSlow155 = fSlow154 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 39] - fSlow154);
		float fSlow156 = 38.0f * fSlow12;
		float fSlow157 = ftbl0Ffi_logicfmSIG0[iSlow23 + 37];
		float fSlow158 = fSlow157 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 37] - fSlow157);
		float fSlow159 = 36.0f * fSlow12;
		float fSlow160 = ftbl0Ffi_logicfmSIG0[iSlow23 + 35];
		float fSlow161 = fSlow160 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 35] - fSlow160);
		float fSlow162 = 34.0f * fSlow12;
		float fSlow163 = ftbl0Ffi_logicfmSIG0[iSlow23 + 33];
		float fSlow164 = fSlow163 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 33] - fSlow163);
		float fSlow165 = 32.0f * fSlow12;
		float fSlow166 = ftbl0Ffi_logicfmSIG0[iSlow23 + 31];
		float fSlow167 = fSlow166 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 31] - fSlow166);
		float fSlow168 = 3e+01f * fSlow12;
		float fSlow169 = ftbl0Ffi_logicfmSIG0[iSlow23 + 29];
		float fSlow170 = fSlow169 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 29] - fSlow169);
		float fSlow171 = 28.0f * fSlow12;
		float fSlow172 = ftbl0Ffi_logicfmSIG0[iSlow23 + 27];
		float fSlow173 = fSlow172 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 27] - fSlow172);
		float fSlow174 = 26.0f * fSlow12;
		float fSlow175 = ftbl0Ffi_logicfmSIG0[iSlow23 + 25];
		float fSlow176 = fSlow175 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 25] - fSlow175);
		float fSlow177 = 24.0f * fSlow12;
		float fSlow178 = ftbl0Ffi_logicfmSIG0[iSlow23 + 23];
		float fSlow179 = fSlow178 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 23] - fSlow178);
		float fSlow180 = 22.0f * fSlow12;
		float fSlow181 = ftbl0Ffi_logicfmSIG0[iSlow23 + 21];
		float fSlow182 = fSlow181 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 21] - fSlow181);
		float fSlow183 = 2e+01f * fSlow12;
		float fSlow184 = ftbl0Ffi_logicfmSIG0[iSlow23 + 19];
		float fSlow185 = fSlow184 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 19] - fSlow184);
		float fSlow186 = 18.0f * fSlow12;
		float fSlow187 = ftbl0Ffi_logicfmSIG0[iSlow23 + 17];
		float fSlow188 = fSlow187 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 17] - fSlow187);
		float fSlow189 = 16.0f * fSlow12;
		float fSlow190 = ftbl0Ffi_logicfmSIG0[iSlow23 + 15];
		float fSlow191 = fSlow190 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 15] - fSlow190);
		float fSlow192 = 14.0f * fSlow12;
		float fSlow193 = ftbl0Ffi_logicfmSIG0[iSlow23 + 13];
		float fSlow194 = fSlow193 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 13] - fSlow193);
		float fSlow195 = 12.0f * fSlow12;
		float fSlow196 = ftbl0Ffi_logicfmSIG0[iSlow23 + 11];
		float fSlow197 = fSlow196 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 11] - fSlow196);
		float fSlow198 = 1e+01f * fSlow12;
		float fSlow199 = ftbl0Ffi_logicfmSIG0[iSlow23 + 9];
		float fSlow200 = fSlow199 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 9] - fSlow199);
		float fSlow201 = 8.0f * fSlow12;
		float fSlow202 = ftbl0Ffi_logicfmSIG0[iSlow23 + 7];
		float fSlow203 = fSlow202 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 7] - fSlow202);
		float fSlow204 = 6.0f * fSlow12;
		float fSlow205 = ftbl0Ffi_logicfmSIG0[iSlow23 + 5];
		float fSlow206 = fSlow205 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 5] - fSlow205);
		float fSlow207 = 4.0f * fSlow12;
		float fSlow208 = ftbl0Ffi_logicfmSIG0[iSlow23 + 3];
		float fSlow209 = fSlow208 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 3] - fSlow208);
		float fSlow210 = 2.0f * fSlow12;
		float fSlow211 = ftbl0Ffi_logicfmSIG0[iSlow23 + 1];
		float fSlow212 = fSlow211 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 1] - fSlow211);
		float fSlow213 = 127.0f * fSlow12;
		float fSlow214 = ftbl0Ffi_logicfmSIG0[iSlow23 + 126];
		float fSlow215 = fSlow214 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 126] - fSlow214);
		float fSlow216 = 125.0f * fSlow12;
		float fSlow217 = ftbl0Ffi_logicfmSIG0[iSlow23 + 124];
		float fSlow218 = fSlow217 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 124] - fSlow217);
		float fSlow219 = 119.0f * fSlow12;
		float fSlow220 = ftbl0Ffi_logicfmSIG0[iSlow23 + 118];
		float fSlow221 = fSlow220 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 118] - fSlow220);
		float fSlow222 = 115.0f * fSlow12;
		float fSlow223 = ftbl0Ffi_logicfmSIG0[iSlow23 + 114];
		float fSlow224 = fSlow223 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 114] - fSlow223);
		float fSlow225 = 105.0f * fSlow12;
		float fSlow226 = ftbl0Ffi_logicfmSIG0[iSlow23 + 104];
		float fSlow227 = fSlow226 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 104] - fSlow226);
		float fSlow228 = 101.0f * fSlow12;
		float fSlow229 = ftbl0Ffi_logicfmSIG0[iSlow23 + 100];
		float fSlow230 = fSlow229 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 100] - fSlow229);
		float fSlow231 = 91.0f * fSlow12;
		float fSlow232 = ftbl0Ffi_logicfmSIG0[iSlow23 + 90];
		float fSlow233 = fSlow232 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 90] - fSlow232);
		float fSlow234 = 79.0f * fSlow12;
		float fSlow235 = ftbl0Ffi_logicfmSIG0[iSlow23 + 78];
		float fSlow236 = fSlow235 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 78] - fSlow235);
		float fSlow237 = 77.0f * fSlow12;
		float fSlow238 = ftbl0Ffi_logicfmSIG0[iSlow23 + 76];
		float fSlow239 = fSlow238 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 76] - fSlow238);
		float fSlow240 = 75.0f * fSlow12;
		float fSlow241 = ftbl0Ffi_logicfmSIG0[iSlow23 + 74];
		float fSlow242 = fSlow241 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 74] - fSlow241);
		float fSlow243 = 71.0f * fSlow12;
		float fSlow244 = ftbl0Ffi_logicfmSIG0[iSlow23 + 70];
		float fSlow245 = fSlow244 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 70] - fSlow244);
		float fSlow246 = 69.0f * fSlow12;
		float fSlow247 = ftbl0Ffi_logicfmSIG0[iSlow23 + 68];
		float fSlow248 = fSlow247 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 68] - fSlow247);
		float fSlow249 = 63.0f * fSlow12;
		float fSlow250 = ftbl0Ffi_logicfmSIG0[iSlow23 + 62];
		float fSlow251 = fSlow250 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 62] - fSlow250);
		float fSlow252 = 51.0f * fSlow12;
		float fSlow253 = ftbl0Ffi_logicfmSIG0[iSlow23 + 50];
		float fSlow254 = fSlow253 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 50] - fSlow253);
		float fSlow255 = 41.0f * fSlow12;
		float fSlow256 = ftbl0Ffi_logicfmSIG0[iSlow23 + 40];
		float fSlow257 = fSlow256 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 40] - fSlow256);
		float fSlow258 = 39.0f * fSlow12;
		float fSlow259 = ftbl0Ffi_logicfmSIG0[iSlow23 + 38];
		float fSlow260 = fSlow259 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 38] - fSlow259);
		float fSlow261 = 37.0f * fSlow12;
		float fSlow262 = ftbl0Ffi_logicfmSIG0[iSlow23 + 36];
		float fSlow263 = fSlow262 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 36] - fSlow262);
		float fSlow264 = 35.0f * fSlow12;
		float fSlow265 = ftbl0Ffi_logicfmSIG0[iSlow23 + 34];
		float fSlow266 = fSlow265 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 34] - fSlow265);
		float fSlow267 = 33.0f * fSlow12;
		float fSlow268 = ftbl0Ffi_logicfmSIG0[iSlow23 + 32];
		float fSlow269 = fSlow268 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 32] - fSlow268);
		float fSlow270 = 29.0f * fSlow12;
		float fSlow271 = ftbl0Ffi_logicfmSIG0[iSlow23 + 28];
		float fSlow272 = fSlow271 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 28] - fSlow271);
		float fSlow273 = 27.0f * fSlow12;
		float fSlow274 = ftbl0Ffi_logicfmSIG0[iSlow23 + 26];
		float fSlow275 = fSlow274 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 26] - fSlow274);
		float fSlow276 = 25.0f * fSlow12;
		float fSlow277 = ftbl0Ffi_logicfmSIG0[iSlow23 + 24];
		float fSlow278 = fSlow277 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 24] - fSlow277);
		float fSlow279 = 23.0f * fSlow12;
		float fSlow280 = ftbl0Ffi_logicfmSIG0[iSlow23 + 22];
		float fSlow281 = fSlow280 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 22] - fSlow280);
		float fSlow282 = 21.0f * fSlow12;
		float fSlow283 = ftbl0Ffi_logicfmSIG0[iSlow23 + 20];
		float fSlow284 = fSlow283 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 20] - fSlow283);
		float fSlow285 = 19.0f * fSlow12;
		float fSlow286 = ftbl0Ffi_logicfmSIG0[iSlow23 + 18];
		float fSlow287 = fSlow286 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 18] - fSlow286);
		float fSlow288 = 17.0f * fSlow12;
		float fSlow289 = ftbl0Ffi_logicfmSIG0[iSlow23 + 16];
		float fSlow290 = fSlow289 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 16] - fSlow289);
		float fSlow291 = 15.0f * fSlow12;
		float fSlow292 = ftbl0Ffi_logicfmSIG0[iSlow23 + 14];
		float fSlow293 = fSlow292 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 14] - fSlow292);
		float fSlow294 = 13.0f * fSlow12;
		float fSlow295 = ftbl0Ffi_logicfmSIG0[iSlow23 + 12];
		float fSlow296 = fSlow295 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 12] - fSlow295);
		float fSlow297 = 11.0f * fSlow12;
		float fSlow298 = ftbl0Ffi_logicfmSIG0[iSlow23 + 10];
		float fSlow299 = fSlow298 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 10] - fSlow298);
		float fSlow300 = 9.0f * fSlow12;
		float fSlow301 = ftbl0Ffi_logicfmSIG0[iSlow23 + 8];
		float fSlow302 = fSlow301 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 8] - fSlow301);
		float fSlow303 = 7.0f * fSlow12;
		float fSlow304 = ftbl0Ffi_logicfmSIG0[iSlow23 + 6];
		float fSlow305 = fSlow304 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 6] - fSlow304);
		float fSlow306 = 5.0f * fSlow12;
		float fSlow307 = ftbl0Ffi_logicfmSIG0[iSlow23 + 4];
		float fSlow308 = fSlow307 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 4] - fSlow307);
		float fSlow309 = 3.0f * fSlow12;
		float fSlow310 = ftbl0Ffi_logicfmSIG0[iSlow23 + 2];
		float fSlow311 = fSlow310 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 2] - fSlow310);
		float fSlow312 = ftbl0Ffi_logicfmSIG0[iSlow23];
		float fSlow313 = fSlow312 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25] - fSlow312);
		float fSlow314 = 31.0f * fSlow12;
		float fSlow315 = ftbl0Ffi_logicfmSIG0[iSlow23 + 30];
		float fSlow316 = fSlow315 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 30] - fSlow315);
		float fSlow317 = 47.0f * fSlow12;
		float fSlow318 = ftbl0Ffi_logicfmSIG0[iSlow23 + 46];
		float fSlow319 = fSlow318 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 46] - fSlow318);
		float fSlow320 = 43.0f * fSlow12;
		float fSlow321 = ftbl0Ffi_logicfmSIG0[iSlow23 + 42];
		float fSlow322 = fSlow321 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 42] - fSlow321);
		float fSlow323 = 45.0f * fSlow12;
		float fSlow324 = ftbl0Ffi_logicfmSIG0[iSlow23 + 44];
		float fSlow325 = fSlow324 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 44] - fSlow324);
		float fSlow326 = 49.0f * fSlow12;
		float fSlow327 = ftbl0Ffi_logicfmSIG0[iSlow23 + 48];
		float fSlow328 = fSlow327 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 48] - fSlow327);
		float fSlow329 = 53.0f * fSlow12;
		float fSlow330 = ftbl0Ffi_logicfmSIG0[iSlow23 + 52];
		float fSlow331 = fSlow330 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 52] - fSlow330);
		float fSlow332 = 57.0f * fSlow12;
		float fSlow333 = ftbl0Ffi_logicfmSIG0[iSlow23 + 56];
		float fSlow334 = fSlow333 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 56] - fSlow333);
		float fSlow335 = 55.0f * fSlow12;
		float fSlow336 = ftbl0Ffi_logicfmSIG0[iSlow23 + 54];
		float fSlow337 = fSlow336 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 54] - fSlow336);
		float fSlow338 = 59.0f * fSlow12;
		float fSlow339 = ftbl0Ffi_logicfmSIG0[iSlow23 + 58];
		float fSlow340 = fSlow339 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 58] - fSlow339);
		float fSlow341 = 61.0f * fSlow12;
		float fSlow342 = ftbl0Ffi_logicfmSIG0[iSlow23 + 60];
		float fSlow343 = fSlow342 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 60] - fSlow342);
		float fSlow344 = 67.0f * fSlow12;
		float fSlow345 = ftbl0Ffi_logicfmSIG0[iSlow23 + 66];
		float fSlow346 = fSlow345 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 66] - fSlow345);
		float fSlow347 = 65.0f * fSlow12;
		float fSlow348 = ftbl0Ffi_logicfmSIG0[iSlow23 + 64];
		float fSlow349 = fSlow348 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 64] - fSlow348);
		float fSlow350 = 73.0f * fSlow12;
		float fSlow351 = ftbl0Ffi_logicfmSIG0[iSlow23 + 72];
		float fSlow352 = fSlow351 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 72] - fSlow351);
		float fSlow353 = 85.0f * fSlow12;
		float fSlow354 = ftbl0Ffi_logicfmSIG0[iSlow23 + 84];
		float fSlow355 = fSlow354 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 84] - fSlow354);
		float fSlow356 = 81.0f * fSlow12;
		float fSlow357 = ftbl0Ffi_logicfmSIG0[iSlow23 + 80];
		float fSlow358 = fSlow357 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 80] - fSlow357);
		float fSlow359 = 83.0f * fSlow12;
		float fSlow360 = ftbl0Ffi_logicfmSIG0[iSlow23 + 82];
		float fSlow361 = fSlow360 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 82] - fSlow360);
		float fSlow362 = 89.0f * fSlow12;
		float fSlow363 = ftbl0Ffi_logicfmSIG0[iSlow23 + 88];
		float fSlow364 = fSlow363 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 88] - fSlow363);
		float fSlow365 = 87.0f * fSlow12;
		float fSlow366 = ftbl0Ffi_logicfmSIG0[iSlow23 + 86];
		float fSlow367 = fSlow366 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 86] - fSlow366);
		float fSlow368 = 93.0f * fSlow12;
		float fSlow369 = ftbl0Ffi_logicfmSIG0[iSlow23 + 92];
		float fSlow370 = fSlow369 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 92] - fSlow369);
		float fSlow371 = 95.0f * fSlow12;
		float fSlow372 = ftbl0Ffi_logicfmSIG0[iSlow23 + 94];
		float fSlow373 = fSlow372 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 94] - fSlow372);
		float fSlow374 = 97.0f * fSlow12;
		float fSlow375 = ftbl0Ffi_logicfmSIG0[iSlow23 + 96];
		float fSlow376 = fSlow375 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 96] - fSlow375);
		float fSlow377 = 99.0f * fSlow12;
		float fSlow378 = ftbl0Ffi_logicfmSIG0[iSlow23 + 98];
		float fSlow379 = fSlow378 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 98] - fSlow378);
		float fSlow380 = 107.0f * fSlow12;
		float fSlow381 = ftbl0Ffi_logicfmSIG0[iSlow23 + 106];
		float fSlow382 = fSlow381 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 106] - fSlow381);
		float fSlow383 = 103.0f * fSlow12;
		float fSlow384 = ftbl0Ffi_logicfmSIG0[iSlow23 + 102];
		float fSlow385 = fSlow384 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 102] - fSlow384);
		float fSlow386 = 109.0f * fSlow12;
		float fSlow387 = ftbl0Ffi_logicfmSIG0[iSlow23 + 108];
		float fSlow388 = fSlow387 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 108] - fSlow387);
		float fSlow389 = 111.0f * fSlow12;
		float fSlow390 = ftbl0Ffi_logicfmSIG0[iSlow23 + 110];
		float fSlow391 = fSlow390 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 110] - fSlow390);
		float fSlow392 = 113.0f * fSlow12;
		float fSlow393 = ftbl0Ffi_logicfmSIG0[iSlow23 + 112];
		float fSlow394 = fSlow393 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 112] - fSlow393);
		float fSlow395 = 117.0f * fSlow12;
		float fSlow396 = ftbl0Ffi_logicfmSIG0[iSlow23 + 116];
		float fSlow397 = fSlow396 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 116] - fSlow396);
		float fSlow398 = 121.0f * fSlow12;
		float fSlow399 = ftbl0Ffi_logicfmSIG0[iSlow23 + 120];
		float fSlow400 = fSlow399 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 120] - fSlow399);
		float fSlow401 = 123.0f * fSlow12;
		float fSlow402 = ftbl0Ffi_logicfmSIG0[iSlow23 + 122];
		float fSlow403 = fSlow402 + fSlow20 * (ftbl0Ffi_logicfmSIG0[iSlow25 + 122] - fSlow402);
		int iSlow404 = fSlow0 == 0.0f;
		float fSlow405 = float(iSlow10);
		float fSlow406 = float(fHslider4);
		float fSlow407 = (1.0f - fSlow406) / std::max<float>(1.0f, fConst0 * float(fHslider3));
		float fSlow408 = float(fHslider5);
		float fSlow409 = 0.764f * float(fHslider6);
		float fSlow410 = fConst3 * (float(fHslider8) + float(fHslider7));
		float fSlow411 = Ffi_logicfm_faustpower2_f(float(fHslider9));
		float fSlow412 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider10));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input15[i0]);
			fVec0[0] = fTemp0;
			iVec1[0] = 1;
			int iTemp1 = fTemp0 > fVec0[1];
			int iTemp2 = (1 - iVec1[1]) | iTemp1;
			fVec2[0] = fSlow0;
			float fTemp3 = float(input12[i0]);
			int iTemp4 = fTemp0 > 0.0f;
			float fTemp5 = 0.5f * std::max<float>(-(6.9078f / std::max<float>(1.0f, fConst1 * float(input13[i0]))), -8e+01f);
			int iTemp6 = ((iTemp1) ? 0 : iTemp4 * std::max<int>(iRec3[1], fRec2[1] >= 1.0f));
			int iTemp7 = iTemp4 * (iTemp6 == 0);
			float fTemp8 = 0.5f * std::max<float>(-(6.9078f / std::max<float>(1.0f, fConst1 * float(input11[i0]))), -8e+01f);
			float fTemp9 = fRec2[1] + (((iTemp4) ? ((iTemp7) ? 1.0997688f : fTemp3) : 0.0f) - fRec2[1]) * ((iTemp4) ? ((iTemp7) ? 1.0f - std::exp(-(2.4f / std::max<float>(1.0f, fConst2 * float(input10[i0])))) : -(2.0f * std::exp(fTemp8) * sinhf(fTemp8))) : -(2.0f * std::exp(fTemp5) * sinhf(fTemp5)));
			fRec2[0] = ((iTemp7) ? std::min<float>(fTemp9, 1.0f) : fTemp9) * float(fTemp9 > 1e-20f);
			iRec3[0] = iTemp6;
			float fTemp10 = std::pow(2.0f, fSlow11 * (fRec2[0] - fTemp3) * fSlow9);
			float fTemp11 = fConst3 * float(input3[i0]);
			float fTemp12 = 1.0737418e+09f * (fTemp11 - std::rint(fTemp11));
			float fTemp13 = std::floor(fTemp12);
			int iTemp14 = iRec5[1] + int(16777216.0f * (fTemp12 - fTemp13));
			iRec4[0] = ((iTemp2) ? int(1.0737418e+09f * (fTemp11 - std::floor(fTemp11))) & 1073741823 : (iRec4[1] + int(fTemp13) + (iTemp14 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp2) ? 0 : iTemp14 & 16777215);
			float fTemp15 = 5.9604645e-08f * float(iRec4[0] >> 6);
			float fTemp16 = 1.0f - 4.0f * std::fabs(fTemp15 - std::floor(fTemp15 + 0.5f));
			float fTemp17 = float(input2[i0]);
			float fTemp18 = std::max<float>(0.0f, -fTemp17);
			int iTemp19 = fTemp18 < 0.88f;
			int iTemp20 = fTemp18 < 0.75f;
			int iTemp21 = fTemp18 < 0.62f;
			int iTemp22 = fTemp18 < 0.5f;
			int iTemp23 = fTemp18 < 0.38f;
			int iTemp24 = fTemp18 < 0.25f;
			int iTemp25 = fTemp18 < 0.12f;
			float fTemp26 = std::pow(2.0f, 3.0054166f * ((iTemp19) ? ((iTemp20) ? ((iTemp21) ? ((iTemp22) ? ((iTemp23) ? ((iTemp24) ? ((iTemp25) ? ((fTemp18 < 0.0f) ? 0.0f : ((iTemp25) ? 0.054083332f * fTemp18 : 0.00649f)) : ((iTemp24) ? 0.12369231f * (fTemp18 + -0.12f) + 0.00649f : 0.02257f)) : ((iTemp23) ? 0.36069232f * (fTemp18 + -0.25f) + 0.02257f : 0.06946f)) : ((iTemp22) ? 0.69458336f * (fTemp18 + -0.38f) + 0.06946f : 0.15281f)) : ((iTemp21) ? 0.6943333f * (fTemp18 + -0.5f) + 0.15281f : 0.23613f)) : ((iTemp20) ? 0.6946923f * (fTemp18 + -0.62f) + 0.23613f : 0.32644f)) : ((iTemp19) ? 2.6173077f * (fTemp18 + -0.75f) + 0.32644f : 0.66669f)) : ((fTemp18 < 1.0f) ? 2.7775834f * (fTemp18 + -0.88f) + 0.66669f : 1.0f)) * fTemp16);
			int iTemp27 = float(input1[i0]) > 0.5f;
			float fTemp28 = float(input14[i0]);
			float fTemp29 = fTemp28 * ((iTemp27) ? 1.0001612f : 1.0f) * fTemp26;
			float fTemp30 = fTemp29 * fTemp10;
			float fTemp31 = fSlow13 * fTemp30;
			float fTemp32 = 1.0737418e+09f * (fTemp31 - std::rint(fTemp31));
			float fTemp33 = std::floor(fTemp32);
			int iTemp34 = iRec1[1] + int(16777216.0f * (fTemp32 - fTemp33));
			iRec0[0] = ((iTemp2) ? int(1.0737418e+09f * (fTemp31 - std::floor(fTemp31))) & 1073741823 : (iRec0[1] + int(fTemp33) + (iTemp34 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp2) ? 0 : iTemp34 & 16777215);
			float fTemp35 = 3.7450704e-07f * float(iRec0[0] >> 6);
			float fTemp36 = std::sin(fTemp35);
			float fTemp37 = Ffi_logicfm_faustpower2_f(fTemp36);
			float fTemp38 = std::cos(fTemp35);
			float fTemp39 = Ffi_logicfm_faustpower2_f(fTemp38);
			float fTemp40 = fTemp39 - fTemp37;
			float fTemp41 = 4.0f * fTemp40;
			float fTemp42 = 3.0f * fTemp39 - fTemp37;
			float fTemp43 = fTemp42 + fTemp41;
			float fTemp44 = fTemp39 - 3.0f * fTemp37;
			float fTemp45 = fTemp44 + fTemp41;
			float fTemp46 = fTemp39 * (fTemp44 + fTemp45) - fTemp37 * (fTemp42 + fTemp43);
			float fTemp47 = fTemp39 * fTemp45 - fTemp37 * fTemp42;
			float fTemp48 = fTemp47 + fTemp46;
			float fTemp49 = fTemp39 * fTemp44 - fTemp37 * fTemp43;
			float fTemp50 = fTemp49 + fTemp46;
			float fTemp51 = fTemp39 * (fTemp49 + fTemp50) - fTemp37 * (fTemp47 + fTemp48);
			float fTemp52 = fTemp39 * fTemp50 - fTemp37 * fTemp47;
			float fTemp53 = fTemp52 + fTemp51;
			float fTemp54 = fTemp39 * fTemp49 - fTemp37 * fTemp48;
			float fTemp55 = fTemp54 + fTemp51;
			float fTemp56 = fTemp39 * (fTemp54 + fTemp55) - fTemp37 * (fTemp52 + fTemp53);
			float fTemp57 = fTemp39 * fTemp55 - fTemp37 * fTemp52;
			float fTemp58 = fTemp57 + fTemp56;
			float fTemp59 = fTemp39 * fTemp54 - fTemp37 * fTemp53;
			float fTemp60 = fTemp59 + fTemp56;
			float fTemp61 = fTemp39 * (fTemp59 + fTemp60) - fTemp37 * (fTemp57 + fTemp58);
			float fTemp62 = fTemp39 * fTemp60 - fTemp37 * fTemp57;
			float fTemp63 = fTemp62 + fTemp61;
			float fTemp64 = fTemp39 * fTemp59 - fTemp37 * fTemp58;
			float fTemp65 = fTemp64 + fTemp61;
			float fTemp66 = fTemp39 * (fTemp64 + fTemp65) - fTemp37 * (fTemp62 + fTemp63);
			float fTemp67 = fTemp39 * fTemp65 - fTemp37 * fTemp62;
			float fTemp68 = fTemp67 + fTemp66;
			float fTemp69 = fTemp39 * fTemp64 - fTemp37 * fTemp63;
			float fTemp70 = fTemp69 + fTemp66;
			float fTemp71 = fTemp39 * (fTemp69 + fTemp70) - fTemp37 * (fTemp67 + fTemp68);
			float fTemp72 = fTemp39 * fTemp70 - fTemp37 * fTemp67;
			float fTemp73 = fTemp72 + fTemp71;
			float fTemp74 = fTemp39 * fTemp69 - fTemp37 * fTemp68;
			float fTemp75 = fTemp74 + fTemp71;
			float fTemp76 = fTemp39 * (fTemp74 + fTemp75) - fTemp37 * (fTemp72 + fTemp73);
			float fTemp77 = fTemp39 * fTemp75 - fTemp37 * fTemp72;
			float fTemp78 = fTemp77 + fTemp76;
			float fTemp79 = fTemp39 * fTemp74 - fTemp37 * fTemp73;
			float fTemp80 = fTemp79 + fTemp76;
			float fTemp81 = fTemp39 * (fTemp79 + fTemp80) - fTemp37 * (fTemp77 + fTemp78);
			float fTemp82 = fTemp39 * fTemp80 - fTemp37 * fTemp77;
			float fTemp83 = fTemp82 + fTemp81;
			float fTemp84 = fTemp39 * fTemp79 - fTemp37 * fTemp78;
			float fTemp85 = fTemp84 + fTemp81;
			float fTemp86 = fTemp39 * (fTemp84 + fTemp85) - fTemp37 * (fTemp82 + fTemp83);
			float fTemp87 = fTemp39 * fTemp85 - fTemp37 * fTemp82;
			float fTemp88 = fTemp87 + fTemp86;
			float fTemp89 = fTemp39 * fTemp84 - fTemp37 * fTemp83;
			float fTemp90 = fTemp89 + fTemp86;
			float fTemp91 = fTemp39 * (fTemp89 + fTemp90) - fTemp37 * (fTemp87 + fTemp88);
			float fTemp92 = fTemp39 * fTemp90 - fTemp37 * fTemp87;
			float fTemp93 = fTemp92 + fTemp91;
			float fTemp94 = fTemp39 * fTemp89 - fTemp37 * fTemp88;
			float fTemp95 = fTemp94 + fTemp91;
			float fTemp96 = fTemp39 * (fTemp94 + fTemp95) - fTemp37 * (fTemp92 + fTemp93);
			float fTemp97 = fTemp39 * fTemp95 - fTemp37 * fTemp92;
			float fTemp98 = fTemp97 + fTemp96;
			float fTemp99 = fTemp39 * fTemp94 - fTemp37 * fTemp93;
			float fTemp100 = fTemp99 + fTemp96;
			float fTemp101 = fTemp39 * (fTemp99 + fTemp100) - fTemp37 * (fTemp97 + fTemp98);
			float fTemp102 = fTemp39 * fTemp100 - fTemp37 * fTemp97;
			float fTemp103 = fTemp102 + fTemp101;
			float fTemp104 = fTemp39 * fTemp99 - fTemp37 * fTemp98;
			float fTemp105 = fTemp104 + fTemp101;
			float fTemp106 = fTemp39 * (fTemp104 + fTemp105) - fTemp37 * (fTemp102 + fTemp103);
			float fTemp107 = fTemp39 * fTemp105 - fTemp37 * fTemp102;
			float fTemp108 = fTemp107 + fTemp106;
			float fTemp109 = fTemp39 * fTemp104 - fTemp37 * fTemp103;
			float fTemp110 = fTemp109 + fTemp106;
			float fTemp111 = fTemp39 * (fTemp109 + fTemp110) - fTemp37 * (fTemp107 + fTemp108);
			float fTemp112 = fTemp39 * fTemp110 - fTemp37 * fTemp107;
			float fTemp113 = fTemp112 + fTemp111;
			float fTemp114 = fTemp39 * fTemp109 - fTemp37 * fTemp108;
			float fTemp115 = fTemp114 + fTemp111;
			float fTemp116 = fTemp39 * (fTemp114 + fTemp115) - fTemp37 * (fTemp112 + fTemp113);
			float fTemp117 = fTemp39 * fTemp115 - fTemp37 * fTemp112;
			float fTemp118 = fTemp117 + fTemp116;
			float fTemp119 = fTemp39 * fTemp114 - fTemp37 * fTemp113;
			float fTemp120 = fTemp119 + fTemp116;
			float fTemp121 = fTemp39 * (fTemp119 + fTemp120) - fTemp37 * (fTemp117 + fTemp118);
			float fTemp122 = fTemp39 * fTemp120 - fTemp37 * fTemp117;
			float fTemp123 = fTemp122 + fTemp121;
			float fTemp124 = fTemp39 * fTemp119 - fTemp37 * fTemp118;
			float fTemp125 = fTemp124 + fTemp121;
			float fTemp126 = fTemp39 * (fTemp124 + fTemp125) - fTemp37 * (fTemp122 + fTemp123);
			float fTemp127 = fTemp39 * fTemp125 - fTemp37 * fTemp122;
			float fTemp128 = fTemp127 + fTemp126;
			float fTemp129 = fTemp39 * fTemp124 - fTemp37 * fTemp123;
			float fTemp130 = fTemp129 + fTemp126;
			float fTemp131 = fTemp39 * (fTemp129 + fTemp130) - fTemp37 * (fTemp127 + fTemp128);
			float fTemp132 = fTemp39 * fTemp130 - fTemp37 * fTemp127;
			float fTemp133 = fTemp132 + fTemp131;
			float fTemp134 = fTemp39 * fTemp129 - fTemp37 * fTemp128;
			float fTemp135 = fTemp134 + fTemp131;
			float fTemp136 = fTemp39 * (fTemp134 + fTemp135) - fTemp37 * (fTemp132 + fTemp133);
			float fTemp137 = fTemp39 * fTemp135 - fTemp37 * fTemp132;
			float fTemp138 = fTemp137 + fTemp136;
			float fTemp139 = fTemp39 * fTemp134 - fTemp37 * fTemp133;
			float fTemp140 = fTemp139 + fTemp136;
			float fTemp141 = fTemp39 * (fTemp139 + fTemp140) - fTemp37 * (fTemp137 + fTemp138);
			float fTemp142 = fTemp39 * fTemp140 - fTemp37 * fTemp137;
			float fTemp143 = fTemp142 + fTemp141;
			float fTemp144 = fTemp39 * fTemp139 - fTemp37 * fTemp138;
			float fTemp145 = fTemp144 + fTemp141;
			float fTemp146 = fTemp39 * (fTemp144 + fTemp145) - fTemp37 * (fTemp142 + fTemp143);
			float fTemp147 = fTemp39 * fTemp145 - fTemp37 * fTemp142;
			float fTemp148 = fTemp147 + fTemp146;
			float fTemp149 = fTemp39 * fTemp144 - fTemp37 * fTemp143;
			float fTemp150 = fTemp149 + fTemp146;
			float fTemp151 = fTemp39 * (fTemp149 + fTemp150) - fTemp37 * (fTemp147 + fTemp148);
			float fTemp152 = fTemp39 * fTemp150 - fTemp37 * fTemp147;
			float fTemp153 = fTemp152 + fTemp151;
			float fTemp154 = fTemp39 * fTemp149 - fTemp37 * fTemp148;
			float fTemp155 = fTemp154 + fTemp151;
			float fTemp156 = fTemp39 * (fTemp154 + fTemp155) - fTemp37 * (fTemp152 + fTemp153);
			float fTemp157 = fTemp39 * fTemp155 - fTemp37 * fTemp152;
			float fTemp158 = fTemp157 + fTemp156;
			float fTemp159 = fTemp39 * fTemp154 - fTemp37 * fTemp153;
			float fTemp160 = fTemp159 + fTemp156;
			float fTemp161 = fTemp39 * (fTemp159 + fTemp160) - fTemp37 * (fTemp157 + fTemp158);
			float fTemp162 = fTemp39 * fTemp160 - fTemp37 * fTemp157;
			float fTemp163 = fTemp162 + fTemp161;
			float fTemp164 = fTemp39 * fTemp159 - fTemp37 * fTemp158;
			float fTemp165 = fTemp164 + fTemp161;
			float fTemp166 = fTemp39 * (fTemp164 + fTemp165) - fTemp37 * (fTemp162 + fTemp163);
			float fTemp167 = fTemp39 * fTemp165 - fTemp37 * fTemp162;
			float fTemp168 = fTemp167 + fTemp166;
			float fTemp169 = fTemp39 * fTemp164 - fTemp37 * fTemp163;
			float fTemp170 = fTemp169 + fTemp166;
			float fTemp171 = fTemp39 * (fTemp169 + fTemp170) - fTemp37 * (fTemp167 + fTemp168);
			float fTemp172 = fTemp39 * fTemp170 - fTemp37 * fTemp167;
			float fTemp173 = fTemp172 + fTemp171;
			float fTemp174 = fTemp39 * fTemp169 - fTemp37 * fTemp168;
			float fTemp175 = fTemp174 + fTemp171;
			float fTemp176 = fTemp39 * (fTemp174 + fTemp175) - fTemp37 * (fTemp172 + fTemp173);
			float fTemp177 = fTemp39 * fTemp175 - fTemp37 * fTemp172;
			float fTemp178 = fTemp177 + fTemp176;
			float fTemp179 = fTemp39 * fTemp174 - fTemp37 * fTemp173;
			float fTemp180 = fTemp179 + fTemp176;
			float fTemp181 = fTemp39 * (fTemp179 + fTemp180) - fTemp37 * (fTemp177 + fTemp178);
			float fTemp182 = fTemp39 * fTemp180 - fTemp37 * fTemp177;
			float fTemp183 = fTemp182 + fTemp181;
			float fTemp184 = fTemp39 * fTemp179 - fTemp37 * fTemp178;
			float fTemp185 = fTemp184 + fTemp181;
			float fTemp186 = fTemp39 * (fTemp184 + fTemp185) - fTemp37 * (fTemp182 + fTemp183);
			float fTemp187 = fTemp39 * fTemp185 - fTemp37 * fTemp182;
			float fTemp188 = fTemp187 + fTemp186;
			float fTemp189 = fTemp39 * fTemp184 - fTemp37 * fTemp183;
			float fTemp190 = fTemp189 + fTemp186;
			float fTemp191 = fTemp39 * (fTemp189 + fTemp190) - fTemp37 * (fTemp187 + fTemp188);
			float fTemp192 = fTemp39 * fTemp190 - fTemp37 * fTemp187;
			float fTemp193 = fTemp192 + fTemp191;
			float fTemp194 = fTemp39 * fTemp189 - fTemp37 * fTemp188;
			float fTemp195 = fTemp194 + fTemp191;
			float fTemp196 = fTemp39 * (fTemp194 + fTemp195) - fTemp37 * (fTemp192 + fTemp193);
			float fTemp197 = fTemp39 * fTemp195 - fTemp37 * fTemp192;
			float fTemp198 = fTemp197 + fTemp196;
			float fTemp199 = fTemp39 * fTemp194 - fTemp37 * fTemp193;
			float fTemp200 = fTemp199 + fTemp196;
			float fTemp201 = fTemp39 * (fTemp199 + fTemp200) - fTemp37 * (fTemp197 + fTemp198);
			float fTemp202 = fTemp39 * fTemp200 - fTemp37 * fTemp197;
			float fTemp203 = fTemp202 + fTemp201;
			float fTemp204 = fTemp39 * fTemp199 - fTemp37 * fTemp198;
			float fTemp205 = fTemp204 + fTemp201;
			float fTemp206 = fTemp39 * (fTemp204 + fTemp205) - fTemp37 * (fTemp202 + fTemp203);
			float fTemp207 = fTemp39 * fTemp205 - fTemp37 * fTemp202;
			float fTemp208 = fTemp207 + fTemp206;
			float fTemp209 = fTemp39 * fTemp204 - fTemp37 * fTemp203;
			float fTemp210 = fTemp209 + fTemp206;
			float fTemp211 = fTemp39 * (fTemp209 + fTemp210) - fTemp37 * (fTemp207 + fTemp208);
			float fTemp212 = fTemp39 * fTemp210 - fTemp37 * fTemp207;
			float fTemp213 = fTemp212 + fTemp211;
			float fTemp214 = fTemp39 * fTemp209 - fTemp37 * fTemp208;
			float fTemp215 = fTemp214 + fTemp211;
			float fTemp216 = fTemp39 * (fTemp214 + fTemp215) - fTemp37 * (fTemp212 + fTemp213);
			float fTemp217 = fTemp39 * fTemp215 - fTemp37 * fTemp212;
			float fTemp218 = fTemp217 + fTemp216;
			float fTemp219 = fTemp39 * fTemp214 - fTemp37 * fTemp213;
			float fTemp220 = fTemp219 + fTemp216;
			float fTemp221 = fTemp39 * (fTemp219 + fTemp220) - fTemp37 * (fTemp217 + fTemp218);
			float fTemp222 = fTemp39 * fTemp220 - fTemp37 * fTemp217;
			float fTemp223 = fTemp222 + fTemp221;
			float fTemp224 = fTemp39 * fTemp219 - fTemp37 * fTemp218;
			float fTemp225 = fTemp224 + fTemp221;
			float fTemp226 = fTemp39 * (fTemp224 + fTemp225) - fTemp37 * (fTemp222 + fTemp223);
			float fTemp227 = fTemp39 * fTemp225 - fTemp37 * fTemp222;
			float fTemp228 = fTemp227 + fTemp226;
			float fTemp229 = fTemp39 * fTemp224 - fTemp37 * fTemp223;
			float fTemp230 = fTemp229 + fTemp226;
			float fTemp231 = fTemp39 * (fTemp229 + fTemp230) - fTemp37 * (fTemp227 + fTemp228);
			float fTemp232 = fTemp39 * fTemp230 - fTemp37 * fTemp227;
			float fTemp233 = fTemp232 + fTemp231;
			float fTemp234 = fTemp39 * fTemp229 - fTemp37 * fTemp228;
			float fTemp235 = fTemp234 + fTemp231;
			float fTemp236 = fTemp39 * (fTemp234 + fTemp235) - fTemp37 * (fTemp232 + fTemp233);
			float fTemp237 = fTemp39 * fTemp235 - fTemp37 * fTemp232;
			float fTemp238 = fTemp237 + fTemp236;
			float fTemp239 = fTemp39 * fTemp234 - fTemp37 * fTemp233;
			float fTemp240 = fTemp239 + fTemp236;
			float fTemp241 = fTemp39 * (fTemp239 + fTemp240) - fTemp37 * (fTemp237 + fTemp238);
			float fTemp242 = fTemp39 * fTemp240 - fTemp37 * fTemp237;
			float fTemp243 = fTemp242 + fTemp241;
			float fTemp244 = fTemp39 * fTemp239 - fTemp37 * fTemp238;
			float fTemp245 = fTemp244 + fTemp241;
			float fTemp246 = fTemp39 * (fTemp244 + fTemp245) - fTemp37 * (fTemp242 + fTemp243);
			float fTemp247 = fTemp39 * fTemp245 - fTemp37 * fTemp242;
			float fTemp248 = fTemp247 + fTemp246;
			float fTemp249 = fTemp39 * fTemp244 - fTemp37 * fTemp243;
			float fTemp250 = fTemp249 + fTemp246;
			float fTemp251 = fTemp39 * (fTemp249 + fTemp250) - fTemp37 * (fTemp247 + fTemp248);
			float fTemp252 = fTemp39 * fTemp250 - fTemp37 * fTemp247;
			float fTemp253 = fTemp252 + fTemp251;
			float fTemp254 = fTemp39 * fTemp249 - fTemp37 * fTemp248;
			float fTemp255 = fTemp254 + fTemp251;
			float fTemp256 = fTemp39 * (fTemp254 + fTemp255) - fTemp37 * (fTemp252 + fTemp253);
			float fTemp257 = fTemp39 * fTemp255 - fTemp37 * fTemp252;
			float fTemp258 = fTemp257 + fTemp256;
			float fTemp259 = fTemp39 * fTemp254 - fTemp37 * fTemp253;
			float fTemp260 = fTemp259 + fTemp256;
			float fTemp261 = fTemp39 * (fTemp259 + fTemp260) - fTemp37 * (fTemp257 + fTemp258);
			float fTemp262 = fTemp39 * fTemp260 - fTemp37 * fTemp257;
			float fTemp263 = fTemp262 + fTemp261;
			float fTemp264 = fTemp39 * fTemp259 - fTemp37 * fTemp258;
			float fTemp265 = fTemp264 + fTemp261;
			float fTemp266 = fTemp39 * (fTemp264 + fTemp265) - fTemp37 * (fTemp262 + fTemp263);
			float fTemp267 = fTemp39 * fTemp265 - fTemp37 * fTemp262;
			float fTemp268 = fTemp267 + fTemp266;
			float fTemp269 = fTemp39 * fTemp264 - fTemp37 * fTemp263;
			float fTemp270 = fTemp269 + fTemp266;
			float fTemp271 = fTemp39 * (fTemp269 + fTemp270) - fTemp37 * (fTemp267 + fTemp268);
			float fTemp272 = fTemp39 * fTemp270 - fTemp37 * fTemp267;
			float fTemp273 = fTemp272 + fTemp271;
			float fTemp274 = fTemp39 * fTemp269 - fTemp37 * fTemp268;
			float fTemp275 = fTemp274 + fTemp271;
			float fTemp276 = fTemp39 * (fTemp274 + fTemp275) - fTemp37 * (fTemp272 + fTemp273);
			float fTemp277 = fTemp39 * fTemp275 - fTemp37 * fTemp272;
			float fTemp278 = fTemp277 + fTemp276;
			float fTemp279 = fTemp39 * fTemp274 - fTemp37 * fTemp273;
			float fTemp280 = fTemp279 + fTemp276;
			float fTemp281 = fTemp39 * (fTemp279 + fTemp280) - fTemp37 * (fTemp277 + fTemp278);
			float fTemp282 = fTemp39 * fTemp280 - fTemp37 * fTemp277;
			float fTemp283 = fTemp282 + fTemp281;
			float fTemp284 = fTemp39 * fTemp279 - fTemp37 * fTemp278;
			float fTemp285 = fTemp284 + fTemp281;
			float fTemp286 = fTemp39 * (fTemp284 + fTemp285) - fTemp37 * (fTemp282 + fTemp283);
			float fTemp287 = fTemp39 * fTemp285 - fTemp37 * fTemp282;
			float fTemp288 = fTemp287 + fTemp286;
			float fTemp289 = fTemp39 * fTemp284 - fTemp37 * fTemp283;
			float fTemp290 = fTemp289 + fTemp286;
			float fTemp291 = fTemp39 * (fTemp289 + fTemp290) - fTemp37 * (fTemp287 + fTemp288);
			float fTemp292 = fTemp39 * fTemp290 - fTemp37 * fTemp287;
			float fTemp293 = fTemp292 + fTemp291;
			float fTemp294 = fTemp39 * fTemp289 - fTemp37 * fTemp288;
			float fTemp295 = fTemp294 + fTemp291;
			float fTemp296 = fTemp39 * (fTemp294 + fTemp295) - fTemp37 * (fTemp292 + fTemp293);
			float fTemp297 = fTemp39 * fTemp295 - fTemp37 * fTemp292;
			float fTemp298 = fTemp297 + fTemp296;
			float fTemp299 = fTemp39 * fTemp294 - fTemp37 * fTemp293;
			float fTemp300 = fTemp299 + fTemp296;
			float fTemp301 = fTemp39 * (fTemp299 + fTemp300) - fTemp37 * (fTemp297 + fTemp298);
			float fTemp302 = fTemp39 * fTemp300 - fTemp37 * fTemp297;
			float fTemp303 = fTemp302 + fTemp301;
			float fTemp304 = fTemp39 * fTemp299 - fTemp37 * fTemp298;
			float fTemp305 = fTemp304 + fTemp301;
			float fTemp306 = fTemp39 * (fTemp304 + fTemp305) - fTemp37 * (fTemp302 + fTemp303);
			float fTemp307 = fTemp39 * fTemp305 - fTemp37 * fTemp302;
			float fTemp308 = fTemp307 + fTemp306;
			float fTemp309 = fTemp39 * fTemp304 - fTemp37 * fTemp303;
			float fTemp310 = fTemp309 + fTemp306;
			float fTemp311 = fTemp39 * (fTemp309 + fTemp310) - fTemp37 * (fTemp307 + fTemp308);
			float fTemp312 = fTemp39 * fTemp310 - fTemp37 * fTemp307;
			float fTemp313 = fTemp312 + fTemp311;
			float fTemp314 = fTemp39 * fTemp309 - fTemp37 * fTemp308;
			float fTemp315 = fTemp314 + fTemp311;
			float fTemp316 = fTemp39 * (fTemp314 + fTemp315) - fTemp37 * (fTemp312 + fTemp313);
			float fTemp317 = fTemp39 * fTemp315 - fTemp37 * fTemp312;
			float fTemp318 = fTemp317 + fTemp316;
			float fTemp319 = fTemp39 * fTemp314 - fTemp37 * fTemp313;
			float fTemp320 = fTemp319 + fTemp316;
			float fTemp321 = fTemp39 * (fTemp319 + fTemp320) - fTemp37 * (fTemp317 + fTemp318);
			float fTemp322 = fTemp39 * fTemp320 - fTemp37 * fTemp317;
			float fTemp323 = fTemp322 + fTemp321;
			float fTemp324 = fTemp39 * fTemp319 - fTemp37 * fTemp318;
			float fTemp325 = fTemp324 + fTemp321;
			float fTemp326 = fTemp39 * (fTemp324 + fTemp325) - fTemp37 * (fTemp322 + fTemp323);
			float fTemp327 = fTemp39 * fTemp325 - fTemp37 * fTemp322;
			float fTemp328 = fTemp327 + fTemp326;
			float fTemp329 = fTemp39 * fTemp324 - fTemp37 * fTemp323;
			float fTemp330 = fTemp329 + fTemp326;
			float fTemp331 = fTemp39 * (fTemp329 + fTemp330) - fTemp37 * (fTemp327 + fTemp328);
			float fTemp332 = fTemp39 * fTemp330 - fTemp37 * fTemp327;
			float fTemp333 = fTemp332 + fTemp331;
			float fTemp334 = fTemp39 * fTemp329 - fTemp37 * fTemp328;
			float fTemp335 = fTemp334 + fTemp331;
			float fTemp336 = fTemp39 * (fTemp334 + fTemp335) - fTemp37 * (fTemp332 + fTemp333);
			float fTemp337 = fTemp39 * fTemp335 - fTemp37 * fTemp332;
			float fTemp338 = fTemp337 + fTemp336;
			float fTemp339 = fTemp39 * fTemp334 - fTemp37 * fTemp333;
			float fTemp340 = fTemp339 + fTemp336;
			float fTemp341 = fTemp39 * (fTemp339 + fTemp340) - fTemp37 * (fTemp337 + fTemp338);
			float fTemp342 = fTemp39 * fTemp340 - fTemp37 * fTemp337;
			float fTemp343 = fTemp342 + fTemp341;
			float fTemp344 = fTemp39 * fTemp339 - fTemp37 * fTemp338;
			float fTemp345 = fTemp344 + fTemp341;
			float fTemp346 = fTemp39 * (fTemp344 + fTemp345) - fTemp37 * (fTemp342 + fTemp343);
			float fTemp347 = fTemp39 * fTemp345 - fTemp37 * fTemp342;
			float fTemp348 = fTemp39 * fTemp344 - fTemp37 * fTemp343;
			float fTemp349 = fTemp348 + fTemp346;
			iRec6[0] = iSlow404 * (iRec6[1] + 1);
			float fTemp350 = float(iRec6[0]);
			fRec7[0] = fSlow405 + fRec7[1] * float(fVec2[1] >= fSlow0);
			float fTemp351 = std::min<float>(4e+01f, 19.6f * Ffi_logicfm_faustpower2_f(fSlow409 * fRec2[0] + fSlow408 * std::max<float>(0.0f, std::min<float>(fConst8 * fRec7[0], std::max<float>(fSlow407 * (fConst7 - fRec7[0]) + 1.0f, fSlow406)) * (1.0f - fConst6 * fTemp350)) + Ffi_logicfm_faustpower2_f(std::max<float>(0.0f, fTemp17)) * fTemp16));
			float fTemp352 = fTemp351 * fTemp36 * (fSlow403 * float((fSlow401 * fTemp30) < fConst5) * fTemp342 + fSlow400 * float((fSlow398 * fTemp30) < fConst5) * fTemp337 + fSlow397 * float((fSlow395 * fTemp30) < fConst5) * fTemp327 + fSlow394 * float((fSlow392 * fTemp30) < fConst5) * fTemp317 + fSlow391 * float((fSlow389 * fTemp30) < fConst5) * fTemp312 + fSlow388 * float((fSlow386 * fTemp30) < fConst5) * fTemp307 + fSlow385 * float((fSlow383 * fTemp30) < fConst5) * fTemp292 + fSlow382 * float((fSlow380 * fTemp30) < fConst5) * fTemp302 + fSlow379 * float((fSlow377 * fTemp30) < fConst5) * fTemp282 + fSlow376 * float((fSlow374 * fTemp30) < fConst5) * fTemp277 + fSlow373 * float((fSlow371 * fTemp30) < fConst5) * fTemp272 + fSlow370 * float((fSlow368 * fTemp30) < fConst5) * fTemp267 + fSlow367 * float((fSlow365 * fTemp30) < fConst5) * fTemp252 + fSlow364 * float((fSlow362 * fTemp30) < fConst5) * fTemp257 + fSlow361 * float((fSlow359 * fTemp30) < fConst5) * fTemp242 + fSlow358 * float((fSlow356 * fTemp30) < fConst5) * fTemp237 + fSlow355 * float((fSlow353 * fTemp30) < fConst5) * fTemp247 + fSlow352 * float((fSlow350 * fTemp30) < fConst5) * fTemp217 + fSlow349 * float((fSlow347 * fTemp30) < fConst5) * fTemp197 + fSlow346 * float((fSlow344 * fTemp30) < fConst5) * fTemp202 + fSlow343 * float((fSlow341 * fTemp30) < fConst5) * fTemp187 + fSlow340 * float((fSlow338 * fTemp30) < fConst5) * fTemp182 + fSlow337 * float((fSlow335 * fTemp30) < fConst5) * fTemp172 + fSlow334 * float((fSlow332 * fTemp30) < fConst5) * fTemp177 + fSlow331 * float((fSlow329 * fTemp30) < fConst5) * fTemp167 + fSlow328 * float((fSlow326 * fTemp30) < fConst5) * fTemp157 + fSlow325 * float((fSlow323 * fTemp30) < fConst5) * fTemp147 + fSlow322 * float((fSlow320 * fTemp30) < fConst5) * fTemp142 + fSlow319 * float((fSlow317 * fTemp30) < fConst5) * fTemp152 + fSlow316 * float((fSlow314 * fTemp30) < fConst5) * fTemp112 + fSlow313 * float((fSlow12 * fTemp30) < fConst5) + fSlow311 * float((fSlow309 * fTemp30) < fConst5) * fTemp42 + fSlow308 * float((fSlow306 * fTemp30) < fConst5) * fTemp47 + fSlow305 * float((fSlow303 * fTemp30) < fConst5) * fTemp52 + fSlow302 * float((fSlow300 * fTemp30) < fConst5) * fTemp57 + fSlow299 * float((fSlow297 * fTemp30) < fConst5) * fTemp62 + fSlow296 * float((fSlow294 * fTemp30) < fConst5) * fTemp67 + fSlow293 * float((fSlow291 * fTemp30) < fConst5) * fTemp72 + fSlow290 * float((fSlow288 * fTemp30) < fConst5) * fTemp77 + fSlow287 * float((fSlow285 * fTemp30) < fConst5) * fTemp82 + fSlow284 * float((fSlow282 * fTemp30) < fConst5) * fTemp87 + fSlow281 * float((fSlow279 * fTemp30) < fConst5) * fTemp92 + fSlow278 * float((fSlow276 * fTemp30) < fConst5) * fTemp97 + fSlow275 * float((fSlow273 * fTemp30) < fConst5) * fTemp102 + fSlow272 * float((fSlow270 * fTemp30) < fConst5) * fTemp107 + fSlow269 * float((fSlow267 * fTemp30) < fConst5) * fTemp117 + fSlow266 * float((fSlow264 * fTemp30) < fConst5) * fTemp122 + fSlow263 * float((fSlow261 * fTemp30) < fConst5) * fTemp127 + fSlow260 * float((fSlow258 * fTemp30) < fConst5) * fTemp132 + fSlow257 * float((fSlow255 * fTemp30) < fConst5) * fTemp137 + fSlow254 * float((fSlow252 * fTemp30) < fConst5) * fTemp162 + fSlow251 * float((fSlow249 * fTemp30) < fConst5) * fTemp192 + fSlow248 * float((fSlow246 * fTemp30) < fConst5) * fTemp207 + fSlow245 * float((fSlow243 * fTemp30) < fConst5) * fTemp212 + fSlow242 * float((fSlow240 * fTemp30) < fConst5) * fTemp222 + fSlow239 * float((fSlow237 * fTemp30) < fConst5) * fTemp227 + fSlow236 * float((fSlow234 * fTemp30) < fConst5) * fTemp232 + fSlow233 * float((fSlow231 * fTemp30) < fConst5) * fTemp262 + fSlow230 * float((fSlow228 * fTemp30) < fConst5) * fTemp287 + fSlow227 * float((fSlow225 * fTemp30) < fConst5) * fTemp297 + fSlow224 * float((fSlow222 * fTemp30) < fConst5) * fTemp322 + fSlow221 * float((fSlow219 * fTemp30) < fConst5) * fTemp332 + fSlow218 * float((fSlow216 * fTemp30) < fConst5) * fTemp347 + fSlow215 * float((fSlow213 * fTemp30) < fConst5) * (fTemp39 * fTemp349 - fTemp37 * fTemp347) + fTemp38 * (2.0f * fSlow212 * float((fSlow210 * fTemp30) < fConst5) + 4.0f * fTemp40 * fSlow209 * float((fSlow207 * fTemp30) < fConst5) + fSlow206 * float((fSlow204 * fTemp30) < fConst5) * fTemp46 + fSlow203 * float((fSlow201 * fTemp30) < fConst5) * fTemp51 + fSlow200 * float((fSlow198 * fTemp30) < fConst5) * fTemp56 + fSlow197 * float((fSlow195 * fTemp30) < fConst5) * fTemp61 + fSlow194 * float((fSlow192 * fTemp30) < fConst5) * fTemp66 + fSlow191 * float((fSlow189 * fTemp30) < fConst5) * fTemp71 + fSlow188 * float((fSlow186 * fTemp30) < fConst5) * fTemp76 + fSlow185 * float((fSlow183 * fTemp30) < fConst5) * fTemp81 + fSlow182 * float((fSlow180 * fTemp30) < fConst5) * fTemp86 + fSlow179 * float((fSlow177 * fTemp30) < fConst5) * fTemp91 + fSlow176 * float((fSlow174 * fTemp30) < fConst5) * fTemp96 + fSlow173 * float((fSlow171 * fTemp30) < fConst5) * fTemp101 + fSlow170 * float((fSlow168 * fTemp30) < fConst5) * fTemp106 + fSlow167 * float((fSlow165 * fTemp30) < fConst5) * fTemp111 + fSlow164 * float((fSlow162 * fTemp30) < fConst5) * fTemp116 + fSlow161 * float((fSlow159 * fTemp30) < fConst5) * fTemp121 + fSlow158 * float((fSlow156 * fTemp30) < fConst5) * fTemp126 + fSlow155 * float((fSlow153 * fTemp30) < fConst5) * fTemp131 + fSlow152 * float((fSlow150 * fTemp30) < fConst5) * fTemp136 + fSlow149 * float((fSlow147 * fTemp30) < fConst5) * fTemp141 + fSlow146 * float((fSlow144 * fTemp30) < fConst5) * fTemp146 + fSlow143 * float((fSlow141 * fTemp30) < fConst5) * fTemp151 + fSlow140 * float((fSlow138 * fTemp30) < fConst5) * fTemp156 + fSlow137 * float((fSlow135 * fTemp30) < fConst5) * fTemp161 + fSlow134 * float((fSlow132 * fTemp30) < fConst5) * fTemp166 + fSlow131 * float((fSlow129 * fTemp30) < fConst5) * fTemp171 + fSlow128 * float((fSlow126 * fTemp30) < fConst5) * fTemp176 + fSlow125 * float((fSlow123 * fTemp30) < fConst5) * fTemp181 + fSlow122 * float((fSlow120 * fTemp30) < fConst5) * fTemp186 + fSlow119 * float((fSlow117 * fTemp30) < fConst5) * fTemp191 + fSlow116 * float((fSlow114 * fTemp30) < fConst5) * fTemp196 + fSlow113 * float((fSlow111 * fTemp30) < fConst5) * fTemp201 + fSlow110 * float((fSlow108 * fTemp30) < fConst5) * fTemp206 + fSlow107 * float((fSlow105 * fTemp30) < fConst5) * fTemp211 + fSlow104 * float((fSlow102 * fTemp30) < fConst5) * fTemp216 + fSlow101 * float((fSlow99 * fTemp30) < fConst5) * fTemp221 + fSlow98 * float((fSlow96 * fTemp30) < fConst5) * fTemp226 + fSlow95 * float((fSlow93 * fTemp30) < fConst5) * fTemp231 + fSlow92 * float((fSlow90 * fTemp30) < fConst5) * fTemp236 + fSlow89 * float((fSlow87 * fTemp30) < fConst5) * fTemp241 + fSlow86 * float((fSlow84 * fTemp30) < fConst5) * fTemp246 + fSlow83 * float((fSlow81 * fTemp30) < fConst5) * fTemp251 + fSlow80 * float((fSlow78 * fTemp30) < fConst5) * fTemp256 + fSlow77 * float((fSlow75 * fTemp30) < fConst5) * fTemp261 + fSlow74 * float((fSlow72 * fTemp30) < fConst5) * fTemp266 + fSlow71 * float((fSlow69 * fTemp30) < fConst5) * fTemp271 + fSlow68 * float((fSlow66 * fTemp30) < fConst5) * fTemp276 + fSlow65 * float((fSlow63 * fTemp30) < fConst5) * fTemp281 + fSlow62 * float((fSlow60 * fTemp30) < fConst5) * fTemp286 + fSlow59 * float((fSlow57 * fTemp30) < fConst5) * fTemp291 + fSlow56 * float((fSlow54 * fTemp30) < fConst5) * fTemp296 + fSlow53 * float((fSlow51 * fTemp30) < fConst5) * fTemp301 + fSlow50 * float((fSlow48 * fTemp30) < fConst5) * fTemp306 + fSlow47 * float((fSlow45 * fTemp30) < fConst5) * fTemp311 + fSlow44 * float((fSlow42 * fTemp30) < fConst5) * fTemp316 + fSlow41 * float((fSlow39 * fTemp30) < fConst5) * fTemp321 + fSlow38 * float((fSlow36 * fTemp30) < fConst5) * fTemp326 + fSlow35 * float((fSlow33 * fTemp30) < fConst5) * fTemp331 + fSlow32 * float((fSlow30 * fTemp30) < fConst5) * fTemp336 + fSlow29 * float((fSlow27 * fTemp30) < fConst5) * fTemp341 + fSlow26 * float((fSlow22 * fTemp30) < fConst5) * fTemp346 + fSlow21 * float((fSlow14 * fTemp30) < fConst5) * (fTemp39 * (fTemp348 + fTemp349) - fTemp37 * (fTemp347 + fTemp347 + fTemp346))));
			float fTemp353 = float(input0[i0]);
			int iTemp354 = fTemp353 > 0.0f;
			float fTemp355 = 0.0095f * float(iTemp354);
			float fTemp356 = std::pow(2.0f, -(0.00083333335f * (fTemp355 + 0.7511f * fTemp353)));
			float fTemp357 = fSlow410 * fTemp29 * fTemp356;
			float fTemp358 = 1.0737418e+09f * (fTemp357 - std::rint(fTemp357));
			float fTemp359 = std::floor(fTemp358);
			int iTemp360 = iRec9[1] + int(16777216.0f * (fTemp358 - fTemp359));
			iRec8[0] = ((iTemp2) ? int(1.0737418e+09f * (fTemp357 - std::floor(fTemp357))) & 1073741823 : (iRec8[1] + int(fTemp359) + (iTemp360 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp2) ? 0 : iTemp360 & 16777215);
			float fTemp361 = ((iTemp354) ? 0.6666667f : ((iTemp27) ? 1.3333334f : 1.0f));
			float fTemp362 = fConst9 * fTemp28;
			float fTemp363 = 1.0737418e+09f * (fTemp362 - std::rint(fTemp362));
			float fTemp364 = std::floor(fTemp363);
			int iTemp365 = iRec11[1] + int(16777216.0f * (fTemp363 - fTemp364));
			iRec10[0] = ((iTemp2) ? int(1.0737418e+09f * (fTemp362 - std::floor(fTemp362))) & 1073741823 : (iRec10[1] + int(fTemp364) + (iTemp365 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp2) ? 0 : iTemp365 & 16777215);
			float fTemp366 = fSlow411 * std::sin(3.7450704e-07f * float(iRec10[0] >> 6));
			float fTemp367 = fTemp28 * ((iTemp27) ? 0.99860257f : 1.0f) * fTemp26;
			float fTemp368 = fTemp367 * fTemp10;
			float fTemp369 = fSlow13 * fTemp368;
			float fTemp370 = 1.0737418e+09f * (fTemp369 - std::rint(fTemp369));
			float fTemp371 = std::floor(fTemp370);
			int iTemp372 = iRec13[1] + int(16777216.0f * (fTemp370 - fTemp371));
			iRec12[0] = ((iTemp2) ? int(1.0737418e+09f * (fTemp369 - std::floor(fTemp369))) & 1073741823 : (iRec12[1] + int(fTemp371) + (iTemp372 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp2) ? 0 : iTemp372 & 16777215);
			float fTemp373 = 3.7450704e-07f * float(iRec12[0] >> 6);
			float fTemp374 = std::sin(fTemp373);
			float fTemp375 = Ffi_logicfm_faustpower2_f(fTemp374);
			float fTemp376 = std::cos(fTemp373);
			float fTemp377 = Ffi_logicfm_faustpower2_f(fTemp376);
			float fTemp378 = 3.0f * fTemp377 - fTemp375;
			float fTemp379 = fTemp377 - fTemp375;
			float fTemp380 = 4.0f * fTemp379;
			float fTemp381 = fTemp377 - 3.0f * fTemp375;
			float fTemp382 = fTemp381 + fTemp380;
			float fTemp383 = fTemp377 * fTemp382 - fTemp375 * fTemp378;
			float fTemp384 = fTemp378 + fTemp380;
			float fTemp385 = fTemp377 * (fTemp381 + fTemp382) - fTemp375 * (fTemp378 + fTemp384);
			float fTemp386 = fTemp377 * fTemp381 - fTemp375 * fTemp384;
			float fTemp387 = fTemp386 + fTemp385;
			float fTemp388 = fTemp377 * fTemp387 - fTemp375 * fTemp383;
			float fTemp389 = fTemp383 + fTemp385;
			float fTemp390 = fTemp377 * (fTemp386 + fTemp387) - fTemp375 * (fTemp383 + fTemp389);
			float fTemp391 = fTemp377 * fTemp386 - fTemp375 * fTemp389;
			float fTemp392 = fTemp391 + fTemp390;
			float fTemp393 = fTemp377 * fTemp392 - fTemp375 * fTemp388;
			float fTemp394 = fTemp388 + fTemp390;
			float fTemp395 = fTemp377 * (fTemp391 + fTemp392) - fTemp375 * (fTemp388 + fTemp394);
			float fTemp396 = fTemp377 * fTemp391 - fTemp375 * fTemp394;
			float fTemp397 = fTemp396 + fTemp395;
			float fTemp398 = fTemp377 * fTemp397 - fTemp375 * fTemp393;
			float fTemp399 = fTemp393 + fTemp395;
			float fTemp400 = fTemp377 * (fTemp396 + fTemp397) - fTemp375 * (fTemp393 + fTemp399);
			float fTemp401 = fTemp377 * fTemp396 - fTemp375 * fTemp399;
			float fTemp402 = fTemp401 + fTemp400;
			float fTemp403 = fTemp377 * fTemp402 - fTemp375 * fTemp398;
			float fTemp404 = fTemp398 + fTemp400;
			float fTemp405 = fTemp377 * (fTemp401 + fTemp402) - fTemp375 * (fTemp398 + fTemp404);
			float fTemp406 = fTemp377 * fTemp401 - fTemp375 * fTemp404;
			float fTemp407 = fTemp406 + fTemp405;
			float fTemp408 = fTemp377 * fTemp407 - fTemp375 * fTemp403;
			float fTemp409 = fTemp403 + fTemp405;
			float fTemp410 = fTemp377 * (fTemp406 + fTemp407) - fTemp375 * (fTemp403 + fTemp409);
			float fTemp411 = fTemp377 * fTemp406 - fTemp375 * fTemp409;
			float fTemp412 = fTemp411 + fTemp410;
			float fTemp413 = fTemp377 * fTemp412 - fTemp375 * fTemp408;
			float fTemp414 = fTemp408 + fTemp410;
			float fTemp415 = fTemp377 * (fTemp411 + fTemp412) - fTemp375 * (fTemp408 + fTemp414);
			float fTemp416 = fTemp377 * fTemp411 - fTemp375 * fTemp414;
			float fTemp417 = fTemp416 + fTemp415;
			float fTemp418 = fTemp377 * fTemp417 - fTemp375 * fTemp413;
			float fTemp419 = fTemp413 + fTemp415;
			float fTemp420 = fTemp377 * (fTemp416 + fTemp417) - fTemp375 * (fTemp413 + fTemp419);
			float fTemp421 = fTemp377 * fTemp416 - fTemp375 * fTemp419;
			float fTemp422 = fTemp421 + fTemp420;
			float fTemp423 = fTemp377 * fTemp422 - fTemp375 * fTemp418;
			float fTemp424 = fTemp418 + fTemp420;
			float fTemp425 = fTemp377 * (fTemp421 + fTemp422) - fTemp375 * (fTemp418 + fTemp424);
			float fTemp426 = fTemp377 * fTemp421 - fTemp375 * fTemp424;
			float fTemp427 = fTemp426 + fTemp425;
			float fTemp428 = fTemp377 * fTemp427 - fTemp375 * fTemp423;
			float fTemp429 = fTemp423 + fTemp425;
			float fTemp430 = fTemp377 * (fTemp426 + fTemp427) - fTemp375 * (fTemp423 + fTemp429);
			float fTemp431 = fTemp377 * fTemp426 - fTemp375 * fTemp429;
			float fTemp432 = fTemp431 + fTemp430;
			float fTemp433 = fTemp377 * fTemp432 - fTemp375 * fTemp428;
			float fTemp434 = fTemp428 + fTemp430;
			float fTemp435 = fTemp377 * (fTemp431 + fTemp432) - fTemp375 * (fTemp428 + fTemp434);
			float fTemp436 = fTemp377 * fTemp431 - fTemp375 * fTemp434;
			float fTemp437 = fTemp436 + fTemp435;
			float fTemp438 = fTemp377 * fTemp437 - fTemp375 * fTemp433;
			float fTemp439 = fTemp433 + fTemp435;
			float fTemp440 = fTemp377 * (fTemp436 + fTemp437) - fTemp375 * (fTemp433 + fTemp439);
			float fTemp441 = fTemp377 * fTemp436 - fTemp375 * fTemp439;
			float fTemp442 = fTemp441 + fTemp440;
			float fTemp443 = fTemp377 * fTemp442 - fTemp375 * fTemp438;
			float fTemp444 = fTemp438 + fTemp440;
			float fTemp445 = fTemp377 * (fTemp441 + fTemp442) - fTemp375 * (fTemp438 + fTemp444);
			float fTemp446 = fTemp377 * fTemp441 - fTemp375 * fTemp444;
			float fTemp447 = fTemp446 + fTemp445;
			float fTemp448 = fTemp377 * fTemp447 - fTemp375 * fTemp443;
			float fTemp449 = fTemp443 + fTemp445;
			float fTemp450 = fTemp377 * (fTemp446 + fTemp447) - fTemp375 * (fTemp443 + fTemp449);
			float fTemp451 = fTemp377 * fTemp446 - fTemp375 * fTemp449;
			float fTemp452 = fTemp451 + fTemp450;
			float fTemp453 = fTemp377 * fTemp452 - fTemp375 * fTemp448;
			float fTemp454 = fTemp448 + fTemp450;
			float fTemp455 = fTemp377 * (fTemp451 + fTemp452) - fTemp375 * (fTemp448 + fTemp454);
			float fTemp456 = fTemp377 * fTemp451 - fTemp375 * fTemp454;
			float fTemp457 = fTemp456 + fTemp455;
			float fTemp458 = fTemp377 * fTemp457 - fTemp375 * fTemp453;
			float fTemp459 = fTemp453 + fTemp455;
			float fTemp460 = fTemp377 * (fTemp456 + fTemp457) - fTemp375 * (fTemp453 + fTemp459);
			float fTemp461 = fTemp377 * fTemp456 - fTemp375 * fTemp459;
			float fTemp462 = fTemp461 + fTemp460;
			float fTemp463 = fTemp377 * fTemp462 - fTemp375 * fTemp458;
			float fTemp464 = fTemp458 + fTemp460;
			float fTemp465 = fTemp377 * (fTemp461 + fTemp462) - fTemp375 * (fTemp458 + fTemp464);
			float fTemp466 = fTemp377 * fTemp461 - fTemp375 * fTemp464;
			float fTemp467 = fTemp466 + fTemp465;
			float fTemp468 = fTemp377 * fTemp467 - fTemp375 * fTemp463;
			float fTemp469 = fTemp463 + fTemp465;
			float fTemp470 = fTemp377 * (fTemp466 + fTemp467) - fTemp375 * (fTemp463 + fTemp469);
			float fTemp471 = fTemp377 * fTemp466 - fTemp375 * fTemp469;
			float fTemp472 = fTemp471 + fTemp470;
			float fTemp473 = fTemp377 * fTemp472 - fTemp375 * fTemp468;
			float fTemp474 = fTemp468 + fTemp470;
			float fTemp475 = fTemp377 * (fTemp471 + fTemp472) - fTemp375 * (fTemp468 + fTemp474);
			float fTemp476 = fTemp377 * fTemp471 - fTemp375 * fTemp474;
			float fTemp477 = fTemp476 + fTemp475;
			float fTemp478 = fTemp377 * fTemp477 - fTemp375 * fTemp473;
			float fTemp479 = fTemp473 + fTemp475;
			float fTemp480 = fTemp377 * (fTemp476 + fTemp477) - fTemp375 * (fTemp473 + fTemp479);
			float fTemp481 = fTemp377 * fTemp476 - fTemp375 * fTemp479;
			float fTemp482 = fTemp481 + fTemp480;
			float fTemp483 = fTemp377 * fTemp482 - fTemp375 * fTemp478;
			float fTemp484 = fTemp478 + fTemp480;
			float fTemp485 = fTemp377 * (fTemp481 + fTemp482) - fTemp375 * (fTemp478 + fTemp484);
			float fTemp486 = fTemp377 * fTemp481 - fTemp375 * fTemp484;
			float fTemp487 = fTemp486 + fTemp485;
			float fTemp488 = fTemp377 * fTemp487 - fTemp375 * fTemp483;
			float fTemp489 = fTemp483 + fTemp485;
			float fTemp490 = fTemp377 * (fTemp486 + fTemp487) - fTemp375 * (fTemp483 + fTemp489);
			float fTemp491 = fTemp377 * fTemp486 - fTemp375 * fTemp489;
			float fTemp492 = fTemp491 + fTemp490;
			float fTemp493 = fTemp377 * fTemp492 - fTemp375 * fTemp488;
			float fTemp494 = fTemp488 + fTemp490;
			float fTemp495 = fTemp377 * (fTemp491 + fTemp492) - fTemp375 * (fTemp488 + fTemp494);
			float fTemp496 = fTemp377 * fTemp491 - fTemp375 * fTemp494;
			float fTemp497 = fTemp496 + fTemp495;
			float fTemp498 = fTemp377 * fTemp497 - fTemp375 * fTemp493;
			float fTemp499 = fTemp493 + fTemp495;
			float fTemp500 = fTemp377 * (fTemp496 + fTemp497) - fTemp375 * (fTemp493 + fTemp499);
			float fTemp501 = fTemp377 * fTemp496 - fTemp375 * fTemp499;
			float fTemp502 = fTemp501 + fTemp500;
			float fTemp503 = fTemp377 * fTemp502 - fTemp375 * fTemp498;
			float fTemp504 = fTemp498 + fTemp500;
			float fTemp505 = fTemp377 * (fTemp501 + fTemp502) - fTemp375 * (fTemp498 + fTemp504);
			float fTemp506 = fTemp377 * fTemp501 - fTemp375 * fTemp504;
			float fTemp507 = fTemp506 + fTemp505;
			float fTemp508 = fTemp377 * fTemp507 - fTemp375 * fTemp503;
			float fTemp509 = fTemp503 + fTemp505;
			float fTemp510 = fTemp377 * (fTemp506 + fTemp507) - fTemp375 * (fTemp503 + fTemp509);
			float fTemp511 = fTemp377 * fTemp506 - fTemp375 * fTemp509;
			float fTemp512 = fTemp511 + fTemp510;
			float fTemp513 = fTemp377 * fTemp512 - fTemp375 * fTemp508;
			float fTemp514 = fTemp508 + fTemp510;
			float fTemp515 = fTemp377 * (fTemp511 + fTemp512) - fTemp375 * (fTemp508 + fTemp514);
			float fTemp516 = fTemp377 * fTemp511 - fTemp375 * fTemp514;
			float fTemp517 = fTemp516 + fTemp515;
			float fTemp518 = fTemp377 * fTemp517 - fTemp375 * fTemp513;
			float fTemp519 = fTemp513 + fTemp515;
			float fTemp520 = fTemp377 * (fTemp516 + fTemp517) - fTemp375 * (fTemp513 + fTemp519);
			float fTemp521 = fTemp377 * fTemp516 - fTemp375 * fTemp519;
			float fTemp522 = fTemp521 + fTemp520;
			float fTemp523 = fTemp377 * fTemp522 - fTemp375 * fTemp518;
			float fTemp524 = fTemp518 + fTemp520;
			float fTemp525 = fTemp377 * (fTemp521 + fTemp522) - fTemp375 * (fTemp518 + fTemp524);
			float fTemp526 = fTemp377 * fTemp521 - fTemp375 * fTemp524;
			float fTemp527 = fTemp526 + fTemp525;
			float fTemp528 = fTemp377 * fTemp527 - fTemp375 * fTemp523;
			float fTemp529 = fTemp523 + fTemp525;
			float fTemp530 = fTemp377 * (fTemp526 + fTemp527) - fTemp375 * (fTemp523 + fTemp529);
			float fTemp531 = fTemp377 * fTemp526 - fTemp375 * fTemp529;
			float fTemp532 = fTemp531 + fTemp530;
			float fTemp533 = fTemp377 * fTemp532 - fTemp375 * fTemp528;
			float fTemp534 = fTemp528 + fTemp530;
			float fTemp535 = fTemp377 * (fTemp531 + fTemp532) - fTemp375 * (fTemp528 + fTemp534);
			float fTemp536 = fTemp377 * fTemp531 - fTemp375 * fTemp534;
			float fTemp537 = fTemp536 + fTemp535;
			float fTemp538 = fTemp377 * fTemp537 - fTemp375 * fTemp533;
			float fTemp539 = fTemp533 + fTemp535;
			float fTemp540 = fTemp377 * (fTemp536 + fTemp537) - fTemp375 * (fTemp533 + fTemp539);
			float fTemp541 = fTemp377 * fTemp536 - fTemp375 * fTemp539;
			float fTemp542 = fTemp541 + fTemp540;
			float fTemp543 = fTemp377 * fTemp542 - fTemp375 * fTemp538;
			float fTemp544 = fTemp538 + fTemp540;
			float fTemp545 = fTemp377 * (fTemp541 + fTemp542) - fTemp375 * (fTemp538 + fTemp544);
			float fTemp546 = fTemp377 * fTemp541 - fTemp375 * fTemp544;
			float fTemp547 = fTemp546 + fTemp545;
			float fTemp548 = fTemp377 * fTemp547 - fTemp375 * fTemp543;
			float fTemp549 = fTemp543 + fTemp545;
			float fTemp550 = fTemp377 * (fTemp546 + fTemp547) - fTemp375 * (fTemp543 + fTemp549);
			float fTemp551 = fTemp377 * fTemp546 - fTemp375 * fTemp549;
			float fTemp552 = fTemp551 + fTemp550;
			float fTemp553 = fTemp377 * fTemp552 - fTemp375 * fTemp548;
			float fTemp554 = fTemp548 + fTemp550;
			float fTemp555 = fTemp377 * (fTemp551 + fTemp552) - fTemp375 * (fTemp548 + fTemp554);
			float fTemp556 = fTemp377 * fTemp551 - fTemp375 * fTemp554;
			float fTemp557 = fTemp556 + fTemp555;
			float fTemp558 = fTemp377 * fTemp557 - fTemp375 * fTemp553;
			float fTemp559 = fTemp553 + fTemp555;
			float fTemp560 = fTemp377 * (fTemp556 + fTemp557) - fTemp375 * (fTemp553 + fTemp559);
			float fTemp561 = fTemp377 * fTemp556 - fTemp375 * fTemp559;
			float fTemp562 = fTemp561 + fTemp560;
			float fTemp563 = fTemp377 * fTemp562 - fTemp375 * fTemp558;
			float fTemp564 = fTemp558 + fTemp560;
			float fTemp565 = fTemp377 * (fTemp561 + fTemp562) - fTemp375 * (fTemp558 + fTemp564);
			float fTemp566 = fTemp377 * fTemp561 - fTemp375 * fTemp564;
			float fTemp567 = fTemp566 + fTemp565;
			float fTemp568 = fTemp377 * fTemp567 - fTemp375 * fTemp563;
			float fTemp569 = fTemp563 + fTemp565;
			float fTemp570 = fTemp377 * (fTemp566 + fTemp567) - fTemp375 * (fTemp563 + fTemp569);
			float fTemp571 = fTemp377 * fTemp566 - fTemp375 * fTemp569;
			float fTemp572 = fTemp571 + fTemp570;
			float fTemp573 = fTemp377 * fTemp572 - fTemp375 * fTemp568;
			float fTemp574 = fTemp568 + fTemp570;
			float fTemp575 = fTemp377 * (fTemp571 + fTemp572) - fTemp375 * (fTemp568 + fTemp574);
			float fTemp576 = fTemp377 * fTemp571 - fTemp375 * fTemp574;
			float fTemp577 = fTemp576 + fTemp575;
			float fTemp578 = fTemp377 * fTemp577 - fTemp375 * fTemp573;
			float fTemp579 = fTemp573 + fTemp575;
			float fTemp580 = fTemp377 * (fTemp576 + fTemp577) - fTemp375 * (fTemp573 + fTemp579);
			float fTemp581 = fTemp377 * fTemp576 - fTemp375 * fTemp579;
			float fTemp582 = fTemp581 + fTemp580;
			float fTemp583 = fTemp377 * fTemp582 - fTemp375 * fTemp578;
			float fTemp584 = fTemp578 + fTemp580;
			float fTemp585 = fTemp377 * (fTemp581 + fTemp582) - fTemp375 * (fTemp578 + fTemp584);
			float fTemp586 = fTemp377 * fTemp581 - fTemp375 * fTemp584;
			float fTemp587 = fTemp586 + fTemp585;
			float fTemp588 = fTemp377 * fTemp587 - fTemp375 * fTemp583;
			float fTemp589 = fTemp583 + fTemp585;
			float fTemp590 = fTemp377 * (fTemp586 + fTemp587) - fTemp375 * (fTemp583 + fTemp589);
			float fTemp591 = fTemp377 * fTemp586 - fTemp375 * fTemp589;
			float fTemp592 = fTemp591 + fTemp590;
			float fTemp593 = fTemp377 * fTemp592 - fTemp375 * fTemp588;
			float fTemp594 = fTemp588 + fTemp590;
			float fTemp595 = fTemp377 * (fTemp591 + fTemp592) - fTemp375 * (fTemp588 + fTemp594);
			float fTemp596 = fTemp377 * fTemp591 - fTemp375 * fTemp594;
			float fTemp597 = fTemp596 + fTemp595;
			float fTemp598 = fTemp377 * fTemp597 - fTemp375 * fTemp593;
			float fTemp599 = fTemp593 + fTemp595;
			float fTemp600 = fTemp377 * (fTemp596 + fTemp597) - fTemp375 * (fTemp593 + fTemp599);
			float fTemp601 = fTemp377 * fTemp596 - fTemp375 * fTemp599;
			float fTemp602 = fTemp601 + fTemp600;
			float fTemp603 = fTemp377 * fTemp602 - fTemp375 * fTemp598;
			float fTemp604 = fTemp598 + fTemp600;
			float fTemp605 = fTemp377 * (fTemp601 + fTemp602) - fTemp375 * (fTemp598 + fTemp604);
			float fTemp606 = fTemp377 * fTemp601 - fTemp375 * fTemp604;
			float fTemp607 = fTemp606 + fTemp605;
			float fTemp608 = fTemp377 * fTemp607 - fTemp375 * fTemp603;
			float fTemp609 = fTemp603 + fTemp605;
			float fTemp610 = fTemp377 * (fTemp606 + fTemp607) - fTemp375 * (fTemp603 + fTemp609);
			float fTemp611 = fTemp377 * fTemp606 - fTemp375 * fTemp609;
			float fTemp612 = fTemp611 + fTemp610;
			float fTemp613 = fTemp377 * fTemp612 - fTemp375 * fTemp608;
			float fTemp614 = fTemp608 + fTemp610;
			float fTemp615 = fTemp377 * (fTemp611 + fTemp612) - fTemp375 * (fTemp608 + fTemp614);
			float fTemp616 = fTemp377 * fTemp611 - fTemp375 * fTemp614;
			float fTemp617 = fTemp616 + fTemp615;
			float fTemp618 = fTemp377 * fTemp617 - fTemp375 * fTemp613;
			float fTemp619 = fTemp613 + fTemp615;
			float fTemp620 = fTemp377 * (fTemp616 + fTemp617) - fTemp375 * (fTemp613 + fTemp619);
			float fTemp621 = fTemp377 * fTemp616 - fTemp375 * fTemp619;
			float fTemp622 = fTemp621 + fTemp620;
			float fTemp623 = fTemp377 * fTemp622 - fTemp375 * fTemp618;
			float fTemp624 = fTemp618 + fTemp620;
			float fTemp625 = fTemp377 * (fTemp621 + fTemp622) - fTemp375 * (fTemp618 + fTemp624);
			float fTemp626 = fTemp377 * fTemp621 - fTemp375 * fTemp624;
			float fTemp627 = fTemp626 + fTemp625;
			float fTemp628 = fTemp377 * fTemp627 - fTemp375 * fTemp623;
			float fTemp629 = fTemp623 + fTemp625;
			float fTemp630 = fTemp377 * (fTemp626 + fTemp627) - fTemp375 * (fTemp623 + fTemp629);
			float fTemp631 = fTemp377 * fTemp626 - fTemp375 * fTemp629;
			float fTemp632 = fTemp631 + fTemp630;
			float fTemp633 = fTemp377 * fTemp632 - fTemp375 * fTemp628;
			float fTemp634 = fTemp628 + fTemp630;
			float fTemp635 = fTemp377 * (fTemp631 + fTemp632) - fTemp375 * (fTemp628 + fTemp634);
			float fTemp636 = fTemp377 * fTemp631 - fTemp375 * fTemp634;
			float fTemp637 = fTemp636 + fTemp635;
			float fTemp638 = fTemp377 * fTemp637 - fTemp375 * fTemp633;
			float fTemp639 = fTemp633 + fTemp635;
			float fTemp640 = fTemp377 * (fTemp636 + fTemp637) - fTemp375 * (fTemp633 + fTemp639);
			float fTemp641 = fTemp377 * fTemp636 - fTemp375 * fTemp639;
			float fTemp642 = fTemp641 + fTemp640;
			float fTemp643 = fTemp377 * fTemp642 - fTemp375 * fTemp638;
			float fTemp644 = fTemp638 + fTemp640;
			float fTemp645 = fTemp377 * (fTemp641 + fTemp642) - fTemp375 * (fTemp638 + fTemp644);
			float fTemp646 = fTemp377 * fTemp641 - fTemp375 * fTemp644;
			float fTemp647 = fTemp646 + fTemp645;
			float fTemp648 = fTemp377 * fTemp647 - fTemp375 * fTemp643;
			float fTemp649 = fTemp643 + fTemp645;
			float fTemp650 = fTemp377 * (fTemp646 + fTemp647) - fTemp375 * (fTemp643 + fTemp649);
			float fTemp651 = fTemp377 * fTemp646 - fTemp375 * fTemp649;
			float fTemp652 = fTemp651 + fTemp650;
			float fTemp653 = fTemp377 * fTemp652 - fTemp375 * fTemp648;
			float fTemp654 = fTemp648 + fTemp650;
			float fTemp655 = fTemp377 * (fTemp651 + fTemp652) - fTemp375 * (fTemp648 + fTemp654);
			float fTemp656 = fTemp377 * fTemp651 - fTemp375 * fTemp654;
			float fTemp657 = fTemp656 + fTemp655;
			float fTemp658 = fTemp377 * fTemp657 - fTemp375 * fTemp653;
			float fTemp659 = fTemp653 + fTemp655;
			float fTemp660 = fTemp377 * (fTemp656 + fTemp657) - fTemp375 * (fTemp653 + fTemp659);
			float fTemp661 = fTemp377 * fTemp656 - fTemp375 * fTemp659;
			float fTemp662 = fTemp661 + fTemp660;
			float fTemp663 = fTemp377 * fTemp662 - fTemp375 * fTemp658;
			float fTemp664 = fTemp658 + fTemp660;
			float fTemp665 = fTemp377 * (fTemp661 + fTemp662) - fTemp375 * (fTemp658 + fTemp664);
			float fTemp666 = fTemp377 * fTemp661 - fTemp375 * fTemp664;
			float fTemp667 = fTemp666 + fTemp665;
			float fTemp668 = fTemp377 * fTemp667 - fTemp375 * fTemp663;
			float fTemp669 = fTemp663 + fTemp665;
			float fTemp670 = fTemp377 * (fTemp666 + fTemp667) - fTemp375 * (fTemp663 + fTemp669);
			float fTemp671 = fTemp377 * fTemp666 - fTemp375 * fTemp669;
			float fTemp672 = fTemp671 + fTemp670;
			float fTemp673 = fTemp377 * fTemp672 - fTemp375 * fTemp668;
			float fTemp674 = fTemp668 + fTemp670;
			float fTemp675 = fTemp377 * (fTemp671 + fTemp672) - fTemp375 * (fTemp668 + fTemp674);
			float fTemp676 = fTemp377 * fTemp671 - fTemp375 * fTemp674;
			float fTemp677 = fTemp676 + fTemp675;
			float fTemp678 = fTemp377 * fTemp677 - fTemp375 * fTemp673;
			float fTemp679 = fTemp673 + fTemp675;
			float fTemp680 = fTemp377 * (fTemp676 + fTemp677) - fTemp375 * (fTemp673 + fTemp679);
			float fTemp681 = fTemp377 * fTemp676 - fTemp375 * fTemp679;
			float fTemp682 = fTemp681 + fTemp680;
			float fTemp683 = fTemp377 * fTemp682 - fTemp375 * fTemp678;
			float fTemp684 = fTemp678 + fTemp680;
			float fTemp685 = fTemp377 * (fTemp681 + fTemp682) - fTemp375 * (fTemp678 + fTemp684);
			float fTemp686 = fTemp377 * fTemp681 - fTemp375 * fTemp684;
			float fTemp687 = fTemp686 + fTemp685;
			float fTemp688 = fTemp351 * fTemp374 * (fTemp376 * (2.0f * fSlow212 * float((fSlow210 * fTemp368) < fConst5) + 4.0f * fSlow209 * fTemp379 * float((fSlow207 * fTemp368) < fConst5) + fSlow206 * float((fSlow204 * fTemp368) < fConst5) * fTemp385 + fSlow203 * float((fSlow201 * fTemp368) < fConst5) * fTemp390 + fSlow200 * float((fSlow198 * fTemp368) < fConst5) * fTemp395 + fSlow197 * float((fSlow195 * fTemp368) < fConst5) * fTemp400 + fSlow194 * float((fSlow192 * fTemp368) < fConst5) * fTemp405 + fSlow191 * float((fSlow189 * fTemp368) < fConst5) * fTemp410 + fSlow188 * float((fSlow186 * fTemp368) < fConst5) * fTemp415 + fSlow185 * float((fSlow183 * fTemp368) < fConst5) * fTemp420 + fSlow182 * float((fSlow180 * fTemp368) < fConst5) * fTemp425 + fSlow179 * float((fSlow177 * fTemp368) < fConst5) * fTemp430 + fSlow176 * float((fSlow174 * fTemp368) < fConst5) * fTemp435 + fSlow173 * float((fSlow171 * fTemp368) < fConst5) * fTemp440 + fSlow170 * float((fSlow168 * fTemp368) < fConst5) * fTemp445 + fSlow167 * float((fSlow165 * fTemp368) < fConst5) * fTemp450 + fSlow164 * float((fSlow162 * fTemp368) < fConst5) * fTemp455 + fSlow161 * float((fSlow159 * fTemp368) < fConst5) * fTemp460 + fSlow158 * float((fSlow156 * fTemp368) < fConst5) * fTemp465 + fSlow155 * float((fSlow153 * fTemp368) < fConst5) * fTemp470 + fSlow152 * float((fSlow150 * fTemp368) < fConst5) * fTemp475 + fSlow149 * float((fSlow147 * fTemp368) < fConst5) * fTemp480 + fSlow146 * float((fSlow144 * fTemp368) < fConst5) * fTemp485 + fSlow143 * float((fSlow141 * fTemp368) < fConst5) * fTemp490 + fSlow140 * float((fSlow138 * fTemp368) < fConst5) * fTemp495 + fSlow137 * float((fSlow135 * fTemp368) < fConst5) * fTemp500 + fSlow134 * float((fSlow132 * fTemp368) < fConst5) * fTemp505 + fSlow131 * float((fSlow129 * fTemp368) < fConst5) * fTemp510 + fSlow128 * float((fSlow126 * fTemp368) < fConst5) * fTemp515 + fSlow125 * float((fSlow123 * fTemp368) < fConst5) * fTemp520 + fSlow122 * float((fSlow120 * fTemp368) < fConst5) * fTemp525 + fSlow119 * float((fSlow117 * fTemp368) < fConst5) * fTemp530 + fSlow116 * float((fSlow114 * fTemp368) < fConst5) * fTemp535 + fSlow113 * float((fSlow111 * fTemp368) < fConst5) * fTemp540 + fSlow110 * float((fSlow108 * fTemp368) < fConst5) * fTemp545 + fSlow107 * float((fSlow105 * fTemp368) < fConst5) * fTemp550 + fSlow104 * float((fSlow102 * fTemp368) < fConst5) * fTemp555 + fSlow101 * float((fSlow99 * fTemp368) < fConst5) * fTemp560 + fSlow98 * float((fSlow96 * fTemp368) < fConst5) * fTemp565 + fSlow95 * float((fSlow93 * fTemp368) < fConst5) * fTemp570 + fSlow92 * float((fSlow90 * fTemp368) < fConst5) * fTemp575 + fSlow89 * float((fSlow87 * fTemp368) < fConst5) * fTemp580 + fSlow86 * float((fSlow84 * fTemp368) < fConst5) * fTemp585 + fSlow83 * float((fSlow81 * fTemp368) < fConst5) * fTemp590 + fSlow80 * float((fSlow78 * fTemp368) < fConst5) * fTemp595 + fSlow77 * float((fSlow75 * fTemp368) < fConst5) * fTemp600 + fSlow74 * float((fSlow72 * fTemp368) < fConst5) * fTemp605 + fSlow71 * float((fSlow69 * fTemp368) < fConst5) * fTemp610 + fSlow68 * float((fSlow66 * fTemp368) < fConst5) * fTemp615 + fSlow65 * float((fSlow63 * fTemp368) < fConst5) * fTemp620 + fSlow62 * float((fSlow60 * fTemp368) < fConst5) * fTemp625 + fSlow59 * float((fSlow57 * fTemp368) < fConst5) * fTemp630 + fSlow56 * float((fSlow54 * fTemp368) < fConst5) * fTemp635 + fSlow53 * float((fSlow51 * fTemp368) < fConst5) * fTemp640 + fSlow50 * float((fSlow48 * fTemp368) < fConst5) * fTemp645 + fSlow47 * float((fSlow45 * fTemp368) < fConst5) * fTemp650 + fSlow44 * float((fSlow42 * fTemp368) < fConst5) * fTemp655 + fSlow41 * float((fSlow39 * fTemp368) < fConst5) * fTemp660 + fSlow38 * float((fSlow36 * fTemp368) < fConst5) * fTemp665 + fSlow35 * float((fSlow33 * fTemp368) < fConst5) * fTemp670 + fSlow32 * float((fSlow30 * fTemp368) < fConst5) * fTemp675 + fSlow29 * float((fSlow27 * fTemp368) < fConst5) * fTemp680 + fSlow26 * float((fSlow22 * fTemp368) < fConst5) * fTemp685 + fSlow21 * float((fSlow14 * fTemp368) < fConst5) * (fTemp377 * (fTemp686 + fTemp687) - fTemp375 * (fTemp683 + fTemp683 + fTemp685))) + fSlow221 * float((fSlow219 * fTemp368) < fConst5) * fTemp668 + fSlow403 * float((fSlow401 * fTemp368) < fConst5) * fTemp678 + fSlow394 * float((fSlow392 * fTemp368) < fConst5) * fTemp653 + fSlow382 * float((fSlow380 * fTemp368) < fConst5) * fTemp638 + fSlow391 * float((fSlow389 * fTemp368) < fConst5) * fTemp648 + fSlow388 * float((fSlow386 * fTemp368) < fConst5) * fTemp643 + fSlow230 * float((fSlow228 * fTemp368) < fConst5) * fTemp623 + fSlow376 * float((fSlow374 * fTemp368) < fConst5) * fTemp613 + fSlow370 * float((fSlow368 * fTemp368) < fConst5) * fTemp603 + fSlow364 * float((fSlow362 * fTemp368) < fConst5) * fTemp593 + fSlow367 * float((fSlow365 * fTemp368) < fConst5) * fTemp588 + fSlow233 * float((fSlow231 * fTemp368) < fConst5) * fTemp598 + fSlow358 * float((fSlow356 * fTemp368) < fConst5) * fTemp573 + fSlow361 * float((fSlow359 * fTemp368) < fConst5) * fTemp578 + fSlow236 * float((fSlow234 * fTemp368) < fConst5) * fTemp568 + fSlow242 * float((fSlow240 * fTemp368) < fConst5) * fTemp558 + fSlow239 * float((fSlow237 * fTemp368) < fConst5) * fTemp563 + fSlow248 * float((fSlow246 * fTemp368) < fConst5) * fTemp543 + fSlow346 * float((fSlow344 * fTemp368) < fConst5) * fTemp538 + fSlow251 * float((fSlow249 * fTemp368) < fConst5) * fTemp528 + fSlow340 * float((fSlow338 * fTemp368) < fConst5) * fTemp518 + fSlow331 * float((fSlow329 * fTemp368) < fConst5) * fTemp503 + fSlow254 * float((fSlow252 * fTemp368) < fConst5) * fTemp498 + fSlow319 * float((fSlow317 * fTemp368) < fConst5) * fTemp488 + fSlow325 * float((fSlow323 * fTemp368) < fConst5) * fTemp483 + fSlow257 * float((fSlow255 * fTemp368) < fConst5) * fTemp473 + fSlow260 * float((fSlow258 * fTemp368) < fConst5) * fTemp468 + fSlow311 * float((fSlow309 * fTemp368) < fConst5) * fTemp378 + fSlow313 * float((fSlow12 * fTemp368) < fConst5) + fSlow308 * float((fSlow306 * fTemp368) < fConst5) * fTemp383 + fSlow305 * float((fSlow303 * fTemp368) < fConst5) * fTemp388 + fSlow302 * float((fSlow300 * fTemp368) < fConst5) * fTemp393 + fSlow299 * float((fSlow297 * fTemp368) < fConst5) * fTemp398 + fSlow296 * float((fSlow294 * fTemp368) < fConst5) * fTemp403 + fSlow293 * float((fSlow291 * fTemp368) < fConst5) * fTemp408 + fSlow290 * float((fSlow288 * fTemp368) < fConst5) * fTemp413 + fSlow287 * float((fSlow285 * fTemp368) < fConst5) * fTemp418 + fSlow284 * float((fSlow282 * fTemp368) < fConst5) * fTemp423 + fSlow281 * float((fSlow279 * fTemp368) < fConst5) * fTemp428 + fSlow278 * float((fSlow276 * fTemp368) < fConst5) * fTemp433 + fSlow275 * float((fSlow273 * fTemp368) < fConst5) * fTemp438 + fSlow272 * float((fSlow270 * fTemp368) < fConst5) * fTemp443 + fSlow316 * float((fSlow314 * fTemp368) < fConst5) * fTemp448 + fSlow269 * float((fSlow267 * fTemp368) < fConst5) * fTemp453 + fSlow266 * float((fSlow264 * fTemp368) < fConst5) * fTemp458 + fSlow263 * float((fSlow261 * fTemp368) < fConst5) * fTemp463 + fSlow322 * float((fSlow320 * fTemp368) < fConst5) * fTemp478 + fSlow328 * float((fSlow326 * fTemp368) < fConst5) * fTemp493 + fSlow337 * float((fSlow335 * fTemp368) < fConst5) * fTemp508 + fSlow334 * float((fSlow332 * fTemp368) < fConst5) * fTemp513 + fSlow343 * float((fSlow341 * fTemp368) < fConst5) * fTemp523 + fSlow349 * float((fSlow347 * fTemp368) < fConst5) * fTemp533 + fSlow245 * float((fSlow243 * fTemp368) < fConst5) * fTemp548 + fSlow352 * float((fSlow350 * fTemp368) < fConst5) * fTemp553 + fSlow355 * float((fSlow353 * fTemp368) < fConst5) * fTemp583 + fSlow373 * float((fSlow371 * fTemp368) < fConst5) * fTemp608 + fSlow379 * float((fSlow377 * fTemp368) < fConst5) * fTemp618 + fSlow385 * float((fSlow383 * fTemp368) < fConst5) * fTemp628 + fSlow227 * float((fSlow225 * fTemp368) < fConst5) * fTemp633 + fSlow224 * float((fSlow222 * fTemp368) < fConst5) * fTemp658 + fSlow397 * float((fSlow395 * fTemp368) < fConst5) * fTemp663 + fSlow400 * float((fSlow398 * fTemp368) < fConst5) * fTemp673 + fSlow218 * float((fSlow216 * fTemp368) < fConst5) * fTemp683 + fSlow215 * float((fSlow213 * fTemp368) < fConst5) * (fTemp377 * fTemp687 - fTemp375 * fTemp683));
			float fTemp689 = fSlow410 * fTemp367 * fTemp356;
			float fTemp690 = 1.0737418e+09f * (fTemp689 - std::rint(fTemp689));
			float fTemp691 = std::floor(fTemp690);
			int iTemp692 = iRec15[1] + int(16777216.0f * (fTemp690 - fTemp691));
			iRec14[0] = ((iTemp2) ? int(1.0737418e+09f * (fTemp689 - std::floor(fTemp689))) & 1073741823 : (iRec14[1] + int(fTemp691) + (iTemp692 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp2) ? 0 : iTemp692 & 16777215);
			float fTemp693 = std::pow(2.0f, 0.00083333335f * (0.7497f * fTemp353 - fTemp355));
			float fTemp694 = fSlow410 * fTemp29 * fTemp693;
			float fTemp695 = 1.0737418e+09f * (fTemp694 - std::rint(fTemp694));
			float fTemp696 = std::floor(fTemp695);
			int iTemp697 = iRec17[1] + int(16777216.0f * (fTemp695 - fTemp696));
			iRec16[0] = ((iTemp2) ? int(1.0737418e+09f * (fTemp694 - std::floor(fTemp694))) & 1073741823 : (iRec16[1] + int(fTemp696) + (iTemp697 >> 24)) & 1073741823);
			iRec17[0] = ((iTemp2) ? 0 : iTemp697 & 16777215);
			float fTemp698 = ((iTemp354 & iTemp27) ? 0.5f : 0.0f) * (std::sin(3.7450704e-07f * float(iRec16[0] >> 6) + fTemp352) + std::sin(3.7450704e-07f * float(iRec14[0] >> 6) + fTemp688));
			float fTemp699 = 0.5f * std::max<float>(-(6.9078f / std::max<float>(1.0f, fConst1 * float(input9[i0]))), -8e+01f);
			int iTemp700 = ((iTemp1) ? 0 : iTemp4 * std::max<int>(iRec19[1], fRec18[1] >= 1.0f));
			int iTemp701 = iTemp4 * (iTemp700 == 0);
			float fTemp702 = 0.5f * std::max<float>(-(6.9078f / std::max<float>(1.0f, fConst1 * float(input7[i0]))), -8e+01f);
			float fTemp703 = fRec18[1] + (((iTemp4) ? ((iTemp701) ? 1.0997688f : float(input8[i0])) : 0.0f) - fRec18[1]) * ((iTemp4) ? ((iTemp701) ? 1.0f - std::exp(-(2.4f / std::max<float>(1.0f, fConst2 * float(input6[i0])))) : -(2.0f * std::exp(fTemp702) * sinhf(fTemp702))) : -(2.0f * std::exp(fTemp699) * sinhf(fTemp699)));
			fRec18[0] = ((iTemp701) ? std::min<float>(fTemp703, 1.0f) : fTemp703) * float(fTemp703 > 1e-20f);
			iRec19[0] = iTemp700;
			float fTemp704 = float(input5[i0]) * fRec18[0] * (float(input4[i0]) * (float(input16[i0]) + -1.0f) + 1.0f) * std::max<float>(0.0f, std::min<float>(fConst11 * fRec7[0], std::max<float>(fConst12 * (fConst10 - fRec7[0]) + 1.0f, 0.8f)) * (1.0f - fSlow412 * fTemp350));
			output0[i0] = FAUSTFLOAT(0.3776f * fTemp704 * (fTemp698 + fTemp366 + fTemp361 * std::sin(3.7450704e-07f * float(iRec8[0] >> 6) + fTemp352)));
			float fTemp705 = fSlow410 * fTemp367 * fTemp693;
			float fTemp706 = 1.0737418e+09f * (fTemp705 - std::rint(fTemp705));
			float fTemp707 = std::floor(fTemp706);
			int iTemp708 = iRec21[1] + int(16777216.0f * (fTemp706 - fTemp707));
			iRec20[0] = ((iTemp2) ? int(1.0737418e+09f * (fTemp705 - std::floor(fTemp705))) & 1073741823 : (iRec20[1] + int(fTemp707) + (iTemp708 >> 24)) & 1073741823);
			iRec21[0] = ((iTemp2) ? 0 : iTemp708 & 16777215);
			output1[i0] = FAUSTFLOAT(0.3776f * fTemp704 * (fTemp361 * std::sin(3.7450704e-07f * float(iRec20[0] >> 6) + fTemp688) + fTemp366 + fTemp698));
			fVec0[1] = fVec0[0];
			iVec1[1] = iVec1[0];
			fVec2[1] = fVec2[0];
			fRec2[1] = fRec2[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			iRec6[1] = iRec6[0];
			fRec7[1] = fRec7[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			iRec16[1] = iRec16[0];
			iRec17[1] = iRec17[0];
			fRec18[1] = fRec18[0];
			iRec19[1] = iRec19[0];
			iRec20[1] = iRec20[0];
			iRec21[1] = iRec21[0];
		}
	}
};
dsp* makeFfi_logicfm()    { return new Ffi_logicfm(); }

/* link with : "" */
class Ffi_kickSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFfi_kickSIG0() {
		return 0;
	}
	int getNumOutputsFfi_kickSIG0() {
		return 1;
	}
	void instanceInitFfi_kickSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFfi_kickSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Ffi_kickSIG0* newFfi_kickSIG0() { return (Ffi_kickSIG0*)new Ffi_kickSIG0(); }
static void deleteFfi_kickSIG0(Ffi_kickSIG0* dsp) { delete dsp; }
static float ftbl0Ffi_kickSIG0[65536];
class Ffi_kick : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fButton0;
	float fVec2[2];
	float fRec3[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	int iRec4[2];
	float fConst3;
	FAUSTFLOAT fHslider1;
	float fConst4;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
 public:
	Ffi_kick() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Ffi_kickSIG0* sig0 = newFfi_kickSIG0();
		sig0->instanceInitFfi_kickSIG0(sample_rate);
		sig0->fillFfi_kickSIG0(65536, ftbl0Ffi_kickSIG0);
		deleteFfi_kickSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = std::max<float>(1.0f, 0.005f * fConst0);
		fConst2 = 1.0f / fConst1;
		fConst3 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst4 = 0.5f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.15f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.005f);
		fHslider3 = FAUSTFLOAT(0.35f);
		fHslider4 = FAUSTFLOAT(2.0f);
		fHslider5 = FAUSTFLOAT(0.8f);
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
			iRec4[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec1[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec2[l7] = 0;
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
	virtual Ffi_kick* clone() {
		return new Ffi_kick();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Click", &fHslider0, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.005f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.000995f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider2, FAUSTFLOAT(0.005f), FAUSTFLOAT(0.001f), FAUSTFLOAT(0.1f), FAUSTFLOAT(9.9e-05f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider3, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.05f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00195f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->addHorizontalSlider("Drive", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fSlow0 > 0.0f);
		float fSlow2 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		int iSlow3 = fSlow0 == 0.0f;
		float fSlow4 = fConst4 * float(fHslider1);
		float fSlow5 = std::max<float>(1.0f, fConst0 * float(fHslider2));
		float fSlow6 = 1.0f / fSlow5;
		float fSlow7 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider3));
		float fSlow8 = float(fHslider4);
		float fSlow9 = float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			fVec2[0] = fSlow0;
			fRec3[0] = fSlow1 + fRec3[1] * float(fVec2[1] >= fSlow0);
			iRec4[0] = iSlow3 * (iRec4[1] + 1);
			float fTemp1 = 1.0f - fConst3 * float(iRec4[0]);
			float fTemp2 = fSlow4 * (4.0f * std::max<float>(0.0f, fTemp1 * std::min<float>(fConst2 * fRec3[0], std::max<float>(fSlow2 * (fConst1 - fRec3[0]) + 1.0f, 0.0f))) + 1.0f);
			float fTemp3 = 1.0737418e+09f * (fTemp2 - std::rint(fTemp2));
			float fTemp4 = std::floor(fTemp3);
			int iTemp5 = iRec2[1] + int(16777216.0f * (fTemp3 - fTemp4));
			iRec1[0] = ((iTemp0) ? 0 : (iRec1[1] + int(fTemp4) + (iTemp5 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp5 & 16777215);
			output0[i0] = FAUSTFLOAT(fSlow9 * tanhf(fSlow8 * std::max<float>(0.0f, std::min<float>(fSlow6 * fRec3[0], std::max<float>(fSlow7 * (fSlow5 - fRec3[0]) + 1.0f, 0.0f)) * fTemp1) * ftbl0Ffi_kickSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))]));
			iVec1[1] = iVec1[0];
			fVec2[1] = fVec2[0];
			fRec3[1] = fRec3[0];
			iRec4[1] = iRec4[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
		}
	}
};
dsp* makeFfi_kick()    { return new Ffi_kick(); }

/* link with : "" */
class Ffi_clap : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fRec3[2];
	float fConst2;
	float fConst3;
	FAUSTFLOAT fHslider1;
	int iRec4[2];
	float fConst4;
	float fConst5;
	float fConst6;
	float fConst7;
	float fConst8;
	float fConst9;
	float fConst10;
	int iRec5[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider2;
 public:
	Ffi_clap() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 3.1415927f / fConst0;
		fConst2 = std::max<float>(1.0f, 0.006f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst5 = std::max<float>(1.0f, 0.016f * fConst0);
		fConst6 = 1.0f / fConst5;
		fConst7 = std::max<float>(1.0f, 0.026f * fConst0);
		fConst8 = 1.0f / fConst7;
		fConst9 = std::max<float>(1.0f, 0.036f * fConst0);
		fConst10 = 1.0f / fConst9;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(0.2f);
		fHslider2 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec3[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec4[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec5[l3] = 0;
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
	virtual Ffi_clap* clone() {
		return new Ffi_clap();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider1, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00095f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::max<float>(4e+02f, std::min<float>(3.5e+03f, 4.0f * float(fHslider0))), 1.5676547f)));
		float fSlow1 = -0.82372326f - fSlow0;
		float fSlow2 = float(fButton0);
		float fSlow3 = float(fSlow2 > 0.0f);
		float fSlow4 = float(fHslider1);
		float fSlow5 = 1.0f / std::max<float>(1.0f, fConst0 * (fSlow4 + 0.02f));
		int iSlow6 = fSlow2 == 0.0f;
		float fSlow7 = 1.0f / std::max<float>(1.0f, fConst0 * (fSlow4 + 0.04f));
		float fSlow8 = 1.0f / std::max<float>(1.0f, fConst0 * (fSlow4 + 0.05f));
		float fSlow9 = 1.0f / std::max<float>(1.0f, fConst0 * (fSlow4 + 0.06f));
		float fSlow10 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * (fSlow0 + 0.82372326f) + 1.0f));
		float fSlow11 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow2;
			fRec3[0] = fSlow3 + fRec3[1] * float(fVec0[1] >= fSlow2);
			iRec4[0] = iSlow6 * (iRec4[1] + 1);
			float fTemp0 = 1.0f - fConst4 * float(iRec4[0]);
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp1 = fRec0[1] + fSlow10 * (4.656613e-10f * float(iRec5[0]) * (std::max<float>(0.0f, std::min<float>(fConst10 * fRec3[0], std::max<float>(fSlow9 * (fConst9 - fRec3[0]) + 1.0f, 0.0f)) * fTemp0) + std::max<float>(0.0f, fTemp0 * std::min<float>(fConst8 * fRec3[0], std::max<float>(fSlow8 * (fConst7 - fRec3[0]) + 1.0f, 0.0f))) + std::max<float>(0.0f, fTemp0 * std::min<float>(fConst6 * fRec3[0], std::max<float>(fSlow7 * (fConst5 - fRec3[0]) + 1.0f, 0.0f))) + std::max<float>(0.0f, fTemp0 * std::min<float>(fConst3 * fRec3[0], std::max<float>(fSlow5 * (fConst2 - fRec3[0]) + 1.0f, 0.0f)))) + fSlow1 * fRec0[1] - fRec1[1]);
			fRec0[0] = 2.0f * fTemp1 - fRec0[1];
			float fTemp2 = fRec1[1] + fSlow0 * fTemp1;
			fRec1[0] = 2.0f * fTemp2 - fRec1[1];
			float fRec2 = fTemp2;
			output0[i0] = FAUSTFLOAT(fSlow11 * tanhf(fRec2));
			fVec0[1] = fVec0[0];
			fRec3[1] = fRec3[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFfi_clap()    { return new Ffi_clap(); }

class Ffi_hat : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec1[2];
	float fConst2;
	float fConst3;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst4;
	int iRec5[2];
	FAUSTFLOAT fHslider2;
	float fConst5;
	float fRec6[2];
	float fConst6;
	float fRec7[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider3;
 public:
	Ffi_hat() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.005f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 3.1415927f / fConst0;
		fConst5 = 2.0f / fConst0;
		fConst6 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.12f);
		fHslider1 = FAUSTFLOAT(8e+03f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec5[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec3[l7] = 0.0f;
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
	virtual Ffi_hat* clone() {
		return new Ffi_hat();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(8e+03f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(12.0f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider0, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00148f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * float(fHslider1), 1.5676547f)));
		float fSlow5 = -0.82372326f - fSlow4;
		float fSlow6 = std::max<float>(2e+02f, std::min<float>(8e+02f, float(fHslider2)));
		float fSlow7 = fConst5 * fSlow6;
		float fSlow8 = fConst6 * fSlow6;
		float fSlow9 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 * (fSlow4 + 0.82372326f) + 1.0f));
		float fSlow10 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			fRec6[0] = fSlow7 + (fRec6[1] - float(int(fSlow7 + fRec6[1])));
			float fTemp0 = fRec6[0] + 9.313226e-10f * float(iRec5[0]);
			fRec7[0] = fSlow8 + (fRec7[1] - float(int(fSlow8 + fRec7[1])));
			float fTemp1 = fRec7[0] + 2.0f * std::sin(6.2831855f * (fTemp0 - std::floor(fTemp0)));
			float fTemp2 = fRec2[1] + fSlow9 * (std::sin(6.2831855f * (fTemp1 - std::floor(fTemp1))) + fSlow5 * fRec2[1] - fRec3[1]);
			fRec2[0] = 2.0f * fTemp2 - fRec2[1];
			float fTemp3 = fRec3[1] + fSlow4 * fTemp2;
			fRec3[0] = 2.0f * fTemp3 - fRec3[1];
			float fRec4 = fTemp3;
			output0[i0] = FAUSTFLOAT(fSlow10 * fRec4 * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fSlow3 * (fConst2 - fRec1[0]) + 1.0f, 0.0f)) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFfi_hat()    { return new Ffi_hat(); }

class Ffi_popdrum : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fVec1[2];
	int iRec3[2];
	float fConst2;
	int iRec4[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider2;
 public:
	Ffi_popdrum() {}
	virtual int getNumInputs() {
		return 0;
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
		fConst2 = 1.0f / std::max<float>(1.0f, 0.001f * fConst0);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(4e+01f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec3[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec4[l3] = 0;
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
	virtual Ffi_popdrum* clone() {
		return new Ffi_popdrum();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(4e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.195f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = 1.0f / float(fHslider1);
		float fSlow2 = std::max<float>(std::fabs(fSlow1), 1.0f);
		float fSlow3 = fSlow2 * fSlow0;
		float fSlow4 = 1.0f / fSlow2;
		float fSlow5 = float(fButton0);
		float fSlow6 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * (fSlow1 + fSlow0) + 1.0f));
		float fSlow7 = 2.0f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow5;
			float fTemp0 = fSlow5 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			fVec1[0] = fTemp1;
			iRec3[0] = (iRec3[1] + (iRec3[1] > 0)) * (fTemp1 <= fVec1[1]) + (fTemp1 > fVec1[1]);
			float fTemp2 = fConst2 * float(iRec3[0]);
			iRec4[0] = 1103515245 * iRec4[1] + 12345;
			float fTemp3 = fRec0[1] + fSlow6 * (4.656613e-10f * float(iRec4[0]) * std::max<float>(0.0f, std::min<float>(fTemp2, 2.0f - fTemp2)) - fSlow4 * (fSlow1 * fRec0[1] + fSlow4 * (fSlow3 * fRec0[1] + fRec1[1])));
			fRec0[0] = 2.0f * fTemp3 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow3 * fTemp3) - fRec1[1];
			float fRec2 = fSlow4 * fTemp3;
			output0[i0] = FAUSTFLOAT(fSlow7 * fRec2);
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFfi_popdrum()    { return new Ffi_popdrum(); }

static float Ffi_dub_faustpower2_f(float value) {
	return value * value;
}
class Ffi_dub : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst2;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fConst3;
	float fRec6[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider3;
 public:
	Ffi_dub() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 3.1415927f / fConst0;
		fConst2 = 1.0f / fConst0;
		fConst3 = std::exp(-(1e+02f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(9e+02f);
		fHslider1 = FAUSTFLOAT(4.0f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec3[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec4[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec6[l3] = 0.0f;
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
	virtual Ffi_dub* clone() {
		return new Ffi_dub();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider0, FAUSTFLOAT(9e+02f), FAUSTFLOAT(8e+01f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(7.92f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider1, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.0143f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = 1.0f / float(fHslider1);
		float fSlow2 = std::max<float>(std::fabs(fSlow1), 1.0f);
		float fSlow3 = fSlow2 * fSlow0;
		float fSlow4 = 1.0f / fSlow2;
		float fSlow5 = std::fabs(float(fHslider2));
		float fSlow6 = fConst2 * fSlow5;
		float fSlow7 = 1.0737418e+09f * (fSlow6 - std::floor(fSlow6));
		float fSlow8 = std::floor(fSlow7);
		int iSlow9 = int(16777216.0f * (fSlow7 - fSlow8));
		int iSlow10 = int(fSlow8);
		float fSlow11 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow5));
		float fSlow12 = float(fButton0);
		float fSlow13 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * (fSlow1 + fSlow0) + 1.0f));
		float fSlow14 = 1.0f / Ffi_dub_faustpower2_f(fSlow2);
		float fSlow15 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			int iTemp0 = iSlow9 + iRec4[1];
			int iTemp1 = iSlow10 + iRec3[1] + (iTemp0 >> 24);
			iRec3[0] = iTemp1 & 1073741823;
			iRec4[0] = iTemp0 & 16777215;
			int iRec5 = iTemp1;
			float fTemp2 = float(iRec5 & 1073741823);
			fVec0[0] = fSlow12;
			fRec6[0] = fConst3 * (fRec6[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fSlow12));
			float fTemp3 = fRec0[1] + fSlow13 * (0.5f * (fSlow12 + fRec6[0]) * (2.0f * ((iRec5 > 1073741823) ? fSlow11 * fTemp2 + 1.0f : 9.313226e-10f * fTemp2) + -1.0f - fSlow6) - fSlow4 * (fSlow1 * fRec0[1] + fSlow4 * (fSlow3 * fRec0[1] + fRec1[1])));
			fRec0[0] = 2.0f * fTemp3 - fRec0[1];
			float fTemp4 = fRec1[1] + fSlow3 * fTemp3;
			fRec1[0] = 2.0f * fTemp4 - fRec1[1];
			float fRec2 = fSlow14 * fTemp4;
			output0[i0] = FAUSTFLOAT(fSlow15 * fRec2);
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec0[1] = fVec0[0];
			fRec6[1] = fRec6[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFfi_dub()    { return new Ffi_dub(); }

class Ffi_sawbrass : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec3[2];
	FAUSTFLOAT fHslider0;
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	int iRec6[2];
	int iRec7[2];
	float fRec4[2];
	float fRec0[2];
	float fRec1[2];
 public:
	Ffi_sawbrass() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = std::exp(-(1e+02f / fConst0));
		fConst2 = 3.1415927f / fConst0;
		fConst3 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.8f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec3[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec6[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec7[l3] = 0;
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
	virtual Ffi_sawbrass* clone() {
		return new Ffi_sawbrass();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		float fSlow2 = 5e+03f * fSlow1;
		float fSlow3 = std::fabs(float(fHslider1));
		float fSlow4 = fConst3 * fSlow3;
		float fSlow5 = 1.0737418e+09f * (fSlow4 - std::floor(fSlow4));
		float fSlow6 = std::floor(fSlow5);
		int iSlow7 = int(16777216.0f * (fSlow5 - fSlow6));
		int iSlow8 = int(fSlow6);
		float fSlow9 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow3));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			fRec3[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0) + fRec3[1]);
			float fTemp0 = fSlow0 + fRec3[0];
			float fTemp1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (fSlow2 * fTemp0 + 5e+01f), 1.5676547f)));
			float fTemp2 = fTemp1 + 1.0f;
			int iTemp3 = iSlow7 + iRec7[1];
			int iTemp4 = iSlow8 + iRec6[1] + (iTemp3 >> 24);
			iRec6[0] = iTemp4 & 1073741823;
			iRec7[0] = iTemp3 & 16777215;
			int iRec8 = iTemp4;
			float fTemp5 = float(iRec8 & 1073741823);
			float fTemp6 = fTemp1 * (fSlow1 * fTemp0 * (2.0f * ((iRec8 > 1073741823) ? fSlow9 * fTemp5 + 1.0f : 9.313226e-10f * fTemp5) + -1.0f - fSlow4) - fRec4[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp1 + 1.0f));
			fRec4[0] = fRec4[1] + 2.0f * fTemp6;
			float fRec5 = fRec4[1] + fTemp6;
			float fTemp7 = fTemp1 * (fRec5 - (fTemp2 * fRec0[1] + fRec1[1])) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp1 * fTemp2 + 1.0f));
			fRec0[0] = fRec0[1] + 2.0f * fTemp7;
			float fTemp8 = fRec0[1] + fTemp7;
			float fTemp9 = fTemp1 * fTemp8;
			fRec1[0] = fRec1[1] + 2.0f * fTemp9;
			float fRec2 = fRec1[1] + fTemp9;
			output0[i0] = FAUSTFLOAT(0.8f * fRec2);
			fVec0[1] = fVec0[0];
			fRec3[1] = fRec3[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFfi_sawbrass()    { return new Ffi_sawbrass(); }

class Ffi_comb : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fVec1[2];
	int iRec1[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec2[2];
	int IOTA0;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fRec0[16384];
	FAUSTFLOAT fHslider2;
 public:
	Ffi_comb() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.001f * fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(4.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec1[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec2[l3] = 0;
		}
		IOTA0 = 0;
		for (int l4 = 0; l4 < 16384; l4 = l4 + 1) {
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
	virtual Ffi_comb* clone() {
		return new Ffi_comb();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0117f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = std::max<float>(0.0f, fConst0 / float(fHslider0) + -1.0f);
		int iSlow2 = int(std::min<float>(16385.0f, fSlow1));
		int iSlow3 = std::min<int>(16385, std::max<int>(0, iSlow2 + 1)) + 1;
		float fSlow4 = std::floor(fSlow1);
		float fSlow5 = fSlow1 - fSlow4;
		int iSlow6 = std::min<int>(16385, std::max<int>(0, iSlow2)) + 1;
		float fSlow7 = fSlow4 + (1.0f - fSlow1);
		float fSlow8 = std::exp(-(0.022675738f / float(fHslider1)));
		float fSlow9 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			fVec1[0] = fTemp1;
			iRec1[0] = (iRec1[1] + (iRec1[1] > 0)) * (fTemp1 <= fVec1[1]) + (fTemp1 > fVec1[1]);
			float fTemp2 = fConst1 * float(iRec1[0]);
			iRec2[0] = 1103515245 * iRec2[1] + 12345;
			fRec0[IOTA0 & 16383] = fSlow8 * (fSlow7 * fRec0[(IOTA0 - iSlow6) & 16383] + fSlow5 * fRec0[(IOTA0 - iSlow3) & 16383]) + 4.656613e-10f * float(iRec2[0]) * std::max<float>(0.0f, std::min<float>(fTemp2, 2.0f - fTemp2));
			output0[i0] = FAUSTFLOAT(fSlow9 * fRec0[(IOTA0 - 1) & 16383]);
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFfi_comb()    { return new Ffi_comb(); }

class Ffi_adddrumSIG0 {
  private:
	int iVec3[2];
	int iRec1[2];
  public:
	int getNumInputsFfi_adddrumSIG0() {
		return 0;
	}
	int getNumOutputsFfi_adddrumSIG0() {
		return 1;
	}
	void instanceInitFfi_adddrumSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec3[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec1[l5] = 0;
		}
	}
	void fillFfi_adddrumSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec3[0] = 1;
			iRec1[0] = (iVec3[1] + iRec1[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec1[0]));
			iVec3[1] = iVec3[0];
			iRec1[1] = iRec1[0];
		}
	}
};
static Ffi_adddrumSIG0* newFfi_adddrumSIG0() { return (Ffi_adddrumSIG0*)new Ffi_adddrumSIG0(); }
static void deleteFfi_adddrumSIG0(Ffi_adddrumSIG0* dsp) { delete dsp; }
static float ftbl0Ffi_adddrumSIG0[65536];
class Ffi_adddrum : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iVec1[2];
	float fVec2[2];
	int iRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst3;
	int iRec2[2];
	int iRec3[2];
	float fConst4;
	int iRec4[2];
	int iRec5[2];
	float fConst5;
	int iRec6[2];
	int iRec7[2];
	float fConst6;
	int iRec8[2];
	int iRec9[2];
	float fConst7;
	int iRec10[2];
	int iRec11[2];
	float fConst8;
	int iRec12[2];
	int iRec13[2];
	FAUSTFLOAT fHslider3;
 public:
	Ffi_adddrum() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Ffi_adddrumSIG0* sig0 = newFfi_adddrumSIG0();
		sig0->instanceInitFfi_adddrumSIG0(sample_rate);
		sig0->fillFfi_adddrumSIG0(65536, ftbl0Ffi_adddrumSIG0);
		deleteFfi_adddrumSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = std::max<float>(1.0f, 0.001f * fConst0);
		fConst2 = 1.0f / fConst1;
		fConst3 = 4.3f / fConst0;
		fConst4 = 3.6f / fConst0;
		fConst5 = 2.92f / fConst0;
		fConst6 = 2.24f / fConst0;
		fConst7 = 1.52f / fConst0;
		fConst8 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(1.2f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec0[l3] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec2[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec3[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec4[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec5[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec6[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec7[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec8[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec9[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec10[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec11[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec12[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec13[l17] = 0;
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
	virtual Ffi_adddrum* clone() {
		return new Ffi_adddrum();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("High decay", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0009f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider1, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.1f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0059f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		float fSlow2 = float(fHslider1);
		float fSlow3 = 1.0f / std::max<float>(1.0f, fConst0 * fSlow2 * (1.0f - 0.8333333f * fSlow1));
		float fSlow4 = float(fHslider2);
		float fSlow5 = fConst3 * fSlow4;
		float fSlow6 = 1.0737418e+09f * (fSlow5 - std::rint(fSlow5));
		float fSlow7 = std::floor(fSlow6);
		int iSlow8 = int(16777216.0f * (fSlow6 - fSlow7));
		int iSlow9 = int(fSlow7);
		float fSlow10 = 1.0f / std::max<float>(1.0f, fConst0 * fSlow2 * (1.0f - 0.6666667f * fSlow1));
		float fSlow11 = fConst4 * fSlow4;
		float fSlow12 = 1.0737418e+09f * (fSlow11 - std::rint(fSlow11));
		float fSlow13 = std::floor(fSlow12);
		int iSlow14 = int(16777216.0f * (fSlow12 - fSlow13));
		int iSlow15 = int(fSlow13);
		float fSlow16 = 1.0f / std::max<float>(1.0f, fConst0 * fSlow2 * (1.0f - 0.5f * fSlow1));
		float fSlow17 = fConst5 * fSlow4;
		float fSlow18 = 1.0737418e+09f * (fSlow17 - std::rint(fSlow17));
		float fSlow19 = std::floor(fSlow18);
		int iSlow20 = int(16777216.0f * (fSlow18 - fSlow19));
		int iSlow21 = int(fSlow19);
		float fSlow22 = 1.0f / std::max<float>(1.0f, fConst0 * fSlow2 * (1.0f - 0.33333334f * fSlow1));
		float fSlow23 = fConst6 * fSlow4;
		float fSlow24 = 1.0737418e+09f * (fSlow23 - std::rint(fSlow23));
		float fSlow25 = std::floor(fSlow24);
		int iSlow26 = int(16777216.0f * (fSlow24 - fSlow25));
		int iSlow27 = int(fSlow25);
		float fSlow28 = 1.0f / std::max<float>(1.0f, fConst0 * fSlow2 * (1.0f - 0.16666667f * fSlow1));
		float fSlow29 = fConst7 * fSlow4;
		float fSlow30 = 1.0737418e+09f * (fSlow29 - std::rint(fSlow29));
		float fSlow31 = std::floor(fSlow30);
		int iSlow32 = int(16777216.0f * (fSlow30 - fSlow31));
		int iSlow33 = int(fSlow31);
		float fSlow34 = 1.0f / std::max<float>(1.0f, fConst0 * fSlow2);
		float fSlow35 = fConst8 * fSlow4;
		float fSlow36 = 1.0737418e+09f * (fSlow35 - std::rint(fSlow35));
		float fSlow37 = std::floor(fSlow36);
		int iSlow38 = int(16777216.0f * (fSlow36 - fSlow37));
		int iSlow39 = int(fSlow37);
		float fSlow40 = 0.4f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iVec1[0] = 1;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			fVec2[0] = fTemp1;
			iRec0[0] = (iRec0[1] + (iRec0[1] > 0)) * (fTemp1 <= fVec2[1]) + (fTemp1 > fVec2[1]);
			float fTemp2 = float(iRec0[0]);
			float fTemp3 = fConst2 * fTemp2;
			float fTemp4 = fConst1 - fTemp2;
			int iTemp5 = 1 - iVec1[1];
			int iTemp6 = iSlow8 + iRec3[1];
			iRec2[0] = ((iTemp5) ? 0 : (iSlow9 + iRec2[1] + (iTemp6 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp5) ? 0 : iTemp6 & 16777215);
			int iTemp7 = iSlow14 + iRec5[1];
			iRec4[0] = ((iTemp5) ? 0 : (iSlow15 + iRec4[1] + (iTemp7 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp5) ? 0 : iTemp7 & 16777215);
			int iTemp8 = iSlow20 + iRec7[1];
			iRec6[0] = ((iTemp5) ? 0 : (iSlow21 + iRec6[1] + (iTemp8 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp5) ? 0 : iTemp8 & 16777215);
			int iTemp9 = iSlow26 + iRec9[1];
			iRec8[0] = ((iTemp5) ? 0 : (iSlow27 + iRec8[1] + (iTemp9 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp5) ? 0 : iTemp9 & 16777215);
			int iTemp10 = iSlow32 + iRec11[1];
			iRec10[0] = ((iTemp5) ? 0 : (iSlow33 + iRec10[1] + (iTemp10 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp5) ? 0 : iTemp10 & 16777215);
			int iTemp11 = iSlow38 + iRec13[1];
			iRec12[0] = ((iTemp5) ? 0 : (iSlow39 + iRec12[1] + (iTemp11 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp5) ? 0 : iTemp11 & 16777215);
			output0[i0] = FAUSTFLOAT(fSlow40 * (ftbl0Ffi_adddrumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec12[0] >> 6)), 65535))] * std::max<float>(0.0f, std::min<float>(fTemp3, fSlow34 * fTemp4 + 1.0f)) + 0.7f * ftbl0Ffi_adddrumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec10[0] >> 6)), 65535))] * std::max<float>(0.0f, std::min<float>(fTemp3, fSlow28 * fTemp4 + 1.0f)) + 0.6f * ftbl0Ffi_adddrumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec8[0] >> 6)), 65535))] * std::max<float>(0.0f, std::min<float>(fTemp3, fSlow22 * fTemp4 + 1.0f)) + 0.4f * ftbl0Ffi_adddrumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))] * std::max<float>(0.0f, std::min<float>(fTemp3, fSlow16 * fTemp4 + 1.0f)) + 0.3f * ftbl0Ffi_adddrumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec4[0] >> 6)), 65535))] * std::max<float>(0.0f, std::min<float>(fTemp3, fSlow10 * fTemp4 + 1.0f)) + 0.2f * ftbl0Ffi_adddrumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec2[0] >> 6)), 65535))] * std::max<float>(0.0f, std::min<float>(fTemp3, fSlow3 * fTemp4 + 1.0f))));
			fVec0[1] = fVec0[0];
			iVec1[1] = iVec1[0];
			fVec2[1] = fVec2[0];
			iRec0[1] = iRec0[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
		}
	}
};
dsp* makeFfi_adddrum()    { return new Ffi_adddrum(); }

class Ffi_churchSIG0 {
  private:
	int iVec2[2];
	int iRec2[2];
  public:
	int getNumInputsFfi_churchSIG0() {
		return 0;
	}
	int getNumOutputsFfi_churchSIG0() {
		return 1;
	}
	void instanceInitFfi_churchSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
		}
	}
	void fillFfi_churchSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec2[0] = (iVec2[1] + iRec2[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec2[0]));
			iVec2[1] = iVec2[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Ffi_churchSIG0* newFfi_churchSIG0() { return (Ffi_churchSIG0*)new Ffi_churchSIG0(); }
static void deleteFfi_churchSIG0(Ffi_churchSIG0* dsp) { delete dsp; }
static float ftbl0Ffi_churchSIG0[65536];
class Ffi_church : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec1[2];
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider2;
	float fConst3;
	int iRec5[2];
	int iRec6[2];
	FAUSTFLOAT fHslider3;
	float fConst4;
	int iRec7[2];
	int iRec8[2];
	FAUSTFLOAT fHslider4;
	float fConst5;
	int iRec9[2];
	int iRec10[2];
	FAUSTFLOAT fHslider5;
	float fConst6;
	int iRec11[2];
	int iRec12[2];
	FAUSTFLOAT fHslider6;
	float fConst7;
	int iRec13[2];
	int iRec14[2];
	float fConst8;
	int iRec15[2];
	int iRec16[2];
	FAUSTFLOAT fHslider7;
	FAUSTFLOAT fHslider8;
 public:
	Ffi_church() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Ffi_churchSIG0* sig0 = newFfi_churchSIG0();
		sig0->instanceInitFfi_churchSIG0(sample_rate);
		sig0->fillFfi_churchSIG0(65536, ftbl0Ffi_churchSIG0);
		deleteFfi_churchSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.03f * fConst0);
		fConst2 = 4.0f / fConst0;
		fConst3 = 3.0f / fConst0;
		fConst4 = 2.5f / fConst0;
		fConst5 = 2.0f / fConst0;
		fConst6 = 1.5f / fConst0;
		fConst7 = 1.0f / fConst0;
		fConst8 = 0.5f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.3f);
		fHslider3 = FAUSTFLOAT(0.2f);
		fHslider4 = FAUSTFLOAT(0.1f);
		fHslider5 = FAUSTFLOAT(0.6f);
		fHslider6 = FAUSTFLOAT(0.3f);
		fHslider7 = FAUSTFLOAT(0.5f);
		fHslider8 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec0[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec1[l3] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec3[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec4[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec5[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec6[l9] = 0;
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
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec11[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec12[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec13[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec14[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec15[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec16[l19] = 0;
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
	virtual Ffi_church* clone() {
		return new Ffi_church();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.02f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00198f));
		ui_interface->declare(&fHslider7, "2", "");
		ui_interface->addHorizontalSlider("Sub", &fHslider7, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider6, "3", "");
		ui_interface->addHorizontalSlider("Fifth", &fHslider6, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "4", "");
		ui_interface->addHorizontalSlider("Octave", &fHslider5, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Third", &fHslider4, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "6", "");
		ui_interface->addHorizontalSlider("High fifth", &fHslider3, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "7", "");
		ui_interface->addHorizontalSlider("Top", &fHslider2, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider8, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow3 = float(fSlow0 > 0.0f);
		float fSlow4 = float(fHslider1);
		float fSlow5 = fConst2 * fSlow4;
		float fSlow6 = 1.0737418e+09f * (fSlow5 - std::rint(fSlow5));
		float fSlow7 = std::floor(fSlow6);
		int iSlow8 = int(16777216.0f * (fSlow6 - fSlow7));
		int iSlow9 = int(fSlow7);
		float fSlow10 = float(fHslider2);
		float fSlow11 = fConst3 * fSlow4;
		float fSlow12 = 1.0737418e+09f * (fSlow11 - std::rint(fSlow11));
		float fSlow13 = std::floor(fSlow12);
		int iSlow14 = int(16777216.0f * (fSlow12 - fSlow13));
		int iSlow15 = int(fSlow13);
		float fSlow16 = float(fHslider3);
		float fSlow17 = fConst4 * fSlow4;
		float fSlow18 = 1.0737418e+09f * (fSlow17 - std::rint(fSlow17));
		float fSlow19 = std::floor(fSlow18);
		int iSlow20 = int(16777216.0f * (fSlow18 - fSlow19));
		int iSlow21 = int(fSlow19);
		float fSlow22 = float(fHslider4);
		float fSlow23 = fConst5 * fSlow4;
		float fSlow24 = 1.0737418e+09f * (fSlow23 - std::rint(fSlow23));
		float fSlow25 = std::floor(fSlow24);
		int iSlow26 = int(16777216.0f * (fSlow24 - fSlow25));
		int iSlow27 = int(fSlow25);
		float fSlow28 = float(fHslider5);
		float fSlow29 = fConst6 * fSlow4;
		float fSlow30 = 1.0737418e+09f * (fSlow29 - std::rint(fSlow29));
		float fSlow31 = std::floor(fSlow30);
		int iSlow32 = int(16777216.0f * (fSlow30 - fSlow31));
		int iSlow33 = int(fSlow31);
		float fSlow34 = float(fHslider6);
		float fSlow35 = fConst7 * fSlow4;
		float fSlow36 = 1.0737418e+09f * (fSlow35 - std::rint(fSlow35));
		float fSlow37 = std::floor(fSlow36);
		int iSlow38 = int(16777216.0f * (fSlow36 - fSlow37));
		int iSlow39 = int(fSlow37);
		float fSlow40 = fConst8 * fSlow4;
		float fSlow41 = 1.0737418e+09f * (fSlow40 - std::rint(fSlow40));
		float fSlow42 = std::floor(fSlow41);
		int iSlow43 = int(16777216.0f * (fSlow41 - fSlow42));
		int iSlow44 = int(fSlow42);
		float fSlow45 = float(fHslider7);
		float fSlow46 = 0.25f * float(fHslider8);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow8 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow9 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = iSlow14 + iRec6[1];
			iRec5[0] = ((iTemp0) ? 0 : (iSlow15 + iRec5[1] + (iTemp2 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp0) ? 0 : iTemp2 & 16777215);
			int iTemp3 = iSlow20 + iRec8[1];
			iRec7[0] = ((iTemp0) ? 0 : (iSlow21 + iRec7[1] + (iTemp3 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp0) ? 0 : iTemp3 & 16777215);
			int iTemp4 = iSlow26 + iRec10[1];
			iRec9[0] = ((iTemp0) ? 0 : (iSlow27 + iRec9[1] + (iTemp4 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp0) ? 0 : iTemp4 & 16777215);
			int iTemp5 = iSlow32 + iRec12[1];
			iRec11[0] = ((iTemp0) ? 0 : (iSlow33 + iRec11[1] + (iTemp5 >> 24)) & 1073741823);
			iRec12[0] = ((iTemp0) ? 0 : iTemp5 & 16777215);
			int iTemp6 = iSlow38 + iRec14[1];
			iRec13[0] = ((iTemp0) ? 0 : (iSlow39 + iRec13[1] + (iTemp6 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp0) ? 0 : iTemp6 & 16777215);
			int iTemp7 = iSlow43 + iRec16[1];
			iRec15[0] = ((iTemp0) ? 0 : (iSlow44 + iRec15[1] + (iTemp7 >> 24)) & 1073741823);
			iRec16[0] = ((iTemp0) ? 0 : iTemp7 & 16777215);
			output0[i0] = FAUSTFLOAT(fSlow46 * (fSlow45 * ftbl0Ffi_churchSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec15[0] >> 6)), 65535))] + ftbl0Ffi_churchSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec13[0] >> 6)), 65535))] + fSlow34 * ftbl0Ffi_churchSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec11[0] >> 6)), 65535))] + fSlow28 * ftbl0Ffi_churchSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec9[0] >> 6)), 65535))] + fSlow22 * ftbl0Ffi_churchSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec7[0] >> 6)), 65535))] + fSlow16 * ftbl0Ffi_churchSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec5[0] >> 6)), 65535))] + fSlow10 * ftbl0Ffi_churchSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))]) * std::max<float>(0.0f, std::min<float>(fConst1 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			iRec16[1] = iRec16[0];
		}
	}
};
dsp* makeFfi_church()    { return new Ffi_church(); }

static float Ffi_moogsub_faustpower4_f(float value) {
	return value * value * value * value;
}
static float Ffi_moogsub_faustpower2_f(float value) {
	return value * value;
}
class Ffi_moogsub : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec1[2];
	float fConst2;
	float fConst3;
	float fConst4;
	int iRec7[2];
	float fConst5;
	float fConst6;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst7;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fConst8;
	int iRec8[2];
	int iRec9[2];
	int iRec11[2];
	int iRec12[2];
	int iRec14[2];
	int iRec15[2];
	float fVec2[2];
	float fConst9;
	int IOTA0;
	float fVec3[4096];
	float fConst10;
	FAUSTFLOAT fHslider6;
	float fRec2[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	FAUSTFLOAT fHslider7;
 public:
	Ffi_moogsub() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.12f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.003f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 0.2f / std::max<float>(1.0f, 0.3f * fConst0);
		fConst5 = std::max<float>(1.0f, 0.002f * fConst0);
		fConst6 = 1.0f / fConst5;
		fConst7 = 6.2831855f / fConst0;
		fConst8 = 1.0f / fConst0;
		fConst9 = 0.25f * fConst0;
		fConst10 = 0.5f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(0.25f);
		fHslider2 = FAUSTFLOAT(0.35f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(0.006f);
		fHslider5 = FAUSTFLOAT(2.2e+02f);
		fHslider6 = FAUSTFLOAT(0.5f);
		fHslider7 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec0[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec7[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec8[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec9[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec11[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec12[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec14[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec15[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec2[l11] = 0.0f;
		}
		IOTA0 = 0;
		for (int l12 = 0; l12 < 4096; l12 = l12 + 1) {
			fVec3[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec2[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec3[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec4[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec5[l16] = 0.0f;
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
	virtual Ffi_moogsub* clone() {
		return new Ffi_moogsub();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Detune", &fHslider4, FAUSTFLOAT(0.006f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.03f), FAUSTFLOAT(3e-05f));
		ui_interface->declare(&fHslider6, "2", "");
		ui_interface->addHorizontalSlider("Sub", &fHslider6, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider2, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.00085f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Sweep", &fHslider1, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0006f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.03f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00297f));
		ui_interface->declare(&fHslider3, "6", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.0143f));
		ui_interface->addHorizontalSlider("freq", &fHslider5, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider7, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = float(fHslider1);
		float fSlow5 = float(fHslider2);
		float fSlow6 = 0.1646572f * (float(fHslider3) + -0.70710677f);
		float fSlow7 = float(fHslider5);
		float fSlow8 = std::fabs(fSlow7 * (float(fHslider4) + 1.0f));
		float fSlow9 = fConst8 * fSlow8;
		float fSlow10 = 1.0737418e+09f * (fSlow9 - std::floor(fSlow9));
		float fSlow11 = std::floor(fSlow10);
		int iSlow12 = int(16777216.0f * (fSlow10 - fSlow11));
		int iSlow13 = int(fSlow11);
		float fSlow14 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow8));
		float fSlow15 = std::fabs(fSlow7);
		float fSlow16 = fConst8 * fSlow15;
		float fSlow17 = 1.0737418e+09f * (fSlow16 - std::floor(fSlow16));
		float fSlow18 = std::floor(fSlow17);
		int iSlow19 = int(16777216.0f * (fSlow17 - fSlow18));
		int iSlow20 = int(fSlow18);
		float fSlow21 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow15));
		float fSlow22 = fConst8 * (fSlow15 + fSlow8);
		float fSlow23 = std::max<float>(0.5f * fSlow7, 23.44895f);
		float fSlow24 = std::max<float>(2e+01f, std::fabs(fSlow23));
		float fSlow25 = fConst8 * fSlow24;
		float fSlow26 = 1.0737418e+09f * (fSlow25 - std::rint(fSlow25));
		float fSlow27 = std::floor(fSlow26);
		int iSlow28 = int(16777216.0f * (fSlow26 - fSlow27));
		int iSlow29 = int(fSlow27);
		float fSlow30 = fConst9 / fSlow24;
		float fSlow31 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst10 / fSlow23));
		int iSlow32 = int(fSlow31);
		int iSlow33 = iSlow32 + 1;
		float fSlow34 = std::floor(fSlow31);
		float fSlow35 = fSlow31 - fSlow34;
		float fSlow36 = fSlow34 + (1.0f - fSlow31);
		float fSlow37 = float(fHslider6);
		float fSlow38 = float(fHslider7);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			iRec7[0] = (fSlow0 > fVec1[1]) + (fSlow0 <= fVec1[1]) * (iRec7[1] + (iRec7[1] > 0));
			float fTemp0 = float(iRec7[0]);
			float fTemp1 = std::tan(fConst7 * std::pow(1e+01f, 3.0f * std::min<float>(0.9f, fSlow5 + fSlow4 * std::max<float>(0.0f, std::min<float>(fConst6 * fTemp0, fSlow3 * (fConst5 - fTemp0) + 1.0f))) + 1.0f));
			float fTemp2 = fTemp1 + 1.0f;
			int iTemp3 = iSlow12 + iRec9[1];
			int iTemp4 = iSlow13 + iRec8[1] + (iTemp3 >> 24);
			iRec8[0] = iTemp4 & 1073741823;
			iRec9[0] = iTemp3 & 16777215;
			int iRec10 = iTemp4;
			float fTemp5 = float(iRec10 & 1073741823);
			int iTemp6 = iSlow19 + iRec12[1];
			int iTemp7 = iSlow20 + iRec11[1] + (iTemp6 >> 24);
			iRec11[0] = iTemp7 & 1073741823;
			iRec12[0] = iTemp6 & 16777215;
			int iRec13 = iTemp7;
			float fTemp8 = float(iRec13 & 1073741823);
			int iTemp9 = 1 - iVec0[1];
			int iTemp10 = iSlow28 + iRec15[1];
			iRec14[0] = ((iTemp9) ? 0 : (iSlow29 + iRec14[1] + (iTemp10 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp9) ? 0 : iTemp10 & 16777215);
			float fTemp11 = Ffi_moogsub_faustpower2_f(1.1920929e-07f * float(iRec14[0] >> 6) + -1.0f);
			fVec2[0] = fTemp11;
			float fTemp12 = fSlow30 * float(iVec0[1]) * (fTemp11 - fVec2[1]);
			fVec3[IOTA0 & 4095] = fTemp12;
			float fTemp13 = fTemp1 * ((0.33f * (fSlow37 * (fTemp12 - (fSlow36 * fVec3[(IOTA0 - iSlow32) & 4095] + fSlow35 * fVec3[(IOTA0 - iSlow33) & 4095])) - (fSlow22 + 2.0f * (1.0f - (((iRec13 > 1073741823) ? fSlow21 * fTemp8 + 1.0f : 9.313226e-10f * fTemp8) + ((iRec10 > 1073741823) ? fSlow14 * fTemp5 + 1.0f : 9.313226e-10f * fTemp5))))) - fSlow6 * (1.0f - fTemp1 / fTemp2) * (fRec5[1] + fTemp1 * (fRec4[1] + fTemp1 * (fRec3[1] + fTemp1 * fRec2[1] / fTemp2) / fTemp2) / fTemp2)) / (fSlow6 * (Ffi_moogsub_faustpower4_f(fTemp1) / Ffi_moogsub_faustpower4_f(fTemp2)) + 1.0f) - fRec2[1]) / fTemp2;
			fRec2[0] = fRec2[1] + 2.0f * fTemp13;
			float fTemp14 = fTemp1 * (fRec2[1] + fTemp13 - fRec3[1]) / fTemp2;
			fRec3[0] = fRec3[1] + 2.0f * fTemp14;
			float fTemp15 = fTemp1 * (fRec3[1] + fTemp14 - fRec4[1]) / fTemp2;
			fRec4[0] = fRec4[1] + 2.0f * fTemp15;
			float fTemp16 = fTemp1 * (fRec4[1] + fTemp15 - fRec5[1]) / fTemp2;
			fRec5[0] = fRec5[1] + 2.0f * fTemp16;
			float fRec6 = fRec5[1] + fTemp16;
			output0[i0] = FAUSTFLOAT(fSlow38 * fRec6 * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fConst4 * (fConst2 - fRec1[0]) + 1.0f, 0.8f)) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			fVec2[1] = fVec2[0];
			IOTA0 = IOTA0 + 1;
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFfi_moogsub()    { return new Ffi_moogsub(); }

class Ffi_bubbleSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFfi_bubbleSIG0() {
		return 0;
	}
	int getNumOutputsFfi_bubbleSIG0() {
		return 1;
	}
	void instanceInitFfi_bubbleSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFfi_bubbleSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Ffi_bubbleSIG0* newFfi_bubbleSIG0() { return (Ffi_bubbleSIG0*)new Ffi_bubbleSIG0(); }
static void deleteFfi_bubbleSIG0(Ffi_bubbleSIG0* dsp) { delete dsp; }
static float ftbl0Ffi_bubbleSIG0[65536];
class Ffi_bubble : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fButton0;
	float fVec2[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec3[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider3;
 public:
	Ffi_bubble() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Ffi_bubbleSIG0* sig0 = newFfi_bubbleSIG0();
		sig0->instanceInitFfi_bubbleSIG0(sample_rate);
		sig0->fillFfi_bubbleSIG0(65536, ftbl0Ffi_bubbleSIG0);
		deleteFfi_bubbleSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = 1.0f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.15f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.8f);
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
	virtual Ffi_bubble* clone() {
		return new Ffi_bubble();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Rise", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.004f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider0, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00098f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		int iSlow2 = std::fabs(fSlow1) < 1.1920929e-07f;
		float fSlow3 = ((iSlow2) ? 0.0f : std::exp(-(fConst0 / ((iSlow2) ? 1.0f : fSlow1))));
		float fSlow4 = float(fHslider1);
		float fSlow5 = fConst0 * float(fHslider2);
		float fSlow6 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			fVec2[0] = fSlow0;
			float fTemp1 = fSlow0 - fVec2[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec3[1]) ? 0.0f : fSlow3);
			fRec3[0] = fTemp2 * (1.0f - fTemp3) + fRec3[1] * fTemp3;
			float fTemp4 = fSlow5 * (fSlow4 * (1.0f - fRec3[0]) + 1.0f);
			float fTemp5 = 1.0737418e+09f * (fTemp4 - std::rint(fTemp4));
			float fTemp6 = std::floor(fTemp5);
			int iTemp7 = iRec2[1] + int(16777216.0f * (fTemp5 - fTemp6));
			iRec1[0] = ((iTemp0) ? 0 : (iRec1[1] + int(fTemp6) + (iTemp7 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp7 & 16777215);
			output0[i0] = FAUSTFLOAT(fSlow6 * fRec3[0] * ftbl0Ffi_bubbleSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))]);
			iVec1[1] = iVec1[0];
			fVec2[1] = fVec2[0];
			fRec3[1] = fRec3[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
		}
	}
};
dsp* makeFfi_bubble()    { return new Ffi_bubble(); }

class Ffi_formant_fofSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFfi_formant_fofSIG0() {
		return 0;
	}
	int getNumOutputsFfi_formant_fofSIG0() {
		return 1;
	}
	void instanceInitFfi_formant_fofSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFfi_formant_fofSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Ffi_formant_fofSIG0* newFfi_formant_fofSIG0() { return (Ffi_formant_fofSIG0*)new Ffi_formant_fofSIG0(); }
static void deleteFfi_formant_fofSIG0(Ffi_formant_fofSIG0* dsp) { delete dsp; }
static float ftbl0Ffi_formant_fofSIG0[65536];
class Ffi_formant_fof : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec3[2];
	int iRec4[2];
	float fVec2[2];
	float fVec3[2];
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fHslider1;
	int iRec1[2];
	int iRec2[2];
	float fVec4[2];
	float fConst2;
	float fRec6[2];
	float fConst3;
	float fVec5[2];
	float fRec8[2];
	float fRec7[2];
	float fRec5[2];
	int iRec9[2];
	int iRec10[2];
	float fVec6[2];
	float fRec12[2];
	float fVec7[2];
	float fRec14[2];
	float fRec13[2];
	float fRec11[2];
	int iRec15[2];
	int iRec16[2];
	float fVec8[2];
	float fRec18[2];
	float fVec9[2];
	float fRec20[2];
	float fRec19[2];
	float fRec17[2];
	int iRec21[2];
	int iRec22[2];
	float fVec10[2];
	float fRec24[2];
	float fVec11[2];
	float fRec26[2];
	float fRec25[2];
	float fRec23[2];
	int iRec27[2];
	int iRec28[2];
	float fVec12[2];
	float fRec30[2];
	float fVec13[2];
	float fRec32[2];
	float fRec31[2];
	float fRec29[2];
	FAUSTFLOAT fButton0;
	float fVec14[2];
	int iRec33[2];
	float fConst4;
	float fRec34[2];
	float fConst5;
	float fConst6;
	float fConst7;
	FAUSTFLOAT fHslider2;
 public:
	Ffi_formant_fof() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Ffi_formant_fofSIG0* sig0 = newFfi_formant_fofSIG0();
		sig0->instanceInitFfi_formant_fofSIG0(sample_rate);
		sig0->fillFfi_formant_fofSIG0(65536, ftbl0Ffi_formant_fofSIG0);
		deleteFfi_formant_fofSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = std::exp(-(1e+03f / fConst0));
		fConst3 = 3.1415927f / fConst0;
		fConst4 = 1.0f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst5 = std::max<float>(1.0f, 0.05f * fConst0);
		fConst6 = 1.0f / fConst5;
		fConst7 = 0.1f / std::max<float>(1.0f, 0.1f * fConst0);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fEntry0 = FAUSTFLOAT(4.0f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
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
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec1[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec2[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fVec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec6[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec8[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec7[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec5[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec9[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec10[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fVec6[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec12[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fVec7[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec14[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec13[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec11[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			iRec15[l23] = 0;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			iRec16[l24] = 0;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fVec8[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec18[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fVec9[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec20[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec19[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec17[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			iRec21[l31] = 0;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			iRec22[l32] = 0;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fVec10[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec24[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fVec11[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec26[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec25[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec23[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			iRec27[l39] = 0;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			iRec28[l40] = 0;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fVec12[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec30[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fVec13[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec32[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec31[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec29[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fVec14[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			iRec33[l48] = 0;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec34[l49] = 0.0f;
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
	virtual Ffi_formant_fof* clone() {
		return new Ffi_formant_fof();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Alto':0;'Bass':1;'Countertenor':2;'Soprano':3;'Tenor':4}");
		ui_interface->addNumEntry("Voice", &fEntry0, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Vowel", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.004f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst1 * fSlow0;
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = float(fEntry0);
		int iSlow7 = fSlow6 >= 3.0f;
		int iSlow8 = fSlow6 >= 2.0f;
		int iSlow9 = fSlow6 >= 1.0f;
		float fSlow10 = float(fHslider1);
		int iSlow11 = fSlow10 < 3.0f;
		int iSlow12 = fSlow10 < 4.0f;
		float fSlow13 = fSlow10 + -3.0f;
		float fSlow14 = 5e+01f * fSlow13;
		int iSlow15 = fSlow10 < 2.0f;
		float fSlow16 = fSlow10 + -2.0f;
		int iSlow17 = fSlow10 < 1.0f;
		float fSlow18 = fSlow10 + -1.0f;
		int iSlow19 = fSlow10 < 0.0f;
		float fSlow20 = 3.5e+02f * fSlow10;
		float fSlow21 = 1e+02f * fSlow13;
		float fSlow22 = 5e+01f * fSlow10;
		int iSlow23 = fSlow6 >= 4.0f;
		float fSlow24 = 3e+02f * fSlow13;
		float fSlow25 = fConst1 * ((iSlow7) ? ((iSlow23) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 3.25e+03f : ((iSlow17) ? 3.3e+02f * fSlow10 + 3.25e+03f : 3.58e+03f)) : ((iSlow15) ? 3.58e+03f - 4e+01f * fSlow18 : 3.54e+03f)) : ((iSlow11) ? 3.54e+03f - 5.4e+02f * fSlow16 : 3e+03f)) : ((iSlow12) ? fSlow24 + 3e+03f : 3.3e+03f)) : 4.95e+03f) : ((iSlow8) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 3.35e+03f : ((iSlow17) ? 3.35e+03f - fSlow22 : 3.3e+03f)) : ((iSlow15) ? 2.9e+02f * fSlow18 + 3.3e+03f : 3.59e+03f)) : ((iSlow11) ? 3.59e+03f - 2.9e+02f * fSlow16 : 3.3e+03f)) : ((iSlow12) ? fSlow21 + 3.3e+03f : 3.4e+03f)) : ((iSlow9) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 2.75e+03f : ((iSlow17) ? fSlow20 + 2.75e+03f : 3.1e+03f)) : ((iSlow15) ? 2.4e+02f * fSlow18 + 3.1e+03f : 3.34e+03f)) : ((iSlow11) ? 3.34e+03f - 4.4e+02f * fSlow16 : 2.9e+03f)) : ((iSlow12) ? fSlow14 + 2.9e+03f : 2.95e+03f)) : 4.95e+03f)));
		float fSlow26 = 1.0737418e+09f * (fSlow25 - std::rint(fSlow25));
		float fSlow27 = std::floor(fSlow26);
		int iSlow28 = int(16777216.0f * (fSlow26 - fSlow27));
		int iSlow29 = int(fSlow27);
		float fSlow30 = ((iSlow19) ? 1.4e+02f : ((iSlow17) ? 6e+01f * fSlow10 + 1.4e+02f : 2e+02f));
		float fSlow31 = 1e+01f * fSlow10;
		float fSlow32 = ((iSlow17) ? ((iSlow19) ? 1.3e+02f : ((iSlow17) ? 1.3e+02f - fSlow31 : 1.2e+02f)) : 1.2e+02f);
		float fSlow33 = ((iSlow11) ? ((iSlow15) ? fSlow32 : 1.2e+02f) : 1.2e+02f);
		float fSlow34 = 2e+01f * fSlow10;
		float fSlow35 = ((iSlow17) ? ((iSlow19) ? 1.4e+02f : ((iSlow17) ? 1.4e+02f - fSlow34 : 1.2e+02f)) : 1.2e+02f);
		float fSlow36 = 8e+01f * fSlow18;
		float fSlow37 = ((iSlow7) ? ((iSlow23) ? ((iSlow11) ? ((iSlow15) ? fSlow35 : ((iSlow11) ? 15.0f * fSlow16 + 1.2e+02f : 135.0f)) : ((iSlow12) ? 135.0f - 15.0f * fSlow13 : 1.2e+02f)) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? fSlow30 : ((iSlow15) ? 2e+02f - fSlow36 : 1.2e+02f)) : 1.2e+02f) : ((iSlow12) ? 8e+01f * fSlow13 + 1.2e+02f : 2e+02f))) : ((iSlow8) ? ((iSlow11) ? ((iSlow15) ? fSlow35 : 1.2e+02f) : 1.2e+02f) : ((iSlow9) ? fSlow33 : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? fSlow30 : 2e+02f) : ((iSlow11) ? 2e+02f - 65.0f * fSlow16 : 135.0f)) : ((iSlow12) ? 65.0f * fSlow13 + 135.0f : 2e+02f)))));
		int iSlow38 = ((fSlow6 == 0.0f) ? 1 : ((fSlow6 == 3.0f) ? 1 : 0));
		int iSlow39 = iSlow38 >= 1;
		float fSlow40 = ((iSlow39) ? 174.61f : 82.41f);
		float fSlow41 = ((iSlow39) ? 1046.5f : 523.25f);
		float fSlow42 = fSlow10 + float(5 * iSlow38);
		int iSlow43 = fSlow42 >= 5.0f;
		int iSlow44 = fSlow42 >= 3.0f;
		int iSlow45 = fSlow42 >= 2.0f;
		int iSlow46 = fSlow42 >= 1.0f;
		int iSlow47 = fSlow42 >= 4.0f;
		int iSlow48 = fSlow42 >= 8.0f;
		int iSlow49 = fSlow42 >= 7.0f;
		int iSlow50 = fSlow42 >= 6.0f;
		float fSlow51 = ((iSlow43) ? ((iSlow48) ? 2.0f : ((iSlow49) ? 3.0f : ((iSlow50) ? 3.0f : 2.0f))) : ((iSlow44) ? ((iSlow47) ? 1.5f : 1.0f) : ((iSlow45) ? 1.25f : ((iSlow46) ? 1.25f : 1.0f))));
		float fSlow52 = fSlow51 + (((iSlow43) ? ((iSlow48) ? 12.0f : ((iSlow49) ? 12.0f : ((iSlow50) ? 12.0f : 15.0f))) : ((iSlow44) ? ((iSlow47) ? 4.0f : 1e+01f) : ((iSlow45) ? 2.5f : ((iSlow46) ? 2.5f : 1e+01f)))) - fSlow51) * ((fSlow0 <= fSlow40) ? 0.0f : ((fSlow0 >= fSlow41) ? 1.0f : (fSlow0 - fSlow40) / (fSlow41 - fSlow40)));
		float fSlow53 = fSlow52 * fSlow37;
		int iSlow54 = iSlow38 == 0;
		float fSlow55 = ((iSlow15) ? 0.1f - 0.084151f * fSlow18 : 0.015849f);
		float fSlow56 = ((iSlow7) ? ((iSlow23) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 0.079433f : ((iSlow17) ? 0.020567f * fSlow10 + 0.079433f : 0.1f)) : ((iSlow15) ? 0.1f - 0.068377f * fSlow18 : 0.031623f)) : ((iSlow11) ? 0.018496f * fSlow16 + 0.031623f : 0.050119f)) : 0.050119f) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 0.003162f : ((iSlow17) ? 0.003162f - 0.001577f * fSlow10 : 0.001585f)) : ((iSlow15) ? 0.004725f * fSlow18 + 0.001585f : 0.00631f)) : ((iSlow11) ? 0.00631f - 0.003148f * fSlow16 : 0.003162f)) : ((iSlow12) ? 0.003162f - 0.002162f * fSlow13 : 0.001f))) : ((iSlow8) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 0.012589f : ((iSlow17) ? 0.087411f * fSlow10 + 0.012589f : 0.1f)) : fSlow55) : ((iSlow11) ? 0.004104f * fSlow16 + 0.015849f : 0.019953f)) : 0.019953f) : ((iSlow9) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 0.1f : ((iSlow17) ? 0.025893f * fSlow10 + 0.1f : 0.125893f)) : ((iSlow15) ? 0.125893f - 0.086082f * fSlow18 : 0.039811f)) : ((iSlow11) ? 0.039811f - 0.029811f * fSlow16 : 0.01f)) : ((iSlow12) ? 0.005849f * fSlow13 + 0.01f : 0.015849f)) : ((iSlow11) ? ((iSlow15) ? 0.001f : ((iSlow11) ? 0.000778f * fSlow16 + 0.001f : 0.001778f)) : ((iSlow12) ? 0.001778f - 0.001147f * fSlow13 : 0.000631f)))));
		float fSlow57 = 0.00084f * (1e+03f - fSlow0) + 0.8f;
		float fSlow58 = 0.0036666666f * (4e+02f - fSlow0) + 3.0f;
		float fSlow59 = ((iSlow54) ? fSlow58 * fSlow56 : fSlow57 * fSlow56);
		float fSlow60 = 2e+02f * fSlow16;
		float fSlow61 = 2e+02f * fSlow10;
		float fSlow62 = 4.5e+02f * fSlow16;
		float fSlow63 = 1e+02f * fSlow16;
		float fSlow64 = 3e+02f * fSlow10;
		float fSlow65 = 5e+01f * fSlow18;
		float fSlow66 = fConst1 * ((iSlow7) ? ((iSlow23) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 2.9e+03f : ((iSlow17) ? fSlow64 + 2.9e+03f : 3.2e+03f)) : ((iSlow15) ? fSlow65 + 3.2e+03f : 3.25e+03f)) : ((iSlow11) ? 3.25e+03f - fSlow62 : 2.8e+03f)) : ((iSlow12) ? fSlow21 + 2.8e+03f : 2.9e+03f)) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 3.9e+03f : ((iSlow17) ? 3.9e+03f - fSlow64 : 3.6e+03f)) : ((iSlow15) ? 3e+02f * fSlow18 + 3.6e+03f : 3.9e+03f)) : ((iSlow11) ? 3.9e+03f - fSlow63 : 3.8e+03f)) : 3.8e+03f)) : ((iSlow8) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? 3e+03f : ((iSlow15) ? 3.5e+02f * fSlow18 + 3e+03f : 3.35e+03f)) : ((iSlow11) ? 3.35e+03f - 3.5e+02f * fSlow16 : 3e+03f)) : 3e+03f) : ((iSlow9) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 2.45e+03f : ((iSlow17) ? fSlow20 + 2.45e+03f : 2.8e+03f)) : ((iSlow15) ? 2.5e+02f * fSlow18 + 2.8e+03f : 3.05e+03f)) : ((iSlow11) ? 3.05e+03f - fSlow62 : 2.6e+03f)) : ((iSlow12) ? 75.0f * fSlow13 + 2.6e+03f : 2675.0f)) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 3.5e+03f : ((iSlow17) ? 3.5e+03f - fSlow61 : 3.3e+03f)) : ((iSlow15) ? 4e+02f * fSlow18 + 3.3e+03f : 3.7e+03f)) : ((iSlow11) ? 3.7e+03f - fSlow60 : 3.5e+03f)) : 3.5e+03f))));
		float fSlow67 = 1.0737418e+09f * (fSlow66 - std::rint(fSlow66));
		float fSlow68 = std::floor(fSlow67);
		int iSlow69 = int(16777216.0f * (fSlow67 - fSlow68));
		int iSlow70 = int(fSlow68);
		float fSlow71 = 2e+01f * fSlow16;
		float fSlow72 = ((iSlow19) ? 1.3e+02f : ((iSlow17) ? fSlow34 + 1.3e+02f : 1.5e+02f));
		float fSlow73 = 6e+01f * fSlow13;
		float fSlow74 = 3e+01f * fSlow18;
		float fSlow75 = 1e+01f * fSlow13;
		float fSlow76 = 1e+01f * fSlow16;
		float fSlow77 = ((iSlow7) ? ((iSlow23) ? ((iSlow11) ? ((iSlow15) ? fSlow32 : ((iSlow11) ? fSlow76 + 1.2e+02f : 1.3e+02f)) : ((iSlow12) ? 1.3e+02f - fSlow75 : 1.2e+02f)) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? fSlow72 : ((iSlow15) ? 1.5e+02f - fSlow74 : 1.2e+02f)) : 1.2e+02f) : ((iSlow12) ? fSlow73 + 1.2e+02f : 1.8e+02f))) : ((iSlow8) ? fSlow33 : ((iSlow9) ? 1.2e+02f : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? fSlow72 : 1.5e+02f) : ((iSlow11) ? 1.5e+02f - fSlow71 : 1.3e+02f)) : ((iSlow12) ? fSlow14 + 1.3e+02f : 1.8e+02f)))));
		float fSlow78 = fSlow52 * fSlow77;
		float fSlow79 = ((iSlow11) ? 0.029314f * fSlow16 + 0.050119f : 0.079433f);
		float fSlow80 = ((iSlow7) ? ((iSlow23) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 0.398107f : ((iSlow17) ? 0.398107f - 0.198581f * fSlow10 : 0.199526f)) : ((iSlow15) ? 0.199526f - 0.099526f * fSlow18 : 0.1f)) : ((iSlow11) ? 0.151189f * fSlow16 + 0.1f : 0.251189f)) : ((iSlow12) ? 0.251189f - 0.051663f * fSlow13 : 0.199526f)) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 0.1f : ((iSlow17) ? 0.1f - 0.09f * fSlow10 : 0.01f)) : ((iSlow15) ? 0.040119f * fSlow18 + 0.01f : 0.050119f)) : fSlow79) : ((iSlow12) ? 0.079433f - 0.069433f * fSlow13 : 0.01f))) : ((iSlow8) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 0.063096f : ((iSlow17) ? 0.036904f * fSlow10 + 0.063096f : 0.1f)) : fSlow55) : ((iSlow11) ? 0.063584f * fSlow16 + 0.015849f : 0.079433f)) : ((iSlow12) ? 0.079433f - 0.04781f * fSlow13 : 0.031623f)) : ((iSlow9) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 0.354813f : ((iSlow17) ? 0.354813f - 0.103624f * fSlow10 : 0.251189f)) : ((iSlow15) ? 0.251189f - 0.171756f * fSlow18 : 0.079433f)) : ((iSlow11) ? 0.020567f * fSlow16 + 0.079433f : 0.1f)) : ((iSlow12) ? 0.1f - 0.060189f * fSlow13 : 0.039811f)) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 0.015849f : ((iSlow17) ? 0.001934f * fSlow10 + 0.015849f : 0.017783f)) : ((iSlow15) ? 0.017783f - 0.001934f * fSlow18 : 0.015849f)) : ((iSlow11) ? 0.023962f * fSlow16 + 0.015849f : 0.039811f)) : ((iSlow12) ? 0.039811f - 0.029811f * fSlow13 : 0.01f)))));
		float fSlow81 = ((iSlow54) ? fSlow58 * fSlow80 : fSlow57 * fSlow80);
		float fSlow82 = 1e+02f * fSlow10;
		float fSlow83 = 2e+02f * fSlow18;
		float fSlow84 = 1.5e+02f * fSlow18;
		float fSlow85 = fConst1 * ((iSlow7) ? ((iSlow23) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 2.65e+03f : ((iSlow17) ? 2.65e+03f - fSlow22 : 2.6e+03f)) : ((iSlow15) ? fSlow83 + 2.6e+03f : 2.8e+03f)) : ((iSlow11) ? 2.8e+03f - fSlow60 : 2.6e+03f)) : ((iSlow12) ? fSlow21 + 2.6e+03f : 2.7e+03f)) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 2.9e+03f : ((iSlow17) ? 2.9e+03f - fSlow82 : 2.8e+03f)) : ((iSlow15) ? fSlow84 + 2.8e+03f : 2.95e+03f)) : ((iSlow11) ? 2.95e+03f - 1.2e+02f * fSlow16 : 2.83e+03f)) : ((iSlow12) ? 2.83e+03f - 1.3e+02f * fSlow13 : 2.7e+03f))) : ((iSlow8) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 2.75e+03f : ((iSlow17) ? 2.75e+03f - fSlow22 : 2.7e+03f)) : ((iSlow15) ? fSlow83 + 2.7e+03f : 2.9e+03f)) : ((iSlow11) ? 2.9e+03f - fSlow60 : 2.7e+03f)) : ((iSlow12) ? fSlow14 + 2.7e+03f : 2.75e+03f)) : ((iSlow9) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 2.25e+03f : ((iSlow17) ? 1.5e+02f * fSlow10 + 2.25e+03f : 2.4e+03f)) : ((iSlow15) ? fSlow83 + 2.4e+03f : 2.6e+03f)) : ((iSlow11) ? 2.6e+03f - fSlow60 : 2.4e+03f)) : 2.4e+03f) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 2.8e+03f : ((iSlow17) ? 2.8e+03f - fSlow82 : 2.7e+03f)) : 2.7e+03f) : ((iSlow11) ? 1.3e+02f * fSlow16 + 2.7e+03f : 2.83e+03f)) : ((iSlow12) ? 2.83e+03f - fSlow24 : 2.53e+03f)))));
		float fSlow86 = 1.0737418e+09f * (fSlow85 - std::rint(fSlow85));
		float fSlow87 = std::floor(fSlow86);
		int iSlow88 = int(16777216.0f * (fSlow86 - fSlow87));
		int iSlow89 = int(fSlow87);
		float fSlow90 = ((iSlow12) ? 7e+01f * fSlow13 + 1e+02f : 1.7e+02f);
		float fSlow91 = ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 1.2e+02f : ((iSlow17) ? 1.2e+02f - fSlow34 : 1e+02f)) : 1e+02f) : 1e+02f) : 1e+02f);
		float fSlow92 = 2e+01f * fSlow18;
		float fSlow93 = ((iSlow7) ? ((iSlow23) ? fSlow91 : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? 1.2e+02f : ((iSlow15) ? 1.2e+02f - fSlow92 : 1e+02f)) : 1e+02f) : fSlow90)) : ((iSlow8) ? fSlow91 : ((iSlow9) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 1.1e+02f : ((iSlow17) ? 1.1e+02f - fSlow31 : 1e+02f)) : 1e+02f) : 1e+02f) : 1e+02f) : ((iSlow11) ? ((iSlow15) ? 1.2e+02f : ((iSlow11) ? 1.2e+02f - fSlow71 : 1e+02f)) : fSlow90))));
		float fSlow94 = fSlow52 * fSlow93;
		float fSlow95 = ((iSlow19) ? 0.446684f : ((iSlow17) ? 0.446684f - 0.195495f * fSlow10 : 0.251189f));
		float fSlow96 = ((iSlow7) ? ((iSlow23) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? fSlow95 : ((iSlow15) ? 0.251189f - 0.125296f * fSlow18 : 0.125893f)) : ((iSlow11) ? 0.125296f * fSlow16 + 0.125893f : 0.251189f)) : ((iSlow12) ? 0.251189f - 0.109935f * fSlow13 : 0.141254f)) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 0.025119f : ((iSlow17) ? 0.152709f * fSlow10 + 0.025119f : 0.177828f)) : ((iSlow15) ? 0.177828f - 0.127709f * fSlow18 : 0.050119f)) : fSlow79) : ((iSlow12) ? 0.079433f - 0.06165f * fSlow13 : 0.017783f))) : ((iSlow8) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 0.070795f : ((iSlow17) ? 0.055098f * fSlow10 + 0.070795f : 0.125893f)) : ((iSlow15) ? 0.125893f - 0.062797f * fSlow18 : 0.063096f)) : ((iSlow11) ? 0.063096f - 0.012977f * fSlow16 : 0.050119f)) : ((iSlow12) ? 0.020676f * fSlow13 + 0.050119f : 0.070795f)) : ((iSlow9) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? 0.354813f : ((iSlow15) ? 0.354813f - 0.196324f * fSlow18 : 0.158489f)) : ((iSlow11) ? 0.158489f - 0.069364f * fSlow16 : 0.089125f)) : ((iSlow12) ? 0.089125f - 0.064006f * fSlow13 : 0.025119f)) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 0.1f : ((iSlow17) ? 0.1f - 0.068377f * fSlow10 : 0.031623f)) : 0.031623f) : ((iSlow11) ? 0.126866f * fSlow16 + 0.031623f : 0.158489f)) : ((iSlow12) ? 0.158489f - 0.126866f * fSlow13 : 0.031623f)))));
		float fSlow97 = ((iSlow54) ? fSlow58 * fSlow96 : fSlow57 * fSlow96);
		float fSlow98 = ((iSlow12) ? 8e+02f - fSlow21 : 7e+02f);
		float fSlow99 = 4.5e+02f * fSlow10;
		float fSlow100 = 1.7e+02f * fSlow18;
		float fSlow101 = ((iSlow7) ? ((iSlow23) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 1.08e+03f : ((iSlow17) ? 6.2e+02f * fSlow10 + 1.08e+03f : 1.7e+03f)) : ((iSlow15) ? fSlow100 + 1.7e+03f : 1.87e+03f)) : ((iSlow11) ? 1.87e+03f - 1.07e+03f * fSlow16 : 8e+02f)) : ((iSlow12) ? 8e+02f - 2e+02f * fSlow13 : 6e+02f)) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 1.15e+03f : ((iSlow17) ? 8.5e+02f * fSlow10 + 1.15e+03f : 2e+03f)) : ((iSlow15) ? 1.4e+02f * fSlow18 + 2e+03f : 2.14e+03f)) : ((iSlow11) ? 2.14e+03f - 1.34e+03f * fSlow16 : 8e+02f)) : fSlow98)) : ((iSlow8) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 1.12e+03f : ((iSlow17) ? 6.8e+02f * fSlow10 + 1.12e+03f : 1.8e+03f)) : ((iSlow15) ? fSlow65 + 1.8e+03f : 1.85e+03f)) : ((iSlow11) ? 1.85e+03f - 1.03e+03f * fSlow16 : 8.2e+02f)) : ((iSlow12) ? 8.2e+02f - 1.9e+02f * fSlow13 : 6.3e+02f)) : ((iSlow9) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 1.04e+03f : ((iSlow17) ? 5.8e+02f * fSlow10 + 1.04e+03f : 1.62e+03f)) : ((iSlow15) ? 1.3e+02f * fSlow18 + 1.62e+03f : 1.75e+03f)) : ((iSlow11) ? 1.75e+03f - 1e+03f * fSlow16 : 7.5e+02f)) : ((iSlow12) ? 7.5e+02f - 1.5e+02f * fSlow13 : 6e+02f)) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 1.15e+03f : ((iSlow17) ? fSlow99 + 1.15e+03f : 1.6e+03f)) : ((iSlow15) ? 1e+02f * fSlow18 + 1.6e+03f : 1.7e+03f)) : ((iSlow11) ? 1.7e+03f - 9e+02f * fSlow16 : 8e+02f)) : fSlow98))));
		float fSlow102 = 2.0f * fSlow0 + 3e+01f;
		float fSlow103 = fConst1 * ((fSlow6 != 2.0f) ? (((fSlow101 >= 1.3e+03f) & (fSlow0 >= 2e+02f)) ? fSlow101 - 0.00095238094f * (fSlow0 + -2e+02f) * (fSlow101 + -1.3e+03f) : ((fSlow101 <= fSlow102) ? fSlow102 : fSlow101)) : fSlow101);
		float fSlow104 = 1.0737418e+09f * (fSlow103 - std::rint(fSlow103));
		float fSlow105 = std::floor(fSlow104);
		int iSlow106 = int(16777216.0f * (fSlow104 - fSlow105));
		int iSlow107 = int(fSlow105);
		float fSlow108 = 2e+01f * fSlow13;
		float fSlow109 = ((iSlow12) ? 8e+01f - fSlow108 : 6e+01f);
		float fSlow110 = ((iSlow19) ? 9e+01f : ((iSlow17) ? 9e+01f - fSlow31 : 8e+01f));
		float fSlow111 = ((iSlow11) ? 9e+01f - fSlow76 : 8e+01f);
		float fSlow112 = 1e+01f * fSlow18;
		float fSlow113 = ((iSlow15) ? fSlow112 + 8e+01f : 9e+01f);
		float fSlow114 = ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? fSlow110 : fSlow113) : fSlow111) : fSlow109);
		float fSlow115 = ((iSlow7) ? ((iSlow23) ? fSlow114 : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 9e+01f : ((iSlow17) ? fSlow31 + 9e+01f : 1e+02f)) : ((iSlow15) ? 1e+02f - fSlow112 : 9e+01f)) : fSlow111) : fSlow109)) : ((iSlow8) ? fSlow114 : ((iSlow9) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 7e+01f : ((iSlow17) ? fSlow31 + 7e+01f : 8e+01f)) : fSlow113) : fSlow111) : 8e+01f) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? fSlow110 : ((iSlow15) ? fSlow92 + 8e+01f : 1e+02f)) : ((iSlow11) ? 1e+02f - fSlow71 : 8e+01f)) : fSlow109))));
		float fSlow116 = fSlow52 * fSlow115;
		float fSlow117 = ((iSlow12) ? 0.316228f - 0.216228f * fSlow13 : 0.1f);
		float fSlow118 = ((iSlow19) ? 0.501187f : ((iSlow17) ? 0.501187f - 0.301661f * fSlow10 : 0.199526f));
		float fSlow119 = ((iSlow7) ? ((iSlow23) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? fSlow118 : ((iSlow15) ? 0.199526f - 0.021698f * fSlow18 : 0.177828f)) : ((iSlow11) ? 0.1384f * fSlow16 + 0.177828f : 0.316228f)) : fSlow117) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 0.501187f : ((iSlow17) ? 0.501187f - 0.401187f * fSlow10 : 0.1f)) : ((iSlow15) ? 0.151189f * fSlow18 + 0.1f : 0.251189f)) : ((iSlow11) ? 0.030649f * fSlow16 + 0.251189f : 0.281838f)) : ((iSlow12) ? 0.281838f - 0.123349f * fSlow13 : 0.158489f))) : ((iSlow8) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? fSlow118 : ((iSlow15) ? 0.199526f - 0.13643f * fSlow18 : 0.063096f)) : ((iSlow11) ? 0.253132f * fSlow16 + 0.063096f : 0.316228f)) : fSlow117) : ((iSlow9) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? fSlow95 : ((iSlow15) ? 0.251189f - 0.219566f * fSlow18 : 0.031623f)) : ((iSlow11) ? 0.250215f * fSlow16 + 0.031623f : 0.281838f)) : ((iSlow12) ? 0.281838f - 0.181838f * fSlow13 : 0.1f)) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 0.630957f : ((iSlow17) ? 0.630957f - 0.567861f * fSlow10 : 0.063096f)) : ((iSlow15) ? 0.036904f * fSlow18 + 0.063096f : 0.1f)) : ((iSlow11) ? 0.254813f * fSlow16 + 0.1f : 0.354813f)) : ((iSlow12) ? 0.354813f - 0.103624f * fSlow13 : 0.251189f)))));
		float fSlow120 = ((iSlow54) ? fSlow58 * fSlow119 : fSlow57 * fSlow119);
		float fSlow121 = ((iSlow12) ? 4.5e+02f - 125.0f * fSlow13 : 325.0f);
		float fSlow122 = ((iSlow12) ? 4e+02f - fSlow14 : 3.5e+02f);
		float fSlow123 = ((iSlow7) ? ((iSlow23) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 6.5e+02f : ((iSlow17) ? 6.5e+02f - 2.5e+02f * fSlow10 : 4e+02f)) : ((iSlow15) ? 4e+02f - 1.1e+02f * fSlow18 : 2.9e+02f)) : ((iSlow11) ? 1.1e+02f * fSlow16 + 2.9e+02f : 4e+02f)) : fSlow122) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 8e+02f : ((iSlow17) ? 8e+02f - fSlow99 : 3.5e+02f)) : ((iSlow15) ? 3.5e+02f - fSlow36 : 2.7e+02f)) : ((iSlow11) ? 1.8e+02f * fSlow16 + 2.7e+02f : 4.5e+02f)) : fSlow121)) : ((iSlow8) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 6.6e+02f : ((iSlow17) ? 6.6e+02f - 2.2e+02f * fSlow10 : 4.4e+02f)) : ((iSlow15) ? 4.4e+02f - fSlow100 : 2.7e+02f)) : ((iSlow11) ? 1.6e+02f * fSlow16 + 2.7e+02f : 4.3e+02f)) : ((iSlow12) ? 4.3e+02f - fSlow73 : 3.7e+02f)) : ((iSlow9) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 6e+02f : ((iSlow17) ? 6e+02f - fSlow61 : 4e+02f)) : ((iSlow15) ? 4e+02f - fSlow84 : 2.5e+02f)) : ((iSlow11) ? 1.5e+02f * fSlow16 + 2.5e+02f : 4e+02f)) : fSlow122) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 8e+02f : ((iSlow17) ? 8e+02f - 4e+02f * fSlow10 : 4e+02f)) : ((iSlow15) ? 4e+02f - fSlow65 : 3.5e+02f)) : ((iSlow11) ? fSlow63 + 3.5e+02f : 4.5e+02f)) : fSlow121))));
		float fSlow124 = fConst1 * ((fSlow123 <= fSlow0) ? fSlow0 : fSlow123);
		float fSlow125 = 1.0737418e+09f * (fSlow124 - std::rint(fSlow124));
		float fSlow126 = std::floor(fSlow125);
		int iSlow127 = int(16777216.0f * (fSlow125 - fSlow126));
		int iSlow128 = int(fSlow126);
		float fSlow129 = ((iSlow19) ? 8e+01f : ((iSlow17) ? 8e+01f - fSlow34 : 6e+01f));
		float fSlow130 = ((iSlow11) ? 6e+01f - fSlow71 : 4e+01f);
		float fSlow131 = ((iSlow15) ? 7e+01f - fSlow74 : 4e+01f);
		float fSlow132 = ((iSlow7) ? ((iSlow23) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 5e+01f : ((iSlow17) ? fSlow34 + 5e+01f : 7e+01f)) : fSlow131) : ((iSlow11) ? 3e+01f * fSlow16 + 4e+01f : 7e+01f)) : ((iSlow12) ? 7e+01f - 3e+01f * fSlow13 : 4e+01f)) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? fSlow129 : 6e+01f) : fSlow130) : ((iSlow12) ? fSlow75 + 4e+01f : 5e+01f))) : ((iSlow8) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 8e+01f : ((iSlow17) ? 8e+01f - fSlow31 : 7e+01f)) : fSlow131) : 4e+01f) : 4e+01f) : ((iSlow9) ? ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? ((iSlow19) ? 6e+01f : ((iSlow17) ? 6e+01f - fSlow34 : 4e+01f)) : ((iSlow15) ? fSlow92 + 4e+01f : 6e+01f)) : fSlow130) : 4e+01f) : ((iSlow11) ? ((iSlow15) ? ((iSlow17) ? fSlow129 : ((iSlow15) ? 6e+01f - fSlow112 : 5e+01f)) : ((iSlow11) ? fSlow71 + 5e+01f : 7e+01f)) : ((iSlow12) ? 7e+01f - fSlow108 : 5e+01f)))));
		float fSlow133 = fSlow132 * fSlow52;
		float fSlow134 = ((iSlow54) ? fSlow58 : fSlow57);
		float fSlow135 = float(fButton0);
		int iSlow136 = fSlow135 == 0.0f;
		float fSlow137 = float(fSlow135 > 0.0f);
		float fSlow138 = 0.5f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow4 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow5 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec3[0] >> 6);
			fVec2[0] = fTemp2;
			float fTemp3 = float((5.9604645e-08f * (fTemp2 - fVec2[1])) < 0.0f);
			fVec3[0] = fTemp3;
			int iTemp4 = iTemp0 | int(fTemp3);
			int iTemp5 = iRec2[1] + iSlow28;
			iRec1[0] = ((iTemp4) ? 0 : (iRec1[1] + iSlow29 + (iTemp5 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp4) ? 0 : iTemp5 & 16777215);
			fVec4[0] = fSlow37;
			fRec6[0] = fConst2 * (fRec6[1] + std::min<float>(3.4028235e+38f, fVec4[1] - fSlow37));
			float fTemp6 = std::exp(-(fConst3 * (fRec6[0] + fSlow37)));
			fVec5[0] = fSlow53;
			fRec8[0] = fConst2 * (fRec8[1] + std::min<float>(3.4028235e+38f, fVec5[1] - fSlow53));
			float fTemp7 = std::exp(-(fConst3 * (fRec8[0] + fSlow53)));
			fRec7[0] = fRec7[1] * fTemp7 + fVec3[1] * fSlow59 * (1.0f - fTemp7) * (1.0f - fTemp6);
			fRec5[0] = fRec7[0] + fRec5[1] * fTemp6;
			int iTemp8 = iRec10[1] + iSlow69;
			iRec9[0] = ((iTemp4) ? 0 : (iRec9[1] + iSlow70 + (iTemp8 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp4) ? 0 : iTemp8 & 16777215);
			fVec6[0] = fSlow77;
			fRec12[0] = fConst2 * (fRec12[1] + std::min<float>(3.4028235e+38f, fVec6[1] - fSlow77));
			float fTemp9 = std::exp(-(fConst3 * (fRec12[0] + fSlow77)));
			fVec7[0] = fSlow78;
			fRec14[0] = fConst2 * (fRec14[1] + std::min<float>(3.4028235e+38f, fVec7[1] - fSlow78));
			float fTemp10 = std::exp(-(fConst3 * (fRec14[0] + fSlow78)));
			fRec13[0] = fRec13[1] * fTemp10 + fVec3[1] * fSlow81 * (1.0f - fTemp10) * (1.0f - fTemp9);
			fRec11[0] = fRec13[0] + fRec11[1] * fTemp9;
			int iTemp11 = iRec16[1] + iSlow88;
			iRec15[0] = ((iTemp4) ? 0 : (iRec15[1] + iSlow89 + (iTemp11 >> 24)) & 1073741823);
			iRec16[0] = ((iTemp4) ? 0 : iTemp11 & 16777215);
			fVec8[0] = fSlow93;
			fRec18[0] = fConst2 * (fRec18[1] + std::min<float>(3.4028235e+38f, fVec8[1] - fSlow93));
			float fTemp12 = std::exp(-(fConst3 * (fRec18[0] + fSlow93)));
			fVec9[0] = fSlow94;
			fRec20[0] = fConst2 * (fRec20[1] + std::min<float>(3.4028235e+38f, fVec9[1] - fSlow94));
			float fTemp13 = std::exp(-(fConst3 * (fRec20[0] + fSlow94)));
			fRec19[0] = fRec19[1] * fTemp13 + fVec3[1] * fSlow97 * (1.0f - fTemp13) * (1.0f - fTemp12);
			fRec17[0] = fRec19[0] + fRec17[1] * fTemp12;
			int iTemp14 = iRec22[1] + iSlow106;
			iRec21[0] = ((iTemp4) ? 0 : (iRec21[1] + iSlow107 + (iTemp14 >> 24)) & 1073741823);
			iRec22[0] = ((iTemp4) ? 0 : iTemp14 & 16777215);
			fVec10[0] = fSlow115;
			fRec24[0] = fConst2 * (fRec24[1] + std::min<float>(3.4028235e+38f, fVec10[1] - fSlow115));
			float fTemp15 = std::exp(-(fConst3 * (fRec24[0] + fSlow115)));
			fVec11[0] = fSlow116;
			fRec26[0] = fConst2 * (fRec26[1] + std::min<float>(3.4028235e+38f, fVec11[1] - fSlow116));
			float fTemp16 = std::exp(-(fConst3 * (fRec26[0] + fSlow116)));
			fRec25[0] = fRec25[1] * fTemp16 + fVec3[1] * fSlow120 * (1.0f - fTemp16) * (1.0f - fTemp15);
			fRec23[0] = fRec25[0] + fRec23[1] * fTemp15;
			int iTemp17 = iRec28[1] + iSlow127;
			iRec27[0] = ((iTemp4) ? 0 : (iRec27[1] + iSlow128 + (iTemp17 >> 24)) & 1073741823);
			iRec28[0] = ((iTemp4) ? 0 : iTemp17 & 16777215);
			fVec12[0] = fSlow132;
			fRec30[0] = fConst2 * (fRec30[1] + std::min<float>(3.4028235e+38f, fVec12[1] - fSlow132));
			float fTemp18 = std::exp(-(fConst3 * (fRec30[0] + fSlow132)));
			fVec13[0] = fSlow133;
			fRec32[0] = fConst2 * (fRec32[1] + std::min<float>(3.4028235e+38f, fVec13[1] - fSlow133));
			float fTemp19 = std::exp(-(fConst3 * (fRec32[0] + fSlow133)));
			fRec31[0] = fRec31[1] * fTemp19 + fVec3[1] * fSlow134 * (1.0f - fTemp19) * (1.0f - fTemp18);
			fRec29[0] = fRec31[0] + fRec29[1] * fTemp18;
			fVec14[0] = fSlow135;
			iRec33[0] = iSlow136 * (iRec33[1] + 1);
			fRec34[0] = fSlow137 + fRec34[1] * float(fVec14[1] >= fSlow135);
			output0[i0] = FAUSTFLOAT(fSlow138 * std::max<float>(0.0f, std::min<float>(fConst6 * fRec34[0], std::max<float>(fConst7 * (fConst5 - fRec34[0]) + 1.0f, 0.9f)) * (1.0f - fConst4 * float(iRec33[0]))) * (fRec29[0] * ftbl0Ffi_formant_fofSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec27[0] >> 6)), 65535))] + fRec23[0] * ftbl0Ffi_formant_fofSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec21[0] >> 6)), 65535))] + fRec17[0] * ftbl0Ffi_formant_fofSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec15[0] >> 6)), 65535))] + fRec11[0] * ftbl0Ffi_formant_fofSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec9[0] >> 6)), 65535))] + fRec5[0] * ftbl0Ffi_formant_fofSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))]));
			iVec1[1] = iVec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec2[1] = fVec2[0];
			fVec3[1] = fVec3[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fVec4[1] = fVec4[0];
			fRec6[1] = fRec6[0];
			fVec5[1] = fVec5[0];
			fRec8[1] = fRec8[0];
			fRec7[1] = fRec7[0];
			fRec5[1] = fRec5[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			fVec6[1] = fVec6[0];
			fRec12[1] = fRec12[0];
			fVec7[1] = fVec7[0];
			fRec14[1] = fRec14[0];
			fRec13[1] = fRec13[0];
			fRec11[1] = fRec11[0];
			iRec15[1] = iRec15[0];
			iRec16[1] = iRec16[0];
			fVec8[1] = fVec8[0];
			fRec18[1] = fRec18[0];
			fVec9[1] = fVec9[0];
			fRec20[1] = fRec20[0];
			fRec19[1] = fRec19[0];
			fRec17[1] = fRec17[0];
			iRec21[1] = iRec21[0];
			iRec22[1] = iRec22[0];
			fVec10[1] = fVec10[0];
			fRec24[1] = fRec24[0];
			fVec11[1] = fVec11[0];
			fRec26[1] = fRec26[0];
			fRec25[1] = fRec25[0];
			fRec23[1] = fRec23[0];
			iRec27[1] = iRec27[0];
			iRec28[1] = iRec28[0];
			fVec12[1] = fVec12[0];
			fRec30[1] = fRec30[0];
			fVec13[1] = fVec13[0];
			fRec32[1] = fRec32[0];
			fRec31[1] = fRec31[0];
			fRec29[1] = fRec29[0];
			fVec14[1] = fVec14[0];
			iRec33[1] = iRec33[0];
			fRec34[1] = fRec34[0];
		}
	}
};
dsp* makeFfi_formant_fof()    { return new Ffi_formant_fof(); }

class Ffi_formant_bp : public dsp {
 private:
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec3[2];
	float fConst2;
	float fRec4[2];
	float fConst3;
	float fConst4;
	float fConst5;
	FAUSTFLOAT fHslider1;
	float fConst6;
	int iRec5[2];
	int iRec6[2];
	FAUSTFLOAT fHslider2;
	float fRec0[2];
	float fRec1[2];
	float fRec8[2];
	float fRec9[2];
	float fRec11[2];
	float fRec12[2];
	float fRec14[2];
	float fRec15[2];
	float fRec17[2];
	float fRec18[2];
 public:
	Ffi_formant_bp() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 3.1415927f / fConst0;
		fConst2 = 1.0f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst3 = std::max<float>(1.0f, 0.05f * fConst0);
		fConst4 = 1.0f / fConst3;
		fConst5 = 0.1f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst6 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fEntry0 = FAUSTFLOAT(4.0f);
		fHslider0 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec3[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec4[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec5[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec6[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec0[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec8[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec9[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec11[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec12[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec14[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec15[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec17[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec18[l14] = 0.0f;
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
	virtual Ffi_formant_bp* clone() {
		return new Ffi_formant_bp();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Alto':0;'Bass':1;'Countertenor':2;'Soprano':3;'Tenor':4}");
		ui_interface->addNumEntry("Voice", &fEntry0, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Vowel", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.004f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fEntry0);
		int iSlow1 = fSlow0 >= 3.0f;
		int iSlow2 = fSlow0 >= 2.0f;
		int iSlow3 = fSlow0 >= 1.0f;
		float fSlow4 = float(fHslider0);
		int iSlow5 = fSlow4 < 3.0f;
		int iSlow6 = fSlow4 < 4.0f;
		float fSlow7 = fSlow4 + -3.0f;
		float fSlow8 = 5e+01f * fSlow7;
		int iSlow9 = fSlow4 < 2.0f;
		float fSlow10 = fSlow4 + -2.0f;
		int iSlow11 = fSlow4 < 1.0f;
		float fSlow12 = fSlow4 + -1.0f;
		int iSlow13 = fSlow4 < 0.0f;
		float fSlow14 = 3.5e+02f * fSlow4;
		float fSlow15 = 1e+02f * fSlow7;
		float fSlow16 = 5e+01f * fSlow4;
		int iSlow17 = fSlow0 >= 4.0f;
		float fSlow18 = 3e+02f * fSlow7;
		float fSlow19 = ((iSlow1) ? ((iSlow17) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 3.25e+03f : ((iSlow11) ? 3.3e+02f * fSlow4 + 3.25e+03f : 3.58e+03f)) : ((iSlow9) ? 3.58e+03f - 4e+01f * fSlow12 : 3.54e+03f)) : ((iSlow5) ? 3.54e+03f - 5.4e+02f * fSlow10 : 3e+03f)) : ((iSlow6) ? fSlow18 + 3e+03f : 3.3e+03f)) : 4.95e+03f) : ((iSlow2) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 3.35e+03f : ((iSlow11) ? 3.35e+03f - fSlow16 : 3.3e+03f)) : ((iSlow9) ? 2.9e+02f * fSlow12 + 3.3e+03f : 3.59e+03f)) : ((iSlow5) ? 3.59e+03f - 2.9e+02f * fSlow10 : 3.3e+03f)) : ((iSlow6) ? fSlow15 + 3.3e+03f : 3.4e+03f)) : ((iSlow3) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 2.75e+03f : ((iSlow11) ? fSlow14 + 2.75e+03f : 3.1e+03f)) : ((iSlow9) ? 2.4e+02f * fSlow12 + 3.1e+03f : 3.34e+03f)) : ((iSlow5) ? 3.34e+03f - 4.4e+02f * fSlow10 : 2.9e+03f)) : ((iSlow6) ? fSlow8 + 2.9e+03f : 2.95e+03f)) : 4.95e+03f)));
		float fSlow20 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow19, 1.5676547f)));
		float fSlow21 = ((iSlow13) ? 1.4e+02f : ((iSlow11) ? 6e+01f * fSlow4 + 1.4e+02f : 2e+02f));
		float fSlow22 = 1e+01f * fSlow4;
		float fSlow23 = ((iSlow11) ? ((iSlow13) ? 1.3e+02f : ((iSlow11) ? 1.3e+02f - fSlow22 : 1.2e+02f)) : 1.2e+02f);
		float fSlow24 = ((iSlow5) ? ((iSlow9) ? fSlow23 : 1.2e+02f) : 1.2e+02f);
		float fSlow25 = 2e+01f * fSlow4;
		float fSlow26 = ((iSlow11) ? ((iSlow13) ? 1.4e+02f : ((iSlow11) ? 1.4e+02f - fSlow25 : 1.2e+02f)) : 1.2e+02f);
		float fSlow27 = 8e+01f * fSlow12;
		float fSlow28 = ((iSlow1) ? ((iSlow17) ? ((iSlow5) ? ((iSlow9) ? fSlow26 : ((iSlow5) ? 15.0f * fSlow10 + 1.2e+02f : 135.0f)) : ((iSlow6) ? 135.0f - 15.0f * fSlow7 : 1.2e+02f)) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? fSlow21 : ((iSlow9) ? 2e+02f - fSlow27 : 1.2e+02f)) : 1.2e+02f) : ((iSlow6) ? 8e+01f * fSlow7 + 1.2e+02f : 2e+02f))) : ((iSlow2) ? ((iSlow5) ? ((iSlow9) ? fSlow26 : 1.2e+02f) : 1.2e+02f) : ((iSlow3) ? fSlow24 : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? fSlow21 : 2e+02f) : ((iSlow5) ? 2e+02f - 65.0f * fSlow10 : 135.0f)) : ((iSlow6) ? 65.0f * fSlow7 + 135.0f : 2e+02f)))));
		float fSlow29 = fSlow28 / fSlow19;
		float fSlow30 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow20 * (fSlow29 + fSlow20) + 1.0f));
		float fSlow31 = std::max<float>(std::fabs(fSlow29), 1.0f);
		float fSlow32 = fSlow31 * fSlow20;
		float fSlow33 = float(fButton0);
		int iSlow34 = fSlow33 == 0.0f;
		float fSlow35 = float(fSlow33 > 0.0f);
		float fSlow36 = float(fHslider1);
		float fSlow37 = std::fabs(fSlow36);
		float fSlow38 = fConst6 * fSlow37;
		float fSlow39 = 1.0737418e+09f * (fSlow38 - std::floor(fSlow38));
		float fSlow40 = std::floor(fSlow39);
		int iSlow41 = int(16777216.0f * (fSlow39 - fSlow40));
		int iSlow42 = int(fSlow40);
		float fSlow43 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow37));
		float fSlow44 = float(fHslider2);
		int iSlow45 = ((fSlow0 == 0.0f) ? 1 : ((fSlow0 == 3.0f) ? 1 : 0)) == 0;
		float fSlow46 = ((iSlow9) ? 0.1f - 0.084151f * fSlow12 : 0.015849f);
		float fSlow47 = ((iSlow1) ? ((iSlow17) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 0.079433f : ((iSlow11) ? 0.020567f * fSlow4 + 0.079433f : 0.1f)) : ((iSlow9) ? 0.1f - 0.068377f * fSlow12 : 0.031623f)) : ((iSlow5) ? 0.018496f * fSlow10 + 0.031623f : 0.050119f)) : 0.050119f) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 0.003162f : ((iSlow11) ? 0.003162f - 0.001577f * fSlow4 : 0.001585f)) : ((iSlow9) ? 0.004725f * fSlow12 + 0.001585f : 0.00631f)) : ((iSlow5) ? 0.00631f - 0.003148f * fSlow10 : 0.003162f)) : ((iSlow6) ? 0.003162f - 0.002162f * fSlow7 : 0.001f))) : ((iSlow2) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 0.012589f : ((iSlow11) ? 0.087411f * fSlow4 + 0.012589f : 0.1f)) : fSlow46) : ((iSlow5) ? 0.004104f * fSlow10 + 0.015849f : 0.019953f)) : 0.019953f) : ((iSlow3) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 0.1f : ((iSlow11) ? 0.025893f * fSlow4 + 0.1f : 0.125893f)) : ((iSlow9) ? 0.125893f - 0.086082f * fSlow12 : 0.039811f)) : ((iSlow5) ? 0.039811f - 0.029811f * fSlow10 : 0.01f)) : ((iSlow6) ? 0.005849f * fSlow7 + 0.01f : 0.015849f)) : ((iSlow5) ? ((iSlow9) ? 0.001f : ((iSlow5) ? 0.000778f * fSlow10 + 0.001f : 0.001778f)) : ((iSlow6) ? 0.001778f - 0.001147f * fSlow7 : 0.000631f)))));
		float fSlow48 = 0.00084f * (1e+03f - fSlow36) + 0.8f;
		float fSlow49 = 0.0036666666f * (4e+02f - fSlow36) + 3.0f;
		float fSlow50 = ((iSlow45) ? fSlow49 * fSlow47 : fSlow48 * fSlow47);
		float fSlow51 = 2e+02f * fSlow10;
		float fSlow52 = 2e+02f * fSlow4;
		float fSlow53 = 4.5e+02f * fSlow10;
		float fSlow54 = 1e+02f * fSlow10;
		float fSlow55 = 3e+02f * fSlow4;
		float fSlow56 = 5e+01f * fSlow12;
		float fSlow57 = ((iSlow1) ? ((iSlow17) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 2.9e+03f : ((iSlow11) ? fSlow55 + 2.9e+03f : 3.2e+03f)) : ((iSlow9) ? fSlow56 + 3.2e+03f : 3.25e+03f)) : ((iSlow5) ? 3.25e+03f - fSlow53 : 2.8e+03f)) : ((iSlow6) ? fSlow15 + 2.8e+03f : 2.9e+03f)) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 3.9e+03f : ((iSlow11) ? 3.9e+03f - fSlow55 : 3.6e+03f)) : ((iSlow9) ? 3e+02f * fSlow12 + 3.6e+03f : 3.9e+03f)) : ((iSlow5) ? 3.9e+03f - fSlow54 : 3.8e+03f)) : 3.8e+03f)) : ((iSlow2) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? 3e+03f : ((iSlow9) ? 3.5e+02f * fSlow12 + 3e+03f : 3.35e+03f)) : ((iSlow5) ? 3.35e+03f - 3.5e+02f * fSlow10 : 3e+03f)) : 3e+03f) : ((iSlow3) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 2.45e+03f : ((iSlow11) ? fSlow14 + 2.45e+03f : 2.8e+03f)) : ((iSlow9) ? 2.5e+02f * fSlow12 + 2.8e+03f : 3.05e+03f)) : ((iSlow5) ? 3.05e+03f - fSlow53 : 2.6e+03f)) : ((iSlow6) ? 75.0f * fSlow7 + 2.6e+03f : 2675.0f)) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 3.5e+03f : ((iSlow11) ? 3.5e+03f - fSlow52 : 3.3e+03f)) : ((iSlow9) ? 4e+02f * fSlow12 + 3.3e+03f : 3.7e+03f)) : ((iSlow5) ? 3.7e+03f - fSlow51 : 3.5e+03f)) : 3.5e+03f))));
		float fSlow58 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow57, 1.5676547f)));
		float fSlow59 = 2e+01f * fSlow10;
		float fSlow60 = ((iSlow13) ? 1.3e+02f : ((iSlow11) ? fSlow25 + 1.3e+02f : 1.5e+02f));
		float fSlow61 = 6e+01f * fSlow7;
		float fSlow62 = 3e+01f * fSlow12;
		float fSlow63 = 1e+01f * fSlow7;
		float fSlow64 = 1e+01f * fSlow10;
		float fSlow65 = ((iSlow1) ? ((iSlow17) ? ((iSlow5) ? ((iSlow9) ? fSlow23 : ((iSlow5) ? fSlow64 + 1.2e+02f : 1.3e+02f)) : ((iSlow6) ? 1.3e+02f - fSlow63 : 1.2e+02f)) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? fSlow60 : ((iSlow9) ? 1.5e+02f - fSlow62 : 1.2e+02f)) : 1.2e+02f) : ((iSlow6) ? fSlow61 + 1.2e+02f : 1.8e+02f))) : ((iSlow2) ? fSlow24 : ((iSlow3) ? 1.2e+02f : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? fSlow60 : 1.5e+02f) : ((iSlow5) ? 1.5e+02f - fSlow59 : 1.3e+02f)) : ((iSlow6) ? fSlow8 + 1.3e+02f : 1.8e+02f)))));
		float fSlow66 = fSlow65 / fSlow57;
		float fSlow67 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow58 * (fSlow66 + fSlow58) + 1.0f));
		float fSlow68 = std::max<float>(std::fabs(fSlow66), 1.0f);
		float fSlow69 = fSlow68 * fSlow58;
		float fSlow70 = ((iSlow5) ? 0.029314f * fSlow10 + 0.050119f : 0.079433f);
		float fSlow71 = ((iSlow1) ? ((iSlow17) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 0.398107f : ((iSlow11) ? 0.398107f - 0.198581f * fSlow4 : 0.199526f)) : ((iSlow9) ? 0.199526f - 0.099526f * fSlow12 : 0.1f)) : ((iSlow5) ? 0.151189f * fSlow10 + 0.1f : 0.251189f)) : ((iSlow6) ? 0.251189f - 0.051663f * fSlow7 : 0.199526f)) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 0.1f : ((iSlow11) ? 0.1f - 0.09f * fSlow4 : 0.01f)) : ((iSlow9) ? 0.040119f * fSlow12 + 0.01f : 0.050119f)) : fSlow70) : ((iSlow6) ? 0.079433f - 0.069433f * fSlow7 : 0.01f))) : ((iSlow2) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 0.063096f : ((iSlow11) ? 0.036904f * fSlow4 + 0.063096f : 0.1f)) : fSlow46) : ((iSlow5) ? 0.063584f * fSlow10 + 0.015849f : 0.079433f)) : ((iSlow6) ? 0.079433f - 0.04781f * fSlow7 : 0.031623f)) : ((iSlow3) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 0.354813f : ((iSlow11) ? 0.354813f - 0.103624f * fSlow4 : 0.251189f)) : ((iSlow9) ? 0.251189f - 0.171756f * fSlow12 : 0.079433f)) : ((iSlow5) ? 0.020567f * fSlow10 + 0.079433f : 0.1f)) : ((iSlow6) ? 0.1f - 0.060189f * fSlow7 : 0.039811f)) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 0.015849f : ((iSlow11) ? 0.001934f * fSlow4 + 0.015849f : 0.017783f)) : ((iSlow9) ? 0.017783f - 0.001934f * fSlow12 : 0.015849f)) : ((iSlow5) ? 0.023962f * fSlow10 + 0.015849f : 0.039811f)) : ((iSlow6) ? 0.039811f - 0.029811f * fSlow7 : 0.01f)))));
		float fSlow72 = ((iSlow45) ? fSlow49 * fSlow71 : fSlow48 * fSlow71);
		float fSlow73 = 1e+02f * fSlow4;
		float fSlow74 = 2e+02f * fSlow12;
		float fSlow75 = 1.5e+02f * fSlow12;
		float fSlow76 = ((iSlow1) ? ((iSlow17) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 2.65e+03f : ((iSlow11) ? 2.65e+03f - fSlow16 : 2.6e+03f)) : ((iSlow9) ? fSlow74 + 2.6e+03f : 2.8e+03f)) : ((iSlow5) ? 2.8e+03f - fSlow51 : 2.6e+03f)) : ((iSlow6) ? fSlow15 + 2.6e+03f : 2.7e+03f)) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 2.9e+03f : ((iSlow11) ? 2.9e+03f - fSlow73 : 2.8e+03f)) : ((iSlow9) ? fSlow75 + 2.8e+03f : 2.95e+03f)) : ((iSlow5) ? 2.95e+03f - 1.2e+02f * fSlow10 : 2.83e+03f)) : ((iSlow6) ? 2.83e+03f - 1.3e+02f * fSlow7 : 2.7e+03f))) : ((iSlow2) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 2.75e+03f : ((iSlow11) ? 2.75e+03f - fSlow16 : 2.7e+03f)) : ((iSlow9) ? fSlow74 + 2.7e+03f : 2.9e+03f)) : ((iSlow5) ? 2.9e+03f - fSlow51 : 2.7e+03f)) : ((iSlow6) ? fSlow8 + 2.7e+03f : 2.75e+03f)) : ((iSlow3) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 2.25e+03f : ((iSlow11) ? 1.5e+02f * fSlow4 + 2.25e+03f : 2.4e+03f)) : ((iSlow9) ? fSlow74 + 2.4e+03f : 2.6e+03f)) : ((iSlow5) ? 2.6e+03f - fSlow51 : 2.4e+03f)) : 2.4e+03f) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 2.8e+03f : ((iSlow11) ? 2.8e+03f - fSlow73 : 2.7e+03f)) : 2.7e+03f) : ((iSlow5) ? 1.3e+02f * fSlow10 + 2.7e+03f : 2.83e+03f)) : ((iSlow6) ? 2.83e+03f - fSlow18 : 2.53e+03f)))));
		float fSlow77 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow76, 1.5676547f)));
		float fSlow78 = ((iSlow6) ? 7e+01f * fSlow7 + 1e+02f : 1.7e+02f);
		float fSlow79 = ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 1.2e+02f : ((iSlow11) ? 1.2e+02f - fSlow25 : 1e+02f)) : 1e+02f) : 1e+02f) : 1e+02f);
		float fSlow80 = 2e+01f * fSlow12;
		float fSlow81 = ((iSlow1) ? ((iSlow17) ? fSlow79 : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? 1.2e+02f : ((iSlow9) ? 1.2e+02f - fSlow80 : 1e+02f)) : 1e+02f) : fSlow78)) : ((iSlow2) ? fSlow79 : ((iSlow3) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 1.1e+02f : ((iSlow11) ? 1.1e+02f - fSlow22 : 1e+02f)) : 1e+02f) : 1e+02f) : 1e+02f) : ((iSlow5) ? ((iSlow9) ? 1.2e+02f : ((iSlow5) ? 1.2e+02f - fSlow59 : 1e+02f)) : fSlow78))));
		float fSlow82 = fSlow81 / fSlow76;
		float fSlow83 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow77 * (fSlow82 + fSlow77) + 1.0f));
		float fSlow84 = std::max<float>(std::fabs(fSlow82), 1.0f);
		float fSlow85 = fSlow84 * fSlow77;
		float fSlow86 = ((iSlow13) ? 0.446684f : ((iSlow11) ? 0.446684f - 0.195495f * fSlow4 : 0.251189f));
		float fSlow87 = ((iSlow1) ? ((iSlow17) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? fSlow86 : ((iSlow9) ? 0.251189f - 0.125296f * fSlow12 : 0.125893f)) : ((iSlow5) ? 0.125296f * fSlow10 + 0.125893f : 0.251189f)) : ((iSlow6) ? 0.251189f - 0.109935f * fSlow7 : 0.141254f)) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 0.025119f : ((iSlow11) ? 0.152709f * fSlow4 + 0.025119f : 0.177828f)) : ((iSlow9) ? 0.177828f - 0.127709f * fSlow12 : 0.050119f)) : fSlow70) : ((iSlow6) ? 0.079433f - 0.06165f * fSlow7 : 0.017783f))) : ((iSlow2) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 0.070795f : ((iSlow11) ? 0.055098f * fSlow4 + 0.070795f : 0.125893f)) : ((iSlow9) ? 0.125893f - 0.062797f * fSlow12 : 0.063096f)) : ((iSlow5) ? 0.063096f - 0.012977f * fSlow10 : 0.050119f)) : ((iSlow6) ? 0.020676f * fSlow7 + 0.050119f : 0.070795f)) : ((iSlow3) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? 0.354813f : ((iSlow9) ? 0.354813f - 0.196324f * fSlow12 : 0.158489f)) : ((iSlow5) ? 0.158489f - 0.069364f * fSlow10 : 0.089125f)) : ((iSlow6) ? 0.089125f - 0.064006f * fSlow7 : 0.025119f)) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 0.1f : ((iSlow11) ? 0.1f - 0.068377f * fSlow4 : 0.031623f)) : 0.031623f) : ((iSlow5) ? 0.126866f * fSlow10 + 0.031623f : 0.158489f)) : ((iSlow6) ? 0.158489f - 0.126866f * fSlow7 : 0.031623f)))));
		float fSlow88 = ((iSlow45) ? fSlow49 * fSlow87 : fSlow48 * fSlow87);
		float fSlow89 = ((iSlow6) ? 8e+02f - fSlow15 : 7e+02f);
		float fSlow90 = 4.5e+02f * fSlow4;
		float fSlow91 = 1.7e+02f * fSlow12;
		float fSlow92 = ((iSlow1) ? ((iSlow17) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 1.08e+03f : ((iSlow11) ? 6.2e+02f * fSlow4 + 1.08e+03f : 1.7e+03f)) : ((iSlow9) ? fSlow91 + 1.7e+03f : 1.87e+03f)) : ((iSlow5) ? 1.87e+03f - 1.07e+03f * fSlow10 : 8e+02f)) : ((iSlow6) ? 8e+02f - 2e+02f * fSlow7 : 6e+02f)) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 1.15e+03f : ((iSlow11) ? 8.5e+02f * fSlow4 + 1.15e+03f : 2e+03f)) : ((iSlow9) ? 1.4e+02f * fSlow12 + 2e+03f : 2.14e+03f)) : ((iSlow5) ? 2.14e+03f - 1.34e+03f * fSlow10 : 8e+02f)) : fSlow89)) : ((iSlow2) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 1.12e+03f : ((iSlow11) ? 6.8e+02f * fSlow4 + 1.12e+03f : 1.8e+03f)) : ((iSlow9) ? fSlow56 + 1.8e+03f : 1.85e+03f)) : ((iSlow5) ? 1.85e+03f - 1.03e+03f * fSlow10 : 8.2e+02f)) : ((iSlow6) ? 8.2e+02f - 1.9e+02f * fSlow7 : 6.3e+02f)) : ((iSlow3) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 1.04e+03f : ((iSlow11) ? 5.8e+02f * fSlow4 + 1.04e+03f : 1.62e+03f)) : ((iSlow9) ? 1.3e+02f * fSlow12 + 1.62e+03f : 1.75e+03f)) : ((iSlow5) ? 1.75e+03f - 1e+03f * fSlow10 : 7.5e+02f)) : ((iSlow6) ? 7.5e+02f - 1.5e+02f * fSlow7 : 6e+02f)) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 1.15e+03f : ((iSlow11) ? fSlow90 + 1.15e+03f : 1.6e+03f)) : ((iSlow9) ? 1e+02f * fSlow12 + 1.6e+03f : 1.7e+03f)) : ((iSlow5) ? 1.7e+03f - 9e+02f * fSlow10 : 8e+02f)) : fSlow89))));
		float fSlow93 = 2.0f * fSlow36 + 3e+01f;
		float fSlow94 = ((fSlow0 != 2.0f) ? (((fSlow92 >= 1.3e+03f) & (fSlow36 >= 2e+02f)) ? fSlow92 - 0.00095238094f * (fSlow36 + -2e+02f) * (fSlow92 + -1.3e+03f) : ((fSlow92 <= fSlow93) ? fSlow93 : fSlow92)) : fSlow92);
		float fSlow95 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow94, 1.5676547f)));
		float fSlow96 = 2e+01f * fSlow7;
		float fSlow97 = ((iSlow6) ? 8e+01f - fSlow96 : 6e+01f);
		float fSlow98 = ((iSlow13) ? 9e+01f : ((iSlow11) ? 9e+01f - fSlow22 : 8e+01f));
		float fSlow99 = ((iSlow5) ? 9e+01f - fSlow64 : 8e+01f);
		float fSlow100 = 1e+01f * fSlow12;
		float fSlow101 = ((iSlow9) ? fSlow100 + 8e+01f : 9e+01f);
		float fSlow102 = ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? fSlow98 : fSlow101) : fSlow99) : fSlow97);
		float fSlow103 = ((iSlow1) ? ((iSlow17) ? fSlow102 : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 9e+01f : ((iSlow11) ? fSlow22 + 9e+01f : 1e+02f)) : ((iSlow9) ? 1e+02f - fSlow100 : 9e+01f)) : fSlow99) : fSlow97)) : ((iSlow2) ? fSlow102 : ((iSlow3) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 7e+01f : ((iSlow11) ? fSlow22 + 7e+01f : 8e+01f)) : fSlow101) : fSlow99) : 8e+01f) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? fSlow98 : ((iSlow9) ? fSlow80 + 8e+01f : 1e+02f)) : ((iSlow5) ? 1e+02f - fSlow59 : 8e+01f)) : fSlow97))));
		float fSlow104 = fSlow103 / fSlow94;
		float fSlow105 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow95 * (fSlow104 + fSlow95) + 1.0f));
		float fSlow106 = std::max<float>(std::fabs(fSlow104), 1.0f);
		float fSlow107 = fSlow106 * fSlow95;
		float fSlow108 = ((iSlow6) ? 0.316228f - 0.216228f * fSlow7 : 0.1f);
		float fSlow109 = ((iSlow13) ? 0.501187f : ((iSlow11) ? 0.501187f - 0.301661f * fSlow4 : 0.199526f));
		float fSlow110 = ((iSlow1) ? ((iSlow17) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? fSlow109 : ((iSlow9) ? 0.199526f - 0.021698f * fSlow12 : 0.177828f)) : ((iSlow5) ? 0.1384f * fSlow10 + 0.177828f : 0.316228f)) : fSlow108) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 0.501187f : ((iSlow11) ? 0.501187f - 0.401187f * fSlow4 : 0.1f)) : ((iSlow9) ? 0.151189f * fSlow12 + 0.1f : 0.251189f)) : ((iSlow5) ? 0.030649f * fSlow10 + 0.251189f : 0.281838f)) : ((iSlow6) ? 0.281838f - 0.123349f * fSlow7 : 0.158489f))) : ((iSlow2) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? fSlow109 : ((iSlow9) ? 0.199526f - 0.13643f * fSlow12 : 0.063096f)) : ((iSlow5) ? 0.253132f * fSlow10 + 0.063096f : 0.316228f)) : fSlow108) : ((iSlow3) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? fSlow86 : ((iSlow9) ? 0.251189f - 0.219566f * fSlow12 : 0.031623f)) : ((iSlow5) ? 0.250215f * fSlow10 + 0.031623f : 0.281838f)) : ((iSlow6) ? 0.281838f - 0.181838f * fSlow7 : 0.1f)) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 0.630957f : ((iSlow11) ? 0.630957f - 0.567861f * fSlow4 : 0.063096f)) : ((iSlow9) ? 0.036904f * fSlow12 + 0.063096f : 0.1f)) : ((iSlow5) ? 0.254813f * fSlow10 + 0.1f : 0.354813f)) : ((iSlow6) ? 0.354813f - 0.103624f * fSlow7 : 0.251189f)))));
		float fSlow111 = ((iSlow45) ? fSlow49 * fSlow110 : fSlow48 * fSlow110);
		float fSlow112 = ((iSlow6) ? 4.5e+02f - 125.0f * fSlow7 : 325.0f);
		float fSlow113 = ((iSlow6) ? 4e+02f - fSlow8 : 3.5e+02f);
		float fSlow114 = ((iSlow1) ? ((iSlow17) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 6.5e+02f : ((iSlow11) ? 6.5e+02f - 2.5e+02f * fSlow4 : 4e+02f)) : ((iSlow9) ? 4e+02f - 1.1e+02f * fSlow12 : 2.9e+02f)) : ((iSlow5) ? 1.1e+02f * fSlow10 + 2.9e+02f : 4e+02f)) : fSlow113) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 8e+02f : ((iSlow11) ? 8e+02f - fSlow90 : 3.5e+02f)) : ((iSlow9) ? 3.5e+02f - fSlow27 : 2.7e+02f)) : ((iSlow5) ? 1.8e+02f * fSlow10 + 2.7e+02f : 4.5e+02f)) : fSlow112)) : ((iSlow2) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 6.6e+02f : ((iSlow11) ? 6.6e+02f - 2.2e+02f * fSlow4 : 4.4e+02f)) : ((iSlow9) ? 4.4e+02f - fSlow91 : 2.7e+02f)) : ((iSlow5) ? 1.6e+02f * fSlow10 + 2.7e+02f : 4.3e+02f)) : ((iSlow6) ? 4.3e+02f - fSlow61 : 3.7e+02f)) : ((iSlow3) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 6e+02f : ((iSlow11) ? 6e+02f - fSlow52 : 4e+02f)) : ((iSlow9) ? 4e+02f - fSlow75 : 2.5e+02f)) : ((iSlow5) ? 1.5e+02f * fSlow10 + 2.5e+02f : 4e+02f)) : fSlow113) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 8e+02f : ((iSlow11) ? 8e+02f - 4e+02f * fSlow4 : 4e+02f)) : ((iSlow9) ? 4e+02f - fSlow56 : 3.5e+02f)) : ((iSlow5) ? fSlow54 + 3.5e+02f : 4.5e+02f)) : fSlow112))));
		float fSlow115 = ((fSlow114 <= fSlow36) ? fSlow36 : fSlow114);
		float fSlow116 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow115, 1.5676547f)));
		float fSlow117 = ((iSlow13) ? 8e+01f : ((iSlow11) ? 8e+01f - fSlow25 : 6e+01f));
		float fSlow118 = ((iSlow5) ? 6e+01f - fSlow59 : 4e+01f);
		float fSlow119 = ((iSlow9) ? 7e+01f - fSlow62 : 4e+01f);
		float fSlow120 = ((iSlow1) ? ((iSlow17) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 5e+01f : ((iSlow11) ? fSlow25 + 5e+01f : 7e+01f)) : fSlow119) : ((iSlow5) ? 3e+01f * fSlow10 + 4e+01f : 7e+01f)) : ((iSlow6) ? 7e+01f - 3e+01f * fSlow7 : 4e+01f)) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? fSlow117 : 6e+01f) : fSlow118) : ((iSlow6) ? fSlow63 + 4e+01f : 5e+01f))) : ((iSlow2) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 8e+01f : ((iSlow11) ? 8e+01f - fSlow22 : 7e+01f)) : fSlow119) : 4e+01f) : 4e+01f) : ((iSlow3) ? ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? ((iSlow13) ? 6e+01f : ((iSlow11) ? 6e+01f - fSlow25 : 4e+01f)) : ((iSlow9) ? fSlow80 + 4e+01f : 6e+01f)) : fSlow118) : 4e+01f) : ((iSlow5) ? ((iSlow9) ? ((iSlow11) ? fSlow117 : ((iSlow9) ? 6e+01f - fSlow100 : 5e+01f)) : ((iSlow5) ? fSlow59 + 5e+01f : 7e+01f)) : ((iSlow6) ? 7e+01f - fSlow96 : 5e+01f)))));
		float fSlow121 = fSlow120 / fSlow115;
		float fSlow122 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow116 * (fSlow121 + fSlow116) + 1.0f));
		float fSlow123 = std::max<float>(std::fabs(fSlow121), 1.0f);
		float fSlow124 = fSlow123 * fSlow116;
		float fSlow125 = ((iSlow45) ? fSlow49 : fSlow48);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow33;
			iRec3[0] = iSlow34 * (iRec3[1] + 1);
			fRec4[0] = fSlow35 + fRec4[1] * float(fVec0[1] >= fSlow33);
			int iTemp0 = iSlow41 + iRec6[1];
			int iTemp1 = iSlow42 + iRec5[1] + (iTemp0 >> 24);
			iRec5[0] = iTemp1 & 1073741823;
			iRec6[0] = iTemp0 & 16777215;
			int iRec7 = iTemp1;
			float fTemp2 = float(iRec7 & 1073741823);
			float fTemp3 = fSlow44 * (2.0f * ((iRec7 > 1073741823) ? fSlow43 * fTemp2 + 1.0f : 9.313226e-10f * fTemp2) + -1.0f - fSlow38) * std::max<float>(0.0f, std::min<float>(fConst4 * fRec4[0], std::max<float>(fConst5 * (fConst3 - fRec4[0]) + 1.0f, 0.9f)) * (1.0f - fConst2 * float(iRec3[0])));
			float fTemp4 = fRec0[1] + fSlow32 * (fTemp3 - (fSlow28 * fRec0[1] / fSlow19 + (fSlow32 * fRec0[1] + fRec1[1]) / fSlow31) / fSlow31) * fSlow30;
			fRec0[0] = 2.0f * fTemp4 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow32 * fTemp4) - fRec1[1];
			float fRec2 = fTemp4 * fSlow50 / fSlow31;
			float fTemp5 = fRec8[1] + fSlow69 * (fTemp3 - (fSlow65 * fRec8[1] / fSlow57 + (fSlow69 * fRec8[1] + fRec9[1]) / fSlow68) / fSlow68) * fSlow67;
			fRec8[0] = 2.0f * fTemp5 - fRec8[1];
			fRec9[0] = 2.0f * (fRec9[1] + fSlow69 * fTemp5) - fRec9[1];
			float fRec10 = fTemp5 * fSlow72 / fSlow68;
			float fTemp6 = fRec11[1] + fSlow85 * (fTemp3 - (fSlow81 * fRec11[1] / fSlow76 + (fSlow85 * fRec11[1] + fRec12[1]) / fSlow84) / fSlow84) * fSlow83;
			fRec11[0] = 2.0f * fTemp6 - fRec11[1];
			fRec12[0] = 2.0f * (fRec12[1] + fSlow85 * fTemp6) - fRec12[1];
			float fRec13 = fTemp6 * fSlow88 / fSlow84;
			float fTemp7 = fRec14[1] + fSlow107 * (fTemp3 - (fSlow103 * fRec14[1] / fSlow94 + (fSlow107 * fRec14[1] + fRec15[1]) / fSlow106) / fSlow106) * fSlow105;
			fRec14[0] = 2.0f * fTemp7 - fRec14[1];
			fRec15[0] = 2.0f * (fRec15[1] + fSlow107 * fTemp7) - fRec15[1];
			float fRec16 = fTemp7 * fSlow111 / fSlow106;
			float fTemp8 = fRec17[1] + fSlow124 * (fTemp3 - (fSlow120 * fRec17[1] / fSlow115 + (fSlow124 * fRec17[1] + fRec18[1]) / fSlow123) / fSlow123) * fSlow122;
			fRec17[0] = 2.0f * fTemp8 - fRec17[1];
			fRec18[0] = 2.0f * (fRec18[1] + fSlow124 * fTemp8) - fRec18[1];
			float fRec19 = fTemp8 * fSlow125 / fSlow123;
			output0[i0] = FAUSTFLOAT(0.5f * (fRec19 + fRec16 + fRec13 + fRec10 + fRec2));
			fVec0[1] = fVec0[0];
			iRec3[1] = iRec3[0];
			fRec4[1] = fRec4[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
		}
	}
};
dsp* makeFfi_formant_bp()    { return new Ffi_formant_bp(); }

class Ffi_turenasSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFfi_turenasSIG0() {
		return 0;
	}
	int getNumOutputsFfi_turenasSIG0() {
		return 1;
	}
	void instanceInitFfi_turenasSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFfi_turenasSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Ffi_turenasSIG0* newFfi_turenasSIG0() { return (Ffi_turenasSIG0*)new Ffi_turenasSIG0(); }
static void deleteFfi_turenasSIG0(Ffi_turenasSIG0* dsp) { delete dsp; }
static float ftbl0Ffi_turenasSIG0[65536];
class Ffi_turenas : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fButton0;
	float fVec2[2];
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fRec5[2];
	FAUSTFLOAT fHslider2;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider3;
 public:
	Ffi_turenas() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Ffi_turenasSIG0* sig0 = newFfi_turenasSIG0();
		sig0->instanceInitFfi_turenasSIG0(sample_rate);
		sig0->fillFfi_turenasSIG0(65536, ftbl0Ffi_turenasSIG0);
		deleteFfi_turenasSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.4f / fConst0;
		fConst2 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(3.0f);
		fHslider2 = FAUSTFLOAT(5.0f);
		fHslider3 = FAUSTFLOAT(0.8f);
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
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec1[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec2[l8] = 0;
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
	virtual Ffi_turenas* clone() {
		return new Ffi_turenas();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Bright", &fHslider2, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider1, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.0147f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst1 * fSlow0;
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = float(fButton0);
		float fSlow7 = float(fHslider1);
		int iSlow8 = std::fabs(fSlow7) < 1.1920929e-07f;
		float fSlow9 = ((iSlow8) ? 0.0f : std::exp(-(fConst2 / ((iSlow8) ? 1.0f : fSlow7))));
		float fSlow10 = 1.4f * float(fHslider2);
		float fSlow11 = fConst2 * fSlow0;
		float fSlow12 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow4 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow5 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			fVec2[0] = fSlow6;
			float fTemp2 = fSlow6 - fVec2[1];
			float fTemp3 = fTemp2 * float(fTemp2 > 0.0f);
			float fTemp4 = ((fTemp3 > fRec5[1]) ? 0.0f : fSlow9);
			fRec5[0] = fTemp3 * (1.0f - fTemp4) + fRec5[1] * fTemp4;
			float fTemp5 = fSlow11 * (fSlow10 * fRec5[0] * ftbl0Ffi_turenasSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))] + 1.0f);
			float fTemp6 = 1.0737418e+09f * (fTemp5 - std::rint(fTemp5));
			float fTemp7 = std::floor(fTemp6);
			int iTemp8 = iRec2[1] + int(16777216.0f * (fTemp6 - fTemp7));
			iRec1[0] = ((iTemp0) ? 0 : (iRec1[1] + int(fTemp7) + (iTemp8 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp8 & 16777215);
			output0[i0] = FAUSTFLOAT(fSlow12 * fRec5[0] * ftbl0Ffi_turenasSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))]);
			iVec1[1] = iVec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec2[1] = fVec2[0];
			fRec5[1] = fRec5[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
		}
	}
};
dsp* makeFfi_turenas()    { return new Ffi_turenas(); }

class Ffi_rissetSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFfi_rissetSIG0() {
		return 0;
	}
	int getNumOutputsFfi_rissetSIG0() {
		return 1;
	}
	void instanceInitFfi_rissetSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFfi_rissetSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Ffi_rissetSIG0* newFfi_rissetSIG0() { return (Ffi_rissetSIG0*)new Ffi_rissetSIG0(); }
static void deleteFfi_rissetSIG0(Ffi_rissetSIG0* dsp) { delete dsp; }
static float ftbl0Ffi_rissetSIG0[65536];
class Ffi_risset : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fButton0;
	float fVec2[2];
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fRec3[2];
	int iRec4[2];
	int iRec5[2];
	float fRec6[2];
	float fConst3;
	int iRec7[2];
	int iRec8[2];
	float fRec9[2];
	float fConst4;
	int iRec10[2];
	int iRec11[2];
	float fRec12[2];
	int iRec13[2];
	int iRec14[2];
	float fRec15[2];
	float fConst5;
	int iRec16[2];
	int iRec17[2];
	float fRec18[2];
	int iRec19[2];
	int iRec20[2];
	float fRec21[2];
	float fConst6;
	int iRec22[2];
	int iRec23[2];
	float fRec24[2];
	float fConst7;
	int iRec25[2];
	int iRec26[2];
	float fRec27[2];
	float fConst8;
	int iRec28[2];
	int iRec29[2];
	float fRec30[2];
	float fConst9;
	int iRec31[2];
	int iRec32[2];
	float fRec33[2];
	FAUSTFLOAT fHslider2;
 public:
	Ffi_risset() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Ffi_rissetSIG0* sig0 = newFfi_rissetSIG0();
		sig0->instanceInitFfi_rissetSIG0(sample_rate);
		sig0->fillFfi_rissetSIG0(65536, ftbl0Ffi_rissetSIG0);
		deleteFfi_rissetSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.88f / fConst0;
		fConst2 = 1.0f / fConst0;
		fConst3 = 0.85f / fConst0;
		fConst4 = 0.595f / fConst0;
		fConst5 = 0.46f / fConst0;
		fConst6 = 0.28f / fConst0;
		fConst7 = 2.035f / fConst0;
		fConst8 = 1.5f / fConst0;
		fConst9 = 1.37f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(4.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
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
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec4[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec5[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec6[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec7[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec8[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec9[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec10[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec11[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec12[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec13[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec14[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec15[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec16[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec17[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec18[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iRec19[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			iRec20[l23] = 0;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec21[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec22[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec23[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec24[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			iRec25[l28] = 0;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			iRec26[l29] = 0;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec27[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			iRec28[l31] = 0;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			iRec29[l32] = 0;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec30[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			iRec31[l34] = 0;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			iRec32[l35] = 0;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec33[l36] = 0.0f;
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
	virtual Ffi_risset* clone() {
		return new Ffi_risset();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider1, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0195f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst1 * fSlow0;
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = float(fButton0);
		float fSlow7 = float(fHslider1);
		float fSlow8 = 0.1f * fSlow7;
		int iSlow9 = std::fabs(fSlow8) < 1.1920929e-07f;
		float fSlow10 = ((iSlow9) ? 0.0f : std::exp(-(fConst2 / ((iSlow9) ? 1.0f : fSlow8))));
		float fSlow11 = fConst2 * fSlow0;
		float fSlow12 = 1.0737418e+09f * (fSlow11 - std::rint(fSlow11));
		float fSlow13 = std::floor(fSlow12);
		int iSlow14 = int(16777216.0f * (fSlow12 - fSlow13));
		int iSlow15 = int(fSlow13);
		float fSlow16 = 0.25f * fSlow7;
		int iSlow17 = std::fabs(fSlow16) < 1.1920929e-07f;
		float fSlow18 = ((iSlow17) ? 0.0f : std::exp(-(fConst2 / ((iSlow17) ? 1.0f : fSlow16))));
		float fSlow19 = fConst3 * fSlow0;
		float fSlow20 = 1.0737418e+09f * (fSlow19 - std::rint(fSlow19));
		float fSlow21 = std::floor(fSlow20);
		int iSlow22 = int(16777216.0f * (fSlow20 - fSlow21));
		int iSlow23 = int(fSlow21);
		float fSlow24 = 0.35f * fSlow7;
		int iSlow25 = std::fabs(fSlow24) < 1.1920929e-07f;
		float fSlow26 = ((iSlow25) ? 0.0f : std::exp(-(fConst2 / ((iSlow25) ? 1.0f : fSlow24))));
		float fSlow27 = fConst4 * fSlow0;
		float fSlow28 = 1.0737418e+09f * (fSlow27 - std::rint(fSlow27));
		float fSlow29 = std::floor(fSlow28);
		int iSlow30 = int(16777216.0f * (fSlow28 - fSlow29));
		int iSlow31 = int(fSlow29);
		float fSlow32 = 0.325f * fSlow7;
		int iSlow33 = std::fabs(fSlow32) < 1.1920929e-07f;
		float fSlow34 = ((iSlow33) ? 0.0f : std::exp(-(fConst2 / ((iSlow33) ? 1.0f : fSlow32))));
		float fSlow35 = fConst2 * (0.46f * fSlow0 + 1.7f);
		float fSlow36 = 1.0737418e+09f * (fSlow35 - std::rint(fSlow35));
		float fSlow37 = std::floor(fSlow36);
		int iSlow38 = int(16777216.0f * (fSlow36 - fSlow37));
		int iSlow39 = int(fSlow37);
		float fSlow40 = 0.55f * fSlow7;
		int iSlow41 = std::fabs(fSlow40) < 1.1920929e-07f;
		float fSlow42 = ((iSlow41) ? 0.0f : std::exp(-(fConst2 / ((iSlow41) ? 1.0f : fSlow40))));
		float fSlow43 = fConst5 * fSlow0;
		float fSlow44 = 1.0737418e+09f * (fSlow43 - std::rint(fSlow43));
		float fSlow45 = std::floor(fSlow44);
		int iSlow46 = int(16777216.0f * (fSlow44 - fSlow45));
		int iSlow47 = int(fSlow45);
		float fSlow48 = 0.65f * fSlow7;
		int iSlow49 = std::fabs(fSlow48) < 1.1920929e-07f;
		float fSlow50 = ((iSlow49) ? 0.0f : std::exp(-(fConst2 / ((iSlow49) ? 1.0f : fSlow48))));
		float fSlow51 = fConst2 * (0.28f * fSlow0 + 1.0f);
		float fSlow52 = 1.0737418e+09f * (fSlow51 - std::rint(fSlow51));
		float fSlow53 = std::floor(fSlow52);
		int iSlow54 = int(16777216.0f * (fSlow52 - fSlow53));
		int iSlow55 = int(fSlow53);
		float fSlow56 = 0.9f * fSlow7;
		int iSlow57 = std::fabs(fSlow56) < 1.1920929e-07f;
		float fSlow58 = ((iSlow57) ? 0.0f : std::exp(-(fConst2 / ((iSlow57) ? 1.0f : fSlow56))));
		float fSlow59 = fConst6 * fSlow0;
		float fSlow60 = 1.0737418e+09f * (fSlow59 - std::rint(fSlow59));
		float fSlow61 = std::floor(fSlow60);
		int iSlow62 = int(16777216.0f * (fSlow60 - fSlow61));
		int iSlow63 = int(fSlow61);
		int iSlow64 = std::fabs(fSlow7) < 1.1920929e-07f;
		float fSlow65 = ((iSlow64) ? 0.0f : std::exp(-(fConst2 / ((iSlow64) ? 1.0f : fSlow7))));
		float fSlow66 = fConst7 * fSlow0;
		float fSlow67 = 1.0737418e+09f * (fSlow66 - std::rint(fSlow66));
		float fSlow68 = std::floor(fSlow67);
		int iSlow69 = int(16777216.0f * (fSlow67 - fSlow68));
		int iSlow70 = int(fSlow68);
		float fSlow71 = 0.075f * fSlow7;
		int iSlow72 = std::fabs(fSlow71) < 1.1920929e-07f;
		float fSlow73 = ((iSlow72) ? 0.0f : std::exp(-(fConst2 / ((iSlow72) ? 1.0f : fSlow71))));
		float fSlow74 = fConst8 * fSlow0;
		float fSlow75 = 1.0737418e+09f * (fSlow74 - std::rint(fSlow74));
		float fSlow76 = std::floor(fSlow75);
		int iSlow77 = int(16777216.0f * (fSlow75 - fSlow76));
		int iSlow78 = int(fSlow76);
		float fSlow79 = 0.15f * fSlow7;
		int iSlow80 = std::fabs(fSlow79) < 1.1920929e-07f;
		float fSlow81 = ((iSlow80) ? 0.0f : std::exp(-(fConst2 / ((iSlow80) ? 1.0f : fSlow79))));
		float fSlow82 = fConst9 * fSlow0;
		float fSlow83 = 1.0737418e+09f * (fSlow82 - std::rint(fSlow82));
		float fSlow84 = std::floor(fSlow83);
		int iSlow85 = int(16777216.0f * (fSlow83 - fSlow84));
		int iSlow86 = int(fSlow84);
		float fSlow87 = 0.2f * fSlow7;
		int iSlow88 = std::fabs(fSlow87) < 1.1920929e-07f;
		float fSlow89 = ((iSlow88) ? 0.0f : std::exp(-(fConst2 / ((iSlow88) ? 1.0f : fSlow87))));
		float fSlow90 = 0.16f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow4 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow5 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			fVec2[0] = fSlow6;
			float fTemp2 = fSlow6 - fVec2[1];
			float fTemp3 = fTemp2 * float(fTemp2 > 0.0f);
			float fTemp4 = ((fTemp3 > fRec3[1]) ? 0.0f : fSlow10);
			fRec3[0] = fTemp3 * (1.0f - fTemp4) + fRec3[1] * fTemp4;
			int iTemp5 = iSlow14 + iRec5[1];
			iRec4[0] = ((iTemp0) ? 0 : (iSlow15 + iRec4[1] + (iTemp5 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp0) ? 0 : iTemp5 & 16777215);
			float fTemp6 = ((fTemp3 > fRec6[1]) ? 0.0f : fSlow18);
			fRec6[0] = fTemp3 * (1.0f - fTemp6) + fRec6[1] * fTemp6;
			int iTemp7 = iSlow22 + iRec8[1];
			iRec7[0] = ((iTemp0) ? 0 : (iSlow23 + iRec7[1] + (iTemp7 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp0) ? 0 : iTemp7 & 16777215);
			float fTemp8 = ((fTemp3 > fRec9[1]) ? 0.0f : fSlow26);
			fRec9[0] = fTemp3 * (1.0f - fTemp8) + fRec9[1] * fTemp8;
			int iTemp9 = iSlow30 + iRec11[1];
			iRec10[0] = ((iTemp0) ? 0 : (iSlow31 + iRec10[1] + (iTemp9 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp0) ? 0 : iTemp9 & 16777215);
			float fTemp10 = ((fTemp3 > fRec12[1]) ? 0.0f : fSlow34);
			fRec12[0] = fTemp3 * (1.0f - fTemp10) + fRec12[1] * fTemp10;
			int iTemp11 = iSlow38 + iRec14[1];
			iRec13[0] = ((iTemp0) ? 0 : (iSlow39 + iRec13[1] + (iTemp11 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp0) ? 0 : iTemp11 & 16777215);
			float fTemp12 = ((fTemp3 > fRec15[1]) ? 0.0f : fSlow42);
			fRec15[0] = fTemp3 * (1.0f - fTemp12) + fRec15[1] * fTemp12;
			int iTemp13 = iSlow46 + iRec17[1];
			iRec16[0] = ((iTemp0) ? 0 : (iSlow47 + iRec16[1] + (iTemp13 >> 24)) & 1073741823);
			iRec17[0] = ((iTemp0) ? 0 : iTemp13 & 16777215);
			float fTemp14 = ((fTemp3 > fRec18[1]) ? 0.0f : fSlow50);
			fRec18[0] = fTemp3 * (1.0f - fTemp14) + fRec18[1] * fTemp14;
			int iTemp15 = iSlow54 + iRec20[1];
			iRec19[0] = ((iTemp0) ? 0 : (iSlow55 + iRec19[1] + (iTemp15 >> 24)) & 1073741823);
			iRec20[0] = ((iTemp0) ? 0 : iTemp15 & 16777215);
			float fTemp16 = ((fTemp3 > fRec21[1]) ? 0.0f : fSlow58);
			fRec21[0] = fTemp3 * (1.0f - fTemp16) + fRec21[1] * fTemp16;
			int iTemp17 = iSlow62 + iRec23[1];
			iRec22[0] = ((iTemp0) ? 0 : (iSlow63 + iRec22[1] + (iTemp17 >> 24)) & 1073741823);
			iRec23[0] = ((iTemp0) ? 0 : iTemp17 & 16777215);
			float fTemp18 = ((fTemp3 > fRec24[1]) ? 0.0f : fSlow65);
			fRec24[0] = fTemp3 * (1.0f - fTemp18) + fRec24[1] * fTemp18;
			int iTemp19 = iSlow69 + iRec26[1];
			iRec25[0] = ((iTemp0) ? 0 : (iSlow70 + iRec25[1] + (iTemp19 >> 24)) & 1073741823);
			iRec26[0] = ((iTemp0) ? 0 : iTemp19 & 16777215);
			float fTemp20 = ((fTemp3 > fRec27[1]) ? 0.0f : fSlow73);
			fRec27[0] = fTemp3 * (1.0f - fTemp20) + fRec27[1] * fTemp20;
			int iTemp21 = iSlow77 + iRec29[1];
			iRec28[0] = ((iTemp0) ? 0 : (iSlow78 + iRec28[1] + (iTemp21 >> 24)) & 1073741823);
			iRec29[0] = ((iTemp0) ? 0 : iTemp21 & 16777215);
			float fTemp22 = ((fTemp3 > fRec30[1]) ? 0.0f : fSlow81);
			fRec30[0] = fTemp3 * (1.0f - fTemp22) + fRec30[1] * fTemp22;
			int iTemp23 = iSlow85 + iRec32[1];
			iRec31[0] = ((iTemp0) ? 0 : (iSlow86 + iRec31[1] + (iTemp23 >> 24)) & 1073741823);
			iRec32[0] = ((iTemp0) ? 0 : iTemp23 & 16777215);
			float fTemp24 = ((fTemp3 > fRec33[1]) ? 0.0f : fSlow89);
			fRec33[0] = fTemp3 * (1.0f - fTemp24) + fRec33[1] * fTemp24;
			output0[i0] = FAUSTFLOAT(fSlow90 * (1.33f * (fRec33[0] * ftbl0Ffi_rissetSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec31[0] >> 6)), 65535))] + fRec30[0] * ftbl0Ffi_rissetSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec28[0] >> 6)), 65535))] + fRec27[0] * ftbl0Ffi_rissetSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec25[0] >> 6)), 65535))]) + fRec24[0] * ftbl0Ffi_rissetSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec22[0] >> 6)), 65535))] + 0.67f * fRec21[0] * ftbl0Ffi_rissetSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec19[0] >> 6)), 65535))] + fRec18[0] * ftbl0Ffi_rissetSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec16[0] >> 6)), 65535))] + 1.8f * fRec15[0] * ftbl0Ffi_rissetSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec13[0] >> 6)), 65535))] + 2.67f * fRec12[0] * ftbl0Ffi_rissetSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec10[0] >> 6)), 65535))] + 1.67f * fRec9[0] * ftbl0Ffi_rissetSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec7[0] >> 6)), 65535))] + 1.46f * fRec6[0] * ftbl0Ffi_rissetSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec4[0] >> 6)), 65535))] + fRec3[0] * ftbl0Ffi_rissetSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))]));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fVec2[1] = fVec2[0];
			fRec3[1] = fRec3[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			fRec6[1] = fRec6[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			fRec9[1] = fRec9[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			fRec12[1] = fRec12[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			fRec15[1] = fRec15[0];
			iRec16[1] = iRec16[0];
			iRec17[1] = iRec17[0];
			fRec18[1] = fRec18[0];
			iRec19[1] = iRec19[0];
			iRec20[1] = iRec20[0];
			fRec21[1] = fRec21[0];
			iRec22[1] = iRec22[0];
			iRec23[1] = iRec23[0];
			fRec24[1] = fRec24[0];
			iRec25[1] = iRec25[0];
			iRec26[1] = iRec26[0];
			fRec27[1] = fRec27[0];
			iRec28[1] = iRec28[0];
			iRec29[1] = iRec29[0];
			fRec30[1] = fRec30[0];
			iRec31[1] = iRec31[0];
			iRec32[1] = iRec32[0];
			fRec33[1] = fRec33[0];
		}
	}
};
dsp* makeFfi_risset()    { return new Ffi_risset(); }

class Ffi_ks : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int IOTA0;
	float fRec7[2048];
	int fSampleRate;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	FAUSTFLOAT fHslider2;
	float fVec1[2048];
	float fRec3[2];
	float fRec0[3];
	float fRec1[3];
 public:
	Ffi_ks() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 0.00882353f * fConst0 + 4.0f;
		fConst2 = 2.21e+03f / fConst0;
		fConst3 = 0.0014705883f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.2f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2048; l0 = l0 + 1) {
			fRec7[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2048; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 3; l4 = l4 + 1) {
			fRec0[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 3; l5 = l5 + 1) {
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
	virtual Ffi_ks* clone() {
		return new Ffi_ks();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Damping", &fHslider0, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0009f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = 0.5f * (0.2f * (1.0f - float(fHslider0)) + 0.8f);
		float fSlow1 = fConst3 * (3.4e+02f / float(fHslider1) - fConst2);
		float fSlow2 = fSlow1 + -1.499995f;
		int iSlow3 = int(std::min<float>(fConst1, std::max<float>(-4.0f, fSlow2)));
		int iSlow4 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow3 + 4)))) + 1;
		float fSlow5 = std::floor(fSlow2);
		float fSlow6 = fSlow1 + (-3.0f - fSlow5);
		float fSlow7 = fSlow1 + (-2.0f - fSlow5);
		float fSlow8 = fSlow1 + (-1.0f - fSlow5);
		float fSlow9 = fSlow1 - fSlow5;
		float fSlow10 = fSlow9 * fSlow8;
		float fSlow11 = fSlow10 * fSlow7;
		float fSlow12 = 0.041666668f * fSlow11 * fSlow6;
		int iSlow13 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow3 + 3)))) + 1;
		float fSlow14 = 0.16666667f * fSlow11;
		int iSlow15 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow3 + 2)))) + 1;
		float fSlow16 = 0.25f * fSlow10;
		int iSlow17 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow3 + 1)))) + 1;
		float fSlow18 = 0.16666667f * fSlow9;
		int iSlow19 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow3)))) + 1;
		float fSlow20 = 0.041666668f * fSlow8;
		float fSlow21 = fSlow1 + (-4.0f - fSlow5);
		float fSlow22 = float(fButton0);
		float fSlow23 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow0 * (fRec1[1] + fRec1[2]);
			fRec7[IOTA0 & 2047] = fTemp0;
			float fRec8 = fSlow21 * (fSlow6 * (fSlow7 * (fSlow20 * fRec7[(IOTA0 - iSlow19) & 2047] - fSlow18 * fRec7[(IOTA0 - iSlow17) & 2047]) + fSlow16 * fRec7[(IOTA0 - iSlow15) & 2047]) - fSlow14 * fRec7[(IOTA0 - iSlow13) & 2047]) + fSlow12 * fRec7[(IOTA0 - iSlow4) & 2047];
			fVec0[0] = fSlow22;
			float fTemp1 = fSlow22 - fVec0[1];
			float fTemp2 = fSlow23 * fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = fRec0[2] + fTemp2;
			fVec1[IOTA0 & 2047] = fTemp3;
			float fTemp4 = fSlow12 * fVec1[(IOTA0 - iSlow4) & 2047];
			float fTemp5 = fSlow21 * (fSlow6 * (fSlow7 * (fSlow20 * fVec1[(IOTA0 - iSlow19) & 2047] - fSlow18 * fVec1[(IOTA0 - iSlow17) & 2047]) + fSlow16 * fVec1[(IOTA0 - iSlow15) & 2047]) - fSlow14 * fVec1[(IOTA0 - iSlow13) & 2047]);
			float fRec9 = fTemp5 + fTemp4;
			float fRec10 = fTemp4 + fTemp0 + fTemp5;
			fRec3[0] = fRec8;
			float fRec4 = fTemp2 + fRec3[1];
			float fRec5 = fRec9;
			float fRec6 = fRec10;
			fRec0[0] = fRec4;
			fRec1[0] = fRec5;
			float fRec2 = fRec6;
			output0[i0] = FAUSTFLOAT(1.5f * fRec2);
			IOTA0 = IOTA0 + 1;
			fVec0[1] = fVec0[0];
			fRec3[1] = fRec3[0];
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFfi_ks()    { return new Ffi_ks(); }
