// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

static float Ffl_moogvcf_faustpower2_f(float value) {
	return value * value;
}
class Ffl_moogvcf : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	float fRec5[2];
	float fRec3[2];
	float fRec2[2];
	float fRec0[2];
	float fRec11[2];
	float fRec9[2];
	float fRec8[2];
	float fRec6[2];
 public:
	Ffl_moogvcf() {}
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
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(1.2e+03f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec5[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec3[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec11[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec9[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec8[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec6[l7] = 0.0f;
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
	virtual Ffl_moogvcf* clone() {
		return new Ffl_moogvcf();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider1, FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.96f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 1.99998f * fSlow0;
		float fSlow2 = Ffl_moogvcf_faustpower2_f(1.4141995f * fSlow0);
		float fSlow3 = fSlow2 + (1.0f - fSlow1);
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * std::max<float>(float(fHslider1), 2e+01f), 1.5676547f)));
		float fSlow5 = Ffl_moogvcf_faustpower2_f(fSlow4);
		float fSlow6 = fSlow5 * fSlow3;
		float fSlow7 = fSlow6 + 1.0f;
		float fSlow8 = std::max<float>(-0.9999999f, std::min<float>(0.9999999f, (fSlow6 + -1.0f) / fSlow7));
		float fSlow9 = 2.0f - fSlow1;
		float fSlow10 = fSlow4 * fSlow3;
		float fSlow11 = fSlow4 * (fSlow10 + fSlow9) + 1.0f;
		float fSlow12 = std::max<float>(-0.9999999f, std::min<float>(0.9999999f, (1.0f - fSlow4 * (fSlow9 - fSlow10)) / fSlow11));
		float fSlow13 = fSlow1 + fSlow2 + 1.0f;
		float fSlow14 = fSlow13 * fSlow5;
		float fSlow15 = fSlow14 + 1.0f;
		float fSlow16 = std::max<float>(-0.9999999f, std::min<float>(0.9999999f, (fSlow14 + -1.0f) / fSlow15));
		float fSlow17 = fSlow1 + 2.0f;
		float fSlow18 = fSlow13 * fSlow4;
		float fSlow19 = fSlow4 * (fSlow18 + fSlow17) + 1.0f;
		float fSlow20 = fSlow4 * (fSlow18 - fSlow17);
		float fSlow21 = std::max<float>(-0.9999999f, std::min<float>(0.9999999f, (fSlow20 + 1.0f) / fSlow19));
		float fSlow22 = fSlow4 * fSlow17;
		float fSlow23 = std::sqrt(std::max<float>(0.0f, fSlow22 * fSlow15));
		float fSlow24 = std::max<float>(0.00048828122f, 2.0f * (fSlow23 / fSlow19));
		float fSlow25 = std::max<float>(0.00048828122f, 2.0f * (std::sqrt(std::max<float>(0.0f, fSlow14)) / fSlow15));
		float fSlow26 = 4.0f * ((1.0f - fSlow20) / (fSlow19 * fSlow15 * fSlow24 * fSlow25));
		float fSlow27 = fSlow22 + 2.0f;
		float fSlow28 = 2.0f * (fSlow27 / (fSlow19 * fSlow24));
		float fSlow29 = fSlow4 * fSlow9;
		float fSlow30 = std::max<float>(0.00048828122f, 2.0f * (std::sqrt(std::max<float>(0.0f, fSlow29 * fSlow7)) / fSlow11));
		float fSlow31 = fSlow5 * fSlow30 / fSlow19;
		float fSlow32 = std::max<float>(0.00048828122f, 2.0f * (std::sqrt(std::max<float>(0.0f, fSlow6)) / fSlow7));
		float fSlow33 = fSlow4 * (2.0f - (fSlow1 + fSlow10));
		float fSlow34 = 4.0f * ((fSlow33 + 1.0f) / (fSlow7 * fSlow32));
		float fSlow35 = 2.0f * (fSlow29 + 2.0f);
		float fSlow36 = 1.0f / (fSlow11 * fSlow30);
		float fSlow37 = fSlow4 * (fSlow18 + (-2.0f - fSlow1));
		float fSlow38 = 4.0f * ((1.0f - fSlow37) / (fSlow15 * fSlow25));
		float fSlow39 = 2.0f * fSlow27;
		float fSlow40 = fSlow4 * (fSlow1 + fSlow18 + 2.0f) + 1.0f;
		float fSlow41 = std::max<float>(0.00048828122f, 2.0f * (fSlow23 / fSlow40));
		float fSlow42 = 1.0f / (fSlow40 * fSlow41);
		float fSlow43 = std::max<float>(-0.9999999f, std::min<float>(0.9999999f, (fSlow37 + 1.0f) / fSlow40));
		float fSlow44 = fSlow5 * std::max<float>(-0.9999999f, std::min<float>(0.9999999f, (1.0f - fSlow33) / fSlow11)) / fSlow40;
		float fSlow45 = fSlow5 / fSlow11;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fSlow24 * fTemp0 - fSlow21 * fRec3[1];
			fRec5[0] = fSlow25 * fTemp1 - fSlow16 * fRec5[1];
			fRec3[0] = fSlow16 * fTemp1 + fSlow25 * fRec5[1];
			float fRec4 = fRec5[0];
			float fTemp2 = fSlow31 * (fSlow21 * fTemp0 + fSlow24 * fRec3[1] + fSlow28 * fRec3[0] + fSlow26 * fRec4) - fSlow12 * fRec0[1];
			fRec2[0] = fSlow32 * fTemp2 - fSlow8 * fRec2[1];
			fRec0[0] = fSlow8 * fTemp2 + fSlow32 * fRec2[1];
			float fRec1 = fRec2[0];
			output0[i0] = FAUSTFLOAT(fSlow45 * (fSlow30 * fRec0[1] + fSlow44 * (fSlow43 * fTemp0 + fSlow41 * fRec3[1] + fSlow42 * (fSlow39 * fRec3[0] + fSlow38 * fRec4)) + fSlow36 * (fSlow35 * fRec0[0] + fSlow34 * fRec1)));
			float fTemp3 = float(input1[i0]);
			float fTemp4 = fSlow24 * fTemp3 - fSlow21 * fRec9[1];
			fRec11[0] = fSlow25 * fTemp4 - fSlow16 * fRec11[1];
			fRec9[0] = fSlow16 * fTemp4 + fSlow25 * fRec11[1];
			float fRec10 = fRec11[0];
			float fTemp5 = fSlow31 * (fSlow21 * fTemp3 + fSlow24 * fRec9[1] + fSlow28 * fRec9[0] + fSlow26 * fRec10) - fSlow12 * fRec6[1];
			fRec8[0] = fSlow32 * fTemp5 - fSlow8 * fRec8[1];
			fRec6[0] = fSlow8 * fTemp5 + fSlow32 * fRec8[1];
			float fRec7 = fRec8[0];
			output1[i0] = FAUSTFLOAT(fSlow45 * (fSlow30 * fRec6[1] + fSlow44 * (fSlow43 * fTemp3 + fSlow41 * fRec9[1] + fSlow42 * (fSlow38 * fRec10 + fSlow39 * fRec9[0])) + fSlow36 * (fSlow35 * fRec6[0] + fSlow34 * fRec7)));
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec11[1] = fRec11[0];
			fRec9[1] = fRec9[0];
			fRec8[1] = fRec8[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFfl_moogvcf()    { return new Ffl_moogvcf(); }

static float Ffl_moogladder_faustpower4_f(float value) {
	return value * value * value * value;
}
class Ffl_moogladder : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	float fRec0[2];
	float fRec1[2];
	float fRec2[2];
	float fRec3[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
 public:
	Ffl_moogladder() {}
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
		fHslider0 = FAUSTFLOAT(0.55f);
		fHslider1 = FAUSTFLOAT(5.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec6[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec7[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec8[l7] = 0.0f;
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
	virtual Ffl_moogladder* clone() {
		return new Ffl_moogladder();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider0, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.00088f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider1, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0193f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(fConst0 * std::pow(1e+01f, 3.0f * float(fHslider0) + 1.0f));
		float fSlow1 = fSlow0 + 1.0f;
		float fSlow2 = fSlow0 / fSlow1;
		float fSlow3 = float(fHslider1) + -0.70710677f;
		float fSlow4 = 0.1646572f * fSlow3 * (1.0f - fSlow2);
		float fSlow5 = 1.0f / (0.1646572f * (Ffl_moogladder_faustpower4_f(fSlow0) * fSlow3 / Ffl_moogladder_faustpower4_f(fSlow1)) + 1.0f);
		float fSlow6 = 2.0f * fSlow2;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow5 * (float(input0[i0]) - fSlow4 * (fRec3[1] + fSlow2 * (fRec2[1] + fSlow2 * (fRec1[1] + fSlow2 * fRec0[1])))) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow6 * fTemp0;
			float fTemp1 = fRec0[1] + fSlow2 * fTemp0 - fRec1[1];
			fRec1[0] = fRec1[1] + fSlow6 * fTemp1;
			float fTemp2 = fRec1[1] + fSlow2 * fTemp1 - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow6 * fTemp2;
			float fTemp3 = fRec2[1] + fSlow2 * fTemp2 - fRec3[1];
			fRec3[0] = fRec3[1] + fSlow6 * fTemp3;
			float fRec4 = fRec3[1] + fSlow2 * fTemp3;
			output0[i0] = FAUSTFLOAT(fRec4);
			float fTemp4 = fSlow5 * (float(input1[i0]) - fSlow4 * (fRec8[1] + fSlow2 * (fRec7[1] + fSlow2 * (fRec6[1] + fSlow2 * fRec5[1])))) - fRec5[1];
			fRec5[0] = fRec5[1] + fSlow6 * fTemp4;
			float fTemp5 = fRec5[1] + fSlow2 * fTemp4 - fRec6[1];
			fRec6[0] = fRec6[1] + fSlow6 * fTemp5;
			float fTemp6 = fRec6[1] + fSlow2 * fTemp5 - fRec7[1];
			fRec7[0] = fRec7[1] + fSlow6 * fTemp6;
			float fTemp7 = fRec7[1] + fSlow2 * fTemp6 - fRec8[1];
			fRec8[0] = fRec8[1] + fSlow6 * fTemp7;
			float fRec9 = fRec8[1] + fSlow2 * fTemp7;
			output1[i0] = FAUSTFLOAT(fRec9);
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
		}
	}
};
dsp* makeFfl_moogladder()    { return new Ffl_moogladder(); }

static float Ffl_halfladder_faustpower2_f(float value) {
	return value * value;
}
class Ffl_halfladder : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	float fRec0[2];
	float fRec1[2];
	float fRec2[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
 public:
	Ffl_halfladder() {}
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
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(5.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec4[l3] = 0.0f;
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
	virtual Ffl_halfladder* clone() {
		return new Ffl_halfladder();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.00088f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider1, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0193f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(fConst0 * std::pow(1e+01f, 3.0f * float(fHslider0) + 1.0f));
		float fSlow1 = fSlow0 + 1.0f;
		float fSlow2 = fSlow0 / fSlow1;
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = fSlow3 + -1.0f;
		float fSlow5 = 0.0823286f * (fSlow0 * fSlow4 / fSlow1);
		float fSlow6 = 0.0823286f * fSlow4;
		float fSlow7 = float(fHslider1) + -0.70710677f;
		float fSlow8 = fSlow7 / fSlow1;
		float fSlow9 = 1.0f / (0.0823286f * (Ffl_halfladder_faustpower2_f(fSlow0) * fSlow7 * fSlow4 / Ffl_halfladder_faustpower2_f(fSlow1)) + 1.0f);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow9 * (float(input0[i0]) - fSlow8 * (0.1646572f * fRec0[1] + fSlow6 * fRec1[1] + fSlow5 * fRec2[1])) - fRec2[1];
			float fTemp1 = fRec2[1] + fSlow2 * fTemp0 - fRec1[1];
			float fTemp2 = fRec1[1] + fSlow2 * fTemp1;
			float fTemp3 = fTemp2 - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow3 * fTemp3;
			fRec1[0] = fRec1[1] + fSlow3 * fTemp1;
			fRec2[0] = fRec2[1] + fSlow3 * fTemp0;
			float fRec3 = 2.0f * (fRec0[1] + fSlow2 * fTemp3) - fTemp2;
			output0[i0] = FAUSTFLOAT(fRec3);
			float fTemp4 = fSlow9 * (float(input1[i0]) - fSlow8 * (0.1646572f * fRec4[1] + fSlow6 * fRec5[1] + fSlow5 * fRec6[1])) - fRec6[1];
			float fTemp5 = fRec6[1] + fSlow2 * fTemp4 - fRec5[1];
			float fTemp6 = fRec5[1] + fSlow2 * fTemp5;
			float fTemp7 = fTemp6 - fRec4[1];
			fRec4[0] = fRec4[1] + fSlow3 * fTemp7;
			fRec5[0] = fRec5[1] + fSlow3 * fTemp5;
			fRec6[0] = fRec6[1] + fSlow3 * fTemp4;
			float fRec7 = 2.0f * (fRec4[1] + fSlow2 * fTemp7) - fTemp6;
			output1[i0] = FAUSTFLOAT(fRec7);
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFfl_halfladder()    { return new Ffl_halfladder(); }

static float Ffl_diode_faustpower3_f(float value) {
	return value * value * value;
}
static float Ffl_diode_faustpower2_f(float value) {
	return value * value;
}
static float Ffl_diode_faustpower4_f(float value) {
	return value * value * value * value;
}
class Ffl_diode : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fRec0[2];
	float fRec1[2];
	float fRec2[2];
	float fRec3[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
 public:
	Ffl_diode() {}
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
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(8.0f);
		fHslider2 = FAUSTFLOAT(6.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec6[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec7[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec8[l7] = 0.0f;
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
	virtual Ffl_diode* clone() {
		return new Ffl_diode();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider2, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00093f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider1, FAUSTFLOAT(8.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0193f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::tan(fConst0 * std::pow(1e+01f, 3.0f * fSlow0 + 1.0f));
		float fSlow2 = fSlow1 + 1.0f;
		float fSlow3 = fSlow1 / fSlow2;
		float fSlow4 = 0.5f * fSlow3;
		float fSlow5 = fSlow1 * (1.0f - 0.25f * fSlow3) + 1.0f;
		float fSlow6 = fSlow1 / fSlow5;
		float fSlow7 = 0.5f * fSlow6;
		float fSlow8 = 1.0f / fSlow2;
		float fSlow9 = fSlow1 * (1.0f - 0.25f * fSlow6) + 1.0f;
		float fSlow10 = fSlow1 / fSlow9;
		float fSlow11 = 0.5f * fSlow10;
		float fSlow12 = 1.0f / fSlow5;
		float fSlow13 = fSlow1 * (1.0f - fSlow11) + 1.0f;
		float fSlow14 = 0.5f * (fSlow1 / fSlow13);
		float fSlow15 = 1.0f / fSlow9;
		float fSlow16 = fSlow5 * fSlow9;
		float fSlow17 = 0.0051455377f * (Ffl_diode_faustpower3_f(fSlow1) / (fSlow16 * fSlow13));
		float fSlow18 = 0.02058215f * fSlow10;
		float fSlow19 = 0.02058215f * fSlow6;
		float fSlow20 = float(fHslider1) + -0.70710677f;
		float fSlow21 = 17.0f - 9.7f * std::pow(fSlow0, 1e+01f);
		float fSlow22 = fSlow21 * fSlow20 / fSlow2;
		float fSlow23 = 1e+02f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow24 = fSlow2 * fSlow5;
		float fSlow25 = Ffl_diode_faustpower2_f(fSlow1);
		float fSlow26 = (0.5f * (fSlow25 / (fSlow9 * fSlow13)) + 1.0f) / (0.0051455377f * (Ffl_diode_faustpower4_f(fSlow1) * fSlow21 * fSlow20 / (fSlow24 * fSlow9 * fSlow13)) + 1.0f);
		float fSlow27 = 0.25f * (fSlow25 / fSlow16) + 1.0f;
		float fSlow28 = 0.25f * (fSlow25 / fSlow24) + 1.0f;
		float fSlow29 = 2.0f * fSlow3;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow4 * fRec0[1] + fRec1[1];
			float fTemp1 = fSlow7 * fTemp0;
			float fTemp2 = fTemp1 + fRec2[1];
			float fTemp3 = fSlow10 * fTemp2 + fRec3[1];
			float fTemp4 = std::max<float>(-1.0f, std::min<float>(1.0f, fSlow23 * float(input0[i0])));
			float fTemp5 = fSlow26 * (1.5f * fTemp4 * (1.0f - 0.33333334f * Ffl_diode_faustpower2_f(fTemp4)) - fSlow22 * (0.0411643f * fRec0[1] + fSlow19 * fTemp0 + fSlow18 * fTemp2 + fSlow17 * fTemp3)) + fSlow15 * (fTemp2 + fSlow14 * fTemp3) - fRec3[1];
			float fTemp6 = 0.5f * (fSlow27 * (fRec3[1] + fSlow3 * fTemp5) + fSlow12 * (fTemp0 + fSlow11 * fTemp2)) - fRec2[1];
			float fTemp7 = 0.5f * (fSlow28 * (fRec2[1] + fSlow3 * fTemp6) + fSlow8 * (fRec0[1] + fTemp1)) - fRec1[1];
			float fTemp8 = 0.5f * (fRec1[1] + fSlow3 * fTemp7) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow29 * fTemp8;
			fRec1[0] = fRec1[1] + fSlow29 * fTemp7;
			fRec2[0] = fRec2[1] + fSlow29 * fTemp6;
			fRec3[0] = fRec3[1] + fSlow29 * fTemp5;
			float fRec4 = fRec0[1] + fSlow3 * fTemp8;
			output0[i0] = FAUSTFLOAT(fRec4);
			float fTemp9 = fSlow4 * fRec5[1] + fRec6[1];
			float fTemp10 = fSlow7 * fTemp9;
			float fTemp11 = fTemp10 + fRec7[1];
			float fTemp12 = fSlow10 * fTemp11 + fRec8[1];
			float fTemp13 = std::max<float>(-1.0f, std::min<float>(1.0f, fSlow23 * float(input1[i0])));
			float fTemp14 = fSlow26 * (1.5f * fTemp13 * (1.0f - 0.33333334f * Ffl_diode_faustpower2_f(fTemp13)) - fSlow22 * (0.0411643f * fRec5[1] + fSlow19 * fTemp9 + fSlow18 * fTemp11 + fSlow17 * fTemp12)) + fSlow15 * (fTemp11 + fSlow14 * fTemp12) - fRec8[1];
			float fTemp15 = 0.5f * (fSlow27 * (fRec8[1] + fSlow3 * fTemp14) + fSlow12 * (fTemp9 + fSlow11 * fTemp11)) - fRec7[1];
			float fTemp16 = 0.5f * (fSlow28 * (fRec7[1] + fSlow3 * fTemp15) + fSlow8 * (fRec5[1] + fTemp10)) - fRec6[1];
			float fTemp17 = 0.5f * (fRec6[1] + fSlow3 * fTemp16) - fRec5[1];
			fRec5[0] = fRec5[1] + fSlow29 * fTemp17;
			fRec6[0] = fRec6[1] + fSlow29 * fTemp16;
			fRec7[0] = fRec7[1] + fSlow29 * fTemp15;
			fRec8[0] = fRec8[1] + fSlow29 * fTemp14;
			float fRec9 = fRec5[1] + fSlow3 * fTemp17;
			output1[i0] = FAUSTFLOAT(fRec9);
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
		}
	}
};
dsp* makeFfl_diode()    { return new Ffl_diode(); }

class Ffl_k35lp : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	float fRec0[2];
	float fRec1[2];
	float fRec2[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
 public:
	Ffl_k35lp() {}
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
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(5.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec4[l3] = 0.0f;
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
	virtual Ffl_k35lp* clone() {
		return new Ffl_k35lp();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00093f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider1, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(9.5f), FAUSTFLOAT(0.0088f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(fConst0 * std::pow(1e+01f, 3.0f * float(fHslider0) + 1.0f));
		float fSlow1 = fSlow0 + 1.0f;
		float fSlow2 = fSlow0 / fSlow1;
		float fSlow3 = 1.0f - fSlow2;
		float fSlow4 = float(fHslider1) + -0.70710677f;
		float fSlow5 = 0.21521823f * fSlow4 * fSlow3;
		float fSlow6 = 1.0f / fSlow1;
		float fSlow7 = 1.0f / (1.0f - 0.21521823f * (fSlow0 * fSlow4 * fSlow3 / fSlow1));
		float fSlow8 = 2.0f * fSlow2;
		float fSlow9 = 0.21521823f * fSlow4;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) - fRec2[1];
			float fTemp1 = fSlow7 * (fRec2[1] + fSlow6 * (fSlow0 * fTemp0 + fSlow5 * fRec0[1] - fRec1[1])) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow8 * fTemp1;
			float fTemp2 = fRec0[1] + fSlow2 * fTemp1;
			fRec1[0] = fRec1[1] + fSlow8 * (fSlow9 * fTemp2 - fRec1[1]);
			fRec2[0] = fRec2[1] + fSlow8 * fTemp0;
			float fRec3 = fTemp2;
			output0[i0] = FAUSTFLOAT(fRec3);
			float fTemp3 = float(input1[i0]) - fRec6[1];
			float fTemp4 = fSlow7 * (fRec6[1] + fSlow6 * (fSlow0 * fTemp3 + fSlow5 * fRec4[1] - fRec5[1])) - fRec4[1];
			fRec4[0] = fRec4[1] + fSlow8 * fTemp4;
			float fTemp5 = fRec4[1] + fSlow2 * fTemp4;
			fRec5[0] = fRec5[1] + fSlow8 * (fSlow9 * fTemp5 - fRec5[1]);
			fRec6[0] = fRec6[1] + fSlow8 * fTemp3;
			float fRec7 = fTemp5;
			output1[i0] = FAUSTFLOAT(fRec7);
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFfl_k35lp()    { return new Ffl_k35lp(); }

class Ffl_k35hp : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	float fRec0[2];
	float fRec1[2];
	float fRec2[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
 public:
	Ffl_k35hp() {}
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
		fHslider0 = FAUSTFLOAT(0.45f);
		fHslider1 = FAUSTFLOAT(5.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec4[l3] = 0.0f;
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
	virtual Ffl_k35hp* clone() {
		return new Ffl_k35hp();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider0, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00093f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider1, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(9.5f), FAUSTFLOAT(0.0088f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(fConst0 * std::pow(1e+01f, 3.0f * float(fHslider0) + 1.0f));
		float fSlow1 = fSlow0 + 1.0f;
		float fSlow2 = fSlow0 / fSlow1;
		float fSlow3 = 1.0f / fSlow1;
		float fSlow4 = float(fHslider1) + -0.70710677f;
		float fSlow5 = 1.0f - 0.21521823f * (fSlow0 * fSlow4 * (1.0f - fSlow2) / fSlow1);
		float fSlow6 = 0.21521823f * (fSlow4 / fSlow5);
		float fSlow7 = 2.0f * fSlow2;
		float fSlow8 = 1.0f / fSlow5;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - fRec2[1];
			float fTemp2 = fTemp0 - (fRec2[1] + fSlow3 * (fSlow0 * fTemp1 - fRec0[1] + fSlow2 * fRec1[1]));
			float fTemp3 = fSlow6 * fTemp2;
			float fTemp4 = fTemp3 - fRec1[1];
			fRec0[0] = fRec0[1] + fSlow7 * (fTemp3 - (fSlow2 * fTemp4 + fRec0[1] + fRec1[1]));
			fRec1[0] = fRec1[1] + fSlow7 * fTemp4;
			fRec2[0] = fRec2[1] + fSlow7 * fTemp1;
			float fRec3 = fSlow8 * fTemp2;
			output0[i0] = FAUSTFLOAT(fRec3);
			float fTemp5 = float(input1[i0]);
			float fTemp6 = fTemp5 - fRec6[1];
			float fTemp7 = fTemp5 - (fRec6[1] + fSlow3 * (fSlow0 * fTemp6 - fRec4[1] + fSlow2 * fRec5[1]));
			float fTemp8 = fSlow6 * fTemp7;
			float fTemp9 = fTemp8 - fRec5[1];
			fRec4[0] = fRec4[1] + fSlow7 * (fTemp8 - (fSlow2 * fTemp9 + fRec4[1] + fRec5[1]));
			fRec5[0] = fRec5[1] + fSlow7 * fTemp9;
			fRec6[0] = fRec6[1] + fSlow7 * fTemp6;
			float fRec7 = fSlow8 * fTemp7;
			output1[i0] = FAUSTFLOAT(fRec7);
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFfl_k35hp()    { return new Ffl_k35hp(); }

static float Ffl_obnotch_faustpower2_f(float value) {
	return value * value;
}
class Ffl_obnotch : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	float fRec1[2];
	float fRec2[2];
	float fRec4[2];
	float fRec5[2];
 public:
	Ffl_obnotch() {}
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
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(1.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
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
	virtual Ffl_obnotch* clone() {
		return new Ffl_obnotch();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00093f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0095f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(fConst0 * std::pow(1e+01f, 3.0f * float(fHslider0) + 1.0f));
		float fSlow1 = 1.0f / float(fHslider1) + fSlow0;
		float fSlow2 = fSlow0 * fSlow1 + 1.0f;
		float fSlow3 = 1.0f / fSlow2;
		float fSlow4 = fSlow0 / fSlow2;
		float fSlow5 = 2.0f * fSlow0;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) - (fRec1[1] + fSlow1 * fRec2[1]);
			float fTemp1 = fSlow3 * fTemp0;
			float fTemp2 = fSlow4 * fTemp0;
			float fTemp3 = std::max<float>(-1.0f, std::min<float>(1.0f, fRec2[1] + fTemp2));
			float fTemp4 = fTemp3 * (1.0f - 0.33333334f * Ffl_obnotch_faustpower2_f(fTemp3));
			float fTemp5 = fSlow0 * fTemp4;
			float fRec0 = fTemp5 + fRec1[1] + fTemp1;
			fRec1[0] = fRec1[1] + fSlow5 * fTemp4;
			fRec2[0] = fTemp2 + fTemp4;
			output0[i0] = FAUSTFLOAT(fRec0);
			float fTemp6 = float(input1[i0]) - (fRec4[1] + fSlow1 * fRec5[1]);
			float fTemp7 = fSlow3 * fTemp6;
			float fTemp8 = fSlow4 * fTemp6;
			float fTemp9 = std::max<float>(-1.0f, std::min<float>(1.0f, fRec5[1] + fTemp8));
			float fTemp10 = fTemp9 * (1.0f - 0.33333334f * Ffl_obnotch_faustpower2_f(fTemp9));
			float fTemp11 = fSlow0 * fTemp10;
			float fRec3 = fTemp11 + fRec4[1] + fTemp7;
			fRec4[0] = fRec4[1] + fSlow5 * fTemp10;
			fRec5[0] = fTemp8 + fTemp10;
			output1[i0] = FAUSTFLOAT(fRec3);
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFfl_obnotch()    { return new Ffl_obnotch(); }

static float Ffl_obband_faustpower2_f(float value) {
	return value * value;
}
class Ffl_obband : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	float fRec1[2];
	float fRec2[2];
	float fRec4[2];
	float fRec5[2];
 public:
	Ffl_obband() {}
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
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(3.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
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
	virtual Ffl_obband* clone() {
		return new Ffl_obband();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00093f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider1, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0095f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(fConst0 * std::pow(1e+01f, 3.0f * float(fHslider0) + 1.0f));
		float fSlow1 = 1.0f / float(fHslider1) + fSlow0;
		float fSlow2 = fSlow0 * fSlow1 + 1.0f;
		float fSlow3 = fSlow0 / fSlow2;
		float fSlow4 = 2.0f * fSlow0;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) - (fRec1[1] + fSlow1 * fRec2[1]);
			float fTemp1 = fSlow3 * fTemp0;
			float fTemp2 = std::max<float>(-1.0f, std::min<float>(1.0f, fRec2[1] + fTemp1));
			float fTemp3 = fTemp2 * (1.0f - 0.33333334f * Ffl_obband_faustpower2_f(fTemp2));
			float fRec0 = fTemp3;
			fRec1[0] = fRec1[1] + fSlow4 * fTemp3;
			fRec2[0] = fTemp1 + fTemp3;
			output0[i0] = FAUSTFLOAT(fRec0);
			float fTemp4 = float(input1[i0]) - (fRec4[1] + fSlow1 * fRec5[1]);
			float fTemp5 = fSlow3 * fTemp4;
			float fTemp6 = std::max<float>(-1.0f, std::min<float>(1.0f, fRec5[1] + fTemp5));
			float fTemp7 = fTemp6 * (1.0f - 0.33333334f * Ffl_obband_faustpower2_f(fTemp6));
			float fRec3 = fTemp7;
			fRec4[0] = fRec4[1] + fSlow4 * fTemp7;
			fRec5[0] = fTemp5 + fTemp7;
			output1[i0] = FAUSTFLOAT(fRec3);
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFfl_obband()    { return new Ffl_obband(); }

static float Ffl_obhigh_faustpower2_f(float value) {
	return value * value;
}
class Ffl_obhigh : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	float fRec1[2];
	float fRec2[2];
	float fRec4[2];
	float fRec5[2];
 public:
	Ffl_obhigh() {}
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
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(3.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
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
	virtual Ffl_obhigh* clone() {
		return new Ffl_obhigh();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00093f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider1, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0095f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(fConst0 * std::pow(1e+01f, 3.0f * float(fHslider0) + 1.0f));
		float fSlow1 = 1.0f / float(fHslider1) + fSlow0;
		float fSlow2 = fSlow0 * fSlow1 + 1.0f;
		float fSlow3 = 1.0f / fSlow2;
		float fSlow4 = fSlow0 / fSlow2;
		float fSlow5 = 2.0f * fSlow0;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) - (fRec1[1] + fSlow1 * fRec2[1]);
			float fTemp1 = fSlow3 * fTemp0;
			float fRec0 = fTemp1;
			float fTemp2 = fSlow4 * fTemp0;
			float fTemp3 = std::max<float>(-1.0f, std::min<float>(1.0f, fRec2[1] + fTemp2));
			float fTemp4 = fTemp3 * (1.0f - 0.33333334f * Ffl_obhigh_faustpower2_f(fTemp3));
			fRec1[0] = fRec1[1] + fSlow5 * fTemp4;
			fRec2[0] = fTemp2 + fTemp4;
			output0[i0] = FAUSTFLOAT(fRec0);
			float fTemp5 = float(input1[i0]) - (fRec4[1] + fSlow1 * fRec5[1]);
			float fTemp6 = fSlow3 * fTemp5;
			float fRec3 = fTemp6;
			float fTemp7 = fSlow4 * fTemp5;
			float fTemp8 = std::max<float>(-1.0f, std::min<float>(1.0f, fRec5[1] + fTemp7));
			float fTemp9 = fTemp8 * (1.0f - 0.33333334f * Ffl_obhigh_faustpower2_f(fTemp8));
			fRec4[0] = fRec4[1] + fSlow5 * fTemp9;
			fRec5[0] = fTemp7 + fTemp9;
			output1[i0] = FAUSTFLOAT(fRec3);
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFfl_obhigh()    { return new Ffl_obhigh(); }

static float Ffl_oblow_faustpower2_f(float value) {
	return value * value;
}
class Ffl_oblow : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	float fRec1[2];
	float fRec2[2];
	float fRec4[2];
	float fRec5[2];
 public:
	Ffl_oblow() {}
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
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(3.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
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
	virtual Ffl_oblow* clone() {
		return new Ffl_oblow();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00093f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider1, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0095f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(fConst0 * std::pow(1e+01f, 3.0f * float(fHslider0) + 1.0f));
		float fSlow1 = 1.0f / float(fHslider1) + fSlow0;
		float fSlow2 = fSlow0 * fSlow1 + 1.0f;
		float fSlow3 = fSlow0 / fSlow2;
		float fSlow4 = 2.0f * fSlow0;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) - (fRec1[1] + fSlow1 * fRec2[1]);
			float fTemp1 = fSlow3 * fTemp0;
			float fTemp2 = std::max<float>(-1.0f, std::min<float>(1.0f, fRec2[1] + fTemp1));
			float fTemp3 = fTemp2 * (1.0f - 0.33333334f * Ffl_oblow_faustpower2_f(fTemp2));
			float fTemp4 = fSlow0 * fTemp3;
			float fRec0 = fRec1[1] + fTemp4;
			fRec1[0] = fRec1[1] + fSlow4 * fTemp3;
			fRec2[0] = fTemp1 + fTemp3;
			output0[i0] = FAUSTFLOAT(fRec0);
			float fTemp5 = float(input1[i0]) - (fRec4[1] + fSlow1 * fRec5[1]);
			float fTemp6 = fSlow3 * fTemp5;
			float fTemp7 = std::max<float>(-1.0f, std::min<float>(1.0f, fRec5[1] + fTemp6));
			float fTemp8 = fTemp7 * (1.0f - 0.33333334f * Ffl_oblow_faustpower2_f(fTemp7));
			float fTemp9 = fSlow0 * fTemp8;
			float fRec3 = fRec4[1] + fTemp9;
			fRec4[0] = fRec4[1] + fSlow4 * fTemp8;
			fRec5[0] = fTemp6 + fTemp8;
			output1[i0] = FAUSTFLOAT(fRec3);
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFfl_oblow()    { return new Ffl_oblow(); }

class Ffl_skband : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	float fRec1[2];
	float fRec2[2];
	float fRec4[2];
	float fRec5[2];
 public:
	Ffl_skband() {}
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
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(4.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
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
	virtual Ffl_skband* clone() {
		return new Ffl_skband();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00093f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider1, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0095f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(fConst0 * std::pow(1e+01f, 3.0f * float(fHslider0) + 1.0f));
		float fSlow1 = 1.0f / float(fHslider1) + fSlow0;
		float fSlow2 = fSlow0 * fSlow1 + 1.0f;
		float fSlow3 = fSlow0 / fSlow2;
		float fSlow4 = 2.0f * fSlow0;
		float fSlow5 = 2.0f * fSlow3;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) - (fRec1[1] + fSlow1 * fRec2[1]);
			float fTemp1 = fRec2[1] + fSlow3 * fTemp0;
			float fRec0 = fTemp1;
			fRec1[0] = fRec1[1] + fSlow4 * fTemp1;
			float fTemp2 = fRec2[1] + fSlow5 * fTemp0;
			fRec2[0] = fTemp2;
			output0[i0] = FAUSTFLOAT(fRec0);
			float fTemp3 = float(input1[i0]) - (fRec4[1] + fSlow1 * fRec5[1]);
			float fTemp4 = fRec5[1] + fSlow3 * fTemp3;
			float fRec3 = fTemp4;
			fRec4[0] = fRec4[1] + fSlow4 * fTemp4;
			float fTemp5 = fRec5[1] + fSlow5 * fTemp3;
			fRec5[0] = fTemp5;
			output1[i0] = FAUSTFLOAT(fRec3);
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFfl_skband()    { return new Ffl_skband(); }

/* link with : "" */
static float Ffl_match_low_faustpower2_f(float value) {
	return value * value;
}
static float Ffl_match_low_faustpower3_f(float value) {
	return value * value * value;
}
static float Ffl_match_low_faustpower6_f(float value) {
	return value * value * value * value * value * value;
}
static float Ffl_match_low_faustpower4_f(float value) {
	return value * value * value * value;
}
class Ffl_match_low : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fVec0[2];
	float fConst3;
	float fConst4;
	float fConst6;
	float fConst7;
	float fConst8;
	float fConst9;
	float fConst11;
	float fConst12;
	float fConst13;
	float fConst14;
	float fConst15;
	float fConst16;
	float fConst17;
	float fConst18;
	float fConst19;
	float fConst20;
	float fConst21;
	float fConst22;
	float fRec0[2];
	float fRec1[2];
	float fVec1[2];
	float fRec2[2];
	float fRec3[2];
 public:
	Ffl_match_low() {}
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
		fConst2 = 1.5707964f / fConst0;
		fConst3 = 6.2831855f / fConst0;
		fConst4 = 0.7853982f / fConst0;
		float fConst5 = Ffl_match_low_faustpower2_f(fConst0);
		fConst6 = 0.08972368f / fConst5;
		fConst7 = 0.13707784f / fConst5;
		fConst8 = 0.23499058f / fConst5;
		fConst9 = 0.4934802f / fConst5;
		float fConst10 = Ffl_match_low_faustpower3_f(fConst0);
		fConst11 = 5.1677127f / fConst10;
		fConst12 = 0.00560773f / fConst5;
		fConst13 = 0.008567365f / fConst5;
		fConst14 = 0.014686911f / fConst5;
		fConst15 = 0.030842513f / fConst5;
		fConst16 = 0.08074551f / fConst10;
		fConst17 = 0.02243092f / fConst5;
		fConst18 = 0.03426946f / fConst5;
		fConst19 = 0.058747645f / fConst5;
		fConst20 = 0.12337005f / fConst5;
		fConst21 = 0.6459641f / fConst10;
		fConst22 = 1.6211389f * fConst5;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.5f);
		fHslider1 = FAUSTFLOAT(3e+03f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec3[l5] = 0.0f;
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
	virtual Ffl_match_low* clone() {
		return new Ffl_match_low();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider1, FAUSTFLOAT(3e+03f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(19.97f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider0, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.5f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0095f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 0.5f / fSlow0;
		int iSlow2 = fSlow1 <= 1.0f;
		float fSlow3 = Ffl_match_low_faustpower2_f(fSlow0);
		float fSlow4 = 0.25f / fSlow3;
		float fSlow5 = std::sqrt(std::max<float>(0.0f, fSlow4 + -1.0f));
		float fSlow6 = fSlow1 + fSlow5;
		float fSlow7 = float(fHslider1);
		float fSlow8 = fSlow7 * fSlow6;
		float fSlow9 = fConst1 * fSlow8;
		float fSlow10 = tanhf(fSlow9);
		float fSlow11 = fSlow10 + 1.0f;
		float fSlow12 = fSlow7 / fSlow6;
		float fSlow13 = fConst1 * fSlow12;
		float fSlow14 = tanhf(fSlow13);
		float fSlow15 = fSlow14 + 1.0f;
		float fSlow16 = std::sqrt(std::max<float>(0.0f, 1.0f - fSlow4));
		float fSlow17 = Ffl_match_low_faustpower2_f(std::sin(fConst1 * fSlow7 * fSlow16));
		float fSlow18 = fSlow7 / fSlow0;
		float fSlow19 = std::exp(-(fConst1 * fSlow18));
		float fSlow20 = fConst2 * fSlow18;
		float fSlow21 = tanhf(fSlow20);
		float fSlow22 = fSlow21 + 1.0f;
		float fSlow23 = Ffl_match_low_faustpower2_f(fSlow21) / Ffl_match_low_faustpower2_f(fSlow22);
		float fSlow24 = ((iSlow2) ? 4.0f * (fSlow23 + fSlow19 * fSlow17) : 4.0f * (fSlow14 * fSlow10 / (fSlow15 * fSlow11)));
		float fSlow25 = std::min<float>(4.0f * (fSlow21 * (1.0f - fSlow21 / fSlow22) / fSlow22) / fSlow24, 3.4028235e+38f);
		float fSlow26 = Ffl_match_low_faustpower2_f(fSlow24);
		float fSlow27 = fConst1 * fSlow7;
		float fSlow28 = std::sin(fSlow27);
		float fSlow29 = Ffl_match_low_faustpower2_f(fSlow28);
		float fSlow30 = fSlow16 + 1.0f;
		float fSlow31 = fConst1 * fSlow7 * fSlow30;
		float fSlow32 = std::sin(fSlow31);
		float fSlow33 = fConst4 * (fSlow7 / (fSlow3 * fSlow30));
		float fSlow34 = std::sin(fSlow33);
		float fSlow35 = Ffl_match_low_faustpower2_f(fSlow7);
		float fSlow36 = Ffl_match_low_faustpower3_f(fSlow7);
		float fSlow37 = ((std::fabs(fSlow27) < 1.0f) ? fConst11 * fSlow36 * (1.0f - fConst9 * fSlow35 * (1.0f - fConst8 * fSlow35 * (1.0f - fConst7 * fSlow35 * (1.0f - fConst6 * fSlow35)))) : fSlow27 - fSlow28);
		float fSlow38 = fSlow27 + fSlow28;
		float fSlow39 = sinhf(fSlow9);
		float fSlow40 = Ffl_match_low_faustpower2_f(fSlow6);
		float fSlow41 = fSlow35 * fSlow40;
		float fSlow42 = Ffl_match_low_faustpower3_f(fSlow6);
		float fSlow43 = Ffl_match_low_faustpower2_f(fSlow30);
		float fSlow44 = fSlow35 * fSlow43;
		float fSlow45 = Ffl_match_low_faustpower3_f(fSlow30);
		float fSlow46 = Ffl_match_low_faustpower4_f(fSlow0) * fSlow43;
		float fSlow47 = sinhf(fSlow20);
		float fSlow48 = ((std::fabs(fSlow20) < 1.0f) ? fConst21 * (fSlow36 * (fConst20 * (fSlow35 * (fConst19 * (fSlow35 * (fConst18 * (fSlow35 * (fConst17 * (fSlow35 / fSlow3) + 1.0f) / fSlow3) + 1.0f) / fSlow3) + 1.0f) / fSlow3) + 1.0f) / Ffl_match_low_faustpower3_f(fSlow0)) : fSlow47 - fSlow20);
		float fSlow49 = fSlow20 + fSlow47;
		float fSlow50 = ((iSlow2) ? fSlow49 * fSlow48 + fSlow32 * ((std::fabs(fSlow33) < 1.0f) ? fConst16 * (fSlow36 * (1.0f - fConst15 * (fSlow35 * (1.0f - fConst14 * (fSlow35 * (1.0f - fConst13 * (fSlow35 * (1.0f - fConst12 * (fSlow35 / fSlow46)) / fSlow46)) / fSlow46)) / fSlow46)) / (Ffl_match_low_faustpower6_f(fSlow0) * fSlow45)) : fSlow33 - fSlow34) + fSlow33 * ((std::fabs(fSlow31) < 1.0f) ? fConst11 * fSlow36 * fSlow45 * (1.0f - fConst9 * fSlow44 * (1.0f - fConst8 * fSlow44 * (1.0f - fConst7 * fSlow44 * (1.0f - fConst6 * fSlow44)))) : fSlow31 - fSlow32) : fSlow39 * ((std::fabs(fSlow13) < 1.0f) ? fConst11 * (fSlow36 * (fConst9 * (fSlow35 * (fConst8 * (fSlow35 * (fConst7 * (fSlow35 * (fConst6 * (fSlow35 / fSlow40) + 1.0f) / fSlow40) + 1.0f) / fSlow40) + 1.0f) / fSlow40) + 1.0f) / fSlow42) : sinhf(fSlow13) - fSlow13) + fSlow13 * ((std::fabs(fSlow9) < 1.0f) ? fConst11 * fSlow36 * fSlow42 * (fConst9 * fSlow41 * (fConst8 * fSlow41 * (fConst7 * fSlow41 * (fConst6 * fSlow41 + 1.0f) + 1.0f) + 1.0f) + 1.0f) : fSlow39 - fSlow9) + fSlow38 * fSlow37);
		float fSlow51 = Ffl_match_low_faustpower2_f(fSlow47);
		float fSlow52 = ((iSlow2) ? fSlow17 : -(Ffl_match_low_faustpower2_f(sinhf(fConst1 * fSlow7 * fSlow5))));
		float fSlow53 = Ffl_match_low_faustpower2_f(fSlow19);
		float fSlow54 = (((fConst3 * fSlow7) < 1.0f) ? fSlow26 - fConst22 * (fSlow3 * fSlow53 / (fSlow35 * fSlow29)) * ((3.0f * fSlow51 - fSlow52) * fSlow50 * (0.5f / fSlow19 * fSlow24 - fSlow50) + Ffl_match_low_faustpower2_f(fSlow29) * (fSlow50 + 4.0f * fSlow51 * fSlow52) + 0.0625f / fSlow53 * fSlow26 * (fSlow50 - 4.0f * fSlow49 * fSlow48) - fSlow38 * fSlow37 * (0.25f / fSlow19 * fSlow24 * (fSlow51 + fSlow50) + fSlow29 * (fSlow51 * (3.0f - 4.0f * fSlow52) - fSlow50) - fSlow51 * fSlow50)) : 1.0f / fSlow29 * (fSlow3 * ((iSlow2) ? 16.0f * (fSlow23 + fSlow19 * Ffl_match_low_faustpower2_f(fSlow34)) * (fSlow23 + fSlow19 * Ffl_match_low_faustpower2_f(fSlow32)) : 16.0f * (Ffl_match_low_faustpower2_f(fSlow14) / Ffl_match_low_faustpower2_f(fSlow15) + std::exp(-(fConst3 * fSlow12)) * fSlow29) * (Ffl_match_low_faustpower2_f(fSlow10) / Ffl_match_low_faustpower2_f(fSlow11) + fSlow29 * std::exp(-(fConst3 * fSlow8)))) - (1.0f - fSlow29) * fSlow26));
		float fSlow55 = fSlow24 + std::sqrt(std::max<float>(0.0f, fSlow54));
		float fSlow56 = std::min<float>(0.5f * ((fSlow26 - fSlow54) / (fSlow24 * fSlow55)), 3.4028235e+38f);
		float fSlow57 = std::min<float>(0.5f * (fSlow55 / fSlow24), 3.4028235e+38f);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[0] = fTemp0;
			float fTemp1 = fSlow24 * (fTemp0 * fSlow57 + fSlow56 * fVec0[1] - (fRec0[1] + fRec1[1] * fSlow25));
			fRec0[0] = fTemp1 + fRec0[1] + fRec1[1];
			fRec1[0] = fRec1[1] + fTemp1;
			output0[i0] = FAUSTFLOAT(fRec0[0]);
			float fTemp2 = float(input1[i0]);
			fVec1[0] = fTemp2;
			float fTemp3 = fSlow24 * (fTemp2 * fSlow57 + fSlow56 * fVec1[1] - (fRec2[1] + fSlow25 * fRec3[1]));
			fRec2[0] = fTemp3 + fRec2[1] + fRec3[1];
			fRec3[0] = fRec3[1] + fTemp3;
			output1[i0] = FAUSTFLOAT(fRec2[0]);
			fVec0[1] = fVec0[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFfl_match_low()    { return new Ffl_match_low(); }

/* link with : "" */
static float Ffl_match_high_faustpower2_f(float value) {
	return value * value;
}
class Ffl_match_high : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	float fVec0[3];
	float fRec0[2];
	float fRec1[2];
	float fVec1[3];
	float fRec2[2];
	float fRec3[2];
 public:
	Ffl_match_high() {}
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
		fConst2 = 3.1415927f / fConst0;
		fConst3 = 1.5707964f / fConst0;
		fConst4 = 0.7853982f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.5f);
		fHslider1 = FAUSTFLOAT(3e+02f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 3; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 3; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec3[l5] = 0.0f;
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
	virtual Ffl_match_high* clone() {
		return new Ffl_match_high();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider1, FAUSTFLOAT(3e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(15.98f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider0, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.5f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0095f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 0.5f / fSlow0;
		int iSlow2 = fSlow1 <= 1.0f;
		float fSlow3 = Ffl_match_high_faustpower2_f(fSlow0);
		float fSlow4 = 0.25f / fSlow3;
		float fSlow5 = fSlow1 + std::sqrt(std::max<float>(0.0f, fSlow4 + -1.0f));
		float fSlow6 = float(fHslider1);
		float fSlow7 = fSlow6 * fSlow5;
		float fSlow8 = Ffl_match_high_faustpower2_f(std::sin(fConst2 * fSlow6));
		float fSlow9 = tanhf(fConst2 * fSlow7);
		float fSlow10 = fSlow9 + 1.0f;
		float fSlow11 = fSlow6 / fSlow5;
		float fSlow12 = tanhf(fConst2 * fSlow11);
		float fSlow13 = fSlow12 + 1.0f;
		float fSlow14 = std::sqrt(std::max<float>(0.0f, 1.0f - fSlow4));
		float fSlow15 = fSlow14 + 1.0f;
		float fSlow16 = fSlow6 / fSlow0;
		float fSlow17 = std::exp(-(fConst2 * fSlow16));
		float fSlow18 = tanhf(fConst3 * fSlow16);
		float fSlow19 = fSlow18 + 1.0f;
		float fSlow20 = Ffl_match_high_faustpower2_f(fSlow18) / Ffl_match_high_faustpower2_f(fSlow19);
		float fSlow21 = std::sqrt(((iSlow2) ? 16.0f * (fSlow20 + fSlow17 * Ffl_match_high_faustpower2_f(std::sin(fConst4 * (fSlow6 / (fSlow3 * fSlow15))))) * (fSlow20 + fSlow17 * Ffl_match_high_faustpower2_f(std::sin(fConst2 * fSlow6 * fSlow15))) : 16.0f * (Ffl_match_high_faustpower2_f(fSlow12) / Ffl_match_high_faustpower2_f(fSlow13) + std::exp(-(fConst1 * fSlow11)) * fSlow8) * (Ffl_match_high_faustpower2_f(fSlow9) / Ffl_match_high_faustpower2_f(fSlow10) + fSlow8 * std::exp(-(fConst1 * fSlow7)))));
		float fSlow22 = 0.25f * (fSlow0 / fSlow8);
		float fSlow23 = ((iSlow2) ? 4.0f * (fSlow20 + fSlow17 * Ffl_match_high_faustpower2_f(std::sin(fConst2 * fSlow6 * fSlow14))) : 4.0f * (fSlow12 * fSlow9 / (fSlow13 * fSlow10)));
		float fSlow24 = 1.0f - fSlow18 / fSlow19;
		float fSlow25 = 4.0f * (fSlow18 * fSlow24 / fSlow19);
		float fSlow26 = std::min<float>(fSlow25 / fSlow23, 3.4028235e+38f);
		float fSlow27 = std::min<float>(fSlow0 * fSlow18 * fSlow24 / (fSlow8 * fSlow19) * (fSlow21 / fSlow23), 3.4028235e+38f);
		float fSlow28 = std::min<float>(-(fSlow22 * (fSlow21 * (fSlow25 + fSlow23) / fSlow23)), 3.4028235e+38f);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[0] = fTemp0;
			float fTemp1 = fSlow23 * (fSlow28 * fVec0[1] + fSlow27 * fVec0[2] - (fRec0[1] + fRec1[1] * fSlow26));
			fRec0[0] = fTemp1 + fRec0[1] + fRec1[1];
			fRec1[0] = fRec1[1] + fTemp1;
			output0[i0] = FAUSTFLOAT(fRec0[0] + fSlow22 * fTemp0 * fSlow21);
			float fTemp2 = float(input1[i0]);
			fVec1[0] = fTemp2;
			float fTemp3 = fSlow23 * (fSlow28 * fVec1[1] + fSlow27 * fVec1[2] - (fRec2[1] + fSlow26 * fRec3[1]));
			fRec2[0] = fTemp3 + fRec2[1] + fRec3[1];
			fRec3[0] = fRec3[1] + fTemp3;
			output1[i0] = FAUSTFLOAT(fRec2[0] + fSlow22 * fTemp2 * fSlow21);
			fVec0[2] = fVec0[1];
			fVec0[1] = fVec0[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fVec1[2] = fVec1[1];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFfl_match_high()    { return new Ffl_match_high(); }

static float Ffl_crybaby_faustpower2_f(float value) {
	return value * value;
}
class Ffl_crybaby : public dsp {
 private:
	float fVec0[2];
	int fSampleRate;
	float fConst1;
	float fRec2[2];
	FAUSTFLOAT fHslider0;
	float fConst2;
	float fConst3;
	float fVec1[2];
	float fRec3[2];
	float fVec2[2];
	float fRec4[2];
	float fVec3[2];
	float fConst4;
	float fRec5[2];
	float fRec0[2];
	float fRec1[2];
	float fRec6[2];
	float fRec7[2];
 public:
	Ffl_crybaby() {}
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
		fConst1 = std::pow(0.999f, 4.41e+04f / fConst0);
		fConst2 = 1413.7167f / fConst0;
		fConst3 = 1998594.9f / Ffl_crybaby_faustpower2_f(fConst0);
		fConst4 = 4.41e+03f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec0[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec1[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec6[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec7[l11] = 0.0f;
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
	virtual Ffl_crybaby* clone() {
		return new Ffl_crybaby();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Pedal", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::max<float>(0.0f, std::min<float>(1.0f, float(fHslider0)));
		float fSlow1 = std::pow(2.0f, 2.3f * fSlow0);
		float fSlow2 = std::pow(2.0f, 2.0f * (1.0f - fSlow0) + 1.0f);
		float fSlow3 = fConst2 * (fSlow1 / fSlow2);
		float fSlow4 = fConst3 * (Ffl_crybaby_faustpower2_f(fSlow1) / Ffl_crybaby_faustpower2_f(fSlow2)) + 4.0f * (1.0f - fSlow3) * Ffl_crybaby_faustpower2_f(std::sin(fConst2 * fSlow1));
		float fSlow5 = fSlow1 * (2.0f - fSlow3) / fSlow2;
		float fSlow6 = fConst2 * fSlow5;
		float fSlow7 = std::pow(4.0f, fSlow0);
		float fSlow8 = fConst4 * fSlow7;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = 1.0f;
			fRec2[0] = fConst1 * (fRec2[1] + (1.0f - fVec0[1]));
			float fTemp0 = fRec2[0] * float(std::fabs(fRec2[0]) > 1.1754944e-38f);
			fVec1[0] = fSlow4;
			fRec3[0] = fConst1 * (fRec3[1] + std::min<float>(3.4028235e+38f, fVec1[1] - fSlow4));
			float fTemp1 = fSlow4 + fRec3[0] + fTemp0;
			float fTemp2 = 1.0f - fTemp1;
			fVec2[0] = fSlow5;
			fRec4[0] = fConst1 * (fRec4[1] + std::min<float>(3.4028235e+38f, -(fConst2 * (fSlow5 - fVec2[1]))));
			float fTemp3 = 1.0f - (fSlow6 + fRec4[0] + fTemp0);
			fVec3[0] = fSlow7;
			fRec5[0] = fConst1 * (fRec5[1] + std::min<float>(3.4028235e+38f, -(fConst4 * (fSlow7 - fVec3[1]))));
			float fTemp4 = fSlow8 + fRec5[0];
			float fTemp5 = float(input0[i0]) * fTemp4 + fRec1[1] * fTemp3;
			fRec0[0] = fTemp5 + fRec0[1] * fTemp2;
			fRec1[0] = fTemp5 - fRec0[1] * fTemp1;
			output0[i0] = FAUSTFLOAT(fRec1[0]);
			float fTemp6 = float(input1[i0]) * fTemp4 + fTemp3 * fRec7[1];
			fRec6[0] = fTemp6 + fTemp2 * fRec6[1];
			fRec7[0] = fTemp6 - fTemp1 * fRec6[1];
			output1[i0] = FAUSTFLOAT(fRec7[0]);
			fVec0[1] = fVec0[0];
			fRec2[1] = fRec2[0];
			fVec1[1] = fVec1[0];
			fRec3[1] = fRec3[0];
			fVec2[1] = fVec2[0];
			fRec4[1] = fRec4[0];
			fVec3[1] = fVec3[0];
			fRec5[1] = fRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
		}
	}
};
dsp* makeFfl_crybaby()    { return new Ffl_crybaby(); }

class Ffl_wah4 : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	float fRec5[2];
	int fSampleRate;
	float fConst0;
	float fRec4[2];
	float fRec3[2];
	float fRec2[2];
	float fRec1[2];
	float fRec0[2];
	float fRec10[2];
	float fRec9[2];
	float fRec8[2];
	float fRec7[2];
	float fRec6[2];
 public:
	Ffl_wah4() {}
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
		fHslider0 = FAUSTFLOAT(9e+02f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec5[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec4[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec0[l6] = 0.0f;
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
	virtual Ffl_wah4* clone() {
		return new Ffl_wah4();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Pedal", &fHslider0, FAUSTFLOAT(9e+02f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.8f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			fRec5[0] = 0.999f * (std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0) + fRec5[1]);
			float fTemp0 = fSlow0 + fRec5[0];
			float fTemp1 = 1.0f - fConst0 * fTemp0;
			fRec4[0] = fTemp1 * fRec4[1] + fConst0 * fTemp0 * (float(input0[i0]) - 3.2f * fRec0[1]);
			fRec3[0] = fTemp1 * fRec3[1] + fConst0 * fTemp0 * fRec4[0];
			fRec2[0] = fTemp1 * fRec2[1] + fConst0 * fTemp0 * fRec3[0];
			fRec1[0] = fRec1[1] * fTemp1 + fConst0 * fTemp0 * fRec2[0];
			fRec0[0] = fRec1[0];
			output0[i0] = FAUSTFLOAT(4.0f * fRec0[0]);
			fRec10[0] = fTemp1 * fRec10[1] + fConst0 * fTemp0 * (float(input1[i0]) - 3.2f * fRec6[1]);
			fRec9[0] = fTemp1 * fRec9[1] + fConst0 * fTemp0 * fRec10[0];
			fRec8[0] = fTemp1 * fRec8[1] + fConst0 * fTemp0 * fRec9[0];
			fRec7[0] = fTemp1 * fRec7[1] + fConst0 * fTemp0 * fRec8[0];
			fRec6[0] = fRec7[0];
			output1[i0] = FAUSTFLOAT(4.0f * fRec6[0]);
			fVec0[1] = fVec0[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fRec2[1] = fRec2[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
			fRec10[1] = fRec10[0];
			fRec9[1] = fRec9[0];
			fRec8[1] = fRec8[0];
			fRec7[1] = fRec7[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFfl_wah4()    { return new Ffl_wah4(); }

static float Ffl_autowah_faustpower2_f(float value) {
	return value * value;
}
class Ffl_autowah : public dsp {
 private:
	float fVec0[2];
	int fSampleRate;
	float fConst1;
	float fRec2[2];
	float fConst2;
	float fConst3;
	float fRec4[2];
	float fConst4;
	float fConst5;
	float fVec1[2];
	float fRec3[2];
	float fVec2[2];
	float fRec5[2];
	float fVec3[2];
	float fConst6;
	float fRec6[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider0;
	float fRec10[2];
	float fVec4[2];
	float fRec9[2];
	float fVec5[2];
	float fRec11[2];
	float fVec6[2];
	float fRec12[2];
	float fRec7[2];
	float fRec8[2];
 public:
	Ffl_autowah() {}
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
		fConst1 = std::pow(0.999f, 4.41e+04f / fConst0);
		fConst2 = std::exp(-(1e+01f / fConst0));
		fConst3 = 1.0f - fConst2;
		fConst4 = 1413.7167f / fConst0;
		fConst5 = 1998594.9f / Ffl_autowah_faustpower2_f(fConst0);
		fConst6 = 4.41e+03f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec4[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec6[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec0[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec1[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec4[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec9[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fVec5[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec11[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fVec6[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec12[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec7[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec8[l19] = 0.0f;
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
	virtual Ffl_autowah* clone() {
		return new Ffl_autowah();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Sensitivity", &fHslider0, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
			fVec0[0] = 1.0f;
			fRec2[0] = fConst1 * (fRec2[1] + (1.0f - fVec0[1]));
			float fTemp0 = fRec2[0] * float(std::fabs(fRec2[0]) > 1.1754944e-38f);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = std::fabs(fTemp1);
			fRec4[0] = std::max<float>(fTemp2, fConst2 * fRec4[1] + fConst3 * fTemp2);
			float fTemp3 = std::max<float>(0.0f, std::min<float>(1.0f, fRec4[0]));
			float fTemp4 = std::pow(2.0f, 2.3f * fTemp3);
			float fTemp5 = std::pow(2.0f, 2.0f * (1.0f - fTemp3) + 1.0f);
			float fTemp6 = fConst4 * (fTemp4 / fTemp5);
			float fTemp7 = 4.0f * (1.0f - fTemp6) * Ffl_autowah_faustpower2_f(std::sin(fConst4 * fTemp4));
			float fTemp8 = fConst5 * (Ffl_autowah_faustpower2_f(fTemp4) / Ffl_autowah_faustpower2_f(fTemp5));
			float fTemp9 = fTemp8 + fTemp7;
			fVec1[0] = fTemp9;
			fRec3[0] = fConst1 * (fRec3[1] + std::min<float>(3.4028235e+38f, fVec1[1] - fTemp9));
			float fTemp10 = fTemp7 + fTemp8 + fRec3[0] + fTemp0;
			float fTemp11 = fTemp4 * (2.0f - fTemp6) / fTemp5;
			fVec2[0] = fTemp11;
			fRec5[0] = fConst1 * (fRec5[1] + std::min<float>(3.4028235e+38f, -(fConst4 * (fTemp11 - fVec2[1]))));
			float fTemp12 = std::pow(4.0f, fTemp3);
			fVec3[0] = fTemp12;
			fRec6[0] = fConst1 * (fRec6[1] + std::min<float>(3.4028235e+38f, -(fConst6 * (fTemp12 - fVec3[1]))));
			float fTemp13 = fTemp1 * (fRec6[0] + fConst6 * fTemp12) + fRec1[1] * (1.0f - (fConst4 * fTemp11 + fRec5[0] + fTemp0));
			fRec0[0] = fTemp13 + fRec0[1] * (1.0f - fTemp10);
			fRec1[0] = fTemp13 - fRec0[1] * fTemp10;
			output0[i0] = FAUSTFLOAT(fSlow1 * fTemp1 + fSlow0 * fRec1[0]);
			float fTemp14 = float(input1[i0]);
			float fTemp15 = std::fabs(fTemp14);
			fRec10[0] = std::max<float>(fTemp15, fConst2 * fRec10[1] + fConst3 * fTemp15);
			float fTemp16 = std::max<float>(0.0f, std::min<float>(1.0f, fRec10[0]));
			float fTemp17 = std::pow(2.0f, 2.3f * fTemp16);
			float fTemp18 = std::pow(2.0f, 2.0f * (1.0f - fTemp16) + 1.0f);
			float fTemp19 = fConst4 * (fTemp17 / fTemp18);
			float fTemp20 = 4.0f * (1.0f - fTemp19) * Ffl_autowah_faustpower2_f(std::sin(fConst4 * fTemp17));
			float fTemp21 = fConst5 * (Ffl_autowah_faustpower2_f(fTemp17) / Ffl_autowah_faustpower2_f(fTemp18));
			float fTemp22 = fTemp21 + fTemp20;
			fVec4[0] = fTemp22;
			fRec9[0] = fConst1 * (fRec9[1] + std::min<float>(3.4028235e+38f, fVec4[1] - fTemp22));
			float fTemp23 = fTemp20 + fTemp21 + fRec9[0] + fTemp0;
			float fTemp24 = fTemp17 * (2.0f - fTemp19) / fTemp18;
			fVec5[0] = fTemp24;
			fRec11[0] = fConst1 * (fRec11[1] + std::min<float>(3.4028235e+38f, -(fConst4 * (fTemp24 - fVec5[1]))));
			float fTemp25 = std::pow(4.0f, fTemp16);
			fVec6[0] = fTemp25;
			fRec12[0] = fConst1 * (fRec12[1] + std::min<float>(3.4028235e+38f, -(fConst6 * (fTemp25 - fVec6[1]))));
			float fTemp26 = fTemp14 * (fRec12[0] + fConst6 * fTemp25) + fRec8[1] * (1.0f - (fConst4 * fTemp24 + fRec11[0] + fTemp0));
			fRec7[0] = fTemp26 + fRec7[1] * (1.0f - fTemp23);
			fRec8[0] = fTemp26 - fRec7[1] * fTemp23;
			output1[i0] = FAUSTFLOAT(fSlow1 * fTemp14 + fSlow0 * fRec8[0]);
			fVec0[1] = fVec0[0];
			fRec2[1] = fRec2[0];
			fRec4[1] = fRec4[0];
			fVec1[1] = fVec1[0];
			fRec3[1] = fRec3[0];
			fVec2[1] = fVec2[0];
			fRec5[1] = fRec5[0];
			fVec3[1] = fVec3[0];
			fRec6[1] = fRec6[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec10[1] = fRec10[0];
			fVec4[1] = fVec4[0];
			fRec9[1] = fRec9[0];
			fVec5[1] = fVec5[0];
			fRec11[1] = fRec11[0];
			fVec6[1] = fVec6[0];
			fRec12[1] = fRec12[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
		}
	}
};
dsp* makeFfl_autowah()    { return new Ffl_autowah(); }

class Ffl_vocoder : public dsp {
 private:
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	float fConst3;
	float fRec0[2];
	float fRec1[2];
	int iRec7[2];
	FAUSTFLOAT fHslider0;
	float fConst4;
	int iRec8[2];
	int iRec9[2];
	float fRec4[2];
	float fRec5[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	float fRec3[2];
	float fConst6;
	float fConst7;
	float fConst8;
	float fRec11[2];
	float fRec12[2];
	float fRec15[2];
	float fRec16[2];
	float fRec14[2];
	float fConst9;
	float fConst10;
	float fConst11;
	float fRec18[2];
	float fRec19[2];
	float fRec22[2];
	float fRec23[2];
	float fRec21[2];
	float fConst12;
	float fConst13;
	float fConst14;
	float fRec25[2];
	float fRec26[2];
	float fRec29[2];
	float fRec30[2];
	float fRec28[2];
	float fConst15;
	float fConst16;
	float fConst17;
	float fRec32[2];
	float fRec33[2];
	float fRec36[2];
	float fRec37[2];
	float fRec35[2];
	float fConst18;
	float fConst19;
	float fConst20;
	float fRec39[2];
	float fRec40[2];
	float fRec43[2];
	float fRec44[2];
	float fRec42[2];
	float fConst21;
	float fConst22;
	float fConst23;
	float fRec46[2];
	float fRec47[2];
	float fRec50[2];
	float fRec51[2];
	float fRec49[2];
	float fConst24;
	float fConst25;
	float fConst26;
	float fRec53[2];
	float fRec54[2];
	float fRec57[2];
	float fRec58[2];
	float fRec56[2];
	float fConst27;
	float fConst28;
	float fConst29;
	float fRec60[2];
	float fRec61[2];
	float fRec64[2];
	float fRec65[2];
	float fRec63[2];
	float fConst30;
	float fConst31;
	float fConst32;
	float fRec67[2];
	float fRec68[2];
	float fRec71[2];
	float fRec72[2];
	float fRec70[2];
	float fConst33;
	float fConst34;
	float fConst35;
	float fRec74[2];
	float fRec75[2];
	float fRec78[2];
	float fRec79[2];
	float fRec77[2];
	float fConst36;
	float fConst37;
	float fConst38;
	float fRec81[2];
	float fRec82[2];
	float fRec85[2];
	float fRec86[2];
	float fRec84[2];
	float fConst39;
	float fConst40;
	float fConst41;
	float fRec88[2];
	float fRec89[2];
	float fRec92[2];
	float fRec93[2];
	float fRec91[2];
	float fConst42;
	float fConst43;
	float fConst44;
	float fRec95[2];
	float fRec96[2];
	float fRec99[2];
	float fRec100[2];
	float fRec98[2];
	float fConst45;
	float fConst46;
	float fConst47;
	float fRec102[2];
	float fRec103[2];
	float fRec106[2];
	float fRec107[2];
	float fRec105[2];
	float fConst48;
	float fConst49;
	float fConst50;
	float fRec109[2];
	float fRec110[2];
	float fRec113[2];
	float fRec114[2];
	float fRec112[2];
	float fConst51;
	float fConst52;
	float fConst53;
	float fRec116[2];
	float fRec117[2];
	float fRec120[2];
	float fRec121[2];
	float fRec119[2];
	float fConst54;
	float fConst55;
	float fConst56;
	float fRec123[2];
	float fRec124[2];
	float fRec127[2];
	float fRec128[2];
	float fRec126[2];
	float fConst57;
	float fConst58;
	float fConst59;
	float fRec130[2];
	float fRec131[2];
	float fRec134[2];
	float fRec135[2];
	float fRec133[2];
	float fConst60;
	float fConst61;
	float fConst62;
	float fRec137[2];
	float fRec138[2];
	float fRec141[2];
	float fRec142[2];
	float fRec140[2];
	float fConst63;
	float fConst64;
	float fConst65;
	float fRec144[2];
	float fRec145[2];
	float fRec148[2];
	float fRec149[2];
	float fRec147[2];
	float fConst66;
	float fConst67;
	float fConst68;
	float fRec151[2];
	float fRec152[2];
	float fRec155[2];
	float fRec156[2];
	float fRec154[2];
	float fConst69;
	float fConst70;
	float fConst71;
	float fRec158[2];
	float fRec159[2];
	float fRec162[2];
	float fRec163[2];
	float fRec161[2];
	float fConst72;
	float fConst73;
	float fConst74;
	float fRec165[2];
	float fRec166[2];
	float fRec169[2];
	float fRec170[2];
	float fRec168[2];
 public:
	Ffl_vocoder() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(40212.387f / fConst0, 1.5676547f)));
		fConst2 = -0.22889459f - fConst1;
		fConst3 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * (fConst1 + 0.22889459f) + 1.0f));
		fConst4 = 1.0f / fConst0;
		fConst5 = std::exp(-(5e+02f / fConst0));
		fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(31007.988f / fConst0, 1.5676547f)));
		fConst7 = -0.22889459f - fConst6;
		fConst8 = fConst6 * std::min<float>(3.4028235e+38f, 1.0f / (fConst6 * (fConst6 + 0.22889459f) + 1.0f));
		fConst9 = std::tan(std::max<float>(0.0f, std::min<float>(23910.428f / fConst0, 1.5676547f)));
		fConst10 = -0.22889459f - fConst9;
		fConst11 = fConst9 * std::min<float>(3.4028235e+38f, 1.0f / (fConst9 * (fConst9 + 0.22889459f) + 1.0f));
		fConst12 = std::tan(std::max<float>(0.0f, std::min<float>(18437.46f / fConst0, 1.5676547f)));
		fConst13 = -0.22889459f - fConst12;
		fConst14 = fConst12 * std::min<float>(3.4028235e+38f, 1.0f / (fConst12 * (fConst12 + 0.22889459f) + 1.0f));
		fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(14217.226f / fConst0, 1.5676547f)));
		fConst16 = -0.22889459f - fConst15;
		fConst17 = fConst15 * std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst15 + 0.22889459f) + 1.0f));
		fConst18 = std::tan(std::max<float>(0.0f, std::min<float>(10962.9795f / fConst0, 1.5676547f)));
		fConst19 = -0.22889459f - fConst18;
		fConst20 = fConst18 * std::min<float>(3.4028235e+38f, 1.0f / (fConst18 * (fConst18 + 0.22889459f) + 1.0f));
		fConst21 = std::tan(std::max<float>(0.0f, std::min<float>(8453.613f / fConst0, 1.5676547f)));
		fConst22 = -0.22889459f - fConst21;
		fConst23 = fConst21 * std::min<float>(3.4028235e+38f, 1.0f / (fConst21 * (fConst21 + 0.22889459f) + 1.0f));
		fConst24 = std::tan(std::max<float>(0.0f, std::min<float>(6518.6265f / fConst0, 1.5676547f)));
		fConst25 = -0.22889459f - fConst24;
		fConst26 = fConst24 * std::min<float>(3.4028235e+38f, 1.0f / (fConst24 * (fConst24 + 0.22889459f) + 1.0f));
		fConst27 = std::tan(std::max<float>(0.0f, std::min<float>(5026.5483f / fConst0, 1.5676547f)));
		fConst28 = -0.22889459f - fConst27;
		fConst29 = fConst27 * std::min<float>(3.4028235e+38f, 1.0f / (fConst27 * (fConst27 + 0.22889459f) + 1.0f));
		fConst30 = std::tan(std::max<float>(0.0f, std::min<float>(3875.9985f / fConst0, 1.5676547f)));
		fConst31 = -0.22889459f - fConst30;
		fConst32 = fConst30 * std::min<float>(3.4028235e+38f, 1.0f / (fConst30 * (fConst30 + 0.22889459f) + 1.0f));
		fConst33 = std::tan(std::max<float>(0.0f, std::min<float>(2988.8035f / fConst0, 1.5676547f)));
		fConst34 = -0.22889459f - fConst33;
		fConst35 = fConst33 * std::min<float>(3.4028235e+38f, 1.0f / (fConst33 * (fConst33 + 0.22889459f) + 1.0f));
		fConst36 = std::tan(std::max<float>(0.0f, std::min<float>(2304.6826f / fConst0, 1.5676547f)));
		fConst37 = -0.22889459f - fConst36;
		fConst38 = fConst36 * std::min<float>(3.4028235e+38f, 1.0f / (fConst36 * (fConst36 + 0.22889459f) + 1.0f));
		fConst39 = std::tan(std::max<float>(0.0f, std::min<float>(1777.1532f / fConst0, 1.5676547f)));
		fConst40 = -0.22889459f - fConst39;
		fConst41 = fConst39 * std::min<float>(3.4028235e+38f, 1.0f / (fConst39 * (fConst39 + 0.22889459f) + 1.0f));
		fConst42 = std::tan(std::max<float>(0.0f, std::min<float>(1370.3724f / fConst0, 1.5676547f)));
		fConst43 = -0.22889459f - fConst42;
		fConst44 = fConst42 * std::min<float>(3.4028235e+38f, 1.0f / (fConst42 * (fConst42 + 0.22889459f) + 1.0f));
		fConst45 = std::tan(std::max<float>(0.0f, std::min<float>(1056.7017f / fConst0, 1.5676547f)));
		fConst46 = -0.22889459f - fConst45;
		fConst47 = fConst45 * std::min<float>(3.4028235e+38f, 1.0f / (fConst45 * (fConst45 + 0.22889459f) + 1.0f));
		fConst48 = std::tan(std::max<float>(0.0f, std::min<float>(814.8283f / fConst0, 1.5676547f)));
		fConst49 = -0.22889459f - fConst48;
		fConst50 = fConst48 * std::min<float>(3.4028235e+38f, 1.0f / (fConst48 * (fConst48 + 0.22889459f) + 1.0f));
		fConst51 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst52 = -0.22889459f - fConst51;
		fConst53 = fConst51 * std::min<float>(3.4028235e+38f, 1.0f / (fConst51 * (fConst51 + 0.22889459f) + 1.0f));
		fConst54 = std::tan(std::max<float>(0.0f, std::min<float>(484.49982f / fConst0, 1.5676547f)));
		fConst55 = -0.22889459f - fConst54;
		fConst56 = fConst54 * std::min<float>(3.4028235e+38f, 1.0f / (fConst54 * (fConst54 + 0.22889459f) + 1.0f));
		fConst57 = std::tan(std::max<float>(0.0f, std::min<float>(373.60043f / fConst0, 1.5676547f)));
		fConst58 = -0.22889459f - fConst57;
		fConst59 = fConst57 * std::min<float>(3.4028235e+38f, 1.0f / (fConst57 * (fConst57 + 0.22889459f) + 1.0f));
		fConst60 = std::tan(std::max<float>(0.0f, std::min<float>(288.08533f / fConst0, 1.5676547f)));
		fConst61 = -0.22889459f - fConst60;
		fConst62 = fConst60 * std::min<float>(3.4028235e+38f, 1.0f / (fConst60 * (fConst60 + 0.22889459f) + 1.0f));
		fConst63 = std::tan(std::max<float>(0.0f, std::min<float>(222.14415f / fConst0, 1.5676547f)));
		fConst64 = -0.22889459f - fConst63;
		fConst65 = fConst63 * std::min<float>(3.4028235e+38f, 1.0f / (fConst63 * (fConst63 + 0.22889459f) + 1.0f));
		fConst66 = std::tan(std::max<float>(0.0f, std::min<float>(171.29655f / fConst0, 1.5676547f)));
		fConst67 = -0.22889459f - fConst66;
		fConst68 = fConst66 * std::min<float>(3.4028235e+38f, 1.0f / (fConst66 * (fConst66 + 0.22889459f) + 1.0f));
		fConst69 = std::tan(std::max<float>(0.0f, std::min<float>(132.0877f / fConst0, 1.5676547f)));
		fConst70 = -0.22889459f - fConst69;
		fConst71 = fConst69 * std::min<float>(3.4028235e+38f, 1.0f / (fConst69 * (fConst69 + 0.22889459f) + 1.0f));
		fConst72 = std::tan(std::max<float>(0.0f, std::min<float>(101.85354f / fConst0, 1.5676547f)));
		fConst73 = -0.22889459f - fConst72;
		fConst74 = fConst72 * std::min<float>(3.4028235e+38f, 1.0f / (fConst72 * (fConst72 + 0.22889459f) + 1.0f));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.1e+02f);
		fHslider1 = FAUSTFLOAT(0.05f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec7[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec8[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec9[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec11[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec12[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec15[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec16[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec14[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec18[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec19[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec22[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec23[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec21[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec25[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec26[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec29[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec30[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec28[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec32[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec33[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec36[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec37[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec35[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec39[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec40[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec43[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec44[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec42[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec46[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec47[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec50[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec51[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec49[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec53[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec54[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec57[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec58[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec56[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec60[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec61[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec64[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec65[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec63[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec67[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec68[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec71[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec72[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec70[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec74[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec75[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec78[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec79[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec77[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec81[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec82[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec85[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec86[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec84[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec88[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec89[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec92[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec93[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec91[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec95[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec96[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec99[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec100[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec98[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fRec102[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec103[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec106[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec107[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec105[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec109[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec110[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec113[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec114[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec112[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec116[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec117[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fRec120[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec121[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec119[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec123[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec124[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec127[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec128[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec126[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec130[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec131[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fRec134[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			fRec135[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			fRec133[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			fRec137[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 2; l99 = l99 + 1) {
			fRec138[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = l100 + 1) {
			fRec141[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = l101 + 1) {
			fRec142[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = l102 + 1) {
			fRec140[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 2; l103 = l103 + 1) {
			fRec144[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			fRec145[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = l105 + 1) {
			fRec148[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = l106 + 1) {
			fRec149[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec147[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = l108 + 1) {
			fRec151[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 2; l109 = l109 + 1) {
			fRec152[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 2; l110 = l110 + 1) {
			fRec155[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = l111 + 1) {
			fRec156[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			fRec154[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = l113 + 1) {
			fRec158[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 2; l114 = l114 + 1) {
			fRec159[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 2; l115 = l115 + 1) {
			fRec162[l115] = 0.0f;
		}
		for (int l116 = 0; l116 < 2; l116 = l116 + 1) {
			fRec163[l116] = 0.0f;
		}
		for (int l117 = 0; l117 < 2; l117 = l117 + 1) {
			fRec161[l117] = 0.0f;
		}
		for (int l118 = 0; l118 < 2; l118 = l118 + 1) {
			fRec165[l118] = 0.0f;
		}
		for (int l119 = 0; l119 < 2; l119 = l119 + 1) {
			fRec166[l119] = 0.0f;
		}
		for (int l120 = 0; l120 < 2; l120 = l120 + 1) {
			fRec169[l120] = 0.0f;
		}
		for (int l121 = 0; l121 < 2; l121 = l121 + 1) {
			fRec170[l121] = 0.0f;
		}
		for (int l122 = 0; l122 < 2; l122 = l122 + 1) {
			fRec168[l122] = 0.0f;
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
	virtual Ffl_vocoder* clone() {
		return new Ffl_vocoder();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider1, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.00049f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Note", &fHslider0, FAUSTFLOAT(1.1e+02f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(0.4f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::fabs(float(fHslider0));
		float fSlow1 = fConst4 * fSlow0;
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::floor(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow0));
		float fSlow7 = float(fHslider1);
		int iSlow8 = std::fabs(fSlow7) < 1.1920929e-07f;
		float fSlow9 = ((iSlow8) ? 0.0f : std::exp(-(fConst4 / ((iSlow8) ? 1.0f : fSlow7))));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp1 = fRec0[1] + fConst3 * (fTemp0 + fConst2 * fRec0[1] - fRec1[1]);
			fRec0[0] = 2.0f * fTemp1 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fConst1 * fTemp1) - fRec1[1];
			iRec7[0] = 1103515245 * iRec7[1] + 12345;
			int iTemp2 = iSlow4 + iRec9[1];
			int iTemp3 = iSlow5 + iRec8[1] + (iTemp2 >> 24);
			iRec8[0] = iTemp3 & 1073741823;
			iRec9[0] = iTemp2 & 16777215;
			int iRec10 = iTemp3;
			float fTemp4 = float(iRec10 & 1073741823);
			float fTemp5 = 0.8f * (2.0f * ((iRec10 > 1073741823) ? fSlow6 * fTemp4 + 1.0f : 9.313226e-10f * fTemp4) + -1.0f - fSlow1) + 2.3283065e-11f * float(iRec7[0]);
			float fTemp6 = fRec4[1] + fConst3 * (fTemp5 + fConst2 * fRec4[1] - fRec5[1]);
			fRec4[0] = 2.0f * fTemp6 - fRec4[1];
			fRec5[0] = 2.0f * (fRec5[1] + fConst1 * fTemp6) - fRec5[1];
			float fRec6 = fTemp6;
			float fTemp7 = std::fabs(fRec6);
			float fTemp8 = ((fTemp7 > fRec3[1]) ? fConst5 : fSlow9);
			fRec3[0] = fTemp7 * (1.0f - fTemp8) + fRec3[1] * fTemp8;
			float fRec2 = fRec3[0] * fTemp1;
			float fTemp9 = fRec11[1] + fConst8 * (fTemp0 + fConst7 * fRec11[1] - fRec12[1]);
			fRec11[0] = 2.0f * fTemp9 - fRec11[1];
			fRec12[0] = 2.0f * (fRec12[1] + fConst6 * fTemp9) - fRec12[1];
			float fTemp10 = fRec15[1] + fConst8 * (fTemp5 + fConst7 * fRec15[1] - fRec16[1]);
			fRec15[0] = 2.0f * fTemp10 - fRec15[1];
			fRec16[0] = 2.0f * (fRec16[1] + fConst6 * fTemp10) - fRec16[1];
			float fRec17 = fTemp10;
			float fTemp11 = std::fabs(fRec17);
			float fTemp12 = ((fTemp11 > fRec14[1]) ? fConst5 : fSlow9);
			fRec14[0] = fTemp11 * (1.0f - fTemp12) + fRec14[1] * fTemp12;
			float fRec13 = fRec14[0] * fTemp9;
			float fTemp13 = fRec18[1] + fConst11 * (fTemp0 + fConst10 * fRec18[1] - fRec19[1]);
			fRec18[0] = 2.0f * fTemp13 - fRec18[1];
			fRec19[0] = 2.0f * (fRec19[1] + fConst9 * fTemp13) - fRec19[1];
			float fTemp14 = fRec22[1] + fConst11 * (fTemp5 + fConst10 * fRec22[1] - fRec23[1]);
			fRec22[0] = 2.0f * fTemp14 - fRec22[1];
			fRec23[0] = 2.0f * (fRec23[1] + fConst9 * fTemp14) - fRec23[1];
			float fRec24 = fTemp14;
			float fTemp15 = std::fabs(fRec24);
			float fTemp16 = ((fTemp15 > fRec21[1]) ? fConst5 : fSlow9);
			fRec21[0] = fTemp15 * (1.0f - fTemp16) + fRec21[1] * fTemp16;
			float fRec20 = fRec21[0] * fTemp13;
			float fTemp17 = fRec25[1] + fConst14 * (fTemp0 + fConst13 * fRec25[1] - fRec26[1]);
			fRec25[0] = 2.0f * fTemp17 - fRec25[1];
			fRec26[0] = 2.0f * (fRec26[1] + fConst12 * fTemp17) - fRec26[1];
			float fTemp18 = fRec29[1] + fConst14 * (fTemp5 + fConst13 * fRec29[1] - fRec30[1]);
			fRec29[0] = 2.0f * fTemp18 - fRec29[1];
			fRec30[0] = 2.0f * (fRec30[1] + fConst12 * fTemp18) - fRec30[1];
			float fRec31 = fTemp18;
			float fTemp19 = std::fabs(fRec31);
			float fTemp20 = ((fTemp19 > fRec28[1]) ? fConst5 : fSlow9);
			fRec28[0] = fTemp19 * (1.0f - fTemp20) + fRec28[1] * fTemp20;
			float fRec27 = fRec28[0] * fTemp17;
			float fTemp21 = fRec32[1] + fConst17 * (fTemp0 + fConst16 * fRec32[1] - fRec33[1]);
			fRec32[0] = 2.0f * fTemp21 - fRec32[1];
			fRec33[0] = 2.0f * (fRec33[1] + fConst15 * fTemp21) - fRec33[1];
			float fTemp22 = fRec36[1] + fConst17 * (fTemp5 + fConst16 * fRec36[1] - fRec37[1]);
			fRec36[0] = 2.0f * fTemp22 - fRec36[1];
			fRec37[0] = 2.0f * (fRec37[1] + fConst15 * fTemp22) - fRec37[1];
			float fRec38 = fTemp22;
			float fTemp23 = std::fabs(fRec38);
			float fTemp24 = ((fTemp23 > fRec35[1]) ? fConst5 : fSlow9);
			fRec35[0] = fTemp23 * (1.0f - fTemp24) + fRec35[1] * fTemp24;
			float fRec34 = fRec35[0] * fTemp21;
			float fTemp25 = fRec39[1] + fConst20 * (fTemp0 + fConst19 * fRec39[1] - fRec40[1]);
			fRec39[0] = 2.0f * fTemp25 - fRec39[1];
			fRec40[0] = 2.0f * (fRec40[1] + fConst18 * fTemp25) - fRec40[1];
			float fTemp26 = fRec43[1] + fConst20 * (fTemp5 + fConst19 * fRec43[1] - fRec44[1]);
			fRec43[0] = 2.0f * fTemp26 - fRec43[1];
			fRec44[0] = 2.0f * (fRec44[1] + fConst18 * fTemp26) - fRec44[1];
			float fRec45 = fTemp26;
			float fTemp27 = std::fabs(fRec45);
			float fTemp28 = ((fTemp27 > fRec42[1]) ? fConst5 : fSlow9);
			fRec42[0] = fTemp27 * (1.0f - fTemp28) + fRec42[1] * fTemp28;
			float fRec41 = fRec42[0] * fTemp25;
			float fTemp29 = fRec46[1] + fConst23 * (fTemp0 + fConst22 * fRec46[1] - fRec47[1]);
			fRec46[0] = 2.0f * fTemp29 - fRec46[1];
			fRec47[0] = 2.0f * (fRec47[1] + fConst21 * fTemp29) - fRec47[1];
			float fTemp30 = fRec50[1] + fConst23 * (fTemp5 + fConst22 * fRec50[1] - fRec51[1]);
			fRec50[0] = 2.0f * fTemp30 - fRec50[1];
			fRec51[0] = 2.0f * (fRec51[1] + fConst21 * fTemp30) - fRec51[1];
			float fRec52 = fTemp30;
			float fTemp31 = std::fabs(fRec52);
			float fTemp32 = ((fTemp31 > fRec49[1]) ? fConst5 : fSlow9);
			fRec49[0] = fTemp31 * (1.0f - fTemp32) + fRec49[1] * fTemp32;
			float fRec48 = fRec49[0] * fTemp29;
			float fTemp33 = fRec53[1] + fConst26 * (fTemp0 + fConst25 * fRec53[1] - fRec54[1]);
			fRec53[0] = 2.0f * fTemp33 - fRec53[1];
			fRec54[0] = 2.0f * (fRec54[1] + fConst24 * fTemp33) - fRec54[1];
			float fTemp34 = fRec57[1] + fConst26 * (fTemp5 + fConst25 * fRec57[1] - fRec58[1]);
			fRec57[0] = 2.0f * fTemp34 - fRec57[1];
			fRec58[0] = 2.0f * (fRec58[1] + fConst24 * fTemp34) - fRec58[1];
			float fRec59 = fTemp34;
			float fTemp35 = std::fabs(fRec59);
			float fTemp36 = ((fTemp35 > fRec56[1]) ? fConst5 : fSlow9);
			fRec56[0] = fTemp35 * (1.0f - fTemp36) + fRec56[1] * fTemp36;
			float fRec55 = fRec56[0] * fTemp33;
			float fTemp37 = fRec60[1] + fConst29 * (fTemp0 + fConst28 * fRec60[1] - fRec61[1]);
			fRec60[0] = 2.0f * fTemp37 - fRec60[1];
			fRec61[0] = 2.0f * (fRec61[1] + fConst27 * fTemp37) - fRec61[1];
			float fTemp38 = fRec64[1] + fConst29 * (fTemp5 + fConst28 * fRec64[1] - fRec65[1]);
			fRec64[0] = 2.0f * fTemp38 - fRec64[1];
			fRec65[0] = 2.0f * (fRec65[1] + fConst27 * fTemp38) - fRec65[1];
			float fRec66 = fTemp38;
			float fTemp39 = std::fabs(fRec66);
			float fTemp40 = ((fTemp39 > fRec63[1]) ? fConst5 : fSlow9);
			fRec63[0] = fTemp39 * (1.0f - fTemp40) + fRec63[1] * fTemp40;
			float fRec62 = fRec63[0] * fTemp37;
			float fTemp41 = fRec67[1] + fConst32 * (fTemp0 + fConst31 * fRec67[1] - fRec68[1]);
			fRec67[0] = 2.0f * fTemp41 - fRec67[1];
			fRec68[0] = 2.0f * (fRec68[1] + fConst30 * fTemp41) - fRec68[1];
			float fTemp42 = fRec71[1] + fConst32 * (fTemp5 + fConst31 * fRec71[1] - fRec72[1]);
			fRec71[0] = 2.0f * fTemp42 - fRec71[1];
			fRec72[0] = 2.0f * (fRec72[1] + fConst30 * fTemp42) - fRec72[1];
			float fRec73 = fTemp42;
			float fTemp43 = std::fabs(fRec73);
			float fTemp44 = ((fTemp43 > fRec70[1]) ? fConst5 : fSlow9);
			fRec70[0] = fTemp43 * (1.0f - fTemp44) + fRec70[1] * fTemp44;
			float fRec69 = fRec70[0] * fTemp41;
			float fTemp45 = fRec74[1] + fConst35 * (fTemp0 + fConst34 * fRec74[1] - fRec75[1]);
			fRec74[0] = 2.0f * fTemp45 - fRec74[1];
			fRec75[0] = 2.0f * (fRec75[1] + fConst33 * fTemp45) - fRec75[1];
			float fTemp46 = fRec78[1] + fConst35 * (fTemp5 + fConst34 * fRec78[1] - fRec79[1]);
			fRec78[0] = 2.0f * fTemp46 - fRec78[1];
			fRec79[0] = 2.0f * (fRec79[1] + fConst33 * fTemp46) - fRec79[1];
			float fRec80 = fTemp46;
			float fTemp47 = std::fabs(fRec80);
			float fTemp48 = ((fTemp47 > fRec77[1]) ? fConst5 : fSlow9);
			fRec77[0] = fTemp47 * (1.0f - fTemp48) + fRec77[1] * fTemp48;
			float fRec76 = fRec77[0] * fTemp45;
			float fTemp49 = fRec81[1] + fConst38 * (fTemp0 + fConst37 * fRec81[1] - fRec82[1]);
			fRec81[0] = 2.0f * fTemp49 - fRec81[1];
			fRec82[0] = 2.0f * (fRec82[1] + fConst36 * fTemp49) - fRec82[1];
			float fTemp50 = fRec85[1] + fConst38 * (fTemp5 + fConst37 * fRec85[1] - fRec86[1]);
			fRec85[0] = 2.0f * fTemp50 - fRec85[1];
			fRec86[0] = 2.0f * (fRec86[1] + fConst36 * fTemp50) - fRec86[1];
			float fRec87 = fTemp50;
			float fTemp51 = std::fabs(fRec87);
			float fTemp52 = ((fTemp51 > fRec84[1]) ? fConst5 : fSlow9);
			fRec84[0] = fTemp51 * (1.0f - fTemp52) + fRec84[1] * fTemp52;
			float fRec83 = fRec84[0] * fTemp49;
			float fTemp53 = fRec88[1] + fConst41 * (fTemp0 + fConst40 * fRec88[1] - fRec89[1]);
			fRec88[0] = 2.0f * fTemp53 - fRec88[1];
			fRec89[0] = 2.0f * (fRec89[1] + fConst39 * fTemp53) - fRec89[1];
			float fTemp54 = fRec92[1] + fConst41 * (fTemp5 + fConst40 * fRec92[1] - fRec93[1]);
			fRec92[0] = 2.0f * fTemp54 - fRec92[1];
			fRec93[0] = 2.0f * (fRec93[1] + fConst39 * fTemp54) - fRec93[1];
			float fRec94 = fTemp54;
			float fTemp55 = std::fabs(fRec94);
			float fTemp56 = ((fTemp55 > fRec91[1]) ? fConst5 : fSlow9);
			fRec91[0] = fTemp55 * (1.0f - fTemp56) + fRec91[1] * fTemp56;
			float fRec90 = fRec91[0] * fTemp53;
			float fTemp57 = fRec95[1] + fConst44 * (fTemp0 + fConst43 * fRec95[1] - fRec96[1]);
			fRec95[0] = 2.0f * fTemp57 - fRec95[1];
			fRec96[0] = 2.0f * (fRec96[1] + fConst42 * fTemp57) - fRec96[1];
			float fTemp58 = fRec99[1] + fConst44 * (fTemp5 + fConst43 * fRec99[1] - fRec100[1]);
			fRec99[0] = 2.0f * fTemp58 - fRec99[1];
			fRec100[0] = 2.0f * (fRec100[1] + fConst42 * fTemp58) - fRec100[1];
			float fRec101 = fTemp58;
			float fTemp59 = std::fabs(fRec101);
			float fTemp60 = ((fTemp59 > fRec98[1]) ? fConst5 : fSlow9);
			fRec98[0] = fTemp59 * (1.0f - fTemp60) + fRec98[1] * fTemp60;
			float fRec97 = fRec98[0] * fTemp57;
			float fTemp61 = fRec102[1] + fConst47 * (fTemp0 + fConst46 * fRec102[1] - fRec103[1]);
			fRec102[0] = 2.0f * fTemp61 - fRec102[1];
			fRec103[0] = 2.0f * (fRec103[1] + fConst45 * fTemp61) - fRec103[1];
			float fTemp62 = fRec106[1] + fConst47 * (fTemp5 + fConst46 * fRec106[1] - fRec107[1]);
			fRec106[0] = 2.0f * fTemp62 - fRec106[1];
			fRec107[0] = 2.0f * (fRec107[1] + fConst45 * fTemp62) - fRec107[1];
			float fRec108 = fTemp62;
			float fTemp63 = std::fabs(fRec108);
			float fTemp64 = ((fTemp63 > fRec105[1]) ? fConst5 : fSlow9);
			fRec105[0] = fTemp63 * (1.0f - fTemp64) + fRec105[1] * fTemp64;
			float fRec104 = fRec105[0] * fTemp61;
			float fTemp65 = fRec109[1] + fConst50 * (fTemp0 + fConst49 * fRec109[1] - fRec110[1]);
			fRec109[0] = 2.0f * fTemp65 - fRec109[1];
			fRec110[0] = 2.0f * (fRec110[1] + fConst48 * fTemp65) - fRec110[1];
			float fTemp66 = fRec113[1] + fConst50 * (fTemp5 + fConst49 * fRec113[1] - fRec114[1]);
			fRec113[0] = 2.0f * fTemp66 - fRec113[1];
			fRec114[0] = 2.0f * (fRec114[1] + fConst48 * fTemp66) - fRec114[1];
			float fRec115 = fTemp66;
			float fTemp67 = std::fabs(fRec115);
			float fTemp68 = ((fTemp67 > fRec112[1]) ? fConst5 : fSlow9);
			fRec112[0] = fTemp67 * (1.0f - fTemp68) + fRec112[1] * fTemp68;
			float fRec111 = fRec112[0] * fTemp65;
			float fTemp69 = fRec116[1] + fConst53 * (fTemp0 + fConst52 * fRec116[1] - fRec117[1]);
			fRec116[0] = 2.0f * fTemp69 - fRec116[1];
			fRec117[0] = 2.0f * (fRec117[1] + fConst51 * fTemp69) - fRec117[1];
			float fTemp70 = fRec120[1] + fConst53 * (fTemp5 + fConst52 * fRec120[1] - fRec121[1]);
			fRec120[0] = 2.0f * fTemp70 - fRec120[1];
			fRec121[0] = 2.0f * (fRec121[1] + fConst51 * fTemp70) - fRec121[1];
			float fRec122 = fTemp70;
			float fTemp71 = std::fabs(fRec122);
			float fTemp72 = ((fTemp71 > fRec119[1]) ? fConst5 : fSlow9);
			fRec119[0] = fTemp71 * (1.0f - fTemp72) + fRec119[1] * fTemp72;
			float fRec118 = fRec119[0] * fTemp69;
			float fTemp73 = fRec123[1] + fConst56 * (fTemp0 + fConst55 * fRec123[1] - fRec124[1]);
			fRec123[0] = 2.0f * fTemp73 - fRec123[1];
			fRec124[0] = 2.0f * (fRec124[1] + fConst54 * fTemp73) - fRec124[1];
			float fTemp74 = fRec127[1] + fConst56 * (fTemp5 + fConst55 * fRec127[1] - fRec128[1]);
			fRec127[0] = 2.0f * fTemp74 - fRec127[1];
			fRec128[0] = 2.0f * (fRec128[1] + fConst54 * fTemp74) - fRec128[1];
			float fRec129 = fTemp74;
			float fTemp75 = std::fabs(fRec129);
			float fTemp76 = ((fTemp75 > fRec126[1]) ? fConst5 : fSlow9);
			fRec126[0] = fTemp75 * (1.0f - fTemp76) + fRec126[1] * fTemp76;
			float fRec125 = fRec126[0] * fTemp73;
			float fTemp77 = fRec130[1] + fConst59 * (fTemp0 + fConst58 * fRec130[1] - fRec131[1]);
			fRec130[0] = 2.0f * fTemp77 - fRec130[1];
			fRec131[0] = 2.0f * (fRec131[1] + fConst57 * fTemp77) - fRec131[1];
			float fTemp78 = fRec134[1] + fConst59 * (fTemp5 + fConst58 * fRec134[1] - fRec135[1]);
			fRec134[0] = 2.0f * fTemp78 - fRec134[1];
			fRec135[0] = 2.0f * (fRec135[1] + fConst57 * fTemp78) - fRec135[1];
			float fRec136 = fTemp78;
			float fTemp79 = std::fabs(fRec136);
			float fTemp80 = ((fTemp79 > fRec133[1]) ? fConst5 : fSlow9);
			fRec133[0] = fTemp79 * (1.0f - fTemp80) + fRec133[1] * fTemp80;
			float fRec132 = fRec133[0] * fTemp77;
			float fTemp81 = fRec137[1] + fConst62 * (fTemp0 + fConst61 * fRec137[1] - fRec138[1]);
			fRec137[0] = 2.0f * fTemp81 - fRec137[1];
			fRec138[0] = 2.0f * (fRec138[1] + fConst60 * fTemp81) - fRec138[1];
			float fTemp82 = fRec141[1] + fConst62 * (fTemp5 + fConst61 * fRec141[1] - fRec142[1]);
			fRec141[0] = 2.0f * fTemp82 - fRec141[1];
			fRec142[0] = 2.0f * (fRec142[1] + fConst60 * fTemp82) - fRec142[1];
			float fRec143 = fTemp82;
			float fTemp83 = std::fabs(fRec143);
			float fTemp84 = ((fTemp83 > fRec140[1]) ? fConst5 : fSlow9);
			fRec140[0] = fTemp83 * (1.0f - fTemp84) + fRec140[1] * fTemp84;
			float fRec139 = fRec140[0] * fTemp81;
			float fTemp85 = fRec144[1] + fConst65 * (fTemp0 + fConst64 * fRec144[1] - fRec145[1]);
			fRec144[0] = 2.0f * fTemp85 - fRec144[1];
			fRec145[0] = 2.0f * (fRec145[1] + fConst63 * fTemp85) - fRec145[1];
			float fTemp86 = fRec148[1] + fConst65 * (fTemp5 + fConst64 * fRec148[1] - fRec149[1]);
			fRec148[0] = 2.0f * fTemp86 - fRec148[1];
			fRec149[0] = 2.0f * (fRec149[1] + fConst63 * fTemp86) - fRec149[1];
			float fRec150 = fTemp86;
			float fTemp87 = std::fabs(fRec150);
			float fTemp88 = ((fTemp87 > fRec147[1]) ? fConst5 : fSlow9);
			fRec147[0] = fTemp87 * (1.0f - fTemp88) + fRec147[1] * fTemp88;
			float fRec146 = fRec147[0] * fTemp85;
			float fTemp89 = fRec151[1] + fConst68 * (fTemp0 + fConst67 * fRec151[1] - fRec152[1]);
			fRec151[0] = 2.0f * fTemp89 - fRec151[1];
			fRec152[0] = 2.0f * (fRec152[1] + fConst66 * fTemp89) - fRec152[1];
			float fTemp90 = fRec155[1] + fConst68 * (fTemp5 + fConst67 * fRec155[1] - fRec156[1]);
			fRec155[0] = 2.0f * fTemp90 - fRec155[1];
			fRec156[0] = 2.0f * (fRec156[1] + fConst66 * fTemp90) - fRec156[1];
			float fRec157 = fTemp90;
			float fTemp91 = std::fabs(fRec157);
			float fTemp92 = ((fTemp91 > fRec154[1]) ? fConst5 : fSlow9);
			fRec154[0] = fTemp91 * (1.0f - fTemp92) + fRec154[1] * fTemp92;
			float fRec153 = fRec154[0] * fTemp89;
			float fTemp93 = fRec158[1] + fConst71 * (fTemp0 + fConst70 * fRec158[1] - fRec159[1]);
			fRec158[0] = 2.0f * fTemp93 - fRec158[1];
			fRec159[0] = 2.0f * (fRec159[1] + fConst69 * fTemp93) - fRec159[1];
			float fTemp94 = fRec162[1] + fConst71 * (fTemp5 + fConst70 * fRec162[1] - fRec163[1]);
			fRec162[0] = 2.0f * fTemp94 - fRec162[1];
			fRec163[0] = 2.0f * (fRec163[1] + fConst69 * fTemp94) - fRec163[1];
			float fRec164 = fTemp94;
			float fTemp95 = std::fabs(fRec164);
			float fTemp96 = ((fTemp95 > fRec161[1]) ? fConst5 : fSlow9);
			fRec161[0] = fTemp95 * (1.0f - fTemp96) + fRec161[1] * fTemp96;
			float fRec160 = fRec161[0] * fTemp93;
			float fTemp97 = fRec165[1] + fConst74 * (fTemp0 + fConst73 * fRec165[1] - fRec166[1]);
			fRec165[0] = 2.0f * fTemp97 - fRec165[1];
			fRec166[0] = 2.0f * (fRec166[1] + fConst72 * fTemp97) - fRec166[1];
			float fTemp98 = fRec169[1] + fConst74 * (fTemp5 + fConst73 * fRec169[1] - fRec170[1]);
			fRec169[0] = 2.0f * fTemp98 - fRec169[1];
			fRec170[0] = 2.0f * (fRec170[1] + fConst72 * fTemp98) - fRec170[1];
			float fRec171 = fTemp98;
			float fTemp99 = std::fabs(fRec171);
			float fTemp100 = ((fTemp99 > fRec168[1]) ? fConst5 : fSlow9);
			fRec168[0] = fTemp99 * (1.0f - fTemp100) + fRec168[1] * fTemp100;
			float fRec167 = fRec168[0] * fTemp97;
			float fTemp101 = fRec167 + fRec160 + fRec153 + fRec146 + fRec139 + fRec132 + fRec125 + fRec118 + fRec111 + fRec104 + fRec97 + fRec90 + fRec83 + fRec76 + fRec69 + fRec62 + fRec55 + fRec48 + fRec41 + fRec34 + fRec27 + fRec20 + fRec13 + fRec2;
			output0[i0] = FAUSTFLOAT(fTemp101);
			output1[i0] = FAUSTFLOAT(fTemp101);
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec14[1] = fRec14[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec21[1] = fRec21[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec28[1] = fRec28[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec35[1] = fRec35[0];
			fRec39[1] = fRec39[0];
			fRec40[1] = fRec40[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
			fRec42[1] = fRec42[0];
			fRec46[1] = fRec46[0];
			fRec47[1] = fRec47[0];
			fRec50[1] = fRec50[0];
			fRec51[1] = fRec51[0];
			fRec49[1] = fRec49[0];
			fRec53[1] = fRec53[0];
			fRec54[1] = fRec54[0];
			fRec57[1] = fRec57[0];
			fRec58[1] = fRec58[0];
			fRec56[1] = fRec56[0];
			fRec60[1] = fRec60[0];
			fRec61[1] = fRec61[0];
			fRec64[1] = fRec64[0];
			fRec65[1] = fRec65[0];
			fRec63[1] = fRec63[0];
			fRec67[1] = fRec67[0];
			fRec68[1] = fRec68[0];
			fRec71[1] = fRec71[0];
			fRec72[1] = fRec72[0];
			fRec70[1] = fRec70[0];
			fRec74[1] = fRec74[0];
			fRec75[1] = fRec75[0];
			fRec78[1] = fRec78[0];
			fRec79[1] = fRec79[0];
			fRec77[1] = fRec77[0];
			fRec81[1] = fRec81[0];
			fRec82[1] = fRec82[0];
			fRec85[1] = fRec85[0];
			fRec86[1] = fRec86[0];
			fRec84[1] = fRec84[0];
			fRec88[1] = fRec88[0];
			fRec89[1] = fRec89[0];
			fRec92[1] = fRec92[0];
			fRec93[1] = fRec93[0];
			fRec91[1] = fRec91[0];
			fRec95[1] = fRec95[0];
			fRec96[1] = fRec96[0];
			fRec99[1] = fRec99[0];
			fRec100[1] = fRec100[0];
			fRec98[1] = fRec98[0];
			fRec102[1] = fRec102[0];
			fRec103[1] = fRec103[0];
			fRec106[1] = fRec106[0];
			fRec107[1] = fRec107[0];
			fRec105[1] = fRec105[0];
			fRec109[1] = fRec109[0];
			fRec110[1] = fRec110[0];
			fRec113[1] = fRec113[0];
			fRec114[1] = fRec114[0];
			fRec112[1] = fRec112[0];
			fRec116[1] = fRec116[0];
			fRec117[1] = fRec117[0];
			fRec120[1] = fRec120[0];
			fRec121[1] = fRec121[0];
			fRec119[1] = fRec119[0];
			fRec123[1] = fRec123[0];
			fRec124[1] = fRec124[0];
			fRec127[1] = fRec127[0];
			fRec128[1] = fRec128[0];
			fRec126[1] = fRec126[0];
			fRec130[1] = fRec130[0];
			fRec131[1] = fRec131[0];
			fRec134[1] = fRec134[0];
			fRec135[1] = fRec135[0];
			fRec133[1] = fRec133[0];
			fRec137[1] = fRec137[0];
			fRec138[1] = fRec138[0];
			fRec141[1] = fRec141[0];
			fRec142[1] = fRec142[0];
			fRec140[1] = fRec140[0];
			fRec144[1] = fRec144[0];
			fRec145[1] = fRec145[0];
			fRec148[1] = fRec148[0];
			fRec149[1] = fRec149[0];
			fRec147[1] = fRec147[0];
			fRec151[1] = fRec151[0];
			fRec152[1] = fRec152[0];
			fRec155[1] = fRec155[0];
			fRec156[1] = fRec156[0];
			fRec154[1] = fRec154[0];
			fRec158[1] = fRec158[0];
			fRec159[1] = fRec159[0];
			fRec162[1] = fRec162[0];
			fRec163[1] = fRec163[0];
			fRec161[1] = fRec161[0];
			fRec165[1] = fRec165[0];
			fRec166[1] = fRec166[0];
			fRec169[1] = fRec169[0];
			fRec170[1] = fRec170[0];
			fRec168[1] = fRec168[0];
		}
	}
};
dsp* makeFfl_vocoder()    { return new Ffl_vocoder(); }

static float Ffl_cubic_faustpower2_f(float value) {
	return value * value;
}
class Ffl_cubic : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fVec0[2];
	int fSampleRate;
	float fConst0;
	float fRec0[2];
	float fVec1[2];
	float fRec1[2];
 public:
	Ffl_cubic() {}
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
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.15f);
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
	virtual Ffl_cubic* clone() {
		return new Ffl_cubic();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Drive", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Offset", &fHslider1, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0005f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 2.0f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = std::max<float>(-1.0f, std::min<float>(1.0f, fSlow1 + fSlow0 * float(input0[i0])));
			float fTemp1 = fTemp0 * (1.0f - 0.33333334f * Ffl_cubic_faustpower2_f(fTemp0));
			fVec0[0] = fTemp1;
			fRec0[0] = fConst0 * fRec0[1] + fTemp1 - fVec0[1];
			output0[i0] = FAUSTFLOAT(fRec0[0]);
			float fTemp2 = std::max<float>(-1.0f, std::min<float>(1.0f, fSlow1 + fSlow0 * float(input1[i0])));
			float fTemp3 = fTemp2 * (1.0f - 0.33333334f * Ffl_cubic_faustpower2_f(fTemp2));
			fVec1[0] = fTemp3;
			fRec1[0] = fConst0 * fRec1[1] + fTemp3 - fVec1[1];
			output1[i0] = FAUSTFLOAT(fRec1[0]);
			fVec0[1] = fVec0[0];
			fRec0[1] = fRec0[0];
			fVec1[1] = fVec1[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFfl_cubic()    { return new Ffl_cubic(); }

class Ffl_wavefold : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
 public:
	Ffl_wavefold() {}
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
		fHslider0 = FAUSTFLOAT(6.0f);
		fHslider1 = FAUSTFLOAT(0.4f);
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
	virtual Ffl_wavefold* clone() {
		return new Ffl_wavefold();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider0, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Width", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = std::max<float>(0.0f, std::min<float>(1.0f, float(fHslider1)));
		float fSlow2 = 0.8f * fSlow1;
		float fSlow3 = 1.0f - fSlow2;
		float fSlow4 = 1.0f / std::max<float>(1.1920929e-07f, fSlow2);
		float fSlow5 = 1.0f / fSlow3;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow0 * float(input0[i0]);
			int iTemp1 = fTemp0 < 0.0f;
			float fTemp2 = ((iTemp1) ? -fTemp0 : fTemp0);
			float fTemp3 = fSlow4 * (fSlow2 + fTemp2 + -1.0f);
			float fTemp4 = fSlow5 * ((fTemp2 > fSlow3) ? fSlow1 * (0.4f * std::fabs(fTemp3 + (-0.5f - std::floor(fTemp3))) + -1.0f) + 1.0f : fTemp2);
			output0[i0] = FAUSTFLOAT(((iTemp1) ? -fTemp4 : fTemp4));
			float fTemp5 = fSlow0 * float(input1[i0]);
			int iTemp6 = fTemp5 < 0.0f;
			float fTemp7 = ((iTemp6) ? -fTemp5 : fTemp5);
			float fTemp8 = fSlow4 * (fSlow2 + fTemp7 + -1.0f);
			float fTemp9 = fSlow5 * ((fTemp7 > fSlow3) ? fSlow1 * (0.4f * std::fabs(fTemp8 + (-0.5f - std::floor(fTemp8))) + -1.0f) + 1.0f : fTemp7);
			output1[i0] = FAUSTFLOAT(((iTemp6) ? -fTemp9 : fTemp9));
		}
	}
};
dsp* makeFfl_wavefold()    { return new Ffl_wavefold(); }

class Ffl_speakerbp : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	float fVec0[2];
	float fRec7[2];
	float fVec1[2];
	float fRec6[2];
	float fRec3[2];
	float fRec4[2];
	float fRec0[2];
	float fRec1[2];
	float fVec2[2];
	float fRec15[2];
	float fVec3[2];
	float fRec14[2];
	float fRec11[2];
	float fRec12[2];
	float fRec8[2];
	float fRec9[2];
 public:
	Ffl_speakerbp() {}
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
		fHslider0 = FAUSTFLOAT(3.4e+03f);
		fHslider1 = FAUSTFLOAT(3e+02f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec7[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec6[l3] = 0.0f;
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
			fVec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec15[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec14[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec11[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec12[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec8[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec9[l15] = 0.0f;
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
	virtual Ffl_speakerbp* clone() {
		return new Ffl_speakerbp();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Low", &fHslider1, FAUSTFLOAT(3e+02f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.94f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("High", &fHslider0, FAUSTFLOAT(3.4e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(7.8f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 0.76536685f;
		float fSlow2 = fSlow0 + 1.847759f;
		float fSlow3 = fConst0 * float(fHslider1);
		float fSlow4 = 1.0f / (fSlow3 + 1.0f);
		float fSlow5 = 1.0f - fSlow3;
		float fSlow6 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow2 + 1.0f));
		float fSlow7 = 2.0f * fSlow6;
		float fSlow8 = 2.0f * fSlow0;
		float fSlow9 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow10 = 2.0f * fSlow9;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[0] = fSlow4 * fTemp0;
			fRec7[0] = fSlow4 * (fTemp0 + fSlow5 * fRec7[1]) - fVec0[1];
			fVec1[0] = fSlow4 * fRec7[0];
			fRec6[0] = fSlow4 * (fRec7[0] + fSlow5 * fRec6[1]) - fVec1[1];
			float fTemp1 = fRec6[0] - (fSlow2 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow7 * fTemp1;
			float fTemp2 = fRec3[1] + fSlow6 * fTemp1;
			fRec4[0] = fRec4[1] + fSlow8 * fTemp2;
			float fRec5 = fRec4[1] + fSlow0 * fTemp2;
			float fTemp3 = fRec5 - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow10 * fTemp3;
			float fTemp4 = fRec0[1] + fSlow9 * fTemp3;
			fRec1[0] = fRec1[1] + fSlow8 * fTemp4;
			float fRec2 = fRec1[1] + fSlow0 * fTemp4;
			output0[i0] = FAUSTFLOAT(fRec2);
			float fTemp5 = float(input1[i0]);
			fVec2[0] = fSlow4 * fTemp5;
			fRec15[0] = fSlow4 * (fTemp5 + fSlow5 * fRec15[1]) - fVec2[1];
			fVec3[0] = fSlow4 * fRec15[0];
			fRec14[0] = fSlow4 * (fRec15[0] + fSlow5 * fRec14[1]) - fVec3[1];
			float fTemp6 = fRec14[0] - (fSlow2 * fRec11[1] + fRec12[1]);
			fRec11[0] = fRec11[1] + fSlow7 * fTemp6;
			float fTemp7 = fRec11[1] + fSlow6 * fTemp6;
			fRec12[0] = fRec12[1] + fSlow8 * fTemp7;
			float fRec13 = fRec12[1] + fSlow0 * fTemp7;
			float fTemp8 = fRec13 - (fSlow1 * fRec8[1] + fRec9[1]);
			fRec8[0] = fRec8[1] + fSlow10 * fTemp8;
			float fTemp9 = fRec8[1] + fSlow9 * fTemp8;
			fRec9[0] = fRec9[1] + fSlow8 * fTemp9;
			float fRec10 = fRec9[1] + fSlow0 * fTemp9;
			output1[i0] = FAUSTFLOAT(fRec10);
			fVec0[1] = fVec0[0];
			fRec7[1] = fRec7[0];
			fVec1[1] = fVec1[0];
			fRec6[1] = fRec6[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fVec2[1] = fVec2[0];
			fRec15[1] = fRec15[0];
			fVec3[1] = fVec3[0];
			fRec14[1] = fRec14[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFfl_speakerbp()    { return new Ffl_speakerbp(); }

static float Ffl_dimension_faustpower2_f(float value) {
	return value * value;
}
class Ffl_dimension : public dsp {
 private:
	int IOTA0;
	float fVec0[65536];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	int iVec1[2];
	int iConst6;
	int iConst7;
	int iRec0[2];
	int iRec1[2];
	float fConst8;
	float fConst9;
	FAUSTFLOAT fHslider1;
 public:
	Ffl_dimension() {}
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
		fConst1 = 0.0177f * fConst0;
		fConst2 = 0.02464548f * fConst0;
		float fConst3 = 0.45486f / fConst0;
		float fConst4 = 1.0737418e+09f * (fConst3 - std::rint(fConst3));
		float fConst5 = std::floor(fConst4);
		iConst6 = int(16777216.0f * (fConst4 - fConst5));
		iConst7 = int(fConst5);
		fConst8 = 0.020886f * fConst0;
		fConst9 = 0.015f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 65536; l0 = l0 + 1) {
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
	virtual Ffl_dimension* clone() {
		return new Ffl_dimension();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Size", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Amount", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = 6.6666665f * std::max<float>(0.0f, std::min<float>(1.0f, float(fHslider0))) + 1.0f;
		float fSlow1 = fConst1 * fSlow0;
		float fSlow2 = std::floor(fSlow1);
		int iSlow3 = int(fSlow2);
		int iSlow4 = std::min<int>(65536, std::max<int>(0, std::max<int>(0, iSlow3 + 2)));
		float fSlow5 = fSlow1 - fSlow2;
		float fSlow6 = Ffl_dimension_faustpower2_f(fSlow5);
		float fSlow7 = fSlow6 * (fSlow2 + (1.0f - fSlow1));
		float fSlow8 = fConst2 * fSlow0;
		float fSlow9 = std::floor(fSlow8);
		int iSlow10 = int(fSlow9);
		int iSlow11 = std::min<int>(65536, std::max<int>(0, std::max<int>(0, iSlow10 + 2)));
		float fSlow12 = fSlow8 - fSlow9;
		float fSlow13 = Ffl_dimension_faustpower2_f(fSlow12);
		float fSlow14 = fSlow13 * (fSlow9 + (1.0f - fSlow8));
		int iSlow15 = std::min<int>(65536, std::max<int>(0, std::max<int>(0, iSlow3 + 1)));
		float fSlow16 = 1.5f * fSlow5;
		float fSlow17 = fSlow5 * (2.0f - fSlow16) + 0.5f;
		int iSlow18 = std::min<int>(65536, std::max<int>(0, std::max<int>(0, iSlow3 + -1)));
		float fSlow19 = fSlow5 * (1.0f - 0.5f * fSlow5) + -0.5f;
		int iSlow20 = std::min<int>(65536, std::max<int>(0, std::max<int>(0, iSlow3)));
		float fSlow21 = fSlow6 * (fSlow16 + -2.5f) + 1.0f;
		int iSlow22 = std::min<int>(65536, std::max<int>(0, std::max<int>(0, iSlow10 + 1)));
		float fSlow23 = 1.5f * fSlow12;
		float fSlow24 = fSlow12 * (2.0f - fSlow23) + 0.5f;
		int iSlow25 = std::min<int>(65536, std::max<int>(0, std::max<int>(0, iSlow10 + -1)));
		float fSlow26 = fSlow12 * (1.0f - 0.5f * fSlow12) + -0.5f;
		int iSlow27 = std::min<int>(65536, std::max<int>(0, std::max<int>(0, iSlow10)));
		float fSlow28 = fSlow13 * (fSlow23 + -2.5f) + 1.0f;
		float fSlow29 = fConst8 * fSlow0;
		float fSlow30 = std::floor(fSlow29);
		int iSlow31 = int(fSlow30);
		int iSlow32 = std::min<int>(65536, std::max<int>(0, std::max<int>(0, iSlow31 + 2)));
		float fSlow33 = fSlow29 - fSlow30;
		float fSlow34 = Ffl_dimension_faustpower2_f(fSlow33);
		float fSlow35 = fSlow34 * (fSlow30 + (1.0f - fSlow29));
		float fSlow36 = fConst9 * fSlow0;
		float fSlow37 = std::floor(fSlow36);
		int iSlow38 = int(fSlow37);
		int iSlow39 = std::min<int>(65536, std::max<int>(0, std::max<int>(0, iSlow38 + 2)));
		float fSlow40 = fSlow36 - fSlow37;
		float fSlow41 = Ffl_dimension_faustpower2_f(fSlow40);
		float fSlow42 = fSlow41 * (fSlow37 + (1.0f - fSlow36));
		int iSlow43 = std::min<int>(65536, std::max<int>(0, std::max<int>(0, iSlow31 + 1)));
		float fSlow44 = 1.5f * fSlow33;
		float fSlow45 = fSlow33 * (2.0f - fSlow44) + 0.5f;
		int iSlow46 = std::min<int>(65536, std::max<int>(0, std::max<int>(0, iSlow31 + -1)));
		float fSlow47 = fSlow33 * (1.0f - 0.5f * fSlow33) + -0.5f;
		int iSlow48 = std::min<int>(65536, std::max<int>(0, std::max<int>(0, iSlow31)));
		float fSlow49 = fSlow34 * (fSlow44 + -2.5f) + 1.0f;
		int iSlow50 = std::min<int>(65536, std::max<int>(0, std::max<int>(0, iSlow38 + 1)));
		float fSlow51 = 1.5f * fSlow40;
		float fSlow52 = fSlow40 * (2.0f - fSlow51) + 0.5f;
		int iSlow53 = std::min<int>(65536, std::max<int>(0, std::max<int>(0, iSlow38 + -1)));
		float fSlow54 = fSlow40 * (1.0f - 0.5f * fSlow40) + -0.5f;
		int iSlow55 = std::min<int>(65536, std::max<int>(0, std::max<int>(0, iSlow38)));
		float fSlow56 = fSlow41 * (fSlow51 + -2.5f) + 1.0f;
		float fSlow57 = 0.5f * float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = fTemp1 + fTemp0;
			fVec0[IOTA0 & 65535] = fTemp2;
			iVec1[0] = 1;
			int iTemp3 = 1 - iVec1[1];
			int iTemp4 = iConst6 + iRec1[1];
			iRec0[0] = ((iTemp3) ? 0 : (iConst7 + iRec0[1] + (iTemp4 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp3) ? 0 : iTemp4 & 16777215);
			float fTemp5 = 3.7450704e-07f * float(iRec0[0] >> 6);
			float fTemp6 = fSlow57 * (std::sin(fTemp5) * (0.5f * (fSlow56 * fVec0[(IOTA0 - iSlow55) & 65535] + fSlow40 * (fSlow54 * fVec0[(IOTA0 - iSlow53) & 65535] + fSlow52 * fVec0[(IOTA0 - iSlow50) & 65535]) - (fSlow49 * fVec0[(IOTA0 - iSlow48) & 65535] + fSlow33 * (fSlow47 * fVec0[(IOTA0 - iSlow46) & 65535] + fSlow45 * fVec0[(IOTA0 - iSlow43) & 65535]))) - 0.25f * (fSlow42 * fVec0[(IOTA0 - iSlow39) & 65535] - fSlow35 * fVec0[(IOTA0 - iSlow32) & 65535])) + std::cos(fTemp5) * (0.5f * (fSlow28 * fVec0[(IOTA0 - iSlow27) & 65535] + fSlow12 * (fSlow26 * fVec0[(IOTA0 - iSlow25) & 65535] + fSlow24 * fVec0[(IOTA0 - iSlow22) & 65535]) - (fSlow21 * fVec0[(IOTA0 - iSlow20) & 65535] + fSlow5 * (fSlow19 * fVec0[(IOTA0 - iSlow18) & 65535] + fSlow17 * fVec0[(IOTA0 - iSlow15) & 65535]))) - 0.25f * (fSlow14 * fVec0[(IOTA0 - iSlow11) & 65535] - fSlow7 * fVec0[(IOTA0 - iSlow4) & 65535])));
			output0[i0] = FAUSTFLOAT(fTemp1 + fTemp6);
			output1[i0] = FAUSTFLOAT(fTemp0 - fTemp6);
			IOTA0 = IOTA0 + 1;
			iVec1[1] = iVec1[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
		}
	}
};
dsp* makeFfl_dimension()    { return new Ffl_dimension(); }

class Ffl_transpose : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	int IOTA0;
	float fVec0[131072];
	float fVec1[131072];
	int fSampleRate;
 public:
	Ffl_transpose() {}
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
		fHslider0 = FAUSTFLOAT(7.0f);
		fHslider1 = FAUSTFLOAT(1.5e+03f);
		fHslider2 = FAUSTFLOAT(4e+02f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 131072; l2 = l2 + 1) {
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
	virtual Ffl_transpose* clone() {
		return new Ffl_transpose();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Window", &fHslider1, FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(6e+03f), FAUSTFLOAT(5.8f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Fade", &fHslider2, FAUSTFLOAT(4e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.98f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "st");
		ui_interface->addHorizontalSlider("Shift", &fHslider0, FAUSTFLOAT(7.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.048f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(2.0f, 0.083333336f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		float fSlow2 = 1.0f / float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = std::fmod(fSlow1 + (fRec0[1] + 1.0f - fSlow0), fSlow1);
			float fTemp0 = std::min<float>(fSlow2 * fRec0[0], 1.0f);
			float fTemp1 = 1.0f - fTemp0;
			float fTemp2 = float(input0[i0]);
			fVec0[IOTA0 & 131071] = fTemp2;
			float fTemp3 = std::max<float>(0.0f, fSlow1 + fRec0[0]);
			int iTemp4 = int(std::min<float>(65537.0f, fTemp3));
			int iTemp5 = std::min<int>(65537, std::max<int>(0, iTemp4 + 1));
			float fTemp6 = std::floor(fTemp3);
			float fTemp7 = fTemp3 - fTemp6;
			float fTemp8 = fTemp6 + (1.0f - fTemp3);
			int iTemp9 = std::min<int>(65537, std::max<int>(0, iTemp4));
			float fTemp10 = std::max<float>(0.0f, fRec0[0]);
			int iTemp11 = int(std::min<float>(65537.0f, fTemp10));
			int iTemp12 = std::min<int>(65537, std::max<int>(0, iTemp11 + 1));
			float fTemp13 = std::floor(fTemp10);
			float fTemp14 = fTemp10 - fTemp13;
			float fTemp15 = fTemp13 + (1.0f - fTemp10);
			int iTemp16 = std::min<int>(65537, std::max<int>(0, iTemp11));
			output0[i0] = FAUSTFLOAT((fVec0[(IOTA0 - iTemp16) & 131071] * fTemp15 + fTemp14 * fVec0[(IOTA0 - iTemp12) & 131071]) * fTemp0 + (fVec0[(IOTA0 - iTemp9) & 131071] * fTemp8 + fTemp7 * fVec0[(IOTA0 - iTemp5) & 131071]) * fTemp1);
			float fTemp17 = float(input1[i0]);
			fVec1[IOTA0 & 131071] = fTemp17;
			output1[i0] = FAUSTFLOAT(fTemp0 * (fVec1[(IOTA0 - iTemp16) & 131071] * fTemp15 + fTemp14 * fVec1[(IOTA0 - iTemp12) & 131071]) + fTemp1 * (fTemp8 * fVec1[(IOTA0 - iTemp9) & 131071] + fTemp7 * fVec1[(IOTA0 - iTemp5) & 131071]));
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFfl_transpose()    { return new Ffl_transpose(); }

class Ffl_reverse : public dsp {
 private:
	int IOTA0;
	float fVec0[32768];
	FAUSTFLOAT fHslider0;
	int iRec0[2];
	FAUSTFLOAT fHslider1;
	float fVec1[32768];
	int fSampleRate;
 public:
	Ffl_reverse() {}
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
		fHslider0 = FAUSTFLOAT(1.2e+04f);
		fHslider1 = FAUSTFLOAT(0.7f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 32768; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
		for (int l2 = 0; l2 < 32768; l2 = l2 + 1) {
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
	virtual Ffl_reverse* clone() {
		return new Ffl_reverse();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Length", &fHslider0, FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(3.2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = int(fSlow0 + -1.0f);
		float fSlow2 = 1.0f / fSlow0;
		float fSlow3 = float(fHslider1);
		float fSlow4 = 4.0f * (fSlow3 / fSlow0);
		float fSlow5 = 1.0f - fSlow3;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[IOTA0 & 32767] = fTemp0;
			iRec0[0] = iRec0[1] + 2;
			int iTemp1 = iRec0[0] & iSlow1;
			int iTemp2 = int(std::min<float>(fSlow0, float(std::max<int>(0, iTemp1))));
			float fTemp3 = float(iTemp1);
			float fTemp4 = fTemp3 * (1.0f - fSlow2 * fTemp3);
			output0[i0] = FAUSTFLOAT(fSlow5 * fTemp0 + fSlow4 * fTemp4 * fVec0[(IOTA0 - iTemp2) & 32767]);
			float fTemp5 = float(input1[i0]);
			fVec1[IOTA0 & 32767] = fTemp5;
			output1[i0] = FAUSTFLOAT(fSlow5 * fTemp5 + fSlow4 * fTemp4 * fVec1[(IOTA0 - iTemp2) & 32767]);
			IOTA0 = IOTA0 + 1;
			iRec0[1] = iRec0[0];
		}
	}
};
dsp* makeFfl_reverse()    { return new Ffl_reverse(); }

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
