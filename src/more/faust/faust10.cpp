// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

class Fv_tremfreqSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFv_tremfreqSIG0() {
		return 0;
	}
	int getNumOutputsFv_tremfreqSIG0() {
		return 1;
	}
	void instanceInitFv_tremfreqSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFv_tremfreqSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::cos(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fv_tremfreqSIG0* newFv_tremfreqSIG0() { return (Fv_tremfreqSIG0*)new Fv_tremfreqSIG0(); }
static void deleteFv_tremfreqSIG0(Fv_tremfreqSIG0* dsp) { delete dsp; }
class Fv_tremfreqSIG1 {
  private:
	int iVec2[2];
	int iRec3[2];
  public:
	int getNumInputsFv_tremfreqSIG1() {
		return 0;
	}
	int getNumOutputsFv_tremfreqSIG1() {
		return 1;
	}
	void instanceInitFv_tremfreqSIG1(int sample_rate) {
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iVec2[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec3[l6] = 0;
		}
	}
	void fillFv_tremfreqSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec2[0] = 1;
			iRec3[0] = (iVec2[1] + iRec3[1]) % 65536;
			table[i2] = std::sin(9.58738e-05f * float(iRec3[0]));
			iVec2[1] = iVec2[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Fv_tremfreqSIG1* newFv_tremfreqSIG1() { return (Fv_tremfreqSIG1*)new Fv_tremfreqSIG1(); }
static void deleteFv_tremfreqSIG1(Fv_tremfreqSIG1* dsp) { delete dsp; }
static float ftbl0Fv_tremfreqSIG0[65536];
static float ftbl1Fv_tremfreqSIG1[65536];
class Fv_tremfreq : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider2;
	float fConst2;
	float fConst3;
	float fConst4;
	float fRec4[2];
	float fRec5[2];
	int iRec7[2];
	int iRec8[2];
	float fConst5;
	float fConst6;
	float fConst7;
	float fRec9[2];
	float fRec10[2];
	int iRec12[2];
	int iRec13[2];
	float fConst8;
	float fConst9;
	float fConst10;
	float fRec14[2];
	float fRec15[2];
	int iRec17[2];
	int iRec18[2];
	float fConst11;
	float fConst12;
	float fConst13;
	float fRec19[2];
	float fRec20[2];
	int iRec22[2];
	int iRec23[2];
	float fConst14;
	float fConst15;
	float fConst16;
	float fRec24[2];
	float fRec25[2];
	int iRec27[2];
	int iRec28[2];
	float fConst17;
	float fConst18;
	float fConst19;
	float fRec29[2];
	float fRec30[2];
	int iRec32[2];
	int iRec33[2];
	float fConst20;
	float fConst21;
	float fConst22;
	float fRec34[2];
	float fRec35[2];
	int iRec37[2];
	int iRec38[2];
	float fConst23;
	float fConst24;
	float fConst25;
	float fRec39[2];
	float fRec40[2];
	FAUSTFLOAT fHslider3;
	float fRec42[2];
	float fRec43[2];
	float fRec45[2];
	float fRec46[2];
	float fRec48[2];
	float fRec49[2];
	float fRec51[2];
	float fRec52[2];
	float fRec54[2];
	float fRec55[2];
	float fRec57[2];
	float fRec58[2];
	float fRec60[2];
	float fRec61[2];
	float fRec63[2];
	float fRec64[2];
 public:
	Fv_tremfreq() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fv_tremfreqSIG0* sig0 = newFv_tremfreqSIG0();
		sig0->instanceInitFv_tremfreqSIG0(sample_rate);
		sig0->fillFv_tremfreqSIG0(65536, ftbl0Fv_tremfreqSIG0);
		Fv_tremfreqSIG1* sig1 = newFv_tremfreqSIG1();
		sig1->instanceInitFv_tremfreqSIG1(sample_rate);
		sig1->fillFv_tremfreqSIG1(65536, ftbl1Fv_tremfreqSIG1);
		deleteFv_tremfreqSIG0(sig0);
		deleteFv_tremfreqSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(39314.53f / fConst0, 1.5676547f)));
		fConst3 = -0.71428573f - fConst2;
		fConst4 = fConst2 * std::min<float>(3.4028235e+38f, 1.0f / (fConst2 * (fConst2 + 0.71428573f) + 1.0f));
		fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(20691.86f / fConst0, 1.5676547f)));
		fConst6 = -0.71428573f - fConst5;
		fConst7 = fConst5 * std::min<float>(3.4028235e+38f, 1.0f / (fConst5 * (fConst5 + 0.71428573f) + 1.0f));
		fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(10890.452f / fConst0, 1.5676547f)));
		fConst9 = -0.71428573f - fConst8;
		fConst10 = fConst8 * std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst8 + 0.71428573f) + 1.0f));
		fConst11 = std::tan(std::max<float>(0.0f, std::min<float>(5731.817f / fConst0, 1.5676547f)));
		fConst12 = -0.71428573f - fConst11;
		fConst13 = fConst11 * std::min<float>(3.4028235e+38f, 1.0f / (fConst11 * (fConst11 + 0.71428573f) + 1.0f));
		fConst14 = std::tan(std::max<float>(0.0f, std::min<float>(3016.7458f / fConst0, 1.5676547f)));
		fConst15 = -0.71428573f - fConst14;
		fConst16 = fConst14 * std::min<float>(3.4028235e+38f, 1.0f / (fConst14 * (fConst14 + 0.71428573f) + 1.0f));
		fConst17 = std::tan(std::max<float>(0.0f, std::min<float>(1587.761f / fConst0, 1.5676547f)));
		fConst18 = -0.71428573f - fConst17;
		fConst19 = fConst17 * std::min<float>(3.4028235e+38f, 1.0f / (fConst17 * (fConst17 + 0.71428573f) + 1.0f));
		fConst20 = std::tan(std::max<float>(0.0f, std::min<float>(835.66364f / fConst0, 1.5676547f)));
		fConst21 = -0.71428573f - fConst20;
		fConst22 = fConst20 * std::min<float>(3.4028235e+38f, 1.0f / (fConst20 * (fConst20 + 0.71428573f) + 1.0f));
		fConst23 = std::tan(std::max<float>(0.0f, std::min<float>(439.82297f / fConst0, 1.5676547f)));
		fConst24 = -0.71428573f - fConst23;
		fConst25 = fConst23 * std::min<float>(3.4028235e+38f, 1.0f / (fConst23 * (fConst23 + 0.71428573f) + 1.0f));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.27f);
		fHslider1 = FAUSTFLOAT(2.5f);
		fHslider2 = FAUSTFLOAT(0.9f);
		fHslider3 = FAUSTFLOAT(1.5f);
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
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec5[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec7[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec8[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec9[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec10[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec12[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec13[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec14[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec15[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec17[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec18[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec19[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec20[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec22[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iRec23[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec24[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec25[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec27[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec28[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec29[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec30[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			iRec32[l29] = 0;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			iRec33[l30] = 0;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec34[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec35[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			iRec37[l33] = 0;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			iRec38[l34] = 0;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec39[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec40[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec42[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec43[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec45[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec46[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec48[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec49[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec51[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec52[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec54[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec55[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec57[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec58[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec60[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec61[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec63[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec64[l52] = 0.0f;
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
	virtual Fv_tremfreq* clone() {
		return new Fv_tremfreq();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider2, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider1, FAUSTFLOAT(2.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0139f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Apart", &fHslider0, FAUSTFLOAT(0.27f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Width", &fHslider3, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = fConst1 * fSlow1 * (7.0f * fSlow0 + 1.0f);
		float fSlow3 = 1.0737418e+09f * (fSlow2 - std::rint(fSlow2));
		float fSlow4 = std::floor(fSlow3);
		int iSlow5 = int(16777216.0f * (fSlow3 - fSlow4));
		int iSlow6 = int(fSlow4);
		float fSlow7 = 0.5f * float(fHslider2);
		float fSlow8 = fConst1 * fSlow1 * (6.0f * fSlow0 + 1.0f);
		float fSlow9 = 1.0737418e+09f * (fSlow8 - std::rint(fSlow8));
		float fSlow10 = std::floor(fSlow9);
		int iSlow11 = int(16777216.0f * (fSlow9 - fSlow10));
		int iSlow12 = int(fSlow10);
		float fSlow13 = fConst1 * fSlow1 * (5.0f * fSlow0 + 1.0f);
		float fSlow14 = 1.0737418e+09f * (fSlow13 - std::rint(fSlow13));
		float fSlow15 = std::floor(fSlow14);
		int iSlow16 = int(16777216.0f * (fSlow14 - fSlow15));
		int iSlow17 = int(fSlow15);
		float fSlow18 = fConst1 * fSlow1 * (4.0f * fSlow0 + 1.0f);
		float fSlow19 = 1.0737418e+09f * (fSlow18 - std::rint(fSlow18));
		float fSlow20 = std::floor(fSlow19);
		int iSlow21 = int(16777216.0f * (fSlow19 - fSlow20));
		int iSlow22 = int(fSlow20);
		float fSlow23 = fConst1 * fSlow1 * (3.0f * fSlow0 + 1.0f);
		float fSlow24 = 1.0737418e+09f * (fSlow23 - std::rint(fSlow23));
		float fSlow25 = std::floor(fSlow24);
		int iSlow26 = int(16777216.0f * (fSlow24 - fSlow25));
		int iSlow27 = int(fSlow25);
		float fSlow28 = fConst1 * fSlow1 * (2.0f * fSlow0 + 1.0f);
		float fSlow29 = 1.0737418e+09f * (fSlow28 - std::rint(fSlow28));
		float fSlow30 = std::floor(fSlow29);
		int iSlow31 = int(16777216.0f * (fSlow29 - fSlow30));
		int iSlow32 = int(fSlow30);
		float fSlow33 = fConst1 * fSlow1 * (fSlow0 + 1.0f);
		float fSlow34 = 1.0737418e+09f * (fSlow33 - std::rint(fSlow33));
		float fSlow35 = std::floor(fSlow34);
		int iSlow36 = int(16777216.0f * (fSlow34 - fSlow35));
		int iSlow37 = int(fSlow35);
		float fSlow38 = fConst1 * fSlow1;
		float fSlow39 = 1.0737418e+09f * (fSlow38 - std::rint(fSlow38));
		float fSlow40 = std::floor(fSlow39);
		int iSlow41 = int(16777216.0f * (fSlow39 - fSlow40));
		int iSlow42 = int(fSlow40);
		float fSlow43 = float(fHslider3);
		float fSlow44 = fSlow43 + 7.0f;
		float fSlow45 = std::sin(fSlow44);
		float fSlow46 = std::cos(fSlow44);
		float fSlow47 = fSlow43 + 6.0f;
		float fSlow48 = std::sin(fSlow47);
		float fSlow49 = std::cos(fSlow47);
		float fSlow50 = fSlow43 + 5.0f;
		float fSlow51 = std::sin(fSlow50);
		float fSlow52 = std::cos(fSlow50);
		float fSlow53 = fSlow43 + 4.0f;
		float fSlow54 = std::sin(fSlow53);
		float fSlow55 = std::cos(fSlow53);
		float fSlow56 = fSlow43 + 3.0f;
		float fSlow57 = std::sin(fSlow56);
		float fSlow58 = std::cos(fSlow56);
		float fSlow59 = fSlow43 + 2.0f;
		float fSlow60 = std::sin(fSlow59);
		float fSlow61 = std::cos(fSlow59);
		float fSlow62 = fSlow43 + 1.0f;
		float fSlow63 = std::sin(fSlow62);
		float fSlow64 = std::cos(fSlow62);
		float fSlow65 = std::sin(fSlow43);
		float fSlow66 = std::cos(fSlow43);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow5 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow6 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535));
			float fTemp3 = ftbl0Fv_tremfreqSIG0[iTemp2];
			float fTemp4 = ftbl1Fv_tremfreqSIG1[iTemp2];
			float fTemp5 = float(input0[i0]);
			float fTemp6 = fRec4[1] + fConst4 * (fTemp5 + fConst3 * fRec4[1] - fRec5[1]);
			fRec4[0] = 2.0f * fTemp6 - fRec4[1];
			fRec5[0] = 2.0f * (fRec5[1] + fConst2 * fTemp6) - fRec5[1];
			float fRec6 = fTemp6;
			int iTemp7 = iSlow11 + iRec8[1];
			iRec7[0] = ((iTemp0) ? 0 : (iSlow12 + iRec7[1] + (iTemp7 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp0) ? 0 : iTemp7 & 16777215);
			int iTemp8 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec7[0] >> 6)), 65535));
			float fTemp9 = ftbl0Fv_tremfreqSIG0[iTemp8];
			float fTemp10 = ftbl1Fv_tremfreqSIG1[iTemp8];
			float fTemp11 = fRec9[1] + fConst7 * (fTemp5 + fConst6 * fRec9[1] - fRec10[1]);
			fRec9[0] = 2.0f * fTemp11 - fRec9[1];
			fRec10[0] = 2.0f * (fRec10[1] + fConst5 * fTemp11) - fRec10[1];
			float fRec11 = fTemp11;
			int iTemp12 = iSlow16 + iRec13[1];
			iRec12[0] = ((iTemp0) ? 0 : (iSlow17 + iRec12[1] + (iTemp12 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp0) ? 0 : iTemp12 & 16777215);
			int iTemp13 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec12[0] >> 6)), 65535));
			float fTemp14 = ftbl0Fv_tremfreqSIG0[iTemp13];
			float fTemp15 = ftbl1Fv_tremfreqSIG1[iTemp13];
			float fTemp16 = fRec14[1] + fConst10 * (fTemp5 + fConst9 * fRec14[1] - fRec15[1]);
			fRec14[0] = 2.0f * fTemp16 - fRec14[1];
			fRec15[0] = 2.0f * (fRec15[1] + fConst8 * fTemp16) - fRec15[1];
			float fRec16 = fTemp16;
			int iTemp17 = iSlow21 + iRec18[1];
			iRec17[0] = ((iTemp0) ? 0 : (iSlow22 + iRec17[1] + (iTemp17 >> 24)) & 1073741823);
			iRec18[0] = ((iTemp0) ? 0 : iTemp17 & 16777215);
			int iTemp18 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec17[0] >> 6)), 65535));
			float fTemp19 = ftbl0Fv_tremfreqSIG0[iTemp18];
			float fTemp20 = ftbl1Fv_tremfreqSIG1[iTemp18];
			float fTemp21 = fRec19[1] + fConst13 * (fTemp5 + fConst12 * fRec19[1] - fRec20[1]);
			fRec19[0] = 2.0f * fTemp21 - fRec19[1];
			fRec20[0] = 2.0f * (fRec20[1] + fConst11 * fTemp21) - fRec20[1];
			float fRec21 = fTemp21;
			int iTemp22 = iSlow26 + iRec23[1];
			iRec22[0] = ((iTemp0) ? 0 : (iSlow27 + iRec22[1] + (iTemp22 >> 24)) & 1073741823);
			iRec23[0] = ((iTemp0) ? 0 : iTemp22 & 16777215);
			int iTemp23 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec22[0] >> 6)), 65535));
			float fTemp24 = ftbl1Fv_tremfreqSIG1[iTemp23];
			float fTemp25 = ftbl0Fv_tremfreqSIG0[iTemp23];
			float fTemp26 = fRec24[1] + fConst16 * (fTemp5 + fConst15 * fRec24[1] - fRec25[1]);
			fRec24[0] = 2.0f * fTemp26 - fRec24[1];
			fRec25[0] = 2.0f * (fRec25[1] + fConst14 * fTemp26) - fRec25[1];
			float fRec26 = fTemp26;
			int iTemp27 = iSlow31 + iRec28[1];
			iRec27[0] = ((iTemp0) ? 0 : (iSlow32 + iRec27[1] + (iTemp27 >> 24)) & 1073741823);
			iRec28[0] = ((iTemp0) ? 0 : iTemp27 & 16777215);
			int iTemp28 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec27[0] >> 6)), 65535));
			float fTemp29 = ftbl1Fv_tremfreqSIG1[iTemp28];
			float fTemp30 = ftbl0Fv_tremfreqSIG0[iTemp28];
			float fTemp31 = fRec29[1] + fConst19 * (fTemp5 + fConst18 * fRec29[1] - fRec30[1]);
			fRec29[0] = 2.0f * fTemp31 - fRec29[1];
			fRec30[0] = 2.0f * (fRec30[1] + fConst17 * fTemp31) - fRec30[1];
			float fRec31 = fTemp31;
			int iTemp32 = iSlow36 + iRec33[1];
			iRec32[0] = ((iTemp0) ? 0 : (iSlow37 + iRec32[1] + (iTemp32 >> 24)) & 1073741823);
			iRec33[0] = ((iTemp0) ? 0 : iTemp32 & 16777215);
			int iTemp33 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec32[0] >> 6)), 65535));
			float fTemp34 = ftbl0Fv_tremfreqSIG0[iTemp33];
			float fTemp35 = ftbl1Fv_tremfreqSIG1[iTemp33];
			float fTemp36 = fRec34[1] + fConst22 * (fTemp5 + fConst21 * fRec34[1] - fRec35[1]);
			fRec34[0] = 2.0f * fTemp36 - fRec34[1];
			fRec35[0] = 2.0f * (fRec35[1] + fConst20 * fTemp36) - fRec35[1];
			float fRec36 = fTemp36;
			int iTemp37 = iSlow41 + iRec38[1];
			iRec37[0] = ((iTemp0) ? 0 : (iSlow42 + iRec37[1] + (iTemp37 >> 24)) & 1073741823);
			iRec38[0] = ((iTemp0) ? 0 : iTemp37 & 16777215);
			int iTemp38 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec37[0] >> 6)), 65535));
			float fTemp39 = ftbl1Fv_tremfreqSIG1[iTemp38];
			float fTemp40 = fRec39[1] + fConst25 * (fTemp5 + fConst24 * fRec39[1] - fRec40[1]);
			fRec39[0] = 2.0f * fTemp40 - fRec39[1];
			fRec40[0] = 2.0f * (fRec40[1] + fConst23 * fTemp40) - fRec40[1];
			float fRec41 = fTemp40;
			output0[i0] = FAUSTFLOAT(0.9f * (fRec41 * (1.0f - fSlow7 * (fTemp39 + 1.0f)) + fRec36 * (1.0f - fSlow7 * (0.5403023f * fTemp35 + 0.84147096f * fTemp34 + 1.0f)) + fRec31 * (1.0f - fSlow7 * (0.9092974f * fTemp30 + (1.0f - 0.41614684f * fTemp29))) + fRec26 * (1.0f - fSlow7 * (0.14112f * fTemp25 + (1.0f - 0.9899925f * fTemp24))) + fRec21 * (1.0f - fSlow7 * (1.0f - (0.6536436f * fTemp20 + 0.7568025f * fTemp19))) + fRec16 * (1.0f - fSlow7 * (0.2836622f * fTemp15 + (1.0f - 0.9589243f * fTemp14))) + fRec11 * (1.0f - fSlow7 * (0.96017027f * fTemp10 + (1.0f - 0.2794155f * fTemp9))) + fRec6 * (1.0f - fSlow7 * (0.75390226f * fTemp4 + 0.6569866f * fTemp3 + 1.0f))));
			float fTemp41 = float(input1[i0]);
			float fTemp42 = fRec42[1] + fConst4 * (fTemp41 + fConst3 * fRec42[1] - fRec43[1]);
			fRec42[0] = 2.0f * fTemp42 - fRec42[1];
			fRec43[0] = 2.0f * (fRec43[1] + fConst2 * fTemp42) - fRec43[1];
			float fRec44 = fTemp42;
			float fTemp43 = fRec45[1] + fConst7 * (fTemp41 + fConst6 * fRec45[1] - fRec46[1]);
			fRec45[0] = 2.0f * fTemp43 - fRec45[1];
			fRec46[0] = 2.0f * (fRec46[1] + fConst5 * fTemp43) - fRec46[1];
			float fRec47 = fTemp43;
			float fTemp44 = fRec48[1] + fConst10 * (fTemp41 + fConst9 * fRec48[1] - fRec49[1]);
			fRec48[0] = 2.0f * fTemp44 - fRec48[1];
			fRec49[0] = 2.0f * (fRec49[1] + fConst8 * fTemp44) - fRec49[1];
			float fRec50 = fTemp44;
			float fTemp45 = fRec51[1] + fConst13 * (fTemp41 + fConst12 * fRec51[1] - fRec52[1]);
			fRec51[0] = 2.0f * fTemp45 - fRec51[1];
			fRec52[0] = 2.0f * (fRec52[1] + fConst11 * fTemp45) - fRec52[1];
			float fRec53 = fTemp45;
			float fTemp46 = fRec54[1] + fConst16 * (fTemp41 + fConst15 * fRec54[1] - fRec55[1]);
			fRec54[0] = 2.0f * fTemp46 - fRec54[1];
			fRec55[0] = 2.0f * (fRec55[1] + fConst14 * fTemp46) - fRec55[1];
			float fRec56 = fTemp46;
			float fTemp47 = fRec57[1] + fConst19 * (fTemp41 + fConst18 * fRec57[1] - fRec58[1]);
			fRec57[0] = 2.0f * fTemp47 - fRec57[1];
			fRec58[0] = 2.0f * (fRec58[1] + fConst17 * fTemp47) - fRec58[1];
			float fRec59 = fTemp47;
			float fTemp48 = fRec60[1] + fConst22 * (fTemp41 + fConst21 * fRec60[1] - fRec61[1]);
			fRec60[0] = 2.0f * fTemp48 - fRec60[1];
			fRec61[0] = 2.0f * (fRec61[1] + fConst20 * fTemp48) - fRec61[1];
			float fRec62 = fTemp48;
			float fTemp49 = fRec63[1] + fConst25 * (fTemp41 + fConst24 * fRec63[1] - fRec64[1]);
			fRec63[0] = 2.0f * fTemp49 - fRec63[1];
			fRec64[0] = 2.0f * (fRec64[1] + fConst23 * fTemp49) - fRec64[1];
			float fRec65 = fTemp49;
			output1[i0] = FAUSTFLOAT(0.9f * (fRec65 * (1.0f - fSlow7 * (fSlow66 * fTemp39 + fSlow65 * ftbl0Fv_tremfreqSIG0[iTemp38] + 1.0f)) + fRec62 * (1.0f - fSlow7 * (fSlow64 * fTemp35 + fSlow63 * fTemp34 + 1.0f)) + fRec59 * (1.0f - fSlow7 * (fSlow61 * fTemp29 + fSlow60 * fTemp30 + 1.0f)) + fRec56 * (1.0f - fSlow7 * (fSlow58 * fTemp24 + fSlow57 * fTemp25 + 1.0f)) + fRec53 * (1.0f - fSlow7 * (fSlow55 * fTemp20 + fSlow54 * fTemp19 + 1.0f)) + fRec50 * (1.0f - fSlow7 * (fSlow52 * fTemp15 + fSlow51 * fTemp14 + 1.0f)) + fRec47 * (1.0f - fSlow7 * (fSlow49 * fTemp10 + fSlow48 * fTemp9 + 1.0f)) + fRec44 * (1.0f - fSlow7 * (fSlow46 * fTemp4 + fSlow45 * fTemp3 + 1.0f))));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			iRec17[1] = iRec17[0];
			iRec18[1] = iRec18[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			iRec22[1] = iRec22[0];
			iRec23[1] = iRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			iRec27[1] = iRec27[0];
			iRec28[1] = iRec28[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			iRec32[1] = iRec32[0];
			iRec33[1] = iRec33[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			iRec37[1] = iRec37[0];
			iRec38[1] = iRec38[0];
			fRec39[1] = fRec39[0];
			fRec40[1] = fRec40[0];
			fRec42[1] = fRec42[0];
			fRec43[1] = fRec43[0];
			fRec45[1] = fRec45[0];
			fRec46[1] = fRec46[0];
			fRec48[1] = fRec48[0];
			fRec49[1] = fRec49[0];
			fRec51[1] = fRec51[0];
			fRec52[1] = fRec52[0];
			fRec54[1] = fRec54[0];
			fRec55[1] = fRec55[0];
			fRec57[1] = fRec57[0];
			fRec58[1] = fRec58[0];
			fRec60[1] = fRec60[0];
			fRec61[1] = fRec61[0];
			fRec63[1] = fRec63[0];
			fRec64[1] = fRec64[0];
		}
	}
};
dsp* makeFv_tremfreq()    { return new Fv_tremfreq(); }

class Fv_specgate : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst4;
	float fConst5;
	float fRec0[2];
	int iVec0[2];
	float fRec4[2];
	float fConst6;
	float fConst7;
	float fConst8;
	float fRec6[2];
	float fRec7[2];
	float fRec5[2];
	int iVec1[2];
	float fRec9[2];
	float fConst9;
	float fConst10;
	float fConst11;
	float fRec11[2];
	float fRec12[2];
	float fRec10[2];
	int iVec2[2];
	float fRec14[2];
	float fConst12;
	float fConst13;
	float fConst14;
	float fRec16[2];
	float fRec17[2];
	float fRec15[2];
	int iVec3[2];
	float fRec19[2];
	float fConst15;
	float fConst16;
	float fConst17;
	float fRec21[2];
	float fRec22[2];
	float fRec20[2];
	int iVec4[2];
	float fRec24[2];
	float fConst18;
	float fConst19;
	float fConst20;
	float fRec26[2];
	float fRec27[2];
	float fRec25[2];
	int iVec5[2];
	float fRec29[2];
	float fConst21;
	float fConst22;
	float fConst23;
	float fRec31[2];
	float fRec32[2];
	float fRec30[2];
	int iVec6[2];
	float fRec34[2];
	float fConst24;
	float fConst25;
	float fConst26;
	float fRec36[2];
	float fRec37[2];
	float fRec35[2];
	int iVec7[2];
	float fRec39[2];
	float fConst27;
	float fConst28;
	float fConst29;
	float fRec41[2];
	float fRec42[2];
	float fRec40[2];
	int iVec8[2];
	float fRec44[2];
	float fConst30;
	float fConst31;
	float fConst32;
	float fRec46[2];
	float fRec47[2];
	float fRec45[2];
	int iVec9[2];
	float fRec49[2];
	float fConst33;
	float fConst34;
	float fConst35;
	float fRec51[2];
	float fRec52[2];
	float fRec50[2];
	int iVec10[2];
	float fRec54[2];
	float fConst36;
	float fConst37;
	float fConst38;
	float fRec56[2];
	float fRec57[2];
	float fRec55[2];
	int iVec11[2];
	float fRec59[2];
	float fRec61[2];
	float fRec62[2];
	float fRec60[2];
	int iVec12[2];
	float fRec64[2];
	float fRec66[2];
	float fRec67[2];
	float fRec65[2];
	int iVec13[2];
	float fRec69[2];
	float fRec71[2];
	float fRec72[2];
	float fRec70[2];
	int iVec14[2];
	float fRec74[2];
	float fRec76[2];
	float fRec77[2];
	float fRec75[2];
	int iVec15[2];
	float fRec79[2];
	float fRec81[2];
	float fRec82[2];
	float fRec80[2];
	int iVec16[2];
	float fRec84[2];
	float fRec86[2];
	float fRec87[2];
	float fRec85[2];
	int iVec17[2];
	float fRec89[2];
	float fRec91[2];
	float fRec92[2];
	float fRec90[2];
	int iVec18[2];
	float fRec94[2];
	float fRec96[2];
	float fRec97[2];
	float fRec95[2];
	int iVec19[2];
	float fRec99[2];
	float fRec101[2];
	float fRec102[2];
	float fRec100[2];
	int iVec20[2];
	float fRec104[2];
	float fRec106[2];
	float fRec107[2];
	float fRec105[2];
	int iVec21[2];
	float fRec109[2];
	float fRec111[2];
	float fRec112[2];
	float fRec110[2];
	int iVec22[2];
	float fRec114[2];
	float fRec116[2];
	float fRec117[2];
	float fRec115[2];
	int iVec23[2];
	float fRec119[2];
 public:
	Fv_specgate() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(35078.504f / fConst0, 1.5676547f)));
		fConst2 = -0.3846154f - fConst1;
		fConst3 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * (fConst1 + 0.3846154f) + 1.0f));
		fConst4 = 1.0f / fConst0;
		fConst5 = std::exp(-(5e+02f / fConst0));
		fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(22631.293f / fConst0, 1.5676547f)));
		fConst7 = -0.3846154f - fConst6;
		fConst8 = fConst6 * std::min<float>(3.4028235e+38f, 1.0f / (fConst6 * (fConst6 + 0.3846154f) + 1.0f));
		fConst9 = std::tan(std::max<float>(0.0f, std::min<float>(14600.834f / fConst0, 1.5676547f)));
		fConst10 = -0.3846154f - fConst9;
		fConst11 = fConst9 * std::min<float>(3.4028235e+38f, 1.0f / (fConst9 * (fConst9 + 0.3846154f) + 1.0f));
		fConst12 = std::tan(std::max<float>(0.0f, std::min<float>(9419.893f / fConst0, 1.5676547f)));
		fConst13 = -0.3846154f - fConst12;
		fConst14 = fConst12 * std::min<float>(3.4028235e+38f, 1.0f / (fConst12 * (fConst12 + 0.3846154f) + 1.0f));
		fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(6077.35f / fConst0, 1.5676547f)));
		fConst16 = -0.3846154f - fConst15;
		fConst17 = fConst15 * std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst15 + 0.3846154f) + 1.0f));
		fConst18 = std::tan(std::max<float>(0.0f, std::min<float>(3920.871f / fConst0, 1.5676547f)));
		fConst19 = -0.3846154f - fConst18;
		fConst20 = fConst18 * std::min<float>(3.4028235e+38f, 1.0f / (fConst18 * (fConst18 + 0.3846154f) + 1.0f));
		fConst21 = std::tan(std::max<float>(0.0f, std::min<float>(2529.5942f / fConst0, 1.5676547f)));
		fConst22 = -0.3846154f - fConst21;
		fConst23 = fConst21 * std::min<float>(3.4028235e+38f, 1.0f / (fConst21 * (fConst21 + 0.3846154f) + 1.0f));
		fConst24 = std::tan(std::max<float>(0.0f, std::min<float>(1631.9963f / fConst0, 1.5676547f)));
		fConst25 = -0.3846154f - fConst24;
		fConst26 = fConst24 * std::min<float>(3.4028235e+38f, 1.0f / (fConst24 * (fConst24 + 0.3846154f) + 1.0f));
		fConst27 = std::tan(std::max<float>(0.0f, std::min<float>(1052.9009f / fConst0, 1.5676547f)));
		fConst28 = -0.3846154f - fConst27;
		fConst29 = fConst27 * std::min<float>(3.4028235e+38f, 1.0f / (fConst27 * (fConst27 + 0.3846154f) + 1.0f));
		fConst30 = std::tan(std::max<float>(0.0f, std::min<float>(679.2909f / fConst0, 1.5676547f)));
		fConst31 = -0.3846154f - fConst30;
		fConst32 = fConst30 * std::min<float>(3.4028235e+38f, 1.0f / (fConst30 * (fConst30 + 0.3846154f) + 1.0f));
		fConst33 = std::tan(std::max<float>(0.0f, std::min<float>(438.25217f / fConst0, 1.5676547f)));
		fConst34 = -0.3846154f - fConst33;
		fConst35 = fConst33 * std::min<float>(3.4028235e+38f, 1.0f / (fConst33 * (fConst33 + 0.3846154f) + 1.0f));
		fConst36 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst37 = -0.3846154f - fConst36;
		fConst38 = fConst36 * std::min<float>(3.4028235e+38f, 1.0f / (fConst36 * (fConst36 + 0.3846154f) + 1.0f));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.03f);
		fHslider1 = FAUSTFLOAT(0.06f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iVec0[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec4[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec6[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec7[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec1[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec9[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec11[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec12[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec10[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iVec2[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec14[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec16[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec17[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec15[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iVec3[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec19[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec21[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec22[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec20[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			iVec4[l23] = 0;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec24[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec26[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec27[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec25[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			iVec5[l28] = 0;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec29[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec31[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec32[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec30[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			iVec6[l33] = 0;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec34[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec36[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec37[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec35[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			iVec7[l38] = 0;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec39[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec41[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec42[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec40[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			iVec8[l43] = 0;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec44[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec46[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec47[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec45[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			iVec9[l48] = 0;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec49[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec51[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec52[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec50[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			iVec10[l53] = 0;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec54[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec56[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec57[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec55[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			iVec11[l58] = 0;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec59[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec61[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec62[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec60[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			iVec12[l63] = 0;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec64[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec66[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec67[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec65[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			iVec13[l68] = 0;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec69[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec71[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec72[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec70[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			iVec14[l73] = 0;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec74[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec76[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec77[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec75[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			iVec15[l78] = 0;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec79[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec81[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec82[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec80[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			iVec16[l83] = 0;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec84[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fRec86[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec87[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec85[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			iVec17[l88] = 0;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec89[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec91[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec92[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec90[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			iVec18[l93] = 0;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec94[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fRec96[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			fRec97[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			fRec95[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			iVec19[l98] = 0;
		}
		for (int l99 = 0; l99 < 2; l99 = l99 + 1) {
			fRec99[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = l100 + 1) {
			fRec101[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = l101 + 1) {
			fRec102[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = l102 + 1) {
			fRec100[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 2; l103 = l103 + 1) {
			iVec20[l103] = 0;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			fRec104[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = l105 + 1) {
			fRec106[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = l106 + 1) {
			fRec107[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec105[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = l108 + 1) {
			iVec21[l108] = 0;
		}
		for (int l109 = 0; l109 < 2; l109 = l109 + 1) {
			fRec109[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 2; l110 = l110 + 1) {
			fRec111[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = l111 + 1) {
			fRec112[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			fRec110[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = l113 + 1) {
			iVec22[l113] = 0;
		}
		for (int l114 = 0; l114 < 2; l114 = l114 + 1) {
			fRec114[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 2; l115 = l115 + 1) {
			fRec116[l115] = 0.0f;
		}
		for (int l116 = 0; l116 < 2; l116 = l116 + 1) {
			fRec117[l116] = 0.0f;
		}
		for (int l117 = 0; l117 < 2; l117 = l117 + 1) {
			fRec115[l117] = 0.0f;
		}
		for (int l118 = 0; l118 < 2; l118 = l118 + 1) {
			iVec23[l118] = 0;
		}
		for (int l119 = 0; l119 < 2; l119 = l119 + 1) {
			fRec119[l119] = 0.0f;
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
	virtual Fv_specgate* clone() {
		return new Fv_specgate();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Hold", &fHslider1, FAUSTFLOAT(0.06f), FAUSTFLOAT(0.005f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.000595f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Threshold", &fHslider0, FAUSTFLOAT(0.03f), FAUSTFLOAT(0.001f), FAUSTFLOAT(0.3f), FAUSTFLOAT(0.000299f));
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
			float fTemp1 = fRec1[1] + fConst3 * (fTemp0 + fConst2 * fRec1[1] - fRec2[1]);
			fRec1[0] = 2.0f * fTemp1 - fRec1[1];
			fRec2[0] = 2.0f * (fRec2[1] + fConst1 * fTemp1) - fRec2[1];
			float fRec3 = fTemp1;
			float fTemp2 = std::fabs(fRec3);
			float fTemp3 = ((fTemp2 > fRec0[1]) ? fConst5 : fSlow3);
			fRec0[0] = fTemp2 * (1.0f - fTemp3) + fRec0[1] * fTemp3;
			int iTemp4 = fRec0[0] > fSlow0;
			iVec0[0] = iTemp4;
			fRec4[0] = 0.99f * (fRec4[1] + std::min<float>(3.4028235e+38f, float(iVec0[1] - iTemp4)));
			float fTemp5 = fRec6[1] + fConst8 * (fTemp0 + fConst7 * fRec6[1] - fRec7[1]);
			fRec6[0] = 2.0f * fTemp5 - fRec6[1];
			fRec7[0] = 2.0f * (fRec7[1] + fConst6 * fTemp5) - fRec7[1];
			float fRec8 = fTemp5;
			float fTemp6 = std::fabs(fRec8);
			float fTemp7 = ((fTemp6 > fRec5[1]) ? fConst5 : fSlow3);
			fRec5[0] = fTemp6 * (1.0f - fTemp7) + fRec5[1] * fTemp7;
			int iTemp8 = fRec5[0] > fSlow0;
			iVec1[0] = iTemp8;
			fRec9[0] = 0.99f * (fRec9[1] + std::min<float>(3.4028235e+38f, float(iVec1[1] - iTemp8)));
			float fTemp9 = fRec11[1] + fConst11 * (fTemp0 + fConst10 * fRec11[1] - fRec12[1]);
			fRec11[0] = 2.0f * fTemp9 - fRec11[1];
			fRec12[0] = 2.0f * (fRec12[1] + fConst9 * fTemp9) - fRec12[1];
			float fRec13 = fTemp9;
			float fTemp10 = std::fabs(fRec13);
			float fTemp11 = ((fTemp10 > fRec10[1]) ? fConst5 : fSlow3);
			fRec10[0] = fTemp10 * (1.0f - fTemp11) + fRec10[1] * fTemp11;
			int iTemp12 = fRec10[0] > fSlow0;
			iVec2[0] = iTemp12;
			fRec14[0] = 0.99f * (fRec14[1] + std::min<float>(3.4028235e+38f, float(iVec2[1] - iTemp12)));
			float fTemp13 = fRec16[1] + fConst14 * (fTemp0 + fConst13 * fRec16[1] - fRec17[1]);
			fRec16[0] = 2.0f * fTemp13 - fRec16[1];
			fRec17[0] = 2.0f * (fRec17[1] + fConst12 * fTemp13) - fRec17[1];
			float fRec18 = fTemp13;
			float fTemp14 = std::fabs(fRec18);
			float fTemp15 = ((fTemp14 > fRec15[1]) ? fConst5 : fSlow3);
			fRec15[0] = fTemp14 * (1.0f - fTemp15) + fRec15[1] * fTemp15;
			int iTemp16 = fRec15[0] > fSlow0;
			iVec3[0] = iTemp16;
			fRec19[0] = 0.99f * (fRec19[1] + std::min<float>(3.4028235e+38f, float(iVec3[1] - iTemp16)));
			float fTemp17 = fRec21[1] + fConst17 * (fTemp0 + fConst16 * fRec21[1] - fRec22[1]);
			fRec21[0] = 2.0f * fTemp17 - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] + fConst15 * fTemp17) - fRec22[1];
			float fRec23 = fTemp17;
			float fTemp18 = std::fabs(fRec23);
			float fTemp19 = ((fTemp18 > fRec20[1]) ? fConst5 : fSlow3);
			fRec20[0] = fTemp18 * (1.0f - fTemp19) + fRec20[1] * fTemp19;
			int iTemp20 = fRec20[0] > fSlow0;
			iVec4[0] = iTemp20;
			fRec24[0] = 0.99f * (fRec24[1] + std::min<float>(3.4028235e+38f, float(iVec4[1] - iTemp20)));
			float fTemp21 = fRec26[1] + fConst20 * (fTemp0 + fConst19 * fRec26[1] - fRec27[1]);
			fRec26[0] = 2.0f * fTemp21 - fRec26[1];
			fRec27[0] = 2.0f * (fRec27[1] + fConst18 * fTemp21) - fRec27[1];
			float fRec28 = fTemp21;
			float fTemp22 = std::fabs(fRec28);
			float fTemp23 = ((fTemp22 > fRec25[1]) ? fConst5 : fSlow3);
			fRec25[0] = fTemp22 * (1.0f - fTemp23) + fRec25[1] * fTemp23;
			int iTemp24 = fRec25[0] > fSlow0;
			iVec5[0] = iTemp24;
			fRec29[0] = 0.99f * (fRec29[1] + std::min<float>(3.4028235e+38f, float(iVec5[1] - iTemp24)));
			float fTemp25 = fRec31[1] + fConst23 * (fTemp0 + fConst22 * fRec31[1] - fRec32[1]);
			fRec31[0] = 2.0f * fTemp25 - fRec31[1];
			fRec32[0] = 2.0f * (fRec32[1] + fConst21 * fTemp25) - fRec32[1];
			float fRec33 = fTemp25;
			float fTemp26 = std::fabs(fRec33);
			float fTemp27 = ((fTemp26 > fRec30[1]) ? fConst5 : fSlow3);
			fRec30[0] = fTemp26 * (1.0f - fTemp27) + fRec30[1] * fTemp27;
			int iTemp28 = fRec30[0] > fSlow0;
			iVec6[0] = iTemp28;
			fRec34[0] = 0.99f * (fRec34[1] + std::min<float>(3.4028235e+38f, float(iVec6[1] - iTemp28)));
			float fTemp29 = fRec36[1] + fConst26 * (fTemp0 + fConst25 * fRec36[1] - fRec37[1]);
			fRec36[0] = 2.0f * fTemp29 - fRec36[1];
			fRec37[0] = 2.0f * (fRec37[1] + fConst24 * fTemp29) - fRec37[1];
			float fRec38 = fTemp29;
			float fTemp30 = std::fabs(fRec38);
			float fTemp31 = ((fTemp30 > fRec35[1]) ? fConst5 : fSlow3);
			fRec35[0] = fTemp30 * (1.0f - fTemp31) + fRec35[1] * fTemp31;
			int iTemp32 = fRec35[0] > fSlow0;
			iVec7[0] = iTemp32;
			fRec39[0] = 0.99f * (fRec39[1] + std::min<float>(3.4028235e+38f, float(iVec7[1] - iTemp32)));
			float fTemp33 = fRec41[1] + fConst29 * (fTemp0 + fConst28 * fRec41[1] - fRec42[1]);
			fRec41[0] = 2.0f * fTemp33 - fRec41[1];
			fRec42[0] = 2.0f * (fRec42[1] + fConst27 * fTemp33) - fRec42[1];
			float fRec43 = fTemp33;
			float fTemp34 = std::fabs(fRec43);
			float fTemp35 = ((fTemp34 > fRec40[1]) ? fConst5 : fSlow3);
			fRec40[0] = fTemp34 * (1.0f - fTemp35) + fRec40[1] * fTemp35;
			int iTemp36 = fRec40[0] > fSlow0;
			iVec8[0] = iTemp36;
			fRec44[0] = 0.99f * (fRec44[1] + std::min<float>(3.4028235e+38f, float(iVec8[1] - iTemp36)));
			float fTemp37 = fRec46[1] + fConst32 * (fTemp0 + fConst31 * fRec46[1] - fRec47[1]);
			fRec46[0] = 2.0f * fTemp37 - fRec46[1];
			fRec47[0] = 2.0f * (fRec47[1] + fConst30 * fTemp37) - fRec47[1];
			float fRec48 = fTemp37;
			float fTemp38 = std::fabs(fRec48);
			float fTemp39 = ((fTemp38 > fRec45[1]) ? fConst5 : fSlow3);
			fRec45[0] = fTemp38 * (1.0f - fTemp39) + fRec45[1] * fTemp39;
			int iTemp40 = fRec45[0] > fSlow0;
			iVec9[0] = iTemp40;
			fRec49[0] = 0.99f * (fRec49[1] + std::min<float>(3.4028235e+38f, float(iVec9[1] - iTemp40)));
			float fTemp41 = fRec51[1] + fConst35 * (fTemp0 + fConst34 * fRec51[1] - fRec52[1]);
			fRec51[0] = 2.0f * fTemp41 - fRec51[1];
			fRec52[0] = 2.0f * (fRec52[1] + fConst33 * fTemp41) - fRec52[1];
			float fRec53 = fTemp41;
			float fTemp42 = std::fabs(fRec53);
			float fTemp43 = ((fTemp42 > fRec50[1]) ? fConst5 : fSlow3);
			fRec50[0] = fTemp42 * (1.0f - fTemp43) + fRec50[1] * fTemp43;
			int iTemp44 = fRec50[0] > fSlow0;
			iVec10[0] = iTemp44;
			fRec54[0] = 0.99f * (fRec54[1] + std::min<float>(3.4028235e+38f, float(iVec10[1] - iTemp44)));
			float fTemp45 = fRec56[1] + fConst38 * (fTemp0 + fConst37 * fRec56[1] - fRec57[1]);
			fRec56[0] = 2.0f * fTemp45 - fRec56[1];
			fRec57[0] = 2.0f * (fRec57[1] + fConst36 * fTemp45) - fRec57[1];
			float fRec58 = fTemp45;
			float fTemp46 = std::fabs(fRec58);
			float fTemp47 = ((fTemp46 > fRec55[1]) ? fConst5 : fSlow3);
			fRec55[0] = fTemp46 * (1.0f - fTemp47) + fRec55[1] * fTemp47;
			int iTemp48 = fRec55[0] > fSlow0;
			iVec11[0] = iTemp48;
			fRec59[0] = 0.99f * (fRec59[1] + std::min<float>(3.4028235e+38f, float(iVec11[1] - iTemp48)));
			output0[i0] = FAUSTFLOAT(0.9f * (fRec58 * (fRec59[0] + float(iTemp48)) + fRec53 * (fRec54[0] + float(iTemp44)) + fRec48 * (fRec49[0] + float(iTemp40)) + fRec43 * (fRec44[0] + float(iTemp36)) + fRec38 * (fRec39[0] + float(iTemp32)) + fRec33 * (fRec34[0] + float(iTemp28)) + fRec28 * (fRec29[0] + float(iTemp24)) + fRec23 * (fRec24[0] + float(iTemp20)) + fRec18 * (fRec19[0] + float(iTemp16)) + fRec13 * (fRec14[0] + float(iTemp12)) + fRec8 * (fRec9[0] + float(iTemp8)) + fRec3 * (fRec4[0] + float(iTemp4))));
			float fTemp49 = float(input1[i0]);
			float fTemp50 = fRec61[1] + fConst3 * (fTemp49 + fConst2 * fRec61[1] - fRec62[1]);
			fRec61[0] = 2.0f * fTemp50 - fRec61[1];
			fRec62[0] = 2.0f * (fRec62[1] + fConst1 * fTemp50) - fRec62[1];
			float fRec63 = fTemp50;
			float fTemp51 = std::fabs(fRec63);
			float fTemp52 = ((fTemp51 > fRec60[1]) ? fConst5 : fSlow3);
			fRec60[0] = fTemp51 * (1.0f - fTemp52) + fRec60[1] * fTemp52;
			int iTemp53 = fRec60[0] > fSlow0;
			iVec12[0] = iTemp53;
			fRec64[0] = 0.99f * (fRec64[1] + std::min<float>(3.4028235e+38f, float(iVec12[1] - iTemp53)));
			float fTemp54 = fRec66[1] + fConst8 * (fTemp49 + fConst7 * fRec66[1] - fRec67[1]);
			fRec66[0] = 2.0f * fTemp54 - fRec66[1];
			fRec67[0] = 2.0f * (fRec67[1] + fConst6 * fTemp54) - fRec67[1];
			float fRec68 = fTemp54;
			float fTemp55 = std::fabs(fRec68);
			float fTemp56 = ((fTemp55 > fRec65[1]) ? fConst5 : fSlow3);
			fRec65[0] = fTemp55 * (1.0f - fTemp56) + fRec65[1] * fTemp56;
			int iTemp57 = fRec65[0] > fSlow0;
			iVec13[0] = iTemp57;
			fRec69[0] = 0.99f * (fRec69[1] + std::min<float>(3.4028235e+38f, float(iVec13[1] - iTemp57)));
			float fTemp58 = fRec71[1] + fConst11 * (fTemp49 + fConst10 * fRec71[1] - fRec72[1]);
			fRec71[0] = 2.0f * fTemp58 - fRec71[1];
			fRec72[0] = 2.0f * (fRec72[1] + fConst9 * fTemp58) - fRec72[1];
			float fRec73 = fTemp58;
			float fTemp59 = std::fabs(fRec73);
			float fTemp60 = ((fTemp59 > fRec70[1]) ? fConst5 : fSlow3);
			fRec70[0] = fTemp59 * (1.0f - fTemp60) + fRec70[1] * fTemp60;
			int iTemp61 = fRec70[0] > fSlow0;
			iVec14[0] = iTemp61;
			fRec74[0] = 0.99f * (fRec74[1] + std::min<float>(3.4028235e+38f, float(iVec14[1] - iTemp61)));
			float fTemp62 = fRec76[1] + fConst14 * (fTemp49 + fConst13 * fRec76[1] - fRec77[1]);
			fRec76[0] = 2.0f * fTemp62 - fRec76[1];
			fRec77[0] = 2.0f * (fRec77[1] + fConst12 * fTemp62) - fRec77[1];
			float fRec78 = fTemp62;
			float fTemp63 = std::fabs(fRec78);
			float fTemp64 = ((fTemp63 > fRec75[1]) ? fConst5 : fSlow3);
			fRec75[0] = fTemp63 * (1.0f - fTemp64) + fRec75[1] * fTemp64;
			int iTemp65 = fRec75[0] > fSlow0;
			iVec15[0] = iTemp65;
			fRec79[0] = 0.99f * (fRec79[1] + std::min<float>(3.4028235e+38f, float(iVec15[1] - iTemp65)));
			float fTemp66 = fRec81[1] + fConst17 * (fTemp49 + fConst16 * fRec81[1] - fRec82[1]);
			fRec81[0] = 2.0f * fTemp66 - fRec81[1];
			fRec82[0] = 2.0f * (fRec82[1] + fConst15 * fTemp66) - fRec82[1];
			float fRec83 = fTemp66;
			float fTemp67 = std::fabs(fRec83);
			float fTemp68 = ((fTemp67 > fRec80[1]) ? fConst5 : fSlow3);
			fRec80[0] = fTemp67 * (1.0f - fTemp68) + fRec80[1] * fTemp68;
			int iTemp69 = fRec80[0] > fSlow0;
			iVec16[0] = iTemp69;
			fRec84[0] = 0.99f * (fRec84[1] + std::min<float>(3.4028235e+38f, float(iVec16[1] - iTemp69)));
			float fTemp70 = fRec86[1] + fConst20 * (fTemp49 + fConst19 * fRec86[1] - fRec87[1]);
			fRec86[0] = 2.0f * fTemp70 - fRec86[1];
			fRec87[0] = 2.0f * (fRec87[1] + fConst18 * fTemp70) - fRec87[1];
			float fRec88 = fTemp70;
			float fTemp71 = std::fabs(fRec88);
			float fTemp72 = ((fTemp71 > fRec85[1]) ? fConst5 : fSlow3);
			fRec85[0] = fTemp71 * (1.0f - fTemp72) + fRec85[1] * fTemp72;
			int iTemp73 = fRec85[0] > fSlow0;
			iVec17[0] = iTemp73;
			fRec89[0] = 0.99f * (fRec89[1] + std::min<float>(3.4028235e+38f, float(iVec17[1] - iTemp73)));
			float fTemp74 = fRec91[1] + fConst23 * (fTemp49 + fConst22 * fRec91[1] - fRec92[1]);
			fRec91[0] = 2.0f * fTemp74 - fRec91[1];
			fRec92[0] = 2.0f * (fRec92[1] + fConst21 * fTemp74) - fRec92[1];
			float fRec93 = fTemp74;
			float fTemp75 = std::fabs(fRec93);
			float fTemp76 = ((fTemp75 > fRec90[1]) ? fConst5 : fSlow3);
			fRec90[0] = fTemp75 * (1.0f - fTemp76) + fRec90[1] * fTemp76;
			int iTemp77 = fRec90[0] > fSlow0;
			iVec18[0] = iTemp77;
			fRec94[0] = 0.99f * (fRec94[1] + std::min<float>(3.4028235e+38f, float(iVec18[1] - iTemp77)));
			float fTemp78 = fRec96[1] + fConst26 * (fTemp49 + fConst25 * fRec96[1] - fRec97[1]);
			fRec96[0] = 2.0f * fTemp78 - fRec96[1];
			fRec97[0] = 2.0f * (fRec97[1] + fConst24 * fTemp78) - fRec97[1];
			float fRec98 = fTemp78;
			float fTemp79 = std::fabs(fRec98);
			float fTemp80 = ((fTemp79 > fRec95[1]) ? fConst5 : fSlow3);
			fRec95[0] = fTemp79 * (1.0f - fTemp80) + fRec95[1] * fTemp80;
			int iTemp81 = fRec95[0] > fSlow0;
			iVec19[0] = iTemp81;
			fRec99[0] = 0.99f * (fRec99[1] + std::min<float>(3.4028235e+38f, float(iVec19[1] - iTemp81)));
			float fTemp82 = fRec101[1] + fConst29 * (fTemp49 + fConst28 * fRec101[1] - fRec102[1]);
			fRec101[0] = 2.0f * fTemp82 - fRec101[1];
			fRec102[0] = 2.0f * (fRec102[1] + fConst27 * fTemp82) - fRec102[1];
			float fRec103 = fTemp82;
			float fTemp83 = std::fabs(fRec103);
			float fTemp84 = ((fTemp83 > fRec100[1]) ? fConst5 : fSlow3);
			fRec100[0] = fTemp83 * (1.0f - fTemp84) + fRec100[1] * fTemp84;
			int iTemp85 = fRec100[0] > fSlow0;
			iVec20[0] = iTemp85;
			fRec104[0] = 0.99f * (fRec104[1] + std::min<float>(3.4028235e+38f, float(iVec20[1] - iTemp85)));
			float fTemp86 = fRec106[1] + fConst32 * (fTemp49 + fConst31 * fRec106[1] - fRec107[1]);
			fRec106[0] = 2.0f * fTemp86 - fRec106[1];
			fRec107[0] = 2.0f * (fRec107[1] + fConst30 * fTemp86) - fRec107[1];
			float fRec108 = fTemp86;
			float fTemp87 = std::fabs(fRec108);
			float fTemp88 = ((fTemp87 > fRec105[1]) ? fConst5 : fSlow3);
			fRec105[0] = fTemp87 * (1.0f - fTemp88) + fRec105[1] * fTemp88;
			int iTemp89 = fRec105[0] > fSlow0;
			iVec21[0] = iTemp89;
			fRec109[0] = 0.99f * (fRec109[1] + std::min<float>(3.4028235e+38f, float(iVec21[1] - iTemp89)));
			float fTemp90 = fRec111[1] + fConst35 * (fTemp49 + fConst34 * fRec111[1] - fRec112[1]);
			fRec111[0] = 2.0f * fTemp90 - fRec111[1];
			fRec112[0] = 2.0f * (fRec112[1] + fConst33 * fTemp90) - fRec112[1];
			float fRec113 = fTemp90;
			float fTemp91 = std::fabs(fRec113);
			float fTemp92 = ((fTemp91 > fRec110[1]) ? fConst5 : fSlow3);
			fRec110[0] = fTemp91 * (1.0f - fTemp92) + fRec110[1] * fTemp92;
			int iTemp93 = fRec110[0] > fSlow0;
			iVec22[0] = iTemp93;
			fRec114[0] = 0.99f * (fRec114[1] + std::min<float>(3.4028235e+38f, float(iVec22[1] - iTemp93)));
			float fTemp94 = fRec116[1] + fConst38 * (fTemp49 + fConst37 * fRec116[1] - fRec117[1]);
			fRec116[0] = 2.0f * fTemp94 - fRec116[1];
			fRec117[0] = 2.0f * (fRec117[1] + fConst36 * fTemp94) - fRec117[1];
			float fRec118 = fTemp94;
			float fTemp95 = std::fabs(fRec118);
			float fTemp96 = ((fTemp95 > fRec115[1]) ? fConst5 : fSlow3);
			fRec115[0] = fTemp95 * (1.0f - fTemp96) + fRec115[1] * fTemp96;
			int iTemp97 = fRec115[0] > fSlow0;
			iVec23[0] = iTemp97;
			fRec119[0] = 0.99f * (fRec119[1] + std::min<float>(3.4028235e+38f, float(iVec23[1] - iTemp97)));
			output1[i0] = FAUSTFLOAT(0.9f * (fRec118 * (fRec119[0] + float(iTemp97)) + fRec113 * (fRec114[0] + float(iTemp93)) + fRec108 * (fRec109[0] + float(iTemp89)) + fRec103 * (fRec104[0] + float(iTemp85)) + fRec98 * (fRec99[0] + float(iTemp81)) + fRec93 * (fRec94[0] + float(iTemp77)) + fRec88 * (fRec89[0] + float(iTemp73)) + fRec83 * (fRec84[0] + float(iTemp69)) + fRec78 * (fRec79[0] + float(iTemp65)) + fRec73 * (fRec74[0] + float(iTemp61)) + fRec68 * (fRec69[0] + float(iTemp57)) + fRec63 * (fRec64[0] + float(iTemp53))));
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			iVec0[1] = iVec0[0];
			fRec4[1] = fRec4[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec5[1] = fRec5[0];
			iVec1[1] = iVec1[0];
			fRec9[1] = fRec9[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec10[1] = fRec10[0];
			iVec2[1] = iVec2[0];
			fRec14[1] = fRec14[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec15[1] = fRec15[0];
			iVec3[1] = iVec3[0];
			fRec19[1] = fRec19[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec20[1] = fRec20[0];
			iVec4[1] = iVec4[0];
			fRec24[1] = fRec24[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec25[1] = fRec25[0];
			iVec5[1] = iVec5[0];
			fRec29[1] = fRec29[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec30[1] = fRec30[0];
			iVec6[1] = iVec6[0];
			fRec34[1] = fRec34[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec35[1] = fRec35[0];
			iVec7[1] = iVec7[0];
			fRec39[1] = fRec39[0];
			fRec41[1] = fRec41[0];
			fRec42[1] = fRec42[0];
			fRec40[1] = fRec40[0];
			iVec8[1] = iVec8[0];
			fRec44[1] = fRec44[0];
			fRec46[1] = fRec46[0];
			fRec47[1] = fRec47[0];
			fRec45[1] = fRec45[0];
			iVec9[1] = iVec9[0];
			fRec49[1] = fRec49[0];
			fRec51[1] = fRec51[0];
			fRec52[1] = fRec52[0];
			fRec50[1] = fRec50[0];
			iVec10[1] = iVec10[0];
			fRec54[1] = fRec54[0];
			fRec56[1] = fRec56[0];
			fRec57[1] = fRec57[0];
			fRec55[1] = fRec55[0];
			iVec11[1] = iVec11[0];
			fRec59[1] = fRec59[0];
			fRec61[1] = fRec61[0];
			fRec62[1] = fRec62[0];
			fRec60[1] = fRec60[0];
			iVec12[1] = iVec12[0];
			fRec64[1] = fRec64[0];
			fRec66[1] = fRec66[0];
			fRec67[1] = fRec67[0];
			fRec65[1] = fRec65[0];
			iVec13[1] = iVec13[0];
			fRec69[1] = fRec69[0];
			fRec71[1] = fRec71[0];
			fRec72[1] = fRec72[0];
			fRec70[1] = fRec70[0];
			iVec14[1] = iVec14[0];
			fRec74[1] = fRec74[0];
			fRec76[1] = fRec76[0];
			fRec77[1] = fRec77[0];
			fRec75[1] = fRec75[0];
			iVec15[1] = iVec15[0];
			fRec79[1] = fRec79[0];
			fRec81[1] = fRec81[0];
			fRec82[1] = fRec82[0];
			fRec80[1] = fRec80[0];
			iVec16[1] = iVec16[0];
			fRec84[1] = fRec84[0];
			fRec86[1] = fRec86[0];
			fRec87[1] = fRec87[0];
			fRec85[1] = fRec85[0];
			iVec17[1] = iVec17[0];
			fRec89[1] = fRec89[0];
			fRec91[1] = fRec91[0];
			fRec92[1] = fRec92[0];
			fRec90[1] = fRec90[0];
			iVec18[1] = iVec18[0];
			fRec94[1] = fRec94[0];
			fRec96[1] = fRec96[0];
			fRec97[1] = fRec97[0];
			fRec95[1] = fRec95[0];
			iVec19[1] = iVec19[0];
			fRec99[1] = fRec99[0];
			fRec101[1] = fRec101[0];
			fRec102[1] = fRec102[0];
			fRec100[1] = fRec100[0];
			iVec20[1] = iVec20[0];
			fRec104[1] = fRec104[0];
			fRec106[1] = fRec106[0];
			fRec107[1] = fRec107[0];
			fRec105[1] = fRec105[0];
			iVec21[1] = iVec21[0];
			fRec109[1] = fRec109[0];
			fRec111[1] = fRec111[0];
			fRec112[1] = fRec112[0];
			fRec110[1] = fRec110[0];
			iVec22[1] = iVec22[0];
			fRec114[1] = fRec114[0];
			fRec116[1] = fRec116[0];
			fRec117[1] = fRec117[0];
			fRec115[1] = fRec115[0];
			iVec23[1] = iVec23[0];
			fRec119[1] = fRec119[0];
		}
	}
};
dsp* makeFv_specgate()    { return new Fv_specgate(); }

class Fv_smear : public dsp {
 private:
	float fVec0[2];
	FAUSTFLOAT fHslider0;
	float fRec29[2];
	float fRec28[2];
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
	float fRec15[2];
	float fRec14[2];
	float fRec13[2];
	float fRec12[2];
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
	FAUSTFLOAT fHslider1;
	float fVec1[2];
	float fRec59[2];
	float fRec58[2];
	float fRec57[2];
	float fRec56[2];
	float fRec55[2];
	float fRec54[2];
	float fRec53[2];
	float fRec52[2];
	float fRec51[2];
	float fRec50[2];
	float fRec49[2];
	float fRec48[2];
	float fRec47[2];
	float fRec46[2];
	float fRec45[2];
	float fRec44[2];
	float fRec43[2];
	float fRec42[2];
	float fRec41[2];
	float fRec40[2];
	float fRec39[2];
	float fRec38[2];
	float fRec37[2];
	float fRec36[2];
	float fRec35[2];
	float fRec34[2];
	float fRec33[2];
	float fRec32[2];
	float fRec31[2];
	float fRec30[2];
	int fSampleRate;
 public:
	Fv_smear() {}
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
		fHslider0 = FAUSTFLOAT(0.7f);
		fHslider1 = FAUSTFLOAT(1.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec29[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec28[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec27[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec26[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec25[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec24[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec23[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec22[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec21[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec20[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec19[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec18[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec17[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec16[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec15[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec14[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec13[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec12[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec11[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec9[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec8[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec7[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec6[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec5[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec4[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec3[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec2[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec1[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec0[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fVec1[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec59[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec58[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec57[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec56[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec55[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec54[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec53[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec52[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec51[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec50[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec49[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec48[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec47[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec46[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec45[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec44[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec43[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec42[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec41[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec40[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec39[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec38[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec37[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec36[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec35[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec34[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec33[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec32[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec31[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec30[l61] = 0.0f;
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
	virtual Fv_smear* clone() {
		return new Fv_smear();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Pull", &fHslider0, FAUSTFLOAT(0.7f), FAUSTFLOAT(-0.95f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.0019f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = 1.0f - fSlow1;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[0] = fTemp0;
			fRec29[0] = fVec0[1] + fSlow0 * (fRec29[1] - fTemp0);
			fRec28[0] = fRec29[1] + fSlow0 * (fRec28[1] - fRec29[0]);
			fRec27[0] = fRec28[1] + fSlow0 * (fRec27[1] - fRec28[0]);
			fRec26[0] = fRec27[1] + fSlow0 * (fRec26[1] - fRec27[0]);
			fRec25[0] = fRec26[1] + fSlow0 * (fRec25[1] - fRec26[0]);
			fRec24[0] = fRec25[1] + fSlow0 * (fRec24[1] - fRec25[0]);
			fRec23[0] = fRec24[1] + fSlow0 * (fRec23[1] - fRec24[0]);
			fRec22[0] = fRec23[1] + fSlow0 * (fRec22[1] - fRec23[0]);
			fRec21[0] = fRec22[1] + fSlow0 * (fRec21[1] - fRec22[0]);
			fRec20[0] = fRec21[1] + fSlow0 * (fRec20[1] - fRec21[0]);
			fRec19[0] = fRec20[1] + fSlow0 * (fRec19[1] - fRec20[0]);
			fRec18[0] = fRec19[1] + fSlow0 * (fRec18[1] - fRec19[0]);
			fRec17[0] = fRec18[1] + fSlow0 * (fRec17[1] - fRec18[0]);
			fRec16[0] = fRec17[1] + fSlow0 * (fRec16[1] - fRec17[0]);
			fRec15[0] = fRec16[1] + fSlow0 * (fRec15[1] - fRec16[0]);
			fRec14[0] = fRec15[1] + fSlow0 * (fRec14[1] - fRec15[0]);
			fRec13[0] = fRec14[1] + fSlow0 * (fRec13[1] - fRec14[0]);
			fRec12[0] = fRec13[1] + fSlow0 * (fRec12[1] - fRec13[0]);
			fRec11[0] = fRec12[1] + fSlow0 * (fRec11[1] - fRec12[0]);
			fRec10[0] = fRec11[1] + fSlow0 * (fRec10[1] - fRec11[0]);
			fRec9[0] = fRec10[1] + fSlow0 * (fRec9[1] - fRec10[0]);
			fRec8[0] = fRec9[1] + fSlow0 * (fRec8[1] - fRec9[0]);
			fRec7[0] = fRec8[1] + fSlow0 * (fRec7[1] - fRec8[0]);
			fRec6[0] = fRec7[1] + fSlow0 * (fRec6[1] - fRec7[0]);
			fRec5[0] = fRec6[1] + fSlow0 * (fRec5[1] - fRec6[0]);
			fRec4[0] = fRec5[1] + fSlow0 * (fRec4[1] - fRec5[0]);
			fRec3[0] = fRec4[1] + fSlow0 * (fRec3[1] - fRec4[0]);
			fRec2[0] = fRec3[1] + fSlow0 * (fRec2[1] - fRec3[0]);
			fRec1[0] = fRec2[1] + fSlow0 * (fRec1[1] - fRec2[0]);
			fRec0[0] = fRec1[1] + fSlow0 * (fRec0[1] - fRec1[0]);
			output0[i0] = FAUSTFLOAT(fSlow2 * fTemp0 + fSlow1 * fRec0[0]);
			float fTemp1 = float(input1[i0]);
			fVec1[0] = fTemp1;
			fRec59[0] = fVec1[1] + fSlow0 * (fRec59[1] - fTemp1);
			fRec58[0] = fRec59[1] + fSlow0 * (fRec58[1] - fRec59[0]);
			fRec57[0] = fRec58[1] + fSlow0 * (fRec57[1] - fRec58[0]);
			fRec56[0] = fRec57[1] + fSlow0 * (fRec56[1] - fRec57[0]);
			fRec55[0] = fRec56[1] + fSlow0 * (fRec55[1] - fRec56[0]);
			fRec54[0] = fRec55[1] + fSlow0 * (fRec54[1] - fRec55[0]);
			fRec53[0] = fRec54[1] + fSlow0 * (fRec53[1] - fRec54[0]);
			fRec52[0] = fRec53[1] + fSlow0 * (fRec52[1] - fRec53[0]);
			fRec51[0] = fRec52[1] + fSlow0 * (fRec51[1] - fRec52[0]);
			fRec50[0] = fRec51[1] + fSlow0 * (fRec50[1] - fRec51[0]);
			fRec49[0] = fRec50[1] + fSlow0 * (fRec49[1] - fRec50[0]);
			fRec48[0] = fRec49[1] + fSlow0 * (fRec48[1] - fRec49[0]);
			fRec47[0] = fRec48[1] + fSlow0 * (fRec47[1] - fRec48[0]);
			fRec46[0] = fRec47[1] + fSlow0 * (fRec46[1] - fRec47[0]);
			fRec45[0] = fRec46[1] + fSlow0 * (fRec45[1] - fRec46[0]);
			fRec44[0] = fRec45[1] + fSlow0 * (fRec44[1] - fRec45[0]);
			fRec43[0] = fRec44[1] + fSlow0 * (fRec43[1] - fRec44[0]);
			fRec42[0] = fRec43[1] + fSlow0 * (fRec42[1] - fRec43[0]);
			fRec41[0] = fRec42[1] + fSlow0 * (fRec41[1] - fRec42[0]);
			fRec40[0] = fRec41[1] + fSlow0 * (fRec40[1] - fRec41[0]);
			fRec39[0] = fRec40[1] + fSlow0 * (fRec39[1] - fRec40[0]);
			fRec38[0] = fRec39[1] + fSlow0 * (fRec38[1] - fRec39[0]);
			fRec37[0] = fRec38[1] + fSlow0 * (fRec37[1] - fRec38[0]);
			fRec36[0] = fRec37[1] + fSlow0 * (fRec36[1] - fRec37[0]);
			fRec35[0] = fRec36[1] + fSlow0 * (fRec35[1] - fRec36[0]);
			fRec34[0] = fRec35[1] + fSlow0 * (fRec34[1] - fRec35[0]);
			fRec33[0] = fRec34[1] + fSlow0 * (fRec33[1] - fRec34[0]);
			fRec32[0] = fRec33[1] + fSlow0 * (fRec32[1] - fRec33[0]);
			fRec31[0] = fRec32[1] + fSlow0 * (fRec31[1] - fRec32[0]);
			fRec30[0] = fRec31[1] + fSlow0 * (fRec30[1] - fRec31[0]);
			output1[i0] = FAUSTFLOAT(fSlow2 * fTemp1 + fSlow1 * fRec30[0]);
			fVec0[1] = fVec0[0];
			fRec29[1] = fRec29[0];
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
			fRec15[1] = fRec15[0];
			fRec14[1] = fRec14[0];
			fRec13[1] = fRec13[0];
			fRec12[1] = fRec12[0];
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
			fVec1[1] = fVec1[0];
			fRec59[1] = fRec59[0];
			fRec58[1] = fRec58[0];
			fRec57[1] = fRec57[0];
			fRec56[1] = fRec56[0];
			fRec55[1] = fRec55[0];
			fRec54[1] = fRec54[0];
			fRec53[1] = fRec53[0];
			fRec52[1] = fRec52[0];
			fRec51[1] = fRec51[0];
			fRec50[1] = fRec50[0];
			fRec49[1] = fRec49[0];
			fRec48[1] = fRec48[0];
			fRec47[1] = fRec47[0];
			fRec46[1] = fRec46[0];
			fRec45[1] = fRec45[0];
			fRec44[1] = fRec44[0];
			fRec43[1] = fRec43[0];
			fRec42[1] = fRec42[0];
			fRec41[1] = fRec41[0];
			fRec40[1] = fRec40[0];
			fRec39[1] = fRec39[0];
			fRec38[1] = fRec38[0];
			fRec37[1] = fRec37[0];
			fRec36[1] = fRec36[0];
			fRec35[1] = fRec35[0];
			fRec34[1] = fRec34[0];
			fRec33[1] = fRec33[0];
			fRec32[1] = fRec32[0];
			fRec31[1] = fRec31[0];
			fRec30[1] = fRec30[0];
		}
	}
};
dsp* makeFv_smear()    { return new Fv_smear(); }

class Fv_combvowelSIG0 {
  private:
	int iVec1[2];
	int iRec3[2];
  public:
	int getNumInputsFv_combvowelSIG0() {
		return 0;
	}
	int getNumOutputsFv_combvowelSIG0() {
		return 1;
	}
	void instanceInitFv_combvowelSIG0(int sample_rate) {
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec3[l2] = 0;
		}
	}
	void fillFv_combvowelSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec3[0] = (iVec1[1] + iRec3[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec3[0]));
			iVec1[1] = iVec1[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Fv_combvowelSIG0* newFv_combvowelSIG0() { return (Fv_combvowelSIG0*)new Fv_combvowelSIG0(); }
static void deleteFv_combvowelSIG0(Fv_combvowelSIG0* dsp) { delete dsp; }
static float ftbl0Fv_combvowelSIG0[65536];
class Fv_combvowel : public dsp {
 private:
	int iVec0[2];
	int IOTA0;
	int fSampleRate;
	float fConst0;
	int iConst4;
	int iConst5;
	int iRec4[2];
	int iRec5[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst6;
	float fRec1[2];
	FAUSTFLOAT fHslider4;
	float fRec0[8192];
	float fRec7[2];
	float fRec6[8192];
	FAUSTFLOAT fHslider5;
	float fRec10[2];
	float fRec9[8192];
	float fRec13[2];
	float fRec12[8192];
 public:
	Fv_combvowel() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fv_combvowelSIG0* sig0 = newFv_combvowelSIG0();
		sig0->instanceInitFv_combvowelSIG0(sample_rate);
		sig0->fillFv_combvowelSIG0(65536, ftbl0Fv_combvowelSIG0);
		deleteFv_combvowelSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = 4.3f / fConst0;
		float fConst2 = 1.0737418e+09f * (fConst1 - std::rint(fConst1));
		float fConst3 = std::floor(fConst2);
		iConst4 = int(16777216.0f * (fConst2 - fConst3));
		iConst5 = int(fConst3);
		fConst6 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.004f);
		fHslider1 = FAUSTFLOAT(1.6e+02f);
		fHslider2 = FAUSTFLOAT(1.5f);
		fHslider3 = FAUSTFLOAT(5.5e+03f);
		fHslider4 = FAUSTFLOAT(0.86f);
		fHslider5 = FAUSTFLOAT(0.55f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		IOTA0 = 0;
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec4[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec5[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 8192; l6 = l6 + 1) {
			fRec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec7[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 8192; l8 = l8 + 1) {
			fRec6[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec10[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 8192; l10 = l10 + 1) {
			fRec9[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec13[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 8192; l12 = l12 + 1) {
			fRec12[l12] = 0.0f;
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
	virtual Fv_combvowel* clone() {
		return new Fv_combvowel();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider5, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider5, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Interval", &fHslider2, FAUSTFLOAT(1.5f), FAUSTFLOAT(1.01f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00199f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tuning", &fHslider1, FAUSTFLOAT(1.6e+02f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(0.86f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Vibrato", &fHslider0, FAUSTFLOAT(0.004f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.05f), FAUSTFLOAT(5e-05f));
		ui_interface->declare(&fHslider3, "5", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider3, FAUSTFLOAT(5.5e+03f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(13.4f));
		ui_interface->declare(&fHslider4, "6", "");
		ui_interface->addHorizontalSlider("Resonance", &fHslider4, FAUSTFLOAT(0.86f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.98f), FAUSTFLOAT(0.00098f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = fConst0 / (float(fHslider2) * fSlow1);
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * float(fHslider3), 1.5676547f)));
		float fSlow4 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 + 1.0f));
		float fSlow5 = 2.0f * fSlow4;
		float fSlow6 = float(fHslider4);
		float fSlow7 = fConst0 / fSlow1;
		float fSlow8 = float(fHslider5);
		float fSlow9 = 0.4f * fSlow8;
		float fSlow10 = 1.0f - fSlow8;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iConst4 + iRec5[1];
			iRec4[0] = ((iTemp0) ? 0 : (iConst5 + iRec4[1] + (iTemp1 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = fSlow0 * ftbl0Fv_combvowelSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec4[0] >> 6)), 65535))] + 1.0f;
			float fTemp3 = std::max<float>(0.0f, std::min<float>(fSlow2 / fTemp2, 1.31e+05f));
			int iTemp4 = int(std::min<float>(131073.0f, fTemp3));
			int iTemp5 = std::min<int>(131073, std::max<int>(0, iTemp4 + 1)) + 1;
			float fTemp6 = std::floor(fTemp3);
			float fTemp7 = fTemp3 - fTemp6;
			float fTemp8 = fTemp6 + (1.0f - fTemp3);
			int iTemp9 = std::min<int>(131073, std::max<int>(0, iTemp4)) + 1;
			float fTemp10 = fRec0[(IOTA0 - iTemp9) & 8191] * fTemp8 + fTemp7 * fRec0[(IOTA0 - iTemp5) & 8191] - fRec1[1];
			fRec1[0] = fRec1[1] + fSlow5 * fTemp10;
			float fRec2 = fRec1[1] + fSlow4 * fTemp10;
			float fTemp11 = float(input0[i0]);
			fRec0[IOTA0 & 8191] = fTemp11 + fSlow6 * fRec2;
			float fTemp12 = std::max<float>(0.0f, std::min<float>(fSlow7 / fTemp2, 1.31e+05f));
			int iTemp13 = int(std::min<float>(131073.0f, fTemp12));
			int iTemp14 = std::min<int>(131073, std::max<int>(0, iTemp13 + 1)) + 1;
			float fTemp15 = std::floor(fTemp12);
			float fTemp16 = fTemp12 - fTemp15;
			float fTemp17 = fTemp15 + (1.0f - fTemp12);
			int iTemp18 = std::min<int>(131073, std::max<int>(0, iTemp13)) + 1;
			float fTemp19 = fRec6[(IOTA0 - iTemp18) & 8191] * fTemp17 + fTemp16 * fRec6[(IOTA0 - iTemp14) & 8191] - fRec7[1];
			fRec7[0] = fRec7[1] + fSlow5 * fTemp19;
			float fRec8 = fRec7[1] + fSlow4 * fTemp19;
			fRec6[IOTA0 & 8191] = fTemp11 + fSlow6 * fRec8;
			output0[i0] = FAUSTFLOAT(fSlow10 * fTemp11 + fSlow9 * (fRec6[IOTA0 & 8191] + fRec0[IOTA0 & 8191]));
			float fTemp20 = fTemp8 * fRec9[(IOTA0 - iTemp9) & 8191] + fTemp7 * fRec9[(IOTA0 - iTemp5) & 8191] - fRec10[1];
			fRec10[0] = fRec10[1] + fSlow5 * fTemp20;
			float fRec11 = fRec10[1] + fSlow4 * fTemp20;
			float fTemp21 = float(input1[i0]);
			fRec9[IOTA0 & 8191] = fTemp21 + fSlow6 * fRec11;
			float fTemp22 = fTemp17 * fRec12[(IOTA0 - iTemp18) & 8191] + fTemp16 * fRec12[(IOTA0 - iTemp14) & 8191] - fRec13[1];
			fRec13[0] = fRec13[1] + fSlow5 * fTemp22;
			float fRec14 = fRec13[1] + fSlow4 * fTemp22;
			fRec12[IOTA0 & 8191] = fTemp21 + fSlow6 * fRec14;
			output1[i0] = FAUSTFLOAT(fSlow10 * fTemp21 + fSlow9 * (fRec12[IOTA0 & 8191] + fRec9[IOTA0 & 8191]));
			iVec0[1] = iVec0[0];
			IOTA0 = IOTA0 + 1;
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			fRec1[1] = fRec1[0];
			fRec7[1] = fRec7[0];
			fRec10[1] = fRec10[0];
			fRec13[1] = fRec13[0];
		}
	}
};
dsp* makeFv_combvowel()    { return new Fv_combvowel(); }

class Fm_ensembleSIG0 {
  private:
	int iVec2[2];
	int iRec0[2];
  public:
	int getNumInputsFm_ensembleSIG0() {
		return 0;
	}
	int getNumOutputsFm_ensembleSIG0() {
		return 1;
	}
	void instanceInitFm_ensembleSIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec0[l3] = 0;
		}
	}
	void fillFm_ensembleSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec0[0] = (iVec2[1] + iRec0[1]) % 65536;
			table[i1] = std::cos(9.58738e-05f * float(iRec0[0]));
			iVec2[1] = iVec2[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fm_ensembleSIG0* newFm_ensembleSIG0() { return (Fm_ensembleSIG0*)new Fm_ensembleSIG0(); }
static void deleteFm_ensembleSIG0(Fm_ensembleSIG0* dsp) { delete dsp; }
class Fm_ensembleSIG1 {
  private:
	int iVec3[2];
	int iRec3[2];
  public:
	int getNumInputsFm_ensembleSIG1() {
		return 0;
	}
	int getNumOutputsFm_ensembleSIG1() {
		return 1;
	}
	void instanceInitFm_ensembleSIG1(int sample_rate) {
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iVec3[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec3[l7] = 0;
		}
	}
	void fillFm_ensembleSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec3[0] = 1;
			iRec3[0] = (iVec3[1] + iRec3[1]) % 65536;
			table[i2] = std::sin(9.58738e-05f * float(iRec3[0]));
			iVec3[1] = iVec3[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Fm_ensembleSIG1* newFm_ensembleSIG1() { return (Fm_ensembleSIG1*)new Fm_ensembleSIG1(); }
static void deleteFm_ensembleSIG1(Fm_ensembleSIG1* dsp) { delete dsp; }
static float ftbl0Fm_ensembleSIG0[65536];
static float ftbl1Fm_ensembleSIG1[65536];
class Fm_ensemble : public dsp {
 private:
	int IOTA0;
	float fVec0[4096];
	int iVec1[2];
	int fSampleRate;
	float fConst0;
	int iConst2;
	float fConst3;
	int iConst7;
	int iConst8;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider0;
	float fConst9;
	int iRec4[2];
	int iRec5[2];
	FAUSTFLOAT fHslider1;
	float fConst10;
	FAUSTFLOAT fHslider2;
 public:
	Fm_ensemble() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_ensembleSIG0* sig0 = newFm_ensembleSIG0();
		sig0->instanceInitFm_ensembleSIG0(sample_rate);
		sig0->fillFm_ensembleSIG0(65536, ftbl0Fm_ensembleSIG0);
		Fm_ensembleSIG1* sig1 = newFm_ensembleSIG1();
		sig1->instanceInitFm_ensembleSIG1(sample_rate);
		sig1->fillFm_ensembleSIG1(65536, ftbl1Fm_ensembleSIG1);
		deleteFm_ensembleSIG0(sig0);
		deleteFm_ensembleSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = 0.5f * fConst0;
		iConst2 = int(fConst1) + 1;
		fConst3 = float(iConst2);
		float fConst4 = 6.1f / fConst0;
		float fConst5 = 1.0737418e+09f * (fConst4 - std::rint(fConst4));
		float fConst6 = std::floor(fConst5);
		iConst7 = int(16777216.0f * (fConst5 - fConst6));
		iConst8 = int(fConst6);
		fConst9 = 1.0f / fConst0;
		fConst10 = fConst1 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(0.6f);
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
			iRec1[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec4[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec5[l9] = 0;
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
	virtual Fm_ensemble* clone() {
		return new Fm_ensemble();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.1f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0029f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst9 * float(fHslider0);
		float fSlow1 = 1.0737418e+09f * (fSlow0 - std::rint(fSlow0));
		float fSlow2 = std::floor(fSlow1);
		int iSlow3 = int(16777216.0f * (fSlow1 - fSlow2));
		int iSlow4 = int(fSlow2);
		float fSlow5 = 0.003f * float(fHslider1);
		float fSlow6 = float(fHslider2);
		float fSlow7 = 0.75f * fSlow6;
		float fSlow8 = 1.0f - fSlow6;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = fTemp1 + fTemp0;
			fVec0[IOTA0 & 4095] = fTemp2;
			iVec1[0] = 1;
			int iTemp3 = 1 - iVec1[1];
			int iTemp4 = iConst7 + iRec2[1];
			iRec1[0] = ((iTemp3) ? 0 : (iConst8 + iRec1[1] + (iTemp4 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp3) ? 0 : iTemp4 & 16777215);
			int iTemp5 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535));
			float fTemp6 = ftbl0Fm_ensembleSIG0[iTemp5];
			float fTemp7 = ftbl1Fm_ensembleSIG1[iTemp5];
			int iTemp8 = iSlow3 + iRec5[1];
			iRec4[0] = ((iTemp3) ? 0 : (iSlow4 + iRec4[1] + (iTemp8 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp3) ? 0 : iTemp8 & 16777215);
			int iTemp9 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec4[0] >> 6)), 65535));
			float fTemp10 = ftbl0Fm_ensembleSIG0[iTemp9];
			float fTemp11 = ftbl1Fm_ensembleSIG1[iTemp9];
			float fTemp12 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.012f - fSlow5 * (0.5f * fTemp11 + 0.8660254f * fTemp10 + 0.3f * (0.4902608f * fTemp7 + 0.8715758f * fTemp6))), fConst10));
			int iTemp13 = int(std::min<float>(fConst3, fTemp12));
			float fTemp14 = std::floor(fTemp12);
			float fTemp15 = fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp13))) & 4095] * (fTemp14 + (1.0f - fTemp12)) + (fTemp12 - fTemp14) * fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp13 + 1))) & 4095];
			float fTemp16 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * (0.8660254f * fTemp10 + 0.3f * (0.86320937f * fTemp6 - 0.5048461f * fTemp7) - 0.5f * fTemp11) + 0.012f), fConst10));
			int iTemp17 = int(std::min<float>(fConst3, fTemp16));
			float fTemp18 = std::floor(fTemp16);
			float fTemp19 = 0.35f * (fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp17))) & 4095] * (fTemp18 + (1.0f - fTemp16)) + (fTemp16 - fTemp18) * fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp17 + 1))) & 4095]);
			float fTemp20 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * (fTemp11 + 0.3f * fTemp7) + 0.012f), fConst10));
			int iTemp21 = int(std::min<float>(fConst3, fTemp20));
			float fTemp22 = std::floor(fTemp20);
			float fTemp23 = fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp21))) & 4095] * (fTemp22 + (1.0f - fTemp20)) + (fTemp20 - fTemp22) * fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp21 + 1))) & 4095];
			output0[i0] = FAUSTFLOAT(fSlow8 * fTemp1 + fSlow7 * (0.5f * fTemp23 + fTemp19 + 0.15f * fTemp15));
			output1[i0] = FAUSTFLOAT(fSlow8 * fTemp0 + fSlow7 * (0.5f * fTemp15 + fTemp19 + 0.15f * fTemp23));
			IOTA0 = IOTA0 + 1;
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
		}
	}
};
dsp* makeFm_ensemble()    { return new Fm_ensemble(); }

class Fm_hydraSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFm_hydraSIG0() {
		return 0;
	}
	int getNumOutputsFm_hydraSIG0() {
		return 1;
	}
	void instanceInitFm_hydraSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFm_hydraSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::cos(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fm_hydraSIG0* newFm_hydraSIG0() { return (Fm_hydraSIG0*)new Fm_hydraSIG0(); }
static void deleteFm_hydraSIG0(Fm_hydraSIG0* dsp) { delete dsp; }
class Fm_hydraSIG1 {
  private:
	int iVec2[2];
	int iRec3[2];
  public:
	int getNumInputsFm_hydraSIG1() {
		return 0;
	}
	int getNumOutputsFm_hydraSIG1() {
		return 1;
	}
	void instanceInitFm_hydraSIG1(int sample_rate) {
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iVec2[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec3[l6] = 0;
		}
	}
	void fillFm_hydraSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec2[0] = 1;
			iRec3[0] = (iVec2[1] + iRec3[1]) % 65536;
			table[i2] = std::sin(9.58738e-05f * float(iRec3[0]));
			iVec2[1] = iVec2[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Fm_hydraSIG1* newFm_hydraSIG1() { return (Fm_hydraSIG1*)new Fm_hydraSIG1(); }
static void deleteFm_hydraSIG1(Fm_hydraSIG1* dsp) { delete dsp; }
static float ftbl0Fm_hydraSIG0[65536];
static float ftbl1Fm_hydraSIG1[65536];
class Fm_hydra : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst3;
	int IOTA0;
	float fVec3[8192];
	int iConst4;
	float fConst5;
	float fConst6;
	int iRec4[2];
	int iRec5[2];
	float fConst7;
	int iRec6[2];
	int iRec7[2];
	float fConst8;
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider2;
	float fConst9;
	int iRec10[2];
	int iRec11[2];
	float fConst10;
	int iRec12[2];
	int iRec13[2];
	float fConst11;
	int iRec14[2];
	int iRec15[2];
	float fConst12;
	int iRec16[2];
	int iRec17[2];
 public:
	Fm_hydra() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_hydraSIG0* sig0 = newFm_hydraSIG0();
		sig0->instanceInitFm_hydraSIG0(sample_rate);
		sig0->fillFm_hydraSIG0(65536, ftbl0Fm_hydraSIG0);
		Fm_hydraSIG1* sig1 = newFm_hydraSIG1();
		sig1->instanceInitFm_hydraSIG1(sample_rate);
		sig1->fillFm_hydraSIG1(65536, ftbl1Fm_hydraSIG1);
		deleteFm_hydraSIG0(sig0);
		deleteFm_hydraSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.26f / fConst0;
		float fConst2 = 0.5f * fConst0;
		fConst3 = fConst2 + -2.0f;
		iConst4 = int(fConst2) + 1;
		fConst5 = float(iConst4);
		fConst6 = 1.0f / fConst0;
		fConst7 = 1.52f / fConst0;
		fConst8 = 1.78f / fConst0;
		fConst9 = 1.39f / fConst0;
		fConst10 = 1.13f / fConst0;
		fConst11 = 1.65f / fConst0;
		fConst12 = 1.91f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.55f);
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
		for (int l7 = 0; l7 < 8192; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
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
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec14[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec15[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec16[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec17[l21] = 0;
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
	virtual Fm_hydra* clone() {
		return new Fm_hydra();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider2, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00395f));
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
		float fSlow6 = 0.0025f * float(fHslider1);
		float fSlow7 = fConst6 * fSlow0;
		float fSlow8 = 1.0737418e+09f * (fSlow7 - std::rint(fSlow7));
		float fSlow9 = std::floor(fSlow8);
		int iSlow10 = int(16777216.0f * (fSlow8 - fSlow9));
		int iSlow11 = int(fSlow9);
		float fSlow12 = fConst7 * fSlow0;
		float fSlow13 = 1.0737418e+09f * (fSlow12 - std::rint(fSlow12));
		float fSlow14 = std::floor(fSlow13);
		int iSlow15 = int(16777216.0f * (fSlow13 - fSlow14));
		int iSlow16 = int(fSlow14);
		float fSlow17 = fConst8 * fSlow0;
		float fSlow18 = 1.0737418e+09f * (fSlow17 - std::rint(fSlow17));
		float fSlow19 = std::floor(fSlow18);
		int iSlow20 = int(16777216.0f * (fSlow18 - fSlow19));
		int iSlow21 = int(fSlow19);
		float fSlow22 = float(fHslider2);
		float fSlow23 = 0.225f * fSlow22;
		float fSlow24 = 1.0f - fSlow22;
		float fSlow25 = fConst9 * fSlow0;
		float fSlow26 = 1.0737418e+09f * (fSlow25 - std::rint(fSlow25));
		float fSlow27 = std::floor(fSlow26);
		int iSlow28 = int(16777216.0f * (fSlow26 - fSlow27));
		int iSlow29 = int(fSlow27);
		float fSlow30 = fConst10 * fSlow0;
		float fSlow31 = 1.0737418e+09f * (fSlow30 - std::rint(fSlow30));
		float fSlow32 = std::floor(fSlow31);
		int iSlow33 = int(16777216.0f * (fSlow31 - fSlow32));
		int iSlow34 = int(fSlow32);
		float fSlow35 = fConst11 * fSlow0;
		float fSlow36 = 1.0737418e+09f * (fSlow35 - std::rint(fSlow35));
		float fSlow37 = std::floor(fSlow36);
		int iSlow38 = int(16777216.0f * (fSlow36 - fSlow37));
		int iSlow39 = int(fSlow37);
		float fSlow40 = fConst12 * fSlow0;
		float fSlow41 = 1.0737418e+09f * (fSlow40 - std::rint(fSlow40));
		float fSlow42 = std::floor(fSlow41);
		int iSlow43 = int(16777216.0f * (fSlow41 - fSlow42));
		int iSlow44 = int(fSlow42);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow4 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow5 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535));
			float fTemp3 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (0.5403023f * ftbl1Fm_hydraSIG1[iTemp2] + 0.84147096f * ftbl0Fm_hydraSIG0[iTemp2]) + 0.013f), fConst3));
			float fTemp4 = std::floor(fTemp3);
			float fTemp5 = float(input1[i0]);
			float fTemp6 = float(input0[i0]);
			float fTemp7 = fTemp6 + fTemp5;
			fVec3[IOTA0 & 8191] = fTemp7;
			int iTemp8 = int(std::min<float>(fConst5, fTemp3));
			int iTemp9 = iSlow10 + iRec5[1];
			iRec4[0] = ((iTemp0) ? 0 : (iSlow11 + iRec4[1] + (iTemp9 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp0) ? 0 : iTemp9 & 16777215);
			float fTemp10 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * ftbl1Fm_hydraSIG1[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec4[0] >> 6)), 65535))] + 0.009f), fConst3));
			int iTemp11 = int(std::min<float>(fConst5, fTemp10));
			float fTemp12 = std::floor(fTemp10);
			int iTemp13 = iSlow15 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow16 + iRec6[1] + (iTemp13 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp13 & 16777215);
			int iTemp14 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535));
			float fTemp15 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (0.9092974f * ftbl0Fm_hydraSIG0[iTemp14] - 0.41614684f * ftbl1Fm_hydraSIG1[iTemp14]) + 0.017f), fConst3));
			float fTemp16 = std::floor(fTemp15);
			int iTemp17 = int(std::min<float>(fConst5, fTemp15));
			int iTemp18 = iSlow20 + iRec9[1];
			iRec8[0] = ((iTemp0) ? 0 : (iSlow21 + iRec8[1] + (iTemp18 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp0) ? 0 : iTemp18 & 16777215);
			int iTemp19 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec8[0] >> 6)), 65535));
			float fTemp20 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (0.14112f * ftbl0Fm_hydraSIG0[iTemp19] - 0.9899925f * ftbl1Fm_hydraSIG1[iTemp19]) + 0.021f), fConst3));
			float fTemp21 = std::floor(fTemp20);
			int iTemp22 = int(std::min<float>(fConst5, fTemp20));
			output0[i0] = FAUSTFLOAT(fSlow24 * fTemp6 + fSlow23 * ((fTemp20 - fTemp21) * fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp22 + 1))) & 8191] + fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp22))) & 8191] * (fTemp21 + (1.0f - fTemp20)) + (fTemp15 - fTemp16) * fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp17 + 1))) & 8191] + fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp17))) & 8191] * (fTemp16 + (1.0f - fTemp15)) + (fTemp3 - fTemp4) * fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp8 + 1))) & 8191] + fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp11))) & 8191] * (fTemp12 + (1.0f - fTemp10)) + (fTemp10 - fTemp12) * fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp11 + 1))) & 8191] + fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp8))) & 8191] * (fTemp4 + (1.0f - fTemp3))));
			int iTemp23 = iSlow28 + iRec11[1];
			iRec10[0] = ((iTemp0) ? 0 : (iSlow29 + iRec10[1] + (iTemp23 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp0) ? 0 : iTemp23 & 16777215);
			int iTemp24 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec10[0] >> 6)), 65535));
			float fTemp25 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (0.14112f * ftbl0Fm_hydraSIG0[iTemp24] - 0.9899925f * ftbl1Fm_hydraSIG1[iTemp24]) + 0.013f), fConst3));
			float fTemp26 = std::floor(fTemp25);
			int iTemp27 = int(std::min<float>(fConst5, fTemp25));
			int iTemp28 = iSlow33 + iRec13[1];
			iRec12[0] = ((iTemp0) ? 0 : (iSlow34 + iRec12[1] + (iTemp28 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp0) ? 0 : iTemp28 & 16777215);
			int iTemp29 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec12[0] >> 6)), 65535));
			float fTemp30 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (0.9092974f * ftbl0Fm_hydraSIG0[iTemp29] - 0.41614684f * ftbl1Fm_hydraSIG1[iTemp29]) + 0.009f), fConst3));
			int iTemp31 = int(std::min<float>(fConst5, fTemp30));
			float fTemp32 = std::floor(fTemp30);
			int iTemp33 = iSlow38 + iRec15[1];
			iRec14[0] = ((iTemp0) ? 0 : (iSlow39 + iRec14[1] + (iTemp33 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp0) ? 0 : iTemp33 & 16777215);
			int iTemp34 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec14[0] >> 6)), 65535));
			float fTemp35 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.017f - fSlow6 * (0.6536436f * ftbl1Fm_hydraSIG1[iTemp34] + 0.7568025f * ftbl0Fm_hydraSIG0[iTemp34])), fConst3));
			float fTemp36 = std::floor(fTemp35);
			int iTemp37 = int(std::min<float>(fConst5, fTemp35));
			int iTemp38 = iSlow43 + iRec17[1];
			iRec16[0] = ((iTemp0) ? 0 : (iSlow44 + iRec16[1] + (iTemp38 >> 24)) & 1073741823);
			iRec17[0] = ((iTemp0) ? 0 : iTemp38 & 16777215);
			int iTemp39 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec16[0] >> 6)), 65535));
			float fTemp40 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (0.2836622f * ftbl1Fm_hydraSIG1[iTemp39] - 0.9589243f * ftbl0Fm_hydraSIG0[iTemp39]) + 0.021f), fConst3));
			float fTemp41 = std::floor(fTemp40);
			int iTemp42 = int(std::min<float>(fConst5, fTemp40));
			output1[i0] = FAUSTFLOAT(fSlow24 * fTemp5 + fSlow23 * ((fTemp40 - fTemp41) * fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp42 + 1))) & 8191] + fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp42))) & 8191] * (fTemp41 + (1.0f - fTemp40)) + (fTemp35 - fTemp36) * fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp37 + 1))) & 8191] + fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp37))) & 8191] * (fTemp36 + (1.0f - fTemp35)) + (fTemp25 - fTemp26) * fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp27 + 1))) & 8191] + fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp31))) & 8191] * (fTemp32 + (1.0f - fTemp30)) + (fTemp30 - fTemp32) * fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp31 + 1))) & 8191] + fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp27))) & 8191] * (fTemp26 + (1.0f - fTemp25))));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			IOTA0 = IOTA0 + 1;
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
			iRec17[1] = iRec17[0];
		}
	}
};
dsp* makeFm_hydra()    { return new Fm_hydra(); }

class Fm_throughzeroSIG0 {
  private:
	int iVec2[2];
	int iRec0[2];
  public:
	int getNumInputsFm_throughzeroSIG0() {
		return 0;
	}
	int getNumOutputsFm_throughzeroSIG0() {
		return 1;
	}
	void instanceInitFm_throughzeroSIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec0[l3] = 0;
		}
	}
	void fillFm_throughzeroSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec0[0] = (iVec2[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec2[1] = iVec2[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fm_throughzeroSIG0* newFm_throughzeroSIG0() { return (Fm_throughzeroSIG0*)new Fm_throughzeroSIG0(); }
static void deleteFm_throughzeroSIG0(Fm_throughzeroSIG0* dsp) { delete dsp; }
static float ftbl0Fm_throughzeroSIG0[65536];
class Fm_throughzero : public dsp {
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
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	FAUSTFLOAT fEntry0;
	int iConst8;
	float fConst10;
	int iConst11;
	float fConst12;
	float fVec3[4096];
 public:
	Fm_throughzero() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_throughzeroSIG0* sig0 = newFm_throughzeroSIG0();
		sig0->instanceInitFm_throughzeroSIG0(sample_rate);
		sig0->fillFm_throughzeroSIG0(65536, ftbl0Fm_throughzeroSIG0);
		deleteFm_throughzeroSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = 0.5f * fConst0;
		iConst2 = int(fConst1) + 1;
		fConst3 = float(iConst2);
		fConst4 = 1.0f / fConst0;
		fConst5 = fConst1 + -2.0f;
		float fConst6 = std::max<float>(0.0f, std::min<float>(0.006f * fConst0, fConst5));
		int iConst7 = int(std::min<float>(fConst3, fConst6));
		iConst8 = std::min<int>(iConst2, std::max<int>(0, iConst7 + 1));
		float fConst9 = std::floor(fConst6);
		fConst10 = fConst6 - fConst9;
		iConst11 = std::min<int>(iConst2, std::max<int>(0, iConst7));
		fConst12 = fConst9 + (1.0f - fConst6);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.15f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fEntry0 = FAUSTFLOAT(0.0f);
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
			iRec1[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
		}
		for (int l6 = 0; l6 < 4096; l6 = l6 + 1) {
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
	virtual Fm_throughzero* clone() {
		return new Fm_throughzero();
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
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.02f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00298f));
		ui_interface->declare(&fEntry0, "3", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Normal':0;'Inverted':1}");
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
		float fSlow5 = 0.0055f * float(fHslider1);
		float fSlow6 = 1.0f - 2.0f * float(fEntry0);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[IOTA0 & 4095] = fTemp0;
			iVec1[0] = 1;
			int iTemp1 = 1 - iVec1[1];
			int iTemp2 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp1) ? 0 : (iSlow4 + iRec1[1] + (iTemp2 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * ftbl0Fm_throughzeroSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))] + 0.006f), fConst5));
			int iTemp4 = int(std::min<float>(fConst3, fTemp3));
			int iTemp5 = std::min<int>(iConst2, std::max<int>(0, iTemp4 + 1));
			float fTemp6 = std::floor(fTemp3);
			float fTemp7 = fTemp3 - fTemp6;
			float fTemp8 = fTemp6 + (1.0f - fTemp3);
			int iTemp9 = std::min<int>(iConst2, std::max<int>(0, iTemp4));
			output0[i0] = FAUSTFLOAT(0.6f * (fConst12 * fVec0[(IOTA0 - iConst11) & 4095] + fConst10 * fVec0[(IOTA0 - iConst8) & 4095] + fSlow6 * (fVec0[(IOTA0 - iTemp9) & 4095] * fTemp8 + fTemp7 * fVec0[(IOTA0 - iTemp5) & 4095])));
			float fTemp10 = float(input1[i0]);
			fVec3[IOTA0 & 4095] = fTemp10;
			output1[i0] = FAUSTFLOAT(0.6f * (fConst12 * fVec3[(IOTA0 - iConst11) & 4095] + fConst10 * fVec3[(IOTA0 - iConst8) & 4095] + fSlow6 * (fTemp8 * fVec3[(IOTA0 - iTemp9) & 4095] + fTemp7 * fVec3[(IOTA0 - iTemp5) & 4095])));
			IOTA0 = IOTA0 + 1;
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
		}
	}
};
dsp* makeFm_throughzero()    { return new Fm_throughzero(); }

static float Fm_barber_faustpower2_f(float value) {
	return value * value;
}
class Fm_barber : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec0[2];
	int iRec1[2];
	FAUSTFLOAT fHslider1;
	int IOTA0;
	float fVec1[131072];
	int iConst3;
	float fConst4;
	float fConst5;
	float fRec2[2];
	float fVec2[131072];
	float fRec3[2];
	float fVec3[131072];
	float fRec4[2];
	float fVec4[131072];
	float fRec5[2];
	FAUSTFLOAT fHslider2;
	float fVec5[131072];
	float fRec6[2];
	float fVec6[131072];
	float fRec7[2];
	float fVec7[131072];
	float fRec8[2];
	float fVec8[131072];
	float fRec9[2];
 public:
	Fm_barber() {}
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
		fHslider0 = FAUSTFLOAT(0.15f);
		fHslider1 = FAUSTFLOAT(0.4f);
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
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 131072; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 131072; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 131072; l9 = l9 + 1) {
			fVec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 131072; l11 = l11 + 1) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 131072; l13 = l13 + 1) {
			fVec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec7[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 131072; l15 = l15 + 1) {
			fVec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec8[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 131072; l17 = l17 + 1) {
			fVec8[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec9[l18] = 0.0f;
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
	virtual Fm_barber* clone() {
		return new Fm_barber();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Amount", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Feedback", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.85f), FAUSTFLOAT(0.00085f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.15f), FAUSTFLOAT(-2.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.004f));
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
		float fSlow6 = 0.5f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow4 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec0[0] >> 6);
			float fTemp3 = std::floor(fTemp2 + 0.75f);
			float fTemp4 = Fm_barber_faustpower2_f(std::sin(3.1415927f * (fTemp2 + (0.75f - fTemp3))));
			float fTemp5 = float(input0[i0]);
			float fTemp6 = fTemp5 + fSlow5 * fRec2[1];
			fVec1[IOTA0 & 131071] = fTemp6;
			float fTemp7 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.008f * (fTemp3 + (0.25f - fTemp2)) + 0.0004f), fConst5));
			int iTemp8 = int(std::min<float>(fConst4, fTemp7));
			int iTemp9 = std::min<int>(iConst3, std::max<int>(0, iTemp8 + 1));
			float fTemp10 = std::floor(fTemp7);
			float fTemp11 = fTemp7 - fTemp10;
			float fTemp12 = fTemp10 + (1.0f - fTemp7);
			int iTemp13 = std::min<int>(iConst3, std::max<int>(0, iTemp8));
			fRec2[0] = fVec1[(IOTA0 - iTemp13) & 131071] * fTemp12 + fTemp11 * fVec1[(IOTA0 - iTemp9) & 131071];
			float fTemp14 = std::floor(fTemp2 + 0.5f);
			float fTemp15 = Fm_barber_faustpower2_f(std::sin(3.1415927f * (fTemp2 + (0.5f - fTemp14))));
			float fTemp16 = fTemp5 + fSlow5 * fRec3[1];
			fVec2[IOTA0 & 131071] = fTemp16;
			float fTemp17 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.008f * (fTemp14 + (0.5f - fTemp2)) + 0.0004f), fConst5));
			int iTemp18 = int(std::min<float>(fConst4, fTemp17));
			int iTemp19 = std::min<int>(iConst3, std::max<int>(0, iTemp18 + 1));
			float fTemp20 = std::floor(fTemp17);
			float fTemp21 = fTemp17 - fTemp20;
			float fTemp22 = fTemp20 + (1.0f - fTemp17);
			int iTemp23 = std::min<int>(iConst3, std::max<int>(0, iTemp18));
			fRec3[0] = fVec2[(IOTA0 - iTemp23) & 131071] * fTemp22 + fTemp21 * fVec2[(IOTA0 - iTemp19) & 131071];
			float fTemp24 = std::floor(fTemp2 + 0.25f);
			float fTemp25 = Fm_barber_faustpower2_f(std::sin(3.1415927f * (fTemp2 + (0.25f - fTemp24))));
			float fTemp26 = fTemp5 + fSlow5 * fRec4[1];
			fVec3[IOTA0 & 131071] = fTemp26;
			float fTemp27 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.008f * (fTemp24 + (0.75f - fTemp2)) + 0.0004f), fConst5));
			int iTemp28 = int(std::min<float>(fConst4, fTemp27));
			int iTemp29 = std::min<int>(iConst3, std::max<int>(0, iTemp28 + 1));
			float fTemp30 = std::floor(fTemp27);
			float fTemp31 = fTemp27 - fTemp30;
			float fTemp32 = fTemp30 + (1.0f - fTemp27);
			int iTemp33 = std::min<int>(iConst3, std::max<int>(0, iTemp28));
			fRec4[0] = fVec3[(IOTA0 - iTemp33) & 131071] * fTemp32 + fTemp31 * fVec3[(IOTA0 - iTemp29) & 131071];
			float fTemp34 = std::floor(fTemp2);
			float fTemp35 = Fm_barber_faustpower2_f(std::sin(3.1415927f * (fTemp2 - fTemp34)));
			float fTemp36 = fTemp5 + fSlow5 * fRec5[1];
			fVec4[IOTA0 & 131071] = fTemp36;
			float fTemp37 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.008f * (fTemp34 + (1.0f - fTemp2)) + 0.0004f), fConst5));
			int iTemp38 = int(std::min<float>(fConst4, fTemp37));
			int iTemp39 = std::min<int>(iConst3, std::max<int>(0, iTemp38 + 1));
			float fTemp40 = std::floor(fTemp37);
			float fTemp41 = fTemp37 - fTemp40;
			float fTemp42 = fTemp40 + (1.0f - fTemp37);
			int iTemp43 = std::min<int>(iConst3, std::max<int>(0, iTemp38));
			fRec5[0] = fVec4[(IOTA0 - iTemp43) & 131071] * fTemp42 + fTemp41 * fVec4[(IOTA0 - iTemp39) & 131071];
			output0[i0] = FAUSTFLOAT(0.7f * (fTemp5 + fSlow6 * (fRec5[0] * fTemp35 + fRec4[0] * fTemp25 + fRec3[0] * fTemp15 + fRec2[0] * fTemp4)));
			float fTemp44 = float(input1[i0]);
			float fTemp45 = fTemp44 + fSlow5 * fRec6[1];
			fVec5[IOTA0 & 131071] = fTemp45;
			fRec6[0] = fTemp12 * fVec5[(IOTA0 - iTemp13) & 131071] + fTemp11 * fVec5[(IOTA0 - iTemp9) & 131071];
			float fTemp46 = fTemp44 + fSlow5 * fRec7[1];
			fVec6[IOTA0 & 131071] = fTemp46;
			fRec7[0] = fTemp22 * fVec6[(IOTA0 - iTemp23) & 131071] + fTemp21 * fVec6[(IOTA0 - iTemp19) & 131071];
			float fTemp47 = fTemp44 + fSlow5 * fRec8[1];
			fVec7[IOTA0 & 131071] = fTemp47;
			fRec8[0] = fTemp32 * fVec7[(IOTA0 - iTemp33) & 131071] + fTemp31 * fVec7[(IOTA0 - iTemp29) & 131071];
			float fTemp48 = fTemp44 + fSlow5 * fRec9[1];
			fVec8[IOTA0 & 131071] = fTemp48;
			fRec9[0] = fTemp42 * fVec8[(IOTA0 - iTemp43) & 131071] + fTemp41 * fVec8[(IOTA0 - iTemp39) & 131071];
			output1[i0] = FAUSTFLOAT(0.7f * (fTemp44 + fSlow6 * (fRec9[0] * fTemp35 + fRec8[0] * fTemp25 + fRec7[0] * fTemp15 + fRec6[0] * fTemp4)));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			IOTA0 = IOTA0 + 1;
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFm_barber()    { return new Fm_barber(); }

class Fm_phase12SIG0 {
  private:
	int iVec0[2];
	int iRec2[2];
  public:
	int getNumInputsFm_phase12SIG0() {
		return 0;
	}
	int getNumOutputsFm_phase12SIG0() {
		return 1;
	}
	void instanceInitFm_phase12SIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec2[l1] = 0;
		}
	}
	void fillFm_phase12SIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec2[0] = (iVec0[1] + iRec2[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec2[0]));
			iVec0[1] = iVec0[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fm_phase12SIG0* newFm_phase12SIG0() { return (Fm_phase12SIG0*)new Fm_phase12SIG0(); }
static void deleteFm_phase12SIG0(Fm_phase12SIG0* dsp) { delete dsp; }
static float ftbl0Fm_phase12SIG0[65536];
class Fm_phase12 : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	float fConst2;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst3;
	FAUSTFLOAT fHslider3;
	float fVec2[2];
	float fRec15[2];
	float fRec14[2];
	float fRec13[2];
	float fRec12[2];
	float fRec11[2];
	float fRec10[2];
	float fRec9[2];
	float fRec8[2];
	float fRec7[2];
	float fRec6[2];
	float fRec5[2];
	float fRec1[2];
	float fRec0[2];
	float fVec3[2];
	float fRec28[2];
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
	Fm_phase12() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_phase12SIG0* sig0 = newFm_phase12SIG0();
		sig0->instanceInitFm_phase12SIG0(sample_rate);
		sig0->fillFm_phase12SIG0(65536, ftbl0Fm_phase12SIG0);
		deleteFm_phase12SIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 0.45f * fConst0;
		fConst2 = 1.0f / fConst0;
		fConst3 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(1.5f);
		fHslider2 = FAUSTFLOAT(9e+02f);
		fHslider3 = FAUSTFLOAT(0.4f);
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
			fRec15[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec14[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec13[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec12[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec11[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec9[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec8[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec7[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec6[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec5[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec1[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec0[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fVec3[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec28[l20] = 0.0f;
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
	virtual Fm_phase12* clone() {
		return new Fm_phase12();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Feedback", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(-0.9f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0018f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Centre", &fHslider2, FAUSTFLOAT(9e+02f), FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(3.85f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.03f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00597f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst2 * float(fHslider0);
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
			int iTemp1 = iSlow3 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow4 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = std::tan(fConst3 * std::min<float>(fConst1, fSlow6 * std::pow(2.0f, fSlow5 * ftbl0Fm_phase12SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))])));
			float fTemp3 = fTemp2 + 1.0f;
			float fTemp4 = float(input0[i0]);
			float fTemp5 = fTemp4 + fSlow7 * fRec0[1];
			fVec2[0] = fTemp5;
			float fTemp6 = 1.0f - fTemp2;
			fRec15[0] = fVec2[1] + fTemp6 * (fRec15[1] - fTemp5) / fTemp3;
			fRec14[0] = fRec15[1] + fTemp6 * (fRec14[1] - fRec15[0]) / fTemp3;
			fRec13[0] = fRec14[1] + fTemp6 * (fRec13[1] - fRec14[0]) / fTemp3;
			fRec12[0] = fRec13[1] + fTemp6 * (fRec12[1] - fRec13[0]) / fTemp3;
			fRec11[0] = fRec12[1] + fTemp6 * (fRec11[1] - fRec12[0]) / fTemp3;
			fRec10[0] = fRec11[1] + fTemp6 * (fRec10[1] - fRec11[0]) / fTemp3;
			fRec9[0] = fRec10[1] + fTemp6 * (fRec9[1] - fRec10[0]) / fTemp3;
			fRec8[0] = fRec9[1] + fTemp6 * (fRec8[1] - fRec9[0]) / fTemp3;
			fRec7[0] = fRec8[1] + fTemp6 * (fRec7[1] - fRec8[0]) / fTemp3;
			fRec6[0] = fRec7[1] + fTemp6 * (fRec6[1] - fRec7[0]) / fTemp3;
			fRec5[0] = fRec6[1] + fTemp6 * (fRec5[1] - fRec6[0]) / fTemp3;
			fRec1[0] = fRec5[1] + fTemp6 * (fRec1[1] - fRec5[0]) / fTemp3;
			fRec0[0] = fRec1[0];
			output0[i0] = FAUSTFLOAT(0.6f * (fTemp4 + fRec0[0]));
			float fTemp7 = float(input1[i0]);
			float fTemp8 = fTemp7 + fSlow7 * fRec16[1];
			fVec3[0] = fTemp8;
			fRec28[0] = fVec3[1] + fTemp6 * (fRec28[1] - fTemp8) / fTemp3;
			fRec27[0] = fRec28[1] + fTemp6 * (fRec27[1] - fRec28[0]) / fTemp3;
			fRec26[0] = fRec27[1] + fTemp6 * (fRec26[1] - fRec27[0]) / fTemp3;
			fRec25[0] = fRec26[1] + fTemp6 * (fRec25[1] - fRec26[0]) / fTemp3;
			fRec24[0] = fRec25[1] + fTemp6 * (fRec24[1] - fRec25[0]) / fTemp3;
			fRec23[0] = fRec24[1] + fTemp6 * (fRec23[1] - fRec24[0]) / fTemp3;
			fRec22[0] = fRec23[1] + fTemp6 * (fRec22[1] - fRec23[0]) / fTemp3;
			fRec21[0] = fRec22[1] + fTemp6 * (fRec21[1] - fRec22[0]) / fTemp3;
			fRec20[0] = fRec21[1] + fTemp6 * (fRec20[1] - fRec21[0]) / fTemp3;
			fRec19[0] = fRec20[1] + fTemp6 * (fRec19[1] - fRec20[0]) / fTemp3;
			fRec18[0] = fRec19[1] + fTemp6 * (fRec18[1] - fRec19[0]) / fTemp3;
			fRec17[0] = fRec18[1] + fTemp6 * (fRec17[1] - fRec18[0]) / fTemp3;
			fRec16[0] = fRec17[0];
			output1[i0] = FAUSTFLOAT(0.6f * (fTemp7 + fRec16[0]));
			iVec1[1] = iVec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec2[1] = fVec2[0];
			fRec15[1] = fRec15[0];
			fRec14[1] = fRec14[0];
			fRec13[1] = fRec13[0];
			fRec12[1] = fRec12[0];
			fRec11[1] = fRec11[0];
			fRec10[1] = fRec10[0];
			fRec9[1] = fRec9[0];
			fRec8[1] = fRec8[0];
			fRec7[1] = fRec7[0];
			fRec6[1] = fRec6[0];
			fRec5[1] = fRec5[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
			fVec3[1] = fVec3[0];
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
dsp* makeFm_phase12()    { return new Fm_phase12(); }

class Fm_envphase : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fVec0[2];
	FAUSTFLOAT fHslider0;
	float fConst2;
	float fConst3;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst4;
	float fRec6[2];
	float fRec5[2];
	float fRec4[2];
	float fRec3[2];
	float fRec2[2];
	float fRec0[2];
	float fVec1[2];
	float fRec8[2];
	float fRec13[2];
	float fRec12[2];
	float fRec11[2];
	float fRec10[2];
	float fRec9[2];
	float fRec7[2];
 public:
	Fm_envphase() {}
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
		fConst1 = 0.45f * fConst0;
		fConst2 = 1.0f / fConst0;
		fConst3 = std::exp(-(2.5e+02f / fConst0));
		fConst4 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(25.0f);
		fHslider2 = FAUSTFLOAT(2e+02f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec6[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec5[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec4[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec0[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec1[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec8[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec13[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec12[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec11[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec10[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec9[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec7[l15] = 0.0f;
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
	virtual Fm_envphase* clone() {
		return new Fm_envphase();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.03f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00147f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Base", &fHslider2, FAUSTFLOAT(2e+02f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.94f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Range", &fHslider1, FAUSTFLOAT(25.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.06f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = std::fabs(fSlow0) < 1.1920929e-07f;
		float fSlow2 = ((iSlow1) ? 0.0f : std::exp(-(fConst2 / ((iSlow1) ? 1.0f : fSlow0))));
		float fSlow3 = float(fHslider1);
		float fSlow4 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[0] = fTemp0;
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec1[1]) ? fConst3 : fSlow2);
			fRec1[0] = fTemp1 * (1.0f - fTemp2) + fRec1[1] * fTemp2;
			float fTemp3 = std::tan(fConst4 * std::min<float>(fConst1, fSlow4 * (fSlow3 * fRec1[0] + 1.0f)));
			float fTemp4 = fTemp3 + 1.0f;
			float fTemp5 = 1.0f - fTemp3;
			fRec6[0] = fVec0[1] + fTemp5 * (fRec6[1] - fTemp0) / fTemp4;
			fRec5[0] = fRec6[1] + fTemp5 * (fRec5[1] - fRec6[0]) / fTemp4;
			fRec4[0] = fRec5[1] + fTemp5 * (fRec4[1] - fRec5[0]) / fTemp4;
			fRec3[0] = fRec4[1] + fTemp5 * (fRec3[1] - fRec4[0]) / fTemp4;
			fRec2[0] = fRec3[1] + fTemp5 * (fRec2[1] - fRec3[0]) / fTemp4;
			fRec0[0] = fRec2[1] + fTemp5 * (fRec0[1] - fRec2[0]) / fTemp4;
			output0[i0] = FAUSTFLOAT(0.6f * (fTemp0 + fRec0[0]));
			float fTemp6 = float(input1[i0]);
			fVec1[0] = fTemp6;
			float fTemp7 = std::fabs(fTemp6);
			float fTemp8 = ((fTemp7 > fRec8[1]) ? fConst3 : fSlow2);
			fRec8[0] = fTemp7 * (1.0f - fTemp8) + fRec8[1] * fTemp8;
			float fTemp9 = std::tan(fConst4 * std::min<float>(fConst1, fSlow4 * (fSlow3 * fRec8[0] + 1.0f)));
			float fTemp10 = fTemp9 + 1.0f;
			float fTemp11 = 1.0f - fTemp9;
			fRec13[0] = fVec1[1] + fTemp11 * (fRec13[1] - fTemp6) / fTemp10;
			fRec12[0] = fRec13[1] + fTemp11 * (fRec12[1] - fRec13[0]) / fTemp10;
			fRec11[0] = fRec12[1] + fTemp11 * (fRec11[1] - fRec12[0]) / fTemp10;
			fRec10[0] = fRec11[1] + fTemp11 * (fRec10[1] - fRec11[0]) / fTemp10;
			fRec9[0] = fRec10[1] + fTemp11 * (fRec9[1] - fRec10[0]) / fTemp10;
			fRec7[0] = fRec9[1] + fTemp11 * (fRec7[1] - fRec9[0]) / fTemp10;
			output1[i0] = FAUSTFLOAT(0.6f * (fTemp6 + fRec7[0]));
			fVec0[1] = fVec0[0];
			fRec1[1] = fRec1[0];
			fRec6[1] = fRec6[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec3[1] = fRec3[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fVec1[1] = fVec1[0];
			fRec8[1] = fRec8[0];
			fRec13[1] = fRec13[0];
			fRec12[1] = fRec12[0];
			fRec11[1] = fRec11[0];
			fRec10[1] = fRec10[0];
			fRec9[1] = fRec9[0];
			fRec7[1] = fRec7[0];
		}
	}
};
dsp* makeFm_envphase()    { return new Fm_envphase(); }

class Fm_tremharmSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFm_tremharmSIG0() {
		return 0;
	}
	int getNumOutputsFm_tremharmSIG0() {
		return 1;
	}
	void instanceInitFm_tremharmSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFm_tremharmSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fm_tremharmSIG0* newFm_tremharmSIG0() { return (Fm_tremharmSIG0*)new Fm_tremharmSIG0(); }
static void deleteFm_tremharmSIG0(Fm_tremharmSIG0* dsp) { delete dsp; }
static float ftbl0Fm_tremharmSIG0[65536];
class Fm_tremharm : public dsp {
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
	Fm_tremharm() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_tremharmSIG0* sig0 = newFm_tremharmSIG0();
		sig0->instanceInitFm_tremharmSIG0(sample_rate);
		sig0->fillFm_tremharmSIG0(65536, ftbl0Fm_tremharmSIG0);
		deleteFm_tremharmSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(4.5f);
		fHslider1 = FAUSTFLOAT(0.8f);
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
	virtual Fm_tremharm* clone() {
		return new Fm_tremharm();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Split", &fHslider2, FAUSTFLOAT(7e+02f), FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(3e+03f), FAUSTFLOAT(2.85f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(4.5f), FAUSTFLOAT(0.3f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0137f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
			float fTemp2 = ftbl0Fm_tremharmSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))];
			float fTemp3 = 1.0f - fSlow5 * (1.0f - fTemp2);
			float fTemp4 = float(input0[i0]);
			float fTemp5 = fTemp4 - fRec3[1];
			fRec3[0] = fRec3[1] + fSlow9 * fTemp5;
			float fRec4 = fSlow7 * fTemp5;
			float fTemp6 = 1.0f - fSlow5 * (fTemp2 + 1.0f);
			float fTemp7 = fTemp4 - fRec5[1];
			fRec5[0] = fRec5[1] + fSlow9 * fTemp7;
			float fRec6 = fRec5[1] + fSlow8 * fTemp7;
			output0[i0] = FAUSTFLOAT(fRec6 * fTemp6 + fRec4 * fTemp3);
			float fTemp8 = float(input1[i0]);
			float fTemp9 = fTemp8 - fRec7[1];
			fRec7[0] = fRec7[1] + fSlow9 * fTemp9;
			float fRec8 = fSlow7 * fTemp9;
			float fTemp10 = fTemp8 - fRec9[1];
			fRec9[0] = fRec9[1] + fSlow9 * fTemp10;
			float fRec10 = fRec9[1] + fSlow8 * fTemp10;
			output1[i0] = FAUSTFLOAT(fRec10 * fTemp6 + fRec8 * fTemp3);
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
dsp* makeFm_tremharm()    { return new Fm_tremharm(); }

class Fm_rotorSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFm_rotorSIG0() {
		return 0;
	}
	int getNumOutputsFm_rotorSIG0() {
		return 1;
	}
	void instanceInitFm_rotorSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFm_rotorSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fm_rotorSIG0* newFm_rotorSIG0() { return (Fm_rotorSIG0*)new Fm_rotorSIG0(); }
static void deleteFm_rotorSIG0(Fm_rotorSIG0* dsp) { delete dsp; }
static float ftbl0Fm_rotorSIG0[65536];
class Fm_rotor : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fConst3;
	float fConst4;
	float fConst5;
	float fRec7[2];
	float fConst6;
	float fRec8[2];
	float fRec3[2];
	float fRec4[2];
	float fRec11[2];
	float fRec12[2];
	int IOTA0;
	float fVec2[1024];
	int iConst8;
	float fConst9;
	FAUSTFLOAT fHslider2;
	int iRec14[2];
	int iRec15[2];
	float fConst10;
 public:
	Fm_rotor() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_rotorSIG0* sig0 = newFm_rotorSIG0();
		sig0->instanceInitFm_rotorSIG0(sample_rate);
		sig0->fillFm_rotorSIG0(65536, ftbl0Fm_rotorSIG0);
		deleteFm_rotorSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(2513.2742f / fConst0, 1.5676547f)));
		fConst3 = fConst2 + 1.4142135f;
		fConst4 = fConst2 * std::min<float>(3.4028235e+38f, 1.0f / (fConst2 * fConst3 + 1.0f));
		fConst5 = 2.0f * fConst4;
		fConst6 = 2.0f * fConst2;
		float fConst7 = 0.5f * fConst0;
		iConst8 = int(fConst7) + 1;
		fConst9 = float(iConst8);
		fConst10 = fConst7 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(0.6f);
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
			fRec11[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec12[l10] = 0.0f;
		}
		IOTA0 = 0;
		for (int l11 = 0; l11 < 1024; l11 = l11 + 1) {
			fVec2[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec14[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec15[l13] = 0;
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
	virtual Fm_rotor* clone() {
		return new Fm_rotor();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Doppler", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Throb", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Rush", &fHslider0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst1 * (5.61f * float(fHslider0) + 0.93f);
		float fSlow1 = 1.0737418e+09f * (fSlow0 - std::rint(fSlow0));
		float fSlow2 = std::floor(fSlow1);
		int iSlow3 = int(16777216.0f * (fSlow1 - fSlow2));
		int iSlow4 = int(fSlow2);
		float fSlow5 = 0.2f * float(fHslider1);
		float fSlow6 = fConst1 * (0.93f * float(fHslider2) + 0.8f);
		float fSlow7 = 1.0737418e+09f * (fSlow6 - std::rint(fSlow6));
		float fSlow8 = std::floor(fSlow7);
		int iSlow9 = int(16777216.0f * (fSlow7 - fSlow8));
		int iSlow10 = int(fSlow8);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = ftbl0Fm_rotorSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))];
			float fTemp3 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp4 = fTemp3 - (fConst3 * fRec7[1] + fRec8[1]);
			fRec7[0] = fRec7[1] + fConst5 * fTemp4;
			float fTemp5 = fRec7[1] + fConst4 * fTemp4;
			fRec8[0] = fRec8[1] + fConst6 * fTemp5;
			float fRec9 = fTemp5;
			float fRec10 = fRec8[1] + fConst2 * fTemp5;
			float fTemp6 = fRec10 + 1.4142135f * fRec9;
			float fTemp7 = fTemp3 - (fTemp6 + fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst5 * fTemp7;
			float fTemp8 = fRec3[1] + fConst4 * fTemp7;
			fRec4[0] = fRec4[1] + fConst6 * fTemp8;
			float fRec5 = fTemp8;
			float fRec6 = fRec4[1] + fConst2 * fTemp8;
			float fTemp9 = fRec10 - (fConst3 * fRec11[1] + fRec12[1]);
			fRec11[0] = fRec11[1] + fConst5 * fTemp9;
			float fTemp10 = fRec11[1] + fConst4 * fTemp9;
			fRec12[0] = fRec12[1] + fConst6 * fTemp10;
			float fRec13 = fRec12[1] + fConst2 * fTemp10;
			float fTemp11 = fRec13 + fTemp3 - (1.4142135f * (fRec9 + fRec5) + fRec10 + fRec6);
			fVec2[IOTA0 & 1023] = fTemp11;
			int iTemp12 = iSlow9 + iRec15[1];
			iRec14[0] = ((iTemp0) ? 0 : (iSlow10 + iRec14[1] + (iTemp12 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp0) ? 0 : iTemp12 & 16777215);
			float fTemp13 = 0.0008f * ftbl0Fm_rotorSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec14[0] >> 6)), 65535))];
			float fTemp14 = std::max<float>(0.0f, std::min<float>(fConst0 * (fTemp13 + 0.002f), fConst10));
			int iTemp15 = int(std::min<float>(fConst9, fTemp14));
			float fTemp16 = std::floor(fTemp14);
			output0[i0] = FAUSTFLOAT((fVec2[(IOTA0 - std::min<int>(iConst8, std::max<int>(0, iTemp15))) & 1023] * (fTemp16 + (1.0f - fTemp14)) + (fTemp14 - fTemp16) * fVec2[(IOTA0 - std::min<int>(iConst8, std::max<int>(0, iTemp15 + 1))) & 1023]) * (1.0f - fSlow5 * (fTemp2 + 1.0f)));
			float fTemp17 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.002f - fTemp13), fConst10));
			int iTemp18 = int(std::min<float>(fConst9, fTemp17));
			float fTemp19 = std::floor(fTemp17);
			output1[i0] = FAUSTFLOAT((fVec2[(IOTA0 - std::min<int>(iConst8, std::max<int>(0, iTemp18))) & 1023] * (fTemp19 + (1.0f - fTemp17)) + (fTemp17 - fTemp19) * fVec2[(IOTA0 - std::min<int>(iConst8, std::max<int>(0, iTemp18 + 1))) & 1023]) * (1.0f - fSlow5 * (1.0f - fTemp2)));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			IOTA0 = IOTA0 + 1;
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
		}
	}
};
dsp* makeFm_rotor()    { return new Fm_rotor(); }

class Fm_vibratoSIG0 {
  private:
	int iVec2[2];
	int iRec0[2];
  public:
	int getNumInputsFm_vibratoSIG0() {
		return 0;
	}
	int getNumOutputsFm_vibratoSIG0() {
		return 1;
	}
	void instanceInitFm_vibratoSIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec0[l3] = 0;
		}
	}
	void fillFm_vibratoSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec0[0] = (iVec2[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec2[1] = iVec2[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fm_vibratoSIG0* newFm_vibratoSIG0() { return (Fm_vibratoSIG0*)new Fm_vibratoSIG0(); }
static void deleteFm_vibratoSIG0(Fm_vibratoSIG0* dsp) { delete dsp; }
class Fm_vibratoSIG1 {
  private:
	int iVec4[2];
	int iRec3[2];
  public:
	int getNumInputsFm_vibratoSIG1() {
		return 0;
	}
	int getNumOutputsFm_vibratoSIG1() {
		return 1;
	}
	void instanceInitFm_vibratoSIG1(int sample_rate) {
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iVec4[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec3[l8] = 0;
		}
	}
	void fillFm_vibratoSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec4[0] = 1;
			iRec3[0] = (iVec4[1] + iRec3[1]) % 65536;
			table[i2] = std::cos(9.58738e-05f * float(iRec3[0]));
			iVec4[1] = iVec4[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Fm_vibratoSIG1* newFm_vibratoSIG1() { return (Fm_vibratoSIG1*)new Fm_vibratoSIG1(); }
static void deleteFm_vibratoSIG1(Fm_vibratoSIG1* dsp) { delete dsp; }
static float ftbl0Fm_vibratoSIG0[65536];
static float ftbl1Fm_vibratoSIG1[65536];
class Fm_vibrato : public dsp {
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
	float fVec3[4096];
	FAUSTFLOAT fHslider2;
 public:
	Fm_vibrato() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_vibratoSIG0* sig0 = newFm_vibratoSIG0();
		sig0->instanceInitFm_vibratoSIG0(sample_rate);
		sig0->fillFm_vibratoSIG0(65536, ftbl0Fm_vibratoSIG0);
		Fm_vibratoSIG1* sig1 = newFm_vibratoSIG1();
		sig1->instanceInitFm_vibratoSIG1(sample_rate);
		sig1->fillFm_vibratoSIG1(65536, ftbl1Fm_vibratoSIG1);
		deleteFm_vibratoSIG0(sig0);
		deleteFm_vibratoSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = 0.5f * fConst0;
		iConst2 = int(fConst1) + 1;
		fConst3 = float(iConst2);
		fConst4 = 1.0f / fConst0;
		fConst5 = fConst1 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5.0f);
		fHslider1 = FAUSTFLOAT(0.35f);
		fHslider2 = FAUSTFLOAT(0.3f);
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
		for (int l6 = 0; l6 < 4096; l6 = l6 + 1) {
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
	virtual Fm_vibrato* clone() {
		return new Fm_vibrato();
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
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0117f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Spread", &fHslider2, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow5 = 0.0045f * float(fHslider1);
		float fSlow6 = 3.1415927f * float(fHslider2);
		float fSlow7 = std::sin(fSlow6);
		float fSlow8 = std::cos(fSlow6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[IOTA0 & 2047] = fTemp0;
			iVec1[0] = 1;
			int iTemp1 = 1 - iVec1[1];
			int iTemp2 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp1) ? 0 : (iSlow4 + iRec1[1] + (iTemp2 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			int iTemp3 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535));
			float fTemp4 = ftbl0Fm_vibratoSIG0[iTemp3];
			float fTemp5 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * fTemp4 + 0.006f), fConst5));
			int iTemp6 = int(std::min<float>(fConst3, fTemp5));
			float fTemp7 = std::floor(fTemp5);
			output0[i0] = FAUSTFLOAT(fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp6))) & 2047] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fVec0[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp6 + 1))) & 2047]);
			float fTemp8 = float(input1[i0]);
			fVec3[IOTA0 & 4095] = fTemp8;
			float fTemp9 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow5 * (fSlow8 * fTemp4 + fSlow7 * ftbl1Fm_vibratoSIG1[iTemp3]) + 0.006f), fConst5));
			int iTemp10 = int(std::min<float>(fConst3, fTemp9));
			float fTemp11 = std::floor(fTemp9);
			output1[i0] = FAUSTFLOAT(fVec3[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp10))) & 4095] * (fTemp11 + (1.0f - fTemp9)) + (fTemp9 - fTemp11) * fVec3[(IOTA0 - std::min<int>(iConst2, std::max<int>(0, iTemp10 + 1))) & 4095]);
			IOTA0 = IOTA0 + 1;
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
		}
	}
};
dsp* makeFm_vibrato()    { return new Fm_vibrato(); }

class Fm_drift : public dsp {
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
	float fConst5;
	float fRec6[2];
	float fRec7[2];
	int iRec8[2];
	float fRec5[2];
	float fRec3[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	float fConst6;
	float fVec2[131072];
 public:
	Fm_drift() {}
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
		fConst4 = 3.1415927f / fConst0;
		fConst5 = 6.2831855f / fConst0;
		fConst6 = fConst1 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.2f);
		fHslider1 = FAUSTFLOAT(0.4f);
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
			fRec6[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec7[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec8[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec0[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec1[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 131072; l9 = l9 + 1) {
			fVec2[l9] = 0.0f;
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
	virtual Fm_drift* clone() {
		return new Fm_drift();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Drift", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.1f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0079f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * fSlow0, 1.5676547f)));
		float fSlow2 = fSlow1 + 1.0f;
		float fSlow3 = fConst5 * fSlow0;
		float fSlow4 = std::cos(fSlow3);
		float fSlow5 = std::sin(fSlow3);
		float fSlow6 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 + 1.0f));
		float fSlow7 = 2.0f * fSlow6;
		float fSlow8 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 * fSlow2 + 1.0f));
		float fSlow9 = 2.0f * fSlow8;
		float fSlow10 = 2.0f * fSlow1;
		float fSlow11 = 0.01f * float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[IOTA0 & 131071] = fTemp0;
			iVec1[0] = 1;
			fRec6[0] = fSlow5 * fRec7[1] + fSlow4 * fRec6[1];
			fRec7[0] = float(1 - iVec1[1]) + fSlow4 * fRec7[1] - fSlow5 * fRec6[1];
			iRec8[0] = 1103515245 * iRec8[1] + 12345;
			fRec5[0] = (((fRec6[1] <= 0.0f) & (fRec6[0] > 0.0f)) ? 4.656613e-10f * float(iRec8[0]) : fRec5[1]);
			float fTemp1 = fRec5[0] - fRec3[1];
			fRec3[0] = fRec3[1] + fSlow7 * fTemp1;
			float fRec4 = fRec3[1] + fSlow6 * fTemp1;
			float fTemp2 = fRec4 - (fSlow2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow9 * fTemp2;
			float fTemp3 = fRec0[1] + fSlow8 * fTemp2;
			fRec1[0] = fRec1[1] + fSlow10 * fTemp3;
			float fRec2 = fRec1[1] + fSlow1 * fTemp3;
			float fTemp4 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow11 * fRec2 + 0.012f), fConst6));
			int iTemp5 = int(std::min<float>(fConst3, fTemp4));
			int iTemp6 = std::min<int>(iConst2, std::max<int>(0, iTemp5 + 1));
			float fTemp7 = std::floor(fTemp4);
			float fTemp8 = fTemp4 - fTemp7;
			float fTemp9 = fTemp7 + (1.0f - fTemp4);
			int iTemp10 = std::min<int>(iConst2, std::max<int>(0, iTemp5));
			output0[i0] = FAUSTFLOAT(fVec0[(IOTA0 - iTemp10) & 131071] * fTemp9 + fTemp8 * fVec0[(IOTA0 - iTemp6) & 131071]);
			float fTemp11 = float(input1[i0]);
			fVec2[IOTA0 & 131071] = fTemp11;
			output1[i0] = FAUSTFLOAT(fTemp9 * fVec2[(IOTA0 - iTemp10) & 131071] + fTemp8 * fVec2[(IOTA0 - iTemp6) & 131071]);
			IOTA0 = IOTA0 + 1;
			iVec1[1] = iVec1[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			iRec8[1] = iRec8[0];
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFm_drift()    { return new Fm_drift(); }

class Fm_ringmodSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFm_ringmodSIG0() {
		return 0;
	}
	int getNumOutputsFm_ringmodSIG0() {
		return 1;
	}
	void instanceInitFm_ringmodSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFm_ringmodSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fm_ringmodSIG0* newFm_ringmodSIG0() { return (Fm_ringmodSIG0*)new Fm_ringmodSIG0(); }
static void deleteFm_ringmodSIG0(Fm_ringmodSIG0* dsp) { delete dsp; }
static float ftbl0Fm_ringmodSIG0[65536];
class Fm_ringmod : public dsp {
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
	Fm_ringmod() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_ringmodSIG0* sig0 = newFm_ringmodSIG0();
		sig0->instanceInitFm_ringmodSIG0(sample_rate);
		sig0->fillFm_ringmodSIG0(65536, ftbl0Fm_ringmodSIG0);
		deleteFm_ringmodSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = 1.0f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.0f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(3.2e+02f);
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
	virtual Fm_ringmod* clone() {
		return new Fm_ringmod();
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
		ui_interface->addHorizontalSlider("Frequency", &fHslider2, FAUSTFLOAT(3.2e+02f), FAUSTFLOAT(1.0f), FAUSTFLOAT(6e+03f), FAUSTFLOAT(5.999f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Wobble", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.1f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0119f));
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
			float fTemp2 = fSlow6 * std::pow(2.0f, fSlow5 * ftbl0Fm_ringmodSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))]);
			float fTemp3 = 1.0737418e+09f * (fTemp2 - std::rint(fTemp2));
			float fTemp4 = std::floor(fTemp3);
			int iTemp5 = iRec2[1] + int(16777216.0f * (fTemp3 - fTemp4));
			iRec1[0] = ((iTemp0) ? 0 : (iRec1[1] + int(fTemp4) + (iTemp5 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp5 & 16777215);
			float fTemp6 = 1.0f - fSlow7 * (1.0f - ftbl0Fm_ringmodSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))]);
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
dsp* makeFm_ringmod()    { return new Fm_ringmod(); }

class Fm_ssb : public dsp {
 private:
	float fRec3[3];
	float fRec2[3];
	float fRec1[3];
	float fRec0[3];
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec4[2];
	float fRec5[2];
	float fRec9[3];
	float fRec8[3];
	float fRec7[3];
	float fRec6[3];
	float fVec1[2];
	float fRec13[3];
	float fRec12[3];
	float fRec11[3];
	float fRec10[3];
	FAUSTFLOAT fHslider1;
	float fRec14[2];
	float fRec15[2];
	float fRec19[3];
	float fRec18[3];
	float fRec17[3];
	float fRec16[3];
	float fVec2[2];
 public:
	Fm_ssb() {}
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
		fHslider0 = FAUSTFLOAT(4e+01f);
		fHslider1 = FAUSTFLOAT(45.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 3; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 3; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 3; l2 = l2 + 1) {
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 3; l3 = l3 + 1) {
			fRec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec0[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 3; l7 = l7 + 1) {
			fRec9[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 3; l8 = l8 + 1) {
			fRec8[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 3; l9 = l9 + 1) {
			fRec7[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 3; l10 = l10 + 1) {
			fRec6[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec1[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 3; l12 = l12 + 1) {
			fRec13[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 3; l13 = l13 + 1) {
			fRec12[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 3; l14 = l14 + 1) {
			fRec11[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 3; l15 = l15 + 1) {
			fRec10[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec14[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec15[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 3; l18 = l18 + 1) {
			fRec19[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 3; l19 = l19 + 1) {
			fRec18[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 3; l20 = l20 + 1) {
			fRec17[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 3; l21 = l21 + 1) {
			fRec16[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fVec2[l22] = 0.0f;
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
	virtual Fm_ssb* clone() {
		return new Fm_ssb();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Shift", &fHslider0, FAUSTFLOAT(4e+01f), FAUSTFLOAT(-8e+02f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(1.6f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Shift right", &fHslider1, FAUSTFLOAT(45.0f), FAUSTFLOAT(-8e+02f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(1.6f));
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
		float fSlow3 = fConst0 * float(fHslider1);
		float fSlow4 = std::cos(fSlow3);
		float fSlow5 = std::sin(fSlow3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fRec3[0] = fTemp0 + 0.1617585f * fRec3[2];
			fRec2[0] = 0.1617585f * fRec3[0] + 0.73302895f * fRec2[2] - fRec3[2];
			fRec1[0] = 0.73302895f * fRec2[0] + 0.9453497f * fRec1[2] - fRec2[2];
			fRec0[0] = 0.9453497f * fRec1[0] + 0.99059916f * fRec0[2] - fRec1[2];
			iVec0[0] = 1;
			fRec4[0] = fSlow2 * fRec5[1] + fSlow1 * fRec4[1];
			float fTemp1 = float(1 - iVec0[1]);
			fRec5[0] = fTemp1 + fSlow1 * fRec5[1] - fSlow2 * fRec4[1];
			fRec9[0] = fTemp0 + 0.47940087f * fRec9[2];
			fRec8[0] = 0.47940087f * fRec9[0] + 0.8762185f * fRec8[2] - fRec9[2];
			fRec7[0] = 0.8762185f * fRec8[0] + 0.9765976f * fRec7[2] - fRec8[2];
			fRec6[0] = 0.9765976f * fRec7[0] + 0.9974992f * fRec6[2] - fRec7[2];
			fVec1[0] = 0.9974992f * fRec6[0] - fRec6[2];
			output0[i0] = FAUSTFLOAT(fRec4[0] * fVec1[1] - fRec5[0] * (0.99059916f * fRec0[0] - fRec0[2]));
			float fTemp2 = float(input1[i0]);
			fRec13[0] = fTemp2 + 0.1617585f * fRec13[2];
			fRec12[0] = 0.1617585f * fRec13[0] + 0.73302895f * fRec12[2] - fRec13[2];
			fRec11[0] = 0.73302895f * fRec12[0] + 0.9453497f * fRec11[2] - fRec12[2];
			fRec10[0] = 0.9453497f * fRec11[0] + 0.99059916f * fRec10[2] - fRec11[2];
			fRec14[0] = fSlow5 * fRec15[1] + fSlow4 * fRec14[1];
			fRec15[0] = fTemp1 + fSlow4 * fRec15[1] - fSlow5 * fRec14[1];
			fRec19[0] = fTemp2 + 0.47940087f * fRec19[2];
			fRec18[0] = 0.47940087f * fRec19[0] + 0.8762185f * fRec18[2] - fRec19[2];
			fRec17[0] = 0.8762185f * fRec18[0] + 0.9765976f * fRec17[2] - fRec18[2];
			fRec16[0] = 0.9765976f * fRec17[0] + 0.9974992f * fRec16[2] - fRec17[2];
			fVec2[0] = 0.9974992f * fRec16[0] - fRec16[2];
			output1[i0] = FAUSTFLOAT(fRec14[0] * fVec2[1] - fRec15[0] * (0.99059916f * fRec10[0] - fRec10[2]));
			fRec3[2] = fRec3[1];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
			iVec0[1] = iVec0[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec9[2] = fRec9[1];
			fRec9[1] = fRec9[0];
			fRec8[2] = fRec8[1];
			fRec8[1] = fRec8[0];
			fRec7[2] = fRec7[1];
			fRec7[1] = fRec7[0];
			fRec6[2] = fRec6[1];
			fRec6[1] = fRec6[0];
			fVec1[1] = fVec1[0];
			fRec13[2] = fRec13[1];
			fRec13[1] = fRec13[0];
			fRec12[2] = fRec12[1];
			fRec12[1] = fRec12[0];
			fRec11[2] = fRec11[1];
			fRec11[1] = fRec11[0];
			fRec10[2] = fRec10[1];
			fRec10[1] = fRec10[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec19[2] = fRec19[1];
			fRec19[1] = fRec19[0];
			fRec18[2] = fRec18[1];
			fRec18[1] = fRec18[0];
			fRec17[2] = fRec17[1];
			fRec17[1] = fRec17[0];
			fRec16[2] = fRec16[1];
			fRec16[1] = fRec16[0];
			fVec2[1] = fVec2[0];
		}
	}
};
dsp* makeFm_ssb()    { return new Fm_ssb(); }

class Fm_ssbfb : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	float fRec4[3];
	float fRec3[3];
	float fRec2[3];
	float fRec1[3];
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec5[2];
	float fRec6[2];
	float fRec10[3];
	float fRec9[3];
	float fRec8[3];
	float fRec7[3];
	float fVec1[2];
	int IOTA0;
	float fVec2[65536];
	int iConst3;
	float fConst4;
	FAUSTFLOAT fHslider2;
	float fConst5;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	float fRec15[3];
	float fRec14[3];
	float fRec13[3];
	float fRec12[3];
	float fRec19[3];
	float fRec18[3];
	float fRec17[3];
	float fRec16[3];
	float fVec3[2];
	float fVec4[65536];
	float fRec11[2];
 public:
	Fm_ssbfb() {}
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
		fConst5 = fConst2 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.7f);
		fHslider1 = FAUSTFLOAT(3e+01f);
		fHslider2 = FAUSTFLOAT(0.02f);
		fHslider3 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 3; l1 = l1 + 1) {
			fRec4[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 3; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 3; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 3; l4 = l4 + 1) {
			fRec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec6[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 3; l7 = l7 + 1) {
			fRec10[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 3; l8 = l8 + 1) {
			fRec9[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 3; l9 = l9 + 1) {
			fRec8[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 3; l10 = l10 + 1) {
			fRec7[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec1[l11] = 0.0f;
		}
		IOTA0 = 0;
		for (int l12 = 0; l12 < 65536; l12 = l12 + 1) {
			fVec2[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec0[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 3; l14 = l14 + 1) {
			fRec15[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 3; l15 = l15 + 1) {
			fRec14[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 3; l16 = l16 + 1) {
			fRec13[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 3; l17 = l17 + 1) {
			fRec12[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 3; l18 = l18 + 1) {
			fRec19[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 3; l19 = l19 + 1) {
			fRec18[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 3; l20 = l20 + 1) {
			fRec17[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 3; l21 = l21 + 1) {
			fRec16[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fVec3[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 65536; l23 = l23 + 1) {
			fVec4[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec11[l24] = 0.0f;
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
	virtual Fm_ssbfb* clone() {
		return new Fm_ssbfb();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Shift", &fHslider1, FAUSTFLOAT(3e+01f), FAUSTFLOAT(-4e+02f), FAUSTFLOAT(4e+02f), FAUSTFLOAT(0.8f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Gap", &fHslider2, FAUSTFLOAT(0.02f), FAUSTFLOAT(0.001f), FAUSTFLOAT(0.3f), FAUSTFLOAT(0.000299f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Spiral", &fHslider0, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst1 * float(fHslider1);
		float fSlow2 = std::cos(fSlow1);
		float fSlow3 = std::sin(fSlow1);
		float fSlow4 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider2), fConst5));
		int iSlow5 = int(std::min<float>(fConst4, fSlow4));
		int iSlow6 = std::min<int>(iConst3, std::max<int>(0, iSlow5 + 1));
		float fSlow7 = std::floor(fSlow4);
		float fSlow8 = fSlow4 - fSlow7;
		int iSlow9 = std::min<int>(iConst3, std::max<int>(0, iSlow5));
		float fSlow10 = fSlow7 + (1.0f - fSlow4);
		float fSlow11 = float(fHslider3);
		float fSlow12 = 1.0f - fSlow11;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 + fSlow0 * fRec0[1];
			fRec4[0] = fTemp1 + 0.1617585f * fRec4[2];
			fRec3[0] = 0.1617585f * fRec4[0] + 0.73302895f * fRec3[2] - fRec4[2];
			fRec2[0] = 0.73302895f * fRec3[0] + 0.9453497f * fRec2[2] - fRec3[2];
			fRec1[0] = 0.9453497f * fRec2[0] + 0.99059916f * fRec1[2] - fRec2[2];
			fRec5[0] = fSlow3 * fRec6[1] + fSlow2 * fRec5[1];
			fRec6[0] = float(1 - iVec0[1]) + fSlow2 * fRec6[1] - fSlow3 * fRec5[1];
			fRec10[0] = fTemp1 + 0.47940087f * fRec10[2];
			fRec9[0] = 0.47940087f * fRec10[0] + 0.8762185f * fRec9[2] - fRec10[2];
			fRec8[0] = 0.8762185f * fRec9[0] + 0.9765976f * fRec8[2] - fRec9[2];
			fRec7[0] = 0.9765976f * fRec8[0] + 0.9974992f * fRec7[2] - fRec8[2];
			fVec1[0] = 0.9974992f * fRec7[0] - fRec7[2];
			float fTemp2 = fRec5[0] * fVec1[1] - fRec6[0] * (0.99059916f * fRec1[0] - fRec1[2]);
			fVec2[IOTA0 & 65535] = fTemp2;
			fRec0[0] = fSlow10 * fVec2[(IOTA0 - iSlow9) & 65535] + fSlow8 * fVec2[(IOTA0 - iSlow6) & 65535];
			output0[i0] = FAUSTFLOAT(fSlow12 * fTemp0 + fSlow11 * fRec0[0]);
			float fTemp3 = float(input1[i0]);
			float fTemp4 = fTemp3 + fSlow0 * fRec11[1];
			fRec15[0] = fTemp4 + 0.1617585f * fRec15[2];
			fRec14[0] = 0.1617585f * fRec15[0] + 0.73302895f * fRec14[2] - fRec15[2];
			fRec13[0] = 0.73302895f * fRec14[0] + 0.9453497f * fRec13[2] - fRec14[2];
			fRec12[0] = 0.9453497f * fRec13[0] + 0.99059916f * fRec12[2] - fRec13[2];
			fRec19[0] = fTemp4 + 0.47940087f * fRec19[2];
			fRec18[0] = 0.47940087f * fRec19[0] + 0.8762185f * fRec18[2] - fRec19[2];
			fRec17[0] = 0.8762185f * fRec18[0] + 0.9765976f * fRec17[2] - fRec18[2];
			fRec16[0] = 0.9765976f * fRec17[0] + 0.9974992f * fRec16[2] - fRec17[2];
			fVec3[0] = 0.9974992f * fRec16[0] - fRec16[2];
			float fTemp5 = fRec5[0] * fVec3[1] - fRec6[0] * (0.99059916f * fRec12[0] - fRec12[2]);
			fVec4[IOTA0 & 65535] = fTemp5;
			fRec11[0] = fSlow10 * fVec4[(IOTA0 - iSlow9) & 65535] + fSlow8 * fVec4[(IOTA0 - iSlow6) & 65535];
			output1[i0] = FAUSTFLOAT(fSlow12 * fTemp3 + fSlow11 * fRec11[0]);
			iVec0[1] = iVec0[0];
			fRec4[2] = fRec4[1];
			fRec4[1] = fRec4[0];
			fRec3[2] = fRec3[1];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec1[2] = fRec1[1];
			fRec1[1] = fRec1[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec10[2] = fRec10[1];
			fRec10[1] = fRec10[0];
			fRec9[2] = fRec9[1];
			fRec9[1] = fRec9[0];
			fRec8[2] = fRec8[1];
			fRec8[1] = fRec8[0];
			fRec7[2] = fRec7[1];
			fRec7[1] = fRec7[0];
			fVec1[1] = fVec1[0];
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
			fRec15[2] = fRec15[1];
			fRec15[1] = fRec15[0];
			fRec14[2] = fRec14[1];
			fRec14[1] = fRec14[0];
			fRec13[2] = fRec13[1];
			fRec13[1] = fRec13[0];
			fRec12[2] = fRec12[1];
			fRec12[1] = fRec12[0];
			fRec19[2] = fRec19[1];
			fRec19[1] = fRec19[0];
			fRec18[2] = fRec18[1];
			fRec18[1] = fRec18[0];
			fRec17[2] = fRec17[1];
			fRec17[1] = fRec17[0];
			fRec16[2] = fRec16[1];
			fRec16[1] = fRec16[0];
			fVec3[1] = fVec3[0];
			fRec11[1] = fRec11[0];
		}
	}
};
dsp* makeFm_ssbfb()    { return new Fm_ssbfb(); }

/* link with : "" */
class Fm_autopan2SIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFm_autopan2SIG0() {
		return 0;
	}
	int getNumOutputsFm_autopan2SIG0() {
		return 1;
	}
	void instanceInitFm_autopan2SIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFm_autopan2SIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fm_autopan2SIG0* newFm_autopan2SIG0() { return (Fm_autopan2SIG0*)new Fm_autopan2SIG0(); }
static void deleteFm_autopan2SIG0(Fm_autopan2SIG0* dsp) { delete dsp; }
static float ftbl0Fm_autopan2SIG0[65536];
class Fm_autopan2 : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
 public:
	Fm_autopan2() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_autopan2SIG0* sig0 = newFm_autopan2SIG0();
		sig0->instanceInitFm_autopan2SIG0(sample_rate);
		sig0->fillFm_autopan2SIG0(65536, ftbl0Fm_autopan2SIG0);
		deleteFm_autopan2SIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = 1.0f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(0.33f);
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
	virtual Fm_autopan2* clone() {
		return new Fm_autopan2();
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
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.05f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.01195f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Edge", &fHslider1, FAUSTFLOAT(0.33f), FAUSTFLOAT(0.33f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00567f));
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
		float fSlow5 = 3.0f * float(fHslider1);
		float fSlow6 = 0.5f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = tanhf(fSlow5 * ftbl0Fm_autopan2SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))]);
			output0[i0] = FAUSTFLOAT(float(input0[i0]) * std::sqrt(1.0f - fSlow6 * (fTemp2 + 1.0f)));
			output1[i0] = FAUSTFLOAT(float(input1[i0]) * std::sqrt(1.0f - fSlow6 * (1.0f - fTemp2)));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
		}
	}
};
dsp* makeFm_autopan2()    { return new Fm_autopan2(); }

class Fm_stutter : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int iVec0[2];
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	int iRec0[2];
	int iRec1[2];
	float fVec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider2;
 public:
	Fm_stutter() {}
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
		fHslider1 = FAUSTFLOAT(8.0f);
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
	virtual Fm_stutter* clone() {
		return new Fm_stutter();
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
		ui_interface->addHorizontalSlider("Speed", &fHslider1, FAUSTFLOAT(8.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.0295f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Duty", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.0009f));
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
			float fTemp2 = float((5.9604645e-08f * float(iRec0[0] >> 6)) <= fSlow0);
			fVec1[0] = fTemp2;
			fRec2[0] = 0.99f * (fRec2[1] + std::min<float>(3.4028235e+38f, fVec1[1] - fTemp2));
			float fTemp3 = 1.0f - fSlow6 * (1.0f - (fRec2[0] + fTemp2));
			output0[i0] = FAUSTFLOAT(float(input0[i0]) * fTemp3);
			output1[i0] = FAUSTFLOAT(float(input1[i0]) * fTemp3);
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFm_stutter()    { return new Fm_stutter(); }

class Fm_scatter : public dsp {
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
	float fRec0[2];
	FAUSTFLOAT fHslider1;
 public:
	Fm_scatter() {}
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
		fHslider0 = FAUSTFLOAT(8.0f);
		fHslider1 = FAUSTFLOAT(1.0f);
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
	virtual Fm_scatter* clone() {
		return new Fm_scatter();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Width", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider0, FAUSTFLOAT(8.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.0395f));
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
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec3[1];
			iRec2[0] = ((iTemp0) ? 0 : (iSlow4 + iRec2[1] + (iTemp1 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec2[0] >> 6);
			fVec1[0] = fTemp2;
			iRec4[0] = 1103515245 * iRec4[1] + 12345;
			fRec1[0] = ((float((5.9604645e-08f * (fTemp2 - fVec1[1])) < 0.0f) > 0.5f) ? 4.656613e-10f * float(iRec4[0]) : fRec1[1]);
			fRec0[0] = 0.997f * (fRec0[1] + std::min<float>(3.4028235e+38f, fRec1[1] - fRec1[0]));
			float fTemp3 = 0.5f * (fSlow5 * (fRec1[0] + fRec0[0]) + 1.0f);
			float fTemp4 = float(input0[i0]) + float(input1[i0]);
			output0[i0] = FAUSTFLOAT(0.6f * fTemp4 * std::sqrt(fTemp3));
			output1[i0] = FAUSTFLOAT(0.6f * fTemp4 * std::sqrt(1.0f - fTemp3));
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
dsp* makeFm_scatter()    { return new Fm_scatter(); }

class Fm_combmoveSIG0 {
  private:
	int iVec2[2];
	int iRec1[2];
  public:
	int getNumInputsFm_combmoveSIG0() {
		return 0;
	}
	int getNumOutputsFm_combmoveSIG0() {
		return 1;
	}
	void instanceInitFm_combmoveSIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec1[l3] = 0;
		}
	}
	void fillFm_combmoveSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec1[0] = (iVec2[1] + iRec1[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec1[0]));
			iVec2[1] = iVec2[0];
			iRec1[1] = iRec1[0];
		}
	}
};
static Fm_combmoveSIG0* newFm_combmoveSIG0() { return (Fm_combmoveSIG0*)new Fm_combmoveSIG0(); }
static void deleteFm_combmoveSIG0(Fm_combmoveSIG0* dsp) { delete dsp; }
static float ftbl0Fm_combmoveSIG0[65536];
class Fm_combmove : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int IOTA0;
	float fVec1[32768];
	int fSampleRate;
	float fConst0;
	int iConst2;
	float fConst3;
	FAUSTFLOAT fHslider1;
	float fConst4;
	int iRec2[2];
	int iRec3[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst5;
	float fRec0[2];
	FAUSTFLOAT fHslider4;
	float fVec3[32768];
	float fRec4[2];
 public:
	Fm_combmove() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_combmoveSIG0* sig0 = newFm_combmoveSIG0();
		sig0->instanceInitFm_combmoveSIG0(sample_rate);
		sig0->fillFm_combmoveSIG0(65536, ftbl0Fm_combmoveSIG0);
		deleteFm_combmoveSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = 0.5f * fConst0;
		iConst2 = int(fConst1) + 1;
		fConst3 = float(iConst2);
		fConst4 = 1.0f / fConst0;
		fConst5 = fConst1 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.8f);
		fHslider1 = FAUSTFLOAT(0.3f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fHslider3 = FAUSTFLOAT(1.5e+02f);
		fHslider4 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 32768; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec3[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 32768; l7 = l7 + 1) {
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
	virtual Fm_combmove* clone() {
		return new Fm_combmove();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Pitch", &fHslider3, FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.46f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Sway", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider1, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.02f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00798f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Feedback", &fHslider0, FAUSTFLOAT(0.8f), FAUSTFLOAT(-0.97f), FAUSTFLOAT(0.97f), FAUSTFLOAT(0.00194f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst4 * float(fHslider1);
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = float(fHslider2);
		float fSlow7 = fConst0 / float(fHslider3);
		float fSlow8 = float(fHslider4);
		float fSlow9 = 0.5f * fSlow8;
		float fSlow10 = 1.0f - fSlow8;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 + fSlow0 * fRec0[1];
			fVec1[IOTA0 & 32767] = fTemp1;
			int iTemp2 = 1 - iVec0[1];
			int iTemp3 = iSlow4 + iRec3[1];
			iRec2[0] = ((iTemp2) ? 0 : (iSlow5 + iRec2[1] + (iTemp3 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp2) ? 0 : iTemp3 & 16777215);
			float fTemp4 = std::max<float>(0.0f, std::min<float>(fSlow7 / std::pow(2.0f, fSlow6 * ftbl0Fm_combmoveSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec2[0] >> 6)), 65535))]), fConst5));
			int iTemp5 = int(std::min<float>(fConst3, fTemp4));
			int iTemp6 = std::min<int>(iConst2, std::max<int>(0, iTemp5 + 1));
			float fTemp7 = std::floor(fTemp4);
			float fTemp8 = fTemp4 - fTemp7;
			float fTemp9 = fTemp7 + (1.0f - fTemp4);
			int iTemp10 = std::min<int>(iConst2, std::max<int>(0, iTemp5));
			fRec0[0] = fVec1[(IOTA0 - iTemp10) & 32767] * fTemp9 + fTemp8 * fVec1[(IOTA0 - iTemp6) & 32767];
			output0[i0] = FAUSTFLOAT(fSlow10 * fTemp0 + fSlow9 * fRec0[0]);
			float fTemp11 = float(input1[i0]);
			float fTemp12 = fTemp11 + fSlow0 * fRec4[1];
			fVec3[IOTA0 & 32767] = fTemp12;
			fRec4[0] = fTemp9 * fVec3[(IOTA0 - iTemp10) & 32767] + fTemp8 * fVec3[(IOTA0 - iTemp6) & 32767];
			output1[i0] = FAUSTFLOAT(fSlow10 * fTemp11 + fSlow9 * fRec4[0]);
			iVec0[1] = iVec0[0];
			IOTA0 = IOTA0 + 1;
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			fRec0[1] = fRec0[0];
			fRec4[1] = fRec4[0];
		}
	}
};
dsp* makeFm_combmove()    { return new Fm_combmove(); }

class Fm_tapewowSIG0 {
  private:
	int iVec2[2];
	int iRec3[2];
  public:
	int getNumInputsFm_tapewowSIG0() {
		return 0;
	}
	int getNumOutputsFm_tapewowSIG0() {
		return 1;
	}
	void instanceInitFm_tapewowSIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec3[l3] = 0;
		}
	}
	void fillFm_tapewowSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec3[0] = (iVec2[1] + iRec3[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec3[0]));
			iVec2[1] = iVec2[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Fm_tapewowSIG0* newFm_tapewowSIG0() { return (Fm_tapewowSIG0*)new Fm_tapewowSIG0(); }
static void deleteFm_tapewowSIG0(Fm_tapewowSIG0* dsp) { delete dsp; }
static float ftbl0Fm_tapewowSIG0[65536];
class Fm_tapewow : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int IOTA0;
	float fVec1[8192];
	int iConst3;
	float fConst4;
	int iConst8;
	int iConst9;
	int iRec4[2];
	int iRec5[2];
	int iConst13;
	int iConst14;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider1;
	int iConst18;
	int iConst19;
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider2;
	float fConst20;
	float fRec0[2];
	float fRec1[2];
	float fVec3[8192];
	float fRec10[2];
	float fRec11[2];
 public:
	Fm_tapewow() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_tapewowSIG0* sig0 = newFm_tapewowSIG0();
		sig0->instanceInitFm_tapewowSIG0(sample_rate);
		sig0->fillFm_tapewowSIG0(65536, ftbl0Fm_tapewowSIG0);
		deleteFm_tapewowSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 3.1415927f / fConst0;
		float fConst2 = 0.5f * fConst0;
		iConst3 = int(fConst2) + 1;
		fConst4 = float(iConst3);
		float fConst5 = 11.9f / fConst0;
		float fConst6 = 1.0737418e+09f * (fConst5 - std::rint(fConst5));
		float fConst7 = std::floor(fConst6);
		iConst8 = int(16777216.0f * (fConst6 - fConst7));
		iConst9 = int(fConst7);
		float fConst10 = 7.3f / fConst0;
		float fConst11 = 1.0737418e+09f * (fConst10 - std::rint(fConst10));
		float fConst12 = std::floor(fConst11);
		iConst13 = int(16777216.0f * (fConst11 - fConst12));
		iConst14 = int(fConst12);
		float fConst15 = 0.55f / fConst0;
		float fConst16 = 1.0737418e+09f * (fConst15 - std::rint(fConst15));
		float fConst17 = std::floor(fConst16);
		iConst18 = int(16777216.0f * (fConst16 - fConst17));
		iConst19 = int(fConst17);
		fConst20 = fConst2 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(9e+03f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 8192; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec4[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec5[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec6[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec7[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec8[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec9[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec0[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec1[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 8192; l12 = l12 + 1) {
			fVec3[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec10[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec11[l14] = 0.0f;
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
	virtual Fm_tapewow* clone() {
		return new Fm_tapewow();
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
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(9e+03f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(14.0f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.4142135f;
		float fSlow2 = 0.0012f * float(fHslider1);
		float fSlow3 = 0.006f * float(fHslider2);
		float fSlow4 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow5 = 2.0f * fSlow4;
		float fSlow6 = 2.0f * fSlow0;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = float(input0[i0]);
			fVec1[IOTA0 & 8191] = fTemp0;
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iConst8 + iRec5[1];
			iRec4[0] = ((iTemp1) ? 0 : (iConst9 + iRec4[1] + (iTemp2 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			int iTemp3 = iConst13 + iRec7[1];
			iRec6[0] = ((iTemp1) ? 0 : (iConst14 + iRec6[1] + (iTemp3 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp1) ? 0 : iTemp3 & 16777215);
			int iTemp4 = iConst18 + iRec9[1];
			iRec8[0] = ((iTemp1) ? 0 : (iConst19 + iRec8[1] + (iTemp4 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp1) ? 0 : iTemp4 & 16777215);
			float fTemp5 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow3 * ftbl0Fm_tapewowSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec8[0] >> 6)), 65535))] + fSlow2 * (ftbl0Fm_tapewowSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))] + 0.5f * ftbl0Fm_tapewowSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec4[0] >> 6)), 65535))]) + 0.02f), fConst20));
			int iTemp6 = int(std::min<float>(fConst4, fTemp5));
			int iTemp7 = std::min<int>(iConst3, std::max<int>(0, iTemp6 + 1));
			float fTemp8 = std::floor(fTemp5);
			float fTemp9 = fTemp5 - fTemp8;
			float fTemp10 = fTemp8 + (1.0f - fTemp5);
			int iTemp11 = std::min<int>(iConst3, std::max<int>(0, iTemp6));
			float fTemp12 = fVec1[(IOTA0 - iTemp11) & 8191] * fTemp10 + fTemp9 * fVec1[(IOTA0 - iTemp7) & 8191];
			float fTemp13 = fTemp12 - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow5 * fTemp13;
			float fTemp14 = fRec0[1] + fSlow4 * fTemp13;
			fRec1[0] = fRec1[1] + fSlow6 * fTemp14;
			float fRec2 = fRec1[1] + fSlow0 * fTemp14;
			output0[i0] = FAUSTFLOAT(fRec2);
			float fTemp15 = float(input1[i0]);
			fVec3[IOTA0 & 8191] = fTemp15;
			float fTemp16 = fTemp10 * fVec3[(IOTA0 - iTemp11) & 8191] + fTemp9 * fVec3[(IOTA0 - iTemp7) & 8191];
			float fTemp17 = fTemp16 - (fSlow1 * fRec10[1] + fRec11[1]);
			fRec10[0] = fRec10[1] + fSlow5 * fTemp17;
			float fTemp18 = fRec10[1] + fSlow4 * fTemp17;
			fRec11[0] = fRec11[1] + fSlow6 * fTemp18;
			float fRec12 = fRec11[1] + fSlow0 * fTemp18;
			output1[i0] = FAUSTFLOAT(fRec12);
			iVec0[1] = iVec0[0];
			IOTA0 = IOTA0 + 1;
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
		}
	}
};
dsp* makeFm_tapewow()    { return new Fm_tapewow(); }

class Fm_univibeSIG0 {
  private:
	int iVec0[2];
	int iRec1[2];
  public:
	int getNumInputsFm_univibeSIG0() {
		return 0;
	}
	int getNumOutputsFm_univibeSIG0() {
		return 1;
	}
	void instanceInitFm_univibeSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec1[l1] = 0;
		}
	}
	void fillFm_univibeSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec1[0] = (iVec0[1] + iRec1[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec1[0]));
			iVec0[1] = iVec0[0];
			iRec1[1] = iRec1[0];
		}
	}
};
static Fm_univibeSIG0* newFm_univibeSIG0() { return (Fm_univibeSIG0*)new Fm_univibeSIG0(); }
static void deleteFm_univibeSIG0(Fm_univibeSIG0* dsp) { delete dsp; }
static float ftbl0Fm_univibeSIG0[65536];
class Fm_univibe : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	float fConst2;
	int iRec2[2];
	int iRec3[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst3;
	float fVec2[2];
	float fRec6[2];
	float fRec5[2];
	float fRec4[2];
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	float fVec3[2];
	float fRec10[2];
	float fRec9[2];
	float fRec8[2];
	float fRec7[2];
 public:
	Fm_univibe() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_univibeSIG0* sig0 = newFm_univibeSIG0();
		sig0->instanceInitFm_univibeSIG0(sample_rate);
		sig0->fillFm_univibeSIG0(65536, ftbl0Fm_univibeSIG0);
		deleteFm_univibeSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 0.45f * fConst0;
		fConst2 = 1.0f / fConst0;
		fConst3 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.4f);
		fHslider1 = FAUSTFLOAT(1.8f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(0.0f);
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
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec9[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec8[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec7[l14] = 0.0f;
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
	virtual Fm_univibe* clone() {
		return new Fm_univibe();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Vibrato", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(1.4f), FAUSTFLOAT(0.2f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0098f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Lamp", &fHslider1, FAUSTFLOAT(1.8f), FAUSTFLOAT(0.5f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0035f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst2 * float(fHslider0);
		float fSlow1 = 1.0737418e+09f * (fSlow0 - std::rint(fSlow0));
		float fSlow2 = std::floor(fSlow1);
		int iSlow3 = int(16777216.0f * (fSlow1 - fSlow2));
		int iSlow4 = int(fSlow2);
		float fSlow5 = float(fHslider1);
		float fSlow6 = 7.0f * float(fHslider2);
		float fSlow7 = 1.0f - 0.5f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec3[1];
			iRec2[0] = ((iTemp0) ? 0 : (iSlow4 + iRec2[1] + (iTemp1 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = fSlow6 * std::pow(0.5f * (ftbl0Fm_univibeSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec2[0] >> 6)), 65535))] + 1.0f), fSlow5) + 1.0f;
			float fTemp3 = std::tan(fConst3 * std::min<float>(fConst1, 2.6e+03f * fTemp2));
			float fTemp4 = fTemp3 + 1.0f;
			float fTemp5 = std::tan(fConst3 * std::min<float>(fConst1, 9e+02f * fTemp2));
			float fTemp6 = fTemp5 + 1.0f;
			float fTemp7 = std::tan(fConst3 * std::min<float>(fConst1, 3.2e+02f * fTemp2));
			float fTemp8 = fTemp7 + 1.0f;
			float fTemp9 = std::tan(fConst3 * std::min<float>(fConst1, 9e+01f * fTemp2));
			float fTemp10 = fTemp9 + 1.0f;
			float fTemp11 = float(input0[i0]);
			fVec2[0] = fTemp11;
			float fTemp12 = 1.0f - fTemp9;
			fRec6[0] = fVec2[1] + fTemp12 * (fRec6[1] - fTemp11) / fTemp10;
			float fTemp13 = 1.0f - fTemp7;
			fRec5[0] = fRec6[1] + fTemp13 * (fRec5[1] - fRec6[0]) / fTemp8;
			float fTemp14 = 1.0f - fTemp5;
			fRec4[0] = fRec5[1] + fTemp14 * (fRec4[1] - fRec5[0]) / fTemp6;
			float fTemp15 = 1.0f - fTemp3;
			fRec0[0] = fRec4[1] + fTemp15 * (fRec0[1] - fRec4[0]) / fTemp4;
			output0[i0] = FAUSTFLOAT(fSlow7 * fTemp11 + 0.5f * fRec0[0]);
			float fTemp16 = float(input1[i0]);
			fVec3[0] = fTemp16;
			fRec10[0] = fVec3[1] + fTemp12 * (fRec10[1] - fTemp16) / fTemp10;
			fRec9[0] = fRec10[1] + fTemp13 * (fRec9[1] - fRec10[0]) / fTemp8;
			fRec8[0] = fRec9[1] + fTemp14 * (fRec8[1] - fRec9[0]) / fTemp6;
			fRec7[0] = fRec8[1] + fTemp15 * (fRec7[1] - fRec8[0]) / fTemp4;
			output1[i0] = FAUSTFLOAT(fSlow7 * fTemp16 + 0.5f * fRec7[0]);
			iVec1[1] = iVec1[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			fVec2[1] = fVec2[0];
			fRec6[1] = fRec6[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fVec3[1] = fVec3[0];
			fRec10[1] = fRec10[0];
			fRec9[1] = fRec9[0];
			fRec8[1] = fRec8[0];
			fRec7[1] = fRec7[0];
		}
	}
};
dsp* makeFm_univibe()    { return new Fm_univibe(); }

class Fm_dopplerfanSIG0 {
  private:
	int iVec0[2];
	int iRec2[2];
  public:
	int getNumInputsFm_dopplerfanSIG0() {
		return 0;
	}
	int getNumOutputsFm_dopplerfanSIG0() {
		return 1;
	}
	void instanceInitFm_dopplerfanSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec2[l1] = 0;
		}
	}
	void fillFm_dopplerfanSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec2[0] = (iVec0[1] + iRec2[1]) % 65536;
			table[i1] = std::cos(9.58738e-05f * float(iRec2[0]));
			iVec0[1] = iVec0[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fm_dopplerfanSIG0* newFm_dopplerfanSIG0() { return (Fm_dopplerfanSIG0*)new Fm_dopplerfanSIG0(); }
static void deleteFm_dopplerfanSIG0(Fm_dopplerfanSIG0* dsp) { delete dsp; }
class Fm_dopplerfanSIG1 {
  private:
	int iVec2[2];
	int iRec5[2];
  public:
	int getNumInputsFm_dopplerfanSIG1() {
		return 0;
	}
	int getNumOutputsFm_dopplerfanSIG1() {
		return 1;
	}
	void instanceInitFm_dopplerfanSIG1(int sample_rate) {
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iVec2[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec5[l6] = 0;
		}
	}
	void fillFm_dopplerfanSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec2[0] = 1;
			iRec5[0] = (iVec2[1] + iRec5[1]) % 65536;
			table[i2] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec2[1] = iVec2[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fm_dopplerfanSIG1* newFm_dopplerfanSIG1() { return (Fm_dopplerfanSIG1*)new Fm_dopplerfanSIG1(); }
static void deleteFm_dopplerfanSIG1(Fm_dopplerfanSIG1* dsp) { delete dsp; }
static float ftbl0Fm_dopplerfanSIG0[65536];
static float ftbl1Fm_dopplerfanSIG1[65536];
static float Fm_dopplerfan_faustpower3_f(float value) {
	return value * value * value;
}
class Fm_dopplerfan : public dsp {
 private:
	int iVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec3[2];
	int iRec4[2];
	float fConst2;
	FAUSTFLOAT fHslider1;
	int IOTA0;
	float fVec3[512];
	int iConst4;
	float fConst5;
	FAUSTFLOAT fHslider2;
	float fConst6;
	float fRec0[2];
	float fVec4[512];
	float fRec6[2];
 public:
	Fm_dopplerfan() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fm_dopplerfanSIG0* sig0 = newFm_dopplerfanSIG0();
		sig0->instanceInitFm_dopplerfanSIG0(sample_rate);
		sig0->fillFm_dopplerfanSIG0(65536, ftbl0Fm_dopplerfanSIG0);
		Fm_dopplerfanSIG1* sig1 = newFm_dopplerfanSIG1();
		sig1->instanceInitFm_dopplerfanSIG1(sample_rate);
		sig1->fillFm_dopplerfanSIG1(65536, ftbl1Fm_dopplerfanSIG1);
		deleteFm_dopplerfanSIG0(sig0);
		deleteFm_dopplerfanSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 3.1415927f / fConst0;
		float fConst3 = 0.5f * fConst0;
		iConst4 = int(fConst3) + 1;
		fConst5 = float(iConst4);
		fConst6 = fConst3 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(11.0f);
		fHslider1 = FAUSTFLOAT(0.7f);
		fHslider2 = FAUSTFLOAT(0.5f);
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
		IOTA0 = 0;
		for (int l7 = 0; l7 < 512; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec0[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 512; l9 = l9 + 1) {
			fVec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec6[l10] = 0.0f;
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
	virtual Fm_dopplerfan* clone() {
		return new Fm_dopplerfan();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Pitch", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Chop", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(11.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.029f));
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
		float fSlow6 = 0.0009f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow4 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535));
			float fTemp3 = ftbl0Fm_dopplerfanSIG0[iTemp2];
			float fTemp4 = ftbl1Fm_dopplerfanSIG1[iTemp2];
			float fTemp5 = 0.5403023f * fTemp4 + 0.84147096f * fTemp3 + 1.0f;
			float fTemp6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (4.5e+03f * fTemp5 + 3e+03f), 1.5676547f)));
			float fTemp7 = float(input0[i0]);
			fVec3[IOTA0 & 511] = fTemp7;
			float fTemp8 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * fTemp4 + 0.001f), fConst6));
			int iTemp9 = int(std::min<float>(fConst5, fTemp8));
			float fTemp10 = std::floor(fTemp8);
			float fTemp11 = fTemp6 * ((fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp9))) & 511] * (fTemp10 + (1.0f - fTemp8)) + (fTemp8 - fTemp10) * fVec3[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp9 + 1))) & 511]) * (1.0f - fSlow5 * Fm_dopplerfan_faustpower3_f(0.5f * fTemp5)) - fRec0[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp6 + 1.0f));
			fRec0[0] = fRec0[1] + 2.0f * fTemp11;
			float fRec1 = fRec0[1] + fTemp11;
			output0[i0] = FAUSTFLOAT(fRec1);
			float fTemp12 = 0.5984721f * fTemp3 + (1.0f - 0.8011436f * fTemp4);
			float fTemp13 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (4.5e+03f * fTemp12 + 3e+03f), 1.5676547f)));
			float fTemp14 = float(input1[i0]);
			fVec4[IOTA0 & 511] = fTemp14;
			float fTemp15 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (0.0707372f * fTemp4 + 0.997495f * fTemp3) + 0.001f), fConst6));
			int iTemp16 = int(std::min<float>(fConst5, fTemp15));
			float fTemp17 = std::floor(fTemp15);
			float fTemp18 = fTemp13 * ((fVec4[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp16))) & 511] * (fTemp17 + (1.0f - fTemp15)) + (fTemp15 - fTemp17) * fVec4[(IOTA0 - std::min<int>(iConst4, std::max<int>(0, iTemp16 + 1))) & 511]) * (1.0f - fSlow5 * Fm_dopplerfan_faustpower3_f(0.5f * fTemp12)) - fRec6[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp13 + 1.0f));
			fRec6[0] = fRec6[1] + 2.0f * fTemp18;
			float fRec7 = fRec6[1] + fTemp18;
			output1[i0] = FAUSTFLOAT(fRec7);
			iVec1[1] = iVec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFm_dopplerfan()    { return new Fm_dopplerfan(); }
