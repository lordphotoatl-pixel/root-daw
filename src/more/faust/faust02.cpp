// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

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
		float fSlow3 = 1.0f - fSlow1;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = fTemp1 + fTemp0;
			float fTemp3 = 0.5f * fTemp2;
			float fTemp4 = 0.5f * (fSlow0 * (fRec0[1] + fRec8[1]) + fTemp2 + fRec57[1] + fRec55[1]);
			fRec48[0] = fTemp4 - (fSlow0 * fRec0[1] + fTemp3);
			float fRec49 = fTemp4 - fRec57[1];
			fRec50[0] = fTemp4 - (fTemp3 + fSlow0 * fRec8[1]);
			float fRec51 = fTemp4 - fRec55[1];
			float fTemp5 = fTemp3 + fSlow0 * fRec1[1];
			float fTemp6 = 0.5f * (fTemp5 + fRec61[1] + fRec50[1] + fRec30[1]);
			fRec52[0] = fTemp6 - fTemp5;
			float fRec53 = fTemp6 - fRec61[1];
			float fRec54 = fTemp6 - fRec50[1];
			fRec55[0] = fTemp6 - fRec30[1];
			float fTemp7 = fSlow0 * fRec9[1];
			float fTemp8 = 0.5f * (fTemp7 + fRec34[1] + fTemp3 + fRec48[1] + fRec63[1]);
			float fRec56 = fTemp8 - fRec48[1];
			fRec57[0] = fTemp8 - fRec34[1];
			fRec58[0] = fTemp8 - (fTemp3 + fTemp7);
			float fRec59 = fTemp8 - fRec63[1];
			float fTemp9 = 0.5f * (fRec52[1] + fRec35[1] + fRec58[1] + fRec31[1]);
			float fRec60 = fTemp9 - fRec52[1];
			fRec61[0] = fTemp9 - fRec35[1];
			float fRec62 = fTemp9 - fRec58[1];
			fRec63[0] = fTemp9 - fRec31[1];
			fRec16[0] = fRec56;
			fRec17[0] = fRec59;
			float fRec18 = fRec49;
			float fRec19 = fRec53;
			fRec20[0] = fRec54;
			fRec21[0] = fRec62;
			float fRec22 = fRec51;
			float fRec23 = fRec60;
			float fTemp10 = fTemp3 + fSlow0 * fRec2[1];
			float fTemp11 = 0.5f * (fTemp10 + fRec73[1] + fRec20[1] + fRec71[1]);
			fRec64[0] = fTemp11 - fTemp10;
			float fRec65 = fTemp11 - fRec73[1];
			fRec66[0] = fTemp11 - fRec20[1];
			float fRec67 = fTemp11 - fRec71[1];
			float fTemp12 = 0.5f * (fSlow0 * (fRec3[1] + fRec12[1]) + fRec66[1] + fTemp2 + fRec77[1]);
			fRec68[0] = fTemp12 - (fTemp3 + fSlow0 * fRec3[1]);
			float fRec69 = fTemp12 - fRec77[1];
			float fRec70 = fTemp12 - fRec66[1];
			fRec71[0] = fTemp12 - (fTemp3 + fSlow0 * fRec12[1]);
			float fTemp13 = 0.5f * (fRec64[1] + fRec42[1] + fRec21[1] + fRec79[1]);
			float fRec72 = fTemp13 - fRec64[1];
			fRec73[0] = fTemp13 - fRec42[1];
			fRec74[0] = fTemp13 - fRec21[1];
			float fRec75 = fTemp13 - fRec79[1];
			float fTemp14 = fSlow0 * fRec13[1];
			float fTemp15 = 0.5f * (fTemp14 + fRec74[1] + fRec43[1] + fTemp3 + fRec68[1]);
			float fRec76 = fTemp15 - fRec68[1];
			fRec77[0] = fTemp15 - fRec43[1];
			float fRec78 = fTemp15 - fRec74[1];
			fRec79[0] = fTemp15 - (fTemp3 + fTemp14);
			fRec24[0] = fRec72;
			fRec25[0] = fRec75;
			float fRec26 = fRec65;
			float fRec27 = fRec69;
			float fRec28 = fRec70;
			float fRec29 = fRec78;
			fRec30[0] = fRec67;
			fRec31[0] = fRec76;
			float fTemp16 = fSlow0 * fRec10[1];
			float fTemp17 = 0.5f * (fTemp16 + fRec89[1] + fTemp3 + fRec16[1] + fRec87[1]);
			fRec80[0] = fTemp17 - fRec16[1];
			float fRec81 = fTemp17 - fRec89[1];
			fRec82[0] = fTemp17 - (fTemp3 + fTemp16);
			float fRec83 = fTemp17 - fRec87[1];
			float fTemp18 = 0.5f * (fRec17[1] + fRec93[1] + fRec82[1] + fRec46[1]);
			fRec84[0] = fTemp18 - fRec17[1];
			float fRec85 = fTemp18 - fRec93[1];
			float fRec86 = fTemp18 - fRec82[1];
			fRec87[0] = fTemp18 - fRec46[1];
			float fTemp19 = 0.5f * (fSlow0 * (fRec4[1] + fRec11[1]) + fTemp2 + fRec80[1] + fRec95[1]);
			float fRec88 = fTemp19 - fRec80[1];
			fRec89[0] = fTemp19 - (fTemp3 + fSlow0 * fRec4[1]);
			fRec90[0] = fTemp19 - (fTemp3 + fSlow0 * fRec11[1]);
			float fRec91 = fTemp19 - fRec95[1];
			float fTemp20 = fSlow0 * fRec5[1];
			float fTemp21 = 0.5f * (fTemp20 + fTemp3 + fRec84[1] + fRec90[1] + fRec47[1]);
			float fRec92 = fTemp21 - fRec84[1];
			fRec93[0] = fTemp21 - (fTemp3 + fTemp20);
			float fRec94 = fTemp21 - fRec90[1];
			fRec95[0] = fTemp21 - fRec47[1];
			float fRec32 = fRec88;
			float fRec33 = fRec91;
			fRec34[0] = fRec81;
			fRec35[0] = fRec85;
			fRec36[0] = fRec86;
			fRec37[0] = fRec94;
			float fRec38 = fRec83;
			float fRec39 = fRec92;
			float fTemp22 = 0.5f * (fRec24[1] + fRec105[1] + fRec36[1] + fRec103[1]);
			fRec96[0] = fTemp22 - fRec24[1];
			float fRec97 = fTemp22 - fRec105[1];
			fRec98[0] = fTemp22 - fRec36[1];
			float fRec99 = fTemp22 - fRec103[1];
			float fTemp23 = fSlow0 * fRec14[1];
			float fTemp24 = 0.5f * (fTemp23 + fRec98[1] + fRec109[1] + fTemp3 + fRec25[1]);
			fRec100[0] = fTemp24 - fRec25[1];
			float fRec101 = fTemp24 - fRec109[1];
			float fRec102 = fTemp24 - fRec98[1];
			fRec103[0] = fTemp24 - (fTemp3 + fTemp23);
			float fTemp25 = fSlow0 * fRec6[1];
			float fTemp26 = 0.5f * (fTemp25 + fTemp3 + fRec96[1] + fRec37[1] + fRec111[1]);
			float fRec104 = fTemp26 - fRec96[1];
			fRec105[0] = fTemp26 - (fTemp3 + fTemp25);
			fRec106[0] = fTemp26 - fRec37[1];
			float fRec107 = fTemp26 - fRec111[1];
			float fTemp27 = 0.5f * (fSlow0 * (fRec7[1] + fRec15[1]) + fRec106[1] + fTemp2 + fRec100[1]);
			float fRec108 = fTemp27 - fRec100[1];
			fRec109[0] = fTemp27 - (fTemp3 + fSlow0 * fRec7[1]);
			float fRec110 = fTemp27 - fRec106[1];
			fRec111[0] = fTemp27 - (fTemp3 + fSlow0 * fRec15[1]);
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
			float fTemp28 = fSlow2 * (fRec0[0] + fRec1[0] + fRec2[0] + fRec3[0] + fRec4[0] + fRec5[0] + fRec6[0] + fRec7[0] + fRec8[0] + fRec9[0] + fRec10[0] + fRec11[0] + fRec12[0] + fRec13[0] + fRec14[0] + fRec15[0]);
			output0[i0] = FAUSTFLOAT(fSlow3 * fTemp1 + fTemp28);
			output1[i0] = FAUSTFLOAT(fTemp28 + fSlow3 * fTemp0);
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
		float fSlow8 = 1.0f - fSlow6;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow4 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec0[0] >> 6);
			float fTemp3 = fTemp2 + (0.75f - std::floor(fTemp2 + 0.75f));
			fVec1[0] = fTemp3;
			float fTemp4 = float(input1[i0]);
			float fTemp5 = float(input0[i0]);
			float fTemp6 = fTemp5 + fTemp4;
			fVec2[IOTA0 & 131071] = fTemp6;
			iRec3[0] = 1103515245 * iRec3[1] + 12345;
			float fTemp7 = 2.3283064e-10f * float(iRec3[0]) + 0.5f;
			fRec2[0] = ((fTemp3 < fVec1[1]) ? fTemp7 : fRec2[1]);
			float fTemp8 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * fRec2[0] + 0.02f), 1.31e+05f));
			int iTemp9 = int(std::min<float>(131073.0f, fTemp8));
			float fTemp10 = std::floor(fTemp8);
			float fTemp11 = fTemp2 + (0.5f - std::floor(fTemp2 + 0.5f));
			fVec3[0] = fTemp11;
			fRec4[0] = ((fTemp11 < fVec3[1]) ? fTemp7 : fRec4[1]);
			float fTemp12 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * fRec4[0] + 0.02f), 1.31e+05f));
			int iTemp13 = int(std::min<float>(131073.0f, fTemp12));
			float fTemp14 = std::floor(fTemp12);
			float fTemp15 = fTemp2 + (0.25f - std::floor(fTemp2 + 0.25f));
			fVec4[0] = fTemp15;
			fRec5[0] = ((fTemp15 < fVec4[1]) ? fTemp7 : fRec5[1]);
			float fTemp16 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * fRec5[0] + 0.02f), 1.31e+05f));
			int iTemp17 = int(std::min<float>(131073.0f, fTemp16));
			float fTemp18 = std::floor(fTemp16);
			float fTemp19 = fTemp2 - std::floor(fTemp2);
			fVec5[0] = fTemp19;
			fRec6[0] = ((fTemp19 < fVec5[1]) ? fTemp7 : fRec6[1]);
			float fTemp20 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * fRec6[0] + 0.02f), 1.31e+05f));
			int iTemp21 = int(std::min<float>(131073.0f, fTemp20));
			float fTemp22 = std::floor(fTemp20);
			float fTemp23 = fSlow7 * ((fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp21))) & 131071] * (fTemp22 + (1.0f - fTemp20)) + (fTemp20 - fTemp22) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp21 + 1))) & 131071]) * Ffl_blower_faustpower2_f(std::sin(3.1415927f * fTemp19)) + (fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp17))) & 131071] * (fTemp18 + (1.0f - fTemp16)) + (fTemp16 - fTemp18) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp17 + 1))) & 131071]) * Ffl_blower_faustpower2_f(std::sin(3.1415927f * fTemp15)) + (fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp13))) & 131071] * (fTemp14 + (1.0f - fTemp12)) + (fTemp12 - fTemp14) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp13 + 1))) & 131071]) * Ffl_blower_faustpower2_f(std::sin(3.1415927f * fTemp11)) + (fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp9))) & 131071] * (fTemp10 + (1.0f - fTemp8)) + (fTemp8 - fTemp10) * fVec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp9 + 1))) & 131071]) * Ffl_blower_faustpower2_f(std::sin(3.1415927f * fTemp3)));
			output0[i0] = FAUSTFLOAT(fSlow8 * fTemp5 + fTemp23);
			output1[i0] = FAUSTFLOAT(fTemp23 + fSlow8 * fTemp4);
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
	float fRec5[2];
	FAUSTFLOAT fHslider0;
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	int iRec8[2];
	int iRec9[2];
	float fRec6[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider2;
	float fRec0[2];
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
		fHslider2 = FAUSTFLOAT(6e+03f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec5[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec8[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec9[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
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
	virtual Ffi_sawbrass* clone() {
		return new Ffi_sawbrass();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(6e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(15.5f));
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
		float fSlow10 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider2), 1.5676547f)));
		float fSlow11 = fSlow10 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow10 + 1.0f));
		float fSlow12 = 2.0f * fSlow11;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			fRec5[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0) + fRec5[1]);
			float fTemp0 = fSlow0 + fRec5[0];
			float fTemp1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (fSlow2 * fTemp0 + 5e+01f), 1.5676547f)));
			float fTemp2 = fTemp1 + 1.0f;
			int iTemp3 = iSlow7 + iRec9[1];
			int iTemp4 = iSlow8 + iRec8[1] + (iTemp3 >> 24);
			iRec8[0] = iTemp4 & 1073741823;
			iRec9[0] = iTemp3 & 16777215;
			int iRec10 = iTemp4;
			float fTemp5 = float(iRec10 & 1073741823);
			float fTemp6 = fTemp1 * (fSlow1 * fTemp0 * (2.0f * ((iRec10 > 1073741823) ? fSlow9 * fTemp5 + 1.0f : 9.313226e-10f * fTemp5) + -1.0f - fSlow4) - fRec6[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp1 + 1.0f));
			fRec6[0] = fRec6[1] + 2.0f * fTemp6;
			float fRec7 = fRec6[1] + fTemp6;
			float fTemp7 = fTemp1 * (fRec7 - (fTemp2 * fRec2[1] + fRec3[1])) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp1 * fTemp2 + 1.0f));
			fRec2[0] = fRec2[1] + 2.0f * fTemp7;
			float fTemp8 = fRec2[1] + fTemp7;
			float fTemp9 = fTemp1 * fTemp8;
			fRec3[0] = fRec3[1] + 2.0f * fTemp9;
			float fRec4 = fRec3[1] + fTemp9;
			float fTemp10 = 0.8f * fRec4 - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow12 * fTemp10;
			float fRec1 = fRec0[1] + fSlow11 * fTemp10;
			output0[i0] = FAUSTFLOAT(fRec1);
			fVec0[1] = fVec0[0];
			fRec5[1] = fRec5[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fRec6[1] = fRec6[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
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

static float Ffi_elec_faustpower2_f(float value) {
	return value * value;
}
class Ffi_elec : public dsp {
 private:
	int IOTA0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	float fRec25[3];
	float fRec29[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec30[2];
	float fConst4;
	float fConst5;
	int iRec34[2];
	float fRec31[2];
	float fRec32[2];
	FAUSTFLOAT fHslider2;
	float fRec35[4];
	float fRec36[2048];
	float fVec1[2];
	float fVec2[4];
	float fRec37[2];
	float fVec3[2048];
	float fRec21[2];
	float fRec17[2];
	float fRec13[2048];
	float fRec15[2];
	float fRec11[4];
	float fRec6[2];
	float fRec2[2048];
	float fRec0[2];
 public:
	Ffi_elec() {}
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
		fConst2 = 5815.7896f / fConst0;
		fConst3 = 0.0014705883f * fConst0;
		fConst4 = 0.002f * fConst0;
		fConst5 = 15.707963f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.8f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 3; l0 = l0 + 1) {
			fRec25[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec29[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec30[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec34[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec31[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec32[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 4; l7 = l7 + 1) {
			fRec35[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2048; l8 = l8 + 1) {
			fRec36[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fVec1[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 4; l10 = l10 + 1) {
			fVec2[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec37[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2048; l12 = l12 + 1) {
			fVec3[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec21[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec17[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2048; l15 = l15 + 1) {
			fRec13[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec15[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 4; l17 = l17 + 1) {
			fRec11[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec6[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2048; l19 = l19 + 1) {
			fRec2[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec0[l20] = 0.0f;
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
	virtual Ffi_elec* clone() {
		return new Ffi_elec();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Pick at", &fHslider0, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.0009f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = 3.4e+02f / fSlow1 - fConst2;
		float fSlow3 = fConst3 * fSlow2 * (1.0f - fSlow0);
		float fSlow4 = fSlow3 + -1.499995f;
		int iSlow5 = int(std::min<float>(fConst1, std::max<float>(-4.0f, fSlow4)));
		int iSlow6 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 4))));
		int iSlow7 = iSlow6 + 1;
		float fSlow8 = std::floor(fSlow4);
		float fSlow9 = fSlow3 + (-3.0f - fSlow8);
		float fSlow10 = fSlow3 + (-2.0f - fSlow8);
		float fSlow11 = fSlow3 + (-1.0f - fSlow8);
		float fSlow12 = fSlow3 - fSlow8;
		float fSlow13 = fSlow12 * fSlow11;
		float fSlow14 = fSlow13 * fSlow10;
		float fSlow15 = 0.041666668f * fSlow14 * fSlow9;
		int iSlow16 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 3))));
		int iSlow17 = iSlow16 + 1;
		float fSlow18 = 0.16666667f * fSlow14;
		int iSlow19 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 2))));
		int iSlow20 = iSlow19 + 1;
		float fSlow21 = 0.25f * fSlow13;
		int iSlow22 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 1))));
		int iSlow23 = iSlow22 + 1;
		float fSlow24 = 0.16666667f * fSlow12;
		int iSlow25 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5))));
		int iSlow26 = iSlow25 + 1;
		float fSlow27 = 0.041666668f * fSlow11;
		float fSlow28 = fSlow3 + (-4.0f - fSlow8);
		float fSlow29 = float(fButton0);
		float fSlow30 = 1.0f / std::max<float>(1.0f, fConst4 * Ffi_elec_faustpower2_f(1.0f - 0.0005f * fSlow1));
		float fSlow31 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * fSlow1, 1.5676547f)));
		float fSlow32 = fSlow31 + 1.4142135f;
		float fSlow33 = fSlow31 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow31 * fSlow32 + 1.0f));
		float fSlow34 = 2.0f * fSlow33;
		float fSlow35 = 2.0f * fSlow31;
		float fSlow36 = float(fHslider2);
		float fSlow37 = fConst3 * fSlow0 * fSlow2;
		float fSlow38 = fSlow37 + -1.499995f;
		int iSlow39 = int(std::min<float>(fConst1, std::max<float>(-4.0f, fSlow38)));
		int iSlow40 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 4))));
		int iSlow41 = iSlow40 + 2;
		float fSlow42 = std::floor(fSlow38);
		float fSlow43 = fSlow37 + (-3.0f - fSlow42);
		float fSlow44 = fSlow37 + (-2.0f - fSlow42);
		float fSlow45 = fSlow37 + (-1.0f - fSlow42);
		float fSlow46 = fSlow37 - fSlow42;
		float fSlow47 = fSlow46 * fSlow45;
		float fSlow48 = fSlow47 * fSlow44;
		float fSlow49 = 0.041666668f * fSlow48 * fSlow43;
		int iSlow50 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 3))));
		int iSlow51 = iSlow50 + 2;
		float fSlow52 = 0.16666667f * fSlow48;
		int iSlow53 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 2))));
		int iSlow54 = iSlow53 + 2;
		float fSlow55 = 0.25f * fSlow47;
		int iSlow56 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 1))));
		int iSlow57 = iSlow56 + 2;
		float fSlow58 = 0.16666667f * fSlow46;
		int iSlow59 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39))));
		int iSlow60 = iSlow59 + 2;
		float fSlow61 = 0.041666668f * fSlow45;
		float fSlow62 = fSlow37 + (-4.0f - fSlow42);
		int iSlow63 = iSlow40 + 1;
		int iSlow64 = iSlow50 + 1;
		int iSlow65 = iSlow53 + 1;
		int iSlow66 = iSlow56 + 1;
		int iSlow67 = iSlow59 + 1;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fRec10 = -(0.9973053f * (0.9f * fRec11[2] + 0.05f * (fRec11[1] + fRec11[3])));
			fRec25[0] = fSlow28 * (fSlow9 * (fSlow10 * (fSlow27 * fRec2[(IOTA0 - iSlow26) & 2047] - fSlow24 * fRec2[(IOTA0 - iSlow23) & 2047]) + fSlow21 * fRec2[(IOTA0 - iSlow20) & 2047]) - fSlow18 * fRec2[(IOTA0 - iSlow17) & 2047]) + fSlow15 * fRec2[(IOTA0 - iSlow7) & 2047];
			fRec29[0] = 0.05f * (fRec29[1] + std::min<float>(3.4028235e+38f, fRec25[2] - fRec25[1]));
			float fRec26 = fRec29[0] + fRec25[1];
			fVec0[0] = fSlow29;
			iRec30[0] = (iRec30[1] + (iRec30[1] > 0)) * (fSlow29 <= fVec0[1]) + (fSlow29 > fVec0[1]);
			float fTemp0 = fSlow30 * float(iRec30[0]);
			iRec34[0] = 1103515245 * iRec34[1] + 12345;
			float fTemp1 = 4.656613e-10f * float(iRec34[0]);
			float fTemp2 = fTemp1 - (fSlow32 * fRec31[1] + fRec32[1]);
			fRec31[0] = fRec31[1] + fSlow34 * fTemp2;
			float fTemp3 = fRec31[1] + fSlow33 * fTemp2;
			fRec32[0] = fRec32[1] + fSlow35 * fTemp3;
			float fRec33 = fRec32[1] + fSlow31 * fTemp3;
			float fTemp4 = fSlow36 * fRec33 * std::max<float>(0.0f, std::min<float>(fTemp0, 2.0f - fTemp0));
			fRec35[0] = fRec0[1];
			fRec36[IOTA0 & 2047] = -(0.9973053f * (0.9f * fRec35[2] + 0.05f * (fRec35[1] + fRec35[3])));
			fVec1[0] = fSlow62 * (fSlow43 * (fSlow44 * (fSlow61 * fRec36[(IOTA0 - iSlow60) & 2047] - fSlow58 * fRec36[(IOTA0 - iSlow57) & 2047]) + fSlow55 * fRec36[(IOTA0 - iSlow54) & 2047]) - fSlow52 * fRec36[(IOTA0 - iSlow51) & 2047]) + fSlow49 * fRec36[(IOTA0 - iSlow41) & 2047];
			float fTemp5 = fVec1[1] + fTemp4;
			fVec2[0] = fTemp5;
			fRec37[0] = 0.05f * (fRec37[1] + std::min<float>(3.4028235e+38f, fVec2[3] - fVec2[2]));
			float fTemp6 = fRec37[0] + fVec2[2];
			fVec3[IOTA0 & 2047] = fTemp6;
			float fRec27 = fSlow28 * (fSlow9 * (fSlow10 * (fSlow27 * fVec3[(IOTA0 - iSlow25) & 2047] - fSlow24 * fVec3[(IOTA0 - iSlow22) & 2047]) + fSlow21 * fVec3[(IOTA0 - iSlow19) & 2047]) - fSlow18 * fVec3[(IOTA0 - iSlow16) & 2047]) + fSlow15 * fVec3[(IOTA0 - iSlow6) & 2047];
			float fRec28 = fVec2[1] + fRec21[1];
			fRec21[0] = fRec26;
			float fRec22 = fRec21[1];
			float fRec23 = fRec27;
			float fRec24 = fRec28;
			fRec17[0] = fRec22;
			float fRec18 = fTemp4 + fRec17[1];
			float fRec19 = fRec23;
			float fRec20 = fRec24;
			fRec13[IOTA0 & 2047] = fRec18;
			float fRec14 = fSlow62 * (fSlow43 * (fSlow44 * (fSlow61 * fRec13[(IOTA0 - iSlow67) & 2047] - fSlow58 * fRec13[(IOTA0 - iSlow66) & 2047]) + fSlow55 * fRec13[(IOTA0 - iSlow65) & 2047]) - fSlow52 * fRec13[(IOTA0 - iSlow64) & 2047]) + fSlow49 * fRec13[(IOTA0 - iSlow63) & 2047];
			fRec15[0] = fRec19;
			float fRec16 = fRec20;
			fRec11[0] = fRec15[1];
			float fRec12 = fRec16;
			fRec6[0] = fRec10;
			float fRec7 = fRec6[1];
			float fRec8 = fRec11[0];
			float fRec9 = fRec12;
			fRec2[IOTA0 & 2047] = fRec7;
			float fRec3 = fRec14;
			float fRec4 = fRec8;
			float fRec5 = fRec9;
			fRec0[0] = fRec3;
			float fRec1 = fRec5;
			output0[i0] = FAUSTFLOAT(1.2f * fRec1);
			IOTA0 = IOTA0 + 1;
			fRec25[2] = fRec25[1];
			fRec25[1] = fRec25[0];
			fRec29[1] = fRec29[0];
			fVec0[1] = fVec0[0];
			iRec30[1] = iRec30[0];
			iRec34[1] = iRec34[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec35[j0] = fRec35[j0 - 1];
			}
			fVec1[1] = fVec1[0];
			for (int j1 = 3; j1 > 0; j1 = j1 - 1) {
				fVec2[j1] = fVec2[j1 - 1];
			}
			fRec37[1] = fRec37[0];
			fRec21[1] = fRec21[0];
			fRec17[1] = fRec17[0];
			fRec15[1] = fRec15[0];
			for (int j2 = 3; j2 > 0; j2 = j2 - 1) {
				fRec11[j2] = fRec11[j2 - 1];
			}
			fRec6[1] = fRec6[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFfi_elec()    { return new Ffi_elec(); }

static float Ffi_steel_faustpower2_f(float value) {
	return value * value;
}
class Ffi_steel : public dsp {
 private:
	int iRec10[2];
	int IOTA0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst3;
	float fRec22[3];
	float fRec25[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec26[2];
	float fConst4;
	float fConst5;
	int iRec30[2];
	float fRec27[2];
	float fRec28[2];
	FAUSTFLOAT fHslider2;
	float fRec31[4];
	float fRec32[2048];
	float fVec1[2];
	float fVec2[3];
	float fRec33[2];
	float fVec3[2048];
	float fRec19[2];
	float fRec16[2048];
	float fRec18[2];
	float fRec15[4];
	int iRec6[2];
	float fRec2[2048];
	float fRec0[2];
 public:
	Ffi_steel() {}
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
		fConst2 = 4795.7896f / fConst0;
		fConst3 = 0.0014705883f * fConst0;
		fConst4 = 0.002f * fConst0;
		fConst5 = 15.707963f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec10[l0] = 0;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 3; l1 = l1 + 1) {
			fRec22[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec25[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec26[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec30[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec27[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec28[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 4; l8 = l8 + 1) {
			fRec31[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2048; l9 = l9 + 1) {
			fRec32[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec1[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 3; l11 = l11 + 1) {
			fVec2[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec33[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2048; l13 = l13 + 1) {
			fVec3[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec19[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2048; l15 = l15 + 1) {
			fRec16[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec18[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 4; l17 = l17 + 1) {
			fRec15[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec6[l18] = 0;
		}
		for (int l19 = 0; l19 < 2048; l19 = l19 + 1) {
			fRec2[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec0[l20] = 0.0f;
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
	virtual Ffi_steel* clone() {
		return new Ffi_steel();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Pick at", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.0009f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 3.4e+02f / fSlow0 - fConst2;
		float fSlow2 = float(fHslider1);
		float fSlow3 = fConst3 * (1.0f - fSlow2) * fSlow1;
		float fSlow4 = fSlow3 + -1.499995f;
		int iSlow5 = int(std::min<float>(fConst1, std::max<float>(-4.0f, fSlow4)));
		int iSlow6 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 4))));
		int iSlow7 = iSlow6 + 1;
		float fSlow8 = std::floor(fSlow4);
		float fSlow9 = fSlow3 + (-3.0f - fSlow8);
		float fSlow10 = fSlow3 + (-2.0f - fSlow8);
		float fSlow11 = fSlow3 + (-1.0f - fSlow8);
		float fSlow12 = fSlow3 - fSlow8;
		float fSlow13 = fSlow12 * fSlow11;
		float fSlow14 = fSlow13 * fSlow10;
		float fSlow15 = 0.041666668f * fSlow14 * fSlow9;
		int iSlow16 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 3))));
		int iSlow17 = iSlow16 + 1;
		float fSlow18 = 0.16666667f * fSlow14;
		int iSlow19 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 2))));
		int iSlow20 = iSlow19 + 1;
		float fSlow21 = 0.25f * fSlow13;
		int iSlow22 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 1))));
		int iSlow23 = iSlow22 + 1;
		float fSlow24 = 0.16666667f * fSlow12;
		int iSlow25 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5))));
		int iSlow26 = iSlow25 + 1;
		float fSlow27 = 0.041666668f * fSlow11;
		float fSlow28 = fSlow3 + (-4.0f - fSlow8);
		float fSlow29 = float(fButton0);
		float fSlow30 = 1.0f / std::max<float>(1.0f, fConst4 * Ffi_steel_faustpower2_f(1.0f - 0.00033333333f * fSlow0));
		float fSlow31 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * fSlow0, 1.5676547f)));
		float fSlow32 = fSlow31 + 1.4142135f;
		float fSlow33 = fSlow31 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow31 * fSlow32 + 1.0f));
		float fSlow34 = 2.0f * fSlow33;
		float fSlow35 = 2.0f * fSlow31;
		float fSlow36 = float(fHslider2);
		float fSlow37 = fConst3 * fSlow2 * fSlow1;
		float fSlow38 = fSlow37 + -1.499995f;
		int iSlow39 = int(std::min<float>(fConst1, std::max<float>(-4.0f, fSlow38)));
		int iSlow40 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 4))));
		int iSlow41 = iSlow40 + 2;
		float fSlow42 = std::floor(fSlow38);
		float fSlow43 = fSlow37 + (-3.0f - fSlow42);
		float fSlow44 = fSlow37 + (-2.0f - fSlow42);
		float fSlow45 = fSlow37 + (-1.0f - fSlow42);
		float fSlow46 = fSlow37 - fSlow42;
		float fSlow47 = fSlow46 * fSlow45;
		float fSlow48 = fSlow47 * fSlow44;
		float fSlow49 = 0.041666668f * fSlow48 * fSlow43;
		int iSlow50 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 3))));
		int iSlow51 = iSlow50 + 2;
		float fSlow52 = 0.16666667f * fSlow48;
		int iSlow53 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 2))));
		int iSlow54 = iSlow53 + 2;
		float fSlow55 = 0.25f * fSlow47;
		int iSlow56 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 1))));
		int iSlow57 = iSlow56 + 2;
		float fSlow58 = 0.16666667f * fSlow46;
		int iSlow59 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39))));
		int iSlow60 = iSlow59 + 2;
		float fSlow61 = 0.041666668f * fSlow45;
		float fSlow62 = fSlow37 + (-4.0f - fSlow42);
		int iSlow63 = iSlow40 + 1;
		int iSlow64 = iSlow50 + 1;
		int iSlow65 = iSlow53 + 1;
		int iSlow66 = iSlow56 + 1;
		int iSlow67 = iSlow59 + 1;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iRec10[0] = 0;
			int iRec11 = iRec10[1];
			float fRec14 = float(iRec6[1]) - 0.9978437f * (0.7f * fRec15[2] + 0.15f * (fRec15[1] + fRec15[3]));
			fRec22[0] = fSlow28 * (fSlow9 * (fSlow10 * (fSlow27 * fRec2[(IOTA0 - iSlow26) & 2047] - fSlow24 * fRec2[(IOTA0 - iSlow23) & 2047]) + fSlow21 * fRec2[(IOTA0 - iSlow20) & 2047]) - fSlow18 * fRec2[(IOTA0 - iSlow17) & 2047]) + fSlow15 * fRec2[(IOTA0 - iSlow7) & 2047];
			fRec25[0] = 0.05f * (fRec25[1] + std::min<float>(3.4028235e+38f, fRec22[2] - fRec22[1]));
			float fRec23 = fRec25[0] + fRec22[1];
			fVec0[0] = fSlow29;
			iRec26[0] = (iRec26[1] + (iRec26[1] > 0)) * (fSlow29 <= fVec0[1]) + (fSlow29 > fVec0[1]);
			float fTemp0 = fSlow30 * float(iRec26[0]);
			iRec30[0] = 1103515245 * iRec30[1] + 12345;
			float fTemp1 = 4.656613e-10f * float(iRec30[0]);
			float fTemp2 = fTemp1 - (fSlow32 * fRec27[1] + fRec28[1]);
			fRec27[0] = fRec27[1] + fSlow34 * fTemp2;
			float fTemp3 = fRec27[1] + fSlow33 * fTemp2;
			fRec28[0] = fRec28[1] + fSlow35 * fTemp3;
			float fRec29 = fRec28[1] + fSlow31 * fTemp3;
			float fTemp4 = fSlow36 * fRec29 * std::max<float>(0.0f, std::min<float>(fTemp0, 2.0f - fTemp0));
			fRec31[0] = fRec0[1];
			fRec32[IOTA0 & 2047] = -(0.9978437f * (0.7f * fRec31[2] + 0.15f * (fRec31[1] + fRec31[3])));
			fVec1[0] = fSlow62 * (fSlow43 * (fSlow44 * (fSlow61 * fRec32[(IOTA0 - iSlow60) & 2047] - fSlow58 * fRec32[(IOTA0 - iSlow57) & 2047]) + fSlow55 * fRec32[(IOTA0 - iSlow54) & 2047]) - fSlow52 * fRec32[(IOTA0 - iSlow51) & 2047]) + fSlow49 * fRec32[(IOTA0 - iSlow41) & 2047];
			float fTemp5 = fVec1[1] + fTemp4;
			fVec2[0] = fTemp5;
			fRec33[0] = 0.05f * (fRec33[1] + std::min<float>(3.4028235e+38f, fVec2[2] - fVec2[1]));
			float fTemp6 = fRec33[0] + fVec2[1];
			fVec3[IOTA0 & 2047] = fTemp6;
			float fRec24 = fSlow28 * (fSlow9 * (fSlow10 * (fSlow27 * fVec3[(IOTA0 - iSlow25) & 2047] - fSlow24 * fVec3[(IOTA0 - iSlow22) & 2047]) + fSlow21 * fVec3[(IOTA0 - iSlow19) & 2047]) - fSlow18 * fVec3[(IOTA0 - iSlow16) & 2047]) + fSlow15 * fVec3[(IOTA0 - iSlow6) & 2047];
			fRec19[0] = fRec23;
			float fRec20 = fTemp4 + fRec19[1];
			float fRec21 = fRec24;
			fRec16[IOTA0 & 2047] = fRec20;
			float fRec17 = fSlow62 * (fSlow43 * (fSlow44 * (fSlow61 * fRec16[(IOTA0 - iSlow67) & 2047] - fSlow58 * fRec16[(IOTA0 - iSlow66) & 2047]) + fSlow55 * fRec16[(IOTA0 - iSlow65) & 2047]) - fSlow52 * fRec16[(IOTA0 - iSlow64) & 2047]) + fSlow49 * fRec16[(IOTA0 - iSlow63) & 2047];
			fRec18[0] = fRec21;
			fRec15[0] = fRec18[1];
			float fRec12 = fRec15[1];
			float fRec13 = fRec15[1];
			iRec6[0] = iRec11;
			float fRec7 = fRec14;
			float fRec8 = fRec12;
			float fRec9 = fRec13;
			fRec2[IOTA0 & 2047] = fRec7;
			float fRec3 = fRec17;
			float fRec4 = fRec8;
			float fRec5 = fRec9;
			fRec0[0] = fRec3;
			float fRec1 = fRec5;
			output0[i0] = FAUSTFLOAT(1.5f * fRec1);
			iRec10[1] = iRec10[0];
			IOTA0 = IOTA0 + 1;
			fRec22[2] = fRec22[1];
			fRec22[1] = fRec22[0];
			fRec25[1] = fRec25[0];
			fVec0[1] = fVec0[0];
			iRec26[1] = iRec26[0];
			iRec30[1] = iRec30[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec31[j0] = fRec31[j0 - 1];
			}
			fVec1[1] = fVec1[0];
			fVec2[2] = fVec2[1];
			fVec2[1] = fVec2[0];
			fRec33[1] = fRec33[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			for (int j1 = 3; j1 > 0; j1 = j1 - 1) {
				fRec15[j1] = fRec15[j1 - 1];
			}
			iRec6[1] = iRec6[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFfi_steel()    { return new Ffi_steel(); }

static float Ffi_nylon_faustpower2_f(float value) {
	return value * value;
}
class Ffi_nylon : public dsp {
 private:
	int iRec10[2];
	int IOTA0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst3;
	float fRec22[3];
	float fRec25[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec26[2];
	float fConst4;
	float fConst5;
	int iRec30[2];
	float fRec27[2];
	float fRec28[2];
	FAUSTFLOAT fHslider2;
	float fRec31[4];
	float fRec32[2048];
	float fVec1[2];
	float fVec2[3];
	float fRec33[2];
	float fVec3[2048];
	float fRec19[2];
	float fRec16[2048];
	float fRec18[2];
	float fRec15[4];
	int iRec6[2];
	float fRec2[2048];
	float fRec0[2];
 public:
	Ffi_nylon() {}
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
		fConst2 = 5213.3335f / fConst0;
		fConst3 = 0.0014705883f * fConst0;
		fConst4 = 0.002f * fConst0;
		fConst5 = 15.707963f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec10[l0] = 0;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 3; l1 = l1 + 1) {
			fRec22[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec25[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec26[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec30[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec27[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec28[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 4; l8 = l8 + 1) {
			fRec31[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2048; l9 = l9 + 1) {
			fRec32[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec1[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 3; l11 = l11 + 1) {
			fVec2[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec33[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2048; l13 = l13 + 1) {
			fVec3[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec19[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2048; l15 = l15 + 1) {
			fRec16[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec18[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 4; l17 = l17 + 1) {
			fRec15[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec6[l18] = 0;
		}
		for (int l19 = 0; l19 < 2048; l19 = l19 + 1) {
			fRec2[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec0[l20] = 0.0f;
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
	virtual Ffi_nylon* clone() {
		return new Ffi_nylon();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Pick at", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.0009f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 3.4e+02f / fSlow0 - fConst2;
		float fSlow2 = float(fHslider1);
		float fSlow3 = fConst3 * (1.0f - fSlow2) * fSlow1;
		float fSlow4 = fSlow3 + -1.499995f;
		int iSlow5 = int(std::min<float>(fConst1, std::max<float>(-4.0f, fSlow4)));
		int iSlow6 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 4))));
		int iSlow7 = iSlow6 + 1;
		float fSlow8 = std::floor(fSlow4);
		float fSlow9 = fSlow3 + (-3.0f - fSlow8);
		float fSlow10 = fSlow3 + (-2.0f - fSlow8);
		float fSlow11 = fSlow3 + (-1.0f - fSlow8);
		float fSlow12 = fSlow3 - fSlow8;
		float fSlow13 = fSlow12 * fSlow11;
		float fSlow14 = fSlow13 * fSlow10;
		float fSlow15 = 0.041666668f * fSlow14 * fSlow9;
		int iSlow16 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 3))));
		int iSlow17 = iSlow16 + 1;
		float fSlow18 = 0.16666667f * fSlow14;
		int iSlow19 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 2))));
		int iSlow20 = iSlow19 + 1;
		float fSlow21 = 0.25f * fSlow13;
		int iSlow22 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 1))));
		int iSlow23 = iSlow22 + 1;
		float fSlow24 = 0.16666667f * fSlow12;
		int iSlow25 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5))));
		int iSlow26 = iSlow25 + 1;
		float fSlow27 = 0.041666668f * fSlow11;
		float fSlow28 = fSlow3 + (-4.0f - fSlow8);
		float fSlow29 = float(fButton0);
		float fSlow30 = 1.0f / std::max<float>(1.0f, fConst4 * Ffi_nylon_faustpower2_f(1.0f - 0.00033333333f * fSlow0));
		float fSlow31 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * fSlow0, 1.5676547f)));
		float fSlow32 = fSlow31 + 1.4142135f;
		float fSlow33 = fSlow31 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow31 * fSlow32 + 1.0f));
		float fSlow34 = 2.0f * fSlow33;
		float fSlow35 = 2.0f * fSlow31;
		float fSlow36 = float(fHslider2);
		float fSlow37 = fConst3 * fSlow2 * fSlow1;
		float fSlow38 = fSlow37 + -1.499995f;
		int iSlow39 = int(std::min<float>(fConst1, std::max<float>(-4.0f, fSlow38)));
		int iSlow40 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 4))));
		int iSlow41 = iSlow40 + 2;
		float fSlow42 = std::floor(fSlow38);
		float fSlow43 = fSlow37 + (-3.0f - fSlow42);
		float fSlow44 = fSlow37 + (-2.0f - fSlow42);
		float fSlow45 = fSlow37 + (-1.0f - fSlow42);
		float fSlow46 = fSlow37 - fSlow42;
		float fSlow47 = fSlow46 * fSlow45;
		float fSlow48 = fSlow47 * fSlow44;
		float fSlow49 = 0.041666668f * fSlow48 * fSlow43;
		int iSlow50 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 3))));
		int iSlow51 = iSlow50 + 2;
		float fSlow52 = 0.16666667f * fSlow48;
		int iSlow53 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 2))));
		int iSlow54 = iSlow53 + 2;
		float fSlow55 = 0.25f * fSlow47;
		int iSlow56 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 1))));
		int iSlow57 = iSlow56 + 2;
		float fSlow58 = 0.16666667f * fSlow46;
		int iSlow59 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39))));
		int iSlow60 = iSlow59 + 2;
		float fSlow61 = 0.041666668f * fSlow45;
		float fSlow62 = fSlow37 + (-4.0f - fSlow42);
		int iSlow63 = iSlow40 + 1;
		int iSlow64 = iSlow50 + 1;
		int iSlow65 = iSlow53 + 1;
		int iSlow66 = iSlow56 + 1;
		int iSlow67 = iSlow59 + 1;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iRec10[0] = 0;
			int iRec11 = iRec10[1];
			float fRec14 = float(iRec6[1]) - 0.9978437f * (0.7f * fRec15[2] + 0.15f * (fRec15[1] + fRec15[3]));
			fRec22[0] = fSlow28 * (fSlow9 * (fSlow10 * (fSlow27 * fRec2[(IOTA0 - iSlow26) & 2047] - fSlow24 * fRec2[(IOTA0 - iSlow23) & 2047]) + fSlow21 * fRec2[(IOTA0 - iSlow20) & 2047]) - fSlow18 * fRec2[(IOTA0 - iSlow17) & 2047]) + fSlow15 * fRec2[(IOTA0 - iSlow7) & 2047];
			fRec25[0] = 0.4f * (fRec25[1] + std::min<float>(3.4028235e+38f, fRec22[2] - fRec22[1]));
			float fRec23 = fRec25[0] + fRec22[1];
			fVec0[0] = fSlow29;
			iRec26[0] = (iRec26[1] + (iRec26[1] > 0)) * (fSlow29 <= fVec0[1]) + (fSlow29 > fVec0[1]);
			float fTemp0 = fSlow30 * float(iRec26[0]);
			iRec30[0] = 1103515245 * iRec30[1] + 12345;
			float fTemp1 = 4.656613e-10f * float(iRec30[0]);
			float fTemp2 = fTemp1 - (fSlow32 * fRec27[1] + fRec28[1]);
			fRec27[0] = fRec27[1] + fSlow34 * fTemp2;
			float fTemp3 = fRec27[1] + fSlow33 * fTemp2;
			fRec28[0] = fRec28[1] + fSlow35 * fTemp3;
			float fRec29 = fRec28[1] + fSlow31 * fTemp3;
			float fTemp4 = fSlow36 * fRec29 * std::max<float>(0.0f, std::min<float>(fTemp0, 2.0f - fTemp0));
			fRec31[0] = fRec0[1];
			fRec32[IOTA0 & 2047] = -(0.9978437f * (0.7f * fRec31[2] + 0.15f * (fRec31[1] + fRec31[3])));
			fVec1[0] = fSlow62 * (fSlow43 * (fSlow44 * (fSlow61 * fRec32[(IOTA0 - iSlow60) & 2047] - fSlow58 * fRec32[(IOTA0 - iSlow57) & 2047]) + fSlow55 * fRec32[(IOTA0 - iSlow54) & 2047]) - fSlow52 * fRec32[(IOTA0 - iSlow51) & 2047]) + fSlow49 * fRec32[(IOTA0 - iSlow41) & 2047];
			float fTemp5 = fVec1[1] + fTemp4;
			fVec2[0] = fTemp5;
			fRec33[0] = 0.4f * (fRec33[1] + std::min<float>(3.4028235e+38f, fVec2[2] - fVec2[1]));
			float fTemp6 = fRec33[0] + fVec2[1];
			fVec3[IOTA0 & 2047] = fTemp6;
			float fRec24 = fSlow28 * (fSlow9 * (fSlow10 * (fSlow27 * fVec3[(IOTA0 - iSlow25) & 2047] - fSlow24 * fVec3[(IOTA0 - iSlow22) & 2047]) + fSlow21 * fVec3[(IOTA0 - iSlow19) & 2047]) - fSlow18 * fVec3[(IOTA0 - iSlow16) & 2047]) + fSlow15 * fVec3[(IOTA0 - iSlow6) & 2047];
			fRec19[0] = fRec23;
			float fRec20 = fTemp4 + fRec19[1];
			float fRec21 = fRec24;
			fRec16[IOTA0 & 2047] = fRec20;
			float fRec17 = fSlow62 * (fSlow43 * (fSlow44 * (fSlow61 * fRec16[(IOTA0 - iSlow67) & 2047] - fSlow58 * fRec16[(IOTA0 - iSlow66) & 2047]) + fSlow55 * fRec16[(IOTA0 - iSlow65) & 2047]) - fSlow52 * fRec16[(IOTA0 - iSlow64) & 2047]) + fSlow49 * fRec16[(IOTA0 - iSlow63) & 2047];
			fRec18[0] = fRec21;
			fRec15[0] = fRec18[1];
			float fRec12 = fRec15[1];
			float fRec13 = fRec15[1];
			iRec6[0] = iRec11;
			float fRec7 = fRec14;
			float fRec8 = fRec12;
			float fRec9 = fRec13;
			fRec2[IOTA0 & 2047] = fRec7;
			float fRec3 = fRec17;
			float fRec4 = fRec8;
			float fRec5 = fRec9;
			fRec0[0] = fRec3;
			float fRec1 = fRec5;
			output0[i0] = FAUSTFLOAT(1.5f * fRec1);
			iRec10[1] = iRec10[0];
			IOTA0 = IOTA0 + 1;
			fRec22[2] = fRec22[1];
			fRec22[1] = fRec22[0];
			fRec25[1] = fRec25[0];
			fVec0[1] = fVec0[0];
			iRec26[1] = iRec26[0];
			iRec30[1] = iRec30[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec31[j0] = fRec31[j0 - 1];
			}
			fVec1[1] = fVec1[0];
			fVec2[2] = fVec2[1];
			fVec2[1] = fVec2[0];
			fRec33[1] = fRec33[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			for (int j1 = 3; j1 > 0; j1 = j1 - 1) {
				fRec15[j1] = fRec15[j1 - 1];
			}
			iRec6[1] = iRec6[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFfi_nylon()    { return new Ffi_nylon(); }

/* link with : "" */
static float Ffi_morph_faustpower2_f(float value) {
	return value * value;
}
class Ffi_morph : public dsp {
 private:
	int iRec14[2];
	float fRec18[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	int IOTA0;
	float fConst4;
	float fConst5;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst6;
	float fRec28[3];
	float fRec31[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec32[2];
	float fConst7;
	float fConst8;
	int iRec36[2];
	float fRec33[2];
	float fRec34[2];
	FAUSTFLOAT fHslider4;
	float fRec37[4];
	float fRec38[2048];
	float fVec1[2];
	float fVec2[3];
	float fRec39[2];
	float fVec3[2048];
	float fRec25[2];
	float fRec22[2048];
	float fRec24[2];
	float fRec21[4];
	float fRec19[2];
	float fRec40[2];
	float fRec41[2];
	float fRec42[2];
	float fRec43[2];
	float fRec44[2];
	float fRec45[2];
	float fRec46[2];
	float fRec47[2];
	float fRec48[2];
	float fRec49[2];
	float fRec50[2];
	float fRec51[2];
	float fRec52[2];
	float fRec53[2];
	float fRec54[2];
	float fRec55[2];
	float fRec56[2];
	float fRec57[2];
	float fRec58[2];
	float fRec59[2];
	float fRec60[2];
	float fRec61[2];
	float fRec62[2];
	float fRec63[2];
	float fRec64[2];
	float fRec65[2];
	float fRec66[2];
	float fRec67[2];
	float fRec68[2];
	float fRec69[2];
	float fRec70[2];
	float fRec71[2];
	float fRec72[2];
	float fRec73[2];
	float fRec74[2];
	float fRec75[2];
	float fRec76[2];
	float fRec77[2];
	float fRec78[2];
	float fRec79[2];
	float fRec80[2];
	float fRec81[2];
	float fRec82[2];
	float fRec83[2];
	float fRec84[2];
	float fRec85[2];
	float fRec86[2];
	float fRec87[2];
	float fRec88[2];
	float fRec89[2];
	float fRec90[2];
	float fRec91[2];
	float fRec92[2];
	float fRec93[2];
	float fRec94[2];
	float fRec95[2];
	float fRec96[2];
	float fRec97[2];
	float fRec98[2];
	float fRec99[2];
	float fRec100[2];
	float fRec101[2];
	float fRec102[2];
	float fRec103[2];
	float fRec104[2];
	float fRec105[2];
	float fRec106[2];
	float fRec107[2];
	float fRec108[2];
	float fRec109[2];
	float fRec110[2];
	float fRec111[2];
	float fRec112[2];
	float fRec113[2];
	float fRec114[2];
	float fRec115[2];
	float fRec116[2];
	float fRec117[2];
	int iRec10[2];
	int iRec6[2];
	float fRec2[2048];
	float fRec0[2];
 public:
	Ffi_morph() {}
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
		fConst2 = 3.4538777f / fConst0;
		fConst3 = 11025.0f / fConst0;
		fConst4 = 0.00882353f * fConst0 + 4.0f;
		fConst5 = 4795.7896f / fConst0;
		fConst6 = 0.0014705883f * fConst0;
		fConst7 = 0.002f * fConst0;
		fConst8 = 15.707963f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.8f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider4 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec14[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec18[l1] = 0.0f;
		}
		IOTA0 = 0;
		for (int l2 = 0; l2 < 3; l2 = l2 + 1) {
			fRec28[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec31[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec0[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec32[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec36[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec33[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec34[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 4; l9 = l9 + 1) {
			fRec37[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2048; l10 = l10 + 1) {
			fRec38[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec1[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 3; l12 = l12 + 1) {
			fVec2[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec39[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2048; l14 = l14 + 1) {
			fVec3[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec25[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2048; l16 = l16 + 1) {
			fRec22[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec24[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 4; l18 = l18 + 1) {
			fRec21[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec19[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec40[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec41[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec42[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec43[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec44[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec45[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec46[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec47[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec48[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec49[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec50[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec51[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec52[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec53[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec54[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec55[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec56[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec57[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec58[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec59[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec60[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec61[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec62[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec63[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec64[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec65[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec66[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec67[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec68[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec69[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec70[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec71[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec72[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec73[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec74[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec75[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec76[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec77[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec78[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec79[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec80[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec81[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec82[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec83[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec84[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec85[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec86[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec87[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec88[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec89[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec90[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec91[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec92[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fRec93[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec94[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec95[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec96[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec97[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec98[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec99[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec100[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec101[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec102[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec103[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec104[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fRec105[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec106[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec107[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec108[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec109[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec110[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec111[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec112[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec113[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec114[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fRec115[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			fRec116[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			fRec117[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			iRec10[l98] = 0;
		}
		for (int l99 = 0; l99 < 2; l99 = l99 + 1) {
			iRec6[l99] = 0;
		}
		for (int l100 = 0; l100 < 2048; l100 = l100 + 1) {
			fRec2[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = l101 + 1) {
			fRec0[l101] = 0.0f;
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
	virtual Ffi_morph* clone() {
		return new Ffi_morph();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Pick at", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.0009f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Shape", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Size", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.4f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0016f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		int iSlow1 = fSlow0 < 1.0f;
		float fSlow2 = float(fHslider1);
		int iSlow3 = fSlow2 < 1.0f;
		float fSlow4 = fSlow2 + -1.0f;
		float fSlow5 = ((iSlow3) ? 4419.605f * fSlow2 + 12248.346f : 1323.6641f * fSlow4 + 16667.951f);
		float fSlow6 = ((iSlow1) ? ((iSlow3) ? 8.278914f * fSlow2 + 17405.17f : 2729.8528f * fSlow4 + 17413.45f) : fSlow5);
		float fSlow7 = ((iSlow1) ? fSlow0 : fSlow0 + -1.0f);
		float fSlow8 = ((iSlow3) ? 0.007985f * fSlow2 + 0.010195f : 0.01818f - 0.005756f * fSlow4);
		float fSlow9 = ((iSlow1) ? ((iSlow3) ? 0.08567f - 0.006242f * fSlow2 : 0.079428f - 0.060617f * fSlow4) : fSlow8);
		float fSlow10 = tanhf(fConst2 / (fSlow9 + fSlow7 * (((iSlow1) ? fSlow8 : ((iSlow3) ? 0.059445f * fSlow2 + 0.026385f : 0.08583f - 0.069366f * fSlow4)) - fSlow9)));
		float fSlow11 = Ffi_morph_faustpower2_f(fSlow10);
		float fSlow12 = fSlow11 + (1.0f - fSlow11) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow6 + fSlow7 * (((iSlow1) ? fSlow5 : ((iSlow3) ? 10003.348f * fSlow2 + 7407.672f : 17411.02f - 3731.7869f * fSlow4)) - fSlow6))));
		float fSlow13 = std::min<float>(fSlow10 / fSlow12, 3.4028235e+38f) + 1.0f;
		float fSlow14 = ((iSlow3) ? 0.005451f * fSlow2 + 0.017018f : 0.022469f - 0.014975f * fSlow4);
		float fSlow15 = ((iSlow1) ? ((iSlow3) ? 0.124151f - 0.057298f * fSlow2 : 0.066853f - 0.035466f * fSlow4) : fSlow14);
		float fSlow16 = Ffi_morph_faustpower2_f(fSlow10 + 1.0f);
		float fSlow17 = std::min<float>(fConst3 * (fSlow16 * (fSlow15 + fSlow7 * (((iSlow1) ? fSlow14 : ((iSlow3) ? 0.033065f - 0.015784f * fSlow2 : 0.017281f - 0.005406f * fSlow4)) - fSlow15)) / fSlow12), 3.4028235e+38f);
		float fSlow18 = float(fHslider2);
		float fSlow19 = 3.4e+02f / fSlow18 - fConst5;
		float fSlow20 = float(fHslider3);
		float fSlow21 = fConst6 * (1.0f - fSlow20) * fSlow19;
		float fSlow22 = fSlow21 + -1.499995f;
		int iSlow23 = int(std::min<float>(fConst4, std::max<float>(-4.0f, fSlow22)));
		int iSlow24 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow23 + 4))));
		int iSlow25 = iSlow24 + 1;
		float fSlow26 = std::floor(fSlow22);
		float fSlow27 = fSlow21 + (-3.0f - fSlow26);
		float fSlow28 = fSlow21 + (-2.0f - fSlow26);
		float fSlow29 = fSlow21 + (-1.0f - fSlow26);
		float fSlow30 = fSlow21 - fSlow26;
		float fSlow31 = fSlow30 * fSlow29;
		float fSlow32 = fSlow31 * fSlow28;
		float fSlow33 = 0.041666668f * fSlow32 * fSlow27;
		int iSlow34 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow23 + 3))));
		int iSlow35 = iSlow34 + 1;
		float fSlow36 = 0.16666667f * fSlow32;
		int iSlow37 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow23 + 2))));
		int iSlow38 = iSlow37 + 1;
		float fSlow39 = 0.25f * fSlow31;
		int iSlow40 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow23 + 1))));
		int iSlow41 = iSlow40 + 1;
		float fSlow42 = 0.16666667f * fSlow30;
		int iSlow43 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow23))));
		int iSlow44 = iSlow43 + 1;
		float fSlow45 = 0.041666668f * fSlow29;
		float fSlow46 = fSlow21 + (-4.0f - fSlow26);
		float fSlow47 = float(fButton0);
		float fSlow48 = 1.0f / std::max<float>(1.0f, fConst7 * Ffi_morph_faustpower2_f(1.0f - 0.0005f * fSlow18));
		float fSlow49 = std::tan(std::max<float>(0.0f, std::min<float>(fConst8 * fSlow18, 1.5676547f)));
		float fSlow50 = fSlow49 + 1.4142135f;
		float fSlow51 = fSlow49 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow49 * fSlow50 + 1.0f));
		float fSlow52 = 2.0f * fSlow51;
		float fSlow53 = 2.0f * fSlow49;
		float fSlow54 = float(fHslider4);
		float fSlow55 = fConst6 * fSlow20 * fSlow19;
		float fSlow56 = fSlow55 + -1.499995f;
		int iSlow57 = int(std::min<float>(fConst4, std::max<float>(-4.0f, fSlow56)));
		int iSlow58 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow57 + 4))));
		int iSlow59 = iSlow58 + 2;
		float fSlow60 = std::floor(fSlow56);
		float fSlow61 = fSlow55 + (-3.0f - fSlow60);
		float fSlow62 = fSlow55 + (-2.0f - fSlow60);
		float fSlow63 = fSlow55 + (-1.0f - fSlow60);
		float fSlow64 = fSlow55 - fSlow60;
		float fSlow65 = fSlow64 * fSlow63;
		float fSlow66 = fSlow65 * fSlow62;
		float fSlow67 = 0.041666668f * fSlow66 * fSlow61;
		int iSlow68 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow57 + 3))));
		int iSlow69 = iSlow68 + 2;
		float fSlow70 = 0.16666667f * fSlow66;
		int iSlow71 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow57 + 2))));
		int iSlow72 = iSlow71 + 2;
		float fSlow73 = 0.25f * fSlow65;
		int iSlow74 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow57 + 1))));
		int iSlow75 = iSlow74 + 2;
		float fSlow76 = 0.16666667f * fSlow64;
		int iSlow77 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow57))));
		int iSlow78 = iSlow77 + 2;
		float fSlow79 = 0.041666668f * fSlow63;
		float fSlow80 = fSlow55 + (-4.0f - fSlow60);
		int iSlow81 = iSlow58 + 1;
		int iSlow82 = iSlow68 + 1;
		int iSlow83 = iSlow71 + 1;
		int iSlow84 = iSlow74 + 1;
		int iSlow85 = iSlow77 + 1;
		float fSlow86 = std::min<float>(4.0f * (fSlow12 / fSlow16), 3.4028235e+38f);
		float fSlow87 = ((iSlow3) ? 7757.0737f * fSlow2 + 7926.8364f : 979.35645f * fSlow4 + 15683.91f);
		float fSlow88 = ((iSlow1) ? ((iSlow3) ? 2259.3767f * fSlow2 + 12075.018f : 842.35205f * fSlow4 + 14334.395f) : fSlow87);
		float fSlow89 = ((iSlow3) ? 0.001741f * fSlow2 + 0.0166f : 0.018341f - 0.00687f * fSlow4);
		float fSlow90 = ((iSlow1) ? ((iSlow3) ? 0.006793f * fSlow2 + 0.013192f : 0.019985f - 0.001641f * fSlow4) : fSlow89);
		float fSlow91 = tanhf(fConst2 / (fSlow90 + fSlow7 * (((iSlow1) ? fSlow89 : ((iSlow3) ? 0.024877f - 0.008373f * fSlow2 : 0.016504f - 0.000844f * fSlow4)) - fSlow90)));
		float fSlow92 = Ffi_morph_faustpower2_f(fSlow91);
		float fSlow93 = fSlow92 + (1.0f - fSlow92) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow88 + fSlow7 * (((iSlow1) ? fSlow87 : ((iSlow3) ? 3054.3596f * fSlow2 + 7283.264f : 3084.6147f * fSlow4 + 10337.624f)) - fSlow88))));
		float fSlow94 = std::min<float>(fSlow91 / fSlow93, 3.4028235e+38f) + 1.0f;
		float fSlow95 = ((iSlow3) ? 0.009836f * fSlow2 + 0.017965f : 0.027801f - 0.018468f * fSlow4);
		float fSlow96 = ((iSlow1) ? ((iSlow3) ? 0.002557f * fSlow2 + 0.038256f : 0.040813f - 0.012804f * fSlow4) : fSlow95);
		float fSlow97 = Ffi_morph_faustpower2_f(fSlow91 + 1.0f);
		float fSlow98 = std::min<float>(fConst3 * (fSlow97 * (fSlow96 + fSlow7 * (((iSlow1) ? fSlow95 : ((iSlow3) ? 0.017971f - 0.004625f * fSlow2 : 0.013346f - 0.00186f * fSlow4)) - fSlow96)) / fSlow93), 3.4028235e+38f);
		float fSlow99 = std::min<float>(4.0f * (fSlow93 / fSlow97), 3.4028235e+38f);
		float fSlow100 = ((iSlow3) ? 6849.644f * fSlow2 + 7602.7393f : 1965.7897f * fSlow4 + 14452.383f);
		float fSlow101 = ((iSlow1) ? ((iSlow3) ? 3296.872f * fSlow2 + 10641.862f : 1133.5573f * fSlow4 + 13938.734f) : fSlow100);
		float fSlow102 = ((iSlow3) ? 0.001105f * fSlow2 + 0.017036f : 0.018141f - 0.009867f * fSlow4);
		float fSlow103 = ((iSlow1) ? ((iSlow3) ? 0.018114f - 0.005789f * fSlow2 : 0.006508f * fSlow4 + 0.012325f) : fSlow102);
		float fSlow104 = tanhf(fConst2 / (fSlow103 + fSlow7 * (((iSlow1) ? fSlow102 : ((iSlow3) ? 0.025768f - 0.01192f * fSlow2 : 0.003889f * fSlow4 + 0.013848f)) - fSlow103)));
		float fSlow105 = Ffi_morph_faustpower2_f(fSlow104);
		float fSlow106 = fSlow105 + (1.0f - fSlow105) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow101 + fSlow7 * (((iSlow1) ? fSlow100 : ((iSlow3) ? 480.25064f * fSlow2 + 7220.775f : 3731.6943f * fSlow4 + 7701.0254f)) - fSlow101))));
		float fSlow107 = std::min<float>(fSlow104 / fSlow106, 3.4028235e+38f) + 1.0f;
		float fSlow108 = ((iSlow3) ? 0.025059f * fSlow2 + 0.026076f : 0.051135f - 0.042578f * fSlow4);
		float fSlow109 = ((iSlow1) ? ((iSlow3) ? 0.025718f * fSlow2 + 0.046118f : 0.071836f - 0.044988f * fSlow4) : fSlow108);
		float fSlow110 = Ffi_morph_faustpower2_f(fSlow104 + 1.0f);
		float fSlow111 = std::min<float>(fConst3 * (fSlow110 * (fSlow109 + fSlow7 * (((iSlow1) ? fSlow108 : ((iSlow3) ? 0.011797f * fSlow2 + 0.016988f : 0.028785f - 0.007491f * fSlow4)) - fSlow109)) / fSlow106), 3.4028235e+38f);
		float fSlow112 = std::min<float>(4.0f * (fSlow106 / fSlow110), 3.4028235e+38f);
		float fSlow113 = ((iSlow3) ? 6513.554f * fSlow2 + 7337.883f : 2438.7017f * fSlow4 + 13851.4375f);
		float fSlow114 = ((iSlow1) ? ((iSlow3) ? 2918.5364f * fSlow2 + 10529.85f : 42.802094f * fSlow4 + 13448.386f) : fSlow113);
		float fSlow115 = ((iSlow3) ? 0.024757f - 0.01215f * fSlow2 : 0.012607f - 0.003931f * fSlow4);
		float fSlow116 = ((iSlow1) ? ((iSlow3) ? 0.000864f * fSlow2 + 0.0123f : 0.009863f * fSlow4 + 0.013164f) : fSlow115);
		float fSlow117 = tanhf(fConst2 / (fSlow116 + fSlow7 * (((iSlow1) ? fSlow115 : ((iSlow3) ? 0.028473f - 0.008159f * fSlow2 : 0.020314f - 0.001599f * fSlow4)) - fSlow116)));
		float fSlow118 = Ffi_morph_faustpower2_f(fSlow117);
		float fSlow119 = fSlow118 + (1.0f - fSlow118) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow114 + fSlow7 * (((iSlow1) ? fSlow113 : ((iSlow3) ? 245.20944f * fSlow2 + 6882.2544f : 4168.638f * fSlow4 + 7127.464f)) - fSlow114))));
		float fSlow120 = std::min<float>(fSlow117 / fSlow119, 3.4028235e+38f) + 1.0f;
		float fSlow121 = ((iSlow3) ? 0.019418f * fSlow2 + 0.019083f : 0.038501f - 0.028373f * fSlow4);
		float fSlow122 = ((iSlow1) ? ((iSlow3) ? 0.061262f - 0.005615f * fSlow2 : 0.102409f * fSlow4 + 0.055647f) : fSlow121);
		float fSlow123 = Ffi_morph_faustpower2_f(fSlow117 + 1.0f);
		float fSlow124 = std::min<float>(fConst3 * (fSlow123 * (fSlow122 + fSlow7 * (((iSlow1) ? fSlow121 : ((iSlow3) ? 0.021039f - 0.00826f * fSlow2 : 0.002832f * fSlow4 + 0.012779f)) - fSlow122)) / fSlow119), 3.4028235e+38f);
		float fSlow125 = std::min<float>(4.0f * (fSlow119 / fSlow123), 3.4028235e+38f);
		float fSlow126 = ((iSlow3) ? 6052.0605f * fSlow2 + 7030.8296f : 2504.9626f * fSlow4 + 13082.891f);
		float fSlow127 = ((iSlow1) ? ((iSlow3) ? 2630.8225f * fSlow2 + 8787.4795f : 1047.1732f * fSlow4 + 11418.302f) : fSlow126);
		float fSlow128 = ((iSlow3) ? 0.016358f - 0.004463f * fSlow2 : 0.011895f - 0.0043f * fSlow4);
		float fSlow129 = ((iSlow1) ? ((iSlow3) ? 0.014337f * fSlow2 + 0.013151f : 0.027488f - 0.006159f * fSlow4) : fSlow128);
		float fSlow130 = tanhf(fConst2 / (fSlow129 + fSlow7 * (((iSlow1) ? fSlow128 : ((iSlow3) ? 0.032297f - 0.020558f * fSlow2 : 0.006142f * fSlow4 + 0.011739f)) - fSlow129)));
		float fSlow131 = Ffi_morph_faustpower2_f(fSlow130);
		float fSlow132 = fSlow131 + (1.0f - fSlow131) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow127 + fSlow7 * (((iSlow1) ? fSlow126 : ((iSlow3) ? 42.88843f * fSlow2 + 6835.844f : 3540.2559f * fSlow4 + 6878.7324f)) - fSlow127))));
		float fSlow133 = std::min<float>(fSlow130 / fSlow132, 3.4028235e+38f) + 1.0f;
		float fSlow134 = ((iSlow3) ? 0.003523f * fSlow2 + 0.021449f : 0.024972f - 0.015778f * fSlow4);
		float fSlow135 = ((iSlow1) ? ((iSlow3) ? 0.058147f - 0.0068f * fSlow2 : 0.051347f - 0.026867f * fSlow4) : fSlow134);
		float fSlow136 = Ffi_morph_faustpower2_f(fSlow130 + 1.0f);
		float fSlow137 = std::min<float>(fConst3 * (fSlow136 * (fSlow135 + fSlow7 * (((iSlow1) ? fSlow134 : ((iSlow3) ? 0.019575f * fSlow2 + 0.021428f : 0.041003f - 0.027278f * fSlow4)) - fSlow135)) / fSlow132), 3.4028235e+38f);
		float fSlow138 = std::min<float>(4.0f * (fSlow132 / fSlow136), 3.4028235e+38f);
		float fSlow139 = ((iSlow3) ? 5969.3506f * fSlow2 + 6907.055f : 2625.0496f * fSlow4 + 12876.405f);
		float fSlow140 = ((iSlow1) ? ((iSlow3) ? 3386.9426f * fSlow2 + 7884.5083f : 1056.441f * fSlow4 + 11271.451f) : fSlow139);
		float fSlow141 = ((iSlow3) ? 0.009264f * fSlow2 + 0.019672f : 0.028936f - 0.01901f * fSlow4);
		float fSlow142 = ((iSlow1) ? ((iSlow3) ? 0.0228f - 0.00589f * fSlow2 : 0.00353f * fSlow4 + 0.01691f) : fSlow141);
		float fSlow143 = tanhf(fConst2 / (fSlow142 + fSlow7 * (((iSlow1) ? fSlow141 : ((iSlow3) ? 0.063833f - 0.051896f * fSlow2 : 0.005796f * fSlow4 + 0.011937f)) - fSlow142)));
		float fSlow144 = Ffi_morph_faustpower2_f(fSlow143);
		float fSlow145 = fSlow144 + (1.0f - fSlow144) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow140 + fSlow7 * (((iSlow1) ? fSlow139 : ((iSlow3) ? 62.635735f * fSlow2 + 6718.2476f : 3138.0225f * fSlow4 + 6780.8833f)) - fSlow140))));
		float fSlow146 = std::min<float>(fSlow143 / fSlow145, 3.4028235e+38f) + 1.0f;
		float fSlow147 = ((iSlow3) ? 0.046171f * fSlow2 + 0.029917f : 0.076088f - 0.067097f * fSlow4);
		float fSlow148 = ((iSlow1) ? ((iSlow3) ? 0.001491f * fSlow2 + 0.041956f : 0.043447f - 0.020709f * fSlow4) : fSlow147);
		float fSlow149 = Ffi_morph_faustpower2_f(fSlow143 + 1.0f);
		float fSlow150 = std::min<float>(fConst3 * (fSlow149 * (fSlow148 + fSlow7 * (((iSlow1) ? fSlow147 : ((iSlow3) ? 0.007659f * fSlow2 + 0.019228f : 0.026887f - 0.000685f * fSlow4)) - fSlow148)) / fSlow145), 3.4028235e+38f);
		float fSlow151 = std::min<float>(4.0f * (fSlow145 / fSlow149), 3.4028235e+38f);
		float fSlow152 = ((iSlow3) ? 5840.2876f * fSlow2 + 6820.9175f : 1566.0082f * fSlow4 + 12661.205f);
		float fSlow153 = ((iSlow1) ? ((iSlow3) ? 3674.2112f * fSlow2 + 7256.1167f : 10930.327f - 540.46265f * fSlow4) : fSlow152);
		float fSlow154 = ((iSlow3) ? 0.020207f - 0.01099f * fSlow2 : 0.00138f * fSlow4 + 0.009217f);
		float fSlow155 = ((iSlow1) ? ((iSlow3) ? 0.005449f * fSlow2 + 0.015762f : 0.021211f - 0.002209f * fSlow4) : fSlow154);
		float fSlow156 = tanhf(fConst2 / (fSlow155 + fSlow7 * (((iSlow1) ? fSlow154 : ((iSlow3) ? 0.024938f - 0.003999f * fSlow2 : 0.003481f * fSlow4 + 0.020939f)) - fSlow155)));
		float fSlow157 = Ffi_morph_faustpower2_f(fSlow156);
		float fSlow158 = fSlow157 + (1.0f - fSlow157) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow153 + fSlow7 * (((iSlow1) ? fSlow152 : ((iSlow3) ? 6602.6147f - 101.949646f * fSlow2 : 1304.4735f * fSlow4 + 6500.665f)) - fSlow153))));
		float fSlow159 = std::min<float>(fSlow156 / fSlow158, 3.4028235e+38f) + 1.0f;
		float fSlow160 = ((iSlow3) ? 0.007958f * fSlow2 + 0.017954f : 0.025912f - 0.018329f * fSlow4);
		float fSlow161 = ((iSlow1) ? ((iSlow3) ? 0.05262f - 0.007173f * fSlow2 : 0.045447f - 0.010608f * fSlow4) : fSlow160);
		float fSlow162 = Ffi_morph_faustpower2_f(fSlow156 + 1.0f);
		float fSlow163 = std::min<float>(fConst3 * (fSlow162 * (fSlow161 + fSlow7 * (((iSlow1) ? fSlow160 : ((iSlow3) ? 0.001495f * fSlow2 + 0.016861f : 0.018356f - 0.001088f * fSlow4)) - fSlow161)) / fSlow158), 3.4028235e+38f);
		float fSlow164 = std::min<float>(4.0f * (fSlow158 / fSlow162), 3.4028235e+38f);
		float fSlow165 = ((iSlow3) ? 5459.7646f * fSlow2 + 6596.4033f : 12056.168f - 91.30844f * fSlow4);
		float fSlow166 = ((iSlow1) ? ((iSlow3) ? 2010.212f * fSlow2 + 6990.1045f : 1251.6843f * fSlow4 + 9000.316f) : fSlow165);
		float fSlow167 = ((iSlow3) ? 0.023057f - 0.007666f * fSlow2 : 0.011381f * fSlow4 + 0.015391f);
		float fSlow168 = ((iSlow1) ? ((iSlow3) ? 0.006368f * fSlow2 + 0.018699f : 0.025067f - 0.007854f * fSlow4) : fSlow167);
		float fSlow169 = tanhf(fConst2 / (fSlow168 + fSlow7 * (((iSlow1) ? fSlow167 : ((iSlow3) ? 0.033709f - 0.011269f * fSlow2 : 0.002274f * fSlow4 + 0.02244f)) - fSlow168)));
		float fSlow170 = Ffi_morph_faustpower2_f(fSlow169);
		float fSlow171 = fSlow170 + (1.0f - fSlow170) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow166 + fSlow7 * (((iSlow1) ? fSlow165 : ((iSlow3) ? 6184.548f - 144.48827f * fSlow2 : 1637.843f * fSlow4 + 6040.0596f)) - fSlow166))));
		float fSlow172 = std::min<float>(fSlow169 / fSlow171, 3.4028235e+38f) + 1.0f;
		float fSlow173 = ((iSlow3) ? 0.048339f * fSlow2 + 0.022163f : 0.070502f - 0.050636f * fSlow4);
		float fSlow174 = ((iSlow1) ? ((iSlow3) ? 0.053013f - 0.014072f * fSlow2 : 0.007138f * fSlow4 + 0.038941f) : fSlow173);
		float fSlow175 = Ffi_morph_faustpower2_f(fSlow169 + 1.0f);
		float fSlow176 = std::min<float>(fConst3 * (fSlow175 * (fSlow174 + fSlow7 * (((iSlow1) ? fSlow173 : ((iSlow3) ? 0.050862f - 0.018458f * fSlow2 : 0.032404f - 0.01487f * fSlow4)) - fSlow174)) / fSlow171), 3.4028235e+38f);
		float fSlow177 = std::min<float>(4.0f * (fSlow171 / fSlow175), 3.4028235e+38f);
		float fSlow178 = ((iSlow3) ? 5183.083f * fSlow2 + 6432.6055f : 11615.688f - 1094.3375f * fSlow4);
		float fSlow179 = ((iSlow1) ? ((iSlow3) ? 1664.9877f * fSlow2 + 6785.4614f : 1629.9733f * fSlow4 + 8450.449f) : fSlow178);
		float fSlow180 = ((iSlow3) ? 0.010896f * fSlow2 + 0.021277f : 0.032173f - 0.015868f * fSlow4);
		float fSlow181 = ((iSlow1) ? ((iSlow3) ? 0.010195f * fSlow2 + 0.017534f : 0.027729f - 0.009158f * fSlow4) : fSlow180);
		float fSlow182 = tanhf(fConst2 / (fSlow181 + fSlow7 * (((iSlow1) ? fSlow180 : ((iSlow3) ? 0.032344f - 0.014102f * fSlow2 : 0.005427f * fSlow4 + 0.018242f)) - fSlow181)));
		float fSlow183 = Ffi_morph_faustpower2_f(fSlow182);
		float fSlow184 = fSlow183 + (1.0f - fSlow183) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow179 + fSlow7 * (((iSlow1) ? fSlow178 : ((iSlow3) ? 6104.0137f - 352.2939f * fSlow2 : 1768.3114f * fSlow4 + 5751.7197f)) - fSlow179))));
		float fSlow185 = std::min<float>(fSlow182 / fSlow184, 3.4028235e+38f) + 1.0f;
		float fSlow186 = ((iSlow3) ? 0.053006f * fSlow2 + 0.015924f : 0.06893f - 0.061325f * fSlow4);
		float fSlow187 = ((iSlow1) ? ((iSlow3) ? 0.226011f - 0.164829f * fSlow2 : 0.061182f - 0.023026f * fSlow4) : fSlow186);
		float fSlow188 = Ffi_morph_faustpower2_f(fSlow182 + 1.0f);
		float fSlow189 = std::min<float>(fConst3 * (fSlow188 * (fSlow187 + fSlow7 * (((iSlow1) ? fSlow186 : ((iSlow3) ? 0.032146f - 0.004716f * fSlow2 : 0.02743f - 0.003876f * fSlow4)) - fSlow187)) / fSlow184), 3.4028235e+38f);
		float fSlow190 = std::min<float>(4.0f * (fSlow184 / fSlow188), 3.4028235e+38f);
		float fSlow191 = ((iSlow3) ? 4469.24f * fSlow2 + 6095.2915f : 10564.532f - 489.28247f * fSlow4);
		float fSlow192 = ((iSlow1) ? ((iSlow3) ? 795.9216f * fSlow2 + 6552.423f : 2510.545f * fSlow4 + 7348.3447f) : fSlow191);
		float fSlow193 = ((iSlow3) ? 0.023381f - 0.005661f * fSlow2 : 0.01772f - 0.002046f * fSlow4);
		float fSlow194 = ((iSlow1) ? ((iSlow3) ? 0.014375f * fSlow2 + 0.018609f : 0.032984f - 0.013157f * fSlow4) : fSlow193);
		float fSlow195 = tanhf(fConst2 / (fSlow194 + fSlow7 * (((iSlow1) ? fSlow193 : ((iSlow3) ? 0.028632f - 0.009831f * fSlow2 : 0.005776f * fSlow4 + 0.018801f)) - fSlow194)));
		float fSlow196 = Ffi_morph_faustpower2_f(fSlow195);
		float fSlow197 = fSlow196 + (1.0f - fSlow196) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow192 + fSlow7 * (((iSlow1) ? fSlow191 : ((iSlow3) ? 5983.629f - 535.28973f * fSlow2 : 1784.7614f * fSlow4 + 5448.3394f)) - fSlow192))));
		float fSlow198 = std::min<float>(fSlow195 / fSlow197, 3.4028235e+38f) + 1.0f;
		float fSlow199 = ((iSlow3) ? 0.010701f * fSlow2 + 0.023764f : 0.034465f - 0.024619f * fSlow4);
		float fSlow200 = ((iSlow1) ? ((iSlow3) ? 0.236877f * fSlow2 + 0.039422f : 0.276299f - 0.193388f * fSlow4) : fSlow199);
		float fSlow201 = Ffi_morph_faustpower2_f(fSlow195 + 1.0f);
		float fSlow202 = std::min<float>(fConst3 * (fSlow201 * (fSlow200 + fSlow7 * (((iSlow1) ? fSlow199 : ((iSlow3) ? 0.032215f - 0.001087f * fSlow2 : 0.00081f * fSlow4 + 0.031128f)) - fSlow200)) / fSlow197), 3.4028235e+38f);
		float fSlow203 = std::min<float>(4.0f * (fSlow197 / fSlow201), 3.4028235e+38f);
		float fSlow204 = ((iSlow3) ? 4417.85f * fSlow2 + 5880.9546f : 10298.805f - 1319.409f * fSlow4);
		float fSlow205 = ((iSlow1) ? ((iSlow3) ? 812.9163f * fSlow2 + 6415.072f : 2478.4631f * fSlow4 + 7227.9883f) : fSlow204);
		float fSlow206 = ((iSlow3) ? 0.023151f - 0.00018f * fSlow2 : 0.022971f - 0.007002f * fSlow4);
		float fSlow207 = ((iSlow1) ? ((iSlow3) ? 0.018356f - 0.003695f * fSlow2 : 0.004683f * fSlow4 + 0.014661f) : fSlow206);
		float fSlow208 = tanhf(fConst2 / (fSlow207 + fSlow7 * (((iSlow1) ? fSlow206 : ((iSlow3) ? 0.006271f * fSlow2 + 0.019875f : 0.026146f - 0.00559f * fSlow4)) - fSlow207)));
		float fSlow209 = Ffi_morph_faustpower2_f(fSlow208);
		float fSlow210 = fSlow209 + (1.0f - fSlow209) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow205 + fSlow7 * (((iSlow1) ? fSlow204 : ((iSlow3) ? 5636.818f - 436.53488f * fSlow2 : 1476.7694f * fSlow4 + 5200.283f)) - fSlow205))));
		float fSlow211 = std::min<float>(fSlow208 / fSlow210, 3.4028235e+38f) + 1.0f;
		float fSlow212 = ((iSlow3) ? 0.068367f - 0.021685f * fSlow2 : 0.046682f - 0.014143f * fSlow4);
		float fSlow213 = ((iSlow1) ? ((iSlow3) ? 0.008579f * fSlow2 + 0.081127f : 0.089706f - 0.036847f * fSlow4) : fSlow212);
		float fSlow214 = Ffi_morph_faustpower2_f(fSlow208 + 1.0f);
		float fSlow215 = std::min<float>(fConst3 * (fSlow214 * (fSlow213 + fSlow7 * (((iSlow1) ? fSlow212 : ((iSlow3) ? 0.015744f * fSlow2 + 0.030925f : 0.046669f - 0.013934f * fSlow4)) - fSlow213)) / fSlow210), 3.4028235e+38f);
		float fSlow216 = std::min<float>(4.0f * (fSlow210 / fSlow214), 3.4028235e+38f);
		float fSlow217 = ((iSlow3) ? 2063.4382f * fSlow2 + 5780.5938f : 230.63016f * fSlow4 + 7844.032f);
		float fSlow218 = ((iSlow1) ? ((iSlow3) ? 1352.488f * fSlow2 + 5702.2065f : 2437.558f * fSlow4 + 7054.6943f) : fSlow217);
		float fSlow219 = ((iSlow3) ? 0.026894f - 0.012888f * fSlow2 : 0.014006f - 0.002658f * fSlow4);
		float fSlow220 = ((iSlow1) ? ((iSlow3) ? 0.028383f - 0.009481f * fSlow2 : 0.014088f * fSlow4 + 0.018902f) : fSlow219);
		float fSlow221 = tanhf(fConst2 / (fSlow220 + fSlow7 * (((iSlow1) ? fSlow219 : ((iSlow3) ? 0.030986f - 0.005002f * fSlow2 : 0.001339f * fSlow4 + 0.025984f)) - fSlow220)));
		float fSlow222 = Ffi_morph_faustpower2_f(fSlow221);
		float fSlow223 = fSlow222 + (1.0f - fSlow222) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow218 + fSlow7 * (((iSlow1) ? fSlow217 : ((iSlow3) ? 5328.292f - 237.75923f * fSlow2 : 1153.9897f * fSlow4 + 5090.5327f)) - fSlow218))));
		float fSlow224 = std::min<float>(fSlow221 / fSlow223, 3.4028235e+38f) + 1.0f;
		float fSlow225 = ((iSlow3) ? 0.077301f - 0.053032f * fSlow2 : 0.024269f - 0.015743f * fSlow4);
		float fSlow226 = ((iSlow1) ? ((iSlow3) ? 0.027094f * fSlow2 + 0.051538f : 0.078632f - 0.053305f * fSlow4) : fSlow225);
		float fSlow227 = Ffi_morph_faustpower2_f(fSlow221 + 1.0f);
		float fSlow228 = std::min<float>(fConst3 * (fSlow227 * (fSlow226 + fSlow7 * (((iSlow1) ? fSlow225 : ((iSlow3) ? 0.007841f * fSlow2 + 0.015097f : 0.027594f * fSlow4 + 0.022938f)) - fSlow226)) / fSlow223), 3.4028235e+38f);
		float fSlow229 = std::min<float>(4.0f * (fSlow223 / fSlow227), 3.4028235e+38f);
		float fSlow230 = ((iSlow3) ? 2319.7634f * fSlow2 + 5387.0117f : 194.8563f * fSlow4 + 7706.775f);
		float fSlow231 = ((iSlow1) ? ((iSlow3) ? 1351.0963f * fSlow2 + 5553.905f : 2114.247f * fSlow4 + 6905.0015f) : fSlow230);
		float fSlow232 = ((iSlow3) ? 0.0378f - 0.01992f * fSlow2 : 0.00171f * fSlow4 + 0.01788f);
		float fSlow233 = ((iSlow1) ? ((iSlow3) ? 0.025234f - 0.010403f * fSlow2 : 0.005745f * fSlow4 + 0.014831f) : fSlow232);
		float fSlow234 = tanhf(fConst2 / (fSlow233 + fSlow7 * (((iSlow1) ? fSlow232 : ((iSlow3) ? 0.027374f - 0.00598f * fSlow2 : 0.001744f * fSlow4 + 0.021394f)) - fSlow233)));
		float fSlow235 = Ffi_morph_faustpower2_f(fSlow234);
		float fSlow236 = fSlow235 + (1.0f - fSlow235) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow231 + fSlow7 * (((iSlow1) ? fSlow230 : ((iSlow3) ? 5182.392f - 315.49823f * fSlow2 : 1255.0675f * fSlow4 + 4866.894f)) - fSlow231))));
		float fSlow237 = std::min<float>(fSlow234 / fSlow236, 3.4028235e+38f) + 1.0f;
		float fSlow238 = ((iSlow3) ? 0.02641f * fSlow2 + 0.017643f : 0.044053f - 0.036429f * fSlow4);
		float fSlow239 = ((iSlow1) ? ((iSlow3) ? 0.055144f * fSlow2 + 0.034998f : 0.090142f - 0.064184f * fSlow4) : fSlow238);
		float fSlow240 = Ffi_morph_faustpower2_f(fSlow234 + 1.0f);
		float fSlow241 = std::min<float>(fConst3 * (fSlow240 * (fSlow239 + fSlow7 * (((iSlow1) ? fSlow238 : ((iSlow3) ? 0.049062f - 0.032898f * fSlow2 : 0.068543f * fSlow4 + 0.016164f)) - fSlow239)) / fSlow236), 3.4028235e+38f);
		float fSlow242 = std::min<float>(4.0f * (fSlow236 / fSlow240), 3.4028235e+38f);
		float fSlow243 = ((iSlow3) ? 1959.2333f * fSlow2 + 5248.6606f : 7207.894f - 27.030878f * fSlow4);
		float fSlow244 = ((iSlow1) ? ((iSlow3) ? 2057.0933f * fSlow2 + 4731.1416f : 410.68195f * fSlow4 + 6788.235f) : fSlow243);
		float fSlow245 = ((iSlow3) ? 0.040867f - 0.014874f * fSlow2 : 0.025993f - 0.006506f * fSlow4);
		float fSlow246 = ((iSlow1) ? ((iSlow3) ? 0.032704f - 0.014749f * fSlow2 : 0.014199f * fSlow4 + 0.017955f) : fSlow245);
		float fSlow247 = tanhf(fConst2 / (fSlow246 + fSlow7 * (((iSlow1) ? fSlow245 : ((iSlow3) ? 0.040527f - 0.023193f * fSlow2 : 0.005372f * fSlow4 + 0.017334f)) - fSlow246)));
		float fSlow248 = Ffi_morph_faustpower2_f(fSlow247);
		float fSlow249 = fSlow248 + (1.0f - fSlow248) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow244 + fSlow7 * (((iSlow1) ? fSlow243 : ((iSlow3) ? 5079.828f - 335.6917f * fSlow2 : 1126.1216f * fSlow4 + 4744.136f)) - fSlow244))));
		float fSlow250 = std::min<float>(fSlow247 / fSlow249, 3.4028235e+38f) + 1.0f;
		float fSlow251 = ((iSlow3) ? 0.121921f * fSlow2 + 0.019697f : 0.141618f - 0.110509f * fSlow4);
		float fSlow252 = ((iSlow1) ? ((iSlow3) ? 0.162255f * fSlow2 + 0.051225f : 0.21348f - 0.187472f * fSlow4) : fSlow251);
		float fSlow253 = Ffi_morph_faustpower2_f(fSlow247 + 1.0f);
		float fSlow254 = std::min<float>(fConst3 * (fSlow253 * (fSlow252 + fSlow7 * (((iSlow1) ? fSlow251 : ((iSlow3) ? 0.029063f - 0.002755f * fSlow2 : 0.020846f * fSlow4 + 0.026308f)) - fSlow252)) / fSlow249), 3.4028235e+38f);
		float fSlow255 = std::min<float>(4.0f * (fSlow249 / fSlow253), 3.4028235e+38f);
		float fSlow256 = ((iSlow3) ? 2164.314f * fSlow2 + 4865.212f : 7029.526f - 78.29944f * fSlow4);
		float fSlow257 = ((iSlow1) ? ((iSlow3) ? 1617.6189f * fSlow2 + 4686.894f : 705.2356f * fSlow4 + 6304.5127f) : fSlow256);
		float fSlow258 = ((iSlow3) ? 0.034229f - 0.017751f * fSlow2 : 0.004276f * fSlow4 + 0.016478f);
		float fSlow259 = ((iSlow1) ? ((iSlow3) ? 0.036565f - 0.001246f * fSlow2 : 0.035319f - 0.008892f * fSlow4) : fSlow258);
		float fSlow260 = tanhf(fConst2 / (fSlow259 + fSlow7 * (((iSlow1) ? fSlow258 : ((iSlow3) ? 0.005822f * fSlow2 + 0.020942f : 0.026764f - 0.002142f * fSlow4)) - fSlow259)));
		float fSlow261 = Ffi_morph_faustpower2_f(fSlow260);
		float fSlow262 = fSlow261 + (1.0f - fSlow261) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow257 + fSlow7 * (((iSlow1) ? fSlow256 : ((iSlow3) ? 4855.4053f - 280.5867f * fSlow2 : 1055.3258f * fSlow4 + 4574.8184f)) - fSlow257))));
		float fSlow263 = std::min<float>(fSlow260 / fSlow262, 3.4028235e+38f) + 1.0f;
		float fSlow264 = ((iSlow3) ? 0.126202f - 0.098759f * fSlow2 : 0.027443f - 0.012026f * fSlow4);
		float fSlow265 = ((iSlow1) ? ((iSlow3) ? 0.053318f - 0.006784f * fSlow2 : 0.046534f - 0.009175f * fSlow4) : fSlow264);
		float fSlow266 = Ffi_morph_faustpower2_f(fSlow260 + 1.0f);
		float fSlow267 = std::min<float>(fConst3 * (fSlow266 * (fSlow265 + fSlow7 * (((iSlow1) ? fSlow264 : ((iSlow3) ? 0.049426f - 0.012207f * fSlow2 : 0.037219f - 0.024339f * fSlow4)) - fSlow265)) / fSlow262), 3.4028235e+38f);
		float fSlow268 = std::min<float>(4.0f * (fSlow262 / fSlow266), 3.4028235e+38f);
		float fSlow269 = ((iSlow3) ? 2052.057f * fSlow2 + 4531.916f : 278.809f * fSlow4 + 6583.973f);
		float fSlow270 = ((iSlow1) ? ((iSlow3) ? 1681.2476f * fSlow2 + 4425.131f : 716.726f * fSlow4 + 6106.3784f) : fSlow269);
		float fSlow271 = ((iSlow3) ? 0.02516f * fSlow2 + 0.027684f : 0.052844f - 0.033375f * fSlow4);
		float fSlow272 = ((iSlow1) ? ((iSlow3) ? 0.002742f * fSlow2 + 0.019743f : 0.005058f * fSlow4 + 0.022485f) : fSlow271);
		float fSlow273 = tanhf(fConst2 / (fSlow272 + fSlow7 * (((iSlow1) ? fSlow271 : ((iSlow3) ? 0.008506f * fSlow2 + 0.025066f : 0.033572f - 0.012052f * fSlow4)) - fSlow272)));
		float fSlow274 = Ffi_morph_faustpower2_f(fSlow273);
		float fSlow275 = fSlow274 + (1.0f - fSlow274) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow270 + fSlow7 * (((iSlow1) ? fSlow269 : ((iSlow3) ? 4631.0537f - 245.40175f * fSlow2 : 1074.1556f * fSlow4 + 4385.652f)) - fSlow270))));
		float fSlow276 = std::min<float>(fSlow273 / fSlow275, 3.4028235e+38f) + 1.0f;
		float fSlow277 = ((iSlow3) ? 0.084915f - 0.061576f * fSlow2 : 0.023339f - 0.003209f * fSlow4);
		float fSlow278 = ((iSlow1) ? ((iSlow3) ? 0.004808f * fSlow2 + 0.04577f : 0.050578f - 0.023843f * fSlow4) : fSlow277);
		float fSlow279 = Ffi_morph_faustpower2_f(fSlow273 + 1.0f);
		float fSlow280 = std::min<float>(fConst3 * (fSlow279 * (fSlow278 + fSlow7 * (((iSlow1) ? fSlow277 : ((iSlow3) ? 0.004184f * fSlow2 + 0.023542f : 0.000323f * fSlow4 + 0.027726f)) - fSlow278)) / fSlow275), 3.4028235e+38f);
		float fSlow281 = std::min<float>(4.0f * (fSlow275 / fSlow279), 3.4028235e+38f);
		float fSlow282 = ((iSlow3) ? 1754.1818f * fSlow2 + 4408.4424f : 589.32556f * fSlow4 + 6162.624f);
		float fSlow283 = ((iSlow1) ? ((iSlow3) ? 1523.9053f * fSlow2 + 4247.8286f : 938.24567f * fSlow4 + 5771.734f) : fSlow282);
		float fSlow284 = ((iSlow3) ? 0.026516f - 0.011459f * fSlow2 : 0.001269f * fSlow4 + 0.015057f);
		float fSlow285 = ((iSlow1) ? ((iSlow3) ? 0.028872f - 0.004955f * fSlow2 : 0.008942f * fSlow4 + 0.023917f) : fSlow284);
		float fSlow286 = tanhf(fConst2 / (fSlow285 + fSlow7 * (((iSlow1) ? fSlow284 : ((iSlow3) ? 0.029452f - 0.006034f * fSlow2 : 0.023418f - 0.005489f * fSlow4)) - fSlow285)));
		float fSlow287 = Ffi_morph_faustpower2_f(fSlow286);
		float fSlow288 = fSlow287 + (1.0f - fSlow287) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow283 + fSlow7 * (((iSlow1) ? fSlow282 : ((iSlow3) ? 4519.2886f - 310.54602f * fSlow2 : 1138.9084f * fSlow4 + 4208.742f)) - fSlow283))));
		float fSlow289 = std::min<float>(fSlow286 / fSlow288, 3.4028235e+38f) + 1.0f;
		float fSlow290 = ((iSlow3) ? 0.077586f - 0.018147f * fSlow2 : 0.059439f - 0.040957f * fSlow4);
		float fSlow291 = ((iSlow1) ? ((iSlow3) ? 0.110522f - 0.025125f * fSlow2 : 0.085397f - 0.017031f * fSlow4) : fSlow290);
		float fSlow292 = Ffi_morph_faustpower2_f(fSlow286 + 1.0f);
		float fSlow293 = std::min<float>(fConst3 * (fSlow292 * (fSlow291 + fSlow7 * (((iSlow1) ? fSlow290 : ((iSlow3) ? 0.045f - 0.013179f * fSlow2 : 0.031821f - 0.001357f * fSlow4)) - fSlow291)) / fSlow288), 3.4028235e+38f);
		float fSlow294 = std::min<float>(4.0f * (fSlow288 / fSlow292), 3.4028235e+38f);
		float fSlow295 = ((iSlow3) ? 1745.3396f * fSlow2 + 4250.3105f : 537.497f * fSlow4 + 5995.65f);
		float fSlow296 = ((iSlow1) ? ((iSlow3) ? 1299.7565f * fSlow2 + 4128.2617f : 1086.4952f * fSlow4 + 5428.018f) : fSlow295);
		float fSlow297 = ((iSlow3) ? 0.045824f - 0.027161f * fSlow2 : 0.000554f * fSlow4 + 0.018663f);
		float fSlow298 = ((iSlow1) ? ((iSlow3) ? 0.025265f - 0.011437f * fSlow2 : 0.007061f * fSlow4 + 0.013828f) : fSlow297);
		float fSlow299 = tanhf(fConst2 / (fSlow298 + fSlow7 * (((iSlow1) ? fSlow297 : ((iSlow3) ? 0.046268f - 0.023402f * fSlow2 : 0.005866f * fSlow4 + 0.022866f)) - fSlow298)));
		float fSlow300 = Ffi_morph_faustpower2_f(fSlow299);
		float fSlow301 = fSlow300 + (1.0f - fSlow300) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow296 + fSlow7 * (((iSlow1) ? fSlow295 : ((iSlow3) ? 4292.9014f - 253.04352f * fSlow2 : 1160.5419f * fSlow4 + 4039.858f)) - fSlow296))));
		float fSlow302 = std::min<float>(fSlow299 / fSlow301, 3.4028235e+38f) + 1.0f;
		float fSlow303 = ((iSlow3) ? 0.124454f - 0.039199f * fSlow2 : 0.085255f - 0.07176f * fSlow4);
		float fSlow304 = ((iSlow1) ? ((iSlow3) ? 0.023926f * fSlow2 + 0.061452f : 0.085378f - 0.014037f * fSlow4) : fSlow303);
		float fSlow305 = Ffi_morph_faustpower2_f(fSlow299 + 1.0f);
		float fSlow306 = std::min<float>(fConst3 * (fSlow305 * (fSlow304 + fSlow7 * (((iSlow1) ? fSlow303 : ((iSlow3) ? 0.05261f - 0.017248f * fSlow2 : 0.02747f * fSlow4 + 0.035362f)) - fSlow304)) / fSlow301), 3.4028235e+38f);
		float fSlow307 = std::min<float>(4.0f * (fSlow301 / fSlow305), 3.4028235e+38f);
		float fSlow308 = ((iSlow3) ? 1488.036f * fSlow2 + 4123.0024f : 60.074154f * fSlow4 + 5611.0386f);
		float fSlow309 = ((iSlow1) ? ((iSlow3) ? 1244.5775f * fSlow2 + 3994.4922f : 1084.314f * fSlow4 + 5239.07f) : fSlow308);
		float fSlow310 = ((iSlow3) ? 0.072567f - 0.029425f * fSlow2 : 0.043142f - 0.021892f * fSlow4);
		float fSlow311 = ((iSlow1) ? ((iSlow3) ? 0.004015f * fSlow2 + 0.022773f : 0.026788f - 0.002932f * fSlow4) : fSlow310);
		float fSlow312 = tanhf(fConst2 / (fSlow311 + fSlow7 * (((iSlow1) ? fSlow310 : ((iSlow3) ? 0.049136f - 0.025653f * fSlow2 : 0.023483f - 0.006812f * fSlow4)) - fSlow311)));
		float fSlow313 = Ffi_morph_faustpower2_f(fSlow312);
		float fSlow314 = fSlow313 + (1.0f - fSlow313) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow309 + fSlow7 * (((iSlow1) ? fSlow308 : ((iSlow3) ? 4173.7793f - 345.87415f * fSlow2 : 1236.2983f * fSlow4 + 3827.905f)) - fSlow309))));
		float fSlow315 = std::min<float>(fSlow312 / fSlow314, 3.4028235e+38f) + 1.0f;
		float fSlow316 = ((iSlow3) ? 0.050669f * fSlow2 + 0.051959f : 0.102628f - 0.084082f * fSlow4);
		float fSlow317 = ((iSlow1) ? ((iSlow3) ? 0.064479f - 0.007058f * fSlow2 : 0.016273f * fSlow4 + 0.057421f) : fSlow316);
		float fSlow318 = Ffi_morph_faustpower2_f(fSlow312 + 1.0f);
		float fSlow319 = std::min<float>(fConst3 * (fSlow318 * (fSlow317 + fSlow7 * (((iSlow1) ? fSlow316 : ((iSlow3) ? 0.031887f - 0.010193f * fSlow2 : 0.020036f * fSlow4 + 0.021694f)) - fSlow317)) / fSlow314), 3.4028235e+38f);
		float fSlow320 = std::min<float>(4.0f * (fSlow314 / fSlow318), 3.4028235e+38f);
		float fSlow321 = ((iSlow3) ? 1579.9805f * fSlow2 + 3783.1436f : 241.56064f * fSlow4 + 5363.124f);
		float fSlow322 = ((iSlow1) ? ((iSlow3) ? 904.532f * fSlow2 + 3513.8765f : 1075.2198f * fSlow4 + 4418.408f) : fSlow321);
		float fSlow323 = ((iSlow3) ? 0.03799f - 0.015476f * fSlow2 : 0.002866f * fSlow4 + 0.022514f);
		float fSlow324 = ((iSlow1) ? ((iSlow3) ? 0.015573f * fSlow2 + 0.015516f : 0.009683f * fSlow4 + 0.031089f) : fSlow323);
		float fSlow325 = tanhf(fConst2 / (fSlow324 + fSlow7 * (((iSlow1) ? fSlow323 : ((iSlow3) ? 0.036096f - 0.01413f * fSlow2 : 0.021966f - 0.006151f * fSlow4)) - fSlow324)));
		float fSlow326 = Ffi_morph_faustpower2_f(fSlow325);
		float fSlow327 = fSlow326 + (1.0f - fSlow326) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow322 + fSlow7 * (((iSlow1) ? fSlow321 : ((iSlow3) ? 3910.0784f - 222.17107f * fSlow2 : 1282.6088f * fSlow4 + 3687.9072f)) - fSlow322))));
		float fSlow328 = std::min<float>(fSlow325 / fSlow327, 3.4028235e+38f) + 1.0f;
		float fSlow329 = ((iSlow3) ? 0.296838f - 0.272818f * fSlow2 : 0.02402f - 0.004247f * fSlow4);
		float fSlow330 = ((iSlow1) ? ((iSlow3) ? 0.030911f * fSlow2 + 0.034662f : 0.065573f - 0.010262f * fSlow4) : fSlow329);
		float fSlow331 = Ffi_morph_faustpower2_f(fSlow325 + 1.0f);
		float fSlow332 = std::min<float>(fConst3 * (fSlow331 * (fSlow330 + fSlow7 * (((iSlow1) ? fSlow329 : ((iSlow3) ? 0.010701f * fSlow2 + 0.020979f : 0.023338f * fSlow4 + 0.03168f)) - fSlow330)) / fSlow327), 3.4028235e+38f);
		float fSlow333 = std::min<float>(4.0f * (fSlow327 / fSlow331), 3.4028235e+38f);
		float fSlow334 = ((iSlow3) ? 1565.9493f * fSlow2 + 3590.85f : 5156.7993f - 132.25397f * fSlow4);
		float fSlow335 = ((iSlow1) ? ((iSlow3) ? 517.6717f * fSlow2 + 3416.6362f : 884.7044f * fSlow4 + 3934.3079f) : fSlow334);
		float fSlow336 = ((iSlow3) ? 0.031777f - 0.006262f * fSlow2 : 0.025515f - 0.006864f * fSlow4);
		float fSlow337 = ((iSlow1) ? ((iSlow3) ? 0.02343f - 0.000865f * fSlow2 : 0.007724f * fSlow4 + 0.022565f) : fSlow336);
		float fSlow338 = tanhf(fConst2 / (fSlow337 + fSlow7 * (((iSlow1) ? fSlow336 : ((iSlow3) ? 0.069147f - 0.039732f * fSlow2 : 0.029415f - 0.011375f * fSlow4)) - fSlow337)));
		float fSlow339 = Ffi_morph_faustpower2_f(fSlow338);
		float fSlow340 = fSlow339 + (1.0f - fSlow339) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow335 + fSlow7 * (((iSlow1) ? fSlow334 : ((iSlow3) ? 3806.8828f - 299.14618f * fSlow2 : 1346.6183f * fSlow4 + 3507.7368f)) - fSlow335))));
		float fSlow341 = std::min<float>(fSlow338 / fSlow340, 3.4028235e+38f) + 1.0f;
		float fSlow342 = ((iSlow3) ? 0.002757f * fSlow2 + 0.034128f : 0.008723f * fSlow4 + 0.036885f);
		float fSlow343 = ((iSlow1) ? ((iSlow3) ? 0.01941f * fSlow2 + 0.059259f : 0.078669f - 0.045615f * fSlow4) : fSlow342);
		float fSlow344 = Ffi_morph_faustpower2_f(fSlow338 + 1.0f);
		float fSlow345 = std::min<float>(fConst3 * (fSlow344 * (fSlow343 + fSlow7 * (((iSlow1) ? fSlow342 : ((iSlow3) ? 0.012554f * fSlow2 + 0.027646f : 0.003471f * fSlow4 + 0.0402f)) - fSlow343)) / fSlow340), 3.4028235e+38f);
		float fSlow346 = std::min<float>(4.0f * (fSlow340 / fSlow344), 3.4028235e+38f);
		float fSlow347 = ((iSlow3) ? 1508.3597f * fSlow2 + 3458.0383f : 4966.398f - 159.9807f * fSlow4);
		float fSlow348 = ((iSlow1) ? ((iSlow3) ? 373.81253f * fSlow2 + 3332.6953f : 923.1803f * fSlow4 + 3706.5078f) : fSlow347);
		float fSlow349 = ((iSlow3) ? 0.039268f - 0.013942f * fSlow2 : 0.025326f - 0.00674f * fSlow4);
		float fSlow350 = ((iSlow1) ? ((iSlow3) ? 0.02371f - 0.002963f * fSlow2 : 0.005859f * fSlow4 + 0.020747f) : fSlow349);
		float fSlow351 = tanhf(fConst2 / (fSlow350 + fSlow7 * (((iSlow1) ? fSlow349 : ((iSlow3) ? 0.013874f * fSlow2 + 0.03697f : 0.050844f - 0.024141f * fSlow4)) - fSlow350)));
		float fSlow352 = Ffi_morph_faustpower2_f(fSlow351);
		float fSlow353 = fSlow352 + (1.0f - fSlow352) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow348 + fSlow7 * (((iSlow1) ? fSlow347 : ((iSlow3) ? 3631.7053f - 253.03806f * fSlow2 : 1387.4843f * fSlow4 + 3378.6672f)) - fSlow348))));
		float fSlow354 = std::min<float>(fSlow351 / fSlow353, 3.4028235e+38f) + 1.0f;
		float fSlow355 = ((iSlow3) ? 0.041079f * fSlow2 + 0.079651f : 0.12073f - 0.089086f * fSlow4);
		float fSlow356 = ((iSlow1) ? ((iSlow3) ? 0.039487f * fSlow2 + 0.057484f : 0.096971f - 0.067498f * fSlow4) : fSlow355);
		float fSlow357 = Ffi_morph_faustpower2_f(fSlow351 + 1.0f);
		float fSlow358 = std::min<float>(fConst3 * (fSlow357 * (fSlow356 + fSlow7 * (((iSlow1) ? fSlow355 : ((iSlow3) ? 0.02922f - 0.001246f * fSlow2 : 0.013929f * fSlow4 + 0.027974f)) - fSlow356)) / fSlow353), 3.4028235e+38f);
		float fSlow359 = std::min<float>(4.0f * (fSlow353 / fSlow357), 3.4028235e+38f);
		float fSlow360 = ((iSlow3) ? 1282.0504f * fSlow2 + 3268.314f : 78.93853f * fSlow4 + 4550.3643f);
		float fSlow361 = ((iSlow1) ? ((iSlow3) ? 448.53052f * fSlow2 + 3047.5156f : 1030.8326f * fSlow4 + 3496.0461f) : fSlow360);
		float fSlow362 = ((iSlow3) ? 0.009183f * fSlow2 + 0.036162f : 0.045345f - 0.016992f * fSlow4);
		float fSlow363 = ((iSlow1) ? ((iSlow3) ? 0.008776f * fSlow2 + 0.032205f : 0.040981f - 0.01081f * fSlow4) : fSlow362);
		float fSlow364 = tanhf(fConst2 / (fSlow363 + fSlow7 * (((iSlow1) ? fSlow362 : ((iSlow3) ? 0.024345f * fSlow2 + 0.036927f : 0.061272f - 0.04028f * fSlow4)) - fSlow363)));
		float fSlow365 = Ffi_morph_faustpower2_f(fSlow364);
		float fSlow366 = fSlow365 + (1.0f - fSlow365) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow361 + fSlow7 * (((iSlow1) ? fSlow360 : ((iSlow3) ? 3479.7234f - 260.60715f * fSlow2 : 1333.6292f * fSlow4 + 3219.1162f)) - fSlow361))));
		float fSlow367 = std::min<float>(fSlow364 / fSlow366, 3.4028235e+38f) + 1.0f;
		float fSlow368 = ((iSlow3) ? 0.268207f - 0.133245f * fSlow2 : 0.134962f - 0.126273f * fSlow4);
		float fSlow369 = ((iSlow1) ? ((iSlow3) ? 0.083415f - 0.006999f * fSlow2 : 0.076416f - 0.007342f * fSlow4) : fSlow368);
		float fSlow370 = Ffi_morph_faustpower2_f(fSlow364 + 1.0f);
		float fSlow371 = std::min<float>(fConst3 * (fSlow370 * (fSlow369 + fSlow7 * (((iSlow1) ? fSlow368 : ((iSlow3) ? 0.093521f - 0.064745f * fSlow2 : 0.011072f * fSlow4 + 0.028776f)) - fSlow369)) / fSlow366), 3.4028235e+38f);
		float fSlow372 = std::min<float>(4.0f * (fSlow366 / fSlow370), 3.4028235e+38f);
		float fSlow373 = ((iSlow3) ? 1429.949f * fSlow2 + 2983.8503f : 41.05244f * fSlow4 + 4413.7993f);
		float fSlow374 = ((iSlow1) ? ((iSlow3) ? 378.118f * fSlow2 + 2970.4438f : 1076.7572f * fSlow4 + 3348.562f) : fSlow373);
		float fSlow375 = ((iSlow3) ? 0.009811f * fSlow2 + 0.036326f : 0.011357f * fSlow4 + 0.046137f);
		float fSlow376 = ((iSlow1) ? ((iSlow3) ? 0.011902f * fSlow2 + 0.036868f : 0.04877f - 0.020363f * fSlow4) : fSlow375);
		float fSlow377 = tanhf(fConst2 / (fSlow376 + fSlow7 * (((iSlow1) ? fSlow375 : ((iSlow3) ? 0.012975f * fSlow2 + 0.038435f : 0.05141f - 0.032322f * fSlow4)) - fSlow376)));
		float fSlow378 = Ffi_morph_faustpower2_f(fSlow377);
		float fSlow379 = fSlow378 + (1.0f - fSlow378) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow374 + fSlow7 * (((iSlow1) ? fSlow373 : ((iSlow3) ? 3342.1897f - 290.74252f * fSlow2 : 1338.395f * fSlow4 + 3051.447f)) - fSlow374))));
		float fSlow380 = std::min<float>(fSlow377 / fSlow379, 3.4028235e+38f) + 1.0f;
		float fSlow381 = ((iSlow3) ? 0.047457f * fSlow2 + 0.041711f : 0.089168f - 0.072352f * fSlow4);
		float fSlow382 = ((iSlow1) ? ((iSlow3) ? 0.159442f * fSlow2 + 0.097678f : 0.25712f - 0.192254f * fSlow4) : fSlow381);
		float fSlow383 = Ffi_morph_faustpower2_f(fSlow377 + 1.0f);
		float fSlow384 = std::min<float>(fConst3 * (fSlow383 * (fSlow382 + fSlow7 * (((iSlow1) ? fSlow381 : ((iSlow3) ? 0.104651f - 0.004098f * fSlow2 : 0.100553f - 0.056938f * fSlow4)) - fSlow382)) / fSlow379), 3.4028235e+38f);
		float fSlow385 = std::min<float>(4.0f * (fSlow379 / fSlow383), 3.4028235e+38f);
		float fSlow386 = ((iSlow3) ? 1288.6215f * fSlow2 + 2782.6428f : 269.63208f * fSlow4 + 4071.2642f);
		float fSlow387 = ((iSlow1) ? ((iSlow3) ? 442.8299f * fSlow2 + 2792.6528f : 1021.8258f * fSlow4 + 3235.4827f) : fSlow386);
		float fSlow388 = ((iSlow3) ? 0.05051f - 0.019562f * fSlow2 : 0.030948f - 0.00496f * fSlow4);
		float fSlow389 = ((iSlow1) ? ((iSlow3) ? 0.01288f * fSlow2 + 0.032984f : 0.045864f - 0.018589f * fSlow4) : fSlow388);
		float fSlow390 = tanhf(fConst2 / (fSlow389 + fSlow7 * (((iSlow1) ? fSlow388 : ((iSlow3) ? 0.057999f - 0.006388f * fSlow2 : 0.051611f - 0.019598f * fSlow4)) - fSlow389)));
		float fSlow391 = Ffi_morph_faustpower2_f(fSlow390);
		float fSlow392 = fSlow391 + (1.0f - fSlow391) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow387 + fSlow7 * (((iSlow1) ? fSlow386 : ((iSlow3) ? 2967.4363f - 90.72323f * fSlow2 : 1352.0889f * fSlow4 + 2876.7131f)) - fSlow387))));
		float fSlow393 = std::min<float>(fSlow390 / fSlow392, 3.4028235e+38f) + 1.0f;
		float fSlow394 = ((iSlow3) ? 0.062276f * fSlow2 + 0.116704f : 0.17898f - 0.171517f * fSlow4);
		float fSlow395 = ((iSlow1) ? ((iSlow3) ? 0.055669f * fSlow2 + 0.072482f : 0.128151f - 0.087646f * fSlow4) : fSlow394);
		float fSlow396 = Ffi_morph_faustpower2_f(fSlow390 + 1.0f);
		float fSlow397 = std::min<float>(fConst3 * (fSlow396 * (fSlow395 + fSlow7 * (((iSlow1) ? fSlow394 : ((iSlow3) ? 0.053139f - 0.028951f * fSlow2 : 0.024188f - 0.010492f * fSlow4)) - fSlow395)) / fSlow392), 3.4028235e+38f);
		float fSlow398 = std::min<float>(4.0f * (fSlow392 / fSlow396), 3.4028235e+38f);
		float fSlow399 = ((iSlow3) ? 1125.3442f * fSlow2 + 2672.9075f : 94.10081f * fSlow4 + 3798.2517f);
		float fSlow400 = ((iSlow1) ? ((iSlow3) ? 385.86276f * fSlow2 + 2587.1409f : 1178.4542f * fSlow4 + 2973.0034f) : fSlow399);
		float fSlow401 = ((iSlow3) ? 0.07178f - 0.033824f * fSlow2 : 0.005843f * fSlow4 + 0.037956f);
		float fSlow402 = ((iSlow1) ? ((iSlow3) ? 0.021831f * fSlow2 + 0.024086f : 0.045917f - 0.021197f * fSlow4) : fSlow401);
		float fSlow403 = tanhf(fConst2 / (fSlow402 + fSlow7 * (((iSlow1) ? fSlow401 : ((iSlow3) ? 0.008101f * fSlow2 + 0.037272f : 0.045373f - 0.012019f * fSlow4)) - fSlow402)));
		float fSlow404 = Ffi_morph_faustpower2_f(fSlow403);
		float fSlow405 = fSlow404 + (1.0f - fSlow404) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow400 + fSlow7 * (((iSlow1) ? fSlow399 : ((iSlow3) ? 2821.186f - 96.5234f * fSlow2 : 948.99445f * fSlow4 + 2724.6626f)) - fSlow400))));
		float fSlow406 = std::min<float>(fSlow403 / fSlow405, 3.4028235e+38f) + 1.0f;
		float fSlow407 = ((iSlow3) ? 0.090181f - 0.014581f * fSlow2 : 0.085248f * fSlow4 + 0.0756f);
		float fSlow408 = ((iSlow1) ? ((iSlow3) ? 0.153562f * fSlow2 + 0.071332f : 0.224894f - 0.197675f * fSlow4) : fSlow407);
		float fSlow409 = Ffi_morph_faustpower2_f(fSlow403 + 1.0f);
		float fSlow410 = std::min<float>(fConst3 * (fSlow409 * (fSlow408 + fSlow7 * (((iSlow1) ? fSlow407 : ((iSlow3) ? 0.383899f - 0.297532f * fSlow2 : 0.021604f * fSlow4 + 0.086367f)) - fSlow408)) / fSlow405), 3.4028235e+38f);
		float fSlow411 = std::min<float>(4.0f * (fSlow405 / fSlow409), 3.4028235e+38f);
		float fSlow412 = ((iSlow3) ? 1123.853f * fSlow2 + 2445.41f : 179.11232f * fSlow4 + 3569.263f);
		float fSlow413 = ((iSlow1) ? ((iSlow3) ? 475.9489f * fSlow2 + 2382.344f : 646.8076f * fSlow4 + 2858.293f) : fSlow412);
		float fSlow414 = ((iSlow3) ? 0.059744f - 0.02969f * fSlow2 : 0.011657f * fSlow4 + 0.030054f);
		float fSlow415 = ((iSlow1) ? ((iSlow3) ? 0.034464f * fSlow2 + 0.018537f : 0.053001f - 0.003553f * fSlow4) : fSlow414);
		float fSlow416 = tanhf(fConst2 / (fSlow415 + fSlow7 * (((iSlow1) ? fSlow414 : ((iSlow3) ? 0.064964f - 0.014029f * fSlow2 : 0.017958f * fSlow4 + 0.050935f)) - fSlow415)));
		float fSlow417 = Ffi_morph_faustpower2_f(fSlow416);
		float fSlow418 = fSlow417 + (1.0f - fSlow417) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow413 + fSlow7 * (((iSlow1) ? fSlow412 : ((iSlow3) ? 2672.4702f - 173.07303f * fSlow2 : 931.98846f * fSlow4 + 2499.3972f)) - fSlow413))));
		float fSlow419 = std::min<float>(fSlow416 / fSlow418, 3.4028235e+38f) + 1.0f;
		float fSlow420 = ((iSlow3) ? 0.021233f * fSlow2 + 0.134081f : 0.155314f - 0.09603f * fSlow4);
		float fSlow421 = ((iSlow1) ? ((iSlow3) ? 0.042067f * fSlow2 + 0.048839f : 0.090906f - 0.048702f * fSlow4) : fSlow420);
		float fSlow422 = Ffi_morph_faustpower2_f(fSlow416 + 1.0f);
		float fSlow423 = std::min<float>(fConst3 * (fSlow422 * (fSlow421 + fSlow7 * (((iSlow1) ? fSlow420 : ((iSlow3) ? 0.112585f - 0.035612f * fSlow2 : 0.076973f - 0.05387f * fSlow4)) - fSlow421)) / fSlow418), 3.4028235e+38f);
		float fSlow424 = std::min<float>(4.0f * (fSlow418 / fSlow422), 3.4028235e+38f);
		float fSlow425 = ((iSlow3) ? 1005.5914f * fSlow2 + 2190.8145f : 325.64194f * fSlow4 + 3196.406f);
		float fSlow426 = ((iSlow1) ? ((iSlow3) ? 562.2042f * fSlow2 + 2185.7988f : 640.5075f * fSlow4 + 2748.0032f) : fSlow425);
		float fSlow427 = ((iSlow3) ? 0.073765f - 0.034325f * fSlow2 : 0.029124f * fSlow4 + 0.03944f);
		float fSlow428 = ((iSlow1) ? ((iSlow3) ? 0.02995f - 0.010736f * fSlow2 : 0.02813f * fSlow4 + 0.019214f) : fSlow427);
		float fSlow429 = tanhf(fConst2 / (fSlow428 + fSlow7 * (((iSlow1) ? fSlow427 : ((iSlow3) ? 0.066401f - 0.013583f * fSlow2 : 0.021891f * fSlow4 + 0.052818f)) - fSlow428)));
		float fSlow430 = Ffi_morph_faustpower2_f(fSlow429);
		float fSlow431 = fSlow430 + (1.0f - fSlow430) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow426 + fSlow7 * (((iSlow1) ? fSlow425 : ((iSlow3) ? 2533.3542f - 139.34753f * fSlow2 : 935.54895f * fSlow4 + 2394.0068f)) - fSlow426))));
		float fSlow432 = std::min<float>(fSlow429 / fSlow431, 3.4028235e+38f) + 1.0f;
		float fSlow433 = ((iSlow3) ? 0.302569f - 0.17804f * fSlow2 : 0.124529f - 0.114762f * fSlow4);
		float fSlow434 = ((iSlow1) ? ((iSlow3) ? 0.161678f - 0.118752f * fSlow2 : 0.042926f - 0.000651f * fSlow4) : fSlow433);
		float fSlow435 = Ffi_morph_faustpower2_f(fSlow429 + 1.0f);
		float fSlow436 = std::min<float>(fConst3 * (fSlow435 * (fSlow434 + fSlow7 * (((iSlow1) ? fSlow433 : ((iSlow3) ? 0.062214f - 0.034815f * fSlow2 : 0.016601f * fSlow4 + 0.027399f)) - fSlow434)) / fSlow431), 3.4028235e+38f);
		float fSlow437 = std::min<float>(4.0f * (fSlow431 / fSlow435), 3.4028235e+38f);
		float fSlow438 = ((iSlow3) ? 795.44165f * fSlow2 + 1983.8325f : 167.48326f * fSlow4 + 2779.2742f);
		float fSlow439 = ((iSlow1) ? ((iSlow3) ? 562.14355f * fSlow2 + 2020.1691f : 695.454f * fSlow4 + 2582.3127f) : fSlow438);
		float fSlow440 = ((iSlow3) ? 0.079021f - 0.048154f * fSlow2 : 0.005273f * fSlow4 + 0.030867f);
		float fSlow441 = ((iSlow1) ? ((iSlow3) ? 0.059098f - 0.023858f * fSlow2 : 0.033823f * fSlow4 + 0.03524f) : fSlow440);
		float fSlow442 = tanhf(fConst2 / (fSlow441 + fSlow7 * (((iSlow1) ? fSlow440 : ((iSlow3) ? 0.12083f - 0.066636f * fSlow2 : 0.054194f - 0.040041f * fSlow4)) - fSlow441)));
		float fSlow443 = Ffi_morph_faustpower2_f(fSlow442);
		float fSlow444 = fSlow443 + (1.0f - fSlow443) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow439 + fSlow7 * (((iSlow1) ? fSlow438 : ((iSlow3) ? 105.553955f * fSlow2 + 2197.107f : 851.6212f * fSlow4 + 2302.661f)) - fSlow439))));
		float fSlow445 = std::min<float>(fSlow442 / fSlow444, 3.4028235e+38f) + 1.0f;
		float fSlow446 = ((iSlow3) ? 0.128493f - 0.104529f * fSlow2 : 0.023964f - 0.010776f * fSlow4);
		float fSlow447 = ((iSlow1) ? ((iSlow3) ? 0.116274f - 0.059842f * fSlow2 : 0.103847f * fSlow4 + 0.056432f) : fSlow446);
		float fSlow448 = Ffi_morph_faustpower2_f(fSlow442 + 1.0f);
		float fSlow449 = std::min<float>(fConst3 * (fSlow448 * (fSlow447 + fSlow7 * (((iSlow1) ? fSlow446 : ((iSlow3) ? 0.147543f - 0.076822f * fSlow2 : 0.070721f - 0.056885f * fSlow4)) - fSlow447)) / fSlow444), 3.4028235e+38f);
		float fSlow450 = std::min<float>(4.0f * (fSlow444 / fSlow448), 3.4028235e+38f);
		float fSlow451 = ((iSlow3) ? 613.06366f * fSlow2 + 1839.1631f : 329.2404f * fSlow4 + 2452.2268f);
		float fSlow452 = ((iSlow1) ? ((iSlow3) ? 500.15796f * fSlow2 + 1950.8091f : 249.07468f * fSlow4 + 2450.967f) : fSlow451);
		float fSlow453 = ((iSlow3) ? 0.007854f * fSlow2 + 0.05276f : 0.060614f - 0.017759f * fSlow4);
		float fSlow454 = ((iSlow1) ? ((iSlow3) ? 0.058375f - 0.019113f * fSlow2 : 0.011927f * fSlow4 + 0.039262f) : fSlow453);
		float fSlow455 = tanhf(fConst2 / (fSlow454 + fSlow7 * (((iSlow1) ? fSlow453 : ((iSlow3) ? 0.068871f - 0.00187f * fSlow2 : 0.067001f - 0.006764f * fSlow4)) - fSlow454)));
		float fSlow456 = Ffi_morph_faustpower2_f(fSlow455);
		float fSlow457 = fSlow456 + (1.0f - fSlow456) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow452 + fSlow7 * (((iSlow1) ? fSlow451 : ((iSlow3) ? 167.37387f * fSlow2 + 1994.9257f : 511.8359f * fSlow4 + 2162.2996f)) - fSlow452))));
		float fSlow458 = std::min<float>(fSlow455 / fSlow457, 3.4028235e+38f) + 1.0f;
		float fSlow459 = ((iSlow3) ? 0.060371f * fSlow2 + 0.037156f : 0.097527f - 0.090492f * fSlow4);
		float fSlow460 = ((iSlow1) ? ((iSlow3) ? 0.19215f * fSlow2 + 0.160114f : 0.352264f - 0.177852f * fSlow4) : fSlow459);
		float fSlow461 = Ffi_morph_faustpower2_f(fSlow455 + 1.0f);
		float fSlow462 = std::min<float>(fConst3 * (fSlow461 * (fSlow460 + fSlow7 * (((iSlow1) ? fSlow459 : ((iSlow3) ? 0.193343f - 0.128627f * fSlow2 : 0.094884f * fSlow4 + 0.064716f)) - fSlow460)) / fSlow457), 3.4028235e+38f);
		float fSlow463 = std::min<float>(4.0f * (fSlow457 / fSlow461), 3.4028235e+38f);
		float fSlow464 = ((iSlow3) ? 581.0075f * fSlow2 + 1704.7762f : 280.65182f * fSlow4 + 2285.7837f);
		float fSlow465 = ((iSlow1) ? ((iSlow3) ? 313.19724f * fSlow2 + 1860.7003f : 420.43997f * fSlow4 + 2173.8975f) : fSlow464);
		float fSlow466 = ((iSlow3) ? 0.005962f * fSlow2 + 0.05539f : 0.020597f * fSlow4 + 0.061352f);
		float fSlow467 = ((iSlow1) ? ((iSlow3) ? 0.047413f - 0.006742f * fSlow2 : 0.006819f * fSlow4 + 0.040671f) : fSlow466);
		float fSlow468 = tanhf(fConst2 / (fSlow467 + fSlow7 * (((iSlow1) ? fSlow466 : ((iSlow3) ? 0.079975f - 0.007979f * fSlow2 : 0.071996f - 0.037005f * fSlow4)) - fSlow467)));
		float fSlow469 = Ffi_morph_faustpower2_f(fSlow468);
		float fSlow470 = fSlow469 + (1.0f - fSlow469) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow465 + fSlow7 * (((iSlow1) ? fSlow464 : ((iSlow3) ? 211.27103f * fSlow2 + 1628.9448f : 161.59038f * fSlow4 + 1840.2158f)) - fSlow465))));
		float fSlow471 = std::min<float>(fSlow468 / fSlow470, 3.4028235e+38f) + 1.0f;
		float fSlow472 = ((iSlow3) ? 0.204924f * fSlow2 + 0.105021f : 0.309945f - 0.251771f * fSlow4);
		float fSlow473 = ((iSlow1) ? ((iSlow3) ? 0.259307f * fSlow2 + 0.244054f : 0.503361f - 0.311137f * fSlow4) : fSlow472);
		float fSlow474 = Ffi_morph_faustpower2_f(fSlow468 + 1.0f);
		float fSlow475 = std::min<float>(fConst3 * (fSlow474 * (fSlow473 + fSlow7 * (((iSlow1) ? fSlow472 : ((iSlow3) ? 0.244908f - 0.064444f * fSlow2 : 0.180464f - 0.163808f * fSlow4)) - fSlow473)) / fSlow470), 3.4028235e+38f);
		float fSlow476 = std::min<float>(4.0f * (fSlow470 / fSlow474), 3.4028235e+38f);
		float fSlow477 = ((iSlow3) ? 537.95026f * fSlow2 + 1545.9506f : 367.31976f * fSlow4 + 2083.901f);
		float fSlow478 = ((iSlow1) ? ((iSlow3) ? 210.86137f * fSlow2 + 1727.8253f : 401.51764f * fSlow4 + 1938.6868f) : fSlow477);
		float fSlow479 = ((iSlow3) ? 0.01543f * fSlow2 + 0.046195f : 0.020991f * fSlow4 + 0.061625f);
		float fSlow480 = ((iSlow1) ? ((iSlow3) ? 0.045315f - 0.020538f * fSlow2 : 0.033351f * fSlow4 + 0.024777f) : fSlow479);
		float fSlow481 = tanhf(fConst2 / (fSlow480 + fSlow7 * (((iSlow1) ? fSlow479 : ((iSlow3) ? 0.102785f - 0.035452f * fSlow2 : 0.021216f * fSlow4 + 0.067333f)) - fSlow480)));
		float fSlow482 = Ffi_morph_faustpower2_f(fSlow481);
		float fSlow483 = fSlow482 + (1.0f - fSlow482) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow478 + fSlow7 * (((iSlow1) ? fSlow477 : ((iSlow3) ? 26.946182f * fSlow2 + 1540.4204f : 210.45299f * fSlow4 + 1567.3666f)) - fSlow478))));
		float fSlow484 = std::min<float>(fSlow481 / fSlow483, 3.4028235e+38f) + 1.0f;
		float fSlow485 = ((iSlow3) ? 0.101797f * fSlow2 + 0.898203f : 1.0f - 0.97035f * fSlow4);
		float fSlow486 = ((iSlow1) ? ((iSlow3) ? 0.131491f - 0.071055f * fSlow2 : 0.024677f * fSlow4 + 0.060436f) : fSlow485);
		float fSlow487 = Ffi_morph_faustpower2_f(fSlow481 + 1.0f);
		float fSlow488 = std::min<float>(fConst3 * (fSlow487 * (fSlow486 + fSlow7 * (((iSlow1) ? fSlow485 : ((iSlow3) ? 0.006706f * fSlow2 + 0.168681f : 0.175387f - 0.081861f * fSlow4)) - fSlow486)) / fSlow483), 3.4028235e+38f);
		float fSlow489 = std::min<float>(4.0f * (fSlow483 / fSlow487), 3.4028235e+38f);
		float fSlow490 = ((iSlow3) ? 450.22385f * fSlow2 + 1226.9227f : 418.4399f * fSlow4 + 1677.1466f);
		float fSlow491 = ((iSlow1) ? ((iSlow3) ? 240.07812f * fSlow2 + 1577.1387f : 143.76831f * fSlow4 + 1817.2168f) : fSlow490);
		float fSlow492 = ((iSlow3) ? 0.005938f * fSlow2 + 0.054547f : 0.060485f - 0.000694f * fSlow4);
		float fSlow493 = ((iSlow1) ? ((iSlow3) ? 0.060621f - 0.033823f * fSlow2 : 0.014016f * fSlow4 + 0.026798f) : fSlow492);
		float fSlow494 = tanhf(fConst2 / (fSlow493 + fSlow7 * (((iSlow1) ? fSlow492 : ((iSlow3) ? 0.103862f - 0.045335f * fSlow2 : 0.022646f * fSlow4 + 0.058527f)) - fSlow493)));
		float fSlow495 = Ffi_morph_faustpower2_f(fSlow494);
		float fSlow496 = fSlow495 + (1.0f - fSlow495) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow491 + fSlow7 * (((iSlow1) ? fSlow490 : ((iSlow3) ? 74.39823f * fSlow2 + 1404.011f : 37.139362f * fSlow4 + 1478.4092f)) - fSlow491))));
		float fSlow497 = std::min<float>(fSlow494 / fSlow496, 3.4028235e+38f) + 1.0f;
		float fSlow498 = ((iSlow3) ? 0.083986f * fSlow2 + 0.078666f : 0.025338f * fSlow4 + 0.162652f);
		float fSlow499 = ((iSlow1) ? ((iSlow3) ? 0.206985f - 0.086221f * fSlow2 : 0.120764f - 0.097105f * fSlow4) : fSlow498);
		float fSlow500 = Ffi_morph_faustpower2_f(fSlow494 + 1.0f);
		float fSlow501 = std::min<float>(fConst3 * (fSlow500 * (fSlow499 + fSlow7 * (((iSlow1) ? fSlow498 : ((iSlow3) ? 0.266577f * fSlow2 + 0.043454f : 0.058155f * fSlow4 + 0.310031f)) - fSlow499)) / fSlow496), 3.4028235e+38f);
		float fSlow502 = std::min<float>(4.0f * (fSlow496 / fSlow500), 3.4028235e+38f);
		float fSlow503 = ((iSlow3) ? 425.69965f * fSlow2 + 1098.8634f : 240.07825f * fSlow4 + 1524.563f);
		float fSlow504 = ((iSlow1) ? ((iSlow3) ? 254.14207f * fSlow2 + 1394.79f : 176.92564f * fSlow4 + 1648.9321f) : fSlow503);
		float fSlow505 = ((iSlow3) ? 0.067029f - 0.012397f * fSlow2 : 0.019676f * fSlow4 + 0.054632f);
		float fSlow506 = ((iSlow1) ? ((iSlow3) ? 0.066531f - 0.016926f * fSlow2 : 0.049605f - 0.006356f * fSlow4) : fSlow505);
		float fSlow507 = tanhf(fConst2 / (fSlow506 + fSlow7 * (((iSlow1) ? fSlow505 : ((iSlow3) ? 0.039899f * fSlow2 + 0.119615f : 0.159514f - 0.027974f * fSlow4)) - fSlow506)));
		float fSlow508 = Ffi_morph_faustpower2_f(fSlow507);
		float fSlow509 = fSlow508 + (1.0f - fSlow508) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow504 + fSlow7 * (((iSlow1) ? fSlow503 : ((iSlow3) ? 36.208252f * fSlow2 + 1203.1028f : 1239.311f - 29.378649f * fSlow4)) - fSlow504))));
		float fSlow510 = std::min<float>(fSlow507 / fSlow509, 3.4028235e+38f) + 1.0f;
		float fSlow511 = ((iSlow3) ? 0.104616f * fSlow2 + 0.182057f : 0.286673f - 0.041432f * fSlow4);
		float fSlow512 = ((iSlow1) ? ((iSlow3) ? 0.463743f - 0.356058f * fSlow2 : 0.107685f - 0.083618f * fSlow4) : fSlow511);
		float fSlow513 = Ffi_morph_faustpower2_f(fSlow507 + 1.0f);
		float fSlow514 = std::min<float>(fConst3 * (fSlow513 * (fSlow512 + fSlow7 * (((iSlow1) ? fSlow511 : ((iSlow3) ? 0.232076f - 0.181421f * fSlow2 : 0.555112f * fSlow4 + 0.050655f)) - fSlow512)) / fSlow509), 3.4028235e+38f);
		float fSlow515 = std::min<float>(4.0f * (fSlow509 / fSlow513), 3.4028235e+38f);
		float fSlow516 = ((iSlow3) ? 287.86853f * fSlow2 + 992.20044f : 124.8791f * fSlow4 + 1280.069f);
		float fSlow517 = ((iSlow1) ? ((iSlow3) ? 33.614304f * fSlow2 + 1287.7014f : 283.16318f * fSlow4 + 1321.3157f) : fSlow516);
		float fSlow518 = ((iSlow3) ? 0.055543f - 0.029666f * fSlow2 : 0.037952f * fSlow4 + 0.025877f);
		float fSlow519 = ((iSlow1) ? ((iSlow3) ? 0.052897f - 0.019907f * fSlow2 : 0.03299f - 0.00608f * fSlow4) : fSlow518);
		float fSlow520 = tanhf(fConst2 / (fSlow519 + fSlow7 * (((iSlow1) ? fSlow518 : ((iSlow3) ? 0.130569f - 0.01681f * fSlow2 : 0.007035f * fSlow4 + 0.113759f)) - fSlow519)));
		float fSlow521 = Ffi_morph_faustpower2_f(fSlow520);
		float fSlow522 = fSlow521 + (1.0f - fSlow521) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow517 + fSlow7 * (((iSlow1) ? fSlow516 : ((iSlow3) ? 1096.7743f - 29.30147f * fSlow2 : 1067.4728f - 42.48749f * fSlow4)) - fSlow517))));
		float fSlow523 = std::min<float>(fSlow520 / fSlow522, 3.4028235e+38f) + 1.0f;
		float fSlow524 = ((iSlow3) ? 0.283249f - 0.203294f * fSlow2 : 0.079955f - 0.057555f * fSlow4);
		float fSlow525 = ((iSlow1) ? ((iSlow3) ? 0.025918f * fSlow2 + 0.157813f : 0.183731f - 0.025004f * fSlow4) : fSlow524);
		float fSlow526 = Ffi_morph_faustpower2_f(fSlow520 + 1.0f);
		float fSlow527 = std::min<float>(fConst3 * (fSlow526 * (fSlow525 + fSlow7 * (((iSlow1) ? fSlow524 : ((iSlow3) ? 0.077669f * fSlow2 + 0.141424f : 0.219093f - 0.192253f * fSlow4)) - fSlow525)) / fSlow522), 3.4028235e+38f);
		float fSlow528 = std::min<float>(4.0f * (fSlow522 / fSlow526), 3.4028235e+38f);
		float fSlow529 = ((iSlow3) ? 290.21884f * fSlow2 + 855.5764f : 85.55823f * fSlow4 + 1145.7952f);
		float fSlow530 = ((iSlow1) ? ((iSlow3) ? 1125.2039f - 36.80192f * fSlow2 : 320.4213f * fSlow4 + 1088.4019f) : fSlow529);
		float fSlow531 = ((iSlow3) ? 0.083836f - 0.006046f * fSlow2 : 0.07779f - 0.034703f * fSlow4);
		float fSlow532 = ((iSlow1) ? ((iSlow3) ? 0.050149f - 0.026176f * fSlow2 : 0.023973f - 0.003872f * fSlow4) : fSlow531);
		float fSlow533 = tanhf(fConst2 / (fSlow532 + fSlow7 * (((iSlow1) ? fSlow531 : ((iSlow3) ? 0.194764f - 0.067639f * fSlow2 : 0.127125f - 0.051953f * fSlow4)) - fSlow532)));
		float fSlow534 = Ffi_morph_faustpower2_f(fSlow533);
		float fSlow535 = fSlow534 + (1.0f - fSlow534) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow530 + fSlow7 * (((iSlow1) ? fSlow529 : ((iSlow3) ? 26.764854f * fSlow2 + 911.2614f : 938.0263f - 75.252686f * fSlow4)) - fSlow530))));
		float fSlow536 = std::min<float>(fSlow533 / fSlow535, 3.4028235e+38f) + 1.0f;
		float fSlow537 = ((iSlow3) ? 0.001538f * fSlow2 + 0.041223f : 0.042761f - 0.03192f * fSlow4);
		float fSlow538 = ((iSlow1) ? ((iSlow3) ? 0.114084f * fSlow2 + 0.115279f : 0.229363f - 0.115382f * fSlow4) : fSlow537);
		float fSlow539 = Ffi_morph_faustpower2_f(fSlow533 + 1.0f);
		float fSlow540 = std::min<float>(fConst3 * (fSlow539 * (fSlow538 + fSlow7 * (((iSlow1) ? fSlow537 : ((iSlow3) ? 0.21942f * fSlow2 + 0.127173f : 0.346593f - 0.320485f * fSlow4)) - fSlow538)) / fSlow535), 3.4028235e+38f);
		float fSlow541 = std::min<float>(4.0f * (fSlow535 / fSlow539), 3.4028235e+38f);
		float fSlow542 = ((iSlow3) ? 126.27457f * fSlow2 + 637.81366f : 364.6816f * fSlow4 + 764.0882f);
		float fSlow543 = ((iSlow1) ? ((iSlow3) ? 981.5843f - 3.304995f * fSlow2 : 267.1754f * fSlow4 + 978.2793f) : fSlow542);
		float fSlow544 = ((iSlow3) ? 0.165197f - 0.028395f * fSlow2 : 0.136802f - 0.117327f * fSlow4);
		float fSlow545 = ((iSlow1) ? ((iSlow3) ? 0.131998f - 0.097894f * fSlow2 : 0.034104f - 0.013969f * fSlow4) : fSlow544);
		float fSlow546 = tanhf(fConst2 / (fSlow545 + fSlow7 * (((iSlow1) ? fSlow544 : ((iSlow3) ? 0.001323f * fSlow2 + 0.131234f : 0.132557f - 0.074166f * fSlow4)) - fSlow545)));
		float fSlow547 = Ffi_morph_faustpower2_f(fSlow546);
		float fSlow548 = fSlow547 + (1.0f - fSlow547) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow543 + fSlow7 * (((iSlow1) ? fSlow542 : ((iSlow3) ? 41.18657f * fSlow2 + 772.21967f : 18.417112f * fSlow4 + 813.40625f)) - fSlow543))));
		float fSlow549 = std::min<float>(fSlow546 / fSlow548, 3.4028235e+38f) + 1.0f;
		float fSlow550 = ((iSlow3) ? 0.359595f - 0.079122f * fSlow2 : 0.280473f - 0.254615f * fSlow4);
		float fSlow551 = ((iSlow1) ? ((iSlow3) ? 0.549911f - 0.3711f * fSlow2 : 0.178811f - 0.000126f * fSlow4) : fSlow550);
		float fSlow552 = Ffi_morph_faustpower2_f(fSlow546 + 1.0f);
		float fSlow553 = std::min<float>(fConst3 * (fSlow552 * (fSlow551 + fSlow7 * (((iSlow1) ? fSlow550 : ((iSlow3) ? 0.663184f - 0.428013f * fSlow2 : 0.235171f - 0.209666f * fSlow4)) - fSlow551)) / fSlow548), 3.4028235e+38f);
		float fSlow554 = std::min<float>(4.0f * (fSlow548 / fSlow552), 3.4028235e+38f);
		float fSlow555 = ((iSlow3) ? 159.30103f * fSlow2 + 523.6266f : 250.92805f * fSlow4 + 682.9276f);
		float fSlow556 = ((iSlow1) ? ((iSlow3) ? 53.180077f * fSlow2 + 775.00256f : 149.49306f * fSlow4 + 828.1826f) : fSlow555);
		float fSlow557 = ((iSlow3) ? 0.01303f * fSlow2 + 0.08444f : 0.100047f * fSlow4 + 0.09747f);
		float fSlow558 = ((iSlow1) ? ((iSlow3) ? 0.023532f * fSlow2 + 0.026433f : 0.00089f * fSlow4 + 0.049965f) : fSlow557);
		float fSlow559 = tanhf(fConst2 / (fSlow558 + fSlow7 * (((iSlow1) ? fSlow557 : ((iSlow3) ? 0.004598f * fSlow2 + 0.103791f : 0.179034f * fSlow4 + 0.108389f)) - fSlow558)));
		float fSlow560 = Ffi_morph_faustpower2_f(fSlow559);
		float fSlow561 = fSlow560 + (1.0f - fSlow560) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow556 + fSlow7 * (((iSlow1) ? fSlow555 : ((iSlow3) ? 172.06265f * fSlow2 + 555.0411f : 727.1037f - 124.23113f * fSlow4)) - fSlow556))));
		float fSlow562 = std::min<float>(fSlow559 / fSlow561, 3.4028235e+38f) + 1.0f;
		float fSlow563 = ((iSlow3) ? 0.55471f - 0.35463f * fSlow2 : 0.20008f - 0.089482f * fSlow4);
		float fSlow564 = ((iSlow1) ? ((iSlow3) ? 0.199151f * fSlow2 + 0.515946f : 0.715097f - 0.352481f * fSlow4) : fSlow563);
		float fSlow565 = Ffi_morph_faustpower2_f(fSlow559 + 1.0f);
		float fSlow566 = std::min<float>(fConst3 * (fSlow565 * (fSlow564 + fSlow7 * (((iSlow1) ? fSlow563 : ((iSlow3) ? 0.130557f * fSlow2 + 0.167366f : 0.297923f - 0.075548f * fSlow4)) - fSlow564)) / fSlow561), 3.4028235e+38f);
		float fSlow567 = std::min<float>(4.0f * (fSlow561 / fSlow565), 3.4028235e+38f);
		float fSlow568 = ((iSlow3) ? 122.21689f * fSlow2 + 426.38156f : 67.26439f * fSlow4 + 548.59845f);
		float fSlow569 = ((iSlow1) ? ((iSlow3) ? 109.67344f * fSlow2 + 527.94556f : 223.27843f * fSlow4 + 637.619f) : fSlow568);
		float fSlow570 = ((iSlow3) ? 0.179001f - 0.116672f * fSlow2 : 0.013727f * fSlow4 + 0.062329f);
		float fSlow571 = ((iSlow1) ? ((iSlow3) ? 0.088069f - 0.017413f * fSlow2 : 0.070656f - 0.040457f * fSlow4) : fSlow570);
		float fSlow572 = tanhf(fConst2 / (fSlow571 + fSlow7 * (((iSlow1) ? fSlow570 : ((iSlow3) ? 0.021768f * fSlow2 + 0.24798f : 0.269748f - 0.193025f * fSlow4)) - fSlow571)));
		float fSlow573 = Ffi_morph_faustpower2_f(fSlow572);
		float fSlow574 = fSlow573 + (1.0f - fSlow573) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow569 + fSlow7 * (((iSlow1) ? fSlow568 : ((iSlow3) ? 209.3031f * fSlow2 + 336.3436f : 545.6467f - 69.26226f * fSlow4)) - fSlow569))));
		float fSlow575 = std::min<float>(fSlow572 / fSlow574, 3.4028235e+38f) + 1.0f;
		float fSlow576 = ((iSlow3) ? 0.505589f * fSlow2 + 0.292592f : 0.798181f - 0.360686f * fSlow4);
		float fSlow577 = ((iSlow1) ? ((iSlow3) ? 1.0f - 0.702803f * fSlow2 : 0.389373f * fSlow4 + 0.297197f) : fSlow576);
		float fSlow578 = Ffi_morph_faustpower2_f(fSlow572 + 1.0f);
		float fSlow579 = std::min<float>(fConst3 * (fSlow578 * (fSlow577 + fSlow7 * (((iSlow1) ? fSlow576 : ((iSlow3) ? 1.0f - 0.613935f * fSlow2 : 0.223646f * fSlow4 + 0.386065f)) - fSlow577)) / fSlow574), 3.4028235e+38f);
		float fSlow580 = std::min<float>(4.0f * (fSlow574 / fSlow578), 3.4028235e+38f);
		float fSlow581 = ((iSlow3) ? 10.26815f * fSlow2 + 306.24338f : 64.399124f * fSlow4 + 316.51154f);
		float fSlow582 = ((iSlow1) ? ((iSlow3) ? 65.570175f * fSlow2 + 375.0082f : 70.54113f * fSlow4 + 440.57837f) : fSlow581);
		float fSlow583 = ((iSlow3) ? 0.236061f - 0.025391f * fSlow2 : 0.21067f - 0.017016f * fSlow4);
		float fSlow584 = ((iSlow1) ? ((iSlow3) ? 0.034454f * fSlow2 + 0.102256f : 0.063331f * fSlow4 + 0.13671f) : fSlow583);
		float fSlow585 = tanhf(fConst2 / (fSlow584 + (((iSlow1) ? fSlow583 : ((iSlow3) ? 0.417113f - 0.222052f * fSlow2 : 0.088483f * fSlow4 + 0.195061f)) - fSlow584) * fSlow7));
		float fSlow586 = Ffi_morph_faustpower2_f(fSlow585);
		float fSlow587 = fSlow586 + (1.0f - fSlow586) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow582 + fSlow7 * (((iSlow1) ? fSlow581 : ((iSlow3) ? 96.58119f * fSlow2 + 222.23163f : 318.81284f - 32.67842f * fSlow4)) - fSlow582))));
		float fSlow588 = std::min<float>(fSlow585 / fSlow587, 3.4028235e+38f) + 1.0f;
		float fSlow589 = ((iSlow3) ? 1.0f - 0.000359f * fSlow2 : 0.000359f * fSlow4 + 0.999641f);
		float fSlow590 = ((iSlow1) ? ((iSlow3) ? 0.00893f * fSlow2 + 0.99107f : 1.0f) : fSlow589);
		float fSlow591 = Ffi_morph_faustpower2_f(fSlow585 + 1.0f);
		float fSlow592 = std::min<float>(fConst3 * (fSlow591 * (fSlow590 + fSlow7 * (((iSlow1) ? fSlow589 : ((iSlow3) ? 0.418773f * fSlow2 + 0.581227f : 1.0f)) - fSlow590)) / fSlow587), 3.4028235e+38f);
		float fSlow593 = std::min<float>(4.0f * (fSlow587 / fSlow591), 3.4028235e+38f);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iRec14[0] = 0;
			int iRec15 = iRec14[1];
			fRec18[0] = fRec18[1] + fRec19[1];
			float fRec20 = float(iRec6[1]) - 0.9978437f * (0.7f * fRec21[2] + 0.15f * (fRec21[1] + fRec21[3]));
			fRec28[0] = fSlow46 * (fSlow27 * (fSlow28 * (fSlow45 * fRec2[(IOTA0 - iSlow44) & 2047] - fSlow42 * fRec2[(IOTA0 - iSlow41) & 2047]) + fSlow39 * fRec2[(IOTA0 - iSlow38) & 2047]) - fSlow36 * fRec2[(IOTA0 - iSlow35) & 2047]) + fSlow33 * fRec2[(IOTA0 - iSlow25) & 2047];
			fRec31[0] = 0.05f * (fRec31[1] + std::min<float>(3.4028235e+38f, fRec28[2] - fRec28[1]));
			float fRec29 = fRec31[0] + fRec28[1];
			fVec0[0] = fSlow47;
			iRec32[0] = (iRec32[1] + (iRec32[1] > 0)) * (fSlow47 <= fVec0[1]) + (fSlow47 > fVec0[1]);
			float fTemp0 = fSlow48 * float(iRec32[0]);
			iRec36[0] = 1103515245 * iRec36[1] + 12345;
			float fTemp1 = 4.656613e-10f * float(iRec36[0]);
			float fTemp2 = fTemp1 - (fSlow50 * fRec33[1] + fRec34[1]);
			fRec33[0] = fRec33[1] + fSlow52 * fTemp2;
			float fTemp3 = fRec33[1] + fSlow51 * fTemp2;
			fRec34[0] = fRec34[1] + fSlow53 * fTemp3;
			float fRec35 = fRec34[1] + fSlow49 * fTemp3;
			float fTemp4 = fSlow54 * fRec35 * std::max<float>(0.0f, std::min<float>(fTemp0, 2.0f - fTemp0));
			fRec37[0] = fRec0[1];
			fRec38[IOTA0 & 2047] = -(0.9978437f * (0.7f * fRec37[2] + 0.15f * (fRec37[1] + fRec37[3])));
			fVec1[0] = fSlow80 * (fSlow61 * (fSlow62 * (fSlow79 * fRec38[(IOTA0 - iSlow78) & 2047] - fSlow76 * fRec38[(IOTA0 - iSlow75) & 2047]) + fSlow73 * fRec38[(IOTA0 - iSlow72) & 2047]) - fSlow70 * fRec38[(IOTA0 - iSlow69) & 2047]) + fSlow67 * fRec38[(IOTA0 - iSlow59) & 2047];
			float fTemp5 = fVec1[1] + fTemp4;
			fVec2[0] = fTemp5;
			fRec39[0] = 0.05f * (fRec39[1] + std::min<float>(3.4028235e+38f, fVec2[2] - fVec2[1]));
			float fTemp6 = fRec39[0] + fVec2[1];
			fVec3[IOTA0 & 2047] = fTemp6;
			float fRec30 = fSlow46 * (fSlow27 * (fSlow28 * (fSlow45 * fVec3[(IOTA0 - iSlow43) & 2047] - fSlow42 * fVec3[(IOTA0 - iSlow40) & 2047]) + fSlow39 * fVec3[(IOTA0 - iSlow37) & 2047]) - fSlow36 * fVec3[(IOTA0 - iSlow34) & 2047]) + fSlow33 * fVec3[(IOTA0 - iSlow24) & 2047];
			fRec25[0] = fRec29;
			float fRec26 = fTemp4 + fRec25[1];
			float fRec27 = fRec30;
			fRec22[IOTA0 & 2047] = fRec26;
			float fRec23 = fSlow80 * (fSlow61 * (fSlow62 * (fSlow79 * fRec22[(IOTA0 - iSlow85) & 2047] - fSlow76 * fRec22[(IOTA0 - iSlow84) & 2047]) + fSlow73 * fRec22[(IOTA0 - iSlow83) & 2047]) - fSlow70 * fRec22[(IOTA0 - iSlow82) & 2047]) + fSlow67 * fRec22[(IOTA0 - iSlow81) & 2047];
			fRec24[0] = fRec27;
			fRec21[0] = fRec24[1];
			float fTemp7 = fRec21[2] + fRec21[3];
			fRec19[0] = fRec19[1] + fSlow86 * (fTemp7 * fSlow17 - (fRec18[1] + fRec19[1] * fSlow13));
			fRec40[0] = fRec40[1] + fRec41[1];
			fRec41[0] = fRec41[1] + fSlow99 * (fTemp7 * fSlow98 - (fRec40[1] + fRec41[1] * fSlow94));
			fRec42[0] = fRec42[1] + fRec43[1];
			fRec43[0] = fRec43[1] + fSlow112 * (fTemp7 * fSlow111 - (fRec42[1] + fRec43[1] * fSlow107));
			fRec44[0] = fRec44[1] + fRec45[1];
			fRec45[0] = fRec45[1] + fSlow125 * (fTemp7 * fSlow124 - (fRec44[1] + fRec45[1] * fSlow120));
			fRec46[0] = fRec46[1] + fRec47[1];
			fRec47[0] = fRec47[1] + fSlow138 * (fTemp7 * fSlow137 - (fRec46[1] + fRec47[1] * fSlow133));
			fRec48[0] = fRec48[1] + fRec49[1];
			fRec49[0] = fRec49[1] + fSlow151 * (fTemp7 * fSlow150 - (fRec48[1] + fRec49[1] * fSlow146));
			fRec50[0] = fRec50[1] + fRec51[1];
			fRec51[0] = fRec51[1] + fSlow164 * (fTemp7 * fSlow163 - (fRec50[1] + fRec51[1] * fSlow159));
			fRec52[0] = fRec52[1] + fRec53[1];
			fRec53[0] = fRec53[1] + fSlow177 * (fTemp7 * fSlow176 - (fRec52[1] + fRec53[1] * fSlow172));
			fRec54[0] = fRec54[1] + fRec55[1];
			fRec55[0] = fRec55[1] + fSlow190 * (fTemp7 * fSlow189 - (fRec54[1] + fRec55[1] * fSlow185));
			fRec56[0] = fRec56[1] + fRec57[1];
			fRec57[0] = fRec57[1] + fSlow203 * (fTemp7 * fSlow202 - (fRec56[1] + fRec57[1] * fSlow198));
			fRec58[0] = fRec58[1] + fRec59[1];
			fRec59[0] = fRec59[1] + fSlow216 * (fTemp7 * fSlow215 - (fRec58[1] + fRec59[1] * fSlow211));
			fRec60[0] = fRec60[1] + fRec61[1];
			fRec61[0] = fRec61[1] + fSlow229 * (fTemp7 * fSlow228 - (fRec60[1] + fRec61[1] * fSlow224));
			fRec62[0] = fRec62[1] + fRec63[1];
			fRec63[0] = fRec63[1] + fSlow242 * (fTemp7 * fSlow241 - (fRec62[1] + fRec63[1] * fSlow237));
			fRec64[0] = fRec64[1] + fRec65[1];
			fRec65[0] = fRec65[1] + fSlow255 * (fTemp7 * fSlow254 - (fRec64[1] + fRec65[1] * fSlow250));
			fRec66[0] = fRec66[1] + fRec67[1];
			fRec67[0] = fRec67[1] + fSlow268 * (fTemp7 * fSlow267 - (fRec66[1] + fRec67[1] * fSlow263));
			fRec68[0] = fRec68[1] + fRec69[1];
			fRec69[0] = fRec69[1] + fSlow281 * (fTemp7 * fSlow280 - (fRec68[1] + fRec69[1] * fSlow276));
			fRec70[0] = fRec70[1] + fRec71[1];
			fRec71[0] = fRec71[1] + fSlow294 * (fTemp7 * fSlow293 - (fRec70[1] + fRec71[1] * fSlow289));
			fRec72[0] = fRec72[1] + fRec73[1];
			fRec73[0] = fRec73[1] + fSlow307 * (fTemp7 * fSlow306 - (fRec72[1] + fRec73[1] * fSlow302));
			fRec74[0] = fRec74[1] + fRec75[1];
			fRec75[0] = fRec75[1] + fSlow320 * (fTemp7 * fSlow319 - (fRec74[1] + fRec75[1] * fSlow315));
			fRec76[0] = fRec76[1] + fRec77[1];
			fRec77[0] = fRec77[1] + fSlow333 * (fTemp7 * fSlow332 - (fRec76[1] + fRec77[1] * fSlow328));
			fRec78[0] = fRec78[1] + fRec79[1];
			fRec79[0] = fRec79[1] + fSlow346 * (fTemp7 * fSlow345 - (fRec78[1] + fRec79[1] * fSlow341));
			fRec80[0] = fRec80[1] + fRec81[1];
			fRec81[0] = fRec81[1] + fSlow359 * (fTemp7 * fSlow358 - (fRec80[1] + fRec81[1] * fSlow354));
			fRec82[0] = fRec82[1] + fRec83[1];
			fRec83[0] = fRec83[1] + fSlow372 * (fTemp7 * fSlow371 - (fRec82[1] + fRec83[1] * fSlow367));
			fRec84[0] = fRec84[1] + fRec85[1];
			fRec85[0] = fRec85[1] + fSlow385 * (fTemp7 * fSlow384 - (fRec84[1] + fRec85[1] * fSlow380));
			fRec86[0] = fRec86[1] + fRec87[1];
			fRec87[0] = fRec87[1] + fSlow398 * (fTemp7 * fSlow397 - (fRec86[1] + fRec87[1] * fSlow393));
			fRec88[0] = fRec88[1] + fRec89[1];
			fRec89[0] = fRec89[1] + fSlow411 * (fTemp7 * fSlow410 - (fRec88[1] + fRec89[1] * fSlow406));
			fRec90[0] = fRec90[1] + fRec91[1];
			fRec91[0] = fRec91[1] + fSlow424 * (fTemp7 * fSlow423 - (fRec90[1] + fRec91[1] * fSlow419));
			fRec92[0] = fRec92[1] + fRec93[1];
			fRec93[0] = fRec93[1] + fSlow437 * (fTemp7 * fSlow436 - (fRec92[1] + fRec93[1] * fSlow432));
			fRec94[0] = fRec94[1] + fRec95[1];
			fRec95[0] = fRec95[1] + fSlow450 * (fTemp7 * fSlow449 - (fRec94[1] + fRec95[1] * fSlow445));
			fRec96[0] = fRec96[1] + fRec97[1];
			fRec97[0] = fRec97[1] + fSlow463 * (fTemp7 * fSlow462 - (fRec96[1] + fRec97[1] * fSlow458));
			fRec98[0] = fRec98[1] + fRec99[1];
			fRec99[0] = fRec99[1] + fSlow476 * (fTemp7 * fSlow475 - (fRec98[1] + fRec99[1] * fSlow471));
			fRec100[0] = fRec100[1] + fRec101[1];
			fRec101[0] = fRec101[1] + fSlow489 * (fTemp7 * fSlow488 - (fRec100[1] + fRec101[1] * fSlow484));
			fRec102[0] = fRec102[1] + fRec103[1];
			fRec103[0] = fRec103[1] + fSlow502 * (fTemp7 * fSlow501 - (fRec102[1] + fRec103[1] * fSlow497));
			fRec104[0] = fRec104[1] + fRec105[1];
			fRec105[0] = fRec105[1] + fSlow515 * (fTemp7 * fSlow514 - (fRec104[1] + fRec105[1] * fSlow510));
			fRec106[0] = fRec106[1] + fRec107[1];
			fRec107[0] = fRec107[1] + fSlow528 * (fTemp7 * fSlow527 - (fRec106[1] + fRec107[1] * fSlow523));
			fRec108[0] = fRec108[1] + fRec109[1];
			fRec109[0] = fRec109[1] + fSlow541 * (fTemp7 * fSlow540 - (fRec108[1] + fRec109[1] * fSlow536));
			fRec110[0] = fRec110[1] + fRec111[1];
			fRec111[0] = fRec111[1] + fSlow554 * (fTemp7 * fSlow553 - (fRec110[1] + fRec111[1] * fSlow549));
			fRec112[0] = fRec112[1] + fRec113[1];
			fRec113[0] = fRec113[1] + fSlow567 * (fTemp7 * fSlow566 - (fRec112[1] + fRec113[1] * fSlow562));
			fRec114[0] = fRec114[1] + fRec115[1];
			fRec115[0] = fRec115[1] + fSlow580 * (fTemp7 * fSlow579 - (fRec114[1] + fRec115[1] * fSlow575));
			fRec116[0] = fRec116[1] + fRec117[1];
			fRec117[0] = fRec117[1] + fSlow593 * (fSlow592 * fTemp7 - (fRec116[1] + fRec117[1] * fSlow588));
			float fTemp8 = 0.025f * (fRec117[0] + fRec115[0] + fRec113[0] + fRec111[0] + fRec109[0] + fRec107[0] + fRec105[0] + fRec103[0] + fRec101[0] + fRec99[0] + fRec97[0] + fRec95[0] + fRec93[0] + fRec91[0] + fRec89[0] + fRec87[0] + fRec85[0] + fRec83[0] + fRec81[0] + fRec79[0] + fRec77[0] + fRec75[0] + fRec73[0] + fRec71[0] + fRec69[0] + fRec67[0] + fRec65[0] + fRec63[0] + fRec61[0] + fRec59[0] + fRec57[0] + fRec55[0] + fRec53[0] + fRec51[0] + fRec49[0] + fRec47[0] + fRec45[0] + fRec43[0] + fRec41[0] + fRec19[0]);
			float fRec16 = fTemp8;
			float fRec17 = fTemp8;
			iRec10[0] = iRec15;
			int iRec11 = iRec10[1];
			float fRec12 = fRec16;
			float fRec13 = fRec17;
			iRec6[0] = iRec11;
			float fRec7 = fRec20;
			float fRec8 = fRec12;
			float fRec9 = fRec13;
			fRec2[IOTA0 & 2047] = fRec7;
			float fRec3 = fRec23;
			float fRec4 = fRec8;
			float fRec5 = fRec9;
			fRec0[0] = fRec3;
			float fRec1 = fRec5;
			output0[i0] = FAUSTFLOAT(0.75f * fRec1);
			iRec14[1] = iRec14[0];
			fRec18[1] = fRec18[0];
			IOTA0 = IOTA0 + 1;
			fRec28[2] = fRec28[1];
			fRec28[1] = fRec28[0];
			fRec31[1] = fRec31[0];
			fVec0[1] = fVec0[0];
			iRec32[1] = iRec32[0];
			iRec36[1] = iRec36[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec37[j0] = fRec37[j0 - 1];
			}
			fVec1[1] = fVec1[0];
			fVec2[2] = fVec2[1];
			fVec2[1] = fVec2[0];
			fRec39[1] = fRec39[0];
			fRec25[1] = fRec25[0];
			fRec24[1] = fRec24[0];
			for (int j1 = 3; j1 > 0; j1 = j1 - 1) {
				fRec21[j1] = fRec21[j1 - 1];
			}
			fRec19[1] = fRec19[0];
			fRec40[1] = fRec40[0];
			fRec41[1] = fRec41[0];
			fRec42[1] = fRec42[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
			fRec46[1] = fRec46[0];
			fRec47[1] = fRec47[0];
			fRec48[1] = fRec48[0];
			fRec49[1] = fRec49[0];
			fRec50[1] = fRec50[0];
			fRec51[1] = fRec51[0];
			fRec52[1] = fRec52[0];
			fRec53[1] = fRec53[0];
			fRec54[1] = fRec54[0];
			fRec55[1] = fRec55[0];
			fRec56[1] = fRec56[0];
			fRec57[1] = fRec57[0];
			fRec58[1] = fRec58[0];
			fRec59[1] = fRec59[0];
			fRec60[1] = fRec60[0];
			fRec61[1] = fRec61[0];
			fRec62[1] = fRec62[0];
			fRec63[1] = fRec63[0];
			fRec64[1] = fRec64[0];
			fRec65[1] = fRec65[0];
			fRec66[1] = fRec66[0];
			fRec67[1] = fRec67[0];
			fRec68[1] = fRec68[0];
			fRec69[1] = fRec69[0];
			fRec70[1] = fRec70[0];
			fRec71[1] = fRec71[0];
			fRec72[1] = fRec72[0];
			fRec73[1] = fRec73[0];
			fRec74[1] = fRec74[0];
			fRec75[1] = fRec75[0];
			fRec76[1] = fRec76[0];
			fRec77[1] = fRec77[0];
			fRec78[1] = fRec78[0];
			fRec79[1] = fRec79[0];
			fRec80[1] = fRec80[0];
			fRec81[1] = fRec81[0];
			fRec82[1] = fRec82[0];
			fRec83[1] = fRec83[0];
			fRec84[1] = fRec84[0];
			fRec85[1] = fRec85[0];
			fRec86[1] = fRec86[0];
			fRec87[1] = fRec87[0];
			fRec88[1] = fRec88[0];
			fRec89[1] = fRec89[0];
			fRec90[1] = fRec90[0];
			fRec91[1] = fRec91[0];
			fRec92[1] = fRec92[0];
			fRec93[1] = fRec93[0];
			fRec94[1] = fRec94[0];
			fRec95[1] = fRec95[0];
			fRec96[1] = fRec96[0];
			fRec97[1] = fRec97[0];
			fRec98[1] = fRec98[0];
			fRec99[1] = fRec99[0];
			fRec100[1] = fRec100[0];
			fRec101[1] = fRec101[0];
			fRec102[1] = fRec102[0];
			fRec103[1] = fRec103[0];
			fRec104[1] = fRec104[0];
			fRec105[1] = fRec105[0];
			fRec106[1] = fRec106[0];
			fRec107[1] = fRec107[0];
			fRec108[1] = fRec108[0];
			fRec109[1] = fRec109[0];
			fRec110[1] = fRec110[0];
			fRec111[1] = fRec111[0];
			fRec112[1] = fRec112[0];
			fRec113[1] = fRec113[0];
			fRec114[1] = fRec114[0];
			fRec115[1] = fRec115[0];
			fRec116[1] = fRec116[0];
			fRec117[1] = fRec117[0];
			iRec10[1] = iRec10[0];
			iRec6[1] = iRec6[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFfi_morph()    { return new Ffi_morph(); }
