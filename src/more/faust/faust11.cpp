// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

class Ff_formantSIG0 {
  private:
	int iVec1[2];
	int iRec3[2];
  public:
	int getNumInputsFf_formantSIG0() {
		return 0;
	}
	int getNumOutputsFf_formantSIG0() {
		return 1;
	}
	void instanceInitFf_formantSIG0(int sample_rate) {
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec3[l2] = 0;
		}
	}
	void fillFf_formantSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec3[0] = (iVec1[1] + iRec3[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec3[0]));
			iVec1[1] = iVec1[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Ff_formantSIG0* newFf_formantSIG0() { return (Ff_formantSIG0*)new Ff_formantSIG0(); }
static void deleteFf_formantSIG0(Ff_formantSIG0* dsp) { delete dsp; }
static float ftbl0Ff_formantSIG0[65536];
class Ff_formant : public dsp {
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
	float fRec0[2];
	float fRec1[2];
	float fRec6[2];
	float fRec7[2];
	float fRec9[2];
	float fRec10[2];
	float fRec12[2];
	float fRec13[2];
	float fRec15[2];
	float fRec16[2];
	float fRec18[2];
	float fRec19[2];
 public:
	Ff_formant() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ff_formantSIG0* sig0 = newFf_formantSIG0();
		sig0->instanceInitFf_formantSIG0(sample_rate);
		sig0->fillFf_formantSIG0(65536, ftbl0Ff_formantSIG0);
		deleteFf_formantSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fHslider3 = FAUSTFLOAT(9.0f);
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
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec6[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec7[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec9[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec10[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec12[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec13[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec15[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec16[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec18[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec19[l16] = 0.0f;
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
	virtual Ff_formant* clone() {
		return new Ff_formant();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Vowel", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.004f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Walk", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00595f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Sharpness", &fHslider3, FAUSTFLOAT(9.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(25.0f), FAUSTFLOAT(0.023f));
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
		float fSlow7 = 1.0f / float(fHslider3);
		float fSlow8 = std::max<float>(std::fabs(fSlow7), 1.0f);
		float fSlow9 = 1.0f / fSlow8;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec5[1];
			iRec4[0] = ((iTemp0) ? 0 : (iSlow4 + iRec4[1] + (iTemp1 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = std::min<float>(3.999f, std::max<float>(0.0f, fSlow6 + fSlow5 * ftbl0Ff_formantSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec4[0] >> 6)), 65535))]));
			int iTemp3 = int(fTemp2);
			int iTemp4 = iTemp3 + 1;
			int iTemp5 = iTemp4 == 0;
			int iTemp6 = iTemp4 == 1;
			int iTemp7 = iTemp4 == 2;
			int iTemp8 = iTemp4 == 3;
			float fTemp9 = std::floor(fTemp2);
			float fTemp10 = fTemp2 - fTemp9;
			int iTemp11 = iTemp3 == 0;
			int iTemp12 = iTemp3 == 1;
			int iTemp13 = iTemp3 == 2;
			int iTemp14 = iTemp3 == 3;
			float fTemp15 = fTemp9 + (1.0f - fTemp2);
			float fTemp16 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (fTemp15 * float(((iTemp11) ? 2440 : ((iTemp12) ? 2480 : ((iTemp13) ? 3010 : ((iTemp14) ? 2410 : 2240))))) + fTemp10 * float(((iTemp5) ? 2440 : ((iTemp6) ? 2480 : ((iTemp7) ? 3010 : ((iTemp8) ? 2410 : 2240)))))), 1.5676547f)));
			float fTemp17 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp16 * (fSlow7 + fTemp16) + 1.0f));
			float fTemp18 = float(input0[i0]);
			float fTemp19 = fRec0[1] + fSlow8 * fTemp16 * (fTemp18 - fSlow9 * (fSlow7 * fRec0[1] + fSlow9 * (fSlow8 * fTemp16 * fRec0[1] + fRec1[1]))) * fTemp17;
			fRec0[0] = 2.0f * fTemp19 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow8 * fTemp16 * fTemp19) - fRec1[1];
			float fRec2 = fSlow9 * fTemp19;
			float fTemp20 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (fTemp15 * float(((iTemp11) ? 1090 : ((iTemp12) ? 1840 : ((iTemp13) ? 2290 : ((iTemp14) ? 840 : 870))))) + fTemp10 * float(((iTemp5) ? 1090 : ((iTemp6) ? 1840 : ((iTemp7) ? 2290 : ((iTemp8) ? 840 : 870)))))), 1.5676547f)));
			float fTemp21 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp20 * (fSlow7 + fTemp20) + 1.0f));
			float fTemp22 = fRec6[1] + fSlow8 * fTemp20 * (fTemp18 - fSlow9 * (fSlow7 * fRec6[1] + fSlow9 * (fSlow8 * fTemp20 * fRec6[1] + fRec7[1]))) * fTemp21;
			fRec6[0] = 2.0f * fTemp22 - fRec6[1];
			fRec7[0] = 2.0f * (fRec7[1] + fSlow8 * fTemp20 * fTemp22) - fRec7[1];
			float fRec8 = fSlow9 * fTemp22;
			float fTemp23 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (float(((iTemp11) ? 730 : ((iTemp12) ? 530 : ((iTemp13) ? 270 : ((iTemp14) ? 570 : 300))))) * fTemp15 + fTemp10 * float(((iTemp5) ? 730 : ((iTemp6) ? 530 : ((iTemp7) ? 270 : ((iTemp8) ? 570 : 300)))))), 1.5676547f)));
			float fTemp24 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp23 * (fSlow7 + fTemp23) + 1.0f));
			float fTemp25 = fRec9[1] + fSlow8 * fTemp23 * (fTemp18 - fSlow9 * (fSlow7 * fRec9[1] + fSlow9 * (fSlow8 * fTemp23 * fRec9[1] + fRec10[1]))) * fTemp24;
			fRec9[0] = 2.0f * fTemp25 - fRec9[1];
			fRec10[0] = 2.0f * (fRec10[1] + fSlow8 * fTemp23 * fTemp25) - fRec10[1];
			float fRec11 = fSlow9 * fTemp25;
			output0[i0] = FAUSTFLOAT(2.2f * (fRec11 + 0.6f * fRec8 + 0.35f * fRec2));
			float fTemp26 = float(input1[i0]);
			float fTemp27 = fRec12[1] + fSlow8 * fTemp16 * fTemp17 * (fTemp26 - fSlow9 * (fSlow7 * fRec12[1] + fSlow9 * (fSlow8 * fTemp16 * fRec12[1] + fRec13[1])));
			fRec12[0] = 2.0f * fTemp27 - fRec12[1];
			fRec13[0] = 2.0f * (fRec13[1] + fSlow8 * fTemp16 * fTemp27) - fRec13[1];
			float fRec14 = fSlow9 * fTemp27;
			float fTemp28 = fRec15[1] + fSlow8 * fTemp20 * fTemp21 * (fTemp26 - fSlow9 * (fSlow7 * fRec15[1] + fSlow9 * (fSlow8 * fTemp20 * fRec15[1] + fRec16[1])));
			fRec15[0] = 2.0f * fTemp28 - fRec15[1];
			fRec16[0] = 2.0f * (fRec16[1] + fSlow8 * fTemp20 * fTemp28) - fRec16[1];
			float fRec17 = fSlow9 * fTemp28;
			float fTemp29 = fRec18[1] + fSlow8 * fTemp23 * fTemp24 * (fTemp26 - fSlow9 * (fSlow7 * fRec18[1] + fSlow9 * (fSlow8 * fTemp23 * fRec18[1] + fRec19[1])));
			fRec18[0] = 2.0f * fTemp29 - fRec18[1];
			fRec19[0] = 2.0f * (fRec19[1] + fSlow8 * fTemp23 * fTemp29) - fRec19[1];
			float fRec20 = fSlow9 * fTemp29;
			output1[i0] = FAUSTFLOAT(2.2f * (fRec20 + 0.6f * fRec17 + 0.35f * fRec14));
			iVec0[1] = iVec0[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
		}
	}
};
dsp* makeFf_formant()    { return new Ff_formant(); }

class Ff_comboSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFf_comboSIG0() {
		return 0;
	}
	int getNumOutputsFf_comboSIG0() {
		return 1;
	}
	void instanceInitFf_comboSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFf_comboSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Ff_comboSIG0* newFf_comboSIG0() { return (Ff_comboSIG0*)new Ff_comboSIG0(); }
static void deleteFf_comboSIG0(Ff_comboSIG0* dsp) { delete dsp; }
static float ftbl0Ff_comboSIG0[65536];
static float Ff_combo_faustpower2_f(float value) {
	return value * value;
}
static float Ff_combo_faustpower3_f(float value) {
	return value * value * value;
}
static float Ff_combo_faustpower4_f(float value) {
	return value * value * value * value;
}
static float Ff_combo_faustpower5_f(float value) {
	return value * value * value * value * value;
}
class Ff_combo : public dsp {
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
	float fConst3;
	FAUSTFLOAT fHslider3;
	float fConst4;
	int iVec2[2];
	float fConst5;
	float fVec3[2];
	float fRec3[2];
	float fRec4[2];
	FAUSTFLOAT fHslider4;
	int iVec4[2];
	float fVec5[2];
	float fRec6[2];
	float fRec7[2];
	int iVec6[2];
	float fVec7[2];
	float fRec9[2];
	float fRec10[2];
	int iVec8[2];
	float fVec9[2];
	float fRec12[2];
	float fRec13[2];
	int iVec10[2];
	float fVec11[2];
	float fRec15[2];
	float fRec16[2];
	int iVec12[2];
	float fVec13[2];
	float fRec18[2];
	float fRec19[2];
	float fRec21[2];
	float fRec22[2];
	float fRec24[2];
	float fRec25[2];
	float fRec27[2];
	float fRec28[2];
	float fRec30[2];
	float fRec31[2];
	float fRec33[2];
	float fRec34[2];
	float fRec36[2];
	float fRec37[2];
 public:
	Ff_combo() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ff_comboSIG0* sig0 = newFf_comboSIG0();
		sig0->instanceInitFf_comboSIG0(sample_rate);
		sig0->fillFf_comboSIG0(65536, ftbl0Ff_comboSIG0);
		deleteFf_comboSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 0.5f * fConst0;
		fConst3 = 3.1415927f / fConst0;
		fConst4 = 1.5707964f / fConst0;
		fConst5 = 6.2831855f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.1f);
		fHslider1 = FAUSTFLOAT(0.3f);
		fHslider2 = FAUSTFLOAT(2e+02f);
		fHslider3 = FAUSTFLOAT(6e+01f);
		fHslider4 = FAUSTFLOAT(1.7f);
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
			iVec2[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iVec4[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec6[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec7[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iVec6[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fVec7[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec9[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec10[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iVec8[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fVec9[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec12[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec13[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iVec10[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fVec11[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec15[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec16[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iVec12[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fVec13[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec18[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec19[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec21[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec22[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec24[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec25[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec27[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec28[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec30[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec31[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec33[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec34[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec36[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec37[l40] = 0.0f;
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
	virtual Ff_combo* clone() {
		return new Ff_combo();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Width", &fHslider3, FAUSTFLOAT(6e+01f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(0.59f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Base", &fHslider2, FAUSTFLOAT(2e+02f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.94f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Spread", &fHslider4, FAUSTFLOAT(1.7f), FAUSTFLOAT(1.1f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0019f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Drift", &fHslider1, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.01f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00399f));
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
		float fSlow8 = fConst4 * fSlow7 + 1.0f;
		float fSlow9 = fConst3 * (fSlow7 / fSlow8);
		float fSlow10 = 2.0f * (Ff_combo_faustpower2_f(1.0f - fSlow9) + 1.0f);
		float fSlow11 = fConst5 * (fSlow7 * (2.0f - fSlow9) / fSlow8);
		float fSlow12 = float(fHslider4);
		float fSlow13 = fSlow12 * fSlow6;
		float fSlow14 = fSlow6 * Ff_combo_faustpower2_f(fSlow12);
		float fSlow15 = fSlow6 * Ff_combo_faustpower3_f(fSlow12);
		float fSlow16 = fSlow6 * Ff_combo_faustpower4_f(fSlow12);
		float fSlow17 = fSlow6 * Ff_combo_faustpower5_f(fSlow12);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = std::pow(2.0f, fSlow5 * ftbl0Ff_comboSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))]);
			float fTemp3 = std::max<float>(0.0f, std::min<float>(std::min<float>(1.8e+04f, fSlow6 * fTemp2), fConst2));
			float fTemp4 = fSlow10 * Ff_combo_faustpower2_f(std::sin(fConst3 * (fConst2 - fTemp3)));
			float fTemp5 = fSlow10 * Ff_combo_faustpower2_f(std::sin(fConst3 * fTemp3));
			int iTemp6 = fTemp5 > fTemp4;
			iVec2[0] = iTemp6;
			float fTemp7 = ((iTemp6) ? fTemp5 : fTemp4);
			float fTemp8 = std::max<float>(fTemp7, 1.4210855e-14f);
			float fTemp9 = std::min<float>(3.4028235e+38f, 1.0f / fTemp8);
			float fTemp10 = float(input0[i0]);
			int iTemp11 = iTemp6 != iVec2[1];
			float fTemp12 = ((iTemp6) ? fTemp4 : fTemp5);
			float fTemp13 = std::max<float>(fTemp12, 1.4210855e-14f);
			float fTemp14 = std::sqrt(fTemp9 * fTemp13);
			float fTemp15 = std::min<float>(3.4028235e+38f, 1.0f / fTemp14);
			float fTemp16 = fTemp7 * Ff_combo_faustpower2_f(fTemp9) * fTemp15;
			float fTemp17 = fTemp12 * std::min<float>(3.4028235e+38f, 1.0f / fTemp13) - fTemp7 * fTemp9;
			float fTemp18 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(-(fSlow11 * fTemp16)), std::fabs(fTemp17)));
			float fTemp19 = std::min<float>(3.4028235e+38f, 1.0f / fTemp18);
			fVec3[0] = fTemp19;
			float fTemp20 = fTemp14 * fTemp18;
			float fTemp21 = ((iTemp11) ? -(fTemp20 * fRec3[1] * fVec3[1]) : fRec4[1]);
			float fTemp22 = fTemp20 * fVec3[1];
			float fTemp23 = ((iTemp11) ? -(fTemp22 * fRec4[1]) : fRec3[1]);
			float fTemp24 = fTemp9 * fTemp15 * (fSlow11 + fTemp13);
			float fTemp25 = fTemp8 * fTemp14;
			float fTemp26 = fTemp25 * (fTemp10 * fTemp18 - (fTemp24 * fTemp23 + fTemp21));
			float fTemp27 = float(1 - 2 * iTemp6);
			fRec3[0] = fTemp27 * (fTemp23 + 0.5f * fTemp26);
			float fTemp28 = fTemp23 + 0.25f * fTemp26;
			float fTemp29 = fTemp14 * fTemp28;
			fRec4[0] = fTemp27 * (fTemp21 + 2.0f * fTemp29);
			float fRec5 = fTemp19 * (fTemp17 * (fTemp21 + fTemp29) - fSlow11 * fTemp16 * fTemp28);
			float fTemp30 = fRec5 + fTemp10 * fTemp7 * fTemp9;
			float fTemp31 = std::max<float>(0.0f, std::min<float>(std::min<float>(1.8e+04f, fSlow13 * fTemp2), fConst2));
			float fTemp32 = fSlow10 * Ff_combo_faustpower2_f(std::sin(fConst3 * (fConst2 - fTemp31)));
			float fTemp33 = fSlow10 * Ff_combo_faustpower2_f(std::sin(fConst3 * fTemp31));
			int iTemp34 = fTemp33 > fTemp32;
			iVec4[0] = iTemp34;
			float fTemp35 = ((iTemp34) ? fTemp33 : fTemp32);
			float fTemp36 = std::max<float>(fTemp35, 1.4210855e-14f);
			float fTemp37 = std::min<float>(3.4028235e+38f, 1.0f / fTemp36);
			float fTemp38 = fTemp35 * fTemp37;
			int iTemp39 = iTemp34 != iVec4[1];
			float fTemp40 = ((iTemp34) ? fTemp32 : fTemp33);
			float fTemp41 = std::max<float>(fTemp40, 1.4210855e-14f);
			float fTemp42 = std::sqrt(fTemp37 * fTemp41);
			float fTemp43 = std::min<float>(3.4028235e+38f, 1.0f / fTemp42);
			float fTemp44 = fTemp35 * Ff_combo_faustpower2_f(fTemp37) * fTemp43;
			float fTemp45 = fTemp40 * std::min<float>(3.4028235e+38f, 1.0f / fTemp41) - fTemp38;
			float fTemp46 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(-(fSlow11 * fTemp44)), std::fabs(fTemp45)));
			float fTemp47 = std::min<float>(3.4028235e+38f, 1.0f / fTemp46);
			fVec5[0] = fTemp47;
			float fTemp48 = fTemp42 * fTemp46;
			float fTemp49 = ((iTemp39) ? -(fTemp48 * fRec6[1] * fVec5[1]) : fRec7[1]);
			float fTemp50 = fTemp48 * fVec5[1];
			float fTemp51 = ((iTemp39) ? -(fTemp50 * fRec7[1]) : fRec6[1]);
			float fTemp52 = fTemp37 * fTemp43 * (fSlow11 + fTemp41);
			float fTemp53 = fTemp36 * fTemp42;
			float fTemp54 = fTemp53 * (fTemp30 * fTemp46 - (fTemp52 * fTemp51 + fTemp49));
			float fTemp55 = float(1 - 2 * iTemp34);
			fRec6[0] = fTemp55 * (fTemp51 + 0.5f * fTemp54);
			float fTemp56 = fTemp51 + 0.25f * fTemp54;
			float fTemp57 = fTemp42 * fTemp56;
			fRec7[0] = fTemp55 * (fTemp49 + 2.0f * fTemp57);
			float fRec8 = fTemp47 * (fTemp45 * (fTemp49 + fTemp57) - fSlow11 * fTemp44 * fTemp56);
			float fTemp58 = fRec8 + fTemp38 * fTemp30;
			float fTemp59 = std::max<float>(0.0f, std::min<float>(std::min<float>(1.8e+04f, fSlow14 * fTemp2), fConst2));
			float fTemp60 = fSlow10 * Ff_combo_faustpower2_f(std::sin(fConst3 * (fConst2 - fTemp59)));
			float fTemp61 = fSlow10 * Ff_combo_faustpower2_f(std::sin(fConst3 * fTemp59));
			int iTemp62 = fTemp61 > fTemp60;
			iVec6[0] = iTemp62;
			float fTemp63 = ((iTemp62) ? fTemp61 : fTemp60);
			float fTemp64 = std::max<float>(fTemp63, 1.4210855e-14f);
			float fTemp65 = std::min<float>(3.4028235e+38f, 1.0f / fTemp64);
			float fTemp66 = fTemp63 * fTemp65;
			int iTemp67 = iTemp62 != iVec6[1];
			float fTemp68 = ((iTemp62) ? fTemp60 : fTemp61);
			float fTemp69 = std::max<float>(fTemp68, 1.4210855e-14f);
			float fTemp70 = std::sqrt(fTemp65 * fTemp69);
			float fTemp71 = std::min<float>(3.4028235e+38f, 1.0f / fTemp70);
			float fTemp72 = fTemp63 * Ff_combo_faustpower2_f(fTemp65) * fTemp71;
			float fTemp73 = fTemp68 * std::min<float>(3.4028235e+38f, 1.0f / fTemp69) - fTemp66;
			float fTemp74 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(-(fSlow11 * fTemp72)), std::fabs(fTemp73)));
			float fTemp75 = std::min<float>(3.4028235e+38f, 1.0f / fTemp74);
			fVec7[0] = fTemp75;
			float fTemp76 = fTemp70 * fTemp74;
			float fTemp77 = ((iTemp67) ? -(fTemp76 * fRec9[1] * fVec7[1]) : fRec10[1]);
			float fTemp78 = fTemp76 * fVec7[1];
			float fTemp79 = ((iTemp67) ? -(fTemp78 * fRec10[1]) : fRec9[1]);
			float fTemp80 = fTemp65 * fTemp71 * (fSlow11 + fTemp69);
			float fTemp81 = fTemp64 * fTemp70;
			float fTemp82 = fTemp81 * (fTemp58 * fTemp74 - (fTemp80 * fTemp79 + fTemp77));
			float fTemp83 = float(1 - 2 * iTemp62);
			fRec9[0] = fTemp83 * (fTemp79 + 0.5f * fTemp82);
			float fTemp84 = fTemp79 + 0.25f * fTemp82;
			float fTemp85 = fTemp70 * fTemp84;
			fRec10[0] = fTemp83 * (fTemp77 + 2.0f * fTemp85);
			float fRec11 = fTemp75 * (fTemp73 * (fTemp77 + fTemp85) - fSlow11 * fTemp72 * fTemp84);
			float fTemp86 = fRec11 + fTemp66 * fTemp58;
			float fTemp87 = std::max<float>(0.0f, std::min<float>(std::min<float>(1.8e+04f, fSlow15 * fTemp2), fConst2));
			float fTemp88 = fSlow10 * Ff_combo_faustpower2_f(std::sin(fConst3 * (fConst2 - fTemp87)));
			float fTemp89 = fSlow10 * Ff_combo_faustpower2_f(std::sin(fConst3 * fTemp87));
			int iTemp90 = fTemp89 > fTemp88;
			iVec8[0] = iTemp90;
			float fTemp91 = ((iTemp90) ? fTemp89 : fTemp88);
			float fTemp92 = std::max<float>(fTemp91, 1.4210855e-14f);
			float fTemp93 = std::min<float>(3.4028235e+38f, 1.0f / fTemp92);
			float fTemp94 = fTemp91 * fTemp93;
			int iTemp95 = iTemp90 != iVec8[1];
			float fTemp96 = ((iTemp90) ? fTemp88 : fTemp89);
			float fTemp97 = std::max<float>(fTemp96, 1.4210855e-14f);
			float fTemp98 = std::sqrt(fTemp93 * fTemp97);
			float fTemp99 = std::min<float>(3.4028235e+38f, 1.0f / fTemp98);
			float fTemp100 = fTemp91 * Ff_combo_faustpower2_f(fTemp93) * fTemp99;
			float fTemp101 = fTemp96 * std::min<float>(3.4028235e+38f, 1.0f / fTemp97) - fTemp94;
			float fTemp102 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(-(fSlow11 * fTemp100)), std::fabs(fTemp101)));
			float fTemp103 = std::min<float>(3.4028235e+38f, 1.0f / fTemp102);
			fVec9[0] = fTemp103;
			float fTemp104 = fTemp98 * fTemp102;
			float fTemp105 = ((iTemp95) ? -(fTemp104 * fRec12[1] * fVec9[1]) : fRec13[1]);
			float fTemp106 = fTemp104 * fVec9[1];
			float fTemp107 = ((iTemp95) ? -(fTemp106 * fRec13[1]) : fRec12[1]);
			float fTemp108 = fTemp93 * fTemp99 * (fSlow11 + fTemp97);
			float fTemp109 = fTemp92 * fTemp98;
			float fTemp110 = fTemp109 * (fTemp86 * fTemp102 - (fTemp108 * fTemp107 + fTemp105));
			float fTemp111 = float(1 - 2 * iTemp90);
			fRec12[0] = fTemp111 * (fTemp107 + 0.5f * fTemp110);
			float fTemp112 = fTemp107 + 0.25f * fTemp110;
			float fTemp113 = fTemp98 * fTemp112;
			fRec13[0] = fTemp111 * (fTemp105 + 2.0f * fTemp113);
			float fRec14 = fTemp103 * (fTemp101 * (fTemp105 + fTemp113) - fSlow11 * fTemp100 * fTemp112);
			float fTemp114 = fRec14 + fTemp94 * fTemp86;
			float fTemp115 = std::max<float>(0.0f, std::min<float>(std::min<float>(1.8e+04f, fSlow16 * fTemp2), fConst2));
			float fTemp116 = fSlow10 * Ff_combo_faustpower2_f(std::sin(fConst3 * (fConst2 - fTemp115)));
			float fTemp117 = fSlow10 * Ff_combo_faustpower2_f(std::sin(fConst3 * fTemp115));
			int iTemp118 = fTemp117 > fTemp116;
			iVec10[0] = iTemp118;
			float fTemp119 = ((iTemp118) ? fTemp117 : fTemp116);
			float fTemp120 = std::max<float>(fTemp119, 1.4210855e-14f);
			float fTemp121 = std::min<float>(3.4028235e+38f, 1.0f / fTemp120);
			float fTemp122 = fTemp119 * fTemp121;
			int iTemp123 = iTemp118 != iVec10[1];
			float fTemp124 = ((iTemp118) ? fTemp116 : fTemp117);
			float fTemp125 = std::max<float>(fTemp124, 1.4210855e-14f);
			float fTemp126 = std::sqrt(fTemp121 * fTemp125);
			float fTemp127 = std::min<float>(3.4028235e+38f, 1.0f / fTemp126);
			float fTemp128 = fTemp119 * Ff_combo_faustpower2_f(fTemp121) * fTemp127;
			float fTemp129 = fTemp124 * std::min<float>(3.4028235e+38f, 1.0f / fTemp125) - fTemp122;
			float fTemp130 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(-(fSlow11 * fTemp128)), std::fabs(fTemp129)));
			float fTemp131 = std::min<float>(3.4028235e+38f, 1.0f / fTemp130);
			fVec11[0] = fTemp131;
			float fTemp132 = fTemp126 * fTemp130;
			float fTemp133 = ((iTemp123) ? -(fTemp132 * fRec15[1] * fVec11[1]) : fRec16[1]);
			float fTemp134 = fTemp132 * fVec11[1];
			float fTemp135 = ((iTemp123) ? -(fTemp134 * fRec16[1]) : fRec15[1]);
			float fTemp136 = fTemp121 * fTemp127 * (fSlow11 + fTemp125);
			float fTemp137 = fTemp120 * fTemp126;
			float fTemp138 = fTemp137 * (fTemp114 * fTemp130 - (fTemp136 * fTemp135 + fTemp133));
			float fTemp139 = float(1 - 2 * iTemp118);
			fRec15[0] = fTemp139 * (fTemp135 + 0.5f * fTemp138);
			float fTemp140 = fTemp135 + 0.25f * fTemp138;
			float fTemp141 = fTemp126 * fTemp140;
			fRec16[0] = fTemp139 * (fTemp133 + 2.0f * fTemp141);
			float fRec17 = fTemp131 * (fTemp129 * (fTemp133 + fTemp141) - fSlow11 * fTemp128 * fTemp140);
			float fTemp142 = fRec17 + fTemp122 * fTemp114;
			float fTemp143 = std::max<float>(0.0f, std::min<float>(std::min<float>(1.8e+04f, fSlow17 * fTemp2), fConst2));
			float fTemp144 = fSlow10 * Ff_combo_faustpower2_f(std::sin(fConst3 * (fConst2 - fTemp143)));
			float fTemp145 = fSlow10 * Ff_combo_faustpower2_f(std::sin(fConst3 * fTemp143));
			int iTemp146 = fTemp145 > fTemp144;
			iVec12[0] = iTemp146;
			float fTemp147 = ((iTemp146) ? fTemp145 : fTemp144);
			float fTemp148 = std::max<float>(fTemp147, 1.4210855e-14f);
			float fTemp149 = std::min<float>(3.4028235e+38f, 1.0f / fTemp148);
			float fTemp150 = fTemp147 * fTemp149;
			int iTemp151 = iTemp146 != iVec12[1];
			float fTemp152 = ((iTemp146) ? fTemp144 : fTemp145);
			float fTemp153 = std::max<float>(fTemp152, 1.4210855e-14f);
			float fTemp154 = std::sqrt(fTemp149 * fTemp153);
			float fTemp155 = std::min<float>(3.4028235e+38f, 1.0f / fTemp154);
			float fTemp156 = fTemp147 * Ff_combo_faustpower2_f(fTemp149) * fTemp155;
			float fTemp157 = fTemp152 * std::min<float>(3.4028235e+38f, 1.0f / fTemp153) - fTemp150;
			float fTemp158 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(-(fSlow11 * fTemp156)), std::fabs(fTemp157)));
			float fTemp159 = std::min<float>(3.4028235e+38f, 1.0f / fTemp158);
			fVec13[0] = fTemp159;
			float fTemp160 = fTemp154 * fTemp158;
			float fTemp161 = ((iTemp151) ? -(fTemp160 * fRec18[1] * fVec13[1]) : fRec19[1]);
			float fTemp162 = fTemp160 * fVec13[1];
			float fTemp163 = ((iTemp151) ? -(fTemp162 * fRec19[1]) : fRec18[1]);
			float fTemp164 = fTemp149 * fTemp155 * (fSlow11 + fTemp153);
			float fTemp165 = fTemp148 * fTemp154;
			float fTemp166 = fTemp165 * (fTemp142 * fTemp158 - (fTemp164 * fTemp163 + fTemp161));
			float fTemp167 = float(1 - 2 * iTemp146);
			fRec18[0] = fTemp167 * (fTemp163 + 0.5f * fTemp166);
			float fTemp168 = fTemp163 + 0.25f * fTemp166;
			float fTemp169 = fTemp154 * fTemp168;
			fRec19[0] = fTemp167 * (fTemp161 + 2.0f * fTemp169);
			float fRec20 = fTemp159 * (fTemp157 * (fTemp161 + fTemp169) - fSlow11 * fTemp156 * fTemp168);
			output0[i0] = FAUSTFLOAT(fRec20 + fTemp150 * fTemp142);
			float fTemp170 = float(input1[i0]);
			float fTemp171 = ((iTemp11) ? -(fTemp22 * fRec21[1]) : fRec22[1]);
			float fTemp172 = ((iTemp11) ? -(fTemp22 * fRec22[1]) : fRec21[1]);
			float fTemp173 = fTemp25 * (fTemp170 * fTemp18 - (fTemp24 * fTemp172 + fTemp171));
			fRec21[0] = fTemp27 * (fTemp172 + 0.5f * fTemp173);
			float fTemp174 = fTemp172 + 0.25f * fTemp173;
			float fTemp175 = fTemp14 * fTemp174;
			fRec22[0] = fTemp27 * (fTemp171 + 2.0f * fTemp175);
			float fRec23 = fTemp19 * (fTemp17 * (fTemp171 + fTemp175) - fSlow11 * fTemp16 * fTemp174);
			float fTemp176 = fRec23 + fTemp170 * fTemp7 * fTemp9;
			float fTemp177 = ((iTemp39) ? -(fTemp50 * fRec24[1]) : fRec25[1]);
			float fTemp178 = ((iTemp39) ? -(fTemp50 * fRec25[1]) : fRec24[1]);
			float fTemp179 = fTemp53 * (fTemp46 * fTemp176 - (fTemp52 * fTemp178 + fTemp177));
			fRec24[0] = fTemp55 * (fTemp178 + 0.5f * fTemp179);
			float fTemp180 = fTemp178 + 0.25f * fTemp179;
			float fTemp181 = fTemp42 * fTemp180;
			fRec25[0] = fTemp55 * (fTemp177 + 2.0f * fTemp181);
			float fRec26 = fTemp47 * (fTemp45 * (fTemp177 + fTemp181) - fSlow11 * fTemp44 * fTemp180);
			float fTemp182 = fRec26 + fTemp38 * fTemp176;
			float fTemp183 = ((iTemp67) ? -(fTemp78 * fRec27[1]) : fRec28[1]);
			float fTemp184 = ((iTemp67) ? -(fTemp78 * fRec28[1]) : fRec27[1]);
			float fTemp185 = fTemp81 * (fTemp74 * fTemp182 - (fTemp80 * fTemp184 + fTemp183));
			fRec27[0] = fTemp83 * (fTemp184 + 0.5f * fTemp185);
			float fTemp186 = fTemp184 + 0.25f * fTemp185;
			float fTemp187 = fTemp70 * fTemp186;
			fRec28[0] = fTemp83 * (fTemp183 + 2.0f * fTemp187);
			float fRec29 = fTemp75 * (fTemp73 * (fTemp183 + fTemp187) - fSlow11 * fTemp72 * fTemp186);
			float fTemp188 = fRec29 + fTemp66 * fTemp182;
			float fTemp189 = ((iTemp95) ? -(fTemp106 * fRec30[1]) : fRec31[1]);
			float fTemp190 = ((iTemp95) ? -(fTemp106 * fRec31[1]) : fRec30[1]);
			float fTemp191 = fTemp109 * (fTemp102 * fTemp188 - (fTemp108 * fTemp190 + fTemp189));
			fRec30[0] = fTemp111 * (fTemp190 + 0.5f * fTemp191);
			float fTemp192 = fTemp190 + 0.25f * fTemp191;
			float fTemp193 = fTemp98 * fTemp192;
			fRec31[0] = fTemp111 * (fTemp189 + 2.0f * fTemp193);
			float fRec32 = fTemp103 * (fTemp101 * (fTemp189 + fTemp193) - fSlow11 * fTemp100 * fTemp192);
			float fTemp194 = fRec32 + fTemp94 * fTemp188;
			float fTemp195 = ((iTemp123) ? -(fTemp134 * fRec33[1]) : fRec34[1]);
			float fTemp196 = ((iTemp123) ? -(fTemp134 * fRec34[1]) : fRec33[1]);
			float fTemp197 = fTemp137 * (fTemp130 * fTemp194 - (fTemp136 * fTemp196 + fTemp195));
			fRec33[0] = fTemp139 * (fTemp196 + 0.5f * fTemp197);
			float fTemp198 = fTemp196 + 0.25f * fTemp197;
			float fTemp199 = fTemp126 * fTemp198;
			fRec34[0] = fTemp139 * (fTemp195 + 2.0f * fTemp199);
			float fRec35 = fTemp131 * (fTemp129 * (fTemp195 + fTemp199) - fSlow11 * fTemp128 * fTemp198);
			float fTemp200 = fRec35 + fTemp122 * fTemp194;
			float fTemp201 = ((iTemp151) ? -(fTemp162 * fRec36[1]) : fRec37[1]);
			float fTemp202 = ((iTemp151) ? -(fTemp162 * fRec37[1]) : fRec36[1]);
			float fTemp203 = fTemp165 * (fTemp158 * fTemp200 - (fTemp164 * fTemp202 + fTemp201));
			fRec36[0] = fTemp167 * (fTemp202 + 0.5f * fTemp203);
			float fTemp204 = fTemp202 + 0.25f * fTemp203;
			float fTemp205 = fTemp154 * fTemp204;
			fRec37[0] = fTemp167 * (fTemp201 + 2.0f * fTemp205);
			float fRec38 = fTemp159 * (fTemp157 * (fTemp201 + fTemp205) - fSlow11 * fTemp156 * fTemp204);
			output1[i0] = FAUSTFLOAT(fRec38 + fTemp150 * fTemp200);
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			iVec2[1] = iVec2[0];
			fVec3[1] = fVec3[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			iVec4[1] = iVec4[0];
			fVec5[1] = fVec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			iVec6[1] = iVec6[0];
			fVec7[1] = fVec7[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			iVec8[1] = iVec8[0];
			fVec9[1] = fVec9[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			iVec10[1] = iVec10[0];
			fVec11[1] = fVec11[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			iVec12[1] = iVec12[0];
			fVec13[1] = fVec13[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
		}
	}
};
dsp* makeFf_combo()    { return new Ff_combo(); }

class Ff_stepper : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec6[2];
	int iRec7[2];
	float fVec1[2];
	int iRec8[2];
	float fRec5[2];
	float fRec4[2];
	FAUSTFLOAT fHslider1;
	float fConst2;
	FAUSTFLOAT fHslider2;
	float fRec0[2];
	float fRec1[2];
	float fRec2[2];
	float fRec9[2];
	float fRec10[2];
	float fRec11[2];
 public:
	Ff_stepper() {}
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
		fConst2 = 6.2831855f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(8.0f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(5.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec6[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec7[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec8[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec5[l5] = 0.0f;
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
			fRec2[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec9[l10] = 0.0f;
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
	virtual Ff_stepper* clone() {
		return new Ff_stepper();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Range", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider0, FAUSTFLOAT(8.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.0295f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider2, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(9.5f), FAUSTFLOAT(0.0088f));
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
		float fSlow5 = 0.7f * float(fHslider1);
		float fSlow6 = 0.21521823f * (float(fHslider2) + -0.70710677f);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow4 + iRec6[1] + (iTemp1 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec6[0] >> 6);
			fVec1[0] = fTemp2;
			iRec8[0] = 1103515245 * iRec8[1] + 12345;
			fRec5[0] = ((float((5.9604645e-08f * (fTemp2 - fVec1[1])) < 0.0f) > 0.5f) ? 2.3283064e-10f * float(iRec8[0]) + 0.5f : fRec5[1]);
			fRec4[0] = 0.995f * (fRec4[1] + std::min<float>(3.4028235e+38f, fRec5[1] - fRec5[0]));
			float fTemp3 = std::tan(fConst2 * std::pow(1e+01f, 3.0f * (fSlow5 * (fRec5[0] + fRec4[0]) + 0.15f) + 1.0f));
			float fTemp4 = fTemp3 + 1.0f;
			float fTemp5 = 1.0f - fTemp3 / fTemp4;
			float fTemp6 = 1.0f - fSlow6 * (fTemp3 * fTemp5 / fTemp4);
			float fTemp7 = (float(input0[i0]) - fRec2[1]) * fTemp3;
			float fTemp8 = fTemp3 * ((fRec2[1] + (fTemp7 + fSlow6 * fRec0[1] * fTemp5 - fRec1[1]) / fTemp4) / fTemp6 - fRec0[1]) / fTemp4;
			fRec0[0] = fRec0[1] + 2.0f * fTemp8;
			float fTemp9 = fRec0[1] + fTemp8;
			fRec1[0] = fRec1[1] + 2.0f * (fTemp3 * (fSlow6 * fTemp9 - fRec1[1]) / fTemp4);
			fRec2[0] = fRec2[1] + 2.0f * (fTemp7 / fTemp4);
			float fRec3 = fTemp9;
			output0[i0] = FAUSTFLOAT(fRec3);
			float fTemp10 = fTemp3 * (float(input1[i0]) - fRec11[1]);
			float fTemp11 = fTemp3 * ((fRec11[1] + (fTemp10 + fSlow6 * fTemp5 * fRec9[1] - fRec10[1]) / fTemp4) / fTemp6 - fRec9[1]) / fTemp4;
			fRec9[0] = fRec9[1] + 2.0f * fTemp11;
			float fTemp12 = fRec9[1] + fTemp11;
			fRec10[0] = fRec10[1] + 2.0f * (fTemp3 * (fSlow6 * fTemp12 - fRec10[1]) / fTemp4);
			fRec11[0] = fRec11[1] + 2.0f * (fTemp10 / fTemp4);
			float fRec12 = fTemp12;
			output1[i0] = FAUSTFLOAT(fRec12);
			iVec0[1] = iVec0[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fVec1[1] = fVec1[0];
			iRec8[1] = iRec8[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
		}
	}
};
dsp* makeFf_stepper()    { return new Ff_stepper(); }

static float Ff_env_faustpower4_f(float value) {
	return value * value * value * value;
}
class Ff_env : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fRec5[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst2;
	FAUSTFLOAT fHslider4;
	float fRec0[2];
	float fRec1[2];
	float fRec2[2];
	float fRec3[2];
	float fRec11[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
 public:
	Ff_env() {}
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
		fConst2 = 6.2831855f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.2f);
		fHslider1 = FAUSTFLOAT(0.005f);
		fHslider2 = FAUSTFLOAT(1.8f);
		fHslider3 = FAUSTFLOAT(0.25f);
		fHslider4 = FAUSTFLOAT(5.0f);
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
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec11[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec6[l6] = 0.0f;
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
	virtual Ff_env* clone() {
		return new Ff_env();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.005f), FAUSTFLOAT(0.001f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.000199f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00148f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider3, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.03f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.00087f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Amount", &fHslider2, FAUSTFLOAT(1.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.005f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider4, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0193f));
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
		int iSlow4 = std::fabs(fSlow3) < 1.1920929e-07f;
		float fSlow5 = ((iSlow4) ? 0.0f : std::exp(-(fConst1 / ((iSlow4) ? 1.0f : fSlow3))));
		float fSlow6 = float(fHslider2);
		float fSlow7 = float(fHslider3);
		float fSlow8 = 0.1646572f * (float(fHslider4) + -0.70710677f);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec5[1]) ? fSlow5 : fSlow2);
			fRec5[0] = fTemp1 * (1.0f - fTemp2) + fRec5[1] * fTemp2;
			float fTemp3 = std::tan(fConst2 * std::pow(1e+01f, 3.0f * std::min<float>(0.93f, fSlow7 + fSlow6 * fRec5[0]) + 1.0f));
			float fTemp4 = fTemp3 + 1.0f;
			float fTemp5 = fTemp3 * ((fTemp0 - fSlow8 * (1.0f - fTemp3 / fTemp4) * (fRec3[1] + fTemp3 * (fRec2[1] + fTemp3 * (fRec1[1] + fTemp3 * fRec0[1] / fTemp4) / fTemp4) / fTemp4)) / (fSlow8 * (Ff_env_faustpower4_f(fTemp3) / Ff_env_faustpower4_f(fTemp4)) + 1.0f) - fRec0[1]) / fTemp4;
			fRec0[0] = fRec0[1] + 2.0f * fTemp5;
			float fTemp6 = fTemp3 * (fRec0[1] + fTemp5 - fRec1[1]) / fTemp4;
			fRec1[0] = fRec1[1] + 2.0f * fTemp6;
			float fTemp7 = fTemp3 * (fRec1[1] + fTemp6 - fRec2[1]) / fTemp4;
			fRec2[0] = fRec2[1] + 2.0f * fTemp7;
			float fTemp8 = fTemp3 * (fRec2[1] + fTemp7 - fRec3[1]) / fTemp4;
			fRec3[0] = fRec3[1] + 2.0f * fTemp8;
			float fRec4 = fRec3[1] + fTemp8;
			output0[i0] = FAUSTFLOAT(fRec4);
			float fTemp9 = float(input1[i0]);
			float fTemp10 = std::fabs(fTemp9);
			float fTemp11 = ((fTemp10 > fRec11[1]) ? fSlow5 : fSlow2);
			fRec11[0] = fTemp10 * (1.0f - fTemp11) + fRec11[1] * fTemp11;
			float fTemp12 = std::tan(fConst2 * std::pow(1e+01f, 3.0f * std::min<float>(0.93f, fSlow7 + fSlow6 * fRec11[0]) + 1.0f));
			float fTemp13 = fTemp12 + 1.0f;
			float fTemp14 = fTemp12 * ((fTemp9 - fSlow8 * (1.0f - fTemp12 / fTemp13) * (fRec9[1] + fTemp12 * (fRec8[1] + fTemp12 * (fRec7[1] + fTemp12 * fRec6[1] / fTemp13) / fTemp13) / fTemp13)) / (fSlow8 * (Ff_env_faustpower4_f(fTemp12) / Ff_env_faustpower4_f(fTemp13)) + 1.0f) - fRec6[1]) / fTemp13;
			fRec6[0] = fRec6[1] + 2.0f * fTemp14;
			float fTemp15 = fTemp12 * (fRec6[1] + fTemp14 - fRec7[1]) / fTemp13;
			fRec7[0] = fRec7[1] + 2.0f * fTemp15;
			float fTemp16 = fTemp12 * (fRec7[1] + fTemp15 - fRec8[1]) / fTemp13;
			fRec8[0] = fRec8[1] + 2.0f * fTemp16;
			float fTemp17 = fTemp12 * (fRec8[1] + fTemp16 - fRec9[1]) / fTemp13;
			fRec9[0] = fRec9[1] + 2.0f * fTemp17;
			float fRec10 = fRec9[1] + fTemp17;
			output1[i0] = FAUSTFLOAT(fRec10);
			fRec5[1] = fRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec11[1] = fRec11[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFf_env()    { return new Ff_env(); }

static float Ff_dj_faustpower2_f(float value) {
	return value * value;
}
class Ff_dj : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fRec3[2];
	float fRec4[2];
	float fRec0[2];
	float fRec1[2];
	float fRec9[2];
	float fRec10[2];
	float fRec6[2];
	float fRec7[2];
 public:
	Ff_dj() {}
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
		fConst1 = 62.831852f / fConst0;
		fConst2 = 62831.85f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(-0.4f);
		fHslider1 = FAUSTFLOAT(1.5f);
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
	virtual Ff_dj* clone() {
		return new Ff_dj();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Filter", &fHslider0, FAUSTFLOAT(-0.4f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider1, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.7f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0073f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::pow(3e+02f, std::max<float>(0.0f, fSlow0)), 1.5676547f)));
		float fSlow2 = 1.0f / float(fHslider1);
		float fSlow3 = std::max<float>(std::fabs(fSlow2), 1.0f);
		float fSlow4 = fSlow3 * fSlow1;
		float fSlow5 = 1.0f / fSlow3;
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * std::pow(2e+02f, std::min<float>(0.0f, fSlow0)), 1.5676547f)));
		float fSlow7 = fSlow3 * fSlow6;
		float fSlow8 = fSlow7 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 * (fSlow2 + fSlow6) + 1.0f));
		float fSlow9 = 1.0f / Ff_dj_faustpower2_f(fSlow3);
		float fSlow10 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 * (fSlow2 + fSlow1) + 1.0f));
		float fSlow11 = fSlow4 * fSlow10;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fRec3[1] + fSlow8 * (float(input0[i0]) - fSlow5 * (fSlow2 * fRec3[1] + fSlow5 * (fSlow7 * fRec3[1] + fRec4[1])));
			fRec3[0] = 2.0f * fTemp0 - fRec3[1];
			float fTemp1 = fRec4[1] + fSlow7 * fTemp0;
			fRec4[0] = 2.0f * fTemp1 - fRec4[1];
			float fRec5 = fSlow9 * fTemp1;
			float fTemp2 = fRec5 - fSlow5 * (fSlow2 * fRec0[1] + fSlow5 * (fSlow4 * fRec0[1] + fRec1[1]));
			float fTemp3 = fRec0[1] + fSlow11 * fTemp2;
			fRec0[0] = 2.0f * fTemp3 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow4 * fTemp3) - fRec1[1];
			float fRec2 = fSlow10 * fTemp2;
			output0[i0] = FAUSTFLOAT(fRec2);
			float fTemp4 = fRec9[1] + fSlow8 * (float(input1[i0]) - fSlow5 * (fSlow2 * fRec9[1] + fSlow5 * (fSlow7 * fRec9[1] + fRec10[1])));
			fRec9[0] = 2.0f * fTemp4 - fRec9[1];
			float fTemp5 = fRec10[1] + fSlow7 * fTemp4;
			fRec10[0] = 2.0f * fTemp5 - fRec10[1];
			float fRec11 = fSlow9 * fTemp5;
			float fTemp6 = fRec11 - fSlow5 * (fSlow2 * fRec6[1] + fSlow5 * (fSlow4 * fRec6[1] + fRec7[1]));
			float fTemp7 = fRec6[1] + fSlow11 * fTemp6;
			fRec6[0] = 2.0f * fTemp7 - fRec6[1];
			fRec7[0] = 2.0f * (fRec7[1] + fSlow4 * fTemp7) - fRec7[1];
			float fRec8 = fSlow10 * fTemp6;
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
dsp* makeFf_dj()    { return new Ff_dj(); }

/* link with : "" */
static float Ff_modal_faustpower2_f(float value) {
	return value * value;
}
class Ff_modal : public dsp {
 private:
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider2;
	float fConst2;
	float fVec0[2];
	float fConst3;
	float fRec1[2];
	float fRec2[2];
	float fConst4;
	float fConst5;
	float fRec3[2];
	float fRec4[2];
	float fConst6;
	float fConst7;
	float fRec5[2];
	float fRec6[2];
	float fConst8;
	float fConst9;
	float fRec7[2];
	float fRec8[2];
	float fConst10;
	float fConst11;
	float fRec9[2];
	float fRec10[2];
	float fConst12;
	float fConst13;
	float fRec11[2];
	float fRec12[2];
	float fConst14;
	float fConst15;
	float fRec13[2];
	float fRec14[2];
	float fConst16;
	float fConst17;
	float fRec15[2];
	float fRec16[2];
	float fConst18;
	float fConst19;
	float fRec17[2];
	float fRec18[2];
	float fConst20;
	float fConst21;
	float fRec19[2];
	float fRec20[2];
	float fConst22;
	float fConst23;
	float fRec21[2];
	float fRec22[2];
	float fConst24;
	float fConst25;
	float fRec23[2];
	FAUSTFLOAT fHslider3;
	float fRec24[2];
	float fVec1[2];
	float fRec25[2];
	float fRec26[2];
	float fRec27[2];
	float fRec28[2];
	float fRec29[2];
	float fRec30[2];
	float fRec31[2];
	float fRec32[2];
	float fRec33[2];
	float fRec34[2];
	float fRec35[2];
	float fRec36[2];
	float fRec37[2];
	float fRec38[2];
	float fRec39[2];
	float fRec40[2];
	float fRec41[2];
	float fRec42[2];
	float fRec43[2];
	float fRec44[2];
	float fRec45[2];
	float fRec46[2];
	float fRec47[2];
 public:
	Ff_modal() {}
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
		fConst2 = 14.851674f / fConst0;
		fConst3 = 2.94e+03f / fConst0;
		fConst4 = 13.815511f / fConst0;
		fConst5 = 3.15e+03f / fConst0;
		fConst6 = 12.779347f / fConst0;
		fConst7 = 3392.3076f / fConst0;
		fConst8 = 11.743184f / fConst0;
		fConst9 = 3675.0f / fConst0;
		fConst10 = 10.707021f / fConst0;
		fConst11 = 4009.0908f / fConst0;
		fConst12 = 9.670857f / fConst0;
		fConst13 = 4.41e+03f / fConst0;
		fConst14 = 8.634694f / fConst0;
		fConst15 = 4.9e+03f / fConst0;
		fConst16 = 7.598531f / fConst0;
		fConst17 = 5512.5f / fConst0;
		fConst18 = 6.5623674f / fConst0;
		fConst19 = 6.3e+03f / fConst0;
		fConst20 = 5.526204f / fConst0;
		fConst21 = 7.35e+03f / fConst0;
		fConst22 = 4.490041f / fConst0;
		fConst23 = 8.82e+03f / fConst0;
		fConst24 = 3.4538777f / fConst0;
		fConst25 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.31f);
		fHslider1 = FAUSTFLOAT(3e+02f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(0.6f);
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
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec6[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec7[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec8[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec9[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec11[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec12[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec13[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec14[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec15[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec16[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec17[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec18[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec19[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec20[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec21[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec22[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec23[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec24[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fVec1[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec25[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec26[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec27[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec28[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec29[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec30[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec31[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec32[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec33[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec34[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec35[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec36[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec37[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec38[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec39[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec40[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec41[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec42[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec43[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec44[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec45[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec46[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec47[l49] = 0.0f;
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
	virtual Ff_modal* clone() {
		return new Ff_modal();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Pitch", &fHslider1, FAUSTFLOAT(3e+02f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.94f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Spread", &fHslider0, FAUSTFLOAT(1.31f), FAUSTFLOAT(0.3f), FAUSTFLOAT(2.7f), FAUSTFLOAT(0.0024f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.02f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00498f));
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
		float fSlow3 = tanhf(fConst2 / fSlow2);
		float fSlow4 = Ff_modal_faustpower2_f(fSlow3);
		float fSlow5 = fSlow4 + (1.0f - fSlow4) * Ff_modal_faustpower2_f(std::sin(fConst1 * std::min<float>(1.8e+04f, fSlow1 * (11.0f * fSlow0 + 1.0f))));
		float fSlow6 = std::min<float>(fSlow3 / fSlow5, 3.4028235e+38f) + 1.0f;
		float fSlow7 = Ff_modal_faustpower2_f(fSlow3 + 1.0f);
		float fSlow8 = std::min<float>(fConst3 * (fSlow7 / fSlow5), 3.4028235e+38f);
		float fSlow9 = std::min<float>(4.0f * (fSlow5 / fSlow7), 3.4028235e+38f);
		float fSlow10 = tanhf(fConst4 / fSlow2);
		float fSlow11 = Ff_modal_faustpower2_f(fSlow10);
		float fSlow12 = fSlow11 + (1.0f - fSlow11) * Ff_modal_faustpower2_f(std::sin(fConst1 * std::min<float>(1.8e+04f, fSlow1 * (1e+01f * fSlow0 + 1.0f))));
		float fSlow13 = std::min<float>(fSlow10 / fSlow12, 3.4028235e+38f) + 1.0f;
		float fSlow14 = Ff_modal_faustpower2_f(fSlow10 + 1.0f);
		float fSlow15 = std::min<float>(fConst5 * (fSlow14 / fSlow12), 3.4028235e+38f);
		float fSlow16 = std::min<float>(4.0f * (fSlow12 / fSlow14), 3.4028235e+38f);
		float fSlow17 = tanhf(fConst6 / fSlow2);
		float fSlow18 = Ff_modal_faustpower2_f(fSlow17);
		float fSlow19 = fSlow18 + (1.0f - fSlow18) * Ff_modal_faustpower2_f(std::sin(fConst1 * std::min<float>(1.8e+04f, fSlow1 * (9.0f * fSlow0 + 1.0f))));
		float fSlow20 = std::min<float>(fSlow17 / fSlow19, 3.4028235e+38f) + 1.0f;
		float fSlow21 = Ff_modal_faustpower2_f(fSlow17 + 1.0f);
		float fSlow22 = std::min<float>(fConst7 * (fSlow21 / fSlow19), 3.4028235e+38f);
		float fSlow23 = std::min<float>(4.0f * (fSlow19 / fSlow21), 3.4028235e+38f);
		float fSlow24 = tanhf(fConst8 / fSlow2);
		float fSlow25 = Ff_modal_faustpower2_f(fSlow24);
		float fSlow26 = fSlow25 + (1.0f - fSlow25) * Ff_modal_faustpower2_f(std::sin(fConst1 * std::min<float>(1.8e+04f, fSlow1 * (8.0f * fSlow0 + 1.0f))));
		float fSlow27 = std::min<float>(fSlow24 / fSlow26, 3.4028235e+38f) + 1.0f;
		float fSlow28 = Ff_modal_faustpower2_f(fSlow24 + 1.0f);
		float fSlow29 = std::min<float>(fConst9 * (fSlow28 / fSlow26), 3.4028235e+38f);
		float fSlow30 = std::min<float>(4.0f * (fSlow26 / fSlow28), 3.4028235e+38f);
		float fSlow31 = tanhf(fConst10 / fSlow2);
		float fSlow32 = Ff_modal_faustpower2_f(fSlow31);
		float fSlow33 = fSlow32 + (1.0f - fSlow32) * Ff_modal_faustpower2_f(std::sin(fConst1 * std::min<float>(1.8e+04f, fSlow1 * (7.0f * fSlow0 + 1.0f))));
		float fSlow34 = std::min<float>(fSlow31 / fSlow33, 3.4028235e+38f) + 1.0f;
		float fSlow35 = Ff_modal_faustpower2_f(fSlow31 + 1.0f);
		float fSlow36 = std::min<float>(fConst11 * (fSlow35 / fSlow33), 3.4028235e+38f);
		float fSlow37 = std::min<float>(4.0f * (fSlow33 / fSlow35), 3.4028235e+38f);
		float fSlow38 = tanhf(fConst12 / fSlow2);
		float fSlow39 = Ff_modal_faustpower2_f(fSlow38);
		float fSlow40 = fSlow39 + (1.0f - fSlow39) * Ff_modal_faustpower2_f(std::sin(fConst1 * std::min<float>(1.8e+04f, fSlow1 * (6.0f * fSlow0 + 1.0f))));
		float fSlow41 = std::min<float>(fSlow38 / fSlow40, 3.4028235e+38f) + 1.0f;
		float fSlow42 = Ff_modal_faustpower2_f(fSlow38 + 1.0f);
		float fSlow43 = std::min<float>(fConst13 * (fSlow42 / fSlow40), 3.4028235e+38f);
		float fSlow44 = std::min<float>(4.0f * (fSlow40 / fSlow42), 3.4028235e+38f);
		float fSlow45 = tanhf(fConst14 / fSlow2);
		float fSlow46 = Ff_modal_faustpower2_f(fSlow45);
		float fSlow47 = fSlow46 + (1.0f - fSlow46) * Ff_modal_faustpower2_f(std::sin(fConst1 * std::min<float>(1.8e+04f, fSlow1 * (5.0f * fSlow0 + 1.0f))));
		float fSlow48 = std::min<float>(fSlow45 / fSlow47, 3.4028235e+38f) + 1.0f;
		float fSlow49 = Ff_modal_faustpower2_f(fSlow45 + 1.0f);
		float fSlow50 = std::min<float>(fConst15 * (fSlow49 / fSlow47), 3.4028235e+38f);
		float fSlow51 = std::min<float>(4.0f * (fSlow47 / fSlow49), 3.4028235e+38f);
		float fSlow52 = tanhf(fConst16 / fSlow2);
		float fSlow53 = Ff_modal_faustpower2_f(fSlow52);
		float fSlow54 = fSlow53 + (1.0f - fSlow53) * Ff_modal_faustpower2_f(std::sin(fConst1 * std::min<float>(1.8e+04f, fSlow1 * (4.0f * fSlow0 + 1.0f))));
		float fSlow55 = std::min<float>(fSlow52 / fSlow54, 3.4028235e+38f) + 1.0f;
		float fSlow56 = Ff_modal_faustpower2_f(fSlow52 + 1.0f);
		float fSlow57 = std::min<float>(fConst17 * (fSlow56 / fSlow54), 3.4028235e+38f);
		float fSlow58 = std::min<float>(4.0f * (fSlow54 / fSlow56), 3.4028235e+38f);
		float fSlow59 = tanhf(fConst18 / fSlow2);
		float fSlow60 = Ff_modal_faustpower2_f(fSlow59);
		float fSlow61 = fSlow60 + (1.0f - fSlow60) * Ff_modal_faustpower2_f(std::sin(fConst1 * std::min<float>(1.8e+04f, fSlow1 * (3.0f * fSlow0 + 1.0f))));
		float fSlow62 = std::min<float>(fSlow59 / fSlow61, 3.4028235e+38f) + 1.0f;
		float fSlow63 = Ff_modal_faustpower2_f(fSlow59 + 1.0f);
		float fSlow64 = std::min<float>(fConst19 * (fSlow63 / fSlow61), 3.4028235e+38f);
		float fSlow65 = std::min<float>(4.0f * (fSlow61 / fSlow63), 3.4028235e+38f);
		float fSlow66 = tanhf(fConst20 / fSlow2);
		float fSlow67 = Ff_modal_faustpower2_f(fSlow66);
		float fSlow68 = fSlow67 + (1.0f - fSlow67) * Ff_modal_faustpower2_f(std::sin(fConst1 * std::min<float>(1.8e+04f, fSlow1 * (2.0f * fSlow0 + 1.0f))));
		float fSlow69 = std::min<float>(fSlow66 / fSlow68, 3.4028235e+38f) + 1.0f;
		float fSlow70 = Ff_modal_faustpower2_f(fSlow66 + 1.0f);
		float fSlow71 = std::min<float>(fConst21 * (fSlow70 / fSlow68), 3.4028235e+38f);
		float fSlow72 = std::min<float>(4.0f * (fSlow68 / fSlow70), 3.4028235e+38f);
		float fSlow73 = tanhf(fConst22 / fSlow2);
		float fSlow74 = Ff_modal_faustpower2_f(fSlow73);
		float fSlow75 = fSlow74 + (1.0f - fSlow74) * Ff_modal_faustpower2_f(std::sin(fConst1 * std::min<float>(1.8e+04f, fSlow1 * (fSlow0 + 1.0f))));
		float fSlow76 = std::min<float>(fSlow73 / fSlow75, 3.4028235e+38f) + 1.0f;
		float fSlow77 = Ff_modal_faustpower2_f(fSlow73 + 1.0f);
		float fSlow78 = std::min<float>(fConst23 * (fSlow77 / fSlow75), 3.4028235e+38f);
		float fSlow79 = std::min<float>(4.0f * (fSlow75 / fSlow77), 3.4028235e+38f);
		float fSlow80 = tanhf(fConst24 / fSlow2);
		float fSlow81 = Ff_modal_faustpower2_f(fSlow80);
		float fSlow82 = fSlow81 + (1.0f - fSlow81) * Ff_modal_faustpower2_f(std::sin(fConst1 * std::min<float>(1.8e+04f, fSlow1)));
		float fSlow83 = std::min<float>(fSlow80 / fSlow82, 3.4028235e+38f) + 1.0f;
		float fSlow84 = Ff_modal_faustpower2_f(fSlow80 + 1.0f);
		float fSlow85 = std::min<float>(fConst25 * (fSlow84 / fSlow82), 3.4028235e+38f);
		float fSlow86 = std::min<float>(4.0f * (fSlow82 / fSlow84), 3.4028235e+38f);
		float fSlow87 = float(fHslider3);
		float fSlow88 = 0.05f * fSlow87;
		float fSlow89 = 1.0f - fSlow87;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = fRec0[1] + fRec1[1];
			float fTemp0 = float(input0[i0]);
			fVec0[0] = fTemp0;
			float fTemp1 = fTemp0 + fVec0[1];
			fRec1[0] = fRec1[1] + fSlow9 * (fSlow8 * fTemp1 - (fRec0[1] + fSlow6 * fRec1[1]));
			fRec2[0] = fRec2[1] + fRec3[1];
			fRec3[0] = fRec3[1] + fSlow16 * (fSlow15 * fTemp1 - (fRec2[1] + fSlow13 * fRec3[1]));
			fRec4[0] = fRec4[1] + fRec5[1];
			fRec5[0] = fRec5[1] + fSlow23 * (fSlow22 * fTemp1 - (fRec4[1] + fSlow20 * fRec5[1]));
			fRec6[0] = fRec6[1] + fRec7[1];
			fRec7[0] = fRec7[1] + fSlow30 * (fSlow29 * fTemp1 - (fRec6[1] + fSlow27 * fRec7[1]));
			fRec8[0] = fRec8[1] + fRec9[1];
			fRec9[0] = fRec9[1] + fSlow37 * (fSlow36 * fTemp1 - (fRec8[1] + fSlow34 * fRec9[1]));
			fRec10[0] = fRec10[1] + fRec11[1];
			fRec11[0] = fRec11[1] + fSlow44 * (fSlow43 * fTemp1 - (fRec10[1] + fSlow41 * fRec11[1]));
			fRec12[0] = fRec12[1] + fRec13[1];
			fRec13[0] = fRec13[1] + fSlow51 * (fSlow50 * fTemp1 - (fRec12[1] + fSlow48 * fRec13[1]));
			fRec14[0] = fRec14[1] + fRec15[1];
			fRec15[0] = fRec15[1] + fSlow58 * (fSlow57 * fTemp1 - (fRec14[1] + fSlow55 * fRec15[1]));
			fRec16[0] = fRec16[1] + fRec17[1];
			fRec17[0] = fRec17[1] + fSlow65 * (fSlow64 * fTemp1 - (fRec16[1] + fSlow62 * fRec17[1]));
			fRec18[0] = fRec18[1] + fRec19[1];
			fRec19[0] = fRec19[1] + fSlow72 * (fSlow71 * fTemp1 - (fRec18[1] + fSlow69 * fRec19[1]));
			fRec20[0] = fRec20[1] + fRec21[1];
			fRec21[0] = fRec21[1] + fSlow79 * (fSlow78 * fTemp1 - (fRec20[1] + fSlow76 * fRec21[1]));
			fRec22[0] = fRec22[1] + fRec23[1];
			fRec23[0] = fRec23[1] + fSlow86 * (fSlow85 * fTemp1 - (fRec22[1] + fSlow83 * fRec23[1]));
			output0[i0] = FAUSTFLOAT(fSlow89 * fTemp0 + fSlow88 * (fRec23[0] + fRec21[0] + fRec19[0] + fRec17[0] + fRec15[0] + fRec13[0] + fRec11[0] + fRec9[0] + fRec7[0] + fRec5[0] + fRec3[0] + fRec1[0]));
			fRec24[0] = fRec24[1] + fRec25[1];
			float fTemp2 = float(input1[i0]);
			fVec1[0] = fTemp2;
			float fTemp3 = fTemp2 + fVec1[1];
			fRec25[0] = fRec25[1] + fSlow9 * (fSlow8 * fTemp3 - (fRec24[1] + fSlow6 * fRec25[1]));
			fRec26[0] = fRec26[1] + fRec27[1];
			fRec27[0] = fRec27[1] + fSlow16 * (fSlow15 * fTemp3 - (fRec26[1] + fSlow13 * fRec27[1]));
			fRec28[0] = fRec28[1] + fRec29[1];
			fRec29[0] = fRec29[1] + fSlow23 * (fSlow22 * fTemp3 - (fRec28[1] + fSlow20 * fRec29[1]));
			fRec30[0] = fRec30[1] + fRec31[1];
			fRec31[0] = fRec31[1] + fSlow30 * (fSlow29 * fTemp3 - (fRec30[1] + fSlow27 * fRec31[1]));
			fRec32[0] = fRec32[1] + fRec33[1];
			fRec33[0] = fRec33[1] + fSlow37 * (fSlow36 * fTemp3 - (fRec32[1] + fSlow34 * fRec33[1]));
			fRec34[0] = fRec34[1] + fRec35[1];
			fRec35[0] = fRec35[1] + fSlow44 * (fSlow43 * fTemp3 - (fRec34[1] + fSlow41 * fRec35[1]));
			fRec36[0] = fRec36[1] + fRec37[1];
			fRec37[0] = fRec37[1] + fSlow51 * (fSlow50 * fTemp3 - (fRec36[1] + fSlow48 * fRec37[1]));
			fRec38[0] = fRec38[1] + fRec39[1];
			fRec39[0] = fRec39[1] + fSlow58 * (fSlow57 * fTemp3 - (fRec38[1] + fSlow55 * fRec39[1]));
			fRec40[0] = fRec40[1] + fRec41[1];
			fRec41[0] = fRec41[1] + fSlow65 * (fSlow64 * fTemp3 - (fRec40[1] + fSlow62 * fRec41[1]));
			fRec42[0] = fRec42[1] + fRec43[1];
			fRec43[0] = fRec43[1] + fSlow72 * (fSlow71 * fTemp3 - (fRec42[1] + fSlow69 * fRec43[1]));
			fRec44[0] = fRec44[1] + fRec45[1];
			fRec45[0] = fRec45[1] + fSlow79 * (fSlow78 * fTemp3 - (fRec44[1] + fSlow76 * fRec45[1]));
			fRec46[0] = fRec46[1] + fRec47[1];
			fRec47[0] = fRec47[1] + fSlow86 * (fSlow85 * fTemp3 - (fRec46[1] + fSlow83 * fRec47[1]));
			output1[i0] = FAUSTFLOAT(fSlow89 * fTemp2 + fSlow88 * (fRec47[0] + fRec45[0] + fRec43[0] + fRec41[0] + fRec39[0] + fRec37[0] + fRec35[0] + fRec33[0] + fRec31[0] + fRec29[0] + fRec27[0] + fRec25[0]));
			fRec0[1] = fRec0[0];
			fVec0[1] = fVec0[0];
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
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fVec1[1] = fVec1[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec39[1] = fRec39[0];
			fRec40[1] = fRec40[0];
			fRec41[1] = fRec41[0];
			fRec42[1] = fRec42[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
			fRec46[1] = fRec46[0];
			fRec47[1] = fRec47[0];
		}
	}
};
dsp* makeFf_modal()    { return new Ff_modal(); }

static float Ff_lpg_faustpower2_f(float value) {
	return value * value;
}
class Ff_lpg : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec3[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst3;
	float fRec0[2];
	float fRec1[2];
	float fRec7[2];
	float fRec4[2];
	float fRec5[2];
 public:
	Ff_lpg() {}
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
		fHslider0 = FAUSTFLOAT(0.15f);
		fHslider1 = FAUSTFLOAT(6.0f);
		fHslider2 = FAUSTFLOAT(9e+03f);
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
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec7[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec4[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec5[l5] = 0.0f;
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
	virtual Ff_lpg* clone() {
		return new Ff_lpg();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Fall", &fHslider0, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00148f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Open", &fHslider1, FAUSTFLOAT(6.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.019f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(9e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(15.5f));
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
		float fSlow4 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec3[1]) ? fConst2 : fSlow2);
			fRec3[0] = fTemp1 * (1.0f - fTemp2) + fRec3[1] * fTemp2;
			float fTemp3 = std::min<float>(1.0f, fSlow3 * fRec3[0]);
			float fTemp4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * (fSlow4 * Ff_lpg_faustpower2_f(fTemp3) + 8e+01f), 1.5676547f)));
			float fTemp5 = fTemp4 + 1.4142135f;
			float fTemp6 = fTemp0 * fTemp3;
			float fTemp7 = fTemp4 * (fTemp6 - (fTemp5 * fRec0[1] + fRec1[1])) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp4 * fTemp5 + 1.0f));
			fRec0[0] = fRec0[1] + 2.0f * fTemp7;
			float fTemp8 = fRec0[1] + fTemp7;
			float fTemp9 = fTemp4 * fTemp8;
			fRec1[0] = fRec1[1] + 2.0f * fTemp9;
			float fRec2 = fRec1[1] + fTemp9;
			output0[i0] = FAUSTFLOAT(fRec2);
			float fTemp10 = float(input1[i0]);
			float fTemp11 = std::fabs(fTemp10);
			float fTemp12 = ((fTemp11 > fRec7[1]) ? fConst2 : fSlow2);
			fRec7[0] = fTemp11 * (1.0f - fTemp12) + fRec7[1] * fTemp12;
			float fTemp13 = std::min<float>(1.0f, fSlow3 * fRec7[0]);
			float fTemp14 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * (fSlow4 * Ff_lpg_faustpower2_f(fTemp13) + 8e+01f), 1.5676547f)));
			float fTemp15 = fTemp14 + 1.4142135f;
			float fTemp16 = fTemp10 * fTemp13;
			float fTemp17 = fTemp14 * (fTemp16 - (fTemp15 * fRec4[1] + fRec5[1])) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp14 * fTemp15 + 1.0f));
			fRec4[0] = fRec4[1] + 2.0f * fTemp17;
			float fTemp18 = fRec4[1] + fTemp17;
			float fTemp19 = fTemp14 * fTemp18;
			fRec5[0] = fRec5[1] + 2.0f * fTemp19;
			float fRec6 = fRec5[1] + fTemp19;
			output1[i0] = FAUSTFLOAT(fRec6);
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec7[1] = fRec7[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFf_lpg()    { return new Ff_lpg(); }

class Ff_phasevocalSIG0 {
  private:
	int iVec0[2];
	int iRec5[2];
  public:
	int getNumInputsFf_phasevocalSIG0() {
		return 0;
	}
	int getNumOutputsFf_phasevocalSIG0() {
		return 1;
	}
	void instanceInitFf_phasevocalSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec5[l1] = 0;
		}
	}
	void fillFf_phasevocalSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec5[0] = (iVec0[1] + iRec5[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec0[1] = iVec0[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Ff_phasevocalSIG0* newFf_phasevocalSIG0() { return (Ff_phasevocalSIG0*)new Ff_phasevocalSIG0(); }
static void deleteFf_phasevocalSIG0(Ff_phasevocalSIG0* dsp) { delete dsp; }
static float ftbl0Ff_phasevocalSIG0[65536];
static float Ff_phasevocal_faustpower4_f(float value) {
	return value * value * value * value;
}
class Ff_phasevocal : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst2;
	FAUSTFLOAT fHslider4;
	float fRec0[2];
	float fRec1[2];
	float fRec2[2];
	float fRec3[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	float fRec11[2];
	float fRec13[2];
	float fRec14[2];
	float fRec15[2];
	float fRec16[2];
	float fRec18[2];
	float fRec19[2];
	float fRec20[2];
	float fRec21[2];
 public:
	Ff_phasevocal() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ff_phasevocalSIG0* sig0 = newFf_phasevocalSIG0();
		sig0->instanceInitFf_phasevocalSIG0(sample_rate);
		sig0->fillFf_phasevocalSIG0(65536, ftbl0Ff_phasevocalSIG0);
		deleteFf_phasevocalSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 6.2831855f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(0.12f);
		fHslider2 = FAUSTFLOAT(0.1f);
		fHslider3 = FAUSTFLOAT(0.4f);
		fHslider4 = FAUSTFLOAT(9.0f);
	}
	virtual void instanceClear() {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec1[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec6[l3] = 0;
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
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec8[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec9[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec11[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec13[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec14[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec15[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec16[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec18[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec19[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec20[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec21[l20] = 0.0f;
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
	virtual Ff_phasevocal* clone() {
		return new Ff_phasevocal();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider4, FAUSTFLOAT(9.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(22.0f), FAUSTFLOAT(0.0213f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.85f), FAUSTFLOAT(0.0008f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Apart", &fHslider2, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0004f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Move", &fHslider1, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0004f));
		ui_interface->declare(&fHslider0, "5", "");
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
		float fSlow5 = float(fHslider1);
		float fSlow6 = float(fHslider2);
		float fSlow7 = float(fHslider3);
		float fSlow8 = 0.1646572f * (float(fHslider4) + -0.70710677f);
		float fSlow9 = fSlow6 + fSlow7;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow4 + iRec6[1] + (iTemp1 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = fSlow5 * ftbl0Ff_phasevocalSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))];
			float fTemp3 = std::tan(fConst2 * std::pow(1e+01f, 3.0f * std::max<float>(0.03f, std::min<float>(0.92f, fSlow7 - (fSlow6 + fTemp2))) + 1.0f));
			float fTemp4 = fTemp3 + 1.0f;
			float fTemp5 = fSlow8 * (Ff_phasevocal_faustpower4_f(fTemp3) / Ff_phasevocal_faustpower4_f(fTemp4)) + 1.0f;
			float fTemp6 = 1.0f - fTemp3 / fTemp4;
			float fTemp7 = float(input0[i0]);
			float fTemp8 = fTemp3 * ((fTemp7 - fSlow8 * fTemp6 * (fRec3[1] + fTemp3 * (fRec2[1] + fTemp3 * (fRec1[1] + fTemp3 * fRec0[1] / fTemp4) / fTemp4) / fTemp4)) / fTemp5 - fRec0[1]) / fTemp4;
			fRec0[0] = fRec0[1] + 2.0f * fTemp8;
			float fTemp9 = fTemp3 * (fRec0[1] + fTemp8 - fRec1[1]) / fTemp4;
			fRec1[0] = fRec1[1] + 2.0f * fTemp9;
			float fTemp10 = fTemp3 * (fRec1[1] + fTemp9 - fRec2[1]) / fTemp4;
			fRec2[0] = fRec2[1] + 2.0f * fTemp10;
			float fTemp11 = fTemp3 * (fRec2[1] + fTemp10 - fRec3[1]) / fTemp4;
			fRec3[0] = fRec3[1] + 2.0f * fTemp11;
			float fRec4 = fRec3[1] + fTemp11;
			float fTemp12 = std::tan(fConst2 * std::pow(1e+01f, 3.0f * std::max<float>(0.03f, std::min<float>(0.92f, fSlow9 + fTemp2)) + 1.0f));
			float fTemp13 = fTemp12 + 1.0f;
			float fTemp14 = fSlow8 * (Ff_phasevocal_faustpower4_f(fTemp12) / Ff_phasevocal_faustpower4_f(fTemp13)) + 1.0f;
			float fTemp15 = 1.0f - fTemp12 / fTemp13;
			float fTemp16 = fTemp12 * ((fTemp7 - fSlow8 * fTemp15 * (fRec11[1] + fTemp12 * (fRec10[1] + fTemp12 * (fRec9[1] + fTemp12 * fRec8[1] / fTemp13) / fTemp13) / fTemp13)) / fTemp14 - fRec8[1]) / fTemp13;
			fRec8[0] = fRec8[1] + 2.0f * fTemp16;
			float fTemp17 = fTemp12 * (fRec8[1] + fTemp16 - fRec9[1]) / fTemp13;
			fRec9[0] = fRec9[1] + 2.0f * fTemp17;
			float fTemp18 = fTemp12 * (fRec9[1] + fTemp17 - fRec10[1]) / fTemp13;
			fRec10[0] = fRec10[1] + 2.0f * fTemp18;
			float fTemp19 = fTemp12 * (fRec10[1] + fTemp18 - fRec11[1]) / fTemp13;
			fRec11[0] = fRec11[1] + 2.0f * fTemp19;
			float fRec12 = fRec11[1] + fTemp19;
			output0[i0] = FAUSTFLOAT(0.6f * (fRec12 + fRec4));
			float fTemp20 = float(input1[i0]);
			float fTemp21 = fTemp3 * ((fTemp20 - fSlow8 * fTemp6 * (fRec16[1] + fTemp3 * (fRec15[1] + fTemp3 * (fRec14[1] + fTemp3 * fRec13[1] / fTemp4) / fTemp4) / fTemp4)) / fTemp5 - fRec13[1]) / fTemp4;
			fRec13[0] = fRec13[1] + 2.0f * fTemp21;
			float fTemp22 = fTemp3 * (fRec13[1] + fTemp21 - fRec14[1]) / fTemp4;
			fRec14[0] = fRec14[1] + 2.0f * fTemp22;
			float fTemp23 = fTemp3 * (fRec14[1] + fTemp22 - fRec15[1]) / fTemp4;
			fRec15[0] = fRec15[1] + 2.0f * fTemp23;
			float fTemp24 = fTemp3 * (fRec15[1] + fTemp23 - fRec16[1]) / fTemp4;
			fRec16[0] = fRec16[1] + 2.0f * fTemp24;
			float fRec17 = fRec16[1] + fTemp24;
			float fTemp25 = fTemp12 * ((fTemp20 - fSlow8 * fTemp15 * (fRec21[1] + fTemp12 * (fRec20[1] + fTemp12 * (fRec19[1] + fTemp12 * fRec18[1] / fTemp13) / fTemp13) / fTemp13)) / fTemp14 - fRec18[1]) / fTemp13;
			fRec18[0] = fRec18[1] + 2.0f * fTemp25;
			float fTemp26 = fTemp12 * (fRec18[1] + fTemp25 - fRec19[1]) / fTemp13;
			fRec19[0] = fRec19[1] + 2.0f * fTemp26;
			float fTemp27 = fTemp12 * (fRec19[1] + fTemp26 - fRec20[1]) / fTemp13;
			fRec20[0] = fRec20[1] + 2.0f * fTemp27;
			float fTemp28 = fTemp12 * (fRec20[1] + fTemp27 - fRec21[1]) / fTemp13;
			fRec21[0] = fRec21[1] + 2.0f * fTemp28;
			float fRec22 = fRec21[1] + fTemp28;
			output1[i0] = FAUSTFLOAT(0.6f * (fRec22 + fRec17));
			iVec1[1] = iVec1[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
		}
	}
};
dsp* makeFf_phasevocal()    { return new Ff_phasevocal(); }

class Ff_tiltsweepSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFf_tiltsweepSIG0() {
		return 0;
	}
	int getNumOutputsFf_tiltsweepSIG0() {
		return 1;
	}
	void instanceInitFf_tiltsweepSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFf_tiltsweepSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Ff_tiltsweepSIG0* newFf_tiltsweepSIG0() { return (Ff_tiltsweepSIG0*)new Ff_tiltsweepSIG0(); }
static void deleteFf_tiltsweepSIG0(Ff_tiltsweepSIG0* dsp) { delete dsp; }
static float ftbl0Ff_tiltsweepSIG0[65536];
class Ff_tiltsweep : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst3;
	float fConst4;
	float fConst5;
	float fRec5[2];
	float fRec7[2];
	float fRec3[2];
	float fRec9[2];
	float fRec13[2];
	float fRec15[2];
	float fRec11[2];
	float fRec17[2];
 public:
	Ff_tiltsweep() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ff_tiltsweepSIG0* sig0 = newFf_tiltsweepSIG0();
		sig0->instanceInitFf_tiltsweepSIG0(sample_rate);
		sig0->fillFf_tiltsweepSIG0(65536, ftbl0Ff_tiltsweepSIG0);
		deleteFf_tiltsweepSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		float fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(2513.2742f / fConst0, 1.5676547f)));
		fConst3 = std::min<float>(3.4028235e+38f, 1.0f / (fConst2 + 1.0f));
		fConst4 = fConst2 * fConst3;
		fConst5 = 2.0f * fConst4;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(8.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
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
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec7[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec9[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec13[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec15[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec11[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec17[l12] = 0.0f;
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
	virtual Ff_tiltsweep* clone() {
		return new Ff_tiltsweep();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Tilt", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Rock", &fHslider1, FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.015f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00795f));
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
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 0.05f * (fSlow6 + fSlow5 * ftbl0Ff_tiltsweepSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))]);
			float fTemp3 = std::pow(1e+01f, fTemp2);
			float fTemp4 = std::pow(1e+01f, -fTemp2);
			float fTemp5 = float(input0[i0]);
			float fTemp6 = fTemp5 - fRec5[1];
			fRec5[0] = fRec5[1] + fConst5 * fTemp6;
			float fRec6 = fRec5[1] + fConst4 * fTemp6;
			float fTemp7 = fTemp5 - fRec7[1];
			fRec7[0] = fRec7[1] + fConst5 * fTemp7;
			float fRec8 = fConst3 * fTemp7;
			float fTemp8 = fRec8 + fRec6 * fTemp4;
			float fTemp9 = fTemp8 - fRec3[1];
			fRec3[0] = fRec3[1] + fConst5 * fTemp9;
			float fRec4 = fConst3 * fTemp9;
			float fTemp10 = fTemp8 - fRec9[1];
			fRec9[0] = fRec9[1] + fConst5 * fTemp10;
			float fRec10 = fRec9[1] + fConst4 * fTemp10;
			output0[i0] = FAUSTFLOAT(fRec10 + fRec4 * fTemp3);
			float fTemp11 = float(input1[i0]);
			float fTemp12 = fTemp11 - fRec13[1];
			fRec13[0] = fRec13[1] + fConst5 * fTemp12;
			float fRec14 = fRec13[1] + fConst4 * fTemp12;
			float fTemp13 = fTemp11 - fRec15[1];
			fRec15[0] = fRec15[1] + fConst5 * fTemp13;
			float fRec16 = fConst3 * fTemp13;
			float fTemp14 = fRec16 + fRec14 * fTemp4;
			float fTemp15 = fTemp14 - fRec11[1];
			fRec11[0] = fRec11[1] + fConst5 * fTemp15;
			float fRec12 = fConst3 * fTemp15;
			float fTemp16 = fTemp14 - fRec17[1];
			fRec17[0] = fRec17[1] + fConst5 * fTemp16;
			float fRec18 = fRec17[1] + fConst4 * fTemp16;
			output1[i0] = FAUSTFLOAT(fRec18 + fRec12 * fTemp3);
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fRec5[1] = fRec5[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec9[1] = fRec9[0];
			fRec13[1] = fRec13[0];
			fRec15[1] = fRec15[0];
			fRec11[1] = fRec11[0];
			fRec17[1] = fRec17[0];
		}
	}
};
dsp* makeFf_tiltsweep()    { return new Ff_tiltsweep(); }

class Ff_brick : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	float fRec24[2];
	float fRec25[2];
	float fRec20[2];
	float fRec21[2];
	float fRec16[2];
	float fRec17[2];
	float fRec12[2];
	float fRec13[2];
	float fRec9[2];
	float fRec10[2];
	float fRec6[2];
	float fRec7[2];
	float fRec3[2];
	float fRec4[2];
	float fRec0[2];
	float fRec1[2];
	float fRec52[2];
	float fRec53[2];
	float fRec48[2];
	float fRec49[2];
	float fRec44[2];
	float fRec45[2];
	float fRec40[2];
	float fRec41[2];
	float fRec37[2];
	float fRec38[2];
	float fRec34[2];
	float fRec35[2];
	float fRec31[2];
	float fRec32[2];
	float fRec28[2];
	float fRec29[2];
 public:
	Ff_brick() {}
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
		fHslider0 = FAUSTFLOAT(5e+03f);
		fHslider1 = FAUSTFLOAT(2e+02f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec24[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec25[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec20[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec21[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec16[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec17[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec12[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec13[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec9[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec10[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec6[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec7[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec3[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec4[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec0[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec1[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec52[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec53[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec48[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec49[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec44[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec45[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec40[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec41[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec37[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec38[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec34[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec35[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec31[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec32[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec28[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec29[l31] = 0.0f;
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
	virtual Ff_brick* clone() {
		return new Ff_brick();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Low", &fHslider1, FAUSTFLOAT(2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(5e+03f), FAUSTFLOAT(4.98f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("High", &fHslider0, FAUSTFLOAT(5e+03f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(1.9e+04f), FAUSTFLOAT(18.8f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 0.39018065f;
		float fSlow2 = fSlow0 + 1.1111405f;
		float fSlow3 = fSlow0 + 1.6629392f;
		float fSlow4 = fSlow0 + 1.9615705f;
		float fSlow5 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider1), 1.5676547f)));
		float fSlow6 = fSlow5 + 0.39018065f;
		float fSlow7 = fSlow5 + 1.1111405f;
		float fSlow8 = fSlow5 + 1.6629392f;
		float fSlow9 = fSlow5 + 1.9615705f;
		float fSlow10 = fSlow5 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow5 * fSlow9 + 1.0f));
		float fSlow11 = 2.0f * fSlow10;
		float fSlow12 = 2.0f * fSlow5;
		float fSlow13 = fSlow5 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow5 * fSlow8 + 1.0f));
		float fSlow14 = 2.0f * fSlow13;
		float fSlow15 = fSlow5 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow5 * fSlow7 + 1.0f));
		float fSlow16 = 2.0f * fSlow15;
		float fSlow17 = fSlow5 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow5 * fSlow6 + 1.0f));
		float fSlow18 = 2.0f * fSlow17;
		float fSlow19 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow4 + 1.0f));
		float fSlow20 = 2.0f * fSlow19;
		float fSlow21 = 2.0f * fSlow0;
		float fSlow22 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow3 + 1.0f));
		float fSlow23 = 2.0f * fSlow22;
		float fSlow24 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow2 + 1.0f));
		float fSlow25 = 2.0f * fSlow24;
		float fSlow26 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow27 = 2.0f * fSlow26;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - (fSlow9 * fRec24[1] + fRec25[1]);
			fRec24[0] = fRec24[1] + fSlow11 * fTemp1;
			float fTemp2 = fRec24[1] + fSlow10 * fTemp1;
			fRec25[0] = fRec25[1] + fSlow12 * fTemp2;
			float fRec26 = fTemp2;
			float fRec27 = fRec25[1] + fSlow5 * fTemp2;
			float fTemp3 = fRec27 + 1.9615705f * fRec26;
			float fTemp4 = fTemp0 - (fTemp3 + fSlow8 * fRec20[1] + fRec21[1]);
			fRec20[0] = fRec20[1] + fSlow14 * fTemp4;
			float fTemp5 = fRec20[1] + fSlow13 * fTemp4;
			fRec21[0] = fRec21[1] + fSlow12 * fTemp5;
			float fRec22 = fTemp5;
			float fRec23 = fRec21[1] + fSlow5 * fTemp5;
			float fTemp6 = fRec23 + fTemp3 + 1.6629392f * fRec22;
			float fTemp7 = fTemp0 - (fTemp6 + fSlow7 * fRec16[1] + fRec17[1]);
			fRec16[0] = fRec16[1] + fSlow16 * fTemp7;
			float fTemp8 = fRec16[1] + fSlow15 * fTemp7;
			fRec17[0] = fRec17[1] + fSlow12 * fTemp8;
			float fRec18 = fTemp8;
			float fRec19 = fRec17[1] + fSlow5 * fTemp8;
			float fTemp9 = fRec19 + fTemp6 + 1.1111405f * fRec18;
			float fTemp10 = fTemp0 - (fTemp9 + fSlow6 * fRec12[1] + fRec13[1]);
			fRec12[0] = fRec12[1] + fSlow18 * fTemp10;
			float fTemp11 = fRec12[1] + fSlow17 * fTemp10;
			fRec13[0] = fRec13[1] + fSlow12 * fTemp11;
			float fRec14 = fTemp11;
			float fRec15 = fRec13[1] + fSlow5 * fTemp11;
			float fTemp12 = fRec15 + fTemp9 + 0.39018065f * fRec14;
			float fTemp13 = fTemp0 - (fTemp12 + fSlow4 * fRec9[1] + fRec10[1]);
			fRec9[0] = fRec9[1] + fSlow20 * fTemp13;
			float fTemp14 = fRec9[1] + fSlow19 * fTemp13;
			fRec10[0] = fRec10[1] + fSlow21 * fTemp14;
			float fRec11 = fRec10[1] + fSlow0 * fTemp14;
			float fTemp15 = fRec11 - (fSlow3 * fRec6[1] + fRec7[1]);
			fRec6[0] = fRec6[1] + fSlow23 * fTemp15;
			float fTemp16 = fRec6[1] + fSlow22 * fTemp15;
			fRec7[0] = fRec7[1] + fSlow21 * fTemp16;
			float fRec8 = fRec7[1] + fSlow0 * fTemp16;
			float fTemp17 = fRec8 - (fSlow2 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow25 * fTemp17;
			float fTemp18 = fRec3[1] + fSlow24 * fTemp17;
			fRec4[0] = fRec4[1] + fSlow21 * fTemp18;
			float fRec5 = fRec4[1] + fSlow0 * fTemp18;
			float fTemp19 = fRec5 - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow27 * fTemp19;
			float fTemp20 = fRec0[1] + fSlow26 * fTemp19;
			fRec1[0] = fRec1[1] + fSlow21 * fTemp20;
			float fRec2 = fRec1[1] + fSlow0 * fTemp20;
			output0[i0] = FAUSTFLOAT(fRec2);
			float fTemp21 = float(input1[i0]);
			float fTemp22 = fTemp21 - (fSlow9 * fRec52[1] + fRec53[1]);
			fRec52[0] = fRec52[1] + fSlow11 * fTemp22;
			float fTemp23 = fRec52[1] + fSlow10 * fTemp22;
			fRec53[0] = fRec53[1] + fSlow12 * fTemp23;
			float fRec54 = fTemp23;
			float fRec55 = fRec53[1] + fSlow5 * fTemp23;
			float fTemp24 = fRec55 + 1.9615705f * fRec54;
			float fTemp25 = fTemp21 - (fTemp24 + fSlow8 * fRec48[1] + fRec49[1]);
			fRec48[0] = fRec48[1] + fSlow14 * fTemp25;
			float fTemp26 = fRec48[1] + fSlow13 * fTemp25;
			fRec49[0] = fRec49[1] + fSlow12 * fTemp26;
			float fRec50 = fTemp26;
			float fRec51 = fRec49[1] + fSlow5 * fTemp26;
			float fTemp27 = fRec51 + fTemp24 + 1.6629392f * fRec50;
			float fTemp28 = fTemp21 - (fTemp27 + fSlow7 * fRec44[1] + fRec45[1]);
			fRec44[0] = fRec44[1] + fSlow16 * fTemp28;
			float fTemp29 = fRec44[1] + fSlow15 * fTemp28;
			fRec45[0] = fRec45[1] + fSlow12 * fTemp29;
			float fRec46 = fTemp29;
			float fRec47 = fRec45[1] + fSlow5 * fTemp29;
			float fTemp30 = fRec47 + fTemp27 + 1.1111405f * fRec46;
			float fTemp31 = fTemp21 - (fTemp30 + fSlow6 * fRec40[1] + fRec41[1]);
			fRec40[0] = fRec40[1] + fSlow18 * fTemp31;
			float fTemp32 = fRec40[1] + fSlow17 * fTemp31;
			fRec41[0] = fRec41[1] + fSlow12 * fTemp32;
			float fRec42 = fTemp32;
			float fRec43 = fRec41[1] + fSlow5 * fTemp32;
			float fTemp33 = fRec43 + fTemp30 + 0.39018065f * fRec42;
			float fTemp34 = fTemp21 - (fTemp33 + fSlow4 * fRec37[1] + fRec38[1]);
			fRec37[0] = fRec37[1] + fSlow20 * fTemp34;
			float fTemp35 = fRec37[1] + fSlow19 * fTemp34;
			fRec38[0] = fRec38[1] + fSlow21 * fTemp35;
			float fRec39 = fRec38[1] + fSlow0 * fTemp35;
			float fTemp36 = fRec39 - (fSlow3 * fRec34[1] + fRec35[1]);
			fRec34[0] = fRec34[1] + fSlow23 * fTemp36;
			float fTemp37 = fRec34[1] + fSlow22 * fTemp36;
			fRec35[0] = fRec35[1] + fSlow21 * fTemp37;
			float fRec36 = fRec35[1] + fSlow0 * fTemp37;
			float fTemp38 = fRec36 - (fSlow2 * fRec31[1] + fRec32[1]);
			fRec31[0] = fRec31[1] + fSlow25 * fTemp38;
			float fTemp39 = fRec31[1] + fSlow24 * fTemp38;
			fRec32[0] = fRec32[1] + fSlow21 * fTemp39;
			float fRec33 = fRec32[1] + fSlow0 * fTemp39;
			float fTemp40 = fRec33 - (fSlow1 * fRec28[1] + fRec29[1]);
			fRec28[0] = fRec28[1] + fSlow27 * fTemp40;
			float fTemp41 = fRec28[1] + fSlow26 * fTemp40;
			fRec29[0] = fRec29[1] + fSlow21 * fTemp41;
			float fRec30 = fRec29[1] + fSlow0 * fTemp41;
			output1[i0] = FAUSTFLOAT(fRec30);
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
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
			fRec52[1] = fRec52[0];
			fRec53[1] = fRec53[0];
			fRec48[1] = fRec48[0];
			fRec49[1] = fRec49[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
			fRec40[1] = fRec40[0];
			fRec41[1] = fRec41[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
		}
	}
};
dsp* makeFf_brick()    { return new Ff_brick(); }

static float Ff_vocalbank_faustpower7_f(float value) {
	return value * value * value * value * value * value * value;
}
static float Ff_vocalbank_faustpower6_f(float value) {
	return value * value * value * value * value * value;
}
static float Ff_vocalbank_faustpower5_f(float value) {
	return value * value * value * value * value;
}
static float Ff_vocalbank_faustpower4_f(float value) {
	return value * value * value * value;
}
static float Ff_vocalbank_faustpower3_f(float value) {
	return value * value * value;
}
static float Ff_vocalbank_faustpower2_f(float value) {
	return value * value;
}
class Ff_vocalbank : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider2;
	float fRec0[2];
	float fRec1[2];
	float fRec3[2];
	float fRec4[2];
	float fRec6[2];
	float fRec7[2];
	float fRec9[2];
	float fRec10[2];
	float fRec12[2];
	float fRec13[2];
	float fRec15[2];
	float fRec16[2];
	float fRec18[2];
	float fRec19[2];
	float fRec21[2];
	float fRec22[2];
	float fRec24[2];
	float fRec25[2];
	float fRec27[2];
	float fRec28[2];
	float fRec30[2];
	float fRec31[2];
	float fRec33[2];
	float fRec34[2];
	float fRec36[2];
	float fRec37[2];
	float fRec39[2];
	float fRec40[2];
	float fRec42[2];
	float fRec43[2];
	float fRec45[2];
	float fRec46[2];
 public:
	Ff_vocalbank() {}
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
		fHslider0 = FAUSTFLOAT(1.8f);
		fHslider1 = FAUSTFLOAT(1.4e+02f);
		fHslider2 = FAUSTFLOAT(12.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec4[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec9[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec10[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec12[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec13[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec15[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec16[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec18[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec19[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec21[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec22[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec24[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec25[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec27[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec28[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec30[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec31[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec33[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec34[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec36[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec37[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec39[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec40[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec42[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec43[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec45[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec46[l31] = 0.0f;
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
	virtual Ff_vocalbank* clone() {
		return new Ff_vocalbank();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Sharpness", &fHslider2, FAUSTFLOAT(12.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.037f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Base", &fHslider1, FAUSTFLOAT(1.4e+02f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(0.54f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Spread", &fHslider0, FAUSTFLOAT(1.8f), FAUSTFLOAT(1.2f), FAUSTFLOAT(2.2f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * std::min<float>(1.7e+04f, fSlow1 * Ff_vocalbank_faustpower7_f(fSlow0)), 1.5676547f)));
		float fSlow3 = 1.0f / float(fHslider2);
		float fSlow4 = std::max<float>(std::fabs(fSlow3), 1.0f);
		float fSlow5 = fSlow4 * fSlow2;
		float fSlow6 = 1.0f / fSlow4;
		float fSlow7 = fSlow5 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 * (fSlow3 + fSlow2) + 1.0f));
		float fSlow8 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * std::min<float>(1.7e+04f, fSlow1 * Ff_vocalbank_faustpower6_f(fSlow0)), 1.5676547f)));
		float fSlow9 = fSlow4 * fSlow8;
		float fSlow10 = fSlow9 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow8 * (fSlow3 + fSlow8) + 1.0f));
		float fSlow11 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * std::min<float>(1.7e+04f, fSlow1 * Ff_vocalbank_faustpower5_f(fSlow0)), 1.5676547f)));
		float fSlow12 = fSlow4 * fSlow11;
		float fSlow13 = fSlow12 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow11 * (fSlow3 + fSlow11) + 1.0f));
		float fSlow14 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * std::min<float>(1.7e+04f, fSlow1 * Ff_vocalbank_faustpower4_f(fSlow0)), 1.5676547f)));
		float fSlow15 = fSlow4 * fSlow14;
		float fSlow16 = fSlow15 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow14 * (fSlow3 + fSlow14) + 1.0f));
		float fSlow17 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * std::min<float>(1.7e+04f, fSlow1 * Ff_vocalbank_faustpower3_f(fSlow0)), 1.5676547f)));
		float fSlow18 = fSlow4 * fSlow17;
		float fSlow19 = fSlow18 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow17 * (fSlow3 + fSlow17) + 1.0f));
		float fSlow20 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * std::min<float>(1.7e+04f, fSlow1 * Ff_vocalbank_faustpower2_f(fSlow0)), 1.5676547f)));
		float fSlow21 = fSlow4 * fSlow20;
		float fSlow22 = fSlow21 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow20 * (fSlow3 + fSlow20) + 1.0f));
		float fSlow23 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * std::min<float>(1.7e+04f, fSlow0 * fSlow1), 1.5676547f)));
		float fSlow24 = fSlow4 * fSlow23;
		float fSlow25 = fSlow24 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow23 * (fSlow3 + fSlow23) + 1.0f));
		float fSlow26 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * std::min<float>(1.7e+04f, fSlow1), 1.5676547f)));
		float fSlow27 = fSlow4 * fSlow26;
		float fSlow28 = fSlow27 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow26 * (fSlow3 + fSlow26) + 1.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fRec0[1] + fSlow7 * (fTemp0 - fSlow6 * (fSlow3 * fRec0[1] + fSlow6 * (fSlow5 * fRec0[1] + fRec1[1])));
			fRec0[0] = 2.0f * fTemp1 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow5 * fTemp1) - fRec1[1];
			float fRec2 = fSlow6 * fTemp1;
			float fTemp2 = fRec3[1] + fSlow10 * (fTemp0 - fSlow6 * (fSlow3 * fRec3[1] + fSlow6 * (fSlow9 * fRec3[1] + fRec4[1])));
			fRec3[0] = 2.0f * fTemp2 - fRec3[1];
			fRec4[0] = 2.0f * (fRec4[1] + fSlow9 * fTemp2) - fRec4[1];
			float fRec5 = fSlow6 * fTemp2;
			float fTemp3 = fRec6[1] + fSlow13 * (fTemp0 - fSlow6 * (fSlow3 * fRec6[1] + fSlow6 * (fSlow12 * fRec6[1] + fRec7[1])));
			fRec6[0] = 2.0f * fTemp3 - fRec6[1];
			fRec7[0] = 2.0f * (fRec7[1] + fSlow12 * fTemp3) - fRec7[1];
			float fRec8 = fSlow6 * fTemp3;
			float fTemp4 = fRec9[1] + fSlow16 * (fTemp0 - fSlow6 * (fSlow3 * fRec9[1] + fSlow6 * (fSlow15 * fRec9[1] + fRec10[1])));
			fRec9[0] = 2.0f * fTemp4 - fRec9[1];
			fRec10[0] = 2.0f * (fRec10[1] + fSlow15 * fTemp4) - fRec10[1];
			float fRec11 = fSlow6 * fTemp4;
			float fTemp5 = fRec12[1] + fSlow19 * (fTemp0 - fSlow6 * (fSlow3 * fRec12[1] + fSlow6 * (fSlow18 * fRec12[1] + fRec13[1])));
			fRec12[0] = 2.0f * fTemp5 - fRec12[1];
			fRec13[0] = 2.0f * (fRec13[1] + fSlow18 * fTemp5) - fRec13[1];
			float fRec14 = fSlow6 * fTemp5;
			float fTemp6 = fRec15[1] + fSlow22 * (fTemp0 - fSlow6 * (fSlow3 * fRec15[1] + fSlow6 * (fSlow21 * fRec15[1] + fRec16[1])));
			fRec15[0] = 2.0f * fTemp6 - fRec15[1];
			fRec16[0] = 2.0f * (fRec16[1] + fSlow21 * fTemp6) - fRec16[1];
			float fRec17 = fSlow6 * fTemp6;
			float fTemp7 = fRec18[1] + fSlow25 * (fTemp0 - fSlow6 * (fSlow3 * fRec18[1] + fSlow6 * (fSlow24 * fRec18[1] + fRec19[1])));
			fRec18[0] = 2.0f * fTemp7 - fRec18[1];
			fRec19[0] = 2.0f * (fRec19[1] + fSlow24 * fTemp7) - fRec19[1];
			float fRec20 = fSlow6 * fTemp7;
			float fTemp8 = fRec21[1] + fSlow28 * (fTemp0 - fSlow6 * (fSlow3 * fRec21[1] + fSlow6 * (fSlow27 * fRec21[1] + fRec22[1])));
			fRec21[0] = 2.0f * fTemp8 - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] + fSlow27 * fTemp8) - fRec22[1];
			float fRec23 = fSlow6 * fTemp8;
			output0[i0] = FAUSTFLOAT(1.3f * (fRec23 + fRec20 + fRec17 + fRec14 + fRec11 + fRec8 + fRec5 + fRec2));
			float fTemp9 = float(input1[i0]);
			float fTemp10 = fRec24[1] + fSlow7 * (fTemp9 - fSlow6 * (fSlow3 * fRec24[1] + fSlow6 * (fSlow5 * fRec24[1] + fRec25[1])));
			fRec24[0] = 2.0f * fTemp10 - fRec24[1];
			fRec25[0] = 2.0f * (fRec25[1] + fSlow5 * fTemp10) - fRec25[1];
			float fRec26 = fSlow6 * fTemp10;
			float fTemp11 = fRec27[1] + fSlow10 * (fTemp9 - fSlow6 * (fSlow3 * fRec27[1] + fSlow6 * (fSlow9 * fRec27[1] + fRec28[1])));
			fRec27[0] = 2.0f * fTemp11 - fRec27[1];
			fRec28[0] = 2.0f * (fRec28[1] + fSlow9 * fTemp11) - fRec28[1];
			float fRec29 = fSlow6 * fTemp11;
			float fTemp12 = fRec30[1] + fSlow13 * (fTemp9 - fSlow6 * (fSlow3 * fRec30[1] + fSlow6 * (fSlow12 * fRec30[1] + fRec31[1])));
			fRec30[0] = 2.0f * fTemp12 - fRec30[1];
			fRec31[0] = 2.0f * (fRec31[1] + fSlow12 * fTemp12) - fRec31[1];
			float fRec32 = fSlow6 * fTemp12;
			float fTemp13 = fRec33[1] + fSlow16 * (fTemp9 - fSlow6 * (fSlow3 * fRec33[1] + fSlow6 * (fSlow15 * fRec33[1] + fRec34[1])));
			fRec33[0] = 2.0f * fTemp13 - fRec33[1];
			fRec34[0] = 2.0f * (fRec34[1] + fSlow15 * fTemp13) - fRec34[1];
			float fRec35 = fSlow6 * fTemp13;
			float fTemp14 = fRec36[1] + fSlow19 * (fTemp9 - fSlow6 * (fSlow3 * fRec36[1] + fSlow6 * (fSlow18 * fRec36[1] + fRec37[1])));
			fRec36[0] = 2.0f * fTemp14 - fRec36[1];
			fRec37[0] = 2.0f * (fRec37[1] + fSlow18 * fTemp14) - fRec37[1];
			float fRec38 = fSlow6 * fTemp14;
			float fTemp15 = fRec39[1] + fSlow22 * (fTemp9 - fSlow6 * (fSlow3 * fRec39[1] + fSlow6 * (fSlow21 * fRec39[1] + fRec40[1])));
			fRec39[0] = 2.0f * fTemp15 - fRec39[1];
			fRec40[0] = 2.0f * (fRec40[1] + fSlow21 * fTemp15) - fRec40[1];
			float fRec41 = fSlow6 * fTemp15;
			float fTemp16 = fRec42[1] + fSlow25 * (fTemp9 - fSlow6 * (fSlow3 * fRec42[1] + fSlow6 * (fSlow24 * fRec42[1] + fRec43[1])));
			fRec42[0] = 2.0f * fTemp16 - fRec42[1];
			fRec43[0] = 2.0f * (fRec43[1] + fSlow24 * fTemp16) - fRec43[1];
			float fRec44 = fSlow6 * fTemp16;
			float fTemp17 = fRec45[1] + fSlow28 * (fTemp9 - fSlow6 * (fSlow3 * fRec45[1] + fSlow6 * (fSlow27 * fRec45[1] + fRec46[1])));
			fRec45[0] = 2.0f * fTemp17 - fRec45[1];
			fRec46[0] = 2.0f * (fRec46[1] + fSlow27 * fTemp17) - fRec46[1];
			float fRec47 = fSlow6 * fTemp17;
			output1[i0] = FAUSTFLOAT(1.3f * (fRec47 + fRec44 + fRec41 + fRec38 + fRec35 + fRec32 + fRec29 + fRec26));
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec39[1] = fRec39[0];
			fRec40[1] = fRec40[0];
			fRec42[1] = fRec42[0];
			fRec43[1] = fRec43[0];
			fRec45[1] = fRec45[0];
			fRec46[1] = fRec46[0];
		}
	}
};
dsp* makeFf_vocalbank()    { return new Ff_vocalbank(); }

class Fvo_double : public dsp {
 private:
	int iVec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec0[2];
	float fConst2;
	int IOTA0;
	float fVec1[131072];
	int iConst4;
	float fConst5;
	float fConst6;
	float fConst7;
	float fConst9;
	float fConst10;
	float fRec5[2];
	float fRec6[2];
	int iRec7[2];
	float fRec4[2];
	float fConst11;
	float fConst12;
	float fRec1[2];
	float fConst13;
	float fRec2[2];
	FAUSTFLOAT fHslider0;
	float fConst14;
	float fVec2[131072];
	FAUSTFLOAT fHslider1;
	float fRec8[2];
	float fVec3[131072];
	float fConst15;
	float fConst16;
	float fConst18;
	float fConst19;
	float fRec13[2];
	float fRec14[2];
	float fRec12[2];
	float fConst20;
	float fConst21;
	float fRec9[2];
	float fConst22;
	float fRec10[2];
	float fVec4[131072];
 public:
	Fvo_double() {}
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
		float fConst3 = 0.5f * fConst0;
		iConst4 = int(fConst3) + 1;
		fConst5 = float(iConst4);
		fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(5.3407073f / fConst0, 1.5676547f)));
		fConst7 = fConst6 + 1.4142135f;
		float fConst8 = 10.681415f / fConst0;
		fConst9 = std::cos(fConst8);
		fConst10 = std::sin(fConst8);
		fConst11 = fConst6 * std::min<float>(3.4028235e+38f, 1.0f / (fConst6 * fConst7 + 1.0f));
		fConst12 = 2.0f * fConst11;
		fConst13 = 2.0f * fConst6;
		fConst14 = fConst3 + -2.0f;
		fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(4.0840707f / fConst0, 1.5676547f)));
		fConst16 = fConst15 + 1.4142135f;
		float fConst17 = 8.168141f / fConst0;
		fConst18 = std::cos(fConst17);
		fConst19 = std::sin(fConst17);
		fConst20 = fConst15 * std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * fConst16 + 1.0f));
		fConst21 = 2.0f * fConst20;
		fConst22 = 2.0f * fConst15;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.6f);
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
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec5[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec7[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec1[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 131072; l9 = l9 + 1) {
			fVec2[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec8[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 131072; l11 = l11 + 1) {
			fVec3[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec13[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec14[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec12[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec9[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec10[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 131072; l17 = l17 + 1) {
			fVec4[l17] = 0.0f;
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
	virtual Fvo_double* clone() {
		return new Fvo_double();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Loose", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Doubles", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = 0.003f * float(fHslider0);
		float fSlow1 = float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fRec0[0] = std::fmod(fConst1 + fRec0[1] + -0.004051544f, fConst1);
			float fTemp0 = std::min<float>(fConst2 * fRec0[0], 1.0f);
			float fTemp1 = float(input0[i0]);
			fVec1[IOTA0 & 131071] = fTemp1;
			fRec5[0] = fConst10 * fRec6[1] + fConst9 * fRec5[1];
			float fTemp2 = float(1 - iVec0[1]);
			fRec6[0] = fTemp2 + fConst9 * fRec6[1] - fConst10 * fRec5[1];
			iRec7[0] = 1103515245 * iRec7[1] + 12345;
			float fTemp3 = 4.656613e-10f * float(iRec7[0]);
			fRec4[0] = (((fRec5[1] <= 0.0f) & (fRec5[0] > 0.0f)) ? fTemp3 : fRec4[1]);
			float fTemp4 = fRec4[0] - (fConst7 * fRec1[1] + fRec2[1]);
			fRec1[0] = fRec1[1] + fConst12 * fTemp4;
			float fTemp5 = fRec1[1] + fConst11 * fTemp4;
			fRec2[0] = fRec2[1] + fConst13 * fTemp5;
			float fRec3 = fRec2[1] + fConst6 * fTemp5;
			float fTemp6 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow0 * fRec3 + 0.019f), fConst14));
			int iTemp7 = int(std::min<float>(fConst5, fTemp6));
			float fTemp8 = std::floor(fTemp6);
			float fTemp9 = fVec1[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp7))) & 131071] * (fTemp8 + (1.0f - fTemp6)) + (fTemp6 - fTemp8) * fVec1[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp7 + 1))) & 131071];
			fVec2[IOTA0 & 131071] = fTemp9;
			float fTemp10 = std::max<float>(0.0f, fConst1 + fRec0[0]);
			int iTemp11 = int(std::min<float>(65537.0f, fTemp10));
			float fTemp12 = std::floor(fTemp10);
			float fTemp13 = std::max<float>(0.0f, fRec0[0]);
			int iTemp14 = int(std::min<float>(65537.0f, fTemp13));
			float fTemp15 = std::floor(fTemp13);
			output0[i0] = FAUSTFLOAT(fTemp1 + fSlow1 * ((fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp14))) & 131071] * (fTemp15 + (1.0f - fTemp13)) + (fTemp13 - fTemp15) * fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp14 + 1))) & 131071]) * fTemp0 + (fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp11))) & 131071] * (fTemp12 + (1.0f - fTemp10)) + (fTemp10 - fTemp12) * fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp11 + 1))) & 131071]) * (1.0f - fTemp0)));
			fRec8[0] = std::fmod(fConst1 + fRec8[1] + 0.004610321f, fConst1);
			float fTemp16 = std::min<float>(fConst2 * fRec8[0], 1.0f);
			float fTemp17 = float(input1[i0]);
			fVec3[IOTA0 & 131071] = fTemp17;
			fRec13[0] = fConst19 * fRec14[1] + fConst18 * fRec13[1];
			fRec14[0] = fTemp2 + fConst18 * fRec14[1] - fConst19 * fRec13[1];
			fRec12[0] = (((fRec13[1] <= 0.0f) & (fRec13[0] > 0.0f)) ? fTemp3 : fRec12[1]);
			float fTemp18 = fRec12[0] - (fConst16 * fRec9[1] + fRec10[1]);
			fRec9[0] = fRec9[1] + fConst21 * fTemp18;
			float fTemp19 = fRec9[1] + fConst20 * fTemp18;
			fRec10[0] = fRec10[1] + fConst22 * fTemp19;
			float fRec11 = fRec10[1] + fConst15 * fTemp19;
			float fTemp20 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow0 * fRec11 + 0.027f), fConst14));
			int iTemp21 = int(std::min<float>(fConst5, fTemp20));
			float fTemp22 = std::floor(fTemp20);
			float fTemp23 = fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp21))) & 131071] * (fTemp22 + (1.0f - fTemp20)) + (fTemp20 - fTemp22) * fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp21 + 1))) & 131071];
			fVec4[IOTA0 & 131071] = fTemp23;
			float fTemp24 = std::max<float>(0.0f, fConst1 + fRec8[0]);
			int iTemp25 = int(std::min<float>(65537.0f, fTemp24));
			float fTemp26 = std::floor(fTemp24);
			float fTemp27 = std::max<float>(0.0f, fRec8[0]);
			int iTemp28 = int(std::min<float>(65537.0f, fTemp27));
			float fTemp29 = std::floor(fTemp27);
			output1[i0] = FAUSTFLOAT(fTemp17 + fSlow1 * ((fVec4[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp28))) & 131071] * (fTemp29 + (1.0f - fTemp27)) + (fTemp27 - fTemp29) * fVec4[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp28 + 1))) & 131071]) * fTemp16 + (fVec4[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp25))) & 131071] * (fTemp26 + (1.0f - fTemp24)) + (fTemp24 - fTemp26) * fVec4[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp25 + 1))) & 131071]) * (1.0f - fTemp16)));
			iVec0[1] = iVec0[0];
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			iRec7[1] = iRec7[0];
			fRec4[1] = fRec4[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec8[1] = fRec8[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec12[1] = fRec12[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
		}
	}
};
dsp* makeFvo_double()    { return new Fvo_double(); }

class Fvo_whisper : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	int iRec3[2];
	float fConst3;
	float fRec0[2];
	float fRec1[2];
	float fConst4;
	float fConst5;
	float fRec12[2];
	float fRec13[2];
	float fConst6;
	float fConst7;
	float fRec11[2];
	float fConst8;
	float fConst9;
	float fConst10;
	float fRec15[2];
	float fRec16[2];
	float fConst11;
	float fConst12;
	float fRec19[2];
	float fRec20[2];
	float fRec18[2];
	float fConst13;
	float fConst14;
	float fConst15;
	float fRec22[2];
	float fRec23[2];
	float fConst16;
	float fConst17;
	float fRec26[2];
	float fRec27[2];
	float fRec25[2];
	float fConst18;
	float fConst19;
	float fConst20;
	float fRec29[2];
	float fRec30[2];
	float fConst21;
	float fConst22;
	float fRec33[2];
	float fRec34[2];
	float fRec32[2];
	float fConst23;
	float fConst24;
	float fConst25;
	float fRec36[2];
	float fRec37[2];
	float fConst26;
	float fConst27;
	float fRec40[2];
	float fRec41[2];
	float fRec39[2];
	float fConst28;
	float fConst29;
	float fConst30;
	float fRec43[2];
	float fRec44[2];
	float fConst31;
	float fConst32;
	float fRec47[2];
	float fRec48[2];
	float fRec46[2];
	float fConst33;
	float fConst34;
	float fConst35;
	float fRec50[2];
	float fRec51[2];
	float fConst36;
	float fConst37;
	float fRec54[2];
	float fRec55[2];
	float fRec53[2];
	float fConst38;
	float fConst39;
	float fConst40;
	float fRec57[2];
	float fRec58[2];
	float fConst41;
	float fConst42;
	float fRec61[2];
	float fRec62[2];
	float fRec60[2];
	FAUSTFLOAT fHslider0;
 public:
	Fvo_whisper() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(1507.9645f / fConst0, 1.5676547f)));
		fConst2 = -0.25f - fConst1;
		fConst3 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * (fConst1 + 0.25f) + 1.0f));
		fConst4 = -0.2f - fConst1;
		fConst5 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * (fConst1 + 0.2f) + 1.0f));
		fConst6 = std::exp(-(33.333332f / fConst0));
		fConst7 = std::exp(-(2.5e+02f / fConst0));
		fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(942.4778f / fConst0, 1.5676547f)));
		fConst9 = -0.25f - fConst8;
		fConst10 = fConst8 * std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst8 + 0.25f) + 1.0f));
		fConst11 = -0.2f - fConst8;
		fConst12 = fConst8 * std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst8 + 0.2f) + 1.0f));
		fConst13 = std::tan(std::max<float>(0.0f, std::min<float>(2412.7432f / fConst0, 1.5676547f)));
		fConst14 = -0.25f - fConst13;
		fConst15 = fConst13 * std::min<float>(3.4028235e+38f, 1.0f / (fConst13 * (fConst13 + 0.25f) + 1.0f));
		fConst16 = -0.2f - fConst13;
		fConst17 = fConst13 * std::min<float>(3.4028235e+38f, 1.0f / (fConst13 * (fConst13 + 0.2f) + 1.0f));
		fConst18 = std::tan(std::max<float>(0.0f, std::min<float>(3860.3892f / fConst0, 1.5676547f)));
		fConst19 = -0.25f - fConst18;
		fConst20 = fConst18 * std::min<float>(3.4028235e+38f, 1.0f / (fConst18 * (fConst18 + 0.25f) + 1.0f));
		fConst21 = -0.2f - fConst18;
		fConst22 = fConst18 * std::min<float>(3.4028235e+38f, 1.0f / (fConst18 * (fConst18 + 0.2f) + 1.0f));
		fConst23 = std::tan(std::max<float>(0.0f, std::min<float>(6176.6226f / fConst0, 1.5676547f)));
		fConst24 = -0.25f - fConst23;
		fConst25 = fConst23 * std::min<float>(3.4028235e+38f, 1.0f / (fConst23 * (fConst23 + 0.25f) + 1.0f));
		fConst26 = -0.2f - fConst23;
		fConst27 = fConst23 * std::min<float>(3.4028235e+38f, 1.0f / (fConst23 * (fConst23 + 0.2f) + 1.0f));
		fConst28 = std::tan(std::max<float>(0.0f, std::min<float>(9882.596f / fConst0, 1.5676547f)));
		fConst29 = -0.25f - fConst28;
		fConst30 = fConst28 * std::min<float>(3.4028235e+38f, 1.0f / (fConst28 * (fConst28 + 0.25f) + 1.0f));
		fConst31 = -0.2f - fConst28;
		fConst32 = fConst28 * std::min<float>(3.4028235e+38f, 1.0f / (fConst28 * (fConst28 + 0.2f) + 1.0f));
		fConst33 = std::tan(std::max<float>(0.0f, std::min<float>(15812.153f / fConst0, 1.5676547f)));
		fConst34 = -0.25f - fConst33;
		fConst35 = fConst33 * std::min<float>(3.4028235e+38f, 1.0f / (fConst33 * (fConst33 + 0.25f) + 1.0f));
		fConst36 = -0.2f - fConst33;
		fConst37 = fConst33 * std::min<float>(3.4028235e+38f, 1.0f / (fConst33 * (fConst33 + 0.2f) + 1.0f));
		fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(25299.445f / fConst0, 1.5676547f)));
		fConst39 = -0.25f - fConst38;
		fConst40 = fConst38 * std::min<float>(3.4028235e+38f, 1.0f / (fConst38 * (fConst38 + 0.25f) + 1.0f));
		fConst41 = -0.2f - fConst38;
		fConst42 = fConst38 * std::min<float>(3.4028235e+38f, 1.0f / (fConst38 * (fConst38 + 0.2f) + 1.0f));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.7f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec3[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec12[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec13[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec11[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec15[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec16[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec19[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec20[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec18[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec22[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec23[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec26[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec27[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec25[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec29[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec30[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec33[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec34[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec32[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec36[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec37[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec40[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec41[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec39[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec43[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec44[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec47[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec48[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec46[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec50[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec51[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec54[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec55[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec53[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec57[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec58[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec61[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec62[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec60[l40] = 0.0f;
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
	virtual Fvo_whisper* clone() {
		return new Fvo_whisper();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Whisper", &fHslider0, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 7.0f * fSlow0;
		float fSlow2 = 0.5f * (1.0f - fSlow0);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			int iTemp0 = 1103515245 * (iRec3[1] + 12345);
			int iTemp1 = 1103515245 * (iTemp0 + 12345);
			int iTemp2 = 1103515245 * (iTemp1 + 12345);
			int iTemp3 = 1103515245 * (iTemp2 + 12345);
			int iTemp4 = 1103515245 * (iTemp3 + 12345);
			int iTemp5 = 1103515245 * (iTemp4 + 12345);
			int iTemp6 = 1103515245 * (iTemp5 + 12345);
			iRec3[0] = 1103515245 * (iTemp6 + 12345);
			int iRec4 = iTemp6;
			int iRec5 = iTemp5;
			int iRec6 = iTemp4;
			int iRec7 = iTemp3;
			int iRec8 = iTemp2;
			int iRec9 = iTemp1;
			int iRec10 = iTemp0;
			float fTemp7 = fRec0[1] + fConst3 * (4.656613e-10f * float(iRec4) + fConst2 * fRec0[1] - fRec1[1]);
			fRec0[0] = 2.0f * fTemp7 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fConst1 * fTemp7) - fRec1[1];
			float fRec2 = fTemp7;
			float fTemp8 = float(input0[i0]) + float(input1[i0]);
			float fTemp9 = 0.5f * fTemp8;
			float fTemp10 = fRec12[1] + fConst5 * (fTemp9 + fConst4 * fRec12[1] - fRec13[1]);
			fRec12[0] = 2.0f * fTemp10 - fRec12[1];
			fRec13[0] = 2.0f * (fRec13[1] + fConst1 * fTemp10) - fRec13[1];
			float fRec14 = fTemp10;
			float fTemp11 = std::fabs(fRec14);
			float fTemp12 = ((fTemp11 > fRec11[1]) ? fConst7 : fConst6);
			fRec11[0] = fTemp11 * (1.0f - fTemp12) + fRec11[1] * fTemp12;
			float fTemp13 = fRec15[1] + fConst10 * (4.656613e-10f * float(iRec3[0]) + fConst9 * fRec15[1] - fRec16[1]);
			fRec15[0] = 2.0f * fTemp13 - fRec15[1];
			fRec16[0] = 2.0f * (fRec16[1] + fConst8 * fTemp13) - fRec16[1];
			float fRec17 = fTemp13;
			float fTemp14 = fRec19[1] + fConst12 * (fTemp9 + fConst11 * fRec19[1] - fRec20[1]);
			fRec19[0] = 2.0f * fTemp14 - fRec19[1];
			fRec20[0] = 2.0f * (fRec20[1] + fConst8 * fTemp14) - fRec20[1];
			float fRec21 = fTemp14;
			float fTemp15 = std::fabs(fRec21);
			float fTemp16 = ((fTemp15 > fRec18[1]) ? fConst7 : fConst6);
			fRec18[0] = fTemp15 * (1.0f - fTemp16) + fRec18[1] * fTemp16;
			float fTemp17 = fRec22[1] + fConst15 * (4.656613e-10f * float(iRec5) + fConst14 * fRec22[1] - fRec23[1]);
			fRec22[0] = 2.0f * fTemp17 - fRec22[1];
			fRec23[0] = 2.0f * (fRec23[1] + fConst13 * fTemp17) - fRec23[1];
			float fRec24 = fTemp17;
			float fTemp18 = fRec26[1] + fConst17 * (fTemp9 + fConst16 * fRec26[1] - fRec27[1]);
			fRec26[0] = 2.0f * fTemp18 - fRec26[1];
			fRec27[0] = 2.0f * (fRec27[1] + fConst13 * fTemp18) - fRec27[1];
			float fRec28 = fTemp18;
			float fTemp19 = std::fabs(fRec28);
			float fTemp20 = ((fTemp19 > fRec25[1]) ? fConst7 : fConst6);
			fRec25[0] = fTemp19 * (1.0f - fTemp20) + fRec25[1] * fTemp20;
			float fTemp21 = fRec29[1] + fConst20 * (4.656613e-10f * float(iRec6) + fConst19 * fRec29[1] - fRec30[1]);
			fRec29[0] = 2.0f * fTemp21 - fRec29[1];
			fRec30[0] = 2.0f * (fRec30[1] + fConst18 * fTemp21) - fRec30[1];
			float fRec31 = fTemp21;
			float fTemp22 = fRec33[1] + fConst22 * (fTemp9 + fConst21 * fRec33[1] - fRec34[1]);
			fRec33[0] = 2.0f * fTemp22 - fRec33[1];
			fRec34[0] = 2.0f * (fRec34[1] + fConst18 * fTemp22) - fRec34[1];
			float fRec35 = fTemp22;
			float fTemp23 = std::fabs(fRec35);
			float fTemp24 = ((fTemp23 > fRec32[1]) ? fConst7 : fConst6);
			fRec32[0] = fTemp23 * (1.0f - fTemp24) + fRec32[1] * fTemp24;
			float fTemp25 = fRec36[1] + fConst25 * (4.656613e-10f * float(iRec7) + fConst24 * fRec36[1] - fRec37[1]);
			fRec36[0] = 2.0f * fTemp25 - fRec36[1];
			fRec37[0] = 2.0f * (fRec37[1] + fConst23 * fTemp25) - fRec37[1];
			float fRec38 = fTemp25;
			float fTemp26 = fRec40[1] + fConst27 * (fTemp9 + fConst26 * fRec40[1] - fRec41[1]);
			fRec40[0] = 2.0f * fTemp26 - fRec40[1];
			fRec41[0] = 2.0f * (fRec41[1] + fConst23 * fTemp26) - fRec41[1];
			float fRec42 = fTemp26;
			float fTemp27 = std::fabs(fRec42);
			float fTemp28 = ((fTemp27 > fRec39[1]) ? fConst7 : fConst6);
			fRec39[0] = fTemp27 * (1.0f - fTemp28) + fRec39[1] * fTemp28;
			float fTemp29 = fRec43[1] + fConst30 * (4.656613e-10f * float(iRec8) + fConst29 * fRec43[1] - fRec44[1]);
			fRec43[0] = 2.0f * fTemp29 - fRec43[1];
			fRec44[0] = 2.0f * (fRec44[1] + fConst28 * fTemp29) - fRec44[1];
			float fRec45 = fTemp29;
			float fTemp30 = fRec47[1] + fConst32 * (fTemp9 + fConst31 * fRec47[1] - fRec48[1]);
			fRec47[0] = 2.0f * fTemp30 - fRec47[1];
			fRec48[0] = 2.0f * (fRec48[1] + fConst28 * fTemp30) - fRec48[1];
			float fRec49 = fTemp30;
			float fTemp31 = std::fabs(fRec49);
			float fTemp32 = ((fTemp31 > fRec46[1]) ? fConst7 : fConst6);
			fRec46[0] = fTemp31 * (1.0f - fTemp32) + fRec46[1] * fTemp32;
			float fTemp33 = fRec50[1] + fConst35 * (4.656613e-10f * float(iRec9) + fConst34 * fRec50[1] - fRec51[1]);
			fRec50[0] = 2.0f * fTemp33 - fRec50[1];
			fRec51[0] = 2.0f * (fRec51[1] + fConst33 * fTemp33) - fRec51[1];
			float fRec52 = fTemp33;
			float fTemp34 = fRec54[1] + fConst37 * (fTemp9 + fConst36 * fRec54[1] - fRec55[1]);
			fRec54[0] = 2.0f * fTemp34 - fRec54[1];
			fRec55[0] = 2.0f * (fRec55[1] + fConst33 * fTemp34) - fRec55[1];
			float fRec56 = fTemp34;
			float fTemp35 = std::fabs(fRec56);
			float fTemp36 = ((fTemp35 > fRec53[1]) ? fConst7 : fConst6);
			fRec53[0] = fTemp35 * (1.0f - fTemp36) + fRec53[1] * fTemp36;
			float fTemp37 = fRec57[1] + fConst40 * (4.656613e-10f * float(iRec10) + fConst39 * fRec57[1] - fRec58[1]);
			fRec57[0] = 2.0f * fTemp37 - fRec57[1];
			fRec58[0] = 2.0f * (fRec58[1] + fConst38 * fTemp37) - fRec58[1];
			float fRec59 = fTemp37;
			float fTemp38 = fRec61[1] + fConst42 * (fTemp9 + fConst41 * fRec61[1] - fRec62[1]);
			fRec61[0] = 2.0f * fTemp38 - fRec61[1];
			fRec62[0] = 2.0f * (fRec62[1] + fConst38 * fTemp38) - fRec62[1];
			float fRec63 = fTemp38;
			float fTemp39 = std::fabs(fRec63);
			float fTemp40 = ((fTemp39 > fRec60[1]) ? fConst7 : fConst6);
			fRec60[0] = fTemp39 * (1.0f - fTemp40) + fRec60[1] * fTemp40;
			float fTemp41 = fSlow2 * fTemp8 + fSlow1 * (fRec60[0] * fRec59 + fRec53[0] * fRec52 + fRec46[0] * fRec45 + fRec39[0] * fRec38 + fRec32[0] * fRec31 + fRec25[0] * fRec24 + fRec18[0] * fRec17 + fRec11[0] * fRec2);
			output0[i0] = FAUSTFLOAT(fTemp41);
			output1[i0] = FAUSTFLOAT(fTemp41);
			iRec3[1] = iRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec11[1] = fRec11[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec18[1] = fRec18[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec25[1] = fRec25[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec32[1] = fRec32[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec40[1] = fRec40[0];
			fRec41[1] = fRec41[0];
			fRec39[1] = fRec39[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
			fRec47[1] = fRec47[0];
			fRec48[1] = fRec48[0];
			fRec46[1] = fRec46[0];
			fRec50[1] = fRec50[0];
			fRec51[1] = fRec51[0];
			fRec54[1] = fRec54[0];
			fRec55[1] = fRec55[0];
			fRec53[1] = fRec53[0];
			fRec57[1] = fRec57[0];
			fRec58[1] = fRec58[0];
			fRec61[1] = fRec61[0];
			fRec62[1] = fRec62[0];
			fRec60[1] = fRec60[0];
		}
	}
};
dsp* makeFvo_whisper()    { return new Fvo_whisper(); }

class Fvo_deess2 : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec5[2];
	float fRec6[2];
	float fRec1[2];
	float fRec2[2];
	float fConst2;
	float fConst3;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fRec9[2];
	float fRec10[2];
	float fRec17[2];
	float fRec18[2];
	float fRec13[2];
	float fRec14[2];
	float fRec12[2];
	float fRec21[2];
	float fRec22[2];
 public:
	Fvo_deess2() {}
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
		fConst3 = std::exp(-(1.25e+03f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5.2e+03f);
		fHslider1 = FAUSTFLOAT(36.0f);
		fHslider2 = FAUSTFLOAT(0.7f);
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
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec0[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec9[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec10[l6] = 0.0f;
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
			fRec12[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec21[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec22[l13] = 0.0f;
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
	virtual Fvo_deess2* clone() {
		return new Fvo_deess2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("From", &fHslider0, FAUSTFLOAT(5.2e+03f), FAUSTFLOAT(2.5e+03f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(6.5f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Catch", &fHslider1, FAUSTFLOAT(36.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Amount", &fHslider2, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow5 = float(fHslider1);
		float fSlow6 = 0.05f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - (fSlow1 * fRec5[1] + fRec6[1]);
			fRec5[0] = fRec5[1] + fSlow3 * fTemp1;
			float fTemp2 = fRec5[1] + fSlow2 * fTemp1;
			fRec6[0] = fRec6[1] + fSlow4 * fTemp2;
			float fRec7 = fTemp2;
			float fRec8 = fRec6[1] + fSlow0 * fTemp2;
			float fTemp3 = fRec8 + 1.4142135f * fRec7;
			float fTemp4 = fTemp0 - (fTemp3 + fSlow1 * fRec1[1] + fRec2[1]);
			fRec1[0] = fRec1[1] + fSlow3 * fTemp4;
			float fTemp5 = fRec1[1] + fSlow2 * fTemp4;
			fRec2[0] = fRec2[1] + fSlow4 * fTemp5;
			float fRec3 = fTemp5;
			float fRec4 = fRec2[1] + fSlow0 * fTemp5;
			float fTemp6 = fTemp0 - (1.4142135f * (fRec7 + fRec3) + fRec8 + fRec4);
			float fTemp7 = std::fabs(fTemp6);
			float fTemp8 = ((fTemp7 > fRec0[1]) ? fConst3 : fConst2);
			fRec0[0] = fTemp7 * (1.0f - fTemp8) + fRec0[1] * fTemp8;
			float fTemp9 = fRec8 - (fSlow1 * fRec9[1] + fRec10[1]);
			fRec9[0] = fRec9[1] + fSlow3 * fTemp9;
			float fTemp10 = fRec9[1] + fSlow2 * fTemp9;
			fRec10[0] = fRec10[1] + fSlow4 * fTemp10;
			float fRec11 = fRec10[1] + fSlow0 * fTemp10;
			output0[i0] = FAUSTFLOAT(fRec11 + fTemp6 * std::pow(1e+01f, -(fSlow6 * std::max<float>(0.0f, fSlow5 + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec0[0]))))));
			float fTemp11 = float(input1[i0]);
			float fTemp12 = fTemp11 - (fSlow1 * fRec17[1] + fRec18[1]);
			fRec17[0] = fRec17[1] + fSlow3 * fTemp12;
			float fTemp13 = fRec17[1] + fSlow2 * fTemp12;
			fRec18[0] = fRec18[1] + fSlow4 * fTemp13;
			float fRec19 = fTemp13;
			float fRec20 = fRec18[1] + fSlow0 * fTemp13;
			float fTemp14 = fRec20 + 1.4142135f * fRec19;
			float fTemp15 = fTemp11 - (fTemp14 + fSlow1 * fRec13[1] + fRec14[1]);
			fRec13[0] = fRec13[1] + fSlow3 * fTemp15;
			float fTemp16 = fRec13[1] + fSlow2 * fTemp15;
			fRec14[0] = fRec14[1] + fSlow4 * fTemp16;
			float fRec15 = fTemp16;
			float fRec16 = fRec14[1] + fSlow0 * fTemp16;
			float fTemp17 = fTemp11 - (1.4142135f * (fRec19 + fRec15) + fRec20 + fRec16);
			float fTemp18 = std::fabs(fTemp17);
			float fTemp19 = ((fTemp18 > fRec12[1]) ? fConst3 : fConst2);
			fRec12[0] = fTemp18 * (1.0f - fTemp19) + fRec12[1] * fTemp19;
			float fTemp20 = fRec20 - (fSlow1 * fRec21[1] + fRec22[1]);
			fRec21[0] = fRec21[1] + fSlow3 * fTemp20;
			float fTemp21 = fRec21[1] + fSlow2 * fTemp20;
			fRec22[0] = fRec22[1] + fSlow4 * fTemp21;
			float fRec23 = fRec22[1] + fSlow0 * fTemp21;
			output1[i0] = FAUSTFLOAT(fRec23 + fTemp17 * std::pow(1e+01f, -(fSlow6 * std::max<float>(0.0f, fSlow5 + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec12[0]))))));
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec12[1] = fRec12[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
		}
	}
};
dsp* makeFvo_deess2()    { return new Fvo_deess2(); }

static float Fvo_megaphone_faustpower2_f(float value) {
	return value * value;
}
static float Fvo_megaphone_faustpower4_f(float value) {
	return value * value * value * value;
}
class Fvo_megaphone : public dsp {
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
	float fRec9[2];
	float fRec10[2];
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
	int IOTA0;
	float fRec2[512];
	int iConst19;
	float fConst21;
	int iConst22;
	float fConst23;
	float fRec21[2];
	float fRec22[2];
	float fRec18[2];
	float fRec19[2];
	float fRec15[2];
	float fRec16[2];
	float fRec12[2];
	float fRec13[2];
	float fRec14[512];
 public:
	Fvo_megaphone() {}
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
		float fConst1 = std::max<float>(0.001f, std::min<float>(1.9e+03f, 0.499f * fConst0)) / fConst0;
		float fConst2 = fConst0 * std::sin(6.2831855f * fConst1);
		fConst3 = 3141.5928f / fConst2;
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
		fConst14 = 8854.211f / fConst2;
		float fConst15 = 0.5f * fConst0;
		int iConst16 = int(fConst15) + 1;
		float fConst17 = std::max<float>(0.0f, std::min<float>(0.0026f * fConst0, fConst15 + -2.0f));
		int iConst18 = int(std::min<float>(float(iConst16), fConst17));
		iConst19 = std::min<int>(iConst16, std::max<int>(0, iConst18 + 1));
		float fConst20 = std::floor(fConst17);
		fConst21 = fConst17 - fConst20;
		iConst22 = std::min<int>(iConst16, std::max<int>(0, iConst18));
		fConst23 = fConst20 + (1.0f - fConst17);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.2e+03f);
		fHslider1 = FAUSTFLOAT(4.8e+02f);
		fHslider2 = FAUSTFLOAT(22.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec9[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec10[l1] = 0.0f;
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
		IOTA0 = 0;
		for (int l8 = 0; l8 < 512; l8 = l8 + 1) {
			fRec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec21[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec22[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec18[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec19[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec15[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec16[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec12[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec13[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 512; l17 = l17 + 1) {
			fRec14[l17] = 0.0f;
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
	virtual Fvo_megaphone* clone() {
		return new Fvo_megaphone();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Low", &fHslider1, FAUSTFLOAT(4.8e+02f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(0.7f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("High", &fHslider0, FAUSTFLOAT(3.2e+03f), FAUSTFLOAT(1.8e+03f), FAUSTFLOAT(5e+03f), FAUSTFLOAT(3.2f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Shout", &fHslider2, FAUSTFLOAT(22.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(44.0f), FAUSTFLOAT(0.044f));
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
		float fSlow3 = Fvo_megaphone_faustpower2_f(fSlow2);
		float fSlow4 = std::max<float>(std::max<float>(0.0f, fSlow1 - fSlow3 / std::max<float>(fSlow1, 1.1754944e-38f)), 0.0005f * fSlow2);
		float fSlow5 = std::max<float>(1.1754944e-38f, std::max<float>(fSlow4, fSlow2));
		float fSlow6 = std::min<float>(1.0f, fSlow4 / fSlow5);
		float fSlow7 = Fvo_megaphone_faustpower2_f(fSlow6);
		float fSlow8 = 0.5f * fSlow7 + 4.0f * Fvo_megaphone_faustpower2_f(std::min<float>(1.0f, fSlow2 / fSlow5));
		int iSlow9 = -fSlow8 < 0.0f;
		float fSlow10 = std::max<float>(1.1754944e-38f, std::sqrt(0.5f * (std::sqrt(Fvo_megaphone_faustpower2_f(fSlow8) + 0.75f * Fvo_megaphone_faustpower4_f(fSlow6)) + std::fabs(-fSlow8))));
		float fSlow11 = 0.8660254f * fSlow7;
		float fSlow12 = ((iSlow9) ? 0.5f * (std::fabs(-fSlow11) / fSlow10) : fSlow10);
		float fSlow13 = ((iSlow9) ? ((-fSlow11 < 0.0f) ? -fSlow10 : fSlow10) : -(0.4330127f * (fSlow7 / fSlow10)));
		float fSlow14 = float((((fSlow6 * (0.8660254f * fSlow13 - 0.5f * fSlow12)) < 0.0f) ? -1 : 1));
		float fSlow15 = std::max<float>(1.1754944e-38f, fSlow5 * std::max<float>(1.1754944e-38f, std::sqrt(0.25f * (Fvo_megaphone_faustpower2_f(fSlow12 * fSlow14 - 0.5f * fSlow6) + Fvo_megaphone_faustpower2_f(0.8660254f * fSlow6 + fSlow13 * fSlow14)))));
		float fSlow16 = Fvo_megaphone_faustpower2_f(std::min<float>(1.0f, fSlow2 / fSlow15));
		float fSlow17 = fSlow15 * fSlow16;
		float fSlow18 = std::min<float>(3.4028235e+38f, fSlow4 / fSlow15);
		float fSlow19 = 1.0f * (fSlow18 / (fSlow16 + 1.0f));
		float fSlow20 = fSlow19 + fConst10 * fSlow17;
		float fSlow21 = fConst10 * fSlow17 * fSlow20 + 1.0f;
		float fSlow22 = fConst10 * fSlow15 + fSlow19;
		float fSlow23 = fConst10 * fSlow15 * fSlow22 + 1.0f;
		float fSlow24 = fSlow4 + fConst10 * fSlow3;
		float fSlow25 = std::max<float>(1.1754944e-38f, std::max<float>(fSlow2, fSlow4));
		float fSlow26 = 1.0f / fSlow25;
		float fSlow27 = fConst10 * fSlow24 + 1.0f;
		float fSlow28 = fSlow25 / fSlow27;
		float fSlow29 = fConst11 * fSlow28;
		float fSlow30 = fConst10 * fSlow28;
		float fSlow31 = fSlow3 / fSlow25;
		float fSlow32 = fConst11 * fSlow31;
		float fSlow33 = std::pow(1e+01f, 0.05f * float(fHslider2));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow26 * (fSlow4 * float(input0[i0]) - fSlow24 * fRec9[1]) - fRec10[1];
			fRec9[0] = fRec9[1] + fSlow29 * fTemp0;
			float fTemp1 = fRec9[1] + fSlow30 * fTemp0;
			fRec10[0] = fRec10[1] + fSlow32 * fTemp1;
			float fRec11 = fTemp1;
			float fTemp2 = fRec11 * fSlow18 - (fSlow22 * fRec6[1] + fRec7[1]);
			float fTemp3 = fSlow15 * fTemp2 / fSlow23;
			fRec6[0] = fRec6[1] + fConst11 * fTemp3;
			float fTemp4 = fRec6[1] + fConst10 * fTemp3;
			float fTemp5 = fSlow15 * fTemp4;
			fRec7[0] = fRec7[1] + fConst11 * fTemp5;
			float fRec8 = fRec7[1] + fConst10 * fTemp5;
			float fTemp6 = fRec8 * fSlow18 - (fSlow20 * fRec3[1] + fRec4[1]);
			float fTemp7 = fSlow17 * fTemp6 / fSlow21;
			fRec3[0] = fRec3[1] + fConst11 * fTemp7;
			float fTemp8 = fRec3[1] + fConst10 * fTemp7;
			float fTemp9 = fSlow17 * fTemp8;
			fRec4[0] = fRec4[1] + fConst11 * fTemp9;
			float fRec5 = fTemp6 / fSlow21;
			float fTemp10 = fSlow33 * fRec5;
			float fTemp11 = 1.0523957f * float((fTemp10 > 0.0f) - (fTemp10 < 0.0f)) * (1.0f - std::exp(-(3.0f * std::fabs(fTemp10)))) - fConst7 * (fConst7 * (fConst6 * fRec0[1] + fRec1[1]) + fConst3 * fRec0[1]);
			float fTemp12 = fRec0[1] + fConst13 * fTemp11;
			fRec0[0] = 2.0f * fTemp12 - fRec0[1];
			float fTemp13 = fRec1[1] + fConst6 * fTemp12;
			fRec1[0] = 2.0f * fTemp13 - fRec1[1];
			fRec2[IOTA0 & 511] = fConst12 * fTemp11 + fConst7 * (fConst7 * fTemp13 + fConst14 * fTemp12);
			output0[i0] = FAUSTFLOAT(0.5f * fRec2[IOTA0 & 511] + 0.2f * (fConst23 * fRec2[(IOTA0 - iConst22) & 511] + fConst21 * fRec2[(IOTA0 - iConst19) & 511]));
			float fTemp14 = fSlow26 * (fSlow4 * float(input1[i0]) - fSlow24 * fRec21[1]) - fRec22[1];
			fRec21[0] = fRec21[1] + fSlow29 * fTemp14;
			float fTemp15 = fRec21[1] + fSlow30 * fTemp14;
			fRec22[0] = fRec22[1] + fSlow32 * fTemp15;
			float fRec23 = fTemp15;
			float fTemp16 = fRec23 * fSlow18 - (fSlow22 * fRec18[1] + fRec19[1]);
			float fTemp17 = fSlow15 * fTemp16 / fSlow23;
			fRec18[0] = fRec18[1] + fConst11 * fTemp17;
			float fTemp18 = fRec18[1] + fConst10 * fTemp17;
			float fTemp19 = fSlow15 * fTemp18;
			fRec19[0] = fRec19[1] + fConst11 * fTemp19;
			float fRec20 = fRec19[1] + fConst10 * fTemp19;
			float fTemp20 = fRec20 * fSlow18 - (fSlow20 * fRec15[1] + fRec16[1]);
			float fTemp21 = fSlow17 * fTemp20 / fSlow21;
			fRec15[0] = fRec15[1] + fConst11 * fTemp21;
			float fTemp22 = fRec15[1] + fConst10 * fTemp21;
			float fTemp23 = fSlow17 * fTemp22;
			fRec16[0] = fRec16[1] + fConst11 * fTemp23;
			float fRec17 = fTemp20 / fSlow21;
			float fTemp24 = fSlow33 * fRec17;
			float fTemp25 = 1.0523957f * float((fTemp24 > 0.0f) - (fTemp24 < 0.0f)) * (1.0f - std::exp(-(3.0f * std::fabs(fTemp24)))) - fConst7 * (fConst7 * (fConst6 * fRec12[1] + fRec13[1]) + fConst3 * fRec12[1]);
			float fTemp26 = fRec12[1] + fConst13 * fTemp25;
			fRec12[0] = 2.0f * fTemp26 - fRec12[1];
			float fTemp27 = fRec13[1] + fConst6 * fTemp26;
			fRec13[0] = 2.0f * fTemp27 - fRec13[1];
			fRec14[IOTA0 & 511] = fConst12 * fTemp25 + fConst7 * (fConst7 * fTemp27 + fConst14 * fTemp26);
			output1[i0] = FAUSTFLOAT(0.5f * fRec14[IOTA0 & 511] + 0.2f * (fConst23 * fRec14[(IOTA0 - iConst22) & 511] + fConst21 * fRec14[(IOTA0 - iConst19) & 511]));
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			IOTA0 = IOTA0 + 1;
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
		}
	}
};
dsp* makeFvo_megaphone()    { return new Fvo_megaphone(); }

static float Fvo_robot_faustpower2_f(float value) {
	return value * value;
}
class Fvo_robot : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec3[2];
	int iRec4[2];
	float fVec1[2];
	float fConst2;
	int IOTA0;
	float fVec2[4096];
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst6;
	float fRec0[2];
	float fRec1[2];
	float fRec6[2];
	float fRec7[2];
	float fConst7;
	float fConst8;
	float fRec5[2];
	float fConst9;
	float fConst10;
	float fConst11;
	float fRec9[2];
	float fRec10[2];
	float fRec13[2];
	float fRec14[2];
	float fRec12[2];
	float fConst12;
	float fConst13;
	float fConst14;
	float fRec16[2];
	float fRec17[2];
	float fRec20[2];
	float fRec21[2];
	float fRec19[2];
	float fConst15;
	float fConst16;
	float fConst17;
	float fRec23[2];
	float fRec24[2];
	float fRec27[2];
	float fRec28[2];
	float fRec26[2];
	float fConst18;
	float fConst19;
	float fConst20;
	float fRec30[2];
	float fRec31[2];
	float fRec34[2];
	float fRec35[2];
	float fRec33[2];
	float fConst21;
	float fConst22;
	float fConst23;
	float fRec37[2];
	float fRec38[2];
	float fRec41[2];
	float fRec42[2];
	float fRec40[2];
	float fConst24;
	float fConst25;
	float fConst26;
	float fRec44[2];
	float fRec45[2];
	float fRec48[2];
	float fRec49[2];
	float fRec47[2];
	float fConst27;
	float fConst28;
	float fConst29;
	float fRec51[2];
	float fRec52[2];
	float fRec55[2];
	float fRec56[2];
	float fRec54[2];
	float fConst30;
	float fConst31;
	float fConst32;
	float fRec58[2];
	float fRec59[2];
	float fRec62[2];
	float fRec63[2];
	float fRec61[2];
	FAUSTFLOAT fHslider1;
	float fRec66[2];
	float fRec67[2];
	float fRec65[2];
	float fRec70[2];
	float fRec71[2];
	float fRec69[2];
	float fRec74[2];
	float fRec75[2];
	float fRec73[2];
	float fRec78[2];
	float fRec79[2];
	float fRec77[2];
	float fRec82[2];
	float fRec83[2];
	float fRec81[2];
	float fRec86[2];
	float fRec87[2];
	float fRec85[2];
	float fRec90[2];
	float fRec91[2];
	float fRec89[2];
	float fRec94[2];
	float fRec95[2];
	float fRec93[2];
	float fRec98[2];
	float fRec99[2];
	float fRec97[2];
 public:
	Fvo_robot() {}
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
		fConst2 = 0.25f * fConst0;
		fConst3 = 0.9f * fConst0;
		fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(16633.033f / fConst0, 1.5676547f)));
		fConst5 = -0.16666667f - fConst4;
		fConst6 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * (fConst4 + 0.16666667f) + 1.0f));
		fConst7 = std::exp(-(5e+01f / fConst0));
		fConst8 = std::exp(-(333.33334f / fConst0));
		fConst9 = std::tan(std::max<float>(0.0f, std::min<float>(11238.535f / fConst0, 1.5676547f)));
		fConst10 = -0.16666667f - fConst9;
		fConst11 = fConst9 * std::min<float>(3.4028235e+38f, 1.0f / (fConst9 * (fConst9 + 0.16666667f) + 1.0f));
		fConst12 = std::tan(std::max<float>(0.0f, std::min<float>(7593.605f / fConst0, 1.5676547f)));
		fConst13 = -0.16666667f - fConst12;
		fConst14 = fConst12 * std::min<float>(3.4028235e+38f, 1.0f / (fConst12 * (fConst12 + 0.16666667f) + 1.0f));
		fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(5130.814f / fConst0, 1.5676547f)));
		fConst16 = -0.16666667f - fConst15;
		fConst17 = fConst15 * std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst15 + 0.16666667f) + 1.0f));
		fConst18 = std::tan(std::max<float>(0.0f, std::min<float>(3466.7664f / fConst0, 1.5676547f)));
		fConst19 = -0.16666667f - fConst18;
		fConst20 = fConst18 * std::min<float>(3.4028235e+38f, 1.0f / (fConst18 * (fConst18 + 0.16666667f) + 1.0f));
		fConst21 = std::tan(std::max<float>(0.0f, std::min<float>(2342.4097f / fConst0, 1.5676547f)));
		fConst22 = -0.16666667f - fConst21;
		fConst23 = fConst21 * std::min<float>(3.4028235e+38f, 1.0f / (fConst21 * (fConst21 + 0.16666667f) + 1.0f));
		fConst24 = std::tan(std::max<float>(0.0f, std::min<float>(1582.7092f / fConst0, 1.5676547f)));
		fConst25 = -0.16666667f - fConst24;
		fConst26 = fConst24 * std::min<float>(3.4028235e+38f, 1.0f / (fConst24 * (fConst24 + 0.16666667f) + 1.0f));
		fConst27 = std::tan(std::max<float>(0.0f, std::min<float>(1069.3982f / fConst0, 1.5676547f)));
		fConst28 = -0.16666667f - fConst27;
		fConst29 = fConst27 * std::min<float>(3.4028235e+38f, 1.0f / (fConst27 * (fConst27 + 0.16666667f) + 1.0f));
		fConst30 = std::tan(std::max<float>(0.0f, std::min<float>(722.5663f / fConst0, 1.5676547f)));
		fConst31 = -0.16666667f - fConst30;
		fConst32 = fConst30 * std::min<float>(3.4028235e+38f, 1.0f / (fConst30 * (fConst30 + 0.16666667f) + 1.0f));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.1e+02f);
		fHslider1 = FAUSTFLOAT(0.85f);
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
		IOTA0 = 0;
		for (int l4 = 0; l4 < 4096; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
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
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec5[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec9[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec13[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec14[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec12[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec16[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec17[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec20[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec21[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec19[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec23[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec24[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec27[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec28[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec26[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec30[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec31[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec34[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec35[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec33[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec37[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec38[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec41[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec42[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec40[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec44[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec45[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec48[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec49[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec47[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec51[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec52[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec55[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec56[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec54[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec58[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec59[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec62[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec63[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec61[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec66[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec67[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec65[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec70[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec71[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec69[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec74[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec75[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec73[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec78[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec79[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec77[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec82[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec83[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec81[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec86[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec87[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec85[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec90[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec91[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec89[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec94[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec95[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fRec93[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec98[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec99[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec97[l76] = 0.0f;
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
	virtual Fvo_robot* clone() {
		return new Fvo_robot();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Robot", &fHslider1, FAUSTFLOAT(0.85f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Pitch", &fHslider0, FAUSTFLOAT(1.1e+02f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(4e+02f), FAUSTFLOAT(0.35f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::max<float>(float(fHslider0), 23.44895f);
		float fSlow1 = std::max<float>(2e+01f, std::fabs(fSlow0));
		float fSlow2 = fConst1 * fSlow1;
		float fSlow3 = 1.0737418e+09f * (fSlow2 - std::rint(fSlow2));
		float fSlow4 = std::floor(fSlow3);
		int iSlow5 = int(16777216.0f * (fSlow3 - fSlow4));
		int iSlow6 = int(fSlow4);
		float fSlow7 = fConst2 / fSlow1;
		float fSlow8 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst3 / fSlow0));
		int iSlow9 = int(fSlow8);
		int iSlow10 = iSlow9 + 1;
		float fSlow11 = std::floor(fSlow8);
		float fSlow12 = fSlow8 - fSlow11;
		float fSlow13 = fSlow11 + (1.0f - fSlow8);
		float fSlow14 = float(fHslider1);
		float fSlow15 = 6.0f * fSlow14;
		float fSlow16 = 1.0f - fSlow14;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow5 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow6 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = Fvo_robot_faustpower2_f(1.1920929e-07f * float(iRec3[0] >> 6) + -1.0f);
			fVec1[0] = fTemp2;
			float fTemp3 = fSlow7 * float(iVec0[1]) * (fTemp2 - fVec1[1]);
			fVec2[IOTA0 & 4095] = fTemp3;
			float fTemp4 = fSlow13 * fVec2[(IOTA0 - iSlow9) & 4095] + fSlow12 * fVec2[(IOTA0 - iSlow10) & 4095];
			float fTemp5 = fRec0[1] + fConst6 * (fTemp3 + fConst5 * fRec0[1] - (fTemp4 + fRec1[1]));
			fRec0[0] = 2.0f * fTemp5 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fConst4 * fTemp5) - fRec1[1];
			float fRec2 = fTemp5;
			float fTemp6 = float(input0[i0]);
			float fTemp7 = fRec6[1] + fConst6 * (fTemp6 + fConst5 * fRec6[1] - fRec7[1]);
			fRec6[0] = 2.0f * fTemp7 - fRec6[1];
			fRec7[0] = 2.0f * (fRec7[1] + fConst4 * fTemp7) - fRec7[1];
			float fRec8 = fTemp7;
			float fTemp8 = std::fabs(fRec8);
			float fTemp9 = ((fTemp8 > fRec5[1]) ? fConst8 : fConst7);
			fRec5[0] = fTemp8 * (1.0f - fTemp9) + fRec5[1] * fTemp9;
			float fTemp10 = fRec9[1] + fConst11 * (fTemp3 + fConst10 * fRec9[1] - (fTemp4 + fRec10[1]));
			fRec9[0] = 2.0f * fTemp10 - fRec9[1];
			fRec10[0] = 2.0f * (fRec10[1] + fConst9 * fTemp10) - fRec10[1];
			float fRec11 = fTemp10;
			float fTemp11 = fRec13[1] + fConst11 * (fTemp6 + fConst10 * fRec13[1] - fRec14[1]);
			fRec13[0] = 2.0f * fTemp11 - fRec13[1];
			fRec14[0] = 2.0f * (fRec14[1] + fConst9 * fTemp11) - fRec14[1];
			float fRec15 = fTemp11;
			float fTemp12 = std::fabs(fRec15);
			float fTemp13 = ((fTemp12 > fRec12[1]) ? fConst8 : fConst7);
			fRec12[0] = fTemp12 * (1.0f - fTemp13) + fRec12[1] * fTemp13;
			float fTemp14 = fRec16[1] + fConst14 * (fTemp3 + fConst13 * fRec16[1] - (fTemp4 + fRec17[1]));
			fRec16[0] = 2.0f * fTemp14 - fRec16[1];
			fRec17[0] = 2.0f * (fRec17[1] + fConst12 * fTemp14) - fRec17[1];
			float fRec18 = fTemp14;
			float fTemp15 = fRec20[1] + fConst14 * (fTemp6 + fConst13 * fRec20[1] - fRec21[1]);
			fRec20[0] = 2.0f * fTemp15 - fRec20[1];
			fRec21[0] = 2.0f * (fRec21[1] + fConst12 * fTemp15) - fRec21[1];
			float fRec22 = fTemp15;
			float fTemp16 = std::fabs(fRec22);
			float fTemp17 = ((fTemp16 > fRec19[1]) ? fConst8 : fConst7);
			fRec19[0] = fTemp16 * (1.0f - fTemp17) + fRec19[1] * fTemp17;
			float fTemp18 = fRec23[1] + fConst17 * (fTemp3 + fConst16 * fRec23[1] - (fTemp4 + fRec24[1]));
			fRec23[0] = 2.0f * fTemp18 - fRec23[1];
			fRec24[0] = 2.0f * (fRec24[1] + fConst15 * fTemp18) - fRec24[1];
			float fRec25 = fTemp18;
			float fTemp19 = fRec27[1] + fConst17 * (fTemp6 + fConst16 * fRec27[1] - fRec28[1]);
			fRec27[0] = 2.0f * fTemp19 - fRec27[1];
			fRec28[0] = 2.0f * (fRec28[1] + fConst15 * fTemp19) - fRec28[1];
			float fRec29 = fTemp19;
			float fTemp20 = std::fabs(fRec29);
			float fTemp21 = ((fTemp20 > fRec26[1]) ? fConst8 : fConst7);
			fRec26[0] = fTemp20 * (1.0f - fTemp21) + fRec26[1] * fTemp21;
			float fTemp22 = fRec30[1] + fConst20 * (fTemp3 + fConst19 * fRec30[1] - (fTemp4 + fRec31[1]));
			fRec30[0] = 2.0f * fTemp22 - fRec30[1];
			fRec31[0] = 2.0f * (fRec31[1] + fConst18 * fTemp22) - fRec31[1];
			float fRec32 = fTemp22;
			float fTemp23 = fRec34[1] + fConst20 * (fTemp6 + fConst19 * fRec34[1] - fRec35[1]);
			fRec34[0] = 2.0f * fTemp23 - fRec34[1];
			fRec35[0] = 2.0f * (fRec35[1] + fConst18 * fTemp23) - fRec35[1];
			float fRec36 = fTemp23;
			float fTemp24 = std::fabs(fRec36);
			float fTemp25 = ((fTemp24 > fRec33[1]) ? fConst8 : fConst7);
			fRec33[0] = fTemp24 * (1.0f - fTemp25) + fRec33[1] * fTemp25;
			float fTemp26 = fRec37[1] + fConst23 * (fTemp3 + fConst22 * fRec37[1] - (fTemp4 + fRec38[1]));
			fRec37[0] = 2.0f * fTemp26 - fRec37[1];
			fRec38[0] = 2.0f * (fRec38[1] + fConst21 * fTemp26) - fRec38[1];
			float fRec39 = fTemp26;
			float fTemp27 = fRec41[1] + fConst23 * (fTemp6 + fConst22 * fRec41[1] - fRec42[1]);
			fRec41[0] = 2.0f * fTemp27 - fRec41[1];
			fRec42[0] = 2.0f * (fRec42[1] + fConst21 * fTemp27) - fRec42[1];
			float fRec43 = fTemp27;
			float fTemp28 = std::fabs(fRec43);
			float fTemp29 = ((fTemp28 > fRec40[1]) ? fConst8 : fConst7);
			fRec40[0] = fTemp28 * (1.0f - fTemp29) + fRec40[1] * fTemp29;
			float fTemp30 = fRec44[1] + fConst26 * (fTemp3 + fConst25 * fRec44[1] - (fTemp4 + fRec45[1]));
			fRec44[0] = 2.0f * fTemp30 - fRec44[1];
			fRec45[0] = 2.0f * (fRec45[1] + fConst24 * fTemp30) - fRec45[1];
			float fRec46 = fTemp30;
			float fTemp31 = fRec48[1] + fConst26 * (fTemp6 + fConst25 * fRec48[1] - fRec49[1]);
			fRec48[0] = 2.0f * fTemp31 - fRec48[1];
			fRec49[0] = 2.0f * (fRec49[1] + fConst24 * fTemp31) - fRec49[1];
			float fRec50 = fTemp31;
			float fTemp32 = std::fabs(fRec50);
			float fTemp33 = ((fTemp32 > fRec47[1]) ? fConst8 : fConst7);
			fRec47[0] = fTemp32 * (1.0f - fTemp33) + fRec47[1] * fTemp33;
			float fTemp34 = fRec51[1] + fConst29 * (fTemp3 + fConst28 * fRec51[1] - (fTemp4 + fRec52[1]));
			fRec51[0] = 2.0f * fTemp34 - fRec51[1];
			fRec52[0] = 2.0f * (fRec52[1] + fConst27 * fTemp34) - fRec52[1];
			float fRec53 = fTemp34;
			float fTemp35 = fRec55[1] + fConst29 * (fTemp6 + fConst28 * fRec55[1] - fRec56[1]);
			fRec55[0] = 2.0f * fTemp35 - fRec55[1];
			fRec56[0] = 2.0f * (fRec56[1] + fConst27 * fTemp35) - fRec56[1];
			float fRec57 = fTemp35;
			float fTemp36 = std::fabs(fRec57);
			float fTemp37 = ((fTemp36 > fRec54[1]) ? fConst8 : fConst7);
			fRec54[0] = fTemp36 * (1.0f - fTemp37) + fRec54[1] * fTemp37;
			float fTemp38 = fRec58[1] + fConst32 * (fTemp3 + fConst31 * fRec58[1] - (fTemp4 + fRec59[1]));
			fRec58[0] = 2.0f * fTemp38 - fRec58[1];
			fRec59[0] = 2.0f * (fRec59[1] + fConst30 * fTemp38) - fRec59[1];
			float fRec60 = fTemp38;
			float fTemp39 = fRec62[1] + fConst32 * (fTemp6 + fConst31 * fRec62[1] - fRec63[1]);
			fRec62[0] = 2.0f * fTemp39 - fRec62[1];
			fRec63[0] = 2.0f * (fRec63[1] + fConst30 * fTemp39) - fRec63[1];
			float fRec64 = fTemp39;
			float fTemp40 = std::fabs(fRec64);
			float fTemp41 = ((fTemp40 > fRec61[1]) ? fConst8 : fConst7);
			fRec61[0] = fTemp40 * (1.0f - fTemp41) + fRec61[1] * fTemp41;
			output0[i0] = FAUSTFLOAT(fSlow16 * fTemp6 + fSlow15 * (fRec61[0] * fRec60 + fRec54[0] * fRec53 + fRec47[0] * fRec46 + fRec40[0] * fRec39 + fRec33[0] * fRec32 + fRec26[0] * fRec25 + fRec19[0] * fRec18 + fRec12[0] * fRec11 + fRec5[0] * fRec2));
			float fTemp42 = float(input1[i0]);
			float fTemp43 = fRec66[1] + fConst6 * (fTemp42 + fConst5 * fRec66[1] - fRec67[1]);
			fRec66[0] = 2.0f * fTemp43 - fRec66[1];
			fRec67[0] = 2.0f * (fRec67[1] + fConst4 * fTemp43) - fRec67[1];
			float fRec68 = fTemp43;
			float fTemp44 = std::fabs(fRec68);
			float fTemp45 = ((fTemp44 > fRec65[1]) ? fConst8 : fConst7);
			fRec65[0] = fTemp44 * (1.0f - fTemp45) + fRec65[1] * fTemp45;
			float fTemp46 = fRec70[1] + fConst11 * (fTemp42 + fConst10 * fRec70[1] - fRec71[1]);
			fRec70[0] = 2.0f * fTemp46 - fRec70[1];
			fRec71[0] = 2.0f * (fRec71[1] + fConst9 * fTemp46) - fRec71[1];
			float fRec72 = fTemp46;
			float fTemp47 = std::fabs(fRec72);
			float fTemp48 = ((fTemp47 > fRec69[1]) ? fConst8 : fConst7);
			fRec69[0] = fTemp47 * (1.0f - fTemp48) + fRec69[1] * fTemp48;
			float fTemp49 = fRec74[1] + fConst14 * (fTemp42 + fConst13 * fRec74[1] - fRec75[1]);
			fRec74[0] = 2.0f * fTemp49 - fRec74[1];
			fRec75[0] = 2.0f * (fRec75[1] + fConst12 * fTemp49) - fRec75[1];
			float fRec76 = fTemp49;
			float fTemp50 = std::fabs(fRec76);
			float fTemp51 = ((fTemp50 > fRec73[1]) ? fConst8 : fConst7);
			fRec73[0] = fTemp50 * (1.0f - fTemp51) + fRec73[1] * fTemp51;
			float fTemp52 = fRec78[1] + fConst17 * (fTemp42 + fConst16 * fRec78[1] - fRec79[1]);
			fRec78[0] = 2.0f * fTemp52 - fRec78[1];
			fRec79[0] = 2.0f * (fRec79[1] + fConst15 * fTemp52) - fRec79[1];
			float fRec80 = fTemp52;
			float fTemp53 = std::fabs(fRec80);
			float fTemp54 = ((fTemp53 > fRec77[1]) ? fConst8 : fConst7);
			fRec77[0] = fTemp53 * (1.0f - fTemp54) + fRec77[1] * fTemp54;
			float fTemp55 = fRec82[1] + fConst20 * (fTemp42 + fConst19 * fRec82[1] - fRec83[1]);
			fRec82[0] = 2.0f * fTemp55 - fRec82[1];
			fRec83[0] = 2.0f * (fRec83[1] + fConst18 * fTemp55) - fRec83[1];
			float fRec84 = fTemp55;
			float fTemp56 = std::fabs(fRec84);
			float fTemp57 = ((fTemp56 > fRec81[1]) ? fConst8 : fConst7);
			fRec81[0] = fTemp56 * (1.0f - fTemp57) + fRec81[1] * fTemp57;
			float fTemp58 = fRec86[1] + fConst23 * (fTemp42 + fConst22 * fRec86[1] - fRec87[1]);
			fRec86[0] = 2.0f * fTemp58 - fRec86[1];
			fRec87[0] = 2.0f * (fRec87[1] + fConst21 * fTemp58) - fRec87[1];
			float fRec88 = fTemp58;
			float fTemp59 = std::fabs(fRec88);
			float fTemp60 = ((fTemp59 > fRec85[1]) ? fConst8 : fConst7);
			fRec85[0] = fTemp59 * (1.0f - fTemp60) + fRec85[1] * fTemp60;
			float fTemp61 = fRec90[1] + fConst26 * (fTemp42 + fConst25 * fRec90[1] - fRec91[1]);
			fRec90[0] = 2.0f * fTemp61 - fRec90[1];
			fRec91[0] = 2.0f * (fRec91[1] + fConst24 * fTemp61) - fRec91[1];
			float fRec92 = fTemp61;
			float fTemp62 = std::fabs(fRec92);
			float fTemp63 = ((fTemp62 > fRec89[1]) ? fConst8 : fConst7);
			fRec89[0] = fTemp62 * (1.0f - fTemp63) + fRec89[1] * fTemp63;
			float fTemp64 = fRec94[1] + fConst29 * (fTemp42 + fConst28 * fRec94[1] - fRec95[1]);
			fRec94[0] = 2.0f * fTemp64 - fRec94[1];
			fRec95[0] = 2.0f * (fRec95[1] + fConst27 * fTemp64) - fRec95[1];
			float fRec96 = fTemp64;
			float fTemp65 = std::fabs(fRec96);
			float fTemp66 = ((fTemp65 > fRec93[1]) ? fConst8 : fConst7);
			fRec93[0] = fTemp65 * (1.0f - fTemp66) + fRec93[1] * fTemp66;
			float fTemp67 = fRec98[1] + fConst32 * (fTemp42 + fConst31 * fRec98[1] - fRec99[1]);
			fRec98[0] = 2.0f * fTemp67 - fRec98[1];
			fRec99[0] = 2.0f * (fRec99[1] + fConst30 * fTemp67) - fRec99[1];
			float fRec100 = fTemp67;
			float fTemp68 = std::fabs(fRec100);
			float fTemp69 = ((fTemp68 > fRec97[1]) ? fConst8 : fConst7);
			fRec97[0] = fTemp68 * (1.0f - fTemp69) + fRec97[1] * fTemp69;
			output1[i0] = FAUSTFLOAT(fSlow16 * fTemp42 + fSlow15 * (fRec60 * fRec97[0] + fRec53 * fRec93[0] + fRec46 * fRec89[0] + fRec39 * fRec85[0] + fRec32 * fRec81[0] + fRec25 * fRec77[0] + fRec18 * fRec73[0] + fRec11 * fRec69[0] + fRec2 * fRec65[0]));
			iVec0[1] = iVec0[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec1[1] = fVec1[0];
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec5[1] = fRec5[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec12[1] = fRec12[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec19[1] = fRec19[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec33[1] = fRec33[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec41[1] = fRec41[0];
			fRec42[1] = fRec42[0];
			fRec40[1] = fRec40[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
			fRec48[1] = fRec48[0];
			fRec49[1] = fRec49[0];
			fRec47[1] = fRec47[0];
			fRec51[1] = fRec51[0];
			fRec52[1] = fRec52[0];
			fRec55[1] = fRec55[0];
			fRec56[1] = fRec56[0];
			fRec54[1] = fRec54[0];
			fRec58[1] = fRec58[0];
			fRec59[1] = fRec59[0];
			fRec62[1] = fRec62[0];
			fRec63[1] = fRec63[0];
			fRec61[1] = fRec61[0];
			fRec66[1] = fRec66[0];
			fRec67[1] = fRec67[0];
			fRec65[1] = fRec65[0];
			fRec70[1] = fRec70[0];
			fRec71[1] = fRec71[0];
			fRec69[1] = fRec69[0];
			fRec74[1] = fRec74[0];
			fRec75[1] = fRec75[0];
			fRec73[1] = fRec73[0];
			fRec78[1] = fRec78[0];
			fRec79[1] = fRec79[0];
			fRec77[1] = fRec77[0];
			fRec82[1] = fRec82[0];
			fRec83[1] = fRec83[0];
			fRec81[1] = fRec81[0];
			fRec86[1] = fRec86[0];
			fRec87[1] = fRec87[0];
			fRec85[1] = fRec85[0];
			fRec90[1] = fRec90[0];
			fRec91[1] = fRec91[0];
			fRec89[1] = fRec89[0];
			fRec94[1] = fRec94[0];
			fRec95[1] = fRec95[0];
			fRec93[1] = fRec93[0];
			fRec98[1] = fRec98[0];
			fRec99[1] = fRec99[0];
			fRec97[1] = fRec97[0];
		}
	}
};
dsp* makeFvo_robot()    { return new Fvo_robot(); }

class Fvo_choirize : public dsp {
 private:
	int iVec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	float fConst4;
	float fConst5;
	float fRec4[2];
	float fRec5[2];
	int iRec6[2];
	float fRec3[2];
	float fConst6;
	float fConst7;
	float fRec0[2];
	float fConst8;
	float fRec1[2];
	FAUSTFLOAT fHslider0;
	float fConst10;
	int IOTA0;
	float fVec1[131072];
	int iConst11;
	float fConst12;
	float fConst13;
	float fConst14;
	float fConst16;
	float fConst17;
	float fRec11[2];
	float fRec12[2];
	float fRec10[2];
	float fConst18;
	float fConst19;
	float fRec7[2];
	float fConst20;
	float fRec8[2];
	float fConst21;
	float fConst22;
	float fConst24;
	float fConst25;
	float fRec17[2];
	float fRec18[2];
	float fRec16[2];
	float fConst26;
	float fConst27;
	float fRec13[2];
	float fConst28;
	float fRec14[2];
	float fConst29;
	float fConst30;
	float fConst32;
	float fConst33;
	float fRec23[2];
	float fRec24[2];
	float fRec22[2];
	float fConst34;
	float fConst35;
	float fRec19[2];
	float fConst36;
	float fRec20[2];
	FAUSTFLOAT fHslider1;
	float fConst37;
	float fConst38;
	float fConst40;
	float fConst41;
	float fRec29[2];
	float fRec30[2];
	float fRec28[2];
	float fConst42;
	float fConst43;
	float fRec25[2];
	float fConst44;
	float fRec26[2];
	float fConst45;
	float fConst46;
	float fConst48;
	float fConst49;
	float fRec35[2];
	float fRec36[2];
	float fRec34[2];
	float fConst50;
	float fConst51;
	float fRec31[2];
	float fConst52;
	float fRec32[2];
	float fConst53;
	float fConst54;
	float fConst56;
	float fConst57;
	float fRec41[2];
	float fRec42[2];
	float fRec40[2];
	float fConst58;
	float fConst59;
	float fRec37[2];
	float fConst60;
	float fRec38[2];
	float fConst61;
	float fConst62;
	float fConst64;
	float fConst65;
	float fRec47[2];
	float fRec48[2];
	float fRec46[2];
	float fConst66;
	float fConst67;
	float fRec43[2];
	float fConst68;
	float fRec44[2];
 public:
	Fvo_choirize() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(3.8013272f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 1.4142135f;
		float fConst3 = 7.6026545f / fConst0;
		fConst4 = std::cos(fConst3);
		fConst5 = std::sin(fConst3);
		fConst6 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst7 = 2.0f * fConst6;
		fConst8 = 2.0f * fConst1;
		float fConst9 = 0.5f * fConst0;
		fConst10 = fConst9 + -2.0f;
		iConst11 = int(fConst9) + 1;
		fConst12 = float(iConst11);
		fConst13 = std::tan(std::max<float>(0.0f, std::min<float>(2.8274333f / fConst0, 1.5676547f)));
		fConst14 = fConst13 + 1.4142135f;
		float fConst15 = 5.6548667f / fConst0;
		fConst16 = std::cos(fConst15);
		fConst17 = std::sin(fConst15);
		fConst18 = fConst13 * std::min<float>(3.4028235e+38f, 1.0f / (fConst13 * fConst14 + 1.0f));
		fConst19 = 2.0f * fConst18;
		fConst20 = 2.0f * fConst13;
		fConst21 = std::tan(std::max<float>(0.0f, std::min<float>(4.775221f / fConst0, 1.5676547f)));
		fConst22 = fConst21 + 1.4142135f;
		float fConst23 = 9.550442f / fConst0;
		fConst24 = std::cos(fConst23);
		fConst25 = std::sin(fConst23);
		fConst26 = fConst21 * std::min<float>(3.4028235e+38f, 1.0f / (fConst21 * fConst22 + 1.0f));
		fConst27 = 2.0f * fConst26;
		fConst28 = 2.0f * fConst21;
		fConst29 = std::tan(std::max<float>(0.0f, std::min<float>(5.7491145f / fConst0, 1.5676547f)));
		fConst30 = fConst29 + 1.4142135f;
		float fConst31 = 11.498229f / fConst0;
		fConst32 = std::cos(fConst31);
		fConst33 = std::sin(fConst31);
		fConst34 = fConst29 * std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fConst30 + 1.0f));
		fConst35 = 2.0f * fConst34;
		fConst36 = 2.0f * fConst29;
		fConst37 = std::tan(std::max<float>(0.0f, std::min<float>(4.3353977f / fConst0, 1.5676547f)));
		fConst38 = fConst37 + 1.4142135f;
		float fConst39 = 8.670795f / fConst0;
		fConst40 = std::cos(fConst39);
		fConst41 = std::sin(fConst39);
		fConst42 = fConst37 * std::min<float>(3.4028235e+38f, 1.0f / (fConst37 * fConst38 + 1.0f));
		fConst43 = 2.0f * fConst42;
		fConst44 = 2.0f * fConst37;
		fConst45 = std::tan(std::max<float>(0.0f, std::min<float>(3.361504f / fConst0, 1.5676547f)));
		fConst46 = fConst45 + 1.4142135f;
		float fConst47 = 6.723008f / fConst0;
		fConst48 = std::cos(fConst47);
		fConst49 = std::sin(fConst47);
		fConst50 = fConst45 * std::min<float>(3.4028235e+38f, 1.0f / (fConst45 * fConst46 + 1.0f));
		fConst51 = 2.0f * fConst50;
		fConst52 = 2.0f * fConst45;
		fConst53 = std::tan(std::max<float>(0.0f, std::min<float>(5.3092914f / fConst0, 1.5676547f)));
		fConst54 = fConst53 + 1.4142135f;
		float fConst55 = 10.618583f / fConst0;
		fConst56 = std::cos(fConst55);
		fConst57 = std::sin(fConst55);
		fConst58 = fConst53 * std::min<float>(3.4028235e+38f, 1.0f / (fConst53 * fConst54 + 1.0f));
		fConst59 = 2.0f * fConst58;
		fConst60 = 2.0f * fConst53;
		fConst61 = std::tan(std::max<float>(0.0f, std::min<float>(6.2831855f / fConst0, 1.5676547f)));
		fConst62 = fConst61 + 1.4142135f;
		float fConst63 = 12.566371f / fConst0;
		fConst64 = std::cos(fConst63);
		fConst65 = std::sin(fConst63);
		fConst66 = fConst61 * std::min<float>(3.4028235e+38f, 1.0f / (fConst61 * fConst62 + 1.0f));
		fConst67 = 2.0f * fConst66;
		fConst68 = 2.0f * fConst61;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(0.6f);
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
			iRec6[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec0[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec1[l6] = 0.0f;
		}
		IOTA0 = 0;
		for (int l7 = 0; l7 < 131072; l7 = l7 + 1) {
			fVec1[l7] = 0.0f;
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
			fRec17[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec18[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec16[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec13[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec14[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec23[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec24[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec22[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec19[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec20[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec29[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec30[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec28[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec25[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec26[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec35[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec36[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec34[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec31[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec32[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec41[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec42[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec40[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec37[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec38[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec47[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec48[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec46[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec43[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec44[l42] = 0.0f;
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
	virtual Fvo_choirize* clone() {
		return new Fvo_choirize();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Unruly", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Choir", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = 0.0035f * float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = 0.3f * fSlow1;
		float fSlow3 = 0.5f * (1.0f - fSlow1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fRec4[0] = fConst5 * fRec5[1] + fConst4 * fRec4[1];
			float fTemp0 = float(1 - iVec0[1]);
			fRec5[0] = fTemp0 + fConst4 * fRec5[1] - fConst5 * fRec4[1];
			iRec6[0] = 1103515245 * iRec6[1] + 12345;
			float fTemp1 = 4.656613e-10f * float(iRec6[0]);
			fRec3[0] = (((fRec4[1] <= 0.0f) & (fRec4[0] > 0.0f)) ? fTemp1 : fRec3[1]);
			float fTemp2 = fRec3[0] - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst7 * fTemp2;
			float fTemp3 = fRec0[1] + fConst6 * fTemp2;
			fRec1[0] = fRec1[1] + fConst8 * fTemp3;
			float fRec2 = fRec1[1] + fConst1 * fTemp3;
			float fTemp4 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow0 * fRec2 + 0.019f), fConst10));
			float fTemp5 = std::floor(fTemp4);
			float fTemp6 = float(input0[i0]) + float(input1[i0]);
			fVec1[IOTA0 & 131071] = fTemp6;
			int iTemp7 = int(std::min<float>(fConst12, fTemp4));
			fRec11[0] = fConst17 * fRec12[1] + fConst16 * fRec11[1];
			fRec12[0] = fTemp0 + fConst16 * fRec12[1] - fConst17 * fRec11[1];
			fRec10[0] = (((fRec11[1] <= 0.0f) & (fRec11[0] > 0.0f)) ? fTemp1 : fRec10[1]);
			float fTemp8 = fRec10[0] - (fConst14 * fRec7[1] + fRec8[1]);
			fRec7[0] = fRec7[1] + fConst19 * fTemp8;
			float fTemp9 = fRec7[1] + fConst18 * fTemp8;
			fRec8[0] = fRec8[1] + fConst20 * fTemp9;
			float fRec9 = fRec8[1] + fConst13 * fTemp9;
			float fTemp10 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow0 * fRec9 + 0.012f), fConst10));
			int iTemp11 = int(std::min<float>(fConst12, fTemp10));
			float fTemp12 = std::floor(fTemp10);
			fRec17[0] = fConst25 * fRec18[1] + fConst24 * fRec17[1];
			fRec18[0] = fTemp0 + fConst24 * fRec18[1] - fConst25 * fRec17[1];
			fRec16[0] = (((fRec17[1] <= 0.0f) & (fRec17[0] > 0.0f)) ? fTemp1 : fRec16[1]);
			float fTemp13 = fRec16[0] - (fConst22 * fRec13[1] + fRec14[1]);
			fRec13[0] = fRec13[1] + fConst27 * fTemp13;
			float fTemp14 = fRec13[1] + fConst26 * fTemp13;
			fRec14[0] = fRec14[1] + fConst28 * fTemp14;
			float fRec15 = fRec14[1] + fConst21 * fTemp14;
			float fTemp15 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow0 * fRec15 + 0.026f), fConst10));
			float fTemp16 = std::floor(fTemp15);
			int iTemp17 = int(std::min<float>(fConst12, fTemp15));
			fRec23[0] = fConst33 * fRec24[1] + fConst32 * fRec23[1];
			fRec24[0] = fTemp0 + fConst32 * fRec24[1] - fConst33 * fRec23[1];
			fRec22[0] = (((fRec23[1] <= 0.0f) & (fRec23[0] > 0.0f)) ? fTemp1 : fRec22[1]);
			float fTemp18 = fRec22[0] - (fConst30 * fRec19[1] + fRec20[1]);
			fRec19[0] = fRec19[1] + fConst35 * fTemp18;
			float fTemp19 = fRec19[1] + fConst34 * fTemp18;
			fRec20[0] = fRec20[1] + fConst36 * fTemp19;
			float fRec21 = fRec20[1] + fConst29 * fTemp19;
			float fTemp20 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow0 * fRec21 + 0.033f), fConst10));
			float fTemp21 = std::floor(fTemp20);
			int iTemp22 = int(std::min<float>(fConst12, fTemp20));
			float fTemp23 = fSlow3 * fTemp6;
			output0[i0] = FAUSTFLOAT(fTemp23 + fSlow2 * ((fTemp20 - fTemp21) * fVec1[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp22 + 1))) & 131071] + fVec1[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp22))) & 131071] * (fTemp21 + (1.0f - fTemp20)) + (fTemp15 - fTemp16) * fVec1[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp17 + 1))) & 131071] + fVec1[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp17))) & 131071] * (fTemp16 + (1.0f - fTemp15)) + (fTemp4 - fTemp5) * fVec1[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp7 + 1))) & 131071] + fVec1[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp11))) & 131071] * (fTemp12 + (1.0f - fTemp10)) + (fTemp10 - fTemp12) * fVec1[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp11 + 1))) & 131071] + fVec1[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp7))) & 131071] * (fTemp5 + (1.0f - fTemp4))));
			fRec29[0] = fConst41 * fRec30[1] + fConst40 * fRec29[1];
			fRec30[0] = fTemp0 + fConst40 * fRec30[1] - fConst41 * fRec29[1];
			fRec28[0] = (((fRec29[1] <= 0.0f) & (fRec29[0] > 0.0f)) ? fTemp1 : fRec28[1]);
			float fTemp24 = fRec28[0] - (fConst38 * fRec25[1] + fRec26[1]);
			fRec25[0] = fRec25[1] + fConst43 * fTemp24;
			float fTemp25 = fRec25[1] + fConst42 * fTemp24;
			fRec26[0] = fRec26[1] + fConst44 * fTemp25;
			float fRec27 = fRec26[1] + fConst37 * fTemp25;
			float fTemp26 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow0 * fRec27 + 0.022f), fConst10));
			float fTemp27 = std::floor(fTemp26);
			int iTemp28 = int(std::min<float>(fConst12, fTemp26));
			fRec35[0] = fConst49 * fRec36[1] + fConst48 * fRec35[1];
			fRec36[0] = fTemp0 + fConst48 * fRec36[1] - fConst49 * fRec35[1];
			fRec34[0] = (((fRec35[1] <= 0.0f) & (fRec35[0] > 0.0f)) ? fTemp1 : fRec34[1]);
			float fTemp29 = fRec34[0] - (fConst46 * fRec31[1] + fRec32[1]);
			fRec31[0] = fRec31[1] + fConst51 * fTemp29;
			float fTemp30 = fRec31[1] + fConst50 * fTemp29;
			fRec32[0] = fRec32[1] + fConst52 * fTemp30;
			float fRec33 = fRec32[1] + fConst45 * fTemp30;
			float fTemp31 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow0 * fRec33 + 0.015f), fConst10));
			int iTemp32 = int(std::min<float>(fConst12, fTemp31));
			float fTemp33 = std::floor(fTemp31);
			fRec41[0] = fConst57 * fRec42[1] + fConst56 * fRec41[1];
			fRec42[0] = fTemp0 + fConst56 * fRec42[1] - fConst57 * fRec41[1];
			fRec40[0] = (((fRec41[1] <= 0.0f) & (fRec41[0] > 0.0f)) ? fTemp1 : fRec40[1]);
			float fTemp34 = fRec40[0] - (fConst54 * fRec37[1] + fRec38[1]);
			fRec37[0] = fRec37[1] + fConst59 * fTemp34;
			float fTemp35 = fRec37[1] + fConst58 * fTemp34;
			fRec38[0] = fRec38[1] + fConst60 * fTemp35;
			float fRec39 = fRec38[1] + fConst53 * fTemp35;
			float fTemp36 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow0 * fRec39 + 0.029f), fConst10));
			float fTemp37 = std::floor(fTemp36);
			int iTemp38 = int(std::min<float>(fConst12, fTemp36));
			fRec47[0] = fConst65 * fRec48[1] + fConst64 * fRec47[1];
			fRec48[0] = fTemp0 + fConst64 * fRec48[1] - fConst65 * fRec47[1];
			fRec46[0] = (((fRec47[1] <= 0.0f) & (fRec47[0] > 0.0f)) ? fTemp1 : fRec46[1]);
			float fTemp39 = fRec46[0] - (fConst62 * fRec43[1] + fRec44[1]);
			fRec43[0] = fRec43[1] + fConst67 * fTemp39;
			float fTemp40 = fRec43[1] + fConst66 * fTemp39;
			fRec44[0] = fRec44[1] + fConst68 * fTemp40;
			float fRec45 = fRec44[1] + fConst61 * fTemp40;
			float fTemp41 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow0 * fRec45 + 0.036f), fConst10));
			float fTemp42 = std::floor(fTemp41);
			int iTemp43 = int(std::min<float>(fConst12, fTemp41));
			output1[i0] = FAUSTFLOAT(fTemp23 + fSlow2 * ((fTemp41 - fTemp42) * fVec1[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp43 + 1))) & 131071] + fVec1[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp43))) & 131071] * (fTemp42 + (1.0f - fTemp41)) + (fTemp36 - fTemp37) * fVec1[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp38 + 1))) & 131071] + fVec1[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp38))) & 131071] * (fTemp37 + (1.0f - fTemp36)) + (fTemp26 - fTemp27) * fVec1[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp28 + 1))) & 131071] + fVec1[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp32))) & 131071] * (fTemp33 + (1.0f - fTemp31)) + (fTemp31 - fTemp33) * fVec1[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp32 + 1))) & 131071] + fVec1[(IOTA0 - std::min<int>(iConst11, std::max<int>(0, iTemp28))) & 131071] * (fTemp27 + (1.0f - fTemp26))));
			iVec0[1] = iVec0[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			iRec6[1] = iRec6[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			IOTA0 = IOTA0 + 1;
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec10[1] = fRec10[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec16[1] = fRec16[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec22[1] = fRec22[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec28[1] = fRec28[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec34[1] = fRec34[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec41[1] = fRec41[0];
			fRec42[1] = fRec42[0];
			fRec40[1] = fRec40[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec47[1] = fRec47[0];
			fRec48[1] = fRec48[0];
			fRec46[1] = fRec46[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
		}
	}
};
dsp* makeFvo_choirize()    { return new Fvo_choirize(); }

static float Fvo_throwecho_faustpower2_f(float value) {
	return value * value;
}
class Fvo_throwecho : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	float fRec1[2];
	int iVec0[2];
	float fRec2[2];
	float fConst7;
	float fConst8;
	int IOTA0;
	FAUSTFLOAT fHslider1;
	float fConst10;
	float fConst12;
	float fRec3[2];
	float fConst13;
	float fConst14;
	float fRec4[2];
	FAUSTFLOAT fHslider2;
	float fRec0[131072];
	FAUSTFLOAT fHslider3;
	float fRec7[2];
	int iVec1[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	float fRec6[131072];
 public:
	Fvo_throwecho() {}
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
		fConst1 = std::exp(-(11.111111f / fConst0));
		fConst2 = std::exp(-(2.5e+02f / fConst0));
		float fConst3 = fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(10995.574f / fConst0, 1.5676547f)));
		float fConst4 = 2.0f * fConst3;
		float fConst5 = std::sqrt(2.0f * fConst3 * std::min<float>(fConst4, 2.0f * fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(942.4778f / fConst0, 1.5676547f)))));
		float fConst6 = Fvo_throwecho_faustpower2_f(fConst5);
		fConst7 = std::max<float>(std::max<float>(0.0f, fConst4 - fConst6 / std::max<float>(fConst4, 1.1754944e-38f)), 0.0005f * fConst5);
		fConst8 = fConst7 + 0.5f * (fConst6 / fConst0);
		float fConst9 = std::max<float>(1.1754944e-38f, std::max<float>(fConst5, fConst7));
		fConst10 = 1.0f / fConst9;
		float fConst11 = 0.5f * (fConst8 / fConst0) + 1.0f;
		fConst12 = fConst9 / (fConst0 * fConst11);
		fConst13 = 0.5f * fConst12;
		fConst14 = fConst6 / (fConst0 * fConst9);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(0.375f);
		fHslider2 = FAUSTFLOAT(0.55f);
		fHslider3 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec0[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec2[l2] = 0.0f;
		}
		IOTA0 = 0;
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec4[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 131072; l5 = l5 + 1) {
			fRec0[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec7[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iVec1[l7] = 0;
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
		for (int l11 = 0; l11 < 131072; l11 = l11 + 1) {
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
	virtual Fvo_throwecho* clone() {
		return new Fvo_throwecho();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Louder than", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.00088f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider1, FAUSTFLOAT(0.375f), FAUSTFLOAT(0.06f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.00114f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider2, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Throw", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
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
			float fTemp0 = float(input0[i0]);
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec1[1]) ? fConst2 : fConst1);
			fRec1[0] = fTemp1 * (1.0f - fTemp2) + fRec1[1] * fTemp2;
			int iTemp3 = fRec1[0] > fSlow0;
			iVec0[0] = iTemp3;
			fRec2[0] = 0.997f * (fRec2[1] + std::min<float>(3.4028235e+38f, float(iVec0[1] - iTemp3)));
			float fTemp4 = fConst10 * (fConst7 * (fSlow9 * fRec0[(IOTA0 - iSlow8) & 131071] + fSlow6 * fRec0[(IOTA0 - iSlow4) & 131071]) - fConst8 * fRec3[1]) - fRec4[1];
			fRec3[0] = fRec3[1] + fConst12 * fTemp4;
			float fTemp5 = fRec3[1] + fConst13 * fTemp4;
			fRec4[0] = fRec4[1] + fConst14 * fTemp5;
			float fRec5 = fTemp5;
			fRec0[IOTA0 & 131071] = fSlow10 * fRec5 + fTemp0 * (fRec2[0] + float(iTemp3));
			output0[i0] = FAUSTFLOAT(fTemp0 + fSlow11 * (fSlow9 * fRec0[(IOTA0 - iSlow7) & 131071] + fSlow6 * fRec0[(IOTA0 - iSlow3) & 131071]));
			float fTemp6 = float(input1[i0]);
			float fTemp7 = std::fabs(fTemp6);
			float fTemp8 = ((fTemp7 > fRec7[1]) ? fConst2 : fConst1);
			fRec7[0] = fTemp7 * (1.0f - fTemp8) + fRec7[1] * fTemp8;
			int iTemp9 = fRec7[0] > fSlow0;
			iVec1[0] = iTemp9;
			fRec8[0] = 0.997f * (fRec8[1] + std::min<float>(3.4028235e+38f, float(iVec1[1] - iTemp9)));
			float fTemp10 = fConst10 * (fConst7 * (fSlow9 * fRec6[(IOTA0 - iSlow8) & 131071] + fSlow6 * fRec6[(IOTA0 - iSlow4) & 131071]) - fConst8 * fRec9[1]) - fRec10[1];
			fRec9[0] = fRec9[1] + fConst12 * fTemp10;
			float fTemp11 = fRec9[1] + fConst13 * fTemp10;
			fRec10[0] = fRec10[1] + fConst14 * fTemp11;
			float fRec11 = fTemp11;
			fRec6[IOTA0 & 131071] = fSlow10 * fRec11 + fTemp6 * (fRec8[0] + float(iTemp9));
			output1[i0] = FAUSTFLOAT(fTemp6 + fSlow11 * (fSlow9 * fRec6[(IOTA0 - iSlow7) & 131071] + fSlow6 * fRec6[(IOTA0 - iSlow3) & 131071]));
			fRec1[1] = fRec1[0];
			iVec0[1] = iVec0[0];
			fRec2[1] = fRec2[0];
			IOTA0 = IOTA0 + 1;
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec7[1] = fRec7[0];
			iVec1[1] = iVec1[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
		}
	}
};
dsp* makeFvo_throwecho()    { return new Fvo_throwecho(); }

class Fvo_radio2 : public dsp {
 private:
	int fSampleRate;
	float fConst4;
	float fConst7;
	float fConst8;
	FAUSTFLOAT fHslider0;
	float fConst10;
	float fConst11;
	float fConst12;
	float fConst13;
	float fConst14;
	float fConst15;
	float fRec9[2];
	float fConst16;
	float fRec10[2];
	float fRec6[2];
	float fRec7[2];
	float fConst17;
	float fConst18;
	float fRec3[2];
	float fRec4[2];
	float fConst19;
	float fConst21;
	float fConst22;
	float fConst23;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	float fRec13[2];
	float fConst24;
	float fConst25;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	float fRec24[2];
	float fRec25[2];
	float fRec21[2];
	float fRec22[2];
	float fRec18[2];
	float fRec19[2];
	float fRec16[2];
	float fRec28[2];
	float fRec15[2];
 public:
	Fvo_radio2() {}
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
		float fConst1 = 0.499f * fConst0;
		float fConst2 = std::max<float>(0.001f, std::min<float>(4.2e+02f, fConst1)) / fConst0;
		float fConst3 = fConst0 * std::sin(6.2831855f * fConst2);
		fConst4 = 2662.5706f / fConst3;
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst2, 1.5676547f)));
		float fConst6 = std::max<float>(std::fabs(fConst4), 1.0f);
		fConst7 = fConst6 * fConst5;
		fConst8 = 1.0f / fConst6;
		float fConst9 = std::max<float>(0.001f, std::min<float>(1.2e+02f, fConst1)) / fConst0;
		fConst10 = 565.4867f / (fConst0 * std::sin(6.2831855f * fConst9));
		fConst11 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst9, 1.5676547f)));
		fConst12 = std::tan(std::max<float>(0.0f, std::min<float>(219.91148f / fConst0, 1.5676547f)));
		fConst13 = fConst12 + 1.4142135f;
		fConst14 = fConst12 * std::min<float>(3.4028235e+38f, 1.0f / (fConst12 * fConst13 + 1.0f));
		fConst15 = 2.0f * fConst14;
		fConst16 = 2.0f * fConst12;
		fConst17 = std::min<float>(3.4028235e+38f, 1.0f / (fConst5 * (fConst4 + fConst5) + 1.0f));
		fConst18 = fConst7 * fConst17;
		fConst19 = 1884.9556f / fConst3;
		float fConst20 = std::tan(std::max<float>(0.0f, std::min<float>(17278.76f / fConst0, 1.5676547f)));
		fConst21 = std::min<float>(3.4028235e+38f, 1.0f / (fConst20 + 1.0f));
		fConst22 = fConst20 * fConst21;
		fConst23 = 2.0f * fConst22;
		fConst24 = std::exp(-(6.6666665f / fConst0));
		fConst25 = std::exp(-(2.5e+02f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5.0f);
		fHslider1 = FAUSTFLOAT(5.0f);
		fHslider2 = FAUSTFLOAT(28.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec9[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec10[l1] = 0.0f;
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
			fRec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec13[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec0[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec24[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec25[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec21[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec22[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec18[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec19[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec16[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec28[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec15[l17] = 0.0f;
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
	virtual Fvo_radio2* clone() {
		return new Fvo_radio2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Chest", &fHslider0, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Crisp", &fHslider1, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Hold", &fHslider2, FAUSTFLOAT(28.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.044f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = fConst10 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0));
		float fSlow3 = ((iSlow1) ? fConst10 : fSlow2);
		float fSlow4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst11 * (fConst11 + fSlow3) + 1.0f));
		float fSlow5 = std::max<float>(std::fabs(fSlow3), 1.0f);
		float fSlow6 = ((iSlow1) ? fSlow2 : fConst10);
		float fSlow7 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow8 = float(fHslider2);
		float fSlow9 = fSlow5 * fSlow4;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - (fConst13 * fRec9[1] + fRec10[1]);
			fRec9[0] = fRec9[1] + fConst15 * fTemp1;
			float fTemp2 = fRec9[1] + fConst14 * fTemp1;
			fRec10[0] = fRec10[1] + fConst16 * fTemp2;
			float fRec11 = fTemp2;
			float fRec12 = fRec10[1] + fConst12 * fTemp2;
			float fTemp3 = fTemp0 - (fRec12 + 1.4142135f * fRec11 + (fSlow3 * fRec6[1] + (fConst11 * fSlow5 * fRec6[1] + fRec7[1]) / fSlow5) / fSlow5);
			float fTemp4 = fRec6[1] + fConst11 * fSlow5 * fTemp3 * fSlow4;
			fRec6[0] = 2.0f * fTemp4 - fRec6[1];
			float fTemp5 = fRec7[1] + fConst11 * fSlow5 * fTemp4;
			fRec7[0] = 2.0f * fTemp5 - fRec7[1];
			float fRec8 = fTemp3 * fSlow4 + (fTemp4 * fSlow6 + fTemp5 / fSlow5) / fSlow5;
			float fTemp6 = fRec8 - fConst8 * (fConst8 * (fConst7 * fRec3[1] + fRec4[1]) + fConst4 * fRec3[1]);
			float fTemp7 = fRec3[1] + fConst18 * fTemp6;
			fRec3[0] = 2.0f * fTemp7 - fRec3[1];
			float fTemp8 = fRec4[1] + fConst7 * fTemp7;
			fRec4[0] = 2.0f * fTemp8 - fRec4[1];
			float fRec5 = fConst17 * fTemp6 + fConst8 * (fConst8 * fTemp8 + fConst19 * fTemp7);
			float fTemp9 = fRec5 - fRec1[1];
			fRec1[0] = fRec1[1] + fConst23 * fTemp9;
			float fRec2 = fConst21 * fTemp9;
			float fTemp10 = fRec5 - fRec13[1];
			fRec13[0] = fRec13[1] + fConst23 * fTemp10;
			float fRec14 = fRec13[1] + fConst22 * fTemp10;
			float fTemp11 = fRec14 + fSlow7 * fRec2;
			float fTemp12 = std::fabs(fTemp11);
			float fTemp13 = ((fTemp12 > fRec0[1]) ? fConst25 : fConst24);
			fRec0[0] = fTemp12 * (1.0f - fTemp13) + fRec0[1] * fTemp13;
			output0[i0] = FAUSTFLOAT(2.4f * fTemp11 * std::pow(1e+01f, -0.035f * std::max<float>(0.0f, fSlow8 + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec0[0])))));
			float fTemp14 = float(input1[i0]);
			float fTemp15 = fTemp14 - (fConst13 * fRec24[1] + fRec25[1]);
			fRec24[0] = fRec24[1] + fConst15 * fTemp15;
			float fTemp16 = fRec24[1] + fConst14 * fTemp15;
			fRec25[0] = fRec25[1] + fConst16 * fTemp16;
			float fRec26 = fTemp16;
			float fRec27 = fRec25[1] + fConst12 * fTemp16;
			float fTemp17 = fTemp14 - (fRec27 + 1.4142135f * fRec26 + (fSlow3 * fRec21[1] + (fConst11 * fSlow5 * fRec21[1] + fRec22[1]) / fSlow5) / fSlow5);
			float fTemp18 = fRec21[1] + fConst11 * fSlow9 * fTemp17;
			fRec21[0] = 2.0f * fTemp18 - fRec21[1];
			float fTemp19 = fRec22[1] + fConst11 * fSlow5 * fTemp18;
			fRec22[0] = 2.0f * fTemp19 - fRec22[1];
			float fRec23 = fSlow4 * fTemp17 + (fSlow6 * fTemp18 + fTemp19 / fSlow5) / fSlow5;
			float fTemp20 = fRec23 - fConst8 * (fConst8 * (fConst7 * fRec18[1] + fRec19[1]) + fConst4 * fRec18[1]);
			float fTemp21 = fRec18[1] + fConst18 * fTemp20;
			fRec18[0] = 2.0f * fTemp21 - fRec18[1];
			float fTemp22 = fRec19[1] + fConst7 * fTemp21;
			fRec19[0] = 2.0f * fTemp22 - fRec19[1];
			float fRec20 = fConst17 * fTemp20 + fConst8 * (fConst8 * fTemp22 + fConst19 * fTemp21);
			float fTemp23 = fRec20 - fRec16[1];
			fRec16[0] = fRec16[1] + fConst23 * fTemp23;
			float fRec17 = fConst21 * fTemp23;
			float fTemp24 = fRec20 - fRec28[1];
			fRec28[0] = fRec28[1] + fConst23 * fTemp24;
			float fRec29 = fRec28[1] + fConst22 * fTemp24;
			float fTemp25 = fRec29 + fSlow7 * fRec17;
			float fTemp26 = std::fabs(fTemp25);
			float fTemp27 = ((fTemp26 > fRec15[1]) ? fConst25 : fConst24);
			fRec15[0] = fTemp26 * (1.0f - fTemp27) + fRec15[1] * fTemp27;
			output1[i0] = FAUSTFLOAT(2.4f * fTemp25 * std::pow(1e+01f, -0.035f * std::max<float>(0.0f, fSlow8 + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec15[0])))));
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec1[1] = fRec1[0];
			fRec13[1] = fRec13[0];
			fRec0[1] = fRec0[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec16[1] = fRec16[0];
			fRec28[1] = fRec28[0];
			fRec15[1] = fRec15[0];
		}
	}
};
dsp* makeFvo_radio2()    { return new Fvo_radio2(); }

class Fvo_gender : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	float fConst2;
	float fRec1[2];
	int IOTA0;
	float fVec0[131072];
	float fVec1[131072];
	FAUSTFLOAT fHslider1;
	float fVec2[131072];
	float fVec3[131072];
 public:
	Fvo_gender() {}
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
		fHslider0 = FAUSTFLOAT(4.0f);
		fHslider1 = FAUSTFLOAT(0.9f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		IOTA0 = 0;
		for (int l2 = 0; l2 < 131072; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 131072; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 131072; l5 = l5 + 1) {
			fVec3[l5] = 0.0f;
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
	virtual Fvo_gender* clone() {
		return new Fvo_gender();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "st");
		ui_interface->addHorizontalSlider("Size", &fHslider0, FAUSTFLOAT(4.0f), FAUSTFLOAT(-1e+01f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.02f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Amount", &fHslider1, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = 0.083333336f * float(fHslider0);
		float fSlow1 = std::pow(2.0f, -fSlow0);
		float fSlow2 = std::pow(2.0f, fSlow0);
		float fSlow3 = float(fHslider1);
		float fSlow4 = 1.0f - fSlow3;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = std::fmod(fConst1 + (fRec0[1] + 1.0f - fSlow1), fConst1);
			float fTemp0 = std::min<float>(fConst2 * fRec0[0], 1.0f);
			float fTemp1 = 1.0f - fTemp0;
			fRec1[0] = std::fmod(fConst1 + (fRec1[1] + 1.0f - fSlow2), fConst1);
			float fTemp2 = std::min<float>(fConst2 * fRec1[0], 1.0f);
			float fTemp3 = 1.0f - fTemp2;
			float fTemp4 = float(input0[i0]);
			fVec0[IOTA0 & 131071] = fTemp4;
			float fTemp5 = std::max<float>(0.0f, fConst1 + fRec1[0]);
			int iTemp6 = int(std::min<float>(65537.0f, fTemp5));
			int iTemp7 = std::min<int>(65537, std::max<int>(0, iTemp6 + 1));
			float fTemp8 = std::floor(fTemp5);
			float fTemp9 = fTemp5 - fTemp8;
			float fTemp10 = fTemp8 + (1.0f - fTemp5);
			int iTemp11 = std::min<int>(65537, std::max<int>(0, iTemp6));
			float fTemp12 = std::max<float>(0.0f, fRec1[0]);
			int iTemp13 = int(std::min<float>(65537.0f, fTemp12));
			int iTemp14 = std::min<int>(65537, std::max<int>(0, iTemp13 + 1));
			float fTemp15 = std::floor(fTemp12);
			float fTemp16 = fTemp12 - fTemp15;
			float fTemp17 = fTemp15 + (1.0f - fTemp12);
			int iTemp18 = std::min<int>(65537, std::max<int>(0, iTemp13));
			float fTemp19 = (fVec0[(IOTA0 - iTemp18) & 131071] * fTemp17 + fTemp16 * fVec0[(IOTA0 - iTemp14) & 131071]) * fTemp2 + (fVec0[(IOTA0 - iTemp11) & 131071] * fTemp10 + fTemp9 * fVec0[(IOTA0 - iTemp7) & 131071]) * fTemp3;
			fVec1[IOTA0 & 131071] = fTemp19;
			float fTemp20 = std::max<float>(0.0f, fConst1 + fRec0[0]);
			int iTemp21 = int(std::min<float>(65537.0f, fTemp20));
			int iTemp22 = std::min<int>(65537, std::max<int>(0, iTemp21 + 1));
			float fTemp23 = std::floor(fTemp20);
			float fTemp24 = fTemp20 - fTemp23;
			float fTemp25 = fTemp23 + (1.0f - fTemp20);
			int iTemp26 = std::min<int>(65537, std::max<int>(0, iTemp21));
			float fTemp27 = std::max<float>(0.0f, fRec0[0]);
			int iTemp28 = int(std::min<float>(65537.0f, fTemp27));
			int iTemp29 = std::min<int>(65537, std::max<int>(0, iTemp28 + 1));
			float fTemp30 = std::floor(fTemp27);
			float fTemp31 = fTemp27 - fTemp30;
			float fTemp32 = fTemp30 + (1.0f - fTemp27);
			int iTemp33 = std::min<int>(65537, std::max<int>(0, iTemp28));
			output0[i0] = FAUSTFLOAT(fSlow4 * fTemp4 + fSlow3 * ((fVec1[(IOTA0 - iTemp33) & 131071] * fTemp32 + fTemp31 * fVec1[(IOTA0 - iTemp29) & 131071]) * fTemp0 + (fVec1[(IOTA0 - iTemp26) & 131071] * fTemp25 + fTemp24 * fVec1[(IOTA0 - iTemp22) & 131071]) * fTemp1));
			float fTemp34 = float(input1[i0]);
			fVec2[IOTA0 & 131071] = fTemp34;
			float fTemp35 = fTemp2 * (fVec2[(IOTA0 - iTemp18) & 131071] * fTemp17 + fTemp16 * fVec2[(IOTA0 - iTemp14) & 131071]) + fTemp3 * (fTemp10 * fVec2[(IOTA0 - iTemp11) & 131071] + fTemp9 * fVec2[(IOTA0 - iTemp7) & 131071]);
			fVec3[IOTA0 & 131071] = fTemp35;
			output1[i0] = FAUSTFLOAT(fSlow4 * fTemp34 + fSlow3 * (fTemp0 * (fTemp32 * fVec3[(IOTA0 - iTemp33) & 131071] + fTemp31 * fVec3[(IOTA0 - iTemp29) & 131071]) + fTemp1 * (fTemp25 * fVec3[(IOTA0 - iTemp26) & 131071] + fTemp24 * fVec3[(IOTA0 - iTemp22) & 131071])));
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFvo_gender()    { return new Fvo_gender(); }

static float Fvo_lofiverse_faustpower2_f(float value) {
	return value * value;
}
static float Fvo_lofiverse_faustpower4_f(float value) {
	return value * value * value * value;
}
class Fvo_lofiverse : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst6;
	float fConst7;
	float fRec7[2];
	float fRec8[2];
	float fRec4[2];
	float fRec5[2];
	float fConst8;
	float fConst9;
	float fRec3[2];
	FAUSTFLOAT fHslider1;
	float fConst10;
	float fConst11;
	float fRec0[2];
	float fConst12;
	float fRec1[2];
	int IOTA0;
	float fRec2[2048];
	int iConst19;
	float fConst21;
	int iConst22;
	float fConst23;
	int iConst26;
	float fConst28;
	int iConst29;
	float fConst30;
	FAUSTFLOAT fHslider2;
	float fRec17[2];
	float fRec18[2];
	float fRec14[2];
	float fRec15[2];
	float fRec13[2];
	float fRec10[2];
	float fRec11[2];
	float fRec12[2048];
 public:
	Fvo_lofiverse() {}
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
		fConst4 = 2.0f * fConst0;
		fConst5 = 2.0f * fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(691.1504f / fConst0, 1.5676547f)));
		fConst6 = 0.5f / fConst0;
		fConst7 = 1.0f / fConst0;
		fConst8 = std::exp(-(3.3333333f / fConst0));
		fConst9 = std::exp(-(1e+02f / fConst0));
		fConst10 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst11 = 2.0f * fConst10;
		fConst12 = 2.0f * fConst1;
		float fConst13 = 0.5f * fConst0;
		int iConst14 = int(fConst13) + 1;
		float fConst15 = float(iConst14);
		float fConst16 = fConst13 + -2.0f;
		float fConst17 = std::max<float>(0.0f, std::min<float>(0.0067f * fConst0, fConst16));
		int iConst18 = int(std::min<float>(fConst15, fConst17));
		iConst19 = std::min<int>(iConst14, std::max<int>(0, iConst18 + 1));
		float fConst20 = std::floor(fConst17);
		fConst21 = fConst17 - fConst20;
		iConst22 = std::min<int>(iConst14, std::max<int>(0, iConst18));
		fConst23 = fConst20 + (1.0f - fConst17);
		float fConst24 = std::max<float>(0.0f, std::min<float>(0.0041f * fConst0, fConst16));
		int iConst25 = int(std::min<float>(fConst15, fConst24));
		iConst26 = std::min<int>(iConst14, std::max<int>(0, iConst25 + 1));
		float fConst27 = std::floor(fConst24);
		fConst28 = fConst24 - fConst27;
		iConst29 = std::min<int>(iConst14, std::max<int>(0, iConst25));
		fConst30 = fConst27 + (1.0f - fConst24);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5.5e+03f);
		fHslider1 = FAUSTFLOAT(0.25f);
		fHslider2 = FAUSTFLOAT(0.35f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec7[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec8[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec4[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec5[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec0[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec1[l6] = 0.0f;
		}
		IOTA0 = 0;
		for (int l7 = 0; l7 < 2048; l7 = l7 + 1) {
			fRec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec17[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec18[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec14[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec15[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec13[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec10[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec11[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2048; l15 = l15 + 1) {
			fRec12[l15] = 0.0f;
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
	virtual Fvo_lofiverse* clone() {
		return new Fvo_lofiverse();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Top", &fHslider0, FAUSTFLOAT(5.5e+03f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(7.0f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Auto level", &fHslider1, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.00055f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Car", &fHslider2, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fConst4 * fSlow0;
		float fSlow2 = std::sqrt(fConst4 * fSlow0 * std::min<float>(fSlow1, fConst5));
		float fSlow3 = std::max<float>(std::max<float>(0.0f, fSlow1 - Fvo_lofiverse_faustpower2_f(fSlow2) / std::max<float>(fSlow1, 1.1754944e-38f)), 0.0005f * fSlow2);
		float fSlow4 = std::max<float>(1.1754944e-38f, std::max<float>(fSlow3, fSlow2));
		float fSlow5 = std::min<float>(1.0f, fSlow3 / fSlow4);
		float fSlow6 = Fvo_lofiverse_faustpower2_f(fSlow5);
		float fSlow7 = 2.220446e-16f * fSlow6 + 4.0f * Fvo_lofiverse_faustpower2_f(std::min<float>(1.0f, fSlow2 / fSlow4));
		int iSlow8 = -fSlow7 < 0.0f;
		float fSlow9 = std::max<float>(1.1754944e-38f, std::sqrt(0.5f * (std::sqrt(Fvo_lofiverse_faustpower2_f(fSlow7) + Fvo_lofiverse_faustpower4_f(fSlow5)) + std::fabs(-fSlow7))));
		float fSlow10 = ((iSlow8) ? 0.5f * (std::fabs(-fSlow6) / fSlow9) : fSlow9);
		float fSlow11 = ((iSlow8) ? ((-fSlow6 < 0.0f) ? -fSlow9 : fSlow9) : -(0.5f * (fSlow6 / fSlow9)));
		float fSlow12 = float((((fSlow5 * (0.70710677f * fSlow11 - 0.70710677f * fSlow10)) < 0.0f) ? -1 : 1));
		float fSlow13 = std::max<float>(1.1754944e-38f, fSlow4 * std::max<float>(1.1754944e-38f, std::sqrt(0.25f * (Fvo_lofiverse_faustpower2_f(fSlow10 * fSlow12 - 0.70710677f * fSlow5) + Fvo_lofiverse_faustpower2_f(0.70710677f * fSlow5 + fSlow11 * fSlow12)))));
		float fSlow14 = Fvo_lofiverse_faustpower2_f(std::min<float>(1.0f, fSlow2 / fSlow13));
		float fSlow15 = fSlow13 * fSlow14;
		float fSlow16 = std::min<float>(3.4028235e+38f, fSlow3 / fSlow13);
		float fSlow17 = 1.4142135f * (fSlow16 / (fSlow14 + 1.0f));
		float fSlow18 = fSlow17 + fConst6 * fSlow15;
		float fSlow19 = fConst6 * fSlow15 * fSlow18 + 1.0f;
		float fSlow20 = fConst6 * fSlow13 + fSlow17;
		float fSlow21 = fConst6 * fSlow13 * fSlow20 + 1.0f;
		float fSlow22 = float(fHslider1);
		float fSlow23 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) * fSlow16 - (fSlow20 * fRec7[1] + fRec8[1]);
			float fTemp1 = fSlow13 * fTemp0 / fSlow21;
			fRec7[0] = fRec7[1] + fConst7 * fTemp1;
			float fTemp2 = fRec7[1] + fConst6 * fTemp1;
			float fTemp3 = fSlow13 * fTemp2;
			fRec8[0] = fRec8[1] + fConst7 * fTemp3;
			float fRec9 = fRec8[1] + fConst6 * fTemp3;
			float fTemp4 = fRec9 * fSlow16 - (fSlow18 * fRec4[1] + fRec5[1]);
			float fTemp5 = fSlow15 * fTemp4 / fSlow19;
			fRec4[0] = fRec4[1] + fConst7 * fTemp5;
			float fTemp6 = fRec4[1] + fConst6 * fTemp5;
			float fTemp7 = fSlow15 * fTemp6;
			fRec5[0] = fRec5[1] + fConst7 * fTemp7;
			float fRec6 = fTemp4 / fSlow19;
			float fTemp8 = std::fabs(fRec6);
			float fTemp9 = ((fTemp8 > fRec3[1]) ? fConst9 : fConst8);
			fRec3[0] = fTemp8 * (1.0f - fTemp9) + fRec3[1] * fTemp9;
			float fTemp10 = 0.00390625f * std::floor(256.0f * fRec6 * std::min<float>(6.0f, fSlow22 / (fRec3[0] + 0.02f)) + 0.5f);
			float fTemp11 = fTemp10 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst11 * fTemp11;
			float fTemp12 = fRec0[1] + fConst10 * fTemp11;
			fRec1[0] = fRec1[1] + fConst12 * fTemp12;
			fRec2[IOTA0 & 2047] = fRec1[1] + fConst1 * fTemp12;
			output0[i0] = FAUSTFLOAT(0.8f * (fRec2[IOTA0 & 2047] + fSlow23 * (fConst30 * fRec2[(IOTA0 - iConst29) & 2047] + fConst28 * fRec2[(IOTA0 - iConst26) & 2047] - 0.6f * (fConst23 * fRec2[(IOTA0 - iConst22) & 2047] + fConst21 * fRec2[(IOTA0 - iConst19) & 2047]))));
			float fTemp13 = float(input1[i0]) * fSlow16 - (fSlow20 * fRec17[1] + fRec18[1]);
			float fTemp14 = fSlow13 * fTemp13 / fSlow21;
			fRec17[0] = fRec17[1] + fConst7 * fTemp14;
			float fTemp15 = fRec17[1] + fConst6 * fTemp14;
			float fTemp16 = fSlow13 * fTemp15;
			fRec18[0] = fRec18[1] + fConst7 * fTemp16;
			float fRec19 = fRec18[1] + fConst6 * fTemp16;
			float fTemp17 = fRec19 * fSlow16 - (fSlow18 * fRec14[1] + fRec15[1]);
			float fTemp18 = fSlow15 * fTemp17 / fSlow19;
			fRec14[0] = fRec14[1] + fConst7 * fTemp18;
			float fTemp19 = fRec14[1] + fConst6 * fTemp18;
			float fTemp20 = fSlow15 * fTemp19;
			fRec15[0] = fRec15[1] + fConst7 * fTemp20;
			float fRec16 = fTemp17 / fSlow19;
			float fTemp21 = std::fabs(fRec16);
			float fTemp22 = ((fTemp21 > fRec13[1]) ? fConst9 : fConst8);
			fRec13[0] = fTemp21 * (1.0f - fTemp22) + fRec13[1] * fTemp22;
			float fTemp23 = 0.00390625f * std::floor(256.0f * fRec16 * std::min<float>(6.0f, fSlow22 / (fRec13[0] + 0.02f)) + 0.5f);
			float fTemp24 = fTemp23 - (fConst2 * fRec10[1] + fRec11[1]);
			fRec10[0] = fRec10[1] + fConst11 * fTemp24;
			float fTemp25 = fRec10[1] + fConst10 * fTemp24;
			fRec11[0] = fRec11[1] + fConst12 * fTemp25;
			fRec12[IOTA0 & 2047] = fRec11[1] + fConst1 * fTemp25;
			output1[i0] = FAUSTFLOAT(0.8f * (fRec12[IOTA0 & 2047] + fSlow23 * (fConst30 * fRec12[(IOTA0 - iConst29) & 2047] + fConst28 * fRec12[(IOTA0 - iConst26) & 2047] - 0.6f * (fConst23 * fRec12[(IOTA0 - iConst22) & 2047] + fConst21 * fRec12[(IOTA0 - iConst19) & 2047]))));
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			IOTA0 = IOTA0 + 1;
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec13[1] = fRec13[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
		}
	}
};
dsp* makeFvo_lofiverse()    { return new Fvo_lofiverse(); }

/* link with : "" */
class Fvo_air : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	float fConst3;
	float fRec4[2];
	float fRec5[2];
	FAUSTFLOAT fHslider1;
	float fConst4;
	float fConst5;
	float fRec0[2];
	float fConst6;
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	float fRec12[2];
	float fRec13[2];
	float fRec8[2];
	float fRec9[2];
 public:
	Fvo_air() {}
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
		fConst3 = 3.1415927f / fConst0;
		fConst4 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst5 = 2.0f * fConst4;
		fConst6 = 2.0f * fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.5e+03f);
		fHslider1 = FAUSTFLOAT(18.0f);
		fHslider2 = FAUSTFLOAT(0.16f);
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
			fRec12[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec13[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec8[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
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
	virtual Fvo_air* clone() {
		return new Fvo_air();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("From", &fHslider0, FAUSTFLOAT(3.5e+03f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(7.5f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Heat", &fHslider1, FAUSTFLOAT(18.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.04f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Air", &fHslider2, FAUSTFLOAT(0.16f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0008f));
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
		float fSlow6 = 0.3f * fSlow5;
		float fSlow7 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - (fSlow1 * fRec4[1] + fRec5[1]);
			fRec4[0] = fRec4[1] + fSlow3 * fTemp1;
			float fTemp2 = fRec4[1] + fSlow2 * fTemp1;
			fRec5[0] = fRec5[1] + fSlow4 * fTemp2;
			float fRec6 = fTemp2;
			float fRec7 = fRec5[1] + fSlow0 * fTemp2;
			float fTemp3 = fTemp0 - (fRec7 + 1.4142135f * fRec6);
			float fTemp4 = tanhf(fSlow5 * fTemp3 * (fSlow6 * fTemp3 + 1.0f));
			float fTemp5 = fTemp4 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst5 * fTemp5;
			float fTemp6 = fRec0[1] + fConst4 * fTemp5;
			fRec1[0] = fRec1[1] + fConst6 * fTemp6;
			float fRec2 = fTemp6;
			float fRec3 = fRec1[1] + fConst1 * fTemp6;
			output0[i0] = FAUSTFLOAT(fTemp0 + fSlow7 * (fTemp4 - (fRec3 + 1.4142135f * fRec2)));
			float fTemp7 = float(input1[i0]);
			float fTemp8 = fTemp7 - (fSlow1 * fRec12[1] + fRec13[1]);
			fRec12[0] = fRec12[1] + fSlow3 * fTemp8;
			float fTemp9 = fRec12[1] + fSlow2 * fTemp8;
			fRec13[0] = fRec13[1] + fSlow4 * fTemp9;
			float fRec14 = fTemp9;
			float fRec15 = fRec13[1] + fSlow0 * fTemp9;
			float fTemp10 = fTemp7 - (fRec15 + 1.4142135f * fRec14);
			float fTemp11 = tanhf(fSlow5 * fTemp10 * (fSlow6 * fTemp10 + 1.0f));
			float fTemp12 = fTemp11 - (fConst2 * fRec8[1] + fRec9[1]);
			fRec8[0] = fRec8[1] + fConst5 * fTemp12;
			float fTemp13 = fRec8[1] + fConst4 * fTemp12;
			fRec9[0] = fRec9[1] + fConst6 * fTemp13;
			float fRec10 = fTemp13;
			float fRec11 = fRec9[1] + fConst1 * fTemp13;
			output1[i0] = FAUSTFLOAT(fTemp7 + fSlow7 * (fTemp11 - (fRec11 + 1.4142135f * fRec10)));
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFvo_air()    { return new Fvo_air(); }

class Fvo_stutterv : public dsp {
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
	FAUSTFLOAT fHslider2;
	float fConst5;
	float fRec0[131072];
	float fRec3[131072];
 public:
	Fvo_stutterv() {}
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
		fConst5 = fConst2 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.35f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(0.09f);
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
	virtual Fvo_stutterv* clone() {
		return new Fvo_stutterv();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Slice", &fHslider2, FAUSTFLOAT(0.09f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.4f), FAUSTFLOAT(0.00038f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Every", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.25f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00375f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Part", &fHslider0, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow6 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider2), fConst5));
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
dsp* makeFvo_stutterv()    { return new Fvo_stutterv(); }

class Fda_filterhouseSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFda_filterhouseSIG0() {
		return 0;
	}
	int getNumOutputsFda_filterhouseSIG0() {
		return 1;
	}
	void instanceInitFda_filterhouseSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFda_filterhouseSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fda_filterhouseSIG0* newFda_filterhouseSIG0() { return (Fda_filterhouseSIG0*)new Fda_filterhouseSIG0(); }
static void deleteFda_filterhouseSIG0(Fda_filterhouseSIG0* dsp) { delete dsp; }
static float ftbl0Fda_filterhouseSIG0[65536];
static float Fda_filterhouse_faustpower2_f(float value) {
	return value * value;
}
class Fda_filterhouse : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int iVec1[2];
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst2;
	float fRec9[2];
	float fRec7[2];
	float fRec6[2];
	float fRec4[2];
	float fRec15[2];
	float fRec13[2];
	float fRec12[2];
	float fRec10[2];
	float fConst3;
	float fConst4;
	float fRec3[2];
 public:
	Fda_filterhouse() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fda_filterhouseSIG0* sig0 = newFda_filterhouseSIG0();
		sig0->instanceInitFda_filterhouseSIG0(sample_rate);
		sig0->fillFda_filterhouseSIG0(65536, ftbl0Fda_filterhouseSIG0);
		deleteFda_filterhouseSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 3.1415927f / fConst0;
		fConst3 = std::exp(-(8.333333f / fConst0));
		fConst4 = std::exp(-(2.5e+02f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(0.12f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fHslider3 = FAUSTFLOAT(7e+02f);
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
			fRec9[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec7[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec6[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec15[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec13[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec12[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec10[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec3[l13] = 0.0f;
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
	virtual Fda_filterhouse* clone() {
		return new Fda_filterhouse();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Squelch", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.92f), FAUSTFLOAT(0.00092f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider3, FAUSTFLOAT(7e+02f), FAUSTFLOAT(9e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.91f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Sweep", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider1, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.02f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00398f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 1.99998f * fSlow0;
		float fSlow2 = fConst1 * float(fHslider1);
		float fSlow3 = 1.0737418e+09f * (fSlow2 - std::rint(fSlow2));
		float fSlow4 = std::floor(fSlow3);
		int iSlow5 = int(16777216.0f * (fSlow3 - fSlow4));
		int iSlow6 = int(fSlow4);
		float fSlow7 = float(fHslider2);
		float fSlow8 = float(fHslider3);
		float fSlow9 = Fda_filterhouse_faustpower2_f(1.4141995f * fSlow0);
		float fSlow10 = fSlow9 + (1.0f - fSlow1);
		float fSlow11 = 2.0f - fSlow1;
		float fSlow12 = fSlow1 + fSlow9 + 1.0f;
		float fSlow13 = fSlow1 + 2.0f;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow5 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow6 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * std::max<float>(fSlow8 * std::pow(4.0f, fSlow7 * ftbl0Fda_filterhouseSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))]), 2e+01f), 1.5676547f)));
			float fTemp3 = fSlow10 * fTemp2;
			float fTemp4 = fTemp2 * (fTemp3 + 2.0f - fSlow1) + 1.0f;
			float fTemp5 = fTemp2 * (fSlow11 + fTemp3) + 1.0f;
			float fTemp6 = Fda_filterhouse_faustpower2_f(fTemp2);
			float fTemp7 = fSlow10 * fTemp6;
			float fTemp8 = fTemp7 + 1.0f;
			float fTemp9 = std::max<float>(0.00048828122f, 2.0f * (std::sqrt(std::max<float>(0.0f, fTemp7)) / fTemp8));
			float fTemp10 = std::sqrt(std::max<float>(0.0f, fSlow11 * fTemp2 * fTemp8));
			float fTemp11 = std::max<float>(0.00048828122f, 2.0f * (fTemp10 / fTemp5));
			float fTemp12 = fTemp5 * fTemp8 * fTemp11 * fTemp9;
			float fTemp13 = fTemp2 * (fTemp3 - fSlow11);
			float fTemp14 = 1.0f - fTemp13;
			float fTemp15 = std::max<float>(-0.9999999f, std::min<float>(0.9999999f, (fTemp7 + -1.0f) / fTemp8));
			float fTemp16 = std::max<float>(-0.9999999f, std::min<float>(0.9999999f, (fTemp13 + 1.0f) / fTemp5));
			float fTemp17 = fSlow12 * fTemp2;
			float fTemp18 = fTemp2 * (fSlow13 + fTemp17) + 1.0f;
			float fTemp19 = fSlow12 * fTemp6;
			float fTemp20 = fTemp19 + 1.0f;
			float fTemp21 = std::max<float>(0.00048828122f, 2.0f * (std::sqrt(std::max<float>(0.0f, fTemp19)) / fTemp20));
			float fTemp22 = std::sqrt(std::max<float>(0.0f, fSlow13 * fTemp2 * fTemp20));
			float fTemp23 = std::max<float>(0.00048828122f, 2.0f * (fTemp22 / fTemp18));
			float fTemp24 = fTemp18 * fTemp20 * fTemp23 * fTemp21;
			float fTemp25 = fTemp2 * (fTemp17 - fSlow13);
			float fTemp26 = 1.0f - fTemp25;
			float fTemp27 = std::max<float>(-0.9999999f, std::min<float>(0.9999999f, (fTemp19 + -1.0f) / fTemp20));
			float fTemp28 = std::max<float>(-0.9999999f, std::min<float>(0.9999999f, (fTemp25 + 1.0f) / fTemp18));
			float fTemp29 = float(input0[i0]);
			float fTemp30 = fTemp29 * fTemp23 - fTemp28 * fRec7[1];
			fRec9[0] = fTemp30 * fTemp21 - fTemp27 * fRec9[1];
			fRec7[0] = fTemp30 * fTemp27 + fRec9[1] * fTemp21;
			float fRec8 = fRec9[0];
			float fTemp31 = fTemp18 * fTemp23;
			float fTemp32 = fSlow13 * fTemp2 + 2.0f;
			float fTemp33 = fRec7[0] * fTemp32;
			float fTemp34 = fTemp6 * (fTemp29 * fTemp28 + fRec7[1] * fTemp23 + 2.0f * (fTemp33 / fTemp31) + 4.0f * (fRec8 * fTemp26 / fTemp24));
			float fTemp35 = fTemp34 * fTemp11 / fTemp18 - fTemp16 * fRec4[1];
			fRec6[0] = fTemp35 * fTemp9 - fTemp15 * fRec6[1];
			fRec4[0] = fTemp35 * fTemp15 + fRec6[1] * fTemp9;
			float fRec5 = fRec6[0];
			float fTemp36 = fTemp5 * fTemp11;
			float fTemp37 = fSlow11 * fTemp2 + 2.0f;
			float fTemp38 = fRec4[0] * fTemp37;
			float fTemp39 = float(input1[i0]);
			float fTemp40 = fTemp39 * fTemp23 - fTemp28 * fRec13[1];
			fRec15[0] = fTemp21 * fTemp40 - fTemp27 * fRec15[1];
			fRec13[0] = fTemp27 * fTemp40 + fTemp21 * fRec15[1];
			float fRec14 = fRec15[0];
			float fTemp41 = fRec13[0] * fTemp32;
			float fTemp42 = fTemp39 * fTemp28 + fTemp23 * fRec13[1] + 2.0f * (fTemp41 / fTemp31) + 4.0f * (fRec14 * fTemp26 / fTemp24);
			float fTemp43 = fTemp6 * fTemp11 * fTemp42 / fTemp18 - fTemp16 * fRec10[1];
			fRec12[0] = fTemp9 * fTemp43 - fTemp15 * fRec12[1];
			fRec10[0] = fTemp15 * fTemp43 + fTemp9 * fRec12[1];
			float fRec11 = fRec12[0];
			float fTemp44 = fRec10[0] * fTemp37;
			float fTemp45 = std::max<float>(std::fabs(fTemp6 * (fTemp34 * fTemp16 / fTemp18 + fRec4[1] * fTemp11 + 2.0f * (fTemp38 / fTemp36) + 4.0f * (fRec5 * fTemp14 / fTemp12)) / fTemp5), std::fabs(fTemp6 * (fTemp6 * fTemp16 * fTemp42 / fTemp18 + fTemp11 * fRec10[1] + 2.0f * (fTemp44 / fTemp36) + 4.0f * (fRec11 * fTemp14 / fTemp12)) / fTemp5));
			float fTemp46 = ((fTemp45 > fRec3[1]) ? fConst4 : fConst3);
			fRec3[0] = fTemp45 * (1.0f - fTemp46) + fRec3[1] * fTemp46;
			float fTemp47 = std::pow(1e+01f, -0.0375f * std::max<float>(0.0f, 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec3[0])) + 22.0f));
			float fTemp48 = std::max<float>(0.00048828122f, 2.0f * (fTemp10 / fTemp4));
			float fTemp49 = fTemp4 * fTemp48;
			float fTemp50 = fTemp8 * fTemp9;
			float fTemp51 = fTemp2 * (fSlow1 + fTemp3 + -2.0f);
			float fTemp52 = 1.0f - fTemp51;
			float fTemp53 = fTemp2 * (fSlow1 + fTemp17 + 2.0f) + 1.0f;
			float fTemp54 = std::max<float>(-0.9999999f, std::min<float>(0.9999999f, (fTemp51 + 1.0f) / fTemp4));
			float fTemp55 = std::max<float>(0.00048828122f, 2.0f * (fTemp22 / fTemp53));
			float fTemp56 = fTemp53 * fTemp55;
			float fTemp57 = fTemp20 * fTemp21;
			float fTemp58 = fTemp2 * (fTemp17 + -2.0f - fSlow1);
			float fTemp59 = 1.0f - fTemp58;
			float fTemp60 = std::max<float>(-0.9999999f, std::min<float>(0.9999999f, (fTemp58 + 1.0f) / fTemp53));
			output0[i0] = FAUSTFLOAT(1.7f * (fTemp6 * (fTemp6 * (fTemp29 * fTemp60 + fRec7[1] * fTemp55 + (2.0f * fTemp33 + 4.0f * (fRec8 * fTemp59 / fTemp57)) / fTemp56) * fTemp54 / fTemp53 + fRec4[1] * fTemp48 + (2.0f * fTemp38 + 4.0f * (fRec5 * fTemp52 / fTemp50)) / fTemp49) * fTemp47 / fTemp4));
			output1[i0] = FAUSTFLOAT(1.7f * (fTemp6 * fTemp47 * (fTemp6 * fTemp54 * (fTemp39 * fTemp60 + fRec13[1] * fTemp55 + (2.0f * fTemp41 + 4.0f * (fRec14 * fTemp59 / fTemp57)) / fTemp56) / fTemp53 + fRec10[1] * fTemp48 + (2.0f * fTemp44 + 4.0f * (fRec11 * fTemp52 / fTemp50)) / fTemp49) / fTemp4));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fRec9[1] = fRec9[0];
			fRec7[1] = fRec7[0];
			fRec6[1] = fRec6[0];
			fRec4[1] = fRec4[0];
			fRec15[1] = fRec15[0];
			fRec13[1] = fRec13[0];
			fRec12[1] = fRec12[0];
			fRec10[1] = fRec10[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFda_filterhouse()    { return new Fda_filterhouse(); }
