// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

class Fhs_bellloopSIG0 {
  private:
	int iVec2[2];
	int iRec10[2];
  public:
	int getNumInputsFhs_bellloopSIG0() {
		return 0;
	}
	int getNumOutputsFhs_bellloopSIG0() {
		return 1;
	}
	void instanceInitFhs_bellloopSIG0(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec2[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec10[l9] = 0;
		}
	}
	void fillFhs_bellloopSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec10[0] = (iVec2[1] + iRec10[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec10[0]));
			iVec2[1] = iVec2[0];
			iRec10[1] = iRec10[0];
		}
	}
};
static Fhs_bellloopSIG0* newFhs_bellloopSIG0() { return (Fhs_bellloopSIG0*)new Fhs_bellloopSIG0(); }
static void deleteFhs_bellloopSIG0(Fhs_bellloopSIG0* dsp) { delete dsp; }
static float ftbl0Fhs_bellloopSIG0[65536];
class Fhs_bellloop : public dsp {
 private:
	int iVec0[2];
	int IOTA0;
	int fSampleRate;
	int iConst3;
	int iConst4;
	float fConst6;
	int iConst7;
	int iConst8;
	float fConst9;
	float fConst11;
	float fConst12;
	float fRec1[2];
	FAUSTFLOAT fHslider0;
	float fConst13;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider1;
	float fConst14;
	int iRec5[2];
	int iRec6[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	float fConst15;
	float fRec7[2];
	FAUSTFLOAT fHslider2;
	int iConst19;
	int iConst20;
	int iRec11[2];
	int iRec12[2];
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider3;
	float fRec13[2];
	float fRec0[65536];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
 public:
	Fhs_bellloop() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fhs_bellloopSIG0* sig0 = newFhs_bellloopSIG0();
		sig0->instanceInitFhs_bellloopSIG0(sample_rate);
		sig0->fillFhs_bellloopSIG0(65536, ftbl0Fhs_bellloopSIG0);
		deleteFhs_bellloopSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = std::max<float>(0.0f, std::min<float>(0.33f * fConst0, 1.31e+05f));
		int iConst2 = int(std::min<float>(131073.0f, fConst1));
		iConst3 = std::min<int>(131073, std::max<int>(0, iConst2 + 1));
		iConst4 = iConst3 + 1;
		float fConst5 = std::floor(fConst1);
		fConst6 = fConst1 - fConst5;
		iConst7 = std::min<int>(131073, std::max<int>(0, iConst2));
		iConst8 = iConst7 + 1;
		fConst9 = fConst5 + (1.0f - fConst1);
		float fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(5654.8667f / fConst0, 1.5676547f)));
		fConst11 = fConst10 * std::min<float>(3.4028235e+38f, 1.0f / (fConst10 + 1.0f));
		fConst12 = 2.0f * fConst11;
		fConst13 = 0.5f / fConst0;
		fConst14 = 1.0f / fConst0;
		fConst15 = std::exp(-(2.857143f / fConst0));
		float fConst16 = 0.7f / fConst0;
		float fConst17 = 1.0737418e+09f * (fConst16 - std::rint(fConst16));
		float fConst18 = std::floor(fConst17);
		iConst19 = int(16777216.0f * (fConst17 - fConst18));
		iConst20 = int(fConst18);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(3.5f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.7f);
		fHslider3 = FAUSTFLOAT(1.4f);
		fHslider4 = FAUSTFLOAT(0.35f);
		fHslider5 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec3[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec4[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec5[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec6[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec7[l7] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec11[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec12[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec8[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec9[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec13[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 65536; l15 = l15 + 1) {
			fRec0[l15] = 0.0f;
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
	virtual Fhs_bellloop* clone() {
		return new Fhs_bellloop();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Ratio", &fHslider1, FAUSTFLOAT(3.5f), FAUSTFLOAT(1.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Metal", &fHslider2, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(1.4f), FAUSTFLOAT(0.1f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0059f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->addHorizontalSlider("Haunt", &fHslider4, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst13 * fSlow0;
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = fConst14 * fSlow0 * float(fHslider1);
		float fSlow7 = 1.0737418e+09f * (fSlow6 - std::rint(fSlow6));
		float fSlow8 = std::floor(fSlow7);
		int iSlow9 = int(16777216.0f * (fSlow7 - fSlow8));
		int iSlow10 = int(fSlow8);
		float fSlow11 = float(fButton0);
		float fSlow12 = float(fHslider2);
		float fSlow13 = fConst14 * fSlow0;
		float fSlow14 = float(fHslider3);
		int iSlow15 = std::fabs(fSlow14) < 1.1920929e-07f;
		float fSlow16 = ((iSlow15) ? 0.0f : std::exp(-(fConst14 / ((iSlow15) ? 1.0f : fSlow14))));
		float fSlow17 = float(fHslider4);
		float fSlow18 = 0.7f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = fConst9 * fRec0[(IOTA0 - iConst8) & 65535] + fConst6 * fRec0[(IOTA0 - iConst4) & 65535] - fRec1[1];
			fRec1[0] = fRec1[1] + fConst12 * fTemp0;
			float fRec2 = fRec1[1] + fConst11 * fTemp0;
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow4 + iRec4[1];
			iRec3[0] = ((iTemp1) ? 0 : (iSlow5 + iRec3[1] + (iTemp2 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = 5.9604645e-08f * float(iRec3[0] >> 6);
			int iTemp4 = iSlow9 + iRec6[1];
			iRec5[0] = ((iTemp1) ? 0 : (iSlow10 + iRec5[1] + (iTemp4 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp1) ? 0 : iTemp4 & 16777215);
			float fTemp5 = 5.9604645e-08f * float(iRec5[0] >> 6);
			fVec1[0] = fSlow11;
			float fTemp6 = fSlow11 - fVec1[1];
			float fTemp7 = fTemp6 * float(fTemp6 > 0.0f);
			float fTemp8 = ((fTemp7 > fRec7[1]) ? 0.0f : fConst15);
			fRec7[0] = fTemp7 * (1.0f - fTemp8) + fRec7[1] * fTemp8;
			int iTemp9 = iConst19 + iRec12[1];
			iRec11[0] = ((iTemp1) ? 0 : (iConst20 + iRec11[1] + (iTemp9 >> 24)) & 1073741823);
			iRec12[0] = ((iTemp1) ? 0 : iTemp9 & 16777215);
			float fTemp10 = fSlow13 * (0.003f * ftbl0Fhs_bellloopSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec11[0] >> 6)), 65535))] + 1.0f);
			float fTemp11 = 1.0737418e+09f * (fTemp10 - std::rint(fTemp10));
			float fTemp12 = std::floor(fTemp11);
			int iTemp13 = iRec9[1] + int(16777216.0f * (fTemp11 - fTemp12));
			iRec8[0] = ((iTemp1) ? 0 : (iRec8[1] + int(fTemp12) + (iTemp13 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp1) ? 0 : iTemp13 & 16777215);
			float fTemp14 = 5.9604645e-08f * float(iRec8[0] >> 6) + fSlow12 * fRec7[0] * std::sin(6.2831855f * (fTemp5 - std::floor(fTemp5)));
			float fTemp15 = ((fTemp7 > fRec13[1]) ? 0.0f : fSlow16);
			fRec13[0] = fTemp7 * (1.0f - fTemp15) + fRec13[1] * fTemp15;
			float fTemp16 = fRec13[0] * (std::sin(6.2831855f * (fTemp14 - std::floor(fTemp14))) + 0.3f * std::sin(6.2831855f * (fTemp3 - std::floor(fTemp3))));
			fRec0[IOTA0 & 65535] = fTemp16 + 0.4f * fRec2;
			output0[i0] = FAUSTFLOAT(fSlow18 * (fTemp16 + fSlow17 * (fConst9 * fRec0[(IOTA0 - iConst7) & 65535] + fConst6 * fRec0[(IOTA0 - iConst3) & 65535])));
			iVec0[1] = iVec0[0];
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			fVec1[1] = fVec1[0];
			fRec7[1] = fRec7[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fRec13[1] = fRec13[0];
		}
	}
};
dsp* makeFhs_bellloop()    { return new Fhs_bellloop(); }

class Fhs_orchhit : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec3[2];
	float fConst2;
	FAUSTFLOAT fHslider0;
	float fConst3;
	int iRec4[2];
	int iRec5[2];
	int iRec7[2];
	int iRec8[2];
	int iRec10[2];
	int iRec11[2];
	int iRec13[2];
	int iRec14[2];
	int iRec16[2];
	int iRec17[2];
	int iRec19[2];
	int iRec20[2];
	int iRec22[2];
	float fConst4;
	float fRec23[2];
	FAUSTFLOAT fHslider1;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fRec24[2];
	FAUSTFLOAT fHslider4;
 public:
	Fhs_orchhit() {}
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
		fConst1 = std::exp(-(8.333333f / fConst0));
		fConst2 = 3.1415927f / fConst0;
		fConst3 = 1.0f / fConst0;
		fConst4 = std::exp(-(2e+01f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(1.2f);
		fHslider2 = FAUSTFLOAT(9.0f);
		fHslider3 = FAUSTFLOAT(0.28f);
		fHslider4 = FAUSTFLOAT(0.8f);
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
			iRec7[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec8[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec10[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec11[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec13[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec14[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec16[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec17[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec19[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec20[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec22[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec23[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec0[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec1[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec24[l18] = 0.0f;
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
	virtual Fhs_orchhit* clone() {
		return new Fhs_orchhit();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Cymbal", &fHslider1, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.004f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Bits", &fHslider2, FAUSTFLOAT(9.0f), FAUSTFLOAT(5.0f), FAUSTFLOAT(16.0f), FAUSTFLOAT(0.011f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider3, FAUSTFLOAT(0.28f), FAUSTFLOAT(0.05f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00195f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		float fSlow2 = std::fabs(3.03f * fSlow1);
		float fSlow3 = fConst3 * fSlow2;
		float fSlow4 = 1.0737418e+09f * (fSlow3 - std::floor(fSlow3));
		float fSlow5 = std::floor(fSlow4);
		int iSlow6 = int(16777216.0f * (fSlow4 - fSlow5));
		int iSlow7 = int(fSlow5);
		float fSlow8 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow2));
		float fSlow9 = std::fabs(2.016f * fSlow1);
		float fSlow10 = fConst3 * fSlow9;
		float fSlow11 = 1.0737418e+09f * (fSlow10 - std::floor(fSlow10));
		float fSlow12 = std::floor(fSlow11);
		int iSlow13 = int(16777216.0f * (fSlow11 - fSlow12));
		int iSlow14 = int(fSlow12);
		float fSlow15 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow9));
		float fSlow16 = std::fabs(1.509f * fSlow1);
		float fSlow17 = fConst3 * fSlow16;
		float fSlow18 = 1.0737418e+09f * (fSlow17 - std::floor(fSlow17));
		float fSlow19 = std::floor(fSlow18);
		int iSlow20 = int(16777216.0f * (fSlow18 - fSlow19));
		int iSlow21 = int(fSlow19);
		float fSlow22 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow16));
		float fSlow23 = std::fabs(1.004f * fSlow1);
		float fSlow24 = fConst3 * fSlow23;
		float fSlow25 = 1.0737418e+09f * (fSlow24 - std::floor(fSlow24));
		float fSlow26 = std::floor(fSlow25);
		int iSlow27 = int(16777216.0f * (fSlow25 - fSlow26));
		int iSlow28 = int(fSlow26);
		float fSlow29 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow23));
		float fSlow30 = std::fabs(0.501f * fSlow1);
		float fSlow31 = fConst3 * fSlow30;
		float fSlow32 = 1.0737418e+09f * (fSlow31 - std::floor(fSlow31));
		float fSlow33 = std::floor(fSlow32);
		int iSlow34 = int(16777216.0f * (fSlow32 - fSlow33));
		int iSlow35 = int(fSlow33);
		float fSlow36 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow30));
		float fSlow37 = std::fabs(0.25f * fSlow1);
		float fSlow38 = fConst3 * fSlow37;
		float fSlow39 = 1.0737418e+09f * (fSlow38 - std::floor(fSlow38));
		float fSlow40 = std::floor(fSlow39);
		int iSlow41 = int(16777216.0f * (fSlow39 - fSlow40));
		int iSlow42 = int(fSlow40);
		float fSlow43 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow37));
		float fSlow44 = fConst3 * (fSlow37 + fSlow30 + fSlow23 + fSlow16 + fSlow9 + fSlow2);
		float fSlow45 = 4.656613e-10f * float(fHslider1);
		float fSlow46 = std::pow(2.0f, float(fHslider2) + -1.0f);
		float fSlow47 = float(fHslider3);
		int iSlow48 = std::fabs(fSlow47) < 1.1920929e-07f;
		float fSlow49 = ((iSlow48) ? 0.0f : std::exp(-(fConst3 / ((iSlow48) ? 1.0f : fSlow47))));
		float fSlow50 = float(fHslider4) / fSlow46;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec3[1]) ? 0.0f : fConst1);
			fRec3[0] = fTemp1 * (1.0f - fTemp2) + fRec3[1] * fTemp2;
			float fTemp3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (7e+03f * fRec3[0] + 8e+02f), 1.5676547f)));
			float fTemp4 = fTemp3 + 1.4142135f;
			int iTemp5 = iSlow6 + iRec5[1];
			int iTemp6 = iSlow7 + iRec4[1] + (iTemp5 >> 24);
			iRec4[0] = iTemp6 & 1073741823;
			iRec5[0] = iTemp5 & 16777215;
			int iRec6 = iTemp6;
			float fTemp7 = float(iRec6 & 1073741823);
			int iTemp8 = iSlow13 + iRec8[1];
			int iTemp9 = iSlow14 + iRec7[1] + (iTemp8 >> 24);
			iRec7[0] = iTemp9 & 1073741823;
			iRec8[0] = iTemp8 & 16777215;
			int iRec9 = iTemp9;
			float fTemp10 = float(iRec9 & 1073741823);
			int iTemp11 = iSlow20 + iRec11[1];
			int iTemp12 = iSlow21 + iRec10[1] + (iTemp11 >> 24);
			iRec10[0] = iTemp12 & 1073741823;
			iRec11[0] = iTemp11 & 16777215;
			int iRec12 = iTemp12;
			float fTemp13 = float(iRec12 & 1073741823);
			int iTemp14 = iSlow27 + iRec14[1];
			int iTemp15 = iSlow28 + iRec13[1] + (iTemp14 >> 24);
			iRec13[0] = iTemp15 & 1073741823;
			iRec14[0] = iTemp14 & 16777215;
			int iRec15 = iTemp15;
			float fTemp16 = float(iRec15 & 1073741823);
			int iTemp17 = iSlow34 + iRec17[1];
			int iTemp18 = iSlow35 + iRec16[1] + (iTemp17 >> 24);
			iRec16[0] = iTemp18 & 1073741823;
			iRec17[0] = iTemp17 & 16777215;
			int iRec18 = iTemp18;
			float fTemp19 = float(iRec18 & 1073741823);
			int iTemp20 = iSlow41 + iRec20[1];
			int iTemp21 = iSlow42 + iRec19[1] + (iTemp20 >> 24);
			iRec19[0] = iTemp21 & 1073741823;
			iRec20[0] = iTemp20 & 16777215;
			int iRec21 = iTemp21;
			float fTemp22 = float(iRec21 & 1073741823);
			iRec22[0] = 1103515245 * iRec22[1] + 12345;
			float fTemp23 = ((fTemp1 > fRec23[1]) ? 0.0f : fConst4);
			fRec23[0] = fTemp1 * (1.0f - fTemp23) + fRec23[1] * fTemp23;
			float fTemp24 = 0.22f * (fSlow45 * fRec23[0] * float(iRec22[0]) - (fSlow44 + 2.0f * (1.0f - (((iRec21 > 1073741823) ? fSlow43 * fTemp22 + 1.0f : 9.313226e-10f * fTemp22) + ((iRec18 > 1073741823) ? fSlow36 * fTemp19 + 1.0f : 9.313226e-10f * fTemp19)) + (1.0f - (((iRec15 > 1073741823) ? fSlow29 * fTemp16 + 1.0f : 9.313226e-10f * fTemp16) + ((iRec12 > 1073741823) ? fSlow22 * fTemp13 + 1.0f : 9.313226e-10f * fTemp13))) + (1.0f - (((iRec9 > 1073741823) ? fSlow15 * fTemp10 + 1.0f : 9.313226e-10f * fTemp10) + ((iRec6 > 1073741823) ? fSlow8 * fTemp7 + 1.0f : 9.313226e-10f * fTemp7))))));
			float fTemp25 = fTemp3 * (fTemp24 - (fTemp4 * fRec0[1] + fRec1[1])) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp3 * fTemp4 + 1.0f));
			fRec0[0] = fRec0[1] + 2.0f * fTemp25;
			float fTemp26 = fRec0[1] + fTemp25;
			float fTemp27 = fTemp3 * fTemp26;
			fRec1[0] = fRec1[1] + 2.0f * fTemp27;
			float fRec2 = fRec1[1] + fTemp27;
			float fTemp28 = ((fTemp1 > fRec24[1]) ? 0.0f : fSlow49);
			fRec24[0] = fTemp1 * (1.0f - fTemp28) + fRec24[1] * fTemp28;
			output0[i0] = FAUSTFLOAT(fSlow50 * fRec24[0] * std::floor(fSlow46 * fRec2 + 0.5f));
			fVec0[1] = fVec0[0];
			fRec3[1] = fRec3[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			iRec16[1] = iRec16[0];
			iRec17[1] = iRec17[0];
			iRec19[1] = iRec19[0];
			iRec20[1] = iRec20[0];
			iRec22[1] = iRec22[0];
			fRec23[1] = fRec23[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec24[1] = fRec24[0];
		}
	}
};
dsp* makeFhs_orchhit()    { return new Fhs_orchhit(); }

class Fls_additive : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	float fConst1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst2;
	int iRec2[2];
	int iRec3[2];
	FAUSTFLOAT fHslider4;
	int iRec4[2];
	int iRec5[2];
	int iRec6[2];
	int iRec7[2];
	int iRec8[2];
	int iRec9[2];
	int iRec10[2];
	int iRec11[2];
	int iRec12[2];
	int iRec13[2];
	int iRec14[2];
	int iRec15[2];
	int iRec16[2];
	int iRec17[2];
	int iRec18[2];
	int iRec19[2];
	int iRec20[2];
	int iRec21[2];
	int iRec22[2];
	int iRec23[2];
	int iRec24[2];
	int iRec25[2];
	int iRec26[2];
	int iRec27[2];
	int iRec28[2];
	int iRec29[2];
	int iRec30[2];
	int iRec31[2];
	int iRec32[2];
	int iRec33[2];
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
 public:
	Fls_additive() {}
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
		fConst1 = 0.2f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst2 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(0.02f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(1.1f);
		fHslider5 = FAUSTFLOAT(0.4f);
		fHslider6 = FAUSTFLOAT(0.8f);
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
			iRec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec3[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec4[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec5[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec6[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec7[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec8[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec9[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec10[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec11[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec12[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec13[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec14[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec15[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec16[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec17[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec18[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec19[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iRec20[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			iRec21[l23] = 0;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			iRec22[l24] = 0;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec23[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec24[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			iRec25[l27] = 0;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			iRec26[l28] = 0;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			iRec27[l29] = 0;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			iRec28[l30] = 0;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			iRec29[l31] = 0;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			iRec30[l32] = 0;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			iRec31[l33] = 0;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			iRec32[l34] = 0;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			iRec33[l35] = 0;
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
	virtual Fls_additive* clone() {
		return new Fls_additive();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Stretch", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.85f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.00035f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->addHorizontalSlider("Slope", &fHslider4, FAUSTFLOAT(1.1f), FAUSTFLOAT(0.2f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0028f));
		ui_interface->declare(&fHslider5, "3", "");
		ui_interface->addHorizontalSlider("Comb", &fHslider5, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.02f), FAUSTFLOAT(0.001f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.002999f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.02f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00498f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider6, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow3 = float(fSlow0 > 0.0f);
		float fSlow4 = std::max<float>(1.0f, fConst0 * float(fHslider1));
		float fSlow5 = 1.0f / fSlow4;
		float fSlow6 = float(fHslider2);
		float fSlow7 = float(fHslider3);
		float fSlow8 = fConst2 * fSlow7 * std::pow(15.0f, fSlow6);
		float fSlow9 = 1.0737418e+09f * (fSlow8 - std::rint(fSlow8));
		float fSlow10 = std::floor(fSlow9);
		int iSlow11 = int(16777216.0f * (fSlow9 - fSlow10));
		int iSlow12 = int(fSlow10);
		float fSlow13 = float(fHslider4);
		float fSlow14 = std::pow(15.0f, -fSlow13) * float((15.0f * fSlow7) < 1.8e+04f);
		float fSlow15 = fConst2 * fSlow7 * std::pow(13.0f, fSlow6);
		float fSlow16 = 1.0737418e+09f * (fSlow15 - std::rint(fSlow15));
		float fSlow17 = std::floor(fSlow16);
		int iSlow18 = int(16777216.0f * (fSlow16 - fSlow17));
		int iSlow19 = int(fSlow17);
		float fSlow20 = std::pow(13.0f, -fSlow13) * float((13.0f * fSlow7) < 1.8e+04f);
		float fSlow21 = fConst2 * fSlow7 * std::pow(11.0f, fSlow6);
		float fSlow22 = 1.0737418e+09f * (fSlow21 - std::rint(fSlow21));
		float fSlow23 = std::floor(fSlow22);
		int iSlow24 = int(16777216.0f * (fSlow22 - fSlow23));
		int iSlow25 = int(fSlow23);
		float fSlow26 = std::pow(11.0f, -fSlow13) * float((11.0f * fSlow7) < 1.8e+04f);
		float fSlow27 = fConst2 * fSlow7 * std::pow(9.0f, fSlow6);
		float fSlow28 = 1.0737418e+09f * (fSlow27 - std::rint(fSlow27));
		float fSlow29 = std::floor(fSlow28);
		int iSlow30 = int(16777216.0f * (fSlow28 - fSlow29));
		int iSlow31 = int(fSlow29);
		float fSlow32 = std::pow(9.0f, -fSlow13) * float((9.0f * fSlow7) < 1.8e+04f);
		float fSlow33 = fConst2 * fSlow7 * std::pow(7.0f, fSlow6);
		float fSlow34 = 1.0737418e+09f * (fSlow33 - std::rint(fSlow33));
		float fSlow35 = std::floor(fSlow34);
		int iSlow36 = int(16777216.0f * (fSlow34 - fSlow35));
		int iSlow37 = int(fSlow35);
		float fSlow38 = std::pow(7.0f, -fSlow13) * float((7.0f * fSlow7) < 1.8e+04f);
		float fSlow39 = fConst2 * fSlow7 * std::pow(5.0f, fSlow6);
		float fSlow40 = 1.0737418e+09f * (fSlow39 - std::rint(fSlow39));
		float fSlow41 = std::floor(fSlow40);
		int iSlow42 = int(16777216.0f * (fSlow40 - fSlow41));
		int iSlow43 = int(fSlow41);
		float fSlow44 = std::pow(5.0f, -fSlow13) * float((5.0f * fSlow7) < 1.8e+04f);
		float fSlow45 = fConst2 * fSlow7 * std::pow(3.0f, fSlow6);
		float fSlow46 = 1.0737418e+09f * (fSlow45 - std::rint(fSlow45));
		float fSlow47 = std::floor(fSlow46);
		int iSlow48 = int(16777216.0f * (fSlow46 - fSlow47));
		int iSlow49 = int(fSlow47);
		float fSlow50 = std::pow(3.0f, -fSlow13) * float((3.0f * fSlow7) < 1.8e+04f);
		float fSlow51 = fConst2 * fSlow7 * std::pow(1.0f, fSlow6);
		float fSlow52 = 1.0737418e+09f * (fSlow51 - std::rint(fSlow51));
		float fSlow53 = std::floor(fSlow52);
		int iSlow54 = int(16777216.0f * (fSlow52 - fSlow53));
		int iSlow55 = int(fSlow53);
		float fSlow56 = std::pow(1.0f, -fSlow13) * float(fSlow7 < 1.8e+04f);
		float fSlow57 = fConst2 * fSlow7 * std::pow(16.0f, fSlow6);
		float fSlow58 = 1.0737418e+09f * (fSlow57 - std::rint(fSlow57));
		float fSlow59 = std::floor(fSlow58);
		int iSlow60 = int(16777216.0f * (fSlow58 - fSlow59));
		int iSlow61 = int(fSlow59);
		float fSlow62 = std::pow(16.0f, -fSlow13) * float((16.0f * fSlow7) < 1.8e+04f);
		float fSlow63 = fConst2 * fSlow7 * std::pow(14.0f, fSlow6);
		float fSlow64 = 1.0737418e+09f * (fSlow63 - std::rint(fSlow63));
		float fSlow65 = std::floor(fSlow64);
		int iSlow66 = int(16777216.0f * (fSlow64 - fSlow65));
		int iSlow67 = int(fSlow65);
		float fSlow68 = std::pow(14.0f, -fSlow13) * float((14.0f * fSlow7) < 1.8e+04f);
		float fSlow69 = fConst2 * fSlow7 * std::pow(12.0f, fSlow6);
		float fSlow70 = 1.0737418e+09f * (fSlow69 - std::rint(fSlow69));
		float fSlow71 = std::floor(fSlow70);
		int iSlow72 = int(16777216.0f * (fSlow70 - fSlow71));
		int iSlow73 = int(fSlow71);
		float fSlow74 = std::pow(12.0f, -fSlow13) * float((12.0f * fSlow7) < 1.8e+04f);
		float fSlow75 = fConst2 * fSlow7 * std::pow(1e+01f, fSlow6);
		float fSlow76 = 1.0737418e+09f * (fSlow75 - std::rint(fSlow75));
		float fSlow77 = std::floor(fSlow76);
		int iSlow78 = int(16777216.0f * (fSlow76 - fSlow77));
		int iSlow79 = int(fSlow77);
		float fSlow80 = std::pow(1e+01f, -fSlow13) * float((1e+01f * fSlow7) < 1.8e+04f);
		float fSlow81 = fConst2 * fSlow7 * std::pow(8.0f, fSlow6);
		float fSlow82 = 1.0737418e+09f * (fSlow81 - std::rint(fSlow81));
		float fSlow83 = std::floor(fSlow82);
		int iSlow84 = int(16777216.0f * (fSlow82 - fSlow83));
		int iSlow85 = int(fSlow83);
		float fSlow86 = std::pow(8.0f, -fSlow13) * float((8.0f * fSlow7) < 1.8e+04f);
		float fSlow87 = fConst2 * fSlow7 * std::pow(6.0f, fSlow6);
		float fSlow88 = 1.0737418e+09f * (fSlow87 - std::rint(fSlow87));
		float fSlow89 = std::floor(fSlow88);
		int iSlow90 = int(16777216.0f * (fSlow88 - fSlow89));
		int iSlow91 = int(fSlow89);
		float fSlow92 = std::pow(6.0f, -fSlow13) * float((6.0f * fSlow7) < 1.8e+04f);
		float fSlow93 = fConst2 * fSlow7 * std::pow(4.0f, fSlow6);
		float fSlow94 = 1.0737418e+09f * (fSlow93 - std::rint(fSlow93));
		float fSlow95 = std::floor(fSlow94);
		int iSlow96 = int(16777216.0f * (fSlow94 - fSlow95));
		int iSlow97 = int(fSlow95);
		float fSlow98 = std::pow(4.0f, -fSlow13) * float((4.0f * fSlow7) < 1.8e+04f);
		float fSlow99 = fConst2 * fSlow7 * std::pow(2.0f, fSlow6);
		float fSlow100 = 1.0737418e+09f * (fSlow99 - std::rint(fSlow99));
		float fSlow101 = std::floor(fSlow100);
		int iSlow102 = int(16777216.0f * (fSlow100 - fSlow101));
		int iSlow103 = int(fSlow101);
		float fSlow104 = std::pow(2.0f, -fSlow13) * float((2.0f * fSlow7) < 1.8e+04f);
		float fSlow105 = 1.0f - float(fHslider5);
		float fSlow106 = 0.45f * float(fHslider6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow11 + iRec3[1];
			iRec2[0] = ((iTemp0) ? 0 : (iSlow12 + iRec2[1] + (iTemp1 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec2[0] >> 6);
			int iTemp3 = iSlow18 + iRec5[1];
			iRec4[0] = ((iTemp0) ? 0 : (iSlow19 + iRec4[1] + (iTemp3 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp0) ? 0 : iTemp3 & 16777215);
			float fTemp4 = 5.9604645e-08f * float(iRec4[0] >> 6);
			int iTemp5 = iSlow24 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow25 + iRec6[1] + (iTemp5 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp5 & 16777215);
			float fTemp6 = 5.9604645e-08f * float(iRec6[0] >> 6);
			int iTemp7 = iSlow30 + iRec9[1];
			iRec8[0] = ((iTemp0) ? 0 : (iSlow31 + iRec8[1] + (iTemp7 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp0) ? 0 : iTemp7 & 16777215);
			float fTemp8 = 5.9604645e-08f * float(iRec8[0] >> 6);
			int iTemp9 = iSlow36 + iRec11[1];
			iRec10[0] = ((iTemp0) ? 0 : (iSlow37 + iRec10[1] + (iTemp9 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp0) ? 0 : iTemp9 & 16777215);
			float fTemp10 = 5.9604645e-08f * float(iRec10[0] >> 6);
			int iTemp11 = iSlow42 + iRec13[1];
			iRec12[0] = ((iTemp0) ? 0 : (iSlow43 + iRec12[1] + (iTemp11 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp0) ? 0 : iTemp11 & 16777215);
			float fTemp12 = 5.9604645e-08f * float(iRec12[0] >> 6);
			int iTemp13 = iSlow48 + iRec15[1];
			iRec14[0] = ((iTemp0) ? 0 : (iSlow49 + iRec14[1] + (iTemp13 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp0) ? 0 : iTemp13 & 16777215);
			float fTemp14 = 5.9604645e-08f * float(iRec14[0] >> 6);
			int iTemp15 = iSlow54 + iRec17[1];
			iRec16[0] = ((iTemp0) ? 0 : (iSlow55 + iRec16[1] + (iTemp15 >> 24)) & 1073741823);
			iRec17[0] = ((iTemp0) ? 0 : iTemp15 & 16777215);
			float fTemp16 = 5.9604645e-08f * float(iRec16[0] >> 6);
			int iTemp17 = iSlow60 + iRec19[1];
			iRec18[0] = ((iTemp0) ? 0 : (iSlow61 + iRec18[1] + (iTemp17 >> 24)) & 1073741823);
			iRec19[0] = ((iTemp0) ? 0 : iTemp17 & 16777215);
			float fTemp18 = 5.9604645e-08f * float(iRec18[0] >> 6);
			int iTemp19 = iSlow66 + iRec21[1];
			iRec20[0] = ((iTemp0) ? 0 : (iSlow67 + iRec20[1] + (iTemp19 >> 24)) & 1073741823);
			iRec21[0] = ((iTemp0) ? 0 : iTemp19 & 16777215);
			float fTemp20 = 5.9604645e-08f * float(iRec20[0] >> 6);
			int iTemp21 = iSlow72 + iRec23[1];
			iRec22[0] = ((iTemp0) ? 0 : (iSlow73 + iRec22[1] + (iTemp21 >> 24)) & 1073741823);
			iRec23[0] = ((iTemp0) ? 0 : iTemp21 & 16777215);
			float fTemp22 = 5.9604645e-08f * float(iRec22[0] >> 6);
			int iTemp23 = iSlow78 + iRec25[1];
			iRec24[0] = ((iTemp0) ? 0 : (iSlow79 + iRec24[1] + (iTemp23 >> 24)) & 1073741823);
			iRec25[0] = ((iTemp0) ? 0 : iTemp23 & 16777215);
			float fTemp24 = 5.9604645e-08f * float(iRec24[0] >> 6);
			int iTemp25 = iSlow84 + iRec27[1];
			iRec26[0] = ((iTemp0) ? 0 : (iSlow85 + iRec26[1] + (iTemp25 >> 24)) & 1073741823);
			iRec27[0] = ((iTemp0) ? 0 : iTemp25 & 16777215);
			float fTemp26 = 5.9604645e-08f * float(iRec26[0] >> 6);
			int iTemp27 = iSlow90 + iRec29[1];
			iRec28[0] = ((iTemp0) ? 0 : (iSlow91 + iRec28[1] + (iTemp27 >> 24)) & 1073741823);
			iRec29[0] = ((iTemp0) ? 0 : iTemp27 & 16777215);
			float fTemp28 = 5.9604645e-08f * float(iRec28[0] >> 6);
			int iTemp29 = iSlow96 + iRec31[1];
			iRec30[0] = ((iTemp0) ? 0 : (iSlow97 + iRec30[1] + (iTemp29 >> 24)) & 1073741823);
			iRec31[0] = ((iTemp0) ? 0 : iTemp29 & 16777215);
			float fTemp30 = 5.9604645e-08f * float(iRec30[0] >> 6);
			int iTemp31 = iSlow102 + iRec33[1];
			iRec32[0] = ((iTemp0) ? 0 : (iSlow103 + iRec32[1] + (iTemp31 >> 24)) & 1073741823);
			iRec33[0] = ((iTemp0) ? 0 : iTemp31 & 16777215);
			float fTemp32 = 5.9604645e-08f * float(iRec32[0] >> 6);
			output0[i0] = FAUSTFLOAT(fSlow106 * (fSlow105 * (fSlow104 * std::sin(6.2831855f * (fTemp32 - std::floor(fTemp32))) + fSlow98 * std::sin(6.2831855f * (fTemp30 - std::floor(fTemp30))) + fSlow92 * std::sin(6.2831855f * (fTemp28 - std::floor(fTemp28))) + fSlow86 * std::sin(6.2831855f * (fTemp26 - std::floor(fTemp26))) + fSlow80 * std::sin(6.2831855f * (fTemp24 - std::floor(fTemp24))) + fSlow74 * std::sin(6.2831855f * (fTemp22 - std::floor(fTemp22))) + fSlow68 * std::sin(6.2831855f * (fTemp20 - std::floor(fTemp20))) + fSlow62 * std::sin(6.2831855f * (fTemp18 - std::floor(fTemp18)))) + fSlow56 * std::sin(6.2831855f * (fTemp16 - std::floor(fTemp16))) + fSlow50 * std::sin(6.2831855f * (fTemp14 - std::floor(fTemp14))) + fSlow44 * std::sin(6.2831855f * (fTemp12 - std::floor(fTemp12))) + fSlow38 * std::sin(6.2831855f * (fTemp10 - std::floor(fTemp10))) + fSlow32 * std::sin(6.2831855f * (fTemp8 - std::floor(fTemp8))) + fSlow26 * std::sin(6.2831855f * (fTemp6 - std::floor(fTemp6))) + fSlow20 * std::sin(6.2831855f * (fTemp4 - std::floor(fTemp4))) + fSlow14 * std::sin(6.2831855f * (fTemp2 - std::floor(fTemp2)))) * std::max<float>(0.0f, std::min<float>(fSlow5 * fRec1[0], std::max<float>(fConst1 * (fSlow4 - fRec1[0]) + 1.0f, 0.8f)) * (1.0f - fSlow2 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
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
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			iRec16[1] = iRec16[0];
			iRec17[1] = iRec17[0];
			iRec18[1] = iRec18[0];
			iRec19[1] = iRec19[0];
			iRec20[1] = iRec20[0];
			iRec21[1] = iRec21[0];
			iRec22[1] = iRec22[0];
			iRec23[1] = iRec23[0];
			iRec24[1] = iRec24[0];
			iRec25[1] = iRec25[0];
			iRec26[1] = iRec26[0];
			iRec27[1] = iRec27[0];
			iRec28[1] = iRec28[0];
			iRec29[1] = iRec29[0];
			iRec30[1] = iRec30[0];
			iRec31[1] = iRec31[0];
			iRec32[1] = iRec32[0];
			iRec33[1] = iRec33[0];
		}
	}
};
dsp* makeFls_additive()    { return new Fls_additive(); }

class Fls_scannedSIG0 {
  private:
	int iVec2[2];
	int iRec2[2];
  public:
	int getNumInputsFls_scannedSIG0() {
		return 0;
	}
	int getNumOutputsFls_scannedSIG0() {
		return 1;
	}
	void instanceInitFls_scannedSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
		}
	}
	void fillFls_scannedSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec2[0] = (iVec2[1] + iRec2[1]) % 65536;
			table[i1] = std::cos(9.58738e-05f * float(iRec2[0]));
			iVec2[1] = iVec2[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fls_scannedSIG0* newFls_scannedSIG0() { return (Fls_scannedSIG0*)new Fls_scannedSIG0(); }
static void deleteFls_scannedSIG0(Fls_scannedSIG0* dsp) { delete dsp; }
class Fls_scannedSIG1 {
  private:
	int iVec3[2];
	int iRec5[2];
  public:
	int getNumInputsFls_scannedSIG1() {
		return 0;
	}
	int getNumOutputsFls_scannedSIG1() {
		return 1;
	}
	void instanceInitFls_scannedSIG1(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec3[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec5[l9] = 0;
		}
	}
	void fillFls_scannedSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec3[0] = 1;
			iRec5[0] = (iVec3[1] + iRec5[1]) % 65536;
			table[i2] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec3[1] = iVec3[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fls_scannedSIG1* newFls_scannedSIG1() { return (Fls_scannedSIG1*)new Fls_scannedSIG1(); }
static void deleteFls_scannedSIG1(Fls_scannedSIG1* dsp) { delete dsp; }
static float ftbl0Fls_scannedSIG0[65536];
static float ftbl1Fls_scannedSIG1[65536];
class Fls_scanned : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst1;
	int iRec3[2];
	int iRec4[2];
	float fVec4[2];
	int iRec6[2];
	float fConst2;
	float fConst3;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fConst4;
	int iRec7[2];
	int iRec8[2];
	float fConst5;
	int iRec9[2];
	int iRec10[2];
	float fConst6;
	int iRec11[2];
	int iRec12[2];
	float fConst7;
	int iRec13[2];
	int iRec14[2];
	float fConst8;
	int iRec15[2];
	int iRec16[2];
	float fConst9;
	int iRec17[2];
	int iRec18[2];
	int iRec19[2];
	int iRec20[2];
	float fConst10;
	int iRec21[2];
	int iRec22[2];
	int iRec23[2];
	int iRec24[2];
	FAUSTFLOAT fHslider5;
 public:
	Fls_scanned() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fls_scannedSIG0* sig0 = newFls_scannedSIG0();
		sig0->instanceInitFls_scannedSIG0(sample_rate);
		sig0->fillFls_scannedSIG0(65536, ftbl0Fls_scannedSIG0);
		Fls_scannedSIG1* sig1 = newFls_scannedSIG1();
		sig1->instanceInitFls_scannedSIG1(sample_rate);
		sig1->fillFls_scannedSIG1(65536, ftbl1Fls_scannedSIG1);
		deleteFls_scannedSIG0(sig0);
		deleteFls_scannedSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 2.236068f / fConst0;
		fConst2 = std::max<float>(1.0f, 0.001f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 5.0f / fConst0;
		fConst5 = 2.0f / fConst0;
		fConst6 = 4.0f / fConst0;
		fConst7 = 1.7320508f / fConst0;
		fConst8 = 3.0f / fConst0;
		fConst9 = 1.4142135f / fConst0;
		fConst10 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.01f);
		fHslider2 = FAUSTFLOAT(1.6f);
		fHslider3 = FAUSTFLOAT(2.0f);
		fHslider4 = FAUSTFLOAT(2.2e+02f);
		fHslider5 = FAUSTFLOAT(0.8f);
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
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec4[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec6[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec7[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec8[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec9[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec10[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec11[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec12[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec13[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec14[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec15[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec16[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iRec17[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			iRec18[l23] = 0;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			iRec19[l24] = 0;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec20[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec21[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			iRec22[l27] = 0;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			iRec23[l28] = 0;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			iRec24[l29] = 0;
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
	virtual Fls_scanned* clone() {
		return new Fls_scanned();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Wobble", &fHslider2, FAUSTFLOAT(1.6f), FAUSTFLOAT(0.05f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.01195f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Settle", &fHslider3, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.1f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0089f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.01f), FAUSTFLOAT(0.001f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.001999f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.02f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00498f));
		ui_interface->addHorizontalSlider("freq", &fHslider4, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow3 = float(fSlow0 > 0.0f);
		float fSlow4 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider1));
		float fSlow5 = float(fHslider2);
		float fSlow6 = fConst1 * fSlow5;
		float fSlow7 = 1.0737418e+09f * (fSlow6 - std::rint(fSlow6));
		float fSlow8 = std::floor(fSlow7);
		int iSlow9 = int(16777216.0f * (fSlow7 - fSlow8));
		int iSlow10 = int(fSlow8);
		float fSlow11 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider3));
		float fSlow12 = float(fHslider4);
		float fSlow13 = fConst4 * fSlow12;
		float fSlow14 = 1.0737418e+09f * (fSlow13 - std::rint(fSlow13));
		float fSlow15 = std::floor(fSlow14);
		int iSlow16 = int(16777216.0f * (fSlow14 - fSlow15));
		int iSlow17 = int(fSlow15);
		float fSlow18 = fConst5 * fSlow5;
		float fSlow19 = 1.0737418e+09f * (fSlow18 - std::rint(fSlow18));
		float fSlow20 = std::floor(fSlow19);
		int iSlow21 = int(16777216.0f * (fSlow19 - fSlow20));
		int iSlow22 = int(fSlow20);
		float fSlow23 = fConst6 * fSlow12;
		float fSlow24 = 1.0737418e+09f * (fSlow23 - std::rint(fSlow23));
		float fSlow25 = std::floor(fSlow24);
		int iSlow26 = int(16777216.0f * (fSlow24 - fSlow25));
		int iSlow27 = int(fSlow25);
		float fSlow28 = fConst7 * fSlow5;
		float fSlow29 = 1.0737418e+09f * (fSlow28 - std::rint(fSlow28));
		float fSlow30 = std::floor(fSlow29);
		int iSlow31 = int(16777216.0f * (fSlow29 - fSlow30));
		int iSlow32 = int(fSlow30);
		float fSlow33 = fConst8 * fSlow12;
		float fSlow34 = 1.0737418e+09f * (fSlow33 - std::rint(fSlow33));
		float fSlow35 = std::floor(fSlow34);
		int iSlow36 = int(16777216.0f * (fSlow34 - fSlow35));
		int iSlow37 = int(fSlow35);
		float fSlow38 = fConst9 * fSlow5;
		float fSlow39 = 1.0737418e+09f * (fSlow38 - std::rint(fSlow38));
		float fSlow40 = std::floor(fSlow39);
		int iSlow41 = int(16777216.0f * (fSlow39 - fSlow40));
		int iSlow42 = int(fSlow40);
		float fSlow43 = fConst5 * fSlow12;
		float fSlow44 = 1.0737418e+09f * (fSlow43 - std::rint(fSlow43));
		float fSlow45 = std::floor(fSlow44);
		int iSlow46 = int(16777216.0f * (fSlow44 - fSlow45));
		int iSlow47 = int(fSlow45);
		float fSlow48 = fConst10 * fSlow5;
		float fSlow49 = 1.0737418e+09f * (fSlow48 - std::rint(fSlow48));
		float fSlow50 = std::floor(fSlow49);
		int iSlow51 = int(16777216.0f * (fSlow49 - fSlow50));
		int iSlow52 = int(fSlow50);
		float fSlow53 = fConst10 * fSlow12;
		float fSlow54 = 1.0737418e+09f * (fSlow53 - std::rint(fSlow53));
		float fSlow55 = std::floor(fSlow54);
		int iSlow56 = int(16777216.0f * (fSlow54 - fSlow55));
		int iSlow57 = int(fSlow55);
		float fSlow58 = 2.0f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow9 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow10 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535));
			float fTemp3 = fSlow0 - fVec1[1];
			float fTemp4 = fTemp3 * float(fTemp3 > 0.0f);
			fVec4[0] = fTemp4;
			iRec6[0] = (iRec6[1] + (iRec6[1] > 0)) * (fTemp4 <= fVec4[1]) + (fTemp4 > fVec4[1]);
			float fTemp5 = float(iRec6[0]);
			float fTemp6 = std::max<float>(0.0f, std::min<float>(fConst3 * fTemp5, fSlow11 * (fConst2 - fTemp5) + 1.0f));
			int iTemp7 = iSlow16 + iRec8[1];
			iRec7[0] = ((iTemp0) ? 0 : (iSlow17 + iRec7[1] + (iTemp7 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp0) ? 0 : iTemp7 & 16777215);
			float fTemp8 = 5.9604645e-08f * float(iRec7[0] >> 6);
			int iTemp9 = iSlow21 + iRec10[1];
			iRec9[0] = ((iTemp0) ? 0 : (iSlow22 + iRec9[1] + (iTemp9 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp0) ? 0 : iTemp9 & 16777215);
			int iTemp10 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec9[0] >> 6)), 65535));
			int iTemp11 = iSlow26 + iRec12[1];
			iRec11[0] = ((iTemp0) ? 0 : (iSlow27 + iRec11[1] + (iTemp11 >> 24)) & 1073741823);
			iRec12[0] = ((iTemp0) ? 0 : iTemp11 & 16777215);
			float fTemp12 = 5.9604645e-08f * float(iRec11[0] >> 6);
			int iTemp13 = iSlow31 + iRec14[1];
			iRec13[0] = ((iTemp0) ? 0 : (iSlow32 + iRec13[1] + (iTemp13 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp0) ? 0 : iTemp13 & 16777215);
			int iTemp14 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec13[0] >> 6)), 65535));
			int iTemp15 = iSlow36 + iRec16[1];
			iRec15[0] = ((iTemp0) ? 0 : (iSlow37 + iRec15[1] + (iTemp15 >> 24)) & 1073741823);
			iRec16[0] = ((iTemp0) ? 0 : iTemp15 & 16777215);
			float fTemp16 = 5.9604645e-08f * float(iRec15[0] >> 6);
			int iTemp17 = iSlow41 + iRec18[1];
			iRec17[0] = ((iTemp0) ? 0 : (iSlow42 + iRec17[1] + (iTemp17 >> 24)) & 1073741823);
			iRec18[0] = ((iTemp0) ? 0 : iTemp17 & 16777215);
			int iTemp18 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec17[0] >> 6)), 65535));
			int iTemp19 = iSlow46 + iRec20[1];
			iRec19[0] = ((iTemp0) ? 0 : (iSlow47 + iRec19[1] + (iTemp19 >> 24)) & 1073741823);
			iRec20[0] = ((iTemp0) ? 0 : iTemp19 & 16777215);
			float fTemp20 = 5.9604645e-08f * float(iRec19[0] >> 6);
			int iTemp21 = iSlow51 + iRec22[1];
			iRec21[0] = ((iTemp0) ? 0 : (iSlow52 + iRec21[1] + (iTemp21 >> 24)) & 1073741823);
			iRec22[0] = ((iTemp0) ? 0 : iTemp21 & 16777215);
			int iTemp22 = iSlow56 + iRec24[1];
			iRec23[0] = ((iTemp0) ? 0 : (iSlow57 + iRec23[1] + (iTemp22 >> 24)) & 1073741823);
			iRec24[0] = ((iTemp0) ? 0 : iTemp22 & 16777215);
			float fTemp23 = 5.9604645e-08f * float(iRec23[0] >> 6);
			float fTemp24 = 0.5f * std::sin(6.2831855f * (fTemp23 - std::floor(fTemp23))) * (ftbl1Fls_scannedSIG1[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec21[0] >> 6)), 65535))] * fTemp6 + 1.0f) + 0.33333334f * std::sin(6.2831855f * (fTemp20 - std::floor(fTemp20))) * (fTemp6 * (0.9916648f * ftbl0Fls_scannedSIG0[iTemp18] - 0.1288445f * ftbl1Fls_scannedSIG1[iTemp18]) + 1.0f) + 0.25f * std::sin(6.2831855f * (fTemp16 - std::floor(fTemp16))) * (1.0f - fTemp6 * (0.9667982f * ftbl1Fls_scannedSIG1[iTemp14] + 0.25554112f * ftbl0Fls_scannedSIG0[iTemp14])) + 0.2f * std::sin(6.2831855f * (fTemp12 - std::floor(fTemp12))) * (fTemp6 * (0.37797773f * ftbl1Fls_scannedSIG1[iTemp10] - 0.9258147f * ftbl0Fls_scannedSIG0[iTemp10]) + 1.0f) + 0.16666667f * std::sin(6.2831855f * (fTemp8 - std::floor(fTemp8))) * (fTemp6 * (0.86939746f * ftbl1Fls_scannedSIG1[iTemp2] + 0.49411336f * ftbl0Fls_scannedSIG0[iTemp2]) + 1.0f);
			output0[i0] = FAUSTFLOAT(fSlow58 * (std::fabs(0.25f * (fTemp24 + 1.0f) - std::floor(0.25f * fTemp24 + 0.75f)) + -0.25f) * std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec4[1] = fVec4[0];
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
			iRec18[1] = iRec18[0];
			iRec19[1] = iRec19[0];
			iRec20[1] = iRec20[0];
			iRec21[1] = iRec21[0];
			iRec22[1] = iRec22[0];
			iRec23[1] = iRec23[0];
			iRec24[1] = iRec24[0];
		}
	}
};
dsp* makeFls_scanned()    { return new Fls_scanned(); }

class Fls_phasedist : public dsp {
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
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst4;
	int iRec2[2];
	int iRec3[2];
	FAUSTFLOAT fHslider4;
 public:
	Fls_phasedist() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.15f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.002f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.9f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(0.9f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(0.8f);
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
			iRec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec3[l5] = 0;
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
	virtual Fls_phasedist* clone() {
		return new Fls_phasedist();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider0, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.05f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00495f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Sustain", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Bend", &fHslider2, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = float(fHslider1);
		float fSlow4 = (1.0f - fSlow3) / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow5 = 0.47f * float(fHslider2);
		float fSlow6 = fConst4 * float(fHslider3);
		float fSlow7 = 1.0737418e+09f * (fSlow6 - std::rint(fSlow6));
		float fSlow8 = std::floor(fSlow7);
		int iSlow9 = int(16777216.0f * (fSlow7 - fSlow8));
		int iSlow10 = int(fSlow8);
		float fSlow11 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fSlow4 * (fConst2 - fRec1[0]) + 1.0f, fSlow3)) * (1.0f - fConst1 * float(iRec0[0])));
			float fTemp1 = fSlow5 * fTemp0;
			float fTemp2 = 0.5f - fTemp1;
			int iTemp3 = 1 - iVec0[1];
			int iTemp4 = iSlow9 + iRec3[1];
			iRec2[0] = ((iTemp3) ? 0 : (iSlow10 + iRec2[1] + (iTemp4 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp3) ? 0 : iTemp4 & 16777215);
			float fTemp5 = float(iRec2[0] >> 6);
			float fTemp6 = 5.9604645e-08f * fTemp5;
			output0[i0] = FAUSTFLOAT(fSlow11 * fTemp0 * std::sin(6.2831855f * ((fTemp6 < fTemp2) ? 2.9802322e-08f * (fTemp5 / fTemp2) : 0.5f * ((fTemp6 + fTemp1 + -0.5f) / (fTemp1 + 0.5f) + 1.0f))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
		}
	}
};
dsp* makeFls_phasedist()    { return new Fls_phasedist(); }

static float Fls_vosim_faustpower2_f(float value) {
	return value * value;
}
class Fls_vosim : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	float fConst2;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst3;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fVec2[2];
	float fConst4;
	float fRec2[2];
	FAUSTFLOAT fHslider4;
 public:
	Fls_vosim() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.01f * fConst0);
		fConst3 = 1.0f / fConst0;
		fConst4 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.75f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(6.0f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(0.8f);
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
			iRec3[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec4[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec2[l7] = 0.0f;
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
	virtual Fls_vosim* clone() {
		return new Fls_vosim();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Humps", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Fade", &fHslider0, FAUSTFLOAT(0.75f), FAUSTFLOAT(0.3f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0007f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Formant", &fHslider2, FAUSTFLOAT(6.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.022f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = float(fHslider0);
		float fSlow4 = fConst3 * float(fHslider1);
		float fSlow5 = 1.0737418e+09f * (fSlow4 - std::rint(fSlow4));
		float fSlow6 = std::floor(fSlow5);
		int iSlow7 = int(16777216.0f * (fSlow5 - fSlow6));
		int iSlow8 = int(fSlow6);
		float fSlow9 = 5.9604645e-08f * float(fHslider2);
		float fSlow10 = float(fHslider3);
		float fSlow11 = 1.4f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow7 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow8 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = fSlow9 * float(iRec3[0] >> 6);
			float fTemp3 = std::floor(fTemp2);
			float fTemp4 = Fls_vosim_faustpower2_f(std::sin(3.1415927f * (fTemp2 - fTemp3))) * float(fTemp2 < fSlow10) * std::pow(fSlow3, fTemp3);
			fVec2[0] = fTemp4;
			fRec2[0] = fConst4 * fRec2[1] + fTemp4 - fVec2[1];
			output0[i0] = FAUSTFLOAT(fSlow11 * fRec2[0] * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec2[1] = fVec2[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFls_vosim()    { return new Fls_vosim(); }

/* link with : "" */
class Fls_stoch : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec1[2];
	float fConst1;
	float fConst2;
	float fConst3;
	int iRec6[2];
	FAUSTFLOAT fHslider1;
	int IOTA0;
	FAUSTFLOAT fHslider2;
	float fRec5[16384];
	float fConst4;
	float fRec4[2];
	FAUSTFLOAT fHslider3;
	float fConst5;
	float fRec2[2];
	FAUSTFLOAT fHslider4;
 public:
	Fls_stoch() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.03f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst3 = 1.0f / std::max<float>(1.0f, 0.05f * fConst0);
		fConst4 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst5 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(0.05f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(5e+03f);
		fHslider4 = FAUSTFLOAT(0.8f);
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
			iRec6[l3] = 0;
		}
		IOTA0 = 0;
		for (int l4 = 0; l4 < 16384; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec2[l6] = 0.0f;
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
	virtual Fls_stoch* clone() {
		return new Fls_stoch();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Restless", &fHslider1, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0004f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider3, FAUSTFLOAT(5e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(13.5f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.02f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00398f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow3 = float(fSlow0 > 0.0f);
		float fSlow4 = 4.656613e-10f * float(fHslider1);
		float fSlow5 = float(fHslider2);
		float fSlow6 = std::max<float>(3.0f, fConst0 / fSlow5 + -2.5f);
		float fSlow7 = fSlow6 + -1.499995f;
		int iSlow8 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow7)));
		int iSlow9 = std::min<int>(8196, std::max<int>(0, iSlow8 + 4)) + 1;
		float fSlow10 = std::floor(fSlow7);
		float fSlow11 = fSlow6 + (-3.0f - fSlow10);
		float fSlow12 = fSlow6 + (-2.0f - fSlow10);
		float fSlow13 = fSlow6 + (-1.0f - fSlow10);
		float fSlow14 = fSlow6 - fSlow10;
		float fSlow15 = fSlow14 * fSlow13;
		float fSlow16 = fSlow15 * fSlow12;
		float fSlow17 = 0.041666668f * fSlow16 * fSlow11;
		int iSlow18 = std::min<int>(8196, std::max<int>(0, iSlow8 + 3)) + 1;
		float fSlow19 = 0.16666667f * fSlow16;
		int iSlow20 = std::min<int>(8196, std::max<int>(0, iSlow8 + 2)) + 1;
		float fSlow21 = 0.25f * fSlow15;
		int iSlow22 = std::min<int>(8196, std::max<int>(0, iSlow8 + 1)) + 1;
		float fSlow23 = 0.16666667f * fSlow14;
		int iSlow24 = std::min<int>(8196, std::max<int>(0, iSlow8)) + 1;
		float fSlow25 = 0.041666668f * fSlow13;
		float fSlow26 = fSlow6 + (-4.0f - fSlow10);
		float fSlow27 = std::pow(0.001f, 0.033333335f / fSlow5);
		float fSlow28 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider3), 1.5676547f)));
		float fSlow29 = fSlow28 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow28 + 1.0f));
		float fSlow30 = 2.0f * fSlow29;
		float fSlow31 = 1.1f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = float(iRec0[0]);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec6[0] = 1103515245 * iRec6[1] + 12345;
			fRec5[IOTA0 & 16383] = fSlow27 * (fSlow26 * (fSlow11 * (fSlow12 * (fSlow25 * fRec5[(IOTA0 - iSlow24) & 16383] - fSlow23 * fRec5[(IOTA0 - iSlow22) & 16383]) + fSlow21 * fRec5[(IOTA0 - iSlow20) & 16383]) - fSlow19 * fRec5[(IOTA0 - iSlow18) & 16383]) + fSlow17 * fRec5[(IOTA0 - iSlow9) & 16383]) + fSlow4 * float(iRec6[0]) * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], 1.0f) - fConst2 * fTemp0);
			fRec4[0] = fRec5[IOTA0 & 16383] + fConst4 * fRec4[1] - fRec5[(IOTA0 - 1) & 16383];
			float fTemp1 = tanhf(fRec4[0]) - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow30 * fTemp1;
			float fRec3 = fRec2[1] + fSlow29 * fTemp1;
			output0[i0] = FAUSTFLOAT(fSlow31 * fRec3 * std::max<float>(0.0f, std::min<float>(fConst1 * fRec1[0], 1.0f) * (1.0f - fSlow2 * fTemp0)));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			IOTA0 = IOTA0 + 1;
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFls_stoch()    { return new Fls_stoch(); }

class Fls_xorsynth : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	float fConst2;
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst5;
	int iRec5[2];
	int iRec6[2];
	FAUSTFLOAT fHslider2;
	int iRec7[2];
	int iRec8[2];
	float fVec2[2];
	float fConst6;
	float fRec4[2];
	FAUSTFLOAT fHslider3;
	float fConst7;
	float fRec2[2];
	FAUSTFLOAT fHslider4;
 public:
	Fls_xorsynth() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.004f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 0.2f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst5 = 1.0f / fConst0;
		fConst6 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst7 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(1.5f);
		fHslider2 = FAUSTFLOAT(0.7f);
		fHslider3 = FAUSTFLOAT(6e+03f);
		fHslider4 = FAUSTFLOAT(0.8f);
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
			iRec5[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec6[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec7[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec8[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec2[l10] = 0.0f;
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
	virtual Fls_xorsynth* clone() {
		return new Fls_xorsynth();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Ratio", &fHslider1, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.25f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00775f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Amount", &fHslider2, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider3, FAUSTFLOAT(6e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(13.5f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = float(fHslider0);
		float fSlow4 = fConst5 * float(fHslider1) * fSlow3;
		float fSlow5 = 1.0737418e+09f * (fSlow4 - std::rint(fSlow4));
		float fSlow6 = std::floor(fSlow5);
		int iSlow7 = int(16777216.0f * (fSlow5 - fSlow6));
		int iSlow8 = int(fSlow6);
		float fSlow9 = 1.5258789e-05f * float(fHslider2);
		float fSlow10 = fConst5 * fSlow3;
		float fSlow11 = 1.0737418e+09f * (fSlow10 - std::rint(fSlow10));
		float fSlow12 = std::floor(fSlow11);
		int iSlow13 = int(16777216.0f * (fSlow11 - fSlow12));
		int iSlow14 = int(fSlow12);
		float fSlow15 = std::tan(std::max<float>(0.0f, std::min<float>(fConst7 * float(fHslider3), 1.5676547f)));
		float fSlow16 = fSlow15 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow15 + 1.0f));
		float fSlow17 = 2.0f * fSlow16;
		float fSlow18 = 0.6f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow7 + iRec6[1];
			iRec5[0] = ((iTemp0) ? 0 : (iSlow8 + iRec5[1] + (iTemp1 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = iSlow13 + iRec8[1];
			iRec7[0] = ((iTemp0) ? 0 : (iSlow14 + iRec7[1] + (iTemp2 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp0) ? 0 : iTemp2 & 16777215);
			float fTemp3 = 0.0078125f * float(int(1.5258789e-05f * float(iRec7[0] >> 6)) ^ int(fSlow9 * float(iRec5[0] >> 6)));
			fVec2[0] = fTemp3 + -1.0f;
			fRec4[0] = fConst6 * fRec4[1] + fTemp3 + (-1.0f - fVec2[1]);
			float fTemp4 = fRec4[0] - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow17 * fTemp4;
			float fRec3 = fRec2[1] + fSlow16 * fTemp4;
			output0[i0] = FAUSTFLOAT(fSlow18 * fRec3 * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fConst4 * (fConst2 - fRec1[0]) + 1.0f, 0.8f)) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			fVec2[1] = fVec2[0];
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFls_xorsynth()    { return new Fls_xorsynth(); }

class Fls_granpulseSIG0 {
  private:
	int iVec2[2];
	int iRec2[2];
  public:
	int getNumInputsFls_granpulseSIG0() {
		return 0;
	}
	int getNumOutputsFls_granpulseSIG0() {
		return 1;
	}
	void instanceInitFls_granpulseSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
		}
	}
	void fillFls_granpulseSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec2[0] = (iVec2[1] + iRec2[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec2[0]));
			iVec2[1] = iVec2[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fls_granpulseSIG0* newFls_granpulseSIG0() { return (Fls_granpulseSIG0*)new Fls_granpulseSIG0(); }
static void deleteFls_granpulseSIG0(Fls_granpulseSIG0* dsp) { delete dsp; }
static float ftbl0Fls_granpulseSIG0[65536];
class Fls_granpulse : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	float fConst2;
	FAUSTFLOAT fHslider0;
	float fConst3;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	int iRec5[2];
	int iRec6[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
 public:
	Fls_granpulse() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fls_granpulseSIG0* sig0 = newFls_granpulseSIG0();
		sig0->instanceInitFls_granpulseSIG0(sample_rate);
		sig0->fillFls_granpulseSIG0(65536, ftbl0Fls_granpulseSIG0);
		deleteFls_granpulseSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.12f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.01f * fConst0);
		fConst3 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.7f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(5.0f);
		fHslider5 = FAUSTFLOAT(0.8f);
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
	virtual Fls_granpulse* clone() {
		return new Fls_granpulse();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Grain pitch", &fHslider4, FAUSTFLOAT(5.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.023f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Grain length", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Breathe", &fHslider0, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.05f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.00895f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Breath", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = fConst3 * float(fHslider0);
		float fSlow4 = 1.0737418e+09f * (fSlow3 - std::rint(fSlow3));
		float fSlow5 = std::floor(fSlow4);
		int iSlow6 = int(16777216.0f * (fSlow4 - fSlow5));
		int iSlow7 = int(fSlow5);
		float fSlow8 = 0.5f * float(fHslider1);
		float fSlow9 = float(fHslider2);
		float fSlow10 = fConst3 * float(fHslider3);
		float fSlow11 = 1.0737418e+09f * (fSlow10 - std::rint(fSlow10));
		float fSlow12 = std::floor(fSlow11);
		int iSlow13 = int(16777216.0f * (fSlow11 - fSlow12));
		int iSlow14 = int(fSlow12);
		float fSlow15 = 3.7450704e-07f * float(fHslider4);
		float fSlow16 = 1.1f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow6 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow7 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = std::max<float>(0.02f, std::min<float>(1.0f, fSlow9 * (fSlow8 * ftbl0Fls_granpulseSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))] + 1.0f)));
			int iTemp3 = iSlow13 + iRec6[1];
			iRec5[0] = ((iTemp0) ? 0 : (iSlow14 + iRec5[1] + (iTemp3 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp0) ? 0 : iTemp3 & 16777215);
			float fTemp4 = float(iRec5[0] >> 6);
			output0[i0] = FAUSTFLOAT(fSlow16 * std::sin(fSlow15 * fTemp4) * float((5.9604645e-08f * fTemp4) < fTemp2) * std::sin(3.1415927f * std::min<float>(1.0f, 5.9604645e-08f * (fTemp4 / fTemp2))) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
		}
	}
};
dsp* makeFls_granpulse()    { return new Fls_granpulse(); }

class Fls_walshy : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	float fConst2;
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider0;
	float fConst5;
	FAUSTFLOAT fHslider1;
	float fConst6;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider2;
	float fConst7;
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider3;
	float fConst8;
	int iRec10[2];
	int iRec11[2];
	float fConst9;
	int iRec12[2];
	int iRec13[2];
	FAUSTFLOAT fHslider4;
	float fVec2[2];
	float fConst10;
	float fRec5[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider5;
 public:
	Fls_walshy() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.003f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 0.3f / std::max<float>(1.0f, 0.3f * fConst0);
		fConst5 = 3.1415927f / fConst0;
		fConst6 = 8.0f / fConst0;
		fConst7 = 2.0f / fConst0;
		fConst8 = 1.0f / fConst0;
		fConst9 = 4.0f / fConst0;
		fConst10 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(5e+03f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.2f);
		fHslider3 = FAUSTFLOAT(0.4f);
		fHslider4 = FAUSTFLOAT(0.3f);
		fHslider5 = FAUSTFLOAT(0.8f);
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
			iRec6[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec7[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec8[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec9[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec10[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec11[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec12[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec13[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec2[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec5[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec2[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec3[l15] = 0.0f;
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
	virtual Fls_walshy* clone() {
		return new Fls_walshy();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Second", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->addHorizontalSlider("Third", &fHslider4, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Fourth", &fHslider2, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(5e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(13.5f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider0), 1.5676547f)));
		float fSlow4 = fSlow3 + 1.4142135f;
		float fSlow5 = float(fHslider1);
		float fSlow6 = fConst6 * fSlow5;
		float fSlow7 = 1.0737418e+09f * (fSlow6 - std::rint(fSlow6));
		float fSlow8 = std::floor(fSlow7);
		int iSlow9 = int(16777216.0f * (fSlow7 - fSlow8));
		int iSlow10 = int(fSlow8);
		float fSlow11 = float(fHslider2);
		float fSlow12 = fConst7 * fSlow5;
		float fSlow13 = 1.0737418e+09f * (fSlow12 - std::rint(fSlow12));
		float fSlow14 = std::floor(fSlow13);
		int iSlow15 = int(16777216.0f * (fSlow13 - fSlow14));
		int iSlow16 = int(fSlow14);
		float fSlow17 = float(fHslider3);
		float fSlow18 = fConst8 * fSlow5;
		float fSlow19 = 1.0737418e+09f * (fSlow18 - std::rint(fSlow18));
		float fSlow20 = std::floor(fSlow19);
		int iSlow21 = int(16777216.0f * (fSlow19 - fSlow20));
		int iSlow22 = int(fSlow20);
		float fSlow23 = fConst9 * fSlow5;
		float fSlow24 = 1.0737418e+09f * (fSlow23 - std::rint(fSlow23));
		float fSlow25 = std::floor(fSlow24);
		int iSlow26 = int(16777216.0f * (fSlow24 - fSlow25));
		int iSlow27 = int(fSlow25);
		float fSlow28 = float(fHslider4);
		float fSlow29 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 * fSlow4 + 1.0f));
		float fSlow30 = 2.0f * fSlow29;
		float fSlow31 = 2.0f * fSlow3;
		float fSlow32 = 0.6f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow9 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow10 + iRec6[1] + (iTemp1 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = iSlow15 + iRec9[1];
			iRec8[0] = ((iTemp0) ? 0 : (iSlow16 + iRec8[1] + (iTemp2 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp0) ? 0 : iTemp2 & 16777215);
			float fTemp3 = 2.0f * float((5.9604645e-08f * float(iRec8[0] >> 6)) <= 0.5f) + -1.0f;
			int iTemp4 = iSlow21 + iRec11[1];
			iRec10[0] = ((iTemp0) ? 0 : (iSlow22 + iRec10[1] + (iTemp4 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp0) ? 0 : iTemp4 & 16777215);
			float fTemp5 = (2.0f * float((5.9604645e-08f * float(iRec10[0] >> 6)) <= 0.5f) + -1.0f) * (fSlow17 * fTemp3 + 0.5f + fSlow11 * (2.0f * float((5.9604645e-08f * float(iRec6[0] >> 6)) <= 0.5f) + -1.0f));
			int iTemp6 = iSlow26 + iRec13[1];
			iRec12[0] = ((iTemp0) ? 0 : (iSlow27 + iRec12[1] + (iTemp6 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp0) ? 0 : iTemp6 & 16777215);
			float fTemp7 = fSlow28 * fTemp3 * (2.0f * float((5.9604645e-08f * float(iRec12[0] >> 6)) <= 0.5f) + -1.0f);
			fVec2[0] = fTemp7 + fTemp5;
			fRec5[0] = fTemp5 + fConst10 * fRec5[1] + fTemp7 - fVec2[1];
			float fTemp8 = fRec5[0] - (fSlow4 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fSlow30 * fTemp8;
			float fTemp9 = fRec2[1] + fSlow29 * fTemp8;
			fRec3[0] = fRec3[1] + fSlow31 * fTemp9;
			float fRec4 = fRec3[1] + fSlow3 * fTemp9;
			output0[i0] = FAUSTFLOAT(fSlow32 * fRec4 * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fConst4 * (fConst2 - fRec1[0]) + 1.0f, 0.7f)) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
			fVec2[1] = fVec2[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFls_walshy()    { return new Fls_walshy(); }

class Fls_twotone : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst1;
	int iRec2[2];
	int iRec3[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	int iRec4[2];
	int iRec5[2];
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider5;
 public:
	Fls_twotone() {}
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
		fConst1 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.05f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.3f);
		fHslider4 = FAUSTFLOAT(7.0f);
		fHslider5 = FAUSTFLOAT(0.8f);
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
			iRec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec3[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec4[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec5[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec6[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec7[l9] = 0;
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
	virtual Fls_twotone* clone() {
		return new Fls_twotone();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Upper", &fHslider4, FAUSTFLOAT(7.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(16.0f), FAUSTFLOAT(0.014f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.002f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.002998f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.02f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00498f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Bottom", &fHslider3, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow3 = float(fSlow0 > 0.0f);
		float fSlow4 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider1));
		float fSlow5 = float(fHslider2);
		float fSlow6 = fConst1 * fSlow5;
		float fSlow7 = 1.0737418e+09f * (fSlow6 - std::rint(fSlow6));
		float fSlow8 = std::floor(fSlow7);
		int iSlow9 = int(16777216.0f * (fSlow7 - fSlow8));
		int iSlow10 = int(fSlow8);
		float fSlow11 = float(fHslider3);
		float fSlow12 = float(fHslider4);
		float fSlow13 = fConst1 * fSlow5 * fSlow12;
		float fSlow14 = 1.0737418e+09f * (fSlow13 - std::rint(fSlow13));
		float fSlow15 = std::floor(fSlow14);
		int iSlow16 = int(16777216.0f * (fSlow14 - fSlow15));
		int iSlow17 = int(fSlow15);
		float fSlow18 = fConst1 * fSlow5 * (fSlow12 + 1.0f);
		float fSlow19 = 1.0737418e+09f * (fSlow18 - std::rint(fSlow18));
		float fSlow20 = std::floor(fSlow19);
		int iSlow21 = int(16777216.0f * (fSlow19 - fSlow20));
		int iSlow22 = int(fSlow20);
		float fSlow23 = 1.0f - fSlow11;
		float fSlow24 = float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow9 + iRec3[1];
			iRec2[0] = ((iTemp0) ? 0 : (iSlow10 + iRec2[1] + (iTemp1 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec2[0] >> 6);
			int iTemp3 = iSlow16 + iRec5[1];
			iRec4[0] = ((iTemp0) ? 0 : (iSlow17 + iRec4[1] + (iTemp3 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp0) ? 0 : iTemp3 & 16777215);
			float fTemp4 = 5.9604645e-08f * float(iRec4[0] >> 6);
			int iTemp5 = iSlow21 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow22 + iRec6[1] + (iTemp5 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp5 & 16777215);
			float fTemp6 = 5.9604645e-08f * float(iRec6[0] >> 6);
			output0[i0] = FAUSTFLOAT(fSlow24 * (fSlow23 * std::sin(6.2831855f * (fTemp6 - std::floor(fTemp6))) * std::sin(6.2831855f * (fTemp4 - std::floor(fTemp4))) + fSlow11 * std::sin(6.2831855f * (fTemp2 - std::floor(fTemp2)))) * std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
		}
	}
};
dsp* makeFls_twotone()    { return new Fls_twotone(); }

/* link with : "" */
class Fls_resnoise : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst1;
	FAUSTFLOAT fHslider4;
	float fConst2;
	int iRec6[2];
	int iRec7[2];
	float fVec2[2];
	float fVec3[2];
	int iRec8[2];
	float fRec5[2];
	int iRec9[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider5;
	float fRec11[2];
	float fRec12[2];
	FAUSTFLOAT fHslider6;
 public:
	Fls_resnoise() {}
	virtual int getNumInputs() {
		return 0;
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
		fConst2 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.05f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(3e+03f);
		fHslider5 = FAUSTFLOAT(4e+01f);
		fHslider6 = FAUSTFLOAT(0.8f);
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
			iRec6[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec7[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec8[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec5[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec9[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec2[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec3[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec11[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec12[l14] = 0.0f;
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
	virtual Fls_resnoise* clone() {
		return new Fls_resnoise();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Density", &fHslider4, FAUSTFLOAT(3e+03f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.95f));
		ui_interface->declare(&fHslider5, "2", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider5, FAUSTFLOAT(4e+01f), FAUSTFLOAT(4.0f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.196f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Second", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.007f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.002f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.002998f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.02f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00498f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider6, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow3 = float(fSlow0 > 0.0f);
		float fSlow4 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider1));
		float fSlow5 = float(fHslider2);
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(1.6e+04f, float(fHslider3) * fSlow5), 1.5676547f)));
		float fSlow7 = -0.025f - fSlow6;
		float fSlow8 = fConst2 * float(fHslider4);
		float fSlow9 = 1.0737418e+09f * (fSlow8 - std::rint(fSlow8));
		float fSlow10 = std::floor(fSlow9);
		int iSlow11 = int(16777216.0f * (fSlow9 - fSlow10));
		int iSlow12 = int(fSlow10);
		float fSlow13 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 * (fSlow6 + 0.025f) + 1.0f));
		float fSlow14 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow5, 1.5676547f)));
		float fSlow15 = 1.0f / float(fHslider5);
		float fSlow16 = std::max<float>(std::fabs(fSlow15), 1.0f);
		float fSlow17 = fSlow16 * fSlow14;
		float fSlow18 = 1.0f / fSlow16;
		float fSlow19 = fSlow17 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow14 * (fSlow15 + fSlow14) + 1.0f));
		float fSlow20 = 8.0f * float(fHslider6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow11 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow12 + iRec6[1] + (iTemp1 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec6[0] >> 6);
			fVec2[0] = fTemp2;
			float fTemp3 = fTemp2 - fVec2[1];
			fVec3[0] = fTemp3;
			iRec8[0] = 1103515245 * iRec8[1] + 12345;
			fRec5[0] = ((((5.9604645e-08f * fVec3[1]) <= 0.0f) & ((5.9604645e-08f * fTemp3) > 0.0f)) ? 4.656613e-10f * float(iRec8[0]) : fRec5[1]);
			float fTemp4 = 0.5f * (fRec5[0] + 1.0f);
			int iTemp5 = 1103515245 * (iRec9[1] + 12345);
			iRec9[0] = 1103515245 * (iTemp5 + 12345);
			int iRec10 = iTemp5;
			float fTemp6 = 4.656613e-10f * float(iRec10) * float(((5.9604645e-08f * fTemp2) >= fTemp4) * ((5.9604645e-08f * fVec2[1]) < fTemp4));
			float fTemp7 = fRec2[1] + fSlow13 * (fTemp6 + fSlow7 * fRec2[1] - fRec3[1]);
			fRec2[0] = 2.0f * fTemp7 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fSlow6 * fTemp7) - fRec3[1];
			float fRec4 = 0.6f * fTemp7;
			float fTemp8 = fRec11[1] + fSlow19 * (fTemp6 - fSlow18 * (fSlow15 * fRec11[1] + fSlow18 * (fSlow17 * fRec11[1] + fRec12[1])));
			fRec11[0] = 2.0f * fTemp8 - fRec11[1];
			fRec12[0] = 2.0f * (fRec12[1] + fSlow17 * fTemp8) - fRec12[1];
			float fRec13 = fSlow18 * fTemp8;
			float fTemp9 = tanhf(fSlow20 * (fRec13 + fRec4) * std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0]))));
			output0[i0] = FAUSTFLOAT(fTemp9);
			output1[i0] = FAUSTFLOAT(fTemp9);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fVec2[1] = fVec2[0];
			fVec3[1] = fVec3[0];
			iRec8[1] = iRec8[0];
			fRec5[1] = fRec5[0];
			iRec9[1] = iRec9[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
		}
	}
};
dsp* makeFls_resnoise()    { return new Fls_resnoise(); }

class Fpp_brightpolySIG0 {
  private:
	int iVec2[2];
	int iRec2[2];
  public:
	int getNumInputsFpp_brightpolySIG0() {
		return 0;
	}
	int getNumOutputsFpp_brightpolySIG0() {
		return 1;
	}
	void instanceInitFpp_brightpolySIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
		}
	}
	void fillFpp_brightpolySIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec2[0] = (iVec2[1] + iRec2[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec2[0]));
			iVec2[1] = iVec2[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fpp_brightpolySIG0* newFpp_brightpolySIG0() { return (Fpp_brightpolySIG0*)new Fpp_brightpolySIG0(); }
static void deleteFpp_brightpolySIG0(Fpp_brightpolySIG0* dsp) { delete dsp; }
static float ftbl0Fpp_brightpolySIG0[65536];
class Fpp_brightpoly : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	float fConst1;
	int iConst5;
	int iConst6;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider2;
	float fConst8;
	float fVec3[2];
	int iRec8[2];
	float fConst9;
	float fConst10;
	float fConst11;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fConst12;
	float fConst13;
	int iRec9[2];
	int iRec10[2];
	int iRec12[2];
	int iRec13[2];
	int iRec15[2];
	int iRec16[2];
	float fRec5[2];
	float fRec6[2];
	int IOTA0;
	float fRec7[2048];
	int iConst14;
	float fConst15;
	FAUSTFLOAT fHslider5;
 public:
	Fpp_brightpoly() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fpp_brightpolySIG0* sig0 = newFpp_brightpolySIG0();
		sig0->instanceInitFpp_brightpolySIG0(sample_rate);
		sig0->fillFpp_brightpolySIG0(65536, ftbl0Fpp_brightpolySIG0);
		deleteFpp_brightpolySIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 0.2f / std::max<float>(1.0f, 0.3f * fConst0);
		float fConst2 = 0.7f / fConst0;
		float fConst3 = 1.0737418e+09f * (fConst2 - std::rint(fConst2));
		float fConst4 = std::floor(fConst3);
		iConst5 = int(16777216.0f * (fConst3 - fConst4));
		iConst6 = int(fConst4);
		float fConst7 = 0.5f * fConst0;
		fConst8 = fConst7 + -2.0f;
		fConst9 = std::max<float>(1.0f, 0.004f * fConst0);
		fConst10 = 1.0f / fConst9;
		fConst11 = 1.0f / std::max<float>(1.0f, 0.4f * fConst0);
		fConst12 = 3.1415927f / fConst0;
		fConst13 = 1.0f / fConst0;
		iConst14 = int(fConst7) + 1;
		fConst15 = float(iConst14);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(0.008f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(3.5e+03f);
		fHslider4 = FAUSTFLOAT(2.2e+02f);
		fHslider5 = FAUSTFLOAT(0.8f);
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
			fVec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec8[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec9[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec10[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec12[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec13[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec15[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec16[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec5[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec6[l17] = 0.0f;
		}
		IOTA0 = 0;
		for (int l18 = 0; l18 < 2048; l18 = l18 + 1) {
			fRec7[l18] = 0.0f;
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
	virtual Fpp_brightpoly* clone() {
		return new Fpp_brightpoly();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider3, FAUSTFLOAT(3.5e+03f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.7f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Chorus", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.008f), FAUSTFLOAT(0.001f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.001999f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.02f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00398f));
		ui_interface->addHorizontalSlider("freq", &fHslider4, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow3 = float(fSlow0 > 0.0f);
		float fSlow4 = std::max<float>(1.0f, fConst0 * float(fHslider1));
		float fSlow5 = 1.0f / fSlow4;
		float fSlow6 = 0.002f * float(fHslider2);
		float fSlow7 = 0.6f * float(fHslider3);
		float fSlow8 = float(fHslider4);
		float fSlow9 = std::fabs(1.0067694f * fSlow8);
		float fSlow10 = fConst13 * fSlow9;
		float fSlow11 = std::fabs(1.0004853f * fSlow8);
		float fSlow12 = fConst13 * fSlow11;
		float fSlow13 = 1.0737418e+09f * (fSlow12 - std::floor(fSlow12));
		float fSlow14 = std::floor(fSlow13);
		int iSlow15 = int(16777216.0f * (fSlow13 - fSlow14));
		int iSlow16 = int(fSlow14);
		float fSlow17 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow11));
		float fSlow18 = std::fabs(0.9942404f * fSlow8);
		float fSlow19 = fConst13 * fSlow18;
		float fSlow20 = 1.0737418e+09f * (fSlow19 - std::floor(fSlow19));
		float fSlow21 = std::floor(fSlow20);
		int iSlow22 = int(16777216.0f * (fSlow20 - fSlow21));
		int iSlow23 = int(fSlow21);
		float fSlow24 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow18));
		float fSlow25 = fConst13 * (fSlow11 + fSlow18);
		float fSlow26 = 1.0737418e+09f * (fSlow10 - std::floor(fSlow10));
		float fSlow27 = std::floor(fSlow26);
		int iSlow28 = int(16777216.0f * (fSlow26 - fSlow27));
		int iSlow29 = int(fSlow27);
		float fSlow30 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow9));
		float fSlow31 = 0.4f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fSlow5 * fRec1[0], std::max<float>(fConst1 * (fSlow4 - fRec1[0]) + 1.0f, 0.8f)) * (1.0f - fSlow2 * float(iRec0[0])));
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iConst5 + iRec4[1];
			iRec3[0] = ((iTemp1) ? 0 : (iConst6 + iRec3[1] + (iTemp2 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = fSlow6 * ftbl0Fpp_brightpolySIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))];
			float fTemp4 = std::max<float>(0.0f, std::min<float>(fConst0 * (fTemp3 + 0.008f), fConst8));
			float fTemp5 = std::floor(fTemp4);
			float fTemp6 = fSlow0 - fVec1[1];
			float fTemp7 = fTemp6 * float(fTemp6 > 0.0f);
			fVec3[0] = fTemp7;
			iRec8[0] = (iRec8[1] + (iRec8[1] > 0)) * (fTemp7 <= fVec3[1]) + (fTemp7 > fVec3[1]);
			float fTemp8 = float(iRec8[0]);
			float fTemp9 = std::tan(std::max<float>(0.0f, std::min<float>(fConst12 * std::min<float>(1.5e+04f, fSlow8 + fSlow7 * (std::max<float>(0.0f, std::min<float>(fConst10 * fTemp8, fConst11 * (fConst9 - fTemp8) + 1.0f)) + 1.0f)), 1.5676547f)));
			int iTemp10 = iSlow15 + iRec10[1];
			int iTemp11 = iSlow16 + iRec9[1] + (iTemp10 >> 24);
			iRec9[0] = iTemp11 & 1073741823;
			iRec10[0] = iTemp10 & 16777215;
			int iRec11 = iTemp11;
			float fTemp12 = float(iRec11 & 1073741823);
			int iTemp13 = iSlow22 + iRec13[1];
			int iTemp14 = iSlow23 + iRec12[1] + (iTemp13 >> 24);
			iRec12[0] = iTemp14 & 1073741823;
			iRec13[0] = iTemp13 & 16777215;
			int iRec14 = iTemp14;
			float fTemp15 = float(iRec14 & 1073741823);
			int iTemp16 = iSlow28 + iRec16[1];
			int iTemp17 = iSlow29 + iRec15[1] + (iTemp16 >> 24);
			iRec15[0] = iTemp17 & 1073741823;
			iRec16[0] = iTemp16 & 16777215;
			int iRec17 = iTemp17;
			float fTemp18 = float(iRec17 & 1073741823);
			float fTemp19 = fRec5[1] + fTemp9 * (0.57735026f * (2.0f * ((iRec17 > 1073741823) ? fSlow30 * fTemp18 + 1.0f : 9.313226e-10f * fTemp18) + (-1.0f - (fSlow25 + 2.0f * (1.0f - (((iRec14 > 1073741823) ? fSlow24 * fTemp15 + 1.0f : 9.313226e-10f * fTemp15) + ((iRec11 > 1073741823) ? fSlow17 * fTemp12 + 1.0f : 9.313226e-10f * fTemp12))))) - fSlow10) + fRec5[1] * (-0.7692308f - fTemp9) - fRec6[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp9 * (fTemp9 + 0.7692308f) + 1.0f));
			fRec5[0] = 2.0f * fTemp19 - fRec5[1];
			float fTemp20 = fRec6[1] + fTemp9 * fTemp19;
			fRec6[0] = 2.0f * fTemp20 - fRec6[1];
			fRec7[IOTA0 & 2047] = fTemp20;
			int iTemp21 = int(std::min<float>(fConst15, fTemp4));
			float fTemp22 = fRec7[IOTA0 & 2047];
			output0[i0] = FAUSTFLOAT(fSlow31 * ((fTemp4 - fTemp5) * fRec7[(IOTA0 - std::min<int>(iConst14, std::max<int>(0, iTemp21 + 1))) & 2047] + fTemp22 + fRec7[(IOTA0 - std::min<int>(iConst14, std::max<int>(0, iTemp21))) & 2047] * (fTemp5 + (1.0f - fTemp4))) * fTemp0);
			float fTemp23 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.008f - fTemp3), fConst8));
			float fTemp24 = std::floor(fTemp23);
			int iTemp25 = int(std::min<float>(fConst15, fTemp23));
			output1[i0] = FAUSTFLOAT(fSlow31 * fTemp0 * ((fTemp23 - fTemp24) * fRec7[(IOTA0 - std::min<int>(iConst14, std::max<int>(0, iTemp25 + 1))) & 2047] + fTemp22 + fRec7[(IOTA0 - std::min<int>(iConst14, std::max<int>(0, iTemp25))) & 2047] * (fTemp24 + (1.0f - fTemp23))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec3[1] = fVec3[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
			iRec15[1] = iRec15[0];
			iRec16[1] = iRec16[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFpp_brightpoly()    { return new Fpp_brightpoly(); }

class Fpp_whistleSIG0 {
  private:
	int iVec2[2];
	int iRec9[2];
  public:
	int getNumInputsFpp_whistleSIG0() {
		return 0;
	}
	int getNumOutputsFpp_whistleSIG0() {
		return 1;
	}
	void instanceInitFpp_whistleSIG0(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec2[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec9[l9] = 0;
		}
	}
	void fillFpp_whistleSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec9[0] = (iVec2[1] + iRec9[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec9[0]));
			iVec2[1] = iVec2[0];
			iRec9[1] = iRec9[0];
		}
	}
};
static Fpp_whistleSIG0* newFpp_whistleSIG0() { return (Fpp_whistleSIG0*)new Fpp_whistleSIG0(); }
static void deleteFpp_whistleSIG0(Fpp_whistleSIG0* dsp) { delete dsp; }
static float ftbl0Fpp_whistleSIG0[65536];
class Fpp_whistle : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	float fConst2;
	FAUSTFLOAT fHslider0;
	float fConst3;
	int iRec5[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider1;
	float fConst4;
	float fRec8[2];
	FAUSTFLOAT fHslider2;
	float fConst5;
	float fConst6;
	int iConst10;
	int iConst11;
	int iRec10[2];
	int iRec11[2];
	FAUSTFLOAT fHslider3;
	float fConst12;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider4;
 public:
	Fpp_whistle() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fpp_whistleSIG0* sig0 = newFpp_whistleSIG0();
		sig0->instanceInitFpp_whistleSIG0(sample_rate);
		sig0->fillFpp_whistleSIG0(65536, ftbl0Fpp_whistleSIG0);
		deleteFpp_whistleSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.07f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.03f * fConst0);
		fConst3 = 6.2831855f / fConst0;
		fConst4 = std::exp(-(25.0f / fConst0));
		fConst5 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst6 = 1.0f / std::max<float>(1.0f, 0.25f * fConst0);
		float fConst7 = 6.0f / fConst0;
		float fConst8 = 1.0737418e+09f * (fConst7 - std::rint(fConst7));
		float fConst9 = std::floor(fConst8);
		iConst10 = int(16777216.0f * (fConst8 - fConst9));
		iConst11 = int(fConst9);
		fConst12 = 2.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.05f);
		fHslider3 = FAUSTFLOAT(0.008f);
		fHslider4 = FAUSTFLOAT(0.8f);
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
			iRec5[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec8[l7] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec10[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec11[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec6[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec7[l13] = 0;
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
	virtual Fpp_whistle* clone() {
		return new Fpp_whistle();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Vibrato", &fHslider3, FAUSTFLOAT(0.008f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.03f), FAUSTFLOAT(3e-05f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Scoop", &fHslider2, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0002f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Air", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = float(fHslider0);
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow3, 1.5676547f)));
		float fSlow5 = -0.0625f - fSlow4;
		float fSlow6 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 * (fSlow4 + 0.0625f) + 1.0f));
		float fSlow7 = float(fHslider1);
		float fSlow8 = float(fHslider2);
		float fSlow9 = float(fHslider3);
		float fSlow10 = fConst12 * fSlow3;
		float fSlow11 = 0.8f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = float(iRec0[0]);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp1 = fRec2[1] + fSlow6 * (4.656613e-10f * float(iRec5[0]) + fSlow5 * fRec2[1] - fRec3[1]);
			fRec2[0] = 2.0f * fTemp1 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fSlow4 * fTemp1) - fRec3[1];
			float fRec4 = fTemp1;
			int iTemp2 = 1 - iVec0[1];
			float fTemp3 = fSlow0 - fVec1[1];
			float fTemp4 = fTemp3 * float(fTemp3 > 0.0f);
			float fTemp5 = ((fTemp4 > fRec8[1]) ? 0.0f : fConst4);
			fRec8[0] = fTemp4 * (1.0f - fTemp5) + fRec8[1] * fTemp5;
			int iTemp6 = iConst10 + iRec11[1];
			iRec10[0] = ((iTemp2) ? 0 : (iConst11 + iRec10[1] + (iTemp6 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp2) ? 0 : iTemp6 & 16777215);
			float fTemp7 = fSlow10 * (fSlow9 * ftbl0Fpp_whistleSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec10[0] >> 6)), 65535))] * std::max<float>(0.0f, std::min<float>(fConst6 * fRec1[0], 1.0f) - fConst5 * fTemp0) + (1.0f - fSlow8 * fRec8[0]));
			float fTemp8 = 1.0737418e+09f * (fTemp7 - std::rint(fTemp7));
			float fTemp9 = std::floor(fTemp8);
			int iTemp10 = iRec7[1] + int(16777216.0f * (fTemp8 - fTemp9));
			iRec6[0] = ((iTemp2) ? 0 : (iRec6[1] + int(fTemp9) + (iTemp10 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp2) ? 0 : iTemp10 & 16777215);
			float fTemp11 = 5.9604645e-08f * float(iRec6[0] >> 6);
			output0[i0] = FAUSTFLOAT(fSlow11 * (0.7f * std::sin(6.2831855f * (fTemp11 - std::floor(fTemp11))) + fSlow7 * fRec4) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * fTemp0)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec8[1] = fRec8[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
		}
	}
};
dsp* makeFpp_whistle()    { return new Fpp_whistle(); }

/* link with : "" */
class Fpp_glassmarimbaSIG0 {
  private:
	int iVec2[2];
	int iRec7[2];
  public:
	int getNumInputsFpp_glassmarimbaSIG0() {
		return 0;
	}
	int getNumOutputsFpp_glassmarimbaSIG0() {
		return 1;
	}
	void instanceInitFpp_glassmarimbaSIG0(int sample_rate) {
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iVec2[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec7[l8] = 0;
		}
	}
	void fillFpp_glassmarimbaSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec7[0] = (iVec2[1] + iRec7[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec7[0]));
			iVec2[1] = iVec2[0];
			iRec7[1] = iRec7[0];
		}
	}
};
static Fpp_glassmarimbaSIG0* newFpp_glassmarimbaSIG0() { return (Fpp_glassmarimbaSIG0*)new Fpp_glassmarimbaSIG0(); }
static void deleteFpp_glassmarimbaSIG0(Fpp_glassmarimbaSIG0* dsp) { delete dsp; }
class Fpp_glassmarimbaSIG1 {
  private:
	int iVec3[2];
	int iRec10[2];
  public:
	int getNumInputsFpp_glassmarimbaSIG1() {
		return 0;
	}
	int getNumOutputsFpp_glassmarimbaSIG1() {
		return 1;
	}
	void instanceInitFpp_glassmarimbaSIG1(int sample_rate) {
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iVec3[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec10[l12] = 0;
		}
	}
	void fillFpp_glassmarimbaSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec3[0] = 1;
			iRec10[0] = (iVec3[1] + iRec10[1]) % 65536;
			table[i2] = std::cos(9.58738e-05f * float(iRec10[0]));
			iVec3[1] = iVec3[0];
			iRec10[1] = iRec10[0];
		}
	}
};
static Fpp_glassmarimbaSIG1* newFpp_glassmarimbaSIG1() { return (Fpp_glassmarimbaSIG1*)new Fpp_glassmarimbaSIG1(); }
static void deleteFpp_glassmarimbaSIG1(Fpp_glassmarimbaSIG1* dsp) { delete dsp; }
static float ftbl0Fpp_glassmarimbaSIG0[65536];
static float ftbl1Fpp_glassmarimbaSIG1[65536];
static float Fpp_glassmarimba_faustpower2_f(float value) {
	return value * value;
}
class Fpp_glassmarimba : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec3[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	float fConst2;
	float fRec4[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	float fRec5[2];
	float fConst3;
	int iConst7;
	int iConst8;
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider2;
	float fConst9;
	FAUSTFLOAT fHslider3;
	float fConst10;
	float fConst11;
	FAUSTFLOAT fHslider4;
	float fConst12;
	float fRec11[2];
	float fVec4[2];
	float fRec6[2];
	float fRec12[2];
	int iConst16;
	int iConst17;
	int iRec14[2];
	int iRec15[2];
	float fConst18;
	float fRec13[2];
	float fRec16[2];
	int iConst22;
	int iConst23;
	int iRec18[2];
	int iRec19[2];
	float fConst24;
	float fRec17[2];
	float fRec20[2];
	int iConst28;
	int iConst29;
	int iRec22[2];
	int iRec23[2];
	float fConst30;
	float fRec21[2];
	FAUSTFLOAT fHslider5;
 public:
	Fpp_glassmarimba() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fpp_glassmarimbaSIG0* sig0 = newFpp_glassmarimbaSIG0();
		sig0->instanceInitFpp_glassmarimbaSIG0(sample_rate);
		sig0->fillFpp_glassmarimbaSIG0(65536, ftbl0Fpp_glassmarimbaSIG0);
		Fpp_glassmarimbaSIG1* sig1 = newFpp_glassmarimbaSIG1();
		sig1->instanceInitFpp_glassmarimbaSIG1(sample_rate);
		sig1->fillFpp_glassmarimbaSIG1(65536, ftbl1Fpp_glassmarimbaSIG1);
		deleteFpp_glassmarimbaSIG0(sig0);
		deleteFpp_glassmarimbaSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 6.2831855f / fConst0;
		fConst2 = std::exp(-(1e+02f / fConst0));
		fConst3 = 0.45f * fConst0;
		float fConst4 = 6.1f / fConst0;
		float fConst5 = 1.0737418e+09f * (fConst4 - std::rint(fConst4));
		float fConst6 = std::floor(fConst5);
		iConst7 = int(16777216.0f * (fConst5 - fConst6));
		iConst8 = int(fConst6);
		fConst9 = 3.1415927f / fConst0;
		fConst10 = 3.4538777f / fConst0;
		fConst11 = 2.25e+03f / fConst0;
		fConst12 = 1.0f / fConst0;
		float fConst13 = 5.1f / fConst0;
		float fConst14 = 1.0737418e+09f * (fConst13 - std::rint(fConst13));
		float fConst15 = std::floor(fConst14);
		iConst16 = int(16777216.0f * (fConst14 - fConst15));
		iConst17 = int(fConst15);
		fConst18 = 3062.5f / fConst0;
		float fConst19 = 4.1f / fConst0;
		float fConst20 = 1.0737418e+09f * (fConst19 - std::rint(fConst19));
		float fConst21 = std::floor(fConst20);
		iConst22 = int(16777216.0f * (fConst20 - fConst21));
		iConst23 = int(fConst21);
		fConst24 = 4793.478f / fConst0;
		float fConst25 = 3.1f / fConst0;
		float fConst26 = 1.0737418e+09f * (fConst25 - std::rint(fConst25));
		float fConst27 = std::floor(fConst26);
		iConst28 = int(16777216.0f * (fConst26 - fConst27));
		iConst29 = int(fConst27);
		fConst30 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.01f);
		fHslider3 = FAUSTFLOAT(0.6f);
		fHslider4 = FAUSTFLOAT(0.5f);
		fHslider5 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec3[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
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
			fRec5[l6] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec8[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec9[l10] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec11[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fVec4[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec6[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec12[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec14[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec15[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec13[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec16[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec18[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iRec19[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec17[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec20[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec22[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec23[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec21[l27] = 0.0f;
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
	virtual Fpp_glassmarimba* clone() {
		return new Fpp_glassmarimba();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Hardness", &fHslider4, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Water", &fHslider2, FAUSTFLOAT(0.01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.05f), FAUSTFLOAT(5e-05f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.05f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00295f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Breath", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow0, 1.5676547f)));
		float fSlow2 = -0.125f - fSlow1;
		float fSlow3 = float(fButton0);
		float fSlow4 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 * (fSlow1 + 0.125f) + 1.0f));
		float fSlow5 = float(fHslider1);
		float fSlow6 = float(fHslider2);
		float fSlow7 = 8.4f * fSlow0;
		float fSlow8 = float(fHslider3);
		float fSlow9 = 0.25f * fSlow8;
		float fSlow10 = 0.003f * (1.0f - float(fHslider4)) + 0.0004f;
		int iSlow11 = std::fabs(fSlow10) < 1.1920929e-07f;
		float fSlow12 = ((iSlow11) ? 0.0f : std::exp(-(fConst12 / ((iSlow11) ? 1.0f : fSlow10))));
		float fSlow13 = 5.1f * fSlow0;
		float fSlow14 = 0.33333334f * fSlow8;
		float fSlow15 = 2.63f * fSlow0;
		float fSlow16 = 0.5f * fSlow8;
		float fSlow17 = 1.3f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			iRec3[0] = 1103515245 * iRec3[1] + 12345;
			float fTemp0 = float(iRec3[0]);
			fVec1[0] = fSlow3;
			float fTemp1 = fSlow3 - fVec1[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec4[1]) ? 0.0f : fConst2);
			fRec4[0] = fTemp2 * (1.0f - fTemp3) + fRec4[1] * fTemp3;
			float fTemp4 = fRec0[1] + fSlow4 * (4.656613e-10f * fRec4[0] * fTemp0 + fSlow2 * fRec0[1] - fRec1[1]);
			fRec0[0] = 2.0f * fTemp4 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow1 * fTemp4) - fRec1[1];
			float fRec2 = fTemp4;
			fRec5[0] = fRec5[1] + fRec6[1];
			int iTemp5 = 1 - iVec0[1];
			int iTemp6 = iConst7 + iRec9[1];
			iRec8[0] = ((iTemp5) ? 0 : (iConst8 + iRec8[1] + (iTemp6 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp5) ? 0 : iTemp6 & 16777215);
			int iTemp7 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec8[0] >> 6)), 65535));
			float fTemp8 = fSlow7 * (fSlow6 * (0.14112f * ftbl1Fpp_glassmarimbaSIG1[iTemp7] - 0.9899925f * ftbl0Fpp_glassmarimbaSIG0[iTemp7]) + 1.0f);
			float fTemp9 = tanhf(fConst10 / (fSlow9 * float(fTemp8 < fConst3) + 0.0001f));
			float fTemp10 = Fpp_glassmarimba_faustpower2_f(fTemp9);
			float fTemp11 = fTemp10 + (1.0f - fTemp10) * Fpp_glassmarimba_faustpower2_f(std::sin(fConst9 * std::min<float>(fConst3, fTemp8)));
			float fTemp12 = Fpp_glassmarimba_faustpower2_f(fTemp9 + 1.0f);
			float fTemp13 = ((fTemp2 > fRec11[1]) ? 0.0f : fSlow12);
			fRec11[0] = fTemp2 * (1.0f - fTemp13) + fRec11[1] * fTemp13;
			float fTemp14 = fRec11[0] * (2.7939678e-10f * fTemp0 + 1.0f);
			fVec4[0] = fTemp14;
			float fTemp15 = fTemp14 + fVec4[1];
			fRec6[0] = fRec6[1] + std::min<float>(4.0f * (fTemp11 / fTemp12), 3.4028235e+38f) * (fTemp15 * std::min<float>(fConst11 * (fTemp12 / fTemp11), 3.4028235e+38f) - (fRec5[1] + fRec6[1] * (std::min<float>(fTemp9 / fTemp11, 3.4028235e+38f) + 1.0f)));
			fRec12[0] = fRec12[1] + fRec13[1];
			int iTemp16 = iConst16 + iRec15[1];
			iRec14[0] = ((iTemp5) ? 0 : (iConst17 + iRec14[1] + (iTemp16 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp5) ? 0 : iTemp16 & 16777215);
			int iTemp17 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec14[0] >> 6)), 65535));
			float fTemp18 = fSlow13 * (fSlow6 * (0.9092974f * ftbl1Fpp_glassmarimbaSIG1[iTemp17] - 0.41614684f * ftbl0Fpp_glassmarimbaSIG0[iTemp17]) + 1.0f);
			float fTemp19 = tanhf(fConst10 / (fSlow14 * float(fTemp18 < fConst3) + 0.0001f));
			float fTemp20 = Fpp_glassmarimba_faustpower2_f(fTemp19);
			float fTemp21 = fTemp20 + (1.0f - fTemp20) * Fpp_glassmarimba_faustpower2_f(std::sin(fConst9 * std::min<float>(fConst3, fTemp18)));
			float fTemp22 = Fpp_glassmarimba_faustpower2_f(fTemp19 + 1.0f);
			fRec13[0] = fRec13[1] + std::min<float>(4.0f * (fTemp21 / fTemp22), 3.4028235e+38f) * (fTemp15 * std::min<float>(fConst18 * (fTemp22 / fTemp21), 3.4028235e+38f) - (fRec12[1] + fRec13[1] * (std::min<float>(fTemp19 / fTemp21, 3.4028235e+38f) + 1.0f)));
			fRec16[0] = fRec16[1] + fRec17[1];
			int iTemp23 = iConst22 + iRec19[1];
			iRec18[0] = ((iTemp5) ? 0 : (iConst23 + iRec18[1] + (iTemp23 >> 24)) & 1073741823);
			iRec19[0] = ((iTemp5) ? 0 : iTemp23 & 16777215);
			int iTemp24 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec18[0] >> 6)), 65535));
			float fTemp25 = fSlow15 * (fSlow6 * (0.5403023f * ftbl0Fpp_glassmarimbaSIG0[iTemp24] + 0.84147096f * ftbl1Fpp_glassmarimbaSIG1[iTemp24]) + 1.0f);
			float fTemp26 = tanhf(fConst10 / (fSlow16 * float(fTemp25 < fConst3) + 0.0001f));
			float fTemp27 = Fpp_glassmarimba_faustpower2_f(fTemp26);
			float fTemp28 = fTemp27 + (1.0f - fTemp27) * Fpp_glassmarimba_faustpower2_f(std::sin(fConst9 * std::min<float>(fConst3, fTemp25)));
			float fTemp29 = Fpp_glassmarimba_faustpower2_f(fTemp26 + 1.0f);
			fRec17[0] = fRec17[1] + std::min<float>(4.0f * (fTemp28 / fTemp29), 3.4028235e+38f) * (fTemp15 * std::min<float>(fConst24 * (fTemp29 / fTemp28), 3.4028235e+38f) - (fRec16[1] + fRec17[1] * (std::min<float>(fTemp26 / fTemp28, 3.4028235e+38f) + 1.0f)));
			fRec20[0] = fRec20[1] + fRec21[1];
			int iTemp30 = iConst28 + iRec23[1];
			iRec22[0] = ((iTemp5) ? 0 : (iConst29 + iRec22[1] + (iTemp30 >> 24)) & 1073741823);
			iRec23[0] = ((iTemp5) ? 0 : iTemp30 & 16777215);
			float fTemp31 = fSlow0 * (fSlow6 * ftbl0Fpp_glassmarimbaSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec22[0] >> 6)), 65535))] + 1.0f);
			float fTemp32 = tanhf(fConst10 / (fSlow8 * float(fTemp31 < fConst3) + 0.0001f));
			float fTemp33 = Fpp_glassmarimba_faustpower2_f(fTemp32);
			float fTemp34 = fTemp33 + (1.0f - fTemp33) * Fpp_glassmarimba_faustpower2_f(std::sin(fConst9 * std::min<float>(fConst3, fTemp31)));
			float fTemp35 = Fpp_glassmarimba_faustpower2_f(fTemp32 + 1.0f);
			fRec21[0] = fRec21[1] + std::min<float>(4.0f * (fTemp34 / fTemp35), 3.4028235e+38f) * (std::min<float>(fConst30 * (fTemp35 / fTemp34), 3.4028235e+38f) * fTemp15 - (fRec20[1] + fRec21[1] * (std::min<float>(fTemp32 / fTemp34, 3.4028235e+38f) + 1.0f)));
			output0[i0] = FAUSTFLOAT(fSlow17 * (fRec21[0] + fRec17[0] + fRec13[0] + fRec6[0] + fSlow5 * fRec2));
			iVec0[1] = iVec0[0];
			iRec3[1] = iRec3[0];
			fVec1[1] = fVec1[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec5[1] = fRec5[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fRec11[1] = fRec11[0];
			fVec4[1] = fVec4[0];
			fRec6[1] = fRec6[0];
			fRec12[1] = fRec12[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			fRec13[1] = fRec13[0];
			fRec16[1] = fRec16[0];
			iRec18[1] = iRec18[0];
			iRec19[1] = iRec19[0];
			fRec17[1] = fRec17[0];
			fRec20[1] = fRec20[0];
			iRec22[1] = iRec22[0];
			iRec23[1] = iRec23[0];
			fRec21[1] = fRec21[0];
		}
	}
};
dsp* makeFpp_glassmarimba()    { return new Fpp_glassmarimba(); }

class Fpp_sidepad : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst1;
	int iRec2[2];
	int iRec3[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fConst2;
	FAUSTFLOAT fHslider5;
	int iRec7[2];
	int iRec8[2];
	int iRec10[2];
	int iRec11[2];
	int iRec13[2];
	int iRec14[2];
	int iRec16[2];
	int iRec17[2];
	int IOTA0;
	float fVec2[2048];
	int iConst9;
	float fConst11;
	int iConst12;
	float fConst13;
	float fRec4[2];
	float fRec5[2];
	FAUSTFLOAT fHslider6;
	int iConst16;
	float fConst18;
	int iConst19;
	float fConst20;
	float fRec19[2];
	float fRec20[2];
 public:
	Fpp_sidepad() {}
	virtual int getNumInputs() {
		return 0;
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
		fConst2 = 3.1415927f / fConst0;
		float fConst3 = 0.5f * fConst0;
		int iConst4 = int(fConst3) + 1;
		float fConst5 = float(iConst4);
		float fConst6 = fConst3 + -2.0f;
		float fConst7 = std::max<float>(0.0f, std::min<float>(0.001f * fConst0, fConst6));
		int iConst8 = int(std::min<float>(fConst5, fConst7));
		iConst9 = std::min<int>(iConst4, std::max<int>(0, iConst8 + 1));
		float fConst10 = std::floor(fConst7);
		fConst11 = fConst7 - fConst10;
		iConst12 = std::min<int>(iConst4, std::max<int>(0, iConst8));
		fConst13 = fConst10 + (1.0f - fConst7);
		float fConst14 = std::max<float>(0.0f, std::min<float>(0.01f * fConst0, fConst6));
		int iConst15 = int(std::min<float>(fConst5, fConst14));
		iConst16 = std::min<int>(iConst4, std::max<int>(0, iConst15 + 1));
		float fConst17 = std::floor(fConst14);
		fConst18 = fConst14 - fConst17;
		iConst19 = std::min<int>(iConst4, std::max<int>(0, iConst15));
		fConst20 = fConst17 + (1.0f - fConst14);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.7f);
		fHslider1 = FAUSTFLOAT(0.05f);
		fHslider2 = FAUSTFLOAT(2.0f);
		fHslider3 = FAUSTFLOAT(0.8f);
		fHslider4 = FAUSTFLOAT(4e+03f);
		fHslider5 = FAUSTFLOAT(2.2e+02f);
		fHslider6 = FAUSTFLOAT(0.8f);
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
			iRec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec3[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec7[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec8[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec10[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec11[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec13[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec14[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec16[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec17[l13] = 0;
		}
		IOTA0 = 0;
		for (int l14 = 0; l14 < 2048; l14 = l14 + 1) {
			fVec2[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec4[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec5[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec19[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec20[l18] = 0.0f;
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
	virtual Fpp_sidepad* clone() {
		return new Fpp_sidepad();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider4, FAUSTFLOAT(4e+03f), FAUSTFLOAT(4e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.6f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Pump", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Beats", &fHslider2, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0055f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.005f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.002995f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.03f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00497f));
		ui_interface->addHorizontalSlider("freq", &fHslider5, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider6, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow3 = float(fSlow0 > 0.0f);
		float fSlow4 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider1));
		float fSlow5 = fConst1 * float(fHslider2);
		float fSlow6 = 1.0737418e+09f * (fSlow5 - std::rint(fSlow5));
		float fSlow7 = std::floor(fSlow6);
		int iSlow8 = int(16777216.0f * (fSlow6 - fSlow7));
		int iSlow9 = int(fSlow7);
		float fSlow10 = float(fHslider3);
		float fSlow11 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider4), 1.5676547f)));
		float fSlow12 = fSlow11 + 1.4142135f;
		float fSlow13 = float(fHslider5);
		float fSlow14 = std::fabs(1.0119233f * fSlow13);
		float fSlow15 = fConst1 * fSlow14;
		float fSlow16 = 1.0737418e+09f * (fSlow15 - std::floor(fSlow15));
		float fSlow17 = std::floor(fSlow16);
		int iSlow18 = int(16777216.0f * (fSlow16 - fSlow17));
		int iSlow19 = int(fSlow17);
		float fSlow20 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow14));
		float fSlow21 = std::fabs(1.004446f * fSlow13);
		float fSlow22 = fConst1 * fSlow21;
		float fSlow23 = 1.0737418e+09f * (fSlow22 - std::floor(fSlow22));
		float fSlow24 = std::floor(fSlow23);
		int iSlow25 = int(16777216.0f * (fSlow23 - fSlow24));
		int iSlow26 = int(fSlow24);
		float fSlow27 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow21));
		float fSlow28 = std::fabs(0.9970239f * fSlow13);
		float fSlow29 = fConst1 * fSlow28;
		float fSlow30 = 1.0737418e+09f * (fSlow29 - std::floor(fSlow29));
		float fSlow31 = std::floor(fSlow30);
		int iSlow32 = int(16777216.0f * (fSlow30 - fSlow31));
		int iSlow33 = int(fSlow31);
		float fSlow34 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow28));
		float fSlow35 = std::fabs(0.9896566f * fSlow13);
		float fSlow36 = fConst1 * fSlow35;
		float fSlow37 = 1.0737418e+09f * (fSlow36 - std::floor(fSlow36));
		float fSlow38 = std::floor(fSlow37);
		int iSlow39 = int(16777216.0f * (fSlow37 - fSlow38));
		int iSlow40 = int(fSlow38);
		float fSlow41 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow35));
		float fSlow42 = fConst1 * (fSlow28 + fSlow35 + fSlow14 + fSlow21);
		float fSlow43 = fSlow11 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow11 * fSlow12 + 1.0f));
		float fSlow44 = 2.0f * fSlow43;
		float fSlow45 = 2.0f * fSlow11;
		float fSlow46 = 0.45f * float(fHslider6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0])));
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow8 + iRec3[1];
			iRec2[0] = ((iTemp1) ? 0 : (iSlow9 + iRec2[1] + (iTemp2 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = 1.0f - fSlow10 * std::pow(1.0f - 5.9604645e-08f * float(iRec2[0] >> 6), 2.2f);
			int iTemp4 = iSlow18 + iRec8[1];
			int iTemp5 = iSlow19 + iRec7[1] + (iTemp4 >> 24);
			iRec7[0] = iTemp5 & 1073741823;
			iRec8[0] = iTemp4 & 16777215;
			int iRec9 = iTemp5;
			float fTemp6 = float(iRec9 & 1073741823);
			int iTemp7 = iSlow25 + iRec11[1];
			int iTemp8 = iSlow26 + iRec10[1] + (iTemp7 >> 24);
			iRec10[0] = iTemp8 & 1073741823;
			iRec11[0] = iTemp7 & 16777215;
			int iRec12 = iTemp8;
			float fTemp9 = float(iRec12 & 1073741823);
			int iTemp10 = iSlow32 + iRec14[1];
			int iTemp11 = iSlow33 + iRec13[1] + (iTemp10 >> 24);
			iRec13[0] = iTemp11 & 1073741823;
			iRec14[0] = iTemp10 & 16777215;
			int iRec15 = iTemp11;
			float fTemp12 = float(iRec15 & 1073741823);
			int iTemp13 = iSlow39 + iRec17[1];
			int iTemp14 = iSlow40 + iRec16[1] + (iTemp13 >> 24);
			iRec16[0] = iTemp14 & 1073741823;
			iRec17[0] = iTemp13 & 16777215;
			int iRec18 = iTemp14;
			float fTemp15 = float(iRec18 & 1073741823);
			float fTemp16 = fSlow42 + 2.0f * (1.0f - (((iRec18 > 1073741823) ? fSlow41 * fTemp15 + 1.0f : 9.313226e-10f * fTemp15) + ((iRec15 > 1073741823) ? fSlow34 * fTemp12 + 1.0f : 9.313226e-10f * fTemp12)) + (1.0f - (((iRec12 > 1073741823) ? fSlow27 * fTemp9 + 1.0f : 9.313226e-10f * fTemp9) + ((iRec9 > 1073741823) ? fSlow20 * fTemp6 + 1.0f : 9.313226e-10f * fTemp6))));
			fVec2[IOTA0 & 2047] = fTemp16;
			float fTemp17 = 0.5f * (fConst13 * fVec2[(IOTA0 - iConst12) & 2047] + fConst11 * fVec2[(IOTA0 - iConst9) & 2047]);
			float fTemp18 = fTemp17 + fSlow12 * fRec4[1] + fRec5[1];
			fRec4[0] = fRec4[1] - fSlow44 * fTemp18;
			float fTemp19 = fRec4[1] - fSlow43 * fTemp18;
			fRec5[0] = fRec5[1] + fSlow45 * fTemp19;
			float fRec6 = fRec5[1] + fSlow11 * fTemp19;
			output0[i0] = FAUSTFLOAT(fSlow46 * fRec6 * fTemp3 * fTemp0);
			float fTemp20 = 0.5f * (fConst20 * fVec2[(IOTA0 - iConst19) & 2047] + fConst18 * fVec2[(IOTA0 - iConst16) & 2047]);
			float fTemp21 = fTemp20 + fSlow12 * fRec19[1] + fRec20[1];
			fRec19[0] = fRec19[1] - fSlow44 * fTemp21;
			float fTemp22 = fRec19[1] - fSlow43 * fTemp21;
			fRec20[0] = fRec20[1] + fSlow45 * fTemp22;
			float fRec21 = fRec20[1] + fSlow11 * fTemp22;
			output1[i0] = FAUSTFLOAT(fSlow46 * fRec21 * fTemp3 * fTemp0);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			iRec16[1] = iRec16[0];
			iRec17[1] = iRec17[0];
			IOTA0 = IOTA0 + 1;
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
		}
	}
};
dsp* makeFpp_sidepad()    { return new Fpp_sidepad(); }

class Fpp_voxlead : public dsp {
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
	float fVec1[2];
	float fConst4;
	float fRec5[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	float fConst6;
	float fConst7;
	int iRec6[2];
	int iRec7[2];
	float fConst8;
	float fRec2[2];
	float fRec3[2];
	int iRec12[2];
	float fConst9;
	float fConst10;
	float fConst11;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst12;
	float fRec9[2];
	float fRec10[2];
	float fRec13[2];
	float fRec14[2];
	FAUSTFLOAT fHslider4;
 public:
	Fpp_voxlead() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.06f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.006f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = std::exp(-(33.333332f / fConst0));
		fConst5 = 1.0f / fConst0;
		fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(8796.459f / fConst0, 1.5676547f)));
		fConst7 = -0.1f - fConst6;
		fConst8 = fConst6 * std::min<float>(3.4028235e+38f, 1.0f / (fConst6 * (fConst6 + 0.1f) + 1.0f));
		fConst9 = std::max<float>(1.0f, 0.01f * fConst0);
		fConst10 = 1.0f / fConst9;
		fConst11 = 1.0f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst12 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.35f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.4f);
		fHslider3 = FAUSTFLOAT(0.4f);
		fHslider4 = FAUSTFLOAT(0.8f);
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
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec6[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec7[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec12[l9] = 0;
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
	virtual Fpp_voxlead* clone() {
		return new Fpp_voxlead();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider0, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.05f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00195f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Vowel", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Move", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.002f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = 0.65f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = float(fHslider1);
		float fSlow5 = float(fHslider2);
		float fSlow6 = float(fHslider3);
		float fSlow7 = 3.0f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			fVec1[0] = fTemp1;
			float fTemp2 = ((fTemp1 > fRec5[1]) ? 0.0f : fConst4);
			fRec5[0] = fTemp1 * (1.0f - fTemp2) + fRec5[1] * fTemp2;
			float fTemp3 = std::fabs(fSlow4 * (1.0f - 0.05f * fRec5[0]));
			float fTemp4 = fConst5 * fTemp3;
			float fTemp5 = 1.0737418e+09f * (fTemp4 - std::floor(fTemp4));
			float fTemp6 = std::floor(fTemp5);
			int iTemp7 = iRec7[1] + int(16777216.0f * (fTemp5 - fTemp6));
			int iTemp8 = iRec6[1] + int(fTemp6) + (iTemp7 >> 24);
			iRec6[0] = iTemp8 & 1073741823;
			iRec7[0] = iTemp7 & 16777215;
			int iRec8 = iTemp8;
			float fTemp9 = float(iRec8 & 1073741823);
			float fTemp10 = 2.0f * ((iRec8 > 1073741823) ? 9.313226e-10f * fTemp9 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp3)) + 1.0f : 9.313226e-10f * fTemp9);
			float fTemp11 = fRec2[1] + fConst8 * (fTemp10 + fConst7 * fRec2[1] + (-1.0f - (fTemp4 + fRec3[1])));
			fRec2[0] = 2.0f * fTemp11 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fConst6 * fTemp11) - fRec3[1];
			float fRec4 = 0.35f * fTemp11;
			iRec12[0] = (iRec12[1] + (iRec12[1] > 0)) * (fTemp1 <= fVec1[1]) + (fTemp1 > fVec1[1]);
			float fTemp12 = float(iRec12[0]);
			float fTemp13 = std::min<float>(1.0f, std::max<float>(0.0f, fSlow6 + fSlow5 * std::max<float>(0.0f, std::min<float>(fConst10 * fTemp12, fConst11 * (fConst9 - fTemp12) + 1.0f))));
			float fTemp14 = std::tan(std::max<float>(0.0f, std::min<float>(fConst12 * (2.2e+03f - 1.1e+03f * fTemp13), 1.5676547f)));
			float fTemp15 = fRec9[1] + fTemp14 * (fTemp10 + fRec9[1] * (-0.1f - fTemp14) + (-1.0f - (fTemp4 + fRec10[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp14 * (fTemp14 + 0.1f) + 1.0f));
			fRec9[0] = 2.0f * fTemp15 - fRec9[1];
			fRec10[0] = 2.0f * (fRec10[1] + fTemp14 * fTemp15) - fRec10[1];
			float fRec11 = 0.7f * fTemp15;
			float fTemp16 = std::tan(std::max<float>(0.0f, std::min<float>(fConst12 * (5e+02f * fTemp13 + 3e+02f), 1.5676547f)));
			float fTemp17 = fRec13[1] + fTemp16 * (fTemp10 + fRec13[1] * (-0.125f - fTemp16) + (-1.0f - (fTemp4 + fRec14[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp16 * (fTemp16 + 0.125f) + 1.0f));
			fRec13[0] = 2.0f * fTemp17 - fRec13[1];
			fRec14[0] = 2.0f * (fRec14[1] + fTemp16 * fTemp17) - fRec14[1];
			float fRec15 = fTemp17;
			output0[i0] = FAUSTFLOAT(fSlow7 * (fRec15 + fRec11 + fRec4) * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fSlow3 * (fConst2 - fRec1[0]) + 1.0f, 0.35f)) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fVec1[1] = fVec1[0];
			fRec5[1] = fRec5[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			iRec12[1] = iRec12[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
		}
	}
};
dsp* makeFpp_voxlead()    { return new Fpp_voxlead(); }

class Fpp_tropical : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	float fConst2;
	int iRec4[2];
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst3;
	int iRec5[2];
	int iRec6[2];
	float fConst4;
	float fRec7[2];
	FAUSTFLOAT fHslider2;
	float fConst5;
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider3;
	float fRec10[2];
	FAUSTFLOAT fHslider4;
 public:
	Fpp_tropical() {}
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
		fConst1 = std::exp(-(11.111111f / fConst0));
		fConst2 = 6.2831855f / fConst0;
		fConst3 = 4.0f / fConst0;
		fConst4 = std::exp(-(25.0f / fConst0));
		fConst5 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fHslider3 = FAUSTFLOAT(0.4f);
		fHslider4 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec4[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec5[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec6[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec7[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec8[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec9[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec10[l11] = 0.0f;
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
	virtual Fpp_tropical* clone() {
		return new Fpp_tropical();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Knock", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00195f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Breath", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.004f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * fSlow1, 1.5676547f)));
		float fSlow3 = -0.05f - fSlow2;
		float fSlow4 = fSlow2 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 * (fSlow2 + 0.05f) + 1.0f));
		float fSlow5 = float(fHslider1);
		float fSlow6 = fConst3 * fSlow1;
		float fSlow7 = 1.0737418e+09f * (fSlow6 - std::rint(fSlow6));
		float fSlow8 = std::floor(fSlow7);
		int iSlow9 = int(16777216.0f * (fSlow7 - fSlow8));
		int iSlow10 = int(fSlow8);
		float fSlow11 = 0.25f * float(fHslider2);
		float fSlow12 = fConst5 * fSlow1;
		float fSlow13 = 1.0737418e+09f * (fSlow12 - std::rint(fSlow12));
		float fSlow14 = std::floor(fSlow13);
		int iSlow15 = int(16777216.0f * (fSlow13 - fSlow14));
		int iSlow16 = int(fSlow14);
		float fSlow17 = float(fHslider3);
		int iSlow18 = std::fabs(fSlow17) < 1.1920929e-07f;
		float fSlow19 = ((iSlow18) ? 0.0f : std::exp(-(fConst5 / ((iSlow18) ? 1.0f : fSlow17))));
		float fSlow20 = 0.85f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec1[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? 0.0f : fConst1);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			iRec4[0] = 1103515245 * iRec4[1] + 12345;
			float fTemp3 = fRec1[1] + fSlow4 * (4.656613e-10f * float(iRec4[0]) + fSlow3 * fRec1[1] - fRec2[1]);
			fRec1[0] = 2.0f * fTemp3 - fRec1[1];
			fRec2[0] = 2.0f * (fRec2[1] + fSlow2 * fTemp3) - fRec2[1];
			float fRec3 = fTemp3;
			int iTemp4 = 1 - iVec0[1];
			int iTemp5 = iSlow9 + iRec6[1];
			iRec5[0] = ((iTemp4) ? 0 : (iSlow10 + iRec5[1] + (iTemp5 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp4) ? 0 : iTemp5 & 16777215);
			float fTemp6 = 5.9604645e-08f * float(iRec5[0] >> 6);
			float fTemp7 = ((fTemp1 > fRec7[1]) ? 0.0f : fConst4);
			fRec7[0] = fTemp1 * (1.0f - fTemp7) + fRec7[1] * fTemp7;
			int iTemp8 = iSlow15 + iRec9[1];
			iRec8[0] = ((iTemp4) ? 0 : (iSlow16 + iRec8[1] + (iTemp8 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp4) ? 0 : iTemp8 & 16777215);
			float fTemp9 = 5.9604645e-08f * float(iRec8[0] >> 6) + fSlow11 * fRec7[0] * std::sin(6.2831855f * (fTemp6 - std::floor(fTemp6)));
			float fTemp10 = ((fTemp1 > fRec10[1]) ? 0.0f : fSlow19);
			fRec10[0] = fTemp1 * (1.0f - fTemp10) + fRec10[1] * fTemp10;
			output0[i0] = FAUSTFLOAT(fSlow20 * (fRec10[0] * std::sin(6.2831855f * (fTemp9 - std::floor(fTemp9))) + fSlow5 * fRec3 * fRec0[0]));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			fRec0[1] = fRec0[0];
			iRec4[1] = iRec4[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			fRec7[1] = fRec7[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fRec10[1] = fRec10[0];
		}
	}
};
dsp* makeFpp_tropical()    { return new Fpp_tropical(); }

class Fpp_stringstabSIG0 {
  private:
	int iVec2[2];
	int iRec12[2];
  public:
	int getNumInputsFpp_stringstabSIG0() {
		return 0;
	}
	int getNumOutputsFpp_stringstabSIG0() {
		return 1;
	}
	void instanceInitFpp_stringstabSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec12[l5] = 0;
		}
	}
	void fillFpp_stringstabSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec12[0] = (iVec2[1] + iRec12[1]) % 65536;
			table[i1] = std::cos(9.58738e-05f * float(iRec12[0]));
			iVec2[1] = iVec2[0];
			iRec12[1] = iRec12[0];
		}
	}
};
static Fpp_stringstabSIG0* newFpp_stringstabSIG0() { return (Fpp_stringstabSIG0*)new Fpp_stringstabSIG0(); }
static void deleteFpp_stringstabSIG0(Fpp_stringstabSIG0* dsp) { delete dsp; }
class Fpp_stringstabSIG1 {
  private:
	int iVec3[2];
	int iRec15[2];
  public:
	int getNumInputsFpp_stringstabSIG1() {
		return 0;
	}
	int getNumOutputsFpp_stringstabSIG1() {
		return 1;
	}
	void instanceInitFpp_stringstabSIG1(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec3[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec15[l9] = 0;
		}
	}
	void fillFpp_stringstabSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec3[0] = 1;
			iRec15[0] = (iVec3[1] + iRec15[1]) % 65536;
			table[i2] = std::sin(9.58738e-05f * float(iRec15[0]));
			iVec3[1] = iVec3[0];
			iRec15[1] = iRec15[0];
		}
	}
};
static Fpp_stringstabSIG1* newFpp_stringstabSIG1() { return (Fpp_stringstabSIG1*)new Fpp_stringstabSIG1(); }
static void deleteFpp_stringstabSIG1(Fpp_stringstabSIG1* dsp) { delete dsp; }
static float ftbl0Fpp_stringstabSIG0[65536];
static float ftbl1Fpp_stringstabSIG1[65536];
class Fpp_stringstab : public dsp {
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
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst6;
	float fConst9;
	float fConst10;
	int iConst14;
	int iConst15;
	int iRec13[2];
	int iRec14[2];
	float fConst16;
	float fRec16[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst17;
	int iRec9[2];
	int iRec10[2];
	int iConst21;
	int iConst22;
	int iRec20[2];
	int iRec21[2];
	int iRec17[2];
	int iRec18[2];
	int iConst26;
	int iConst27;
	int iRec25[2];
	int iRec26[2];
	int iRec22[2];
	int iRec23[2];
	int iConst31;
	int iConst32;
	int iRec30[2];
	int iRec31[2];
	int iRec27[2];
	int iRec28[2];
	int iConst36;
	int iConst37;
	int iRec35[2];
	int iRec36[2];
	int iRec32[2];
	int iRec33[2];
	int iConst41;
	int iConst42;
	int iRec40[2];
	int iRec41[2];
	int iRec37[2];
	int iRec38[2];
	float fConst43;
	float fRec7[2];
	float fConst44;
	float fConst45;
	float fRec4[2];
	float fRec5[2];
	float fConst46;
	FAUSTFLOAT fHslider4;
	float fConst47;
	float fRec2[2];
	FAUSTFLOAT fHslider5;
 public:
	Fpp_stringstab() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fpp_stringstabSIG0* sig0 = newFpp_stringstabSIG0();
		sig0->instanceInitFpp_stringstabSIG0(sample_rate);
		sig0->fillFpp_stringstabSIG0(65536, ftbl0Fpp_stringstabSIG0);
		Fpp_stringstabSIG1* sig1 = newFpp_stringstabSIG1();
		sig1->instanceInitFpp_stringstabSIG1(sample_rate);
		sig1->fillFpp_stringstabSIG1(65536, ftbl1Fpp_stringstabSIG1);
		deleteFpp_stringstabSIG0(sig0);
		deleteFpp_stringstabSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.12f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.025f * fConst0);
		fConst3 = 1.0f / fConst2;
		float fConst4 = std::max<float>(0.001f, std::min<float>(1.1e+03f, 0.499f * fConst0)) / fConst0;
		float fConst5 = fConst0 * std::sin(6.2831855f * fConst4);
		fConst6 = 5026.5483f / fConst5;
		float fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst4, 1.5676547f)));
		float fConst8 = std::max<float>(std::fabs(fConst6), 1.0f);
		fConst9 = fConst8 * fConst7;
		fConst10 = 1.0f / fConst8;
		float fConst11 = 7.0f / fConst0;
		float fConst12 = 1.0737418e+09f * (fConst11 - std::rint(fConst11));
		float fConst13 = std::floor(fConst12);
		iConst14 = int(16777216.0f * (fConst12 - fConst13));
		iConst15 = int(fConst13);
		fConst16 = std::exp(-(2e+01f / fConst0));
		fConst17 = 1.0f / fConst0;
		float fConst18 = 6.6f / fConst0;
		float fConst19 = 1.0737418e+09f * (fConst18 - std::rint(fConst18));
		float fConst20 = std::floor(fConst19);
		iConst21 = int(16777216.0f * (fConst19 - fConst20));
		iConst22 = int(fConst20);
		float fConst23 = 6.2f / fConst0;
		float fConst24 = 1.0737418e+09f * (fConst23 - std::rint(fConst23));
		float fConst25 = std::floor(fConst24);
		iConst26 = int(16777216.0f * (fConst24 - fConst25));
		iConst27 = int(fConst25);
		float fConst28 = 5.8f / fConst0;
		float fConst29 = 1.0737418e+09f * (fConst28 - std::rint(fConst28));
		float fConst30 = std::floor(fConst29);
		iConst31 = int(16777216.0f * (fConst29 - fConst30));
		iConst32 = int(fConst30);
		float fConst33 = 5.4f / fConst0;
		float fConst34 = 1.0737418e+09f * (fConst33 - std::rint(fConst33));
		float fConst35 = std::floor(fConst34);
		iConst36 = int(16777216.0f * (fConst34 - fConst35));
		iConst37 = int(fConst35);
		float fConst38 = 5.0f / fConst0;
		float fConst39 = 1.0737418e+09f * (fConst38 - std::rint(fConst38));
		float fConst40 = std::floor(fConst39);
		iConst41 = int(16777216.0f * (fConst39 - fConst40));
		iConst42 = int(fConst40);
		fConst43 = 2.5132742f / fConst0;
		fConst44 = std::min<float>(3.4028235e+38f, 1.0f / (fConst7 * (fConst6 + fConst7) + 1.0f));
		fConst45 = fConst9 * fConst44;
		fConst46 = 7966.542f / fConst5;
		fConst47 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.35f);
		fHslider1 = FAUSTFLOAT(0.25f);
		fHslider2 = FAUSTFLOAT(0.02f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(7e+03f);
		fHslider5 = FAUSTFLOAT(0.8f);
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
			iRec13[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec14[l7] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec16[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec9[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec10[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec20[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec21[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec17[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec18[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec25[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec26[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec22[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec23[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec30[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iRec31[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			iRec27[l23] = 0;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			iRec28[l24] = 0;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec35[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec36[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			iRec32[l27] = 0;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			iRec33[l28] = 0;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			iRec40[l29] = 0;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			iRec41[l30] = 0;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			iRec37[l31] = 0;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			iRec38[l32] = 0;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec7[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec4[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec5[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec2[l36] = 0.0f;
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
	virtual Fpp_stringstab* clone() {
		return new Fpp_stringstab();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Slide", &fHslider2, FAUSTFLOAT(0.02f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0002f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider4, FAUSTFLOAT(7e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(13.0f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider0, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.05f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00295f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Hold", &fHslider1, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = float(fHslider1);
		float fSlow4 = (1.0f - fSlow3) / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow5 = float(fHslider2);
		float fSlow6 = float(fHslider3);
		float fSlow7 = std::tan(std::max<float>(0.0f, std::min<float>(fConst43 * fSlow6, 1.5676547f)));
		float fSlow8 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow7 + 1.0f));
		float fSlow9 = 2.0f * fSlow7 * fSlow8;
		float fSlow10 = std::tan(std::max<float>(0.0f, std::min<float>(fConst47 * float(fHslider4), 1.5676547f)));
		float fSlow11 = fSlow10 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow10 + 1.0f));
		float fSlow12 = 2.0f * fSlow11;
		float fSlow13 = 1.2f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iConst14 + iRec14[1];
			iRec13[0] = ((iTemp0) ? 0 : (iConst15 + iRec13[1] + (iTemp1 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec13[0] >> 6)), 65535));
			float fTemp3 = fSlow0 - fVec1[1];
			float fTemp4 = fTemp3 * float(fTemp3 > 0.0f);
			float fTemp5 = ((fTemp4 > fRec16[1]) ? 0.0f : fConst16);
			fRec16[0] = fTemp4 * (1.0f - fTemp5) + fRec16[1] * fTemp5;
			float fTemp6 = 1.0f - fSlow5 * fRec16[0];
			float fTemp7 = std::fabs(fSlow6 * fTemp6 * (0.003f * (0.2836622f * ftbl1Fpp_stringstabSIG1[iTemp2] - 0.9589243f * ftbl0Fpp_stringstabSIG0[iTemp2]) + 1.0f));
			float fTemp8 = fConst17 * fTemp7;
			float fTemp9 = 1.0737418e+09f * (fTemp8 - std::floor(fTemp8));
			float fTemp10 = std::floor(fTemp9);
			int iTemp11 = iRec10[1] + int(16777216.0f * (fTemp9 - fTemp10));
			int iTemp12 = iRec9[1] + int(fTemp10) + (iTemp11 >> 24);
			iRec9[0] = iTemp12 & 1073741823;
			iRec10[0] = iTemp11 & 16777215;
			int iRec11 = iTemp12;
			float fTemp13 = float(iRec11 & 1073741823);
			int iTemp14 = iConst21 + iRec21[1];
			iRec20[0] = ((iTemp0) ? 0 : (iConst22 + iRec20[1] + (iTemp14 >> 24)) & 1073741823);
			iRec21[0] = ((iTemp0) ? 0 : iTemp14 & 16777215);
			int iTemp15 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec20[0] >> 6)), 65535));
			float fTemp16 = std::fabs(fSlow6 * fTemp6 * (1.0f - 0.003f * (0.6536436f * ftbl1Fpp_stringstabSIG1[iTemp15] + 0.7568025f * ftbl0Fpp_stringstabSIG0[iTemp15])));
			float fTemp17 = fConst17 * fTemp16;
			float fTemp18 = 1.0737418e+09f * (fTemp17 - std::floor(fTemp17));
			float fTemp19 = std::floor(fTemp18);
			int iTemp20 = iRec18[1] + int(16777216.0f * (fTemp18 - fTemp19));
			int iTemp21 = iRec17[1] + int(fTemp19) + (iTemp20 >> 24);
			iRec17[0] = iTemp21 & 1073741823;
			iRec18[0] = iTemp20 & 16777215;
			int iRec19 = iTemp21;
			float fTemp22 = float(iRec19 & 1073741823);
			int iTemp23 = iConst26 + iRec26[1];
			iRec25[0] = ((iTemp0) ? 0 : (iConst27 + iRec25[1] + (iTemp23 >> 24)) & 1073741823);
			iRec26[0] = ((iTemp0) ? 0 : iTemp23 & 16777215);
			int iTemp24 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec25[0] >> 6)), 65535));
			float fTemp25 = std::fabs(fSlow6 * fTemp6 * (0.003f * (0.14112f * ftbl0Fpp_stringstabSIG0[iTemp24] - 0.9899925f * ftbl1Fpp_stringstabSIG1[iTemp24]) + 1.0f));
			float fTemp26 = fConst17 * fTemp25;
			float fTemp27 = 1.0737418e+09f * (fTemp26 - std::floor(fTemp26));
			float fTemp28 = std::floor(fTemp27);
			int iTemp29 = iRec23[1] + int(16777216.0f * (fTemp27 - fTemp28));
			int iTemp30 = iRec22[1] + int(fTemp28) + (iTemp29 >> 24);
			iRec22[0] = iTemp30 & 1073741823;
			iRec23[0] = iTemp29 & 16777215;
			int iRec24 = iTemp30;
			float fTemp31 = float(iRec24 & 1073741823);
			int iTemp32 = iConst31 + iRec31[1];
			iRec30[0] = ((iTemp0) ? 0 : (iConst32 + iRec30[1] + (iTemp32 >> 24)) & 1073741823);
			iRec31[0] = ((iTemp0) ? 0 : iTemp32 & 16777215);
			int iTemp33 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec30[0] >> 6)), 65535));
			float fTemp34 = std::fabs(fSlow6 * fTemp6 * (0.003f * (0.9092974f * ftbl0Fpp_stringstabSIG0[iTemp33] - 0.41614684f * ftbl1Fpp_stringstabSIG1[iTemp33]) + 1.0f));
			float fTemp35 = fConst17 * fTemp34;
			float fTemp36 = 1.0737418e+09f * (fTemp35 - std::floor(fTemp35));
			float fTemp37 = std::floor(fTemp36);
			int iTemp38 = iRec28[1] + int(16777216.0f * (fTemp36 - fTemp37));
			int iTemp39 = iRec27[1] + int(fTemp37) + (iTemp38 >> 24);
			iRec27[0] = iTemp39 & 1073741823;
			iRec28[0] = iTemp38 & 16777215;
			int iRec29 = iTemp39;
			float fTemp40 = float(iRec29 & 1073741823);
			int iTemp41 = iConst36 + iRec36[1];
			iRec35[0] = ((iTemp0) ? 0 : (iConst37 + iRec35[1] + (iTemp41 >> 24)) & 1073741823);
			iRec36[0] = ((iTemp0) ? 0 : iTemp41 & 16777215);
			int iTemp42 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec35[0] >> 6)), 65535));
			float fTemp43 = std::fabs(fSlow6 * fTemp6 * (0.003f * (0.5403023f * ftbl1Fpp_stringstabSIG1[iTemp42] + 0.84147096f * ftbl0Fpp_stringstabSIG0[iTemp42]) + 1.0f));
			float fTemp44 = fConst17 * fTemp43;
			float fTemp45 = 1.0737418e+09f * (fTemp44 - std::floor(fTemp44));
			float fTemp46 = std::floor(fTemp45);
			int iTemp47 = iRec33[1] + int(16777216.0f * (fTemp45 - fTemp46));
			int iTemp48 = iRec32[1] + int(fTemp46) + (iTemp47 >> 24);
			iRec32[0] = iTemp48 & 1073741823;
			iRec33[0] = iTemp47 & 16777215;
			int iRec34 = iTemp48;
			float fTemp49 = float(iRec34 & 1073741823);
			int iTemp50 = iConst41 + iRec41[1];
			iRec40[0] = ((iTemp0) ? 0 : (iConst42 + iRec40[1] + (iTemp50 >> 24)) & 1073741823);
			iRec41[0] = ((iTemp0) ? 0 : iTemp50 & 16777215);
			float fTemp51 = std::fabs(fSlow6 * fTemp6 * (0.003f * ftbl1Fpp_stringstabSIG1[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec40[0] >> 6)), 65535))] + 1.0f));
			float fTemp52 = fConst17 * fTemp51;
			float fTemp53 = 1.0737418e+09f * (fTemp52 - std::floor(fTemp52));
			float fTemp54 = std::floor(fTemp53);
			int iTemp55 = iRec38[1] + int(16777216.0f * (fTemp53 - fTemp54));
			int iTemp56 = iRec37[1] + int(fTemp54) + (iTemp55 >> 24);
			iRec37[0] = iTemp56 & 1073741823;
			iRec38[0] = iTemp55 & 16777215;
			int iRec39 = iTemp56;
			float fTemp57 = float(iRec39 & 1073741823);
			float fTemp58 = 0.22f * (fConst17 * (fTemp7 + fTemp25 + fTemp51 + fTemp43 + fTemp34 + fTemp16) + 2.0f * (1.0f - (((iRec39 > 1073741823) ? 9.313226e-10f * fTemp57 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp51)) + 1.0f : 9.313226e-10f * fTemp57) + ((iRec34 > 1073741823) ? 9.313226e-10f * fTemp49 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp43)) + 1.0f : 9.313226e-10f * fTemp49)) + (1.0f - (((iRec29 > 1073741823) ? 9.313226e-10f * fTemp40 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp34)) + 1.0f : 9.313226e-10f * fTemp40) + ((iRec24 > 1073741823) ? 9.313226e-10f * fTemp31 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp25)) + 1.0f : 9.313226e-10f * fTemp31))) + (1.0f - (((iRec19 > 1073741823) ? 9.313226e-10f * fTemp22 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp16)) + 1.0f : 9.313226e-10f * fTemp22) + ((iRec11 > 1073741823) ? 9.313226e-10f * fTemp13 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp7)) + 1.0f : 9.313226e-10f * fTemp13))))) + fRec7[1];
			fRec7[0] = fRec7[1] - fSlow9 * fTemp58;
			float fRec8 = -(fSlow8 * fTemp58);
			float fTemp59 = fRec8 - fConst10 * (fConst10 * (fConst9 * fRec4[1] + fRec5[1]) + fConst6 * fRec4[1]);
			float fTemp60 = fRec4[1] + fConst45 * fTemp59;
			fRec4[0] = 2.0f * fTemp60 - fRec4[1];
			float fTemp61 = fRec5[1] + fConst9 * fTemp60;
			fRec5[0] = 2.0f * fTemp61 - fRec5[1];
			float fRec6 = fConst44 * fTemp59 + fConst10 * (fConst10 * fTemp61 + fConst46 * fTemp60);
			float fTemp62 = fRec6 - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow12 * fTemp62;
			float fRec3 = fRec2[1] + fSlow11 * fTemp62;
			output0[i0] = FAUSTFLOAT(fSlow13 * fRec3 * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fSlow4 * (fConst2 - fRec1[0]) + 1.0f, fSlow3)) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			fRec16[1] = fRec16[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			iRec20[1] = iRec20[0];
			iRec21[1] = iRec21[0];
			iRec17[1] = iRec17[0];
			iRec18[1] = iRec18[0];
			iRec25[1] = iRec25[0];
			iRec26[1] = iRec26[0];
			iRec22[1] = iRec22[0];
			iRec23[1] = iRec23[0];
			iRec30[1] = iRec30[0];
			iRec31[1] = iRec31[0];
			iRec27[1] = iRec27[0];
			iRec28[1] = iRec28[0];
			iRec35[1] = iRec35[0];
			iRec36[1] = iRec36[0];
			iRec32[1] = iRec32[0];
			iRec33[1] = iRec33[0];
			iRec40[1] = iRec40[0];
			iRec41[1] = iRec41[0];
			iRec37[1] = iRec37[0];
			iRec38[1] = iRec38[0];
			fRec7[1] = fRec7[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFpp_stringstab()    { return new Fpp_stringstab(); }

static float Fpp_celestpad_faustpower2_f(float value) {
	return value * value;
}
class Fpp_celestpad : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst1;
	int iRec3[2];
	int iRec4[2];
	float fVec2[2];
	float fConst2;
	int IOTA0;
	float fVec3[4096];
	float fConst3;
	float fConst4;
	float fRec2[2];
	int iRec6[2];
	int iRec7[2];
	float fVec4[2];
	float fVec5[4096];
	float fRec5[2];
	float fConst5;
	float fConst6;
	int iRec8[2];
	int iRec9[2];
	float fConst7;
	float fRec10[2];
	float fConst8;
	int iRec11[2];
	int iRec12[2];
	FAUSTFLOAT fHslider3;
	float fRec13[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
 public:
	Fpp_celestpad() {}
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
		fConst1 = 1.0f / fConst0;
		fConst2 = 0.25f * fConst0;
		fConst3 = 0.5f * fConst0;
		fConst4 = 1.0f - 48.0f / fConst0;
		fConst5 = 0.35f / fConst0;
		fConst6 = 7.0f / fConst0;
		fConst7 = std::exp(-(5.0f / fConst0));
		fConst8 = 2.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.9f);
		fHslider4 = FAUSTFLOAT(0.5f);
		fHslider5 = FAUSTFLOAT(0.8f);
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
			iRec3[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec4[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec2[l6] = 0.0f;
		}
		IOTA0 = 0;
		for (int l7 = 0; l7 < 4096; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec6[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec7[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec4[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 4096; l12 = l12 + 1) {
			fVec5[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec5[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec8[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec9[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec10[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec11[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec12[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec13[l19] = 0.0f;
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
	virtual Fpp_celestpad* clone() {
		return new Fpp_celestpad();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Bell ring", &fHslider3, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.1f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0039f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->addHorizontalSlider("Bell", &fHslider4, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Pad attack", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.01f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00399f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.05f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00595f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow3 = float(fSlow0 > 0.0f);
		float fSlow4 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider1));
		float fSlow5 = float(fHslider2);
		float fSlow6 = std::max<float>(1.004f * fSlow5, 23.44895f);
		float fSlow7 = std::max<float>(2e+01f, std::fabs(fSlow6));
		float fSlow8 = fConst1 * fSlow7;
		float fSlow9 = 1.0737418e+09f * (fSlow8 - std::rint(fSlow8));
		float fSlow10 = std::floor(fSlow9);
		int iSlow11 = int(16777216.0f * (fSlow9 - fSlow10));
		int iSlow12 = int(fSlow10);
		float fSlow13 = fConst2 / fSlow7;
		float fSlow14 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst3 / fSlow6));
		int iSlow15 = int(fSlow14);
		int iSlow16 = iSlow15 + 1;
		float fSlow17 = std::floor(fSlow14);
		float fSlow18 = fSlow14 - fSlow17;
		float fSlow19 = fSlow17 + (1.0f - fSlow14);
		float fSlow20 = std::max<float>(fSlow5, 23.44895f);
		float fSlow21 = std::max<float>(2e+01f, std::fabs(fSlow20));
		float fSlow22 = fConst1 * fSlow21;
		float fSlow23 = 1.0737418e+09f * (fSlow22 - std::rint(fSlow22));
		float fSlow24 = std::floor(fSlow23);
		int iSlow25 = int(16777216.0f * (fSlow23 - fSlow24));
		int iSlow26 = int(fSlow24);
		float fSlow27 = fConst2 / fSlow21;
		float fSlow28 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst3 / fSlow20));
		int iSlow29 = int(fSlow28);
		int iSlow30 = iSlow29 + 1;
		float fSlow31 = std::floor(fSlow28);
		float fSlow32 = fSlow28 - fSlow31;
		float fSlow33 = fSlow31 + (1.0f - fSlow28);
		float fSlow34 = fConst5 * fSlow5;
		float fSlow35 = fConst6 * fSlow5;
		float fSlow36 = 1.0737418e+09f * (fSlow35 - std::rint(fSlow35));
		float fSlow37 = std::floor(fSlow36);
		int iSlow38 = int(16777216.0f * (fSlow36 - fSlow37));
		int iSlow39 = int(fSlow37);
		float fSlow40 = fConst8 * fSlow5;
		float fSlow41 = 1.0737418e+09f * (fSlow40 - std::rint(fSlow40));
		float fSlow42 = std::floor(fSlow41);
		int iSlow43 = int(16777216.0f * (fSlow41 - fSlow42));
		int iSlow44 = int(fSlow42);
		float fSlow45 = float(fHslider3);
		int iSlow46 = std::fabs(fSlow45) < 1.1920929e-07f;
		float fSlow47 = ((iSlow46) ? 0.0f : std::exp(-(fConst1 / ((iSlow46) ? 1.0f : fSlow45))));
		float fSlow48 = float(fHslider4);
		float fSlow49 = float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow11 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow12 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = Fpp_celestpad_faustpower2_f(1.1920929e-07f * float(iRec3[0] >> 6) + -1.0f);
			fVec2[0] = fTemp2;
			float fTemp3 = float(iVec0[1]);
			float fTemp4 = fSlow13 * fTemp3 * (fTemp2 - fVec2[1]);
			fVec3[IOTA0 & 4095] = fTemp4;
			fRec2[0] = fConst4 * fRec2[1] + fTemp4 - (fSlow19 * fVec3[(IOTA0 - iSlow15) & 4095] + fSlow18 * fVec3[(IOTA0 - iSlow16) & 4095]);
			int iTemp5 = iSlow25 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow26 + iRec6[1] + (iTemp5 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp5 & 16777215);
			float fTemp6 = Fpp_celestpad_faustpower2_f(1.1920929e-07f * float(iRec6[0] >> 6) + -1.0f);
			fVec4[0] = fTemp6;
			float fTemp7 = fSlow27 * fTemp3 * (fTemp6 - fVec4[1]);
			fVec5[IOTA0 & 4095] = fTemp7;
			fRec5[0] = fConst4 * fRec5[1] + fTemp7 - (fSlow33 * fVec5[(IOTA0 - iSlow29) & 4095] + fSlow32 * fVec5[(IOTA0 - iSlow30) & 4095]);
			int iTemp8 = iSlow38 + iRec9[1];
			iRec8[0] = ((iTemp0) ? 0 : (iSlow39 + iRec8[1] + (iTemp8 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp0) ? 0 : iTemp8 & 16777215);
			float fTemp9 = 5.9604645e-08f * float(iRec8[0] >> 6);
			float fTemp10 = fSlow0 - fVec1[1];
			float fTemp11 = fTemp10 * float(fTemp10 > 0.0f);
			float fTemp12 = ((fTemp11 > fRec10[1]) ? 0.0f : fConst7);
			fRec10[0] = fTemp11 * (1.0f - fTemp12) + fRec10[1] * fTemp12;
			int iTemp13 = iSlow43 + iRec12[1];
			iRec11[0] = ((iTemp0) ? 0 : (iSlow44 + iRec11[1] + (iTemp13 >> 24)) & 1073741823);
			iRec12[0] = ((iTemp0) ? 0 : iTemp13 & 16777215);
			float fTemp14 = 5.9604645e-08f * float(iRec11[0] >> 6) + 0.2f * fRec10[0] * std::sin(6.2831855f * (fTemp9 - std::floor(fTemp9)));
			float fTemp15 = ((fTemp11 > fRec13[1]) ? 0.0f : fSlow47);
			fRec13[0] = fTemp11 * (1.0f - fTemp15) + fRec13[1] * fTemp15;
			output0[i0] = FAUSTFLOAT(fSlow49 * (fSlow48 * fRec13[0] * std::sin(6.2831855f * (fTemp14 - std::floor(fTemp14))) + fSlow34 * (4.0f * fRec5[0] + 4.016f * fRec2[0]) * std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], 1.0f) - fSlow2 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec2[1] = fVec2[0];
			IOTA0 = IOTA0 + 1;
			fRec2[1] = fRec2[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fVec4[1] = fVec4[0];
			fRec5[1] = fRec5[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fRec10[1] = fRec10[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			fRec13[1] = fRec13[0];
		}
	}
};
dsp* makeFpp_celestpad()    { return new Fpp_celestpad(); }

class Fr_glasshouseSIG0 {
  private:
	int iVec3[2];
	int iRec12[2];
  public:
	int getNumInputsFr_glasshouseSIG0() {
		return 0;
	}
	int getNumOutputsFr_glasshouseSIG0() {
		return 1;
	}
	void instanceInitFr_glasshouseSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec3[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec12[l5] = 0;
		}
	}
	void fillFr_glasshouseSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec3[0] = 1;
			iRec12[0] = (iVec3[1] + iRec12[1]) % 65536;
			table[i1] = std::cos(9.58738e-05f * float(iRec12[0]));
			iVec3[1] = iVec3[0];
			iRec12[1] = iRec12[0];
		}
	}
};
static Fr_glasshouseSIG0* newFr_glasshouseSIG0() { return (Fr_glasshouseSIG0*)new Fr_glasshouseSIG0(); }
static void deleteFr_glasshouseSIG0(Fr_glasshouseSIG0* dsp) { delete dsp; }
class Fr_glasshouseSIG1 {
  private:
	int iVec4[2];
	int iRec15[2];
  public:
	int getNumInputsFr_glasshouseSIG1() {
		return 0;
	}
	int getNumOutputsFr_glasshouseSIG1() {
		return 1;
	}
	void instanceInitFr_glasshouseSIG1(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec4[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec15[l9] = 0;
		}
	}
	void fillFr_glasshouseSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec4[0] = 1;
			iRec15[0] = (iVec4[1] + iRec15[1]) % 65536;
			table[i2] = std::sin(9.58738e-05f * float(iRec15[0]));
			iVec4[1] = iVec4[0];
			iRec15[1] = iRec15[0];
		}
	}
};
static Fr_glasshouseSIG1* newFr_glasshouseSIG1() { return (Fr_glasshouseSIG1*)new Fr_glasshouseSIG1(); }
static void deleteFr_glasshouseSIG1(Fr_glasshouseSIG1* dsp) { delete dsp; }
static float ftbl0Fr_glasshouseSIG0[65536];
static float ftbl1Fr_glasshouseSIG1[65536];
class Fr_glasshouse : public dsp {
 private:
	int iVec0[2];
	int IOTA0;
	float fVec1[512];
	int fSampleRate;
	int iConst3;
	float fConst5;
	int iConst6;
	float fConst7;
	float fRec10[2];
	float fVec2[16384];
	int iConst11;
	int iConst12;
	int iRec13[2];
	int iRec14[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst13;
	FAUSTFLOAT fHslider2;
	float fConst14;
	float fRec8[2];
	FAUSTFLOAT fHslider3;
	float fVec5[1024];
	int iConst17;
	float fConst19;
	int iConst20;
	float fConst21;
	float fRec18[2];
	float fVec6[16384];
	int iConst25;
	int iConst26;
	int iRec20[2];
	int iRec21[2];
	float fConst27;
	float fRec16[2];
	float fVec7[1024];
	int iConst30;
	float fConst32;
	int iConst33;
	float fConst34;
	float fRec24[2];
	float fVec8[32768];
	int iConst38;
	int iConst39;
	int iRec26[2];
	int iRec27[2];
	float fConst40;
	float fRec22[2];
	float fVec9[256];
	int iConst43;
	float fConst45;
	int iConst46;
	float fConst47;
	float fRec30[2];
	float fVec10[16384];
	int iConst51;
	int iConst52;
	int iRec32[2];
	int iRec33[2];
	float fConst53;
	float fRec28[2];
	float fVec11[2048];
	int iConst56;
	float fConst58;
	int iConst59;
	float fConst60;
	float fRec36[2];
	float fVec12[32768];
	int iConst64;
	int iConst65;
	int iRec38[2];
	int iRec39[2];
	float fConst66;
	float fRec34[2];
	float fVec13[2048];
	int iConst69;
	float fConst71;
	int iConst72;
	float fConst73;
	float fRec42[2];
	float fVec14[32768];
	int iConst77;
	int iConst78;
	int iRec44[2];
	int iRec45[2];
	float fConst79;
	float fRec40[2];
	float fVec15[1024];
	int iConst82;
	float fConst84;
	int iConst85;
	float fConst86;
	float fRec48[2];
	float fVec16[32768];
	int iConst90;
	int iConst91;
	int iRec50[2];
	int iRec51[2];
	float fConst92;
	float fRec46[2];
	float fVec17[2048];
	int iConst95;
	float fConst97;
	int iConst98;
	float fConst99;
	float fRec54[2];
	float fVec18[65536];
	int iConst103;
	int iConst104;
	int iRec56[2];
	int iRec57[2];
	float fConst105;
	float fRec52[2];
	float fRec0[2];
	float fRec1[2];
	float fRec2[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	FAUSTFLOAT fHslider4;
 public:
	Fr_glasshouse() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fr_glasshouseSIG0* sig0 = newFr_glasshouseSIG0();
		sig0->instanceInitFr_glasshouseSIG0(sample_rate);
		sig0->fillFr_glasshouseSIG0(65536, ftbl0Fr_glasshouseSIG0);
		Fr_glasshouseSIG1* sig1 = newFr_glasshouseSIG1();
		sig1->instanceInitFr_glasshouseSIG1(sample_rate);
		sig1->fillFr_glasshouseSIG1(65536, ftbl1Fr_glasshouseSIG1);
		deleteFr_glasshouseSIG0(sig0);
		deleteFr_glasshouseSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = std::max<float>(0.0f, 0.0018333333f * fConst0 + -1.0f);
		int iConst2 = int(std::min<float>(4097.0f, fConst1));
		iConst3 = std::min<int>(4097, std::max<int>(0, iConst2 + 1));
		float fConst4 = std::floor(fConst1);
		fConst5 = fConst1 - fConst4;
		iConst6 = std::min<int>(4097, std::max<int>(0, iConst2));
		fConst7 = fConst4 + (1.0f - fConst1);
		float fConst8 = 0.749f / fConst0;
		float fConst9 = 1.0737418e+09f * (fConst8 - std::rint(fConst8));
		float fConst10 = std::floor(fConst9);
		iConst11 = int(16777216.0f * (fConst9 - fConst10));
		iConst12 = int(fConst10);
		fConst13 = 0.022761313f * fConst0;
		fConst14 = 3.1415927f / fConst0;
		float fConst15 = std::max<float>(0.0f, 0.0028125f * fConst0 + -1.0f);
		int iConst16 = int(std::min<float>(4097.0f, fConst15));
		iConst17 = std::min<int>(4097, std::max<int>(0, iConst16 + 1));
		float fConst18 = std::floor(fConst15);
		fConst19 = fConst15 - fConst18;
		iConst20 = std::min<int>(4097, std::max<int>(0, iConst16));
		fConst21 = fConst18 + (1.0f - fConst15);
		float fConst22 = 0.798f / fConst0;
		float fConst23 = 1.0737418e+09f * (fConst22 - std::rint(fConst22));
		float fConst24 = std::floor(fConst23);
		iConst25 = int(16777216.0f * (fConst23 - fConst24));
		iConst26 = int(fConst24);
		fConst27 = 0.026331104f * fConst0;
		float fConst28 = std::max<float>(0.0f, 0.0047708335f * fConst0 + -1.0f);
		int iConst29 = int(std::min<float>(4097.0f, fConst28));
		iConst30 = std::min<int>(4097, std::max<int>(0, iConst29 + 1));
		float fConst31 = std::floor(fConst28);
		fConst32 = fConst28 - fConst31;
		iConst33 = std::min<int>(4097, std::max<int>(0, iConst29));
		fConst34 = fConst31 + (1.0f - fConst28);
		float fConst35 = 0.896f / fConst0;
		float fConst36 = 1.0737418e+09f * (fConst35 - std::rint(fConst35));
		float fConst37 = std::floor(fConst36);
		iConst38 = int(16777216.0f * (fConst36 - fConst37));
		iConst39 = int(fConst37);
		fConst40 = 0.03629805f * fConst0;
		float fConst41 = std::max<float>(0.0f, 0.0008541667f * fConst0 + -1.0f);
		int iConst42 = int(std::min<float>(4097.0f, fConst41));
		iConst43 = std::min<int>(4097, std::max<int>(0, iConst42 + 1));
		float fConst44 = std::floor(fConst41);
		fConst45 = fConst41 - fConst44;
		iConst46 = std::min<int>(4097, std::max<int>(0, iConst42));
		fConst47 = fConst44 + (1.0f - fConst41);
		float fConst48 = 0.7f / fConst0;
		float fConst49 = 1.0737418e+09f * (fConst48 - std::rint(fConst48));
		float fConst50 = std::floor(fConst49);
		iConst51 = int(16777216.0f * (fConst49 - fConst50));
		iConst52 = int(fConst50);
		fConst53 = 0.0191f * fConst0;
		float fConst54 = std::max<float>(0.0f, 0.0067291665f * fConst0 + -1.0f);
		int iConst55 = int(std::min<float>(4097.0f, fConst54));
		iConst56 = std::min<int>(4097, std::max<int>(0, iConst55 + 1));
		float fConst57 = std::floor(fConst54);
		fConst58 = fConst54 - fConst57;
		iConst59 = std::min<int>(4097, std::max<int>(0, iConst55));
		fConst60 = fConst57 + (1.0f - fConst54);
		float fConst61 = 0.994f / fConst0;
		float fConst62 = 1.0737418e+09f * (fConst61 - std::rint(fConst61));
		float fConst63 = std::floor(fConst62);
		iConst64 = int(16777216.0f * (fConst62 - fConst63));
		iConst65 = int(fConst63);
		fConst66 = 0.050035283f * fConst0;
		float fConst67 = std::max<float>(0.0f, 0.00575f * fConst0 + -1.0f);
		int iConst68 = int(std::min<float>(4097.0f, fConst67));
		iConst69 = std::min<int>(4097, std::max<int>(0, iConst68 + 1));
		float fConst70 = std::floor(fConst67);
		fConst71 = fConst67 - fConst70;
		iConst72 = std::min<int>(4097, std::max<int>(0, iConst68));
		fConst73 = fConst70 + (1.0f - fConst67);
		float fConst74 = 0.945f / fConst0;
		float fConst75 = 1.0737418e+09f * (fConst74 - std::rint(fConst74));
		float fConst76 = std::floor(fConst75);
		iConst77 = int(16777216.0f * (fConst75 - fConst76));
		iConst78 = int(fConst76);
		fConst79 = 0.041988824f * fConst0;
		float fConst80 = std::max<float>(0.0f, 0.0037916666f * fConst0 + -1.0f);
		int iConst81 = int(std::min<float>(4097.0f, fConst80));
		iConst82 = std::min<int>(4097, std::max<int>(0, iConst81 + 1));
		float fConst83 = std::floor(fConst80);
		fConst84 = fConst80 - fConst83;
		iConst85 = std::min<int>(4097, std::max<int>(0, iConst81));
		fConst86 = fConst83 + (1.0f - fConst80);
		float fConst87 = 0.847f / fConst0;
		float fConst88 = 1.0737418e+09f * (fConst87 - std::rint(fConst87));
		float fConst89 = std::floor(fConst88);
		iConst90 = int(16777216.0f * (fConst88 - fConst89));
		iConst91 = int(fConst89);
		fConst92 = 0.031374544f * fConst0;
		float fConst93 = std::max<float>(0.0f, 0.0077083334f * fConst0 + -1.0f);
		int iConst94 = int(std::min<float>(4097.0f, fConst93));
		iConst95 = std::min<int>(4097, std::max<int>(0, iConst94 + 1));
		float fConst96 = std::floor(fConst93);
		fConst97 = fConst93 - fConst96;
		iConst98 = std::min<int>(4097, std::max<int>(0, iConst94));
		fConst99 = fConst96 + (1.0f - fConst93);
		float fConst100 = 1.043f / fConst0;
		float fConst101 = 1.0737418e+09f * (fConst100 - std::rint(fConst100));
		float fConst102 = std::floor(fConst101);
		iConst103 = int(16777216.0f * (fConst101 - fConst102));
		iConst104 = int(fConst102);
		fConst105 = 0.05788435f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(6.0f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(1.2e+04f);
		fHslider3 = FAUSTFLOAT(2.5f);
		fHslider4 = FAUSTFLOAT(0.35f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 512; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec10[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 16384; l3 = l3 + 1) {
			fVec2[l3] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec13[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec14[l7] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec8[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 1024; l11 = l11 + 1) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec18[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 16384; l13 = l13 + 1) {
			fVec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec20[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec21[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec16[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 1024; l17 = l17 + 1) {
			fVec7[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec24[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 32768; l19 = l19 + 1) {
			fVec8[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec26[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec27[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec22[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 256; l23 = l23 + 1) {
			fVec9[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec30[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 16384; l25 = l25 + 1) {
			fVec10[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec32[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			iRec33[l27] = 0;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec28[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2048; l29 = l29 + 1) {
			fVec11[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec36[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 32768; l31 = l31 + 1) {
			fVec12[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			iRec38[l32] = 0;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			iRec39[l33] = 0;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec34[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2048; l35 = l35 + 1) {
			fVec13[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec42[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 32768; l37 = l37 + 1) {
			fVec14[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			iRec44[l38] = 0;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			iRec45[l39] = 0;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec40[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 1024; l41 = l41 + 1) {
			fVec15[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec48[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 32768; l43 = l43 + 1) {
			fVec16[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			iRec50[l44] = 0;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			iRec51[l45] = 0;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec46[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2048; l47 = l47 + 1) {
			fVec17[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec54[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 65536; l49 = l49 + 1) {
			fVec18[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			iRec56[l50] = 0;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			iRec57[l51] = 0;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec52[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec0[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec1[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec2[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec3[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec4[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec5[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec6[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec7[l60] = 0.0f;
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
	virtual Fr_glasshouse* clone() {
		return new Fr_glasshouse();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider4, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider3, FAUSTFLOAT(2.5f), FAUSTFLOAT(0.3f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.0147f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Size", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0027f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Damping", &fHslider2, FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(16.5f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Motion", &fHslider0, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = fConst13 * fSlow1;
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst14 * float(fHslider2), 1.5676547f)));
		float fSlow4 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 + 1.0f));
		float fSlow5 = 2.0f * fSlow4;
		float fSlow6 = fSlow1 / float(fHslider3);
		float fSlow7 = std::pow(0.001f, 0.022761313f * fSlow6);
		float fSlow8 = fConst27 * fSlow1;
		float fSlow9 = std::pow(0.001f, 0.026331104f * fSlow6);
		float fSlow10 = fConst40 * fSlow1;
		float fSlow11 = std::pow(0.001f, 0.03629805f * fSlow6);
		float fSlow12 = fConst53 * fSlow1;
		float fSlow13 = std::pow(0.001f, 0.0191f * fSlow6);
		float fSlow14 = fConst66 * fSlow1;
		float fSlow15 = std::pow(0.001f, 0.050035283f * fSlow6);
		float fSlow16 = fConst79 * fSlow1;
		float fSlow17 = std::pow(0.001f, 0.041988824f * fSlow6);
		float fSlow18 = fConst92 * fSlow1;
		float fSlow19 = std::pow(0.001f, 0.031374544f * fSlow6);
		float fSlow20 = fConst105 * fSlow1;
		float fSlow21 = std::pow(0.001f, 0.05788435f * fSlow6);
		float fSlow22 = float(fHslider4);
		float fSlow23 = 1.0f - fSlow22;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = float(input1[i0]);
			float fTemp1 = fTemp0 - 0.6f * fRec10[1];
			fVec1[IOTA0 & 511] = fTemp1;
			fRec10[0] = fConst7 * fVec1[(IOTA0 - iConst6) & 511] + fConst5 * fVec1[(IOTA0 - iConst3) & 511];
			float fRec11 = 0.6f * fTemp1;
			float fTemp2 = fRec10[1] + fRec11 + fRec1[1];
			fVec2[IOTA0 & 16383] = fTemp2;
			int iTemp3 = 1 - iVec0[1];
			int iTemp4 = iConst11 + iRec14[1];
			iRec13[0] = ((iTemp3) ? 0 : (iConst12 + iRec13[1] + (iTemp4 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp3) ? 0 : iTemp4 & 16777215);
			int iTemp5 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec13[0] >> 6)), 65535));
			float fTemp6 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow2 + fSlow0 * (0.5403023f * ftbl1Fr_glasshouseSIG1[iTemp5] + 0.84147096f * ftbl0Fr_glasshouseSIG0[iTemp5] + 1.0f)));
			int iTemp7 = int(std::min<float>(65537.0f, fTemp6));
			float fTemp8 = std::floor(fTemp6);
			float fTemp9 = fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp7))) & 16383] * (fTemp8 + (1.0f - fTemp6)) + (fTemp6 - fTemp8) * fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp7 + 1))) & 16383] - fRec8[1];
			fRec8[0] = fRec8[1] + fSlow5 * fTemp9;
			float fRec9 = fRec8[1] + fSlow4 * fTemp9;
			float fTemp10 = fSlow7 * fRec9;
			float fTemp11 = float(input0[i0]);
			float fTemp12 = fTemp11 - 0.6f * fRec18[1];
			fVec5[IOTA0 & 1023] = fTemp12;
			fRec18[0] = fConst21 * fVec5[(IOTA0 - iConst20) & 1023] + fConst19 * fVec5[(IOTA0 - iConst17) & 1023];
			float fRec19 = 0.6f * fTemp12;
			float fTemp13 = fRec18[1] + fRec19 + fRec2[1];
			fVec6[IOTA0 & 16383] = fTemp13;
			int iTemp14 = iConst25 + iRec21[1];
			iRec20[0] = ((iTemp3) ? 0 : (iConst26 + iRec20[1] + (iTemp14 >> 24)) & 1073741823);
			iRec21[0] = ((iTemp3) ? 0 : iTemp14 & 16777215);
			int iTemp15 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec20[0] >> 6)), 65535));
			float fTemp16 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow8 + fSlow0 * (0.9092974f * ftbl0Fr_glasshouseSIG0[iTemp15] + (1.0f - 0.41614684f * ftbl1Fr_glasshouseSIG1[iTemp15]))));
			int iTemp17 = int(std::min<float>(65537.0f, fTemp16));
			float fTemp18 = std::floor(fTemp16);
			float fTemp19 = fVec6[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp17))) & 16383] * (fTemp18 + (1.0f - fTemp16)) + (fTemp16 - fTemp18) * fVec6[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp17 + 1))) & 16383] - fRec16[1];
			fRec16[0] = fRec16[1] + fSlow5 * fTemp19;
			float fRec17 = fRec16[1] + fSlow4 * fTemp19;
			float fTemp20 = fSlow9 * fRec17;
			float fTemp21 = fTemp11 - 0.6f * fRec24[1];
			fVec7[IOTA0 & 1023] = fTemp21;
			fRec24[0] = fConst34 * fVec7[(IOTA0 - iConst33) & 1023] + fConst32 * fVec7[(IOTA0 - iConst30) & 1023];
			float fRec25 = 0.6f * fTemp21;
			float fTemp22 = fRec24[1] + fRec25 + fRec4[1];
			fVec8[IOTA0 & 32767] = fTemp22;
			int iTemp23 = iConst38 + iRec27[1];
			iRec26[0] = ((iTemp3) ? 0 : (iConst39 + iRec26[1] + (iTemp23 >> 24)) & 1073741823);
			iRec27[0] = ((iTemp3) ? 0 : iTemp23 & 16777215);
			int iTemp24 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec26[0] >> 6)), 65535));
			float fTemp25 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow10 + fSlow0 * (1.0f - (0.6536436f * ftbl1Fr_glasshouseSIG1[iTemp24] + 0.7568025f * ftbl0Fr_glasshouseSIG0[iTemp24]))));
			int iTemp26 = int(std::min<float>(65537.0f, fTemp25));
			float fTemp27 = std::floor(fTemp25);
			float fTemp28 = fVec8[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp26))) & 32767] * (fTemp27 + (1.0f - fTemp25)) + (fTemp25 - fTemp27) * fVec8[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp26 + 1))) & 32767] - fRec22[1];
			fRec22[0] = fRec22[1] + fSlow5 * fTemp28;
			float fRec23 = fRec22[1] + fSlow4 * fTemp28;
			float fTemp29 = fSlow11 * fRec23;
			float fTemp30 = fTemp11 - 0.6f * fRec30[1];
			fVec9[IOTA0 & 255] = fTemp30;
			fRec30[0] = fConst47 * fVec9[(IOTA0 - iConst46) & 255] + fConst45 * fVec9[(IOTA0 - iConst43) & 255];
			float fRec31 = 0.6f * fTemp30;
			float fTemp31 = fRec30[1] + fRec31 + fRec0[1];
			fVec10[IOTA0 & 16383] = fTemp31;
			int iTemp32 = iConst51 + iRec33[1];
			iRec32[0] = ((iTemp3) ? 0 : (iConst52 + iRec32[1] + (iTemp32 >> 24)) & 1073741823);
			iRec33[0] = ((iTemp3) ? 0 : iTemp32 & 16777215);
			float fTemp33 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow12 + fSlow0 * (ftbl1Fr_glasshouseSIG1[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec32[0] >> 6)), 65535))] + 1.0f)));
			int iTemp34 = int(std::min<float>(65537.0f, fTemp33));
			float fTemp35 = std::floor(fTemp33);
			float fTemp36 = fVec10[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp34))) & 16383] * (fTemp35 + (1.0f - fTemp33)) + (fTemp33 - fTemp35) * fVec10[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp34 + 1))) & 16383] - fRec28[1];
			fRec28[0] = fRec28[1] + fSlow5 * fTemp36;
			float fRec29 = fRec28[1] + fSlow4 * fTemp36;
			float fTemp37 = fSlow13 * fRec29;
			float fTemp38 = fTemp37 + fTemp29;
			float fTemp39 = fTemp11 - 0.6f * fRec36[1];
			fVec11[IOTA0 & 2047] = fTemp39;
			fRec36[0] = fConst60 * fVec11[(IOTA0 - iConst59) & 2047] + fConst58 * fVec11[(IOTA0 - iConst56) & 2047];
			float fRec37 = 0.6f * fTemp39;
			float fTemp40 = fRec36[1] + fRec37 + fRec6[1];
			fVec12[IOTA0 & 32767] = fTemp40;
			int iTemp41 = iConst64 + iRec39[1];
			iRec38[0] = ((iTemp3) ? 0 : (iConst65 + iRec38[1] + (iTemp41 >> 24)) & 1073741823);
			iRec39[0] = ((iTemp3) ? 0 : iTemp41 & 16777215);
			int iTemp42 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec38[0] >> 6)), 65535));
			float fTemp43 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow14 + fSlow0 * (0.96017027f * ftbl1Fr_glasshouseSIG1[iTemp42] + (1.0f - 0.2794155f * ftbl0Fr_glasshouseSIG0[iTemp42]))));
			int iTemp44 = int(std::min<float>(65537.0f, fTemp43));
			float fTemp45 = std::floor(fTemp43);
			float fTemp46 = fVec12[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp44))) & 32767] * (fTemp45 + (1.0f - fTemp43)) + (fTemp43 - fTemp45) * fVec12[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp44 + 1))) & 32767] - fRec34[1];
			fRec34[0] = fRec34[1] + fSlow5 * fTemp46;
			float fRec35 = fRec34[1] + fSlow4 * fTemp46;
			float fTemp47 = fSlow15 * fRec35;
			float fTemp48 = fTemp47 + fTemp38 + fTemp20;
			float fTemp49 = fTemp0 - 0.6f * fRec42[1];
			fVec13[IOTA0 & 2047] = fTemp49;
			fRec42[0] = fConst73 * fVec13[(IOTA0 - iConst72) & 2047] + fConst71 * fVec13[(IOTA0 - iConst69) & 2047];
			float fRec43 = 0.6f * fTemp49;
			float fTemp50 = fRec42[1] + fRec43 + fRec5[1];
			fVec14[IOTA0 & 32767] = fTemp50;
			int iTemp51 = iConst77 + iRec45[1];
			iRec44[0] = ((iTemp3) ? 0 : (iConst78 + iRec44[1] + (iTemp51 >> 24)) & 1073741823);
			iRec45[0] = ((iTemp3) ? 0 : iTemp51 & 16777215);
			int iTemp52 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec44[0] >> 6)), 65535));
			float fTemp53 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow16 + fSlow0 * (0.2836622f * ftbl1Fr_glasshouseSIG1[iTemp52] + (1.0f - 0.9589243f * ftbl0Fr_glasshouseSIG0[iTemp52]))));
			int iTemp54 = int(std::min<float>(65537.0f, fTemp53));
			float fTemp55 = std::floor(fTemp53);
			float fTemp56 = fVec14[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp54))) & 32767] * (fTemp55 + (1.0f - fTemp53)) + (fTemp53 - fTemp55) * fVec14[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp54 + 1))) & 32767] - fRec40[1];
			fRec40[0] = fRec40[1] + fSlow5 * fTemp56;
			float fRec41 = fRec40[1] + fSlow4 * fTemp56;
			float fTemp57 = fSlow17 * fRec41;
			float fTemp58 = fTemp0 - 0.6f * fRec48[1];
			fVec15[IOTA0 & 1023] = fTemp58;
			fRec48[0] = fConst86 * fVec15[(IOTA0 - iConst85) & 1023] + fConst84 * fVec15[(IOTA0 - iConst82) & 1023];
			float fRec49 = 0.6f * fTemp58;
			float fTemp59 = fRec48[1] + fRec49 + fRec3[1];
			fVec16[IOTA0 & 32767] = fTemp59;
			int iTemp60 = iConst90 + iRec51[1];
			iRec50[0] = ((iTemp3) ? 0 : (iConst91 + iRec50[1] + (iTemp60 >> 24)) & 1073741823);
			iRec51[0] = ((iTemp3) ? 0 : iTemp60 & 16777215);
			int iTemp61 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec50[0] >> 6)), 65535));
			float fTemp62 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow18 + fSlow0 * (0.14112f * ftbl0Fr_glasshouseSIG0[iTemp61] + (1.0f - 0.9899925f * ftbl1Fr_glasshouseSIG1[iTemp61]))));
			int iTemp63 = int(std::min<float>(65537.0f, fTemp62));
			float fTemp64 = std::floor(fTemp62);
			float fTemp65 = fVec16[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp63))) & 32767] * (fTemp64 + (1.0f - fTemp62)) + (fTemp62 - fTemp64) * fVec16[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp63 + 1))) & 32767] - fRec46[1];
			fRec46[0] = fRec46[1] + fSlow5 * fTemp65;
			float fRec47 = fRec46[1] + fSlow4 * fTemp65;
			float fTemp66 = fSlow19 * fRec47;
			float fTemp67 = fTemp0 - 0.6f * fRec54[1];
			fVec17[IOTA0 & 2047] = fTemp67;
			fRec54[0] = fConst99 * fVec17[(IOTA0 - iConst98) & 2047] + fConst97 * fVec17[(IOTA0 - iConst95) & 2047];
			float fRec55 = 0.6f * fTemp67;
			float fTemp68 = fRec54[1] + fRec55 + fRec7[1];
			fVec18[IOTA0 & 65535] = fTemp68;
			int iTemp69 = iConst103 + iRec57[1];
			iRec56[0] = ((iTemp3) ? 0 : (iConst104 + iRec56[1] + (iTemp69 >> 24)) & 1073741823);
			iRec57[0] = ((iTemp3) ? 0 : iTemp69 & 16777215);
			int iTemp70 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec56[0] >> 6)), 65535));
			float fTemp71 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow20 + fSlow0 * (0.75390226f * ftbl1Fr_glasshouseSIG1[iTemp70] + 0.6569866f * ftbl0Fr_glasshouseSIG0[iTemp70] + 1.0f)));
			int iTemp72 = int(std::min<float>(65537.0f, fTemp71));
			float fTemp73 = std::floor(fTemp71);
			float fTemp74 = fVec18[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp72))) & 65535] * (fTemp73 + (1.0f - fTemp71)) + (fTemp71 - fTemp73) * fVec18[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp72 + 1))) & 65535] - fRec52[1];
			fRec52[0] = fRec52[1] + fSlow5 * fTemp74;
			float fRec53 = fRec52[1] + fSlow4 * fTemp74;
			float fTemp75 = fSlow21 * fRec53;
			fRec0[0] = 0.35355338f * (fTemp75 + fTemp66 + fTemp57 + fTemp48 + fTemp10);
			fRec1[0] = 0.35355338f * (fTemp48 - (fTemp75 + fTemp10 + fTemp57 + fTemp66));
			float fTemp76 = fTemp20 + fTemp47;
			fRec2[0] = 0.35355338f * (fTemp57 + fTemp38 + fTemp10 - (fTemp75 + fTemp76 + fTemp66));
			fRec3[0] = 0.35355338f * (fTemp75 + fTemp38 + fTemp66 - (fTemp57 + fTemp76 + fTemp10));
			float fTemp77 = fTemp29 + fTemp47;
			float fTemp78 = fTemp37 + fTemp20;
			fRec4[0] = 0.35355338f * (fTemp66 + fTemp10 + fTemp78 - (fTemp75 + fTemp57 + fTemp77));
			fRec5[0] = 0.35355338f * (fTemp75 + fTemp57 + fTemp78 - (fTemp66 + fTemp10 + fTemp77));
			float fTemp79 = fTemp29 + fTemp20;
			float fTemp80 = fTemp37 + fTemp47;
			fRec6[0] = 0.35355338f * (fTemp75 + fTemp10 + fTemp80 - (fTemp66 + fTemp57 + fTemp79));
			fRec7[0] = 0.35355338f * (fTemp66 + fTemp57 + fTemp80 - (fTemp75 + fTemp10 + fTemp79));
			output0[i0] = FAUSTFLOAT(fSlow23 * fTemp11 + fSlow22 * (fRec0[0] + fRec2[0] + fRec4[0] + fRec6[0]));
			output1[i0] = FAUSTFLOAT(fSlow23 * fTemp0 + fSlow22 * (fRec1[0] + fRec3[0] + fRec5[0] + fRec7[0]));
			iVec0[1] = iVec0[0];
			IOTA0 = IOTA0 + 1;
			fRec10[1] = fRec10[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			fRec8[1] = fRec8[0];
			fRec18[1] = fRec18[0];
			iRec20[1] = iRec20[0];
			iRec21[1] = iRec21[0];
			fRec16[1] = fRec16[0];
			fRec24[1] = fRec24[0];
			iRec26[1] = iRec26[0];
			iRec27[1] = iRec27[0];
			fRec22[1] = fRec22[0];
			fRec30[1] = fRec30[0];
			iRec32[1] = iRec32[0];
			iRec33[1] = iRec33[0];
			fRec28[1] = fRec28[0];
			fRec36[1] = fRec36[0];
			iRec38[1] = iRec38[0];
			iRec39[1] = iRec39[0];
			fRec34[1] = fRec34[0];
			fRec42[1] = fRec42[0];
			iRec44[1] = iRec44[0];
			iRec45[1] = iRec45[0];
			fRec40[1] = fRec40[0];
			fRec48[1] = fRec48[0];
			iRec50[1] = iRec50[0];
			iRec51[1] = iRec51[0];
			fRec46[1] = fRec46[0];
			fRec54[1] = fRec54[0];
			iRec56[1] = iRec56[0];
			iRec57[1] = iRec57[0];
			fRec52[1] = fRec52[0];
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
dsp* makeFr_glasshouse()    { return new Fr_glasshouse(); }

class Fr_cellar : public dsp {
 private:
	int IOTA0;
	float fVec0[512];
	int fSampleRate;
	int iConst3;
	float fConst5;
	int iConst6;
	float fConst7;
	float fRec18[2];
	float fVec1[4096];
	FAUSTFLOAT fHslider0;
	float fConst8;
	FAUSTFLOAT fHslider1;
	float fConst9;
	float fRec16[2];
	FAUSTFLOAT fHslider2;
	float fVec2[1024];
	int iConst12;
	float fConst14;
	int iConst15;
	float fConst16;
	float fRec22[2];
	float fVec3[4096];
	float fConst17;
	float fRec20[2];
	float fVec4[1024];
	int iConst20;
	float fConst22;
	int iConst23;
	float fConst24;
	float fRec26[2];
	float fVec5[8192];
	float fConst25;
	float fRec24[2];
	float fVec6[2048];
	int iConst28;
	float fConst30;
	int iConst31;
	float fConst32;
	float fRec30[2];
	float fVec7[16384];
	float fConst33;
	float fRec28[2];
	float fVec8[256];
	int iConst36;
	float fConst38;
	int iConst39;
	float fConst40;
	float fRec34[2];
	float fVec9[4096];
	float fConst41;
	float fRec32[2];
	float fVec10[4096];
	int iConst44;
	float fConst46;
	int iConst47;
	float fConst48;
	float fRec38[2];
	float fVec11[32768];
	float fConst49;
	float fRec36[2];
	float fVec12[4096];
	int iConst52;
	float fConst54;
	int iConst55;
	float fConst56;
	float fRec42[2];
	float fVec13[16384];
	float fConst57;
	float fRec40[2];
	float fVec14[2048];
	int iConst60;
	float fConst62;
	int iConst63;
	float fConst64;
	float fRec46[2];
	float fVec15[8192];
	float fConst65;
	float fRec44[2];
	float fVec16[4096];
	int iConst68;
	float fConst70;
	int iConst71;
	float fConst72;
	float fRec50[2];
	float fVec17[32768];
	float fConst73;
	float fRec48[2];
	float fVec18[4096];
	int iConst76;
	float fConst78;
	int iConst79;
	float fConst80;
	float fRec54[2];
	float fVec19[16384];
	float fConst81;
	float fRec52[2];
	float fVec20[2048];
	int iConst84;
	float fConst86;
	int iConst87;
	float fConst88;
	float fRec58[2];
	float fVec21[8192];
	float fConst89;
	float fRec56[2];
	float fVec22[4096];
	int iConst92;
	float fConst94;
	int iConst95;
	float fConst96;
	float fRec62[2];
	float fVec23[32768];
	float fConst97;
	float fRec60[2];
	float fVec24[1024];
	int iConst100;
	float fConst102;
	int iConst103;
	float fConst104;
	float fRec66[2];
	float fVec25[8192];
	float fConst105;
	float fRec64[2];
	float fVec26[4096];
	int iConst108;
	float fConst110;
	int iConst111;
	float fConst112;
	float fRec70[2];
	float fVec27[32768];
	float fConst113;
	float fRec68[2];
	float fVec28[2048];
	int iConst116;
	float fConst118;
	int iConst119;
	float fConst120;
	float fRec74[2];
	float fVec29[16384];
	float fConst121;
	float fRec72[2];
	float fVec30[4096];
	int iConst124;
	float fConst126;
	int iConst127;
	float fConst128;
	float fRec78[2];
	float fVec31[32768];
	float fConst129;
	float fRec76[2];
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
	FAUSTFLOAT fHslider3;
 public:
	Fr_cellar() {}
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
		fConst8 = 0.022761313f * fConst0;
		fConst9 = 3.1415927f / fConst0;
		float fConst10 = std::max<float>(0.0f, 0.0029791666f * fConst0 + -1.0f);
		int iConst11 = int(std::min<float>(4097.0f, fConst10));
		iConst12 = std::min<int>(4097, std::max<int>(0, iConst11 + 1));
		float fConst13 = std::floor(fConst10);
		fConst14 = fConst10 - fConst13;
		iConst15 = std::min<int>(4097, std::max<int>(0, iConst11));
		fConst16 = fConst13 + (1.0f - fConst10);
		fConst17 = 0.026331104f * fConst0;
		float fConst18 = std::max<float>(0.0f, 0.0051875f * fConst0 + -1.0f);
		int iConst19 = int(std::min<float>(4097.0f, fConst18));
		iConst20 = std::min<int>(4097, std::max<int>(0, iConst19 + 1));
		float fConst21 = std::floor(fConst18);
		fConst22 = fConst18 - fConst21;
		iConst23 = std::min<int>(4097, std::max<int>(0, iConst19));
		fConst24 = fConst21 + (1.0f - fConst18);
		fConst25 = 0.03629805f * fConst0;
		float fConst26 = std::max<float>(0.0f, 0.009604166f * fConst0 + -1.0f);
		int iConst27 = int(std::min<float>(4097.0f, fConst26));
		iConst28 = std::min<int>(4097, std::max<int>(0, iConst27 + 1));
		float fConst29 = std::floor(fConst26);
		fConst30 = fConst26 - fConst29;
		iConst31 = std::min<int>(4097, std::max<int>(0, iConst27));
		fConst32 = fConst29 + (1.0f - fConst26);
		fConst33 = 0.06896815f * fConst0;
		float fConst34 = std::max<float>(0.0f, 0.00077083334f * fConst0 + -1.0f);
		int iConst35 = int(std::min<float>(4097.0f, fConst34));
		iConst36 = std::min<int>(4097, std::max<int>(0, iConst35 + 1));
		float fConst37 = std::floor(fConst34);
		fConst38 = fConst34 - fConst37;
		iConst39 = std::min<int>(4097, std::max<int>(0, iConst35));
		fConst40 = fConst37 + (1.0f - fConst34);
		fConst41 = 0.0191f * fConst0;
		float fConst42 = std::max<float>(0.0f, 0.014020833f * fConst0 + -1.0f);
		int iConst43 = int(std::min<float>(4097.0f, fConst42));
		iConst44 = std::min<int>(4097, std::max<int>(0, iConst43 + 1));
		float fConst45 = std::floor(fConst42);
		fConst46 = fConst42 - fConst45;
		iConst47 = std::min<int>(4097, std::max<int>(0, iConst43));
		fConst48 = fConst45 + (1.0f - fConst42);
		fConst49 = 0.12724777f * fConst0;
		float fConst50 = std::max<float>(0.0f, 0.0118125f * fConst0 + -1.0f);
		int iConst51 = int(std::min<float>(4097.0f, fConst50));
		iConst52 = std::min<int>(4097, std::max<int>(0, iConst51 + 1));
		float fConst53 = std::floor(fConst50);
		fConst54 = fConst50 - fConst53;
		iConst55 = std::min<int>(4097, std::max<int>(0, iConst51));
		fConst56 = fConst53 + (1.0f - fConst50);
		fConst57 = 0.0923062f * fConst0;
		float fConst58 = std::max<float>(0.0f, 0.0073958333f * fConst0 + -1.0f);
		int iConst59 = int(std::min<float>(4097.0f, fConst58));
		iConst60 = std::min<int>(4097, std::max<int>(0, iConst59 + 1));
		float fConst61 = std::floor(fConst58);
		fConst62 = fConst58 - fConst61;
		iConst63 = std::min<int>(4097, std::max<int>(0, iConst59));
		fConst64 = fConst61 + (1.0f - fConst58);
		fConst65 = 0.050035283f * fConst0;
		float fConst66 = std::max<float>(0.0f, 0.016229168f * fConst0 + -1.0f);
		int iConst67 = int(std::min<float>(4097.0f, fConst66));
		iConst68 = std::min<int>(4097, std::max<int>(0, iConst67 + 1));
		float fConst69 = std::floor(fConst66);
		fConst70 = fConst66 - fConst69;
		iConst71 = std::min<int>(4097, std::max<int>(0, iConst67));
		fConst72 = fConst69 + (1.0f - fConst66);
		fConst73 = 0.17540753f * fConst0;
		float fConst74 = std::max<float>(0.0f, 0.010708333f * fConst0 + -1.0f);
		int iConst75 = int(std::min<float>(4097.0f, fConst74));
		iConst76 = std::min<int>(4097, std::max<int>(0, iConst75 + 1));
		float fConst77 = std::floor(fConst74);
		fConst78 = fConst74 - fConst77;
		iConst79 = std::min<int>(4097, std::max<int>(0, iConst75));
		fConst80 = fConst77 + (1.0f - fConst74);
		fConst81 = 0.07979346f * fConst0;
		float fConst82 = std::max<float>(0.0f, 0.0062916665f * fConst0 + -1.0f);
		int iConst83 = int(std::min<float>(4097.0f, fConst82));
		iConst84 = std::min<int>(4097, std::max<int>(0, iConst83 + 1));
		float fConst85 = std::floor(fConst82);
		fConst86 = fConst82 - fConst85;
		iConst87 = std::min<int>(4097, std::max<int>(0, iConst83));
		fConst88 = fConst85 + (1.0f - fConst82);
		fConst89 = 0.041988824f * fConst0;
		float fConst90 = std::max<float>(0.0f, 0.015125f * fConst0 + -1.0f);
		int iConst91 = int(std::min<float>(4097.0f, fConst90));
		iConst92 = std::min<int>(4097, std::max<int>(0, iConst91 + 1));
		float fConst93 = std::floor(fConst90);
		fConst94 = fConst90 - fConst93;
		iConst95 = std::min<int>(4097, std::max<int>(0, iConst91));
		fConst96 = fConst93 + (1.0f - fConst90);
		fConst97 = 0.14719476f * fConst0;
		float fConst98 = std::max<float>(0.0f, 0.0040833335f * fConst0 + -1.0f);
		int iConst99 = int(std::min<float>(4097.0f, fConst98));
		iConst100 = std::min<int>(4097, std::max<int>(0, iConst99 + 1));
		float fConst101 = std::floor(fConst98);
		fConst102 = fConst98 - fConst101;
		iConst103 = std::min<int>(4097, std::max<int>(0, iConst99));
		fConst104 = fConst101 + (1.0f - fConst98);
		fConst105 = 0.031374544f * fConst0;
		float fConst106 = std::max<float>(0.0f, 0.012916666f * fConst0 + -1.0f);
		int iConst107 = int(std::min<float>(4097.0f, fConst106));
		iConst108 = std::min<int>(4097, std::max<int>(0, iConst107 + 1));
		float fConst109 = std::floor(fConst106);
		fConst110 = fConst106 - fConst109;
		iConst111 = std::min<int>(4097, std::max<int>(0, iConst107));
		fConst112 = fConst109 + (1.0f - fConst106);
		fConst113 = 0.109989785f * fConst0;
		float fConst114 = std::max<float>(0.0f, 0.0085f * fConst0 + -1.0f);
		int iConst115 = int(std::min<float>(4097.0f, fConst114));
		iConst116 = std::min<int>(4097, std::max<int>(0, iConst115 + 1));
		float fConst117 = std::floor(fConst114);
		fConst118 = fConst114 - fConst117;
		iConst119 = std::min<int>(4097, std::max<int>(0, iConst115));
		fConst120 = fConst117 + (1.0f - fConst114);
		fConst121 = 0.05788435f * fConst0;
		float fConst122 = std::max<float>(0.0f, 0.017333332f * fConst0 + -1.0f);
		int iConst123 = int(std::min<float>(4097.0f, fConst122));
		iConst124 = std::min<int>(4097, std::max<int>(0, iConst123 + 1));
		float fConst125 = std::floor(fConst122);
		fConst126 = fConst122 - fConst125;
		iConst127 = std::min<int>(4097, std::max<int>(0, iConst123));
		fConst128 = fConst125 + (1.0f - fConst122);
		fConst129 = 0.20292002f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(2.2e+03f);
		fHslider2 = FAUSTFLOAT(0.9f);
		fHslider3 = FAUSTFLOAT(0.35f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 512; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec18[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 4096; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec16[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 1024; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec22[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 4096; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec20[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 1024; l8 = l8 + 1) {
			fVec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec26[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 8192; l10 = l10 + 1) {
			fVec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec24[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2048; l12 = l12 + 1) {
			fVec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec30[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 16384; l14 = l14 + 1) {
			fVec7[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec28[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 256; l16 = l16 + 1) {
			fVec8[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec34[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 4096; l18 = l18 + 1) {
			fVec9[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec32[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 4096; l20 = l20 + 1) {
			fVec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec38[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 32768; l22 = l22 + 1) {
			fVec11[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec36[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 4096; l24 = l24 + 1) {
			fVec12[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec42[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 16384; l26 = l26 + 1) {
			fVec13[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec40[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2048; l28 = l28 + 1) {
			fVec14[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec46[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 8192; l30 = l30 + 1) {
			fVec15[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec44[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 4096; l32 = l32 + 1) {
			fVec16[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec50[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 32768; l34 = l34 + 1) {
			fVec17[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec48[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 4096; l36 = l36 + 1) {
			fVec18[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec54[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 16384; l38 = l38 + 1) {
			fVec19[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec52[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2048; l40 = l40 + 1) {
			fVec20[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec58[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 8192; l42 = l42 + 1) {
			fVec21[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec56[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 4096; l44 = l44 + 1) {
			fVec22[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec62[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 32768; l46 = l46 + 1) {
			fVec23[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec60[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 1024; l48 = l48 + 1) {
			fVec24[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec66[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 8192; l50 = l50 + 1) {
			fVec25[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec64[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 4096; l52 = l52 + 1) {
			fVec26[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec70[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 32768; l54 = l54 + 1) {
			fVec27[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec68[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2048; l56 = l56 + 1) {
			fVec28[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec74[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 16384; l58 = l58 + 1) {
			fVec29[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec72[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 4096; l60 = l60 + 1) {
			fVec30[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec78[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 32768; l62 = l62 + 1) {
			fVec31[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec76[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec0[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec1[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec2[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec3[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec4[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec5[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec6[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec7[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec8[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fRec9[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec10[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec11[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec12[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec13[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec14[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec15[l79] = 0.0f;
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
	virtual Fr_cellar* clone() {
		return new Fr_cellar();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider3, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider2, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.2f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0038f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Size", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.1f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0007f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Damping", &fHslider1, FAUSTFLOAT(2.2e+03f), FAUSTFLOAT(4e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.6f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst8 * fSlow0));
		int iSlow2 = int(std::min<float>(65537.0f, fSlow1));
		int iSlow3 = std::min<int>(65537, std::max<int>(0, iSlow2 + 1));
		float fSlow4 = std::floor(fSlow1);
		float fSlow5 = fSlow1 - fSlow4;
		int iSlow6 = std::min<int>(65537, std::max<int>(0, iSlow2));
		float fSlow7 = fSlow4 + (1.0f - fSlow1);
		float fSlow8 = std::tan(std::max<float>(0.0f, std::min<float>(fConst9 * float(fHslider1), 1.5676547f)));
		float fSlow9 = fSlow8 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow8 + 1.0f));
		float fSlow10 = 2.0f * fSlow9;
		float fSlow11 = fSlow0 / float(fHslider2);
		float fSlow12 = std::pow(0.001f, 0.022761313f * fSlow11);
		float fSlow13 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst17 * fSlow0));
		int iSlow14 = int(std::min<float>(65537.0f, fSlow13));
		int iSlow15 = std::min<int>(65537, std::max<int>(0, iSlow14 + 1));
		float fSlow16 = std::floor(fSlow13);
		float fSlow17 = fSlow13 - fSlow16;
		int iSlow18 = std::min<int>(65537, std::max<int>(0, iSlow14));
		float fSlow19 = fSlow16 + (1.0f - fSlow13);
		float fSlow20 = std::pow(0.001f, 0.026331104f * fSlow11);
		float fSlow21 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst25 * fSlow0));
		int iSlow22 = int(std::min<float>(65537.0f, fSlow21));
		int iSlow23 = std::min<int>(65537, std::max<int>(0, iSlow22 + 1));
		float fSlow24 = std::floor(fSlow21);
		float fSlow25 = fSlow21 - fSlow24;
		int iSlow26 = std::min<int>(65537, std::max<int>(0, iSlow22));
		float fSlow27 = fSlow24 + (1.0f - fSlow21);
		float fSlow28 = std::pow(0.001f, 0.03629805f * fSlow11);
		float fSlow29 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst33 * fSlow0));
		int iSlow30 = int(std::min<float>(65537.0f, fSlow29));
		int iSlow31 = std::min<int>(65537, std::max<int>(0, iSlow30 + 1));
		float fSlow32 = std::floor(fSlow29);
		float fSlow33 = fSlow29 - fSlow32;
		int iSlow34 = std::min<int>(65537, std::max<int>(0, iSlow30));
		float fSlow35 = fSlow32 + (1.0f - fSlow29);
		float fSlow36 = std::pow(0.001f, 0.06896815f * fSlow11);
		float fSlow37 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst41 * fSlow0));
		int iSlow38 = int(std::min<float>(65537.0f, fSlow37));
		int iSlow39 = std::min<int>(65537, std::max<int>(0, iSlow38 + 1));
		float fSlow40 = std::floor(fSlow37);
		float fSlow41 = fSlow37 - fSlow40;
		int iSlow42 = std::min<int>(65537, std::max<int>(0, iSlow38));
		float fSlow43 = fSlow40 + (1.0f - fSlow37);
		float fSlow44 = std::pow(0.001f, 0.0191f * fSlow11);
		float fSlow45 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst49 * fSlow0));
		int iSlow46 = int(std::min<float>(65537.0f, fSlow45));
		int iSlow47 = std::min<int>(65537, std::max<int>(0, iSlow46 + 1));
		float fSlow48 = std::floor(fSlow45);
		float fSlow49 = fSlow45 - fSlow48;
		int iSlow50 = std::min<int>(65537, std::max<int>(0, iSlow46));
		float fSlow51 = fSlow48 + (1.0f - fSlow45);
		float fSlow52 = std::pow(0.001f, 0.12724777f * fSlow11);
		float fSlow53 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst57 * fSlow0));
		int iSlow54 = int(std::min<float>(65537.0f, fSlow53));
		int iSlow55 = std::min<int>(65537, std::max<int>(0, iSlow54 + 1));
		float fSlow56 = std::floor(fSlow53);
		float fSlow57 = fSlow53 - fSlow56;
		int iSlow58 = std::min<int>(65537, std::max<int>(0, iSlow54));
		float fSlow59 = fSlow56 + (1.0f - fSlow53);
		float fSlow60 = std::pow(0.001f, 0.0923062f * fSlow11);
		float fSlow61 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst65 * fSlow0));
		int iSlow62 = int(std::min<float>(65537.0f, fSlow61));
		int iSlow63 = std::min<int>(65537, std::max<int>(0, iSlow62 + 1));
		float fSlow64 = std::floor(fSlow61);
		float fSlow65 = fSlow61 - fSlow64;
		int iSlow66 = std::min<int>(65537, std::max<int>(0, iSlow62));
		float fSlow67 = fSlow64 + (1.0f - fSlow61);
		float fSlow68 = std::pow(0.001f, 0.050035283f * fSlow11);
		float fSlow69 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst73 * fSlow0));
		int iSlow70 = int(std::min<float>(65537.0f, fSlow69));
		int iSlow71 = std::min<int>(65537, std::max<int>(0, iSlow70 + 1));
		float fSlow72 = std::floor(fSlow69);
		float fSlow73 = fSlow69 - fSlow72;
		int iSlow74 = std::min<int>(65537, std::max<int>(0, iSlow70));
		float fSlow75 = fSlow72 + (1.0f - fSlow69);
		float fSlow76 = std::pow(0.001f, 0.17540753f * fSlow11);
		float fSlow77 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst81 * fSlow0));
		int iSlow78 = int(std::min<float>(65537.0f, fSlow77));
		int iSlow79 = std::min<int>(65537, std::max<int>(0, iSlow78 + 1));
		float fSlow80 = std::floor(fSlow77);
		float fSlow81 = fSlow77 - fSlow80;
		int iSlow82 = std::min<int>(65537, std::max<int>(0, iSlow78));
		float fSlow83 = fSlow80 + (1.0f - fSlow77);
		float fSlow84 = std::pow(0.001f, 0.07979346f * fSlow11);
		float fSlow85 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst89 * fSlow0));
		int iSlow86 = int(std::min<float>(65537.0f, fSlow85));
		int iSlow87 = std::min<int>(65537, std::max<int>(0, iSlow86 + 1));
		float fSlow88 = std::floor(fSlow85);
		float fSlow89 = fSlow85 - fSlow88;
		int iSlow90 = std::min<int>(65537, std::max<int>(0, iSlow86));
		float fSlow91 = fSlow88 + (1.0f - fSlow85);
		float fSlow92 = std::pow(0.001f, 0.041988824f * fSlow11);
		float fSlow93 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst97 * fSlow0));
		int iSlow94 = int(std::min<float>(65537.0f, fSlow93));
		int iSlow95 = std::min<int>(65537, std::max<int>(0, iSlow94 + 1));
		float fSlow96 = std::floor(fSlow93);
		float fSlow97 = fSlow93 - fSlow96;
		int iSlow98 = std::min<int>(65537, std::max<int>(0, iSlow94));
		float fSlow99 = fSlow96 + (1.0f - fSlow93);
		float fSlow100 = std::pow(0.001f, 0.14719476f * fSlow11);
		float fSlow101 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst105 * fSlow0));
		int iSlow102 = int(std::min<float>(65537.0f, fSlow101));
		int iSlow103 = std::min<int>(65537, std::max<int>(0, iSlow102 + 1));
		float fSlow104 = std::floor(fSlow101);
		float fSlow105 = fSlow101 - fSlow104;
		int iSlow106 = std::min<int>(65537, std::max<int>(0, iSlow102));
		float fSlow107 = fSlow104 + (1.0f - fSlow101);
		float fSlow108 = std::pow(0.001f, 0.031374544f * fSlow11);
		float fSlow109 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst113 * fSlow0));
		int iSlow110 = int(std::min<float>(65537.0f, fSlow109));
		int iSlow111 = std::min<int>(65537, std::max<int>(0, iSlow110 + 1));
		float fSlow112 = std::floor(fSlow109);
		float fSlow113 = fSlow109 - fSlow112;
		int iSlow114 = std::min<int>(65537, std::max<int>(0, iSlow110));
		float fSlow115 = fSlow112 + (1.0f - fSlow109);
		float fSlow116 = std::pow(0.001f, 0.109989785f * fSlow11);
		float fSlow117 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst121 * fSlow0));
		int iSlow118 = int(std::min<float>(65537.0f, fSlow117));
		int iSlow119 = std::min<int>(65537, std::max<int>(0, iSlow118 + 1));
		float fSlow120 = std::floor(fSlow117);
		float fSlow121 = fSlow117 - fSlow120;
		int iSlow122 = std::min<int>(65537, std::max<int>(0, iSlow118));
		float fSlow123 = fSlow120 + (1.0f - fSlow117);
		float fSlow124 = std::pow(0.001f, 0.05788435f * fSlow11);
		float fSlow125 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fConst129 * fSlow0));
		int iSlow126 = int(std::min<float>(65537.0f, fSlow125));
		int iSlow127 = std::min<int>(65537, std::max<int>(0, iSlow126 + 1));
		float fSlow128 = std::floor(fSlow125);
		float fSlow129 = fSlow125 - fSlow128;
		int iSlow130 = std::min<int>(65537, std::max<int>(0, iSlow126));
		float fSlow131 = fSlow128 + (1.0f - fSlow125);
		float fSlow132 = std::pow(0.001f, 0.20292002f * fSlow11);
		float fSlow133 = float(fHslider3);
		float fSlow134 = 1.0f - fSlow133;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = fTemp0 - 0.6f * fRec18[1];
			fVec0[IOTA0 & 511] = fTemp1;
			fRec18[0] = fConst7 * fVec0[(IOTA0 - iConst6) & 511] + fConst5 * fVec0[(IOTA0 - iConst3) & 511];
			float fRec19 = 0.6f * fTemp1;
			float fTemp2 = fRec18[1] + fRec19 + fRec1[1];
			fVec1[IOTA0 & 4095] = fTemp2;
			float fTemp3 = fSlow7 * fVec1[(IOTA0 - iSlow6) & 4095] + fSlow5 * fVec1[(IOTA0 - iSlow3) & 4095] - fRec16[1];
			fRec16[0] = fRec16[1] + fSlow10 * fTemp3;
			float fRec17 = fRec16[1] + fSlow9 * fTemp3;
			float fTemp4 = fSlow12 * fRec17;
			float fTemp5 = float(input0[i0]);
			float fTemp6 = fTemp5 - 0.6f * fRec22[1];
			fVec2[IOTA0 & 1023] = fTemp6;
			fRec22[0] = fConst16 * fVec2[(IOTA0 - iConst15) & 1023] + fConst14 * fVec2[(IOTA0 - iConst12) & 1023];
			float fRec23 = 0.6f * fTemp6;
			float fTemp7 = fRec22[1] + fRec23 + fRec2[1];
			fVec3[IOTA0 & 4095] = fTemp7;
			float fTemp8 = fSlow19 * fVec3[(IOTA0 - iSlow18) & 4095] + fSlow17 * fVec3[(IOTA0 - iSlow15) & 4095] - fRec20[1];
			fRec20[0] = fRec20[1] + fSlow10 * fTemp8;
			float fRec21 = fRec20[1] + fSlow9 * fTemp8;
			float fTemp9 = fSlow20 * fRec21;
			float fTemp10 = fTemp5 - 0.6f * fRec26[1];
			fVec4[IOTA0 & 1023] = fTemp10;
			fRec26[0] = fConst24 * fVec4[(IOTA0 - iConst23) & 1023] + fConst22 * fVec4[(IOTA0 - iConst20) & 1023];
			float fRec27 = 0.6f * fTemp10;
			float fTemp11 = fRec26[1] + fRec27 + fRec4[1];
			fVec5[IOTA0 & 8191] = fTemp11;
			float fTemp12 = fSlow27 * fVec5[(IOTA0 - iSlow26) & 8191] + fSlow25 * fVec5[(IOTA0 - iSlow23) & 8191] - fRec24[1];
			fRec24[0] = fRec24[1] + fSlow10 * fTemp12;
			float fRec25 = fRec24[1] + fSlow9 * fTemp12;
			float fTemp13 = fSlow28 * fRec25;
			float fTemp14 = fTemp5 - 0.6f * fRec30[1];
			fVec6[IOTA0 & 2047] = fTemp14;
			fRec30[0] = fConst32 * fVec6[(IOTA0 - iConst31) & 2047] + fConst30 * fVec6[(IOTA0 - iConst28) & 2047];
			float fRec31 = 0.6f * fTemp14;
			float fTemp15 = fRec30[1] + fRec31 + fRec8[1];
			fVec7[IOTA0 & 16383] = fTemp15;
			float fTemp16 = fSlow35 * fVec7[(IOTA0 - iSlow34) & 16383] + fSlow33 * fVec7[(IOTA0 - iSlow31) & 16383] - fRec28[1];
			fRec28[0] = fRec28[1] + fSlow10 * fTemp16;
			float fRec29 = fRec28[1] + fSlow9 * fTemp16;
			float fTemp17 = fSlow36 * fRec29;
			float fTemp18 = fTemp5 - 0.6f * fRec34[1];
			fVec8[IOTA0 & 255] = fTemp18;
			fRec34[0] = fConst40 * fVec8[(IOTA0 - iConst39) & 255] + fConst38 * fVec8[(IOTA0 - iConst36) & 255];
			float fRec35 = 0.6f * fTemp18;
			float fTemp19 = fRec34[1] + fRec35 + fRec0[1];
			fVec9[IOTA0 & 4095] = fTemp19;
			float fTemp20 = fSlow43 * fVec9[(IOTA0 - iSlow42) & 4095] + fSlow41 * fVec9[(IOTA0 - iSlow39) & 4095] - fRec32[1];
			fRec32[0] = fRec32[1] + fSlow10 * fTemp20;
			float fRec33 = fRec32[1] + fSlow9 * fTemp20;
			float fTemp21 = fSlow44 * fRec33;
			float fTemp22 = fTemp21 + fTemp17;
			float fTemp23 = fTemp5 - 0.6f * fRec38[1];
			fVec10[IOTA0 & 4095] = fTemp23;
			fRec38[0] = fConst48 * fVec10[(IOTA0 - iConst47) & 4095] + fConst46 * fVec10[(IOTA0 - iConst44) & 4095];
			float fRec39 = 0.6f * fTemp23;
			float fTemp24 = fRec38[1] + fRec39 + fRec12[1];
			fVec11[IOTA0 & 32767] = fTemp24;
			float fTemp25 = fSlow51 * fVec11[(IOTA0 - iSlow50) & 32767] + fSlow49 * fVec11[(IOTA0 - iSlow47) & 32767] - fRec36[1];
			fRec36[0] = fRec36[1] + fSlow10 * fTemp25;
			float fRec37 = fRec36[1] + fSlow9 * fTemp25;
			float fTemp26 = fSlow52 * fRec37;
			float fTemp27 = fTemp26 + fTemp22 + fTemp13;
			float fTemp28 = fTemp5 - 0.6f * fRec42[1];
			fVec12[IOTA0 & 4095] = fTemp28;
			fRec42[0] = fConst56 * fVec12[(IOTA0 - iConst55) & 4095] + fConst54 * fVec12[(IOTA0 - iConst52) & 4095];
			float fRec43 = 0.6f * fTemp28;
			float fTemp29 = fRec42[1] + fRec43 + fRec10[1];
			fVec13[IOTA0 & 16383] = fTemp29;
			float fTemp30 = fSlow59 * fVec13[(IOTA0 - iSlow58) & 16383] + fSlow57 * fVec13[(IOTA0 - iSlow55) & 16383] - fRec40[1];
			fRec40[0] = fRec40[1] + fSlow10 * fTemp30;
			float fRec41 = fRec40[1] + fSlow9 * fTemp30;
			float fTemp31 = fSlow60 * fRec41;
			float fTemp32 = fTemp5 - 0.6f * fRec46[1];
			fVec14[IOTA0 & 2047] = fTemp32;
			fRec46[0] = fConst64 * fVec14[(IOTA0 - iConst63) & 2047] + fConst62 * fVec14[(IOTA0 - iConst60) & 2047];
			float fRec47 = 0.6f * fTemp32;
			float fTemp33 = fRec46[1] + fRec47 + fRec6[1];
			fVec15[IOTA0 & 8191] = fTemp33;
			float fTemp34 = fSlow67 * fVec15[(IOTA0 - iSlow66) & 8191] + fSlow65 * fVec15[(IOTA0 - iSlow63) & 8191] - fRec44[1];
			fRec44[0] = fRec44[1] + fSlow10 * fTemp34;
			float fRec45 = fRec44[1] + fSlow9 * fTemp34;
			float fTemp35 = fSlow68 * fRec45;
			float fTemp36 = fTemp5 - 0.6f * fRec50[1];
			fVec16[IOTA0 & 4095] = fTemp36;
			fRec50[0] = fConst72 * fVec16[(IOTA0 - iConst71) & 4095] + fConst70 * fVec16[(IOTA0 - iConst68) & 4095];
			float fRec51 = 0.6f * fTemp36;
			float fTemp37 = fRec50[1] + fRec51 + fRec14[1];
			fVec17[IOTA0 & 32767] = fTemp37;
			float fTemp38 = fSlow75 * fVec17[(IOTA0 - iSlow74) & 32767] + fSlow73 * fVec17[(IOTA0 - iSlow71) & 32767] - fRec48[1];
			fRec48[0] = fRec48[1] + fSlow10 * fTemp38;
			float fRec49 = fRec48[1] + fSlow9 * fTemp38;
			float fTemp39 = fSlow76 * fRec49;
			float fTemp40 = fTemp39 + fTemp35 + fTemp31 + fTemp27 + fTemp9;
			float fTemp41 = fTemp0 - 0.6f * fRec54[1];
			fVec18[IOTA0 & 4095] = fTemp41;
			fRec54[0] = fConst80 * fVec18[(IOTA0 - iConst79) & 4095] + fConst78 * fVec18[(IOTA0 - iConst76) & 4095];
			float fRec55 = 0.6f * fTemp41;
			float fTemp42 = fRec54[1] + fRec55 + fRec9[1];
			fVec19[IOTA0 & 16383] = fTemp42;
			float fTemp43 = fSlow83 * fVec19[(IOTA0 - iSlow82) & 16383] + fSlow81 * fVec19[(IOTA0 - iSlow79) & 16383] - fRec52[1];
			fRec52[0] = fRec52[1] + fSlow10 * fTemp43;
			float fRec53 = fRec52[1] + fSlow9 * fTemp43;
			float fTemp44 = fSlow84 * fRec53;
			float fTemp45 = fTemp0 - 0.6f * fRec58[1];
			fVec20[IOTA0 & 2047] = fTemp45;
			fRec58[0] = fConst88 * fVec20[(IOTA0 - iConst87) & 2047] + fConst86 * fVec20[(IOTA0 - iConst84) & 2047];
			float fRec59 = 0.6f * fTemp45;
			float fTemp46 = fRec58[1] + fRec59 + fRec5[1];
			fVec21[IOTA0 & 8191] = fTemp46;
			float fTemp47 = fSlow91 * fVec21[(IOTA0 - iSlow90) & 8191] + fSlow89 * fVec21[(IOTA0 - iSlow87) & 8191] - fRec56[1];
			fRec56[0] = fRec56[1] + fSlow10 * fTemp47;
			float fRec57 = fRec56[1] + fSlow9 * fTemp47;
			float fTemp48 = fSlow92 * fRec57;
			float fTemp49 = fTemp0 - 0.6f * fRec62[1];
			fVec22[IOTA0 & 4095] = fTemp49;
			fRec62[0] = fConst96 * fVec22[(IOTA0 - iConst95) & 4095] + fConst94 * fVec22[(IOTA0 - iConst92) & 4095];
			float fRec63 = 0.6f * fTemp49;
			float fTemp50 = fRec62[1] + fRec63 + fRec13[1];
			fVec23[IOTA0 & 32767] = fTemp50;
			float fTemp51 = fSlow99 * fVec23[(IOTA0 - iSlow98) & 32767] + fSlow97 * fVec23[(IOTA0 - iSlow95) & 32767] - fRec60[1];
			fRec60[0] = fRec60[1] + fSlow10 * fTemp51;
			float fRec61 = fRec60[1] + fSlow9 * fTemp51;
			float fTemp52 = fSlow100 * fRec61;
			float fTemp53 = fTemp0 - 0.6f * fRec66[1];
			fVec24[IOTA0 & 1023] = fTemp53;
			fRec66[0] = fConst104 * fVec24[(IOTA0 - iConst103) & 1023] + fConst102 * fVec24[(IOTA0 - iConst100) & 1023];
			float fRec67 = 0.6f * fTemp53;
			float fTemp54 = fRec66[1] + fRec67 + fRec3[1];
			fVec25[IOTA0 & 8191] = fTemp54;
			float fTemp55 = fSlow107 * fVec25[(IOTA0 - iSlow106) & 8191] + fSlow105 * fVec25[(IOTA0 - iSlow103) & 8191] - fRec64[1];
			fRec64[0] = fRec64[1] + fSlow10 * fTemp55;
			float fRec65 = fRec64[1] + fSlow9 * fTemp55;
			float fTemp56 = fSlow108 * fRec65;
			float fTemp57 = fTemp0 - 0.6f * fRec70[1];
			fVec26[IOTA0 & 4095] = fTemp57;
			fRec70[0] = fConst112 * fVec26[(IOTA0 - iConst111) & 4095] + fConst110 * fVec26[(IOTA0 - iConst108) & 4095];
			float fRec71 = 0.6f * fTemp57;
			float fTemp58 = fRec70[1] + fRec71 + fRec11[1];
			fVec27[IOTA0 & 32767] = fTemp58;
			float fTemp59 = fSlow115 * fVec27[(IOTA0 - iSlow114) & 32767] + fSlow113 * fVec27[(IOTA0 - iSlow111) & 32767] - fRec68[1];
			fRec68[0] = fRec68[1] + fSlow10 * fTemp59;
			float fRec69 = fRec68[1] + fSlow9 * fTemp59;
			float fTemp60 = fSlow116 * fRec69;
			float fTemp61 = fTemp0 - 0.6f * fRec74[1];
			fVec28[IOTA0 & 2047] = fTemp61;
			fRec74[0] = fConst120 * fVec28[(IOTA0 - iConst119) & 2047] + fConst118 * fVec28[(IOTA0 - iConst116) & 2047];
			float fRec75 = 0.6f * fTemp61;
			float fTemp62 = fRec74[1] + fRec75 + fRec7[1];
			fVec29[IOTA0 & 16383] = fTemp62;
			float fTemp63 = fSlow123 * fVec29[(IOTA0 - iSlow122) & 16383] + fSlow121 * fVec29[(IOTA0 - iSlow119) & 16383] - fRec72[1];
			fRec72[0] = fRec72[1] + fSlow10 * fTemp63;
			float fRec73 = fRec72[1] + fSlow9 * fTemp63;
			float fTemp64 = fSlow124 * fRec73;
			float fTemp65 = fTemp0 - 0.6f * fRec78[1];
			fVec30[IOTA0 & 4095] = fTemp65;
			fRec78[0] = fConst128 * fVec30[(IOTA0 - iConst127) & 4095] + fConst126 * fVec30[(IOTA0 - iConst124) & 4095];
			float fRec79 = 0.6f * fTemp65;
			float fTemp66 = fRec78[1] + fRec79 + fRec15[1];
			fVec31[IOTA0 & 32767] = fTemp66;
			float fTemp67 = fSlow131 * fVec31[(IOTA0 - iSlow130) & 32767] + fSlow129 * fVec31[(IOTA0 - iSlow127) & 32767] - fRec76[1];
			fRec76[0] = fRec76[1] + fSlow10 * fTemp67;
			float fRec77 = fRec76[1] + fSlow9 * fTemp67;
			float fTemp68 = fSlow132 * fRec77;
			fRec0[0] = 0.25f * (fTemp68 + fTemp64 + fTemp60 + fTemp56 + fTemp52 + fTemp48 + fTemp44 + fTemp40 + fTemp4);
			fRec1[0] = 0.25f * (fTemp40 - (fTemp68 + fTemp64 + fTemp60 + fTemp52 + fTemp4 + fTemp44 + fTemp48 + fTemp56));
			float fTemp69 = fTemp39 + fTemp9 + fTemp31 + fTemp35;
			fRec2[0] = 0.25f * (fTemp52 + fTemp48 + fTemp44 + fTemp27 + fTemp4 - (fTemp68 + fTemp64 + fTemp60 + fTemp69 + fTemp56));
			fRec3[0] = 0.25f * (fTemp68 + fTemp64 + fTemp60 + fTemp27 + fTemp56 - (fTemp52 + fTemp48 + fTemp44 + fTemp69 + fTemp4));
			float fTemp70 = fTemp13 + fTemp26;
			float fTemp71 = fTemp39 + fTemp70 + fTemp35;
			float fTemp72 = fTemp31 + fTemp22 + fTemp9;
			fRec4[0] = 0.25f * (fTemp60 + fTemp56 + fTemp44 + fTemp4 + fTemp72 - (fTemp68 + fTemp64 + fTemp52 + fTemp48 + fTemp71));
			fRec5[0] = 0.25f * (fTemp68 + fTemp64 + fTemp52 + fTemp48 + fTemp72 - (fTemp60 + fTemp56 + fTemp44 + fTemp4 + fTemp71));
			float fTemp73 = fTemp31 + fTemp70 + fTemp9;
			float fTemp74 = fTemp39 + fTemp22 + fTemp35;
			fRec6[0] = 0.25f * (fTemp68 + fTemp64 + fTemp44 + fTemp4 + fTemp74 - (fTemp60 + fTemp56 + fTemp52 + fTemp48 + fTemp73));
			fRec7[0] = 0.25f * (fTemp60 + fTemp56 + fTemp52 + fTemp48 + fTemp74 - (fTemp68 + fTemp64 + fTemp44 + fTemp4 + fTemp73));
			float fTemp75 = fTemp17 + fTemp26;
			float fTemp76 = fTemp39 + fTemp31 + fTemp75;
			float fTemp77 = fTemp21 + fTemp13;
			float fTemp78 = fTemp35 + fTemp9 + fTemp77;
			fRec8[0] = 0.25f * (fTemp64 + fTemp56 + fTemp48 + fTemp4 + fTemp78 - (fTemp68 + fTemp60 + fTemp52 + fTemp44 + fTemp76));
			fRec9[0] = 0.25f * (fTemp68 + fTemp60 + fTemp52 + fTemp44 + fTemp78 - (fTemp64 + fTemp56 + fTemp48 + fTemp4 + fTemp76));
			float fTemp79 = fTemp35 + fTemp9 + fTemp75;
			float fTemp80 = fTemp39 + fTemp31 + fTemp77;
			fRec10[0] = 0.25f * (fTemp68 + fTemp60 + fTemp48 + fTemp4 + fTemp80 - (fTemp64 + fTemp56 + fTemp52 + fTemp44 + fTemp79));
			fRec11[0] = 0.25f * (fTemp64 + fTemp56 + fTemp52 + fTemp44 + fTemp80 - (fTemp68 + fTemp60 + fTemp48 + fTemp4 + fTemp79));
			float fTemp81 = fTemp17 + fTemp13;
			float fTemp82 = fTemp35 + fTemp31 + fTemp81;
			float fTemp83 = fTemp21 + fTemp26;
			float fTemp84 = fTemp39 + fTemp9 + fTemp83;
			fRec12[0] = 0.25f * (fTemp68 + fTemp56 + fTemp52 + fTemp4 + fTemp84 - (fTemp64 + fTemp60 + fTemp48 + fTemp44 + fTemp82));
			fRec13[0] = 0.25f * (fTemp64 + fTemp60 + fTemp48 + fTemp44 + fTemp84 - (fTemp68 + fTemp56 + fTemp52 + fTemp4 + fTemp82));
			float fTemp85 = fTemp39 + fTemp9 + fTemp81;
			float fTemp86 = fTemp35 + fTemp31 + fTemp83;
			fRec14[0] = 0.25f * (fTemp64 + fTemp60 + fTemp52 + fTemp4 + fTemp86 - (fTemp68 + fTemp56 + fTemp48 + fTemp44 + fTemp85));
			fRec15[0] = 0.25f * (fTemp68 + fTemp56 + fTemp48 + fTemp44 + fTemp86 - (fTemp64 + fTemp60 + fTemp52 + fTemp4 + fTemp85));
			output0[i0] = FAUSTFLOAT(fSlow134 * fTemp5 + fSlow133 * (fRec0[0] + fRec2[0] + fRec4[0] + fRec6[0] + fRec8[0] + fRec10[0] + fRec12[0] + fRec14[0]));
			output1[i0] = FAUSTFLOAT(fSlow134 * fTemp0 + fSlow133 * (fRec1[0] + fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0] + fRec11[0] + fRec13[0] + fRec15[0]));
			IOTA0 = IOTA0 + 1;
			fRec18[1] = fRec18[0];
			fRec16[1] = fRec16[0];
			fRec22[1] = fRec22[0];
			fRec20[1] = fRec20[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec30[1] = fRec30[0];
			fRec28[1] = fRec28[0];
			fRec34[1] = fRec34[0];
			fRec32[1] = fRec32[0];
			fRec38[1] = fRec38[0];
			fRec36[1] = fRec36[0];
			fRec42[1] = fRec42[0];
			fRec40[1] = fRec40[0];
			fRec46[1] = fRec46[0];
			fRec44[1] = fRec44[0];
			fRec50[1] = fRec50[0];
			fRec48[1] = fRec48[0];
			fRec54[1] = fRec54[0];
			fRec52[1] = fRec52[0];
			fRec58[1] = fRec58[0];
			fRec56[1] = fRec56[0];
			fRec62[1] = fRec62[0];
			fRec60[1] = fRec60[0];
			fRec66[1] = fRec66[0];
			fRec64[1] = fRec64[0];
			fRec70[1] = fRec70[0];
			fRec68[1] = fRec68[0];
			fRec74[1] = fRec74[0];
			fRec72[1] = fRec72[0];
			fRec78[1] = fRec78[0];
			fRec76[1] = fRec76[0];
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
dsp* makeFr_cellar()    { return new Fr_cellar(); }

class Fr_cathedraSIG0 {
  private:
	int iVec3[2];
	int iRec22[2];
  public:
	int getNumInputsFr_cathedraSIG0() {
		return 0;
	}
	int getNumOutputsFr_cathedraSIG0() {
		return 1;
	}
	void instanceInitFr_cathedraSIG0(int sample_rate) {
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iVec3[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec22[l7] = 0;
		}
	}
	void fillFr_cathedraSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec3[0] = 1;
			iRec22[0] = (iVec3[1] + iRec22[1]) % 65536;
			table[i1] = std::cos(9.58738e-05f * float(iRec22[0]));
			iVec3[1] = iVec3[0];
			iRec22[1] = iRec22[0];
		}
	}
};
static Fr_cathedraSIG0* newFr_cathedraSIG0() { return (Fr_cathedraSIG0*)new Fr_cathedraSIG0(); }
static void deleteFr_cathedraSIG0(Fr_cathedraSIG0* dsp) { delete dsp; }
class Fr_cathedraSIG1 {
  private:
	int iVec4[2];
	int iRec25[2];
  public:
	int getNumInputsFr_cathedraSIG1() {
		return 0;
	}
	int getNumOutputsFr_cathedraSIG1() {
		return 1;
	}
	void instanceInitFr_cathedraSIG1(int sample_rate) {
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iVec4[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec25[l11] = 0;
		}
	}
	void fillFr_cathedraSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec4[0] = 1;
			iRec25[0] = (iVec4[1] + iRec25[1]) % 65536;
			table[i2] = std::sin(9.58738e-05f * float(iRec25[0]));
			iVec4[1] = iVec4[0];
			iRec25[1] = iRec25[0];
		}
	}
};
static Fr_cathedraSIG1* newFr_cathedraSIG1() { return (Fr_cathedraSIG1*)new Fr_cathedraSIG1(); }
static void deleteFr_cathedraSIG1(Fr_cathedraSIG1* dsp) { delete dsp; }
static float ftbl0Fr_cathedraSIG0[65536];
static float ftbl1Fr_cathedraSIG1[65536];
class Fr_cathedra : public dsp {
 private:
	int iVec0[2];
	int fSampleRate;
	float fConst0;
	float fConst2;
	float fConst3;
	float fRec20[2];
	int IOTA0;
	float fRec21[16384];
	int iConst5;
	float fConst6;
	float fConst7;
	int iConst10;
	float fConst12;
	int iConst13;
	float fConst14;
	float fVec1[512];
	int iConst17;
	float fConst19;
	int iConst20;
	float fConst21;
	float fRec18[2];
	float fVec2[16384];
	int iConst25;
	int iConst26;
	int iRec23[2];
	int iRec24[2];
	FAUSTFLOAT fHslider0;
	float fConst27;
	FAUSTFLOAT fHslider1;
	float fConst28;
	float fRec16[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fRec30[2];
	float fRec31[65536];
	FAUSTFLOAT fHslider4;
	float fVec5[1024];
	int iConst31;
	float fConst33;
	int iConst34;
	float fConst35;
	float fRec28[2];
	float fVec6[32768];
	int iConst39;
	int iConst40;
	int iRec32[2];
	int iRec33[2];
	float fConst41;
	float fRec26[2];
	float fVec7[1024];
	int iConst44;
	float fConst46;
	int iConst47;
	float fConst48;
	float fRec36[2];
	float fVec8[32768];
	int iConst52;
	int iConst53;
	int iRec38[2];
	int iRec39[2];
	float fConst54;
	float fRec34[2];
	float fVec9[2048];
	int iConst57;
	float fConst59;
	int iConst60;
	float fConst61;
	float fRec42[2];
	float fVec10[65536];
	int iConst65;
	int iConst66;
	int iRec44[2];
	int iRec45[2];
	float fConst67;
	float fRec40[2];
	float fVec11[256];
	int iConst70;
	float fConst72;
	int iConst73;
	float fConst74;
	float fRec48[2];
	float fVec12[16384];
	int iConst78;
	int iConst79;
	int iRec50[2];
	int iRec51[2];
	float fConst80;
	float fRec46[2];
	float fVec13[4096];
	int iConst83;
	float fConst85;
	int iConst86;
	float fConst87;
	float fRec54[2];
	float fVec14[65536];
	int iConst91;
	int iConst92;
	int iRec56[2];
	int iRec57[2];
	float fConst93;
	float fRec52[2];
	float fVec15[2048];
	int iConst96;
	float fConst98;
	int iConst99;
	float fConst100;
	float fRec60[2];
	float fVec16[65536];
	int iConst104;
	int iConst105;
	int iRec62[2];
	int iRec63[2];
	float fConst106;
	float fRec58[2];
	float fVec17[2048];
	int iConst109;
	float fConst111;
	int iConst112;
	float fConst113;
	float fRec66[2];
	float fVec18[65536];
	int iConst117;
	int iConst118;
	int iRec68[2];
	int iRec69[2];
	float fConst119;
	float fRec64[2];
	float fVec19[4096];
	int iConst122;
	float fConst124;
	int iConst125;
	float fConst126;
	float fRec72[2];
	float fVec20[65536];
	int iConst130;
	int iConst131;
	int iRec74[2];
	int iRec75[2];
	float fConst132;
	float fRec70[2];
	float fVec21[2048];
	int iConst135;
	float fConst137;
	int iConst138;
	float fConst139;
	float fRec78[2];
	float fVec22[65536];
	int iConst143;
	int iConst144;
	int iRec80[2];
	int iRec81[2];
	float fConst145;
	float fRec76[2];
	float fVec23[2048];
	int iConst148;
	float fConst150;
	int iConst151;
	float fConst152;
	float fRec84[2];
	float fVec24[32768];
	int iConst156;
	int iConst157;
	int iRec86[2];
	int iRec87[2];
	float fConst158;
	float fRec82[2];
	float fVec25[4096];
	int iConst161;
	float fConst163;
	int iConst164;
	float fConst165;
	float fRec90[2];
	float fVec26[65536];
	int iConst169;
	int iConst170;
	int iRec92[2];
	int iRec93[2];
	float fConst171;
	float fRec88[2];
	float fVec27[1024];
	int iConst174;
	float fConst176;
	int iConst177;
	float fConst178;
	float fRec96[2];
	float fVec28[32768];
	int iConst182;
	int iConst183;
	int iRec98[2];
	int iRec99[2];
	float fConst184;
	float fRec94[2];
	float fVec29[4096];
	int iConst187;
	float fConst189;
	int iConst190;
	float fConst191;
	float fRec102[2];
	float fVec30[65536];
	int iConst195;
	int iConst196;
	int iRec104[2];
	int iRec105[2];
	float fConst197;
	float fRec100[2];
	float fVec31[2048];
	int iConst200;
	float fConst202;
	int iConst203;
	float fConst204;
	float fRec108[2];
	float fVec32[65536];
	int iConst208;
	int iConst209;
	int iRec110[2];
	int iRec111[2];
	float fConst210;
	float fRec106[2];
	float fVec33[4096];
	int iConst213;
	float fConst215;
	int iConst216;
	float fConst217;
	float fRec114[2];
	float fVec34[65536];
	int iConst221;
	int iConst222;
	int iRec116[2];
	int iRec117[2];
	float fConst223;
	float fRec112[2];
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
	FAUSTFLOAT fHslider5;
 public:
	Fr_cathedra() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fr_cathedraSIG0* sig0 = newFr_cathedraSIG0();
		sig0->instanceInitFr_cathedraSIG0(sample_rate);
		sig0->fillFr_cathedraSIG0(65536, ftbl0Fr_cathedraSIG0);
		Fr_cathedraSIG1* sig1 = newFr_cathedraSIG1();
		sig1->instanceInitFr_cathedraSIG1(sample_rate);
		sig1->fillFr_cathedraSIG1(65536, ftbl1Fr_cathedraSIG1);
		deleteFr_cathedraSIG0(sig0);
		deleteFr_cathedraSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(565.4867f / fConst0, 1.5676547f)));
		fConst2 = std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst1 * fConst2;
		float fConst4 = 0.5f * fConst0;
		iConst5 = int(fConst4) + 1;
		fConst6 = float(iConst5);
		fConst7 = fConst4 + -2.0f;
		float fConst8 = std::max<float>(0.0f, std::min<float>(0.05f * fConst0, fConst7));
		int iConst9 = int(std::min<float>(fConst6, fConst8));
		iConst10 = std::min<int>(iConst5, std::max<int>(0, iConst9 + 1));
		float fConst11 = std::floor(fConst8);
		fConst12 = fConst8 - fConst11;
		iConst13 = std::min<int>(iConst5, std::max<int>(0, iConst9));
		fConst14 = fConst11 + (1.0f - fConst8);
		float fConst15 = std::max<float>(0.0f, 0.0018333333f * fConst0 + -1.0f);
		int iConst16 = int(std::min<float>(4097.0f, fConst15));
		iConst17 = std::min<int>(4097, std::max<int>(0, iConst16 + 1));
		float fConst18 = std::floor(fConst15);
		fConst19 = fConst15 - fConst18;
		iConst20 = std::min<int>(4097, std::max<int>(0, iConst16));
		fConst21 = fConst18 + (1.0f - fConst15);
		float fConst22 = 0.321f / fConst0;
		float fConst23 = 1.0737418e+09f * (fConst22 - std::rint(fConst22));
		float fConst24 = std::floor(fConst23);
		iConst25 = int(16777216.0f * (fConst23 - fConst24));
		iConst26 = int(fConst24);
		fConst27 = 0.022761313f * fConst0;
		fConst28 = 3.1415927f / fConst0;
		float fConst29 = std::max<float>(0.0f, 0.0028125f * fConst0 + -1.0f);
		int iConst30 = int(std::min<float>(4097.0f, fConst29));
		iConst31 = std::min<int>(4097, std::max<int>(0, iConst30 + 1));
		float fConst32 = std::floor(fConst29);
		fConst33 = fConst29 - fConst32;
		iConst34 = std::min<int>(4097, std::max<int>(0, iConst30));
		fConst35 = fConst32 + (1.0f - fConst29);
		float fConst36 = 0.342f / fConst0;
		float fConst37 = 1.0737418e+09f * (fConst36 - std::rint(fConst36));
		float fConst38 = std::floor(fConst37);
		iConst39 = int(16777216.0f * (fConst37 - fConst38));
		iConst40 = int(fConst38);
		fConst41 = 0.026331104f * fConst0;
		float fConst42 = std::max<float>(0.0f, 0.0047708335f * fConst0 + -1.0f);
		int iConst43 = int(std::min<float>(4097.0f, fConst42));
		iConst44 = std::min<int>(4097, std::max<int>(0, iConst43 + 1));
		float fConst45 = std::floor(fConst42);
		fConst46 = fConst42 - fConst45;
		iConst47 = std::min<int>(4097, std::max<int>(0, iConst43));
		fConst48 = fConst45 + (1.0f - fConst42);
		float fConst49 = 0.384f / fConst0;
		float fConst50 = 1.0737418e+09f * (fConst49 - std::rint(fConst49));
		float fConst51 = std::floor(fConst50);
		iConst52 = int(16777216.0f * (fConst50 - fConst51));
		iConst53 = int(fConst51);
		fConst54 = 0.03629805f * fConst0;
		float fConst55 = std::max<float>(0.0f, 0.0086875f * fConst0 + -1.0f);
		int iConst56 = int(std::min<float>(4097.0f, fConst55));
		iConst57 = std::min<int>(4097, std::max<int>(0, iConst56 + 1));
		float fConst58 = std::floor(fConst55);
		fConst59 = fConst55 - fConst58;
		iConst60 = std::min<int>(4097, std::max<int>(0, iConst56));
		fConst61 = fConst58 + (1.0f - fConst55);
		float fConst62 = 0.468f / fConst0;
		float fConst63 = 1.0737418e+09f * (fConst62 - std::rint(fConst62));
		float fConst64 = std::floor(fConst63);
		iConst65 = int(16777216.0f * (fConst63 - fConst64));
		iConst66 = int(fConst64);
		fConst67 = 0.06896815f * fConst0;
		float fConst68 = std::max<float>(0.0f, 0.0008541667f * fConst0 + -1.0f);
		int iConst69 = int(std::min<float>(4097.0f, fConst68));
		iConst70 = std::min<int>(4097, std::max<int>(0, iConst69 + 1));
		float fConst71 = std::floor(fConst68);
		fConst72 = fConst68 - fConst71;
		iConst73 = std::min<int>(4097, std::max<int>(0, iConst69));
		fConst74 = fConst71 + (1.0f - fConst68);
		float fConst75 = 0.3f / fConst0;
		float fConst76 = 1.0737418e+09f * (fConst75 - std::rint(fConst75));
		float fConst77 = std::floor(fConst76);
		iConst78 = int(16777216.0f * (fConst76 - fConst77));
		iConst79 = int(fConst77);
		fConst80 = 0.0191f * fConst0;
		float fConst81 = std::max<float>(0.0f, 0.012604167f * fConst0 + -1.0f);
		int iConst82 = int(std::min<float>(4097.0f, fConst81));
		iConst83 = std::min<int>(4097, std::max<int>(0, iConst82 + 1));
		float fConst84 = std::floor(fConst81);
		fConst85 = fConst81 - fConst84;
		iConst86 = std::min<int>(4097, std::max<int>(0, iConst82));
		fConst87 = fConst84 + (1.0f - fConst81);
		float fConst88 = 0.552f / fConst0;
		float fConst89 = 1.0737418e+09f * (fConst88 - std::rint(fConst88));
		float fConst90 = std::floor(fConst89);
		iConst91 = int(16777216.0f * (fConst89 - fConst90));
		iConst92 = int(fConst90);
		fConst93 = 0.12724777f * fConst0;
		float fConst94 = std::max<float>(0.0f, 0.010645834f * fConst0 + -1.0f);
		int iConst95 = int(std::min<float>(4097.0f, fConst94));
		iConst96 = std::min<int>(4097, std::max<int>(0, iConst95 + 1));
		float fConst97 = std::floor(fConst94);
		fConst98 = fConst94 - fConst97;
		iConst99 = std::min<int>(4097, std::max<int>(0, iConst95));
		fConst100 = fConst97 + (1.0f - fConst94);
		float fConst101 = 0.51f / fConst0;
		float fConst102 = 1.0737418e+09f * (fConst101 - std::rint(fConst101));
		float fConst103 = std::floor(fConst102);
		iConst104 = int(16777216.0f * (fConst102 - fConst103));
		iConst105 = int(fConst103);
		fConst106 = 0.0923062f * fConst0;
		float fConst107 = std::max<float>(0.0f, 0.0067291665f * fConst0 + -1.0f);
		int iConst108 = int(std::min<float>(4097.0f, fConst107));
		iConst109 = std::min<int>(4097, std::max<int>(0, iConst108 + 1));
		float fConst110 = std::floor(fConst107);
		fConst111 = fConst107 - fConst110;
		iConst112 = std::min<int>(4097, std::max<int>(0, iConst108));
		fConst113 = fConst110 + (1.0f - fConst107);
		float fConst114 = 0.426f / fConst0;
		float fConst115 = 1.0737418e+09f * (fConst114 - std::rint(fConst114));
		float fConst116 = std::floor(fConst115);
		iConst117 = int(16777216.0f * (fConst115 - fConst116));
		iConst118 = int(fConst116);
		fConst119 = 0.050035283f * fConst0;
		float fConst120 = std::max<float>(0.0f, 0.0145625f * fConst0 + -1.0f);
		int iConst121 = int(std::min<float>(4097.0f, fConst120));
		iConst122 = std::min<int>(4097, std::max<int>(0, iConst121 + 1));
		float fConst123 = std::floor(fConst120);
		fConst124 = fConst120 - fConst123;
		iConst125 = std::min<int>(4097, std::max<int>(0, iConst121));
		fConst126 = fConst123 + (1.0f - fConst120);
		float fConst127 = 0.594f / fConst0;
		float fConst128 = 1.0737418e+09f * (fConst127 - std::rint(fConst127));
		float fConst129 = std::floor(fConst128);
		iConst130 = int(16777216.0f * (fConst128 - fConst129));
		iConst131 = int(fConst129);
		fConst132 = 0.17540753f * fConst0;
		float fConst133 = std::max<float>(0.0f, 0.009666666f * fConst0 + -1.0f);
		int iConst134 = int(std::min<float>(4097.0f, fConst133));
		iConst135 = std::min<int>(4097, std::max<int>(0, iConst134 + 1));
		float fConst136 = std::floor(fConst133);
		fConst137 = fConst133 - fConst136;
		iConst138 = std::min<int>(4097, std::max<int>(0, iConst134));
		fConst139 = fConst136 + (1.0f - fConst133);
		float fConst140 = 0.489f / fConst0;
		float fConst141 = 1.0737418e+09f * (fConst140 - std::rint(fConst140));
		float fConst142 = std::floor(fConst141);
		iConst143 = int(16777216.0f * (fConst141 - fConst142));
		iConst144 = int(fConst142);
		fConst145 = 0.07979346f * fConst0;
		float fConst146 = std::max<float>(0.0f, 0.00575f * fConst0 + -1.0f);
		int iConst147 = int(std::min<float>(4097.0f, fConst146));
		iConst148 = std::min<int>(4097, std::max<int>(0, iConst147 + 1));
		float fConst149 = std::floor(fConst146);
		fConst150 = fConst146 - fConst149;
		iConst151 = std::min<int>(4097, std::max<int>(0, iConst147));
		fConst152 = fConst149 + (1.0f - fConst146);
		float fConst153 = 0.405f / fConst0;
		float fConst154 = 1.0737418e+09f * (fConst153 - std::rint(fConst153));
		float fConst155 = std::floor(fConst154);
		iConst156 = int(16777216.0f * (fConst154 - fConst155));
		iConst157 = int(fConst155);
		fConst158 = 0.041988824f * fConst0;
		float fConst159 = std::max<float>(0.0f, 0.013583333f * fConst0 + -1.0f);
		int iConst160 = int(std::min<float>(4097.0f, fConst159));
		iConst161 = std::min<int>(4097, std::max<int>(0, iConst160 + 1));
		float fConst162 = std::floor(fConst159);
		fConst163 = fConst159 - fConst162;
		iConst164 = std::min<int>(4097, std::max<int>(0, iConst160));
		fConst165 = fConst162 + (1.0f - fConst159);
		float fConst166 = 0.573f / fConst0;
		float fConst167 = 1.0737418e+09f * (fConst166 - std::rint(fConst166));
		float fConst168 = std::floor(fConst167);
		iConst169 = int(16777216.0f * (fConst167 - fConst168));
		iConst170 = int(fConst168);
		fConst171 = 0.14719476f * fConst0;
		float fConst172 = std::max<float>(0.0f, 0.0037916666f * fConst0 + -1.0f);
		int iConst173 = int(std::min<float>(4097.0f, fConst172));
		iConst174 = std::min<int>(4097, std::max<int>(0, iConst173 + 1));
		float fConst175 = std::floor(fConst172);
		fConst176 = fConst172 - fConst175;
		iConst177 = std::min<int>(4097, std::max<int>(0, iConst173));
		fConst178 = fConst175 + (1.0f - fConst172);
		float fConst179 = 0.363f / fConst0;
		float fConst180 = 1.0737418e+09f * (fConst179 - std::rint(fConst179));
		float fConst181 = std::floor(fConst180);
		iConst182 = int(16777216.0f * (fConst180 - fConst181));
		iConst183 = int(fConst181);
		fConst184 = 0.031374544f * fConst0;
		float fConst185 = std::max<float>(0.0f, 0.011625f * fConst0 + -1.0f);
		int iConst186 = int(std::min<float>(4097.0f, fConst185));
		iConst187 = std::min<int>(4097, std::max<int>(0, iConst186 + 1));
		float fConst188 = std::floor(fConst185);
		fConst189 = fConst185 - fConst188;
		iConst190 = std::min<int>(4097, std::max<int>(0, iConst186));
		fConst191 = fConst188 + (1.0f - fConst185);
		float fConst192 = 0.531f / fConst0;
		float fConst193 = 1.0737418e+09f * (fConst192 - std::rint(fConst192));
		float fConst194 = std::floor(fConst193);
		iConst195 = int(16777216.0f * (fConst193 - fConst194));
		iConst196 = int(fConst194);
		fConst197 = 0.109989785f * fConst0;
		float fConst198 = std::max<float>(0.0f, 0.0077083334f * fConst0 + -1.0f);
		int iConst199 = int(std::min<float>(4097.0f, fConst198));
		iConst200 = std::min<int>(4097, std::max<int>(0, iConst199 + 1));
		float fConst201 = std::floor(fConst198);
		fConst202 = fConst198 - fConst201;
		iConst203 = std::min<int>(4097, std::max<int>(0, iConst199));
		fConst204 = fConst201 + (1.0f - fConst198);
		float fConst205 = 0.447f / fConst0;
		float fConst206 = 1.0737418e+09f * (fConst205 - std::rint(fConst205));
		float fConst207 = std::floor(fConst206);
		iConst208 = int(16777216.0f * (fConst206 - fConst207));
		iConst209 = int(fConst207);
		fConst210 = 0.05788435f * fConst0;
		float fConst211 = std::max<float>(0.0f, 0.015541667f * fConst0 + -1.0f);
		int iConst212 = int(std::min<float>(4097.0f, fConst211));
		iConst213 = std::min<int>(4097, std::max<int>(0, iConst212 + 1));
		float fConst214 = std::floor(fConst211);
		fConst215 = fConst211 - fConst214;
		iConst216 = std::min<int>(4097, std::max<int>(0, iConst212));
		fConst217 = fConst214 + (1.0f - fConst211);
		float fConst218 = 0.615f / fConst0;
		float fConst219 = 1.0737418e+09f * (fConst218 - std::rint(fConst218));
		float fConst220 = std::floor(fConst219);
		iConst221 = int(16777216.0f * (fConst219 - fConst220));
		iConst222 = int(fConst220);
		fConst223 = 0.20292002f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.0f);
		fHslider1 = FAUSTFLOAT(5e+03f);
		fHslider2 = FAUSTFLOAT(7.0f);
		fHslider3 = FAUSTFLOAT(1.8e+02f);
		fHslider4 = FAUSTFLOAT(0.04f);
		fHslider5 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec20[l1] = 0.0f;
		}
		IOTA0 = 0;
		for (int l2 = 0; l2 < 16384; l2 = l2 + 1) {
			fRec21[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 512; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec18[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 16384; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec23[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec24[l9] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec16[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec30[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 65536; l14 = l14 + 1) {
			fRec31[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 1024; l15 = l15 + 1) {
			fVec5[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec28[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 32768; l17 = l17 + 1) {
			fVec6[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec32[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec33[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec26[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 1024; l21 = l21 + 1) {
			fVec7[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec36[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 32768; l23 = l23 + 1) {
			fVec8[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			iRec38[l24] = 0;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec39[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec34[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2048; l27 = l27 + 1) {
			fVec9[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec42[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 65536; l29 = l29 + 1) {
			fVec10[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			iRec44[l30] = 0;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			iRec45[l31] = 0;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec40[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 256; l33 = l33 + 1) {
			fVec11[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec48[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 16384; l35 = l35 + 1) {
			fVec12[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			iRec50[l36] = 0;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			iRec51[l37] = 0;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec46[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 4096; l39 = l39 + 1) {
			fVec13[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec54[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 65536; l41 = l41 + 1) {
			fVec14[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			iRec56[l42] = 0;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			iRec57[l43] = 0;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec52[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2048; l45 = l45 + 1) {
			fVec15[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec60[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 65536; l47 = l47 + 1) {
			fVec16[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			iRec62[l48] = 0;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			iRec63[l49] = 0;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec58[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2048; l51 = l51 + 1) {
			fVec17[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec66[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 65536; l53 = l53 + 1) {
			fVec18[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			iRec68[l54] = 0;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			iRec69[l55] = 0;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec64[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 4096; l57 = l57 + 1) {
			fVec19[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec72[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 65536; l59 = l59 + 1) {
			fVec20[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			iRec74[l60] = 0;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			iRec75[l61] = 0;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec70[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2048; l63 = l63 + 1) {
			fVec21[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec78[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 65536; l65 = l65 + 1) {
			fVec22[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			iRec80[l66] = 0;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			iRec81[l67] = 0;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec76[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2048; l69 = l69 + 1) {
			fVec23[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec84[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 32768; l71 = l71 + 1) {
			fVec24[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			iRec86[l72] = 0;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			iRec87[l73] = 0;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec82[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 4096; l75 = l75 + 1) {
			fVec25[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec90[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 65536; l77 = l77 + 1) {
			fVec26[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			iRec92[l78] = 0;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			iRec93[l79] = 0;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec88[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 1024; l81 = l81 + 1) {
			fVec27[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec96[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 32768; l83 = l83 + 1) {
			fVec28[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			iRec98[l84] = 0;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			iRec99[l85] = 0;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec94[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 4096; l87 = l87 + 1) {
			fVec29[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec102[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 65536; l89 = l89 + 1) {
			fVec30[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			iRec104[l90] = 0;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			iRec105[l91] = 0;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec100[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2048; l93 = l93 + 1) {
			fVec31[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec108[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 65536; l95 = l95 + 1) {
			fVec32[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			iRec110[l96] = 0;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			iRec111[l97] = 0;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			fRec106[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 4096; l99 = l99 + 1) {
			fVec33[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = l100 + 1) {
			fRec114[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 65536; l101 = l101 + 1) {
			fVec34[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = l102 + 1) {
			iRec116[l102] = 0;
		}
		for (int l103 = 0; l103 < 2; l103 = l103 + 1) {
			iRec117[l103] = 0;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			fRec112[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = l105 + 1) {
			fRec0[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = l106 + 1) {
			fRec1[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec2[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = l108 + 1) {
			fRec3[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 2; l109 = l109 + 1) {
			fRec4[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 2; l110 = l110 + 1) {
			fRec5[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = l111 + 1) {
			fRec6[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			fRec7[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = l113 + 1) {
			fRec8[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 2; l114 = l114 + 1) {
			fRec9[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 2; l115 = l115 + 1) {
			fRec10[l115] = 0.0f;
		}
		for (int l116 = 0; l116 < 2; l116 = l116 + 1) {
			fRec11[l116] = 0.0f;
		}
		for (int l117 = 0; l117 < 2; l117 = l117 + 1) {
			fRec12[l117] = 0.0f;
		}
		for (int l118 = 0; l118 < 2; l118 = l118 + 1) {
			fRec13[l118] = 0.0f;
		}
		for (int l119 = 0; l119 < 2; l119 = l119 + 1) {
			fRec14[l119] = 0.0f;
		}
		for (int l120 = 0; l120 < 2; l120 = l120 + 1) {
			fRec15[l120] = 0.0f;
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
	virtual Fr_cathedra* clone() {
		return new Fr_cathedra();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider5, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider5, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Low cut", &fHslider3, FAUSTFLOAT(1.8e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(0.78f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "unit", "s");
		ui_interface->addHorizontalSlider("Predelay", &fHslider4, FAUSTFLOAT(0.04f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0002f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider2, FAUSTFLOAT(7.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.029f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Size", &fHslider0, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.8f), FAUSTFLOAT(3.5f), FAUSTFLOAT(0.0027f));
		ui_interface->declare(&fHslider1, "6", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Damping", &fHslider1, FAUSTFLOAT(5e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(1.5e+04f), FAUSTFLOAT(14.0f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst27 * fSlow0;
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst28 * float(fHslider1), 1.5676547f)));
		float fSlow3 = fSlow2 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 + 1.0f));
		float fSlow4 = 2.0f * fSlow3;
		float fSlow5 = fSlow0 / float(fHslider2);
		float fSlow6 = std::pow(0.001f, 0.022761313f * fSlow5);
		float fSlow7 = std::tan(std::max<float>(0.0f, std::min<float>(fConst28 * float(fHslider3), 1.5676547f)));
		float fSlow8 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow7 + 1.0f));
		float fSlow9 = 2.0f * fSlow7 * fSlow8;
		float fSlow10 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider4), fConst7));
		int iSlow11 = int(std::min<float>(fConst6, fSlow10));
		int iSlow12 = std::min<int>(iConst5, std::max<int>(0, iSlow11 + 1));
		float fSlow13 = std::floor(fSlow10);
		float fSlow14 = fSlow10 - fSlow13;
		int iSlow15 = std::min<int>(iConst5, std::max<int>(0, iSlow11));
		float fSlow16 = fSlow13 + (1.0f - fSlow10);
		float fSlow17 = fConst41 * fSlow0;
		float fSlow18 = std::pow(0.001f, 0.026331104f * fSlow5);
		float fSlow19 = fConst54 * fSlow0;
		float fSlow20 = std::pow(0.001f, 0.03629805f * fSlow5);
		float fSlow21 = fConst67 * fSlow0;
		float fSlow22 = std::pow(0.001f, 0.06896815f * fSlow5);
		float fSlow23 = fConst80 * fSlow0;
		float fSlow24 = std::pow(0.001f, 0.0191f * fSlow5);
		float fSlow25 = fConst93 * fSlow0;
		float fSlow26 = std::pow(0.001f, 0.12724777f * fSlow5);
		float fSlow27 = fConst106 * fSlow0;
		float fSlow28 = std::pow(0.001f, 0.0923062f * fSlow5);
		float fSlow29 = fConst119 * fSlow0;
		float fSlow30 = std::pow(0.001f, 0.050035283f * fSlow5);
		float fSlow31 = fConst132 * fSlow0;
		float fSlow32 = std::pow(0.001f, 0.17540753f * fSlow5);
		float fSlow33 = fConst145 * fSlow0;
		float fSlow34 = std::pow(0.001f, 0.07979346f * fSlow5);
		float fSlow35 = fConst158 * fSlow0;
		float fSlow36 = std::pow(0.001f, 0.041988824f * fSlow5);
		float fSlow37 = fConst171 * fSlow0;
		float fSlow38 = std::pow(0.001f, 0.14719476f * fSlow5);
		float fSlow39 = fConst184 * fSlow0;
		float fSlow40 = std::pow(0.001f, 0.031374544f * fSlow5);
		float fSlow41 = fConst197 * fSlow0;
		float fSlow42 = std::pow(0.001f, 0.109989785f * fSlow5);
		float fSlow43 = fConst210 * fSlow0;
		float fSlow44 = std::pow(0.001f, 0.05788435f * fSlow5);
		float fSlow45 = fConst223 * fSlow0;
		float fSlow46 = std::pow(0.001f, 0.20292002f * fSlow5);
		float fSlow47 = float(fHslider5);
		float fSlow48 = 1.0f - fSlow47;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = float(input1[i0]);
			float fTemp1 = fTemp0 - fRec20[1];
			fRec20[0] = fRec20[1] + fConst3 * fTemp1;
			fRec21[IOTA0 & 16383] = fConst2 * fTemp1;
			float fTemp2 = fConst14 * fRec21[(IOTA0 - iConst13) & 16383] + fConst12 * fRec21[(IOTA0 - iConst10) & 16383];
			float fTemp3 = fTemp2 - 0.6f * fRec18[1];
			fVec1[IOTA0 & 511] = fTemp3;
			fRec18[0] = fConst21 * fVec1[(IOTA0 - iConst20) & 511] + fConst19 * fVec1[(IOTA0 - iConst17) & 511];
			float fRec19 = 0.6f * fTemp3;
			float fTemp4 = fRec18[1] + fRec19 + fRec1[1];
			fVec2[IOTA0 & 16383] = fTemp4;
			int iTemp5 = 1 - iVec0[1];
			int iTemp6 = iConst25 + iRec24[1];
			iRec23[0] = ((iTemp5) ? 0 : (iConst26 + iRec23[1] + (iTemp6 >> 24)) & 1073741823);
			iRec24[0] = ((iTemp5) ? 0 : iTemp6 & 16777215);
			int iTemp7 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec23[0] >> 6)), 65535));
			float fTemp8 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow1 + 1e+01f * (0.5403023f * ftbl1Fr_cathedraSIG1[iTemp7] + 0.84147096f * ftbl0Fr_cathedraSIG0[iTemp7] + 1.0f)));
			int iTemp9 = int(std::min<float>(65537.0f, fTemp8));
			float fTemp10 = std::floor(fTemp8);
			float fTemp11 = fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp9))) & 16383] * (fTemp10 + (1.0f - fTemp8)) + (fTemp8 - fTemp10) * fVec2[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp9 + 1))) & 16383] - fRec16[1];
			fRec16[0] = fRec16[1] + fSlow4 * fTemp11;
			float fRec17 = fRec16[1] + fSlow3 * fTemp11;
			float fTemp12 = fSlow6 * fRec17;
			float fTemp13 = float(input0[i0]);
			float fTemp14 = fTemp13 - fRec30[1];
			fRec30[0] = fRec30[1] + fSlow9 * fTemp14;
			fRec31[IOTA0 & 65535] = fSlow8 * fTemp14;
			float fTemp15 = fSlow16 * fRec31[(IOTA0 - iSlow15) & 65535] + fSlow14 * fRec31[(IOTA0 - iSlow12) & 65535];
			float fTemp16 = fTemp15 - 0.6f * fRec28[1];
			fVec5[IOTA0 & 1023] = fTemp16;
			fRec28[0] = fConst35 * fVec5[(IOTA0 - iConst34) & 1023] + fConst33 * fVec5[(IOTA0 - iConst31) & 1023];
			float fRec29 = 0.6f * fTemp16;
			float fTemp17 = fRec28[1] + fRec29 + fRec2[1];
			fVec6[IOTA0 & 32767] = fTemp17;
			int iTemp18 = iConst39 + iRec33[1];
			iRec32[0] = ((iTemp5) ? 0 : (iConst40 + iRec32[1] + (iTemp18 >> 24)) & 1073741823);
			iRec33[0] = ((iTemp5) ? 0 : iTemp18 & 16777215);
			int iTemp19 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec32[0] >> 6)), 65535));
			float fTemp20 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow17 + 1e+01f * (0.9092974f * ftbl0Fr_cathedraSIG0[iTemp19] + (1.0f - 0.41614684f * ftbl1Fr_cathedraSIG1[iTemp19]))));
			int iTemp21 = int(std::min<float>(65537.0f, fTemp20));
			float fTemp22 = std::floor(fTemp20);
			float fTemp23 = fVec6[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp21))) & 32767] * (fTemp22 + (1.0f - fTemp20)) + (fTemp20 - fTemp22) * fVec6[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp21 + 1))) & 32767] - fRec26[1];
			fRec26[0] = fRec26[1] + fSlow4 * fTemp23;
			float fRec27 = fRec26[1] + fSlow3 * fTemp23;
			float fTemp24 = fSlow18 * fRec27;
			float fTemp25 = fTemp15 - 0.6f * fRec36[1];
			fVec7[IOTA0 & 1023] = fTemp25;
			fRec36[0] = fConst48 * fVec7[(IOTA0 - iConst47) & 1023] + fConst46 * fVec7[(IOTA0 - iConst44) & 1023];
			float fRec37 = 0.6f * fTemp25;
			float fTemp26 = fRec36[1] + fRec37 + fRec4[1];
			fVec8[IOTA0 & 32767] = fTemp26;
			int iTemp27 = iConst52 + iRec39[1];
			iRec38[0] = ((iTemp5) ? 0 : (iConst53 + iRec38[1] + (iTemp27 >> 24)) & 1073741823);
			iRec39[0] = ((iTemp5) ? 0 : iTemp27 & 16777215);
			int iTemp28 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec38[0] >> 6)), 65535));
			float fTemp29 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow19 + 1e+01f * (1.0f - (0.6536436f * ftbl1Fr_cathedraSIG1[iTemp28] + 0.7568025f * ftbl0Fr_cathedraSIG0[iTemp28]))));
			int iTemp30 = int(std::min<float>(65537.0f, fTemp29));
			float fTemp31 = std::floor(fTemp29);
			float fTemp32 = fVec8[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp30))) & 32767] * (fTemp31 + (1.0f - fTemp29)) + (fTemp29 - fTemp31) * fVec8[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp30 + 1))) & 32767] - fRec34[1];
			fRec34[0] = fRec34[1] + fSlow4 * fTemp32;
			float fRec35 = fRec34[1] + fSlow3 * fTemp32;
			float fTemp33 = fSlow20 * fRec35;
			float fTemp34 = fTemp15 - 0.6f * fRec42[1];
			fVec9[IOTA0 & 2047] = fTemp34;
			fRec42[0] = fConst61 * fVec9[(IOTA0 - iConst60) & 2047] + fConst59 * fVec9[(IOTA0 - iConst57) & 2047];
			float fRec43 = 0.6f * fTemp34;
			float fTemp35 = fRec42[1] + fRec43 + fRec8[1];
			fVec10[IOTA0 & 65535] = fTemp35;
			int iTemp36 = iConst65 + iRec45[1];
			iRec44[0] = ((iTemp5) ? 0 : (iConst66 + iRec44[1] + (iTemp36 >> 24)) & 1073741823);
			iRec45[0] = ((iTemp5) ? 0 : iTemp36 & 16777215);
			int iTemp37 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec44[0] >> 6)), 65535));
			float fTemp38 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow21 + 1e+01f * (0.98935825f * ftbl0Fr_cathedraSIG0[iTemp37] + (1.0f - 0.14550003f * ftbl1Fr_cathedraSIG1[iTemp37]))));
			int iTemp39 = int(std::min<float>(65537.0f, fTemp38));
			float fTemp40 = std::floor(fTemp38);
			float fTemp41 = fVec10[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp39))) & 65535] * (fTemp40 + (1.0f - fTemp38)) + (fTemp38 - fTemp40) * fVec10[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp39 + 1))) & 65535] - fRec40[1];
			fRec40[0] = fRec40[1] + fSlow4 * fTemp41;
			float fRec41 = fRec40[1] + fSlow3 * fTemp41;
			float fTemp42 = fSlow22 * fRec41;
			float fTemp43 = fTemp15 - 0.6f * fRec48[1];
			fVec11[IOTA0 & 255] = fTemp43;
			fRec48[0] = fConst74 * fVec11[(IOTA0 - iConst73) & 255] + fConst72 * fVec11[(IOTA0 - iConst70) & 255];
			float fRec49 = 0.6f * fTemp43;
			float fTemp44 = fRec48[1] + fRec49 + fRec0[1];
			fVec12[IOTA0 & 16383] = fTemp44;
			int iTemp45 = iConst78 + iRec51[1];
			iRec50[0] = ((iTemp5) ? 0 : (iConst79 + iRec50[1] + (iTemp45 >> 24)) & 1073741823);
			iRec51[0] = ((iTemp5) ? 0 : iTemp45 & 16777215);
			float fTemp46 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow23 + 1e+01f * (ftbl1Fr_cathedraSIG1[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec50[0] >> 6)), 65535))] + 1.0f)));
			int iTemp47 = int(std::min<float>(65537.0f, fTemp46));
			float fTemp48 = std::floor(fTemp46);
			float fTemp49 = fVec12[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp47))) & 16383] * (fTemp48 + (1.0f - fTemp46)) + (fTemp46 - fTemp48) * fVec12[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp47 + 1))) & 16383] - fRec46[1];
			fRec46[0] = fRec46[1] + fSlow4 * fTemp49;
			float fRec47 = fRec46[1] + fSlow3 * fTemp49;
			float fTemp50 = fSlow24 * fRec47;
			float fTemp51 = fTemp50 + fTemp42;
			float fTemp52 = fTemp15 - 0.6f * fRec54[1];
			fVec13[IOTA0 & 4095] = fTemp52;
			fRec54[0] = fConst87 * fVec13[(IOTA0 - iConst86) & 4095] + fConst85 * fVec13[(IOTA0 - iConst83) & 4095];
			float fRec55 = 0.6f * fTemp52;
			float fTemp53 = fRec54[1] + fRec55 + fRec12[1];
			fVec14[IOTA0 & 65535] = fTemp53;
			int iTemp54 = iConst91 + iRec57[1];
			iRec56[0] = ((iTemp5) ? 0 : (iConst92 + iRec56[1] + (iTemp54 >> 24)) & 1073741823);
			iRec57[0] = ((iTemp5) ? 0 : iTemp54 & 16777215);
			int iTemp55 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec56[0] >> 6)), 65535));
			float fTemp56 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow25 + 1e+01f * (0.84385395f * ftbl1Fr_cathedraSIG1[iTemp55] + (1.0f - 0.53657293f * ftbl0Fr_cathedraSIG0[iTemp55]))));
			int iTemp57 = int(std::min<float>(65537.0f, fTemp56));
			float fTemp58 = std::floor(fTemp56);
			float fTemp59 = fVec14[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp57))) & 65535] * (fTemp58 + (1.0f - fTemp56)) + (fTemp56 - fTemp58) * fVec14[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp57 + 1))) & 65535] - fRec52[1];
			fRec52[0] = fRec52[1] + fSlow4 * fTemp59;
			float fRec53 = fRec52[1] + fSlow3 * fTemp59;
			float fTemp60 = fSlow26 * fRec53;
			float fTemp61 = fTemp60 + fTemp51 + fTemp33;
			float fTemp62 = fTemp15 - 0.6f * fRec60[1];
			fVec15[IOTA0 & 2047] = fTemp62;
			fRec60[0] = fConst100 * fVec15[(IOTA0 - iConst99) & 2047] + fConst98 * fVec15[(IOTA0 - iConst96) & 2047];
			float fRec61 = 0.6f * fTemp62;
			float fTemp63 = fRec60[1] + fRec61 + fRec10[1];
			fVec16[IOTA0 & 65535] = fTemp63;
			int iTemp64 = iConst104 + iRec63[1];
			iRec62[0] = ((iTemp5) ? 0 : (iConst105 + iRec62[1] + (iTemp64 >> 24)) & 1073741823);
			iRec63[0] = ((iTemp5) ? 0 : iTemp64 & 16777215);
			int iTemp65 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec62[0] >> 6)), 65535));
			float fTemp66 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow27 + 1e+01f * (1.0f - (0.8390715f * ftbl1Fr_cathedraSIG1[iTemp65] + 0.5440211f * ftbl0Fr_cathedraSIG0[iTemp65]))));
			int iTemp67 = int(std::min<float>(65537.0f, fTemp66));
			float fTemp68 = std::floor(fTemp66);
			float fTemp69 = fVec16[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp67))) & 65535] * (fTemp68 + (1.0f - fTemp66)) + (fTemp66 - fTemp68) * fVec16[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp67 + 1))) & 65535] - fRec58[1];
			fRec58[0] = fRec58[1] + fSlow4 * fTemp69;
			float fRec59 = fRec58[1] + fSlow3 * fTemp69;
			float fTemp70 = fSlow28 * fRec59;
			float fTemp71 = fTemp15 - 0.6f * fRec66[1];
			fVec17[IOTA0 & 2047] = fTemp71;
			fRec66[0] = fConst113 * fVec17[(IOTA0 - iConst112) & 2047] + fConst111 * fVec17[(IOTA0 - iConst109) & 2047];
			float fRec67 = 0.6f * fTemp71;
			float fTemp72 = fRec66[1] + fRec67 + fRec6[1];
			fVec18[IOTA0 & 65535] = fTemp72;
			int iTemp73 = iConst117 + iRec69[1];
			iRec68[0] = ((iTemp5) ? 0 : (iConst118 + iRec68[1] + (iTemp73 >> 24)) & 1073741823);
			iRec69[0] = ((iTemp5) ? 0 : iTemp73 & 16777215);
			int iTemp74 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec68[0] >> 6)), 65535));
			float fTemp75 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow29 + 1e+01f * (0.96017027f * ftbl1Fr_cathedraSIG1[iTemp74] + (1.0f - 0.2794155f * ftbl0Fr_cathedraSIG0[iTemp74]))));
			int iTemp76 = int(std::min<float>(65537.0f, fTemp75));
			float fTemp77 = std::floor(fTemp75);
			float fTemp78 = fVec18[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp76))) & 65535] * (fTemp77 + (1.0f - fTemp75)) + (fTemp75 - fTemp77) * fVec18[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp76 + 1))) & 65535] - fRec64[1];
			fRec64[0] = fRec64[1] + fSlow4 * fTemp78;
			float fRec65 = fRec64[1] + fSlow3 * fTemp78;
			float fTemp79 = fSlow30 * fRec65;
			float fTemp80 = fTemp15 - 0.6f * fRec72[1];
			fVec19[IOTA0 & 4095] = fTemp80;
			fRec72[0] = fConst126 * fVec19[(IOTA0 - iConst125) & 4095] + fConst124 * fVec19[(IOTA0 - iConst122) & 4095];
			float fRec73 = 0.6f * fTemp80;
			float fTemp81 = fRec72[1] + fRec73 + fRec14[1];
			fVec20[IOTA0 & 65535] = fTemp81;
			int iTemp82 = iConst130 + iRec75[1];
			iRec74[0] = ((iTemp5) ? 0 : (iConst131 + iRec74[1] + (iTemp82 >> 24)) & 1073741823);
			iRec75[0] = ((iTemp5) ? 0 : iTemp82 & 16777215);
			int iTemp83 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec74[0] >> 6)), 65535));
			float fTemp84 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow31 + 1e+01f * (0.13673721f * ftbl1Fr_cathedraSIG1[iTemp83] + 0.9906074f * ftbl0Fr_cathedraSIG0[iTemp83] + 1.0f)));
			int iTemp85 = int(std::min<float>(65537.0f, fTemp84));
			float fTemp86 = std::floor(fTemp84);
			float fTemp87 = fVec20[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp85))) & 65535] * (fTemp86 + (1.0f - fTemp84)) + (fTemp84 - fTemp86) * fVec20[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp85 + 1))) & 65535] - fRec70[1];
			fRec70[0] = fRec70[1] + fSlow4 * fTemp87;
			float fRec71 = fRec70[1] + fSlow3 * fTemp87;
			float fTemp88 = fSlow32 * fRec71;
			float fTemp89 = fTemp88 + fTemp79 + fTemp70 + fTemp61 + fTemp24;
			float fTemp90 = fTemp2 - 0.6f * fRec78[1];
			fVec21[IOTA0 & 2047] = fTemp90;
			fRec78[0] = fConst139 * fVec21[(IOTA0 - iConst138) & 2047] + fConst137 * fVec21[(IOTA0 - iConst135) & 2047];
			float fRec79 = 0.6f * fTemp90;
			float fTemp91 = fRec78[1] + fRec79 + fRec9[1];
			fVec22[IOTA0 & 65535] = fTemp91;
			int iTemp92 = iConst143 + iRec81[1];
			iRec80[0] = ((iTemp5) ? 0 : (iConst144 + iRec80[1] + (iTemp92 >> 24)) & 1073741823);
			iRec81[0] = ((iTemp5) ? 0 : iTemp92 & 16777215);
			int iTemp93 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec80[0] >> 6)), 65535));
			float fTemp94 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow33 + 1e+01f * (0.4121185f * ftbl0Fr_cathedraSIG0[iTemp93] + (1.0f - 0.91113025f * ftbl1Fr_cathedraSIG1[iTemp93]))));
			int iTemp95 = int(std::min<float>(65537.0f, fTemp94));
			float fTemp96 = std::floor(fTemp94);
			float fTemp97 = fVec22[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp95))) & 65535] * (fTemp96 + (1.0f - fTemp94)) + (fTemp94 - fTemp96) * fVec22[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp95 + 1))) & 65535] - fRec76[1];
			fRec76[0] = fRec76[1] + fSlow4 * fTemp97;
			float fRec77 = fRec76[1] + fSlow3 * fTemp97;
			float fTemp98 = fSlow34 * fRec77;
			float fTemp99 = fTemp2 - 0.6f * fRec84[1];
			fVec23[IOTA0 & 2047] = fTemp99;
			fRec84[0] = fConst152 * fVec23[(IOTA0 - iConst151) & 2047] + fConst150 * fVec23[(IOTA0 - iConst148) & 2047];
			float fRec85 = 0.6f * fTemp99;
			float fTemp100 = fRec84[1] + fRec85 + fRec5[1];
			fVec24[IOTA0 & 32767] = fTemp100;
			int iTemp101 = iConst156 + iRec87[1];
			iRec86[0] = ((iTemp5) ? 0 : (iConst157 + iRec86[1] + (iTemp101 >> 24)) & 1073741823);
			iRec87[0] = ((iTemp5) ? 0 : iTemp101 & 16777215);
			int iTemp102 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec86[0] >> 6)), 65535));
			float fTemp103 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow35 + 1e+01f * (0.2836622f * ftbl1Fr_cathedraSIG1[iTemp102] + (1.0f - 0.9589243f * ftbl0Fr_cathedraSIG0[iTemp102]))));
			int iTemp104 = int(std::min<float>(65537.0f, fTemp103));
			float fTemp105 = std::floor(fTemp103);
			float fTemp106 = fVec24[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp104))) & 32767] * (fTemp105 + (1.0f - fTemp103)) + (fTemp103 - fTemp105) * fVec24[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp104 + 1))) & 32767] - fRec82[1];
			fRec82[0] = fRec82[1] + fSlow4 * fTemp106;
			float fRec83 = fRec82[1] + fSlow3 * fTemp106;
			float fTemp107 = fSlow36 * fRec83;
			float fTemp108 = fTemp2 - 0.6f * fRec90[1];
			fVec25[IOTA0 & 4095] = fTemp108;
			fRec90[0] = fConst165 * fVec25[(IOTA0 - iConst164) & 4095] + fConst163 * fVec25[(IOTA0 - iConst161) & 4095];
			float fRec91 = 0.6f * fTemp108;
			float fTemp109 = fRec90[1] + fRec91 + fRec13[1];
			fVec26[IOTA0 & 65535] = fTemp109;
			int iTemp110 = iConst169 + iRec93[1];
			iRec92[0] = ((iTemp5) ? 0 : (iConst170 + iRec92[1] + (iTemp110 >> 24)) & 1073741823);
			iRec93[0] = ((iTemp5) ? 0 : iTemp110 & 16777215);
			int iTemp111 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec92[0] >> 6)), 65535));
			float fTemp112 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow37 + 1e+01f * (0.9074468f * ftbl1Fr_cathedraSIG1[iTemp111] + 0.42016703f * ftbl0Fr_cathedraSIG0[iTemp111] + 1.0f)));
			int iTemp113 = int(std::min<float>(65537.0f, fTemp112));
			float fTemp114 = std::floor(fTemp112);
			float fTemp115 = fVec26[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp113))) & 65535] * (fTemp114 + (1.0f - fTemp112)) + (fTemp112 - fTemp114) * fVec26[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp113 + 1))) & 65535] - fRec88[1];
			fRec88[0] = fRec88[1] + fSlow4 * fTemp115;
			float fRec89 = fRec88[1] + fSlow3 * fTemp115;
			float fTemp116 = fSlow38 * fRec89;
			float fTemp117 = fTemp2 - 0.6f * fRec96[1];
			fVec27[IOTA0 & 1023] = fTemp117;
			fRec96[0] = fConst178 * fVec27[(IOTA0 - iConst177) & 1023] + fConst176 * fVec27[(IOTA0 - iConst174) & 1023];
			float fRec97 = 0.6f * fTemp117;
			float fTemp118 = fRec96[1] + fRec97 + fRec3[1];
			fVec28[IOTA0 & 32767] = fTemp118;
			int iTemp119 = iConst182 + iRec99[1];
			iRec98[0] = ((iTemp5) ? 0 : (iConst183 + iRec98[1] + (iTemp119 >> 24)) & 1073741823);
			iRec99[0] = ((iTemp5) ? 0 : iTemp119 & 16777215);
			int iTemp120 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec98[0] >> 6)), 65535));
			float fTemp121 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow39 + 1e+01f * (0.14112f * ftbl0Fr_cathedraSIG0[iTemp120] + (1.0f - 0.9899925f * ftbl1Fr_cathedraSIG1[iTemp120]))));
			int iTemp122 = int(std::min<float>(65537.0f, fTemp121));
			float fTemp123 = std::floor(fTemp121);
			float fTemp124 = fVec28[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp122))) & 32767] * (fTemp123 + (1.0f - fTemp121)) + (fTemp121 - fTemp123) * fVec28[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp122 + 1))) & 32767] - fRec94[1];
			fRec94[0] = fRec94[1] + fSlow4 * fTemp124;
			float fRec95 = fRec94[1] + fSlow3 * fTemp124;
			float fTemp125 = fSlow40 * fRec95;
			float fTemp126 = fTemp2 - 0.6f * fRec102[1];
			fVec29[IOTA0 & 4095] = fTemp126;
			fRec102[0] = fConst191 * fVec29[(IOTA0 - iConst190) & 4095] + fConst189 * fVec29[(IOTA0 - iConst187) & 4095];
			float fRec103 = 0.6f * fTemp126;
			float fTemp127 = fRec102[1] + fRec103 + fRec11[1];
			fVec30[IOTA0 & 65535] = fTemp127;
			int iTemp128 = iConst195 + iRec105[1];
			iRec104[0] = ((iTemp5) ? 0 : (iConst196 + iRec104[1] + (iTemp128 >> 24)) & 1073741823);
			iRec105[0] = ((iTemp5) ? 0 : iTemp128 & 16777215);
			int iTemp129 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec104[0] >> 6)), 65535));
			float fTemp130 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow41 + 1e+01f * (0.004425698f * ftbl1Fr_cathedraSIG1[iTemp129] + (1.0f - 0.9999902f * ftbl0Fr_cathedraSIG0[iTemp129]))));
			int iTemp131 = int(std::min<float>(65537.0f, fTemp130));
			float fTemp132 = std::floor(fTemp130);
			float fTemp133 = fVec30[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp131))) & 65535] * (fTemp132 + (1.0f - fTemp130)) + (fTemp130 - fTemp132) * fVec30[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp131 + 1))) & 65535] - fRec100[1];
			fRec100[0] = fRec100[1] + fSlow4 * fTemp133;
			float fRec101 = fRec100[1] + fSlow3 * fTemp133;
			float fTemp134 = fSlow42 * fRec101;
			float fTemp135 = fTemp2 - 0.6f * fRec108[1];
			fVec31[IOTA0 & 2047] = fTemp135;
			fRec108[0] = fConst204 * fVec31[(IOTA0 - iConst203) & 2047] + fConst202 * fVec31[(IOTA0 - iConst200) & 2047];
			float fRec109 = 0.6f * fTemp135;
			float fTemp136 = fRec108[1] + fRec109 + fRec7[1];
			fVec32[IOTA0 & 65535] = fTemp136;
			int iTemp137 = iConst208 + iRec111[1];
			iRec110[0] = ((iTemp5) ? 0 : (iConst209 + iRec110[1] + (iTemp137 >> 24)) & 1073741823);
			iRec111[0] = ((iTemp5) ? 0 : iTemp137 & 16777215);
			int iTemp138 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec110[0] >> 6)), 65535));
			float fTemp139 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow43 + 1e+01f * (0.75390226f * ftbl1Fr_cathedraSIG1[iTemp138] + 0.6569866f * ftbl0Fr_cathedraSIG0[iTemp138] + 1.0f)));
			int iTemp140 = int(std::min<float>(65537.0f, fTemp139));
			float fTemp141 = std::floor(fTemp139);
			float fTemp142 = fVec32[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp140))) & 65535] * (fTemp141 + (1.0f - fTemp139)) + (fTemp139 - fTemp141) * fVec32[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp140 + 1))) & 65535] - fRec106[1];
			fRec106[0] = fRec106[1] + fSlow4 * fTemp142;
			float fRec107 = fRec106[1] + fSlow3 * fTemp142;
			float fTemp143 = fSlow44 * fRec107;
			float fTemp144 = fTemp2 - 0.6f * fRec114[1];
			fVec33[IOTA0 & 4095] = fTemp144;
			fRec114[0] = fConst217 * fVec33[(IOTA0 - iConst216) & 4095] + fConst215 * fVec33[(IOTA0 - iConst213) & 4095];
			float fRec115 = 0.6f * fTemp144;
			float fTemp145 = fRec114[1] + fRec115 + fRec15[1];
			fVec34[IOTA0 & 65535] = fTemp145;
			int iTemp146 = iConst221 + iRec117[1];
			iRec116[0] = ((iTemp5) ? 0 : (iConst222 + iRec116[1] + (iTemp146 >> 24)) & 1073741823);
			iRec117[0] = ((iTemp5) ? 0 : iTemp146 & 16777215);
			int iTemp147 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec116[0] >> 6)), 65535));
			float fTemp148 = std::max<float>(0.0f, std::min<float>(6.5e+04f, fSlow45 + 1e+01f * (0.65028787f * ftbl0Fr_cathedraSIG0[iTemp147] + (1.0f - 0.7596879f * ftbl1Fr_cathedraSIG1[iTemp147]))));
			int iTemp149 = int(std::min<float>(65537.0f, fTemp148));
			float fTemp150 = std::floor(fTemp148);
			float fTemp151 = fVec34[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp149))) & 65535] * (fTemp150 + (1.0f - fTemp148)) + (fTemp148 - fTemp150) * fVec34[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp149 + 1))) & 65535] - fRec112[1];
			fRec112[0] = fRec112[1] + fSlow4 * fTemp151;
			float fRec113 = fRec112[1] + fSlow3 * fTemp151;
			float fTemp152 = fSlow46 * fRec113;
			fRec0[0] = 0.25f * (fTemp152 + fTemp143 + fTemp134 + fTemp125 + fTemp116 + fTemp107 + fTemp98 + fTemp89 + fTemp12);
			fRec1[0] = 0.25f * (fTemp89 - (fTemp152 + fTemp143 + fTemp134 + fTemp116 + fTemp12 + fTemp98 + fTemp107 + fTemp125));
			float fTemp153 = fTemp88 + fTemp24 + fTemp70 + fTemp79;
			fRec2[0] = 0.25f * (fTemp116 + fTemp107 + fTemp98 + fTemp61 + fTemp12 - (fTemp152 + fTemp143 + fTemp134 + fTemp153 + fTemp125));
			fRec3[0] = 0.25f * (fTemp152 + fTemp143 + fTemp134 + fTemp61 + fTemp125 - (fTemp116 + fTemp107 + fTemp98 + fTemp153 + fTemp12));
			float fTemp154 = fTemp33 + fTemp60;
			float fTemp155 = fTemp88 + fTemp154 + fTemp79;
			float fTemp156 = fTemp70 + fTemp51 + fTemp24;
			fRec4[0] = 0.25f * (fTemp134 + fTemp125 + fTemp98 + fTemp12 + fTemp156 - (fTemp152 + fTemp143 + fTemp116 + fTemp107 + fTemp155));
			fRec5[0] = 0.25f * (fTemp152 + fTemp143 + fTemp116 + fTemp107 + fTemp156 - (fTemp134 + fTemp125 + fTemp98 + fTemp12 + fTemp155));
			float fTemp157 = fTemp70 + fTemp154 + fTemp24;
			float fTemp158 = fTemp88 + fTemp51 + fTemp79;
			fRec6[0] = 0.25f * (fTemp152 + fTemp143 + fTemp98 + fTemp12 + fTemp158 - (fTemp134 + fTemp125 + fTemp116 + fTemp107 + fTemp157));
			fRec7[0] = 0.25f * (fTemp134 + fTemp125 + fTemp116 + fTemp107 + fTemp158 - (fTemp152 + fTemp143 + fTemp98 + fTemp12 + fTemp157));
			float fTemp159 = fTemp42 + fTemp60;
			float fTemp160 = fTemp88 + fTemp70 + fTemp159;
			float fTemp161 = fTemp50 + fTemp33;
			float fTemp162 = fTemp79 + fTemp24 + fTemp161;
			fRec8[0] = 0.25f * (fTemp143 + fTemp125 + fTemp107 + fTemp12 + fTemp162 - (fTemp152 + fTemp134 + fTemp116 + fTemp98 + fTemp160));
			fRec9[0] = 0.25f * (fTemp152 + fTemp134 + fTemp116 + fTemp98 + fTemp162 - (fTemp143 + fTemp125 + fTemp107 + fTemp12 + fTemp160));
			float fTemp163 = fTemp79 + fTemp24 + fTemp159;
			float fTemp164 = fTemp88 + fTemp70 + fTemp161;
			fRec10[0] = 0.25f * (fTemp152 + fTemp134 + fTemp107 + fTemp12 + fTemp164 - (fTemp143 + fTemp125 + fTemp116 + fTemp98 + fTemp163));
			fRec11[0] = 0.25f * (fTemp143 + fTemp125 + fTemp116 + fTemp98 + fTemp164 - (fTemp152 + fTemp134 + fTemp107 + fTemp12 + fTemp163));
			float fTemp165 = fTemp42 + fTemp33;
			float fTemp166 = fTemp79 + fTemp70 + fTemp165;
			float fTemp167 = fTemp50 + fTemp60;
			float fTemp168 = fTemp88 + fTemp24 + fTemp167;
			fRec12[0] = 0.25f * (fTemp152 + fTemp125 + fTemp116 + fTemp12 + fTemp168 - (fTemp143 + fTemp134 + fTemp107 + fTemp98 + fTemp166));
			fRec13[0] = 0.25f * (fTemp143 + fTemp134 + fTemp107 + fTemp98 + fTemp168 - (fTemp152 + fTemp125 + fTemp116 + fTemp12 + fTemp166));
			float fTemp169 = fTemp88 + fTemp24 + fTemp165;
			float fTemp170 = fTemp79 + fTemp70 + fTemp167;
			fRec14[0] = 0.25f * (fTemp143 + fTemp134 + fTemp116 + fTemp12 + fTemp170 - (fTemp152 + fTemp125 + fTemp107 + fTemp98 + fTemp169));
			fRec15[0] = 0.25f * (fTemp152 + fTemp125 + fTemp107 + fTemp98 + fTemp170 - (fTemp143 + fTemp134 + fTemp116 + fTemp12 + fTemp169));
			output0[i0] = FAUSTFLOAT(fSlow48 * fTemp13 + fSlow47 * (fRec0[0] + fRec2[0] + fRec4[0] + fRec6[0] + fRec8[0] + fRec10[0] + fRec12[0] + fRec14[0]));
			output1[i0] = FAUSTFLOAT(fSlow48 * fTemp0 + fSlow47 * (fRec1[0] + fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0] + fRec11[0] + fRec13[0] + fRec15[0]));
			iVec0[1] = iVec0[0];
			fRec20[1] = fRec20[0];
			IOTA0 = IOTA0 + 1;
			fRec18[1] = fRec18[0];
			iRec23[1] = iRec23[0];
			iRec24[1] = iRec24[0];
			fRec16[1] = fRec16[0];
			fRec30[1] = fRec30[0];
			fRec28[1] = fRec28[0];
			iRec32[1] = iRec32[0];
			iRec33[1] = iRec33[0];
			fRec26[1] = fRec26[0];
			fRec36[1] = fRec36[0];
			iRec38[1] = iRec38[0];
			iRec39[1] = iRec39[0];
			fRec34[1] = fRec34[0];
			fRec42[1] = fRec42[0];
			iRec44[1] = iRec44[0];
			iRec45[1] = iRec45[0];
			fRec40[1] = fRec40[0];
			fRec48[1] = fRec48[0];
			iRec50[1] = iRec50[0];
			iRec51[1] = iRec51[0];
			fRec46[1] = fRec46[0];
			fRec54[1] = fRec54[0];
			iRec56[1] = iRec56[0];
			iRec57[1] = iRec57[0];
			fRec52[1] = fRec52[0];
			fRec60[1] = fRec60[0];
			iRec62[1] = iRec62[0];
			iRec63[1] = iRec63[0];
			fRec58[1] = fRec58[0];
			fRec66[1] = fRec66[0];
			iRec68[1] = iRec68[0];
			iRec69[1] = iRec69[0];
			fRec64[1] = fRec64[0];
			fRec72[1] = fRec72[0];
			iRec74[1] = iRec74[0];
			iRec75[1] = iRec75[0];
			fRec70[1] = fRec70[0];
			fRec78[1] = fRec78[0];
			iRec80[1] = iRec80[0];
			iRec81[1] = iRec81[0];
			fRec76[1] = fRec76[0];
			fRec84[1] = fRec84[0];
			iRec86[1] = iRec86[0];
			iRec87[1] = iRec87[0];
			fRec82[1] = fRec82[0];
			fRec90[1] = fRec90[0];
			iRec92[1] = iRec92[0];
			iRec93[1] = iRec93[0];
			fRec88[1] = fRec88[0];
			fRec96[1] = fRec96[0];
			iRec98[1] = iRec98[0];
			iRec99[1] = iRec99[0];
			fRec94[1] = fRec94[0];
			fRec102[1] = fRec102[0];
			iRec104[1] = iRec104[0];
			iRec105[1] = iRec105[0];
			fRec100[1] = fRec100[0];
			fRec108[1] = fRec108[0];
			iRec110[1] = iRec110[0];
			iRec111[1] = iRec111[0];
			fRec106[1] = fRec106[0];
			fRec114[1] = fRec114[0];
			iRec116[1] = iRec116[0];
			iRec117[1] = iRec117[0];
			fRec112[1] = fRec112[0];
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
dsp* makeFr_cathedra()    { return new Fr_cathedra(); }

class Fr_shimmer : public dsp {
 private:
	int IOTA0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec16[2];
	float fConst2;
	float fConst4;
	float fConst5;
	float fRec14[2];
	FAUSTFLOAT fHslider1;
	float fVec0[512];
	int iConst8;
	float fConst10;
	int iConst11;
	float fConst12;
	float fRec12[2];
	float fVec1[8192];
	int iConst15;
	float fConst17;
	int iConst18;
	float fConst19;
	FAUSTFLOAT fHslider2;
	float fConst20;
	float fRec10[2];
	FAUSTFLOAT fHslider3;
	float fRec21[2];
	float fVec2[1024];
	int iConst23;
	float fConst25;
	int iConst26;
	float fConst27;
	float fRec19[2];
	float fVec3[8192];
	int iConst30;
	float fConst32;
	int iConst33;
	float fConst34;
	float fRec17[2];
	float fVec4[1024];
	int iConst37;
	float fConst39;
	int iConst40;
	float fConst41;
	float fRec25[2];
	float fVec5[16384];
	int iConst44;
	float fConst46;
	int iConst47;
	float fConst48;
	float fRec23[2];
	float fVec6[256];
	int iConst51;
	float fConst53;
	int iConst54;
	float fConst55;
	float fRec29[2];
	float fVec7[8192];
	int iConst58;
	float fConst60;
	int iConst61;
	float fConst62;
	float fRec27[2];
	float fVec8[2048];
	int iConst65;
	float fConst67;
	int iConst68;
	float fConst69;
	float fRec33[2];
	float fVec9[16384];
	int iConst72;
	float fConst74;
	int iConst75;
	float fConst76;
	float fRec31[2];
	float fVec10[2048];
	int iConst79;
	float fConst81;
	int iConst82;
	float fConst83;
	float fRec37[2];
	float fVec11[16384];
	int iConst86;
	float fConst88;
	int iConst89;
	float fConst90;
	float fRec35[2];
	float fVec12[1024];
	int iConst93;
	float fConst95;
	int iConst96;
	float fConst97;
	float fRec41[2];
	float fVec13[16384];
	int iConst100;
	float fConst102;
	int iConst103;
	float fConst104;
	float fRec39[2];
	float fVec14[2048];
	int iConst107;
	float fConst109;
	int iConst110;
	float fConst111;
	float fRec45[2];
	float fVec15[16384];
	int iConst114;
	float fConst116;
	int iConst117;
	float fConst118;
	float fRec43[2];
	float fRec2[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	float fRec0[131072];
	float fRec1[131072];
	FAUSTFLOAT fHslider4;
 public:
	Fr_shimmer() {}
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
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = 2.0f * fConst3 * fConst4;
		float fConst6 = std::max<float>(0.0f, 0.001875f * fConst0 + -1.0f);
		int iConst7 = int(std::min<float>(4097.0f, fConst6));
		iConst8 = std::min<int>(4097, std::max<int>(0, iConst7 + 1));
		float fConst9 = std::floor(fConst6);
		fConst10 = fConst6 - fConst9;
		iConst11 = std::min<int>(4097, std::max<int>(0, iConst7));
		fConst12 = fConst9 + (1.0f - fConst6);
		float fConst13 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.03186584f * fConst0));
		int iConst14 = int(std::min<float>(65537.0f, fConst13));
		iConst15 = std::min<int>(65537, std::max<int>(0, iConst14 + 1));
		float fConst16 = std::floor(fConst13);
		fConst17 = fConst13 - fConst16;
		iConst18 = std::min<int>(65537, std::max<int>(0, iConst14));
		fConst19 = fConst16 + (1.0f - fConst13);
		fConst20 = 3.1415927f / fConst0;
		float fConst21 = std::max<float>(0.0f, 0.0029791666f * fConst0 + -1.0f);
		int iConst22 = int(std::min<float>(4097.0f, fConst21));
		iConst23 = std::min<int>(4097, std::max<int>(0, iConst22 + 1));
		float fConst24 = std::floor(fConst21);
		fConst25 = fConst21 - fConst24;
		iConst26 = std::min<int>(4097, std::max<int>(0, iConst22));
		fConst27 = fConst24 + (1.0f - fConst21);
		float fConst28 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.036863547f * fConst0));
		int iConst29 = int(std::min<float>(65537.0f, fConst28));
		iConst30 = std::min<int>(65537, std::max<int>(0, iConst29 + 1));
		float fConst31 = std::floor(fConst28);
		fConst32 = fConst28 - fConst31;
		iConst33 = std::min<int>(65537, std::max<int>(0, iConst29));
		fConst34 = fConst31 + (1.0f - fConst28);
		float fConst35 = std::max<float>(0.0f, 0.0051875f * fConst0 + -1.0f);
		int iConst36 = int(std::min<float>(4097.0f, fConst35));
		iConst37 = std::min<int>(4097, std::max<int>(0, iConst36 + 1));
		float fConst38 = std::floor(fConst35);
		fConst39 = fConst35 - fConst38;
		iConst40 = std::min<int>(4097, std::max<int>(0, iConst36));
		fConst41 = fConst38 + (1.0f - fConst35);
		float fConst42 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.05081727f * fConst0));
		int iConst43 = int(std::min<float>(65537.0f, fConst42));
		iConst44 = std::min<int>(65537, std::max<int>(0, iConst43 + 1));
		float fConst45 = std::floor(fConst42);
		fConst46 = fConst42 - fConst45;
		iConst47 = std::min<int>(65537, std::max<int>(0, iConst43));
		fConst48 = fConst45 + (1.0f - fConst42);
		float fConst49 = std::max<float>(0.0f, 0.00077083334f * fConst0 + -1.0f);
		int iConst50 = int(std::min<float>(4097.0f, fConst49));
		iConst51 = std::min<int>(4097, std::max<int>(0, iConst50 + 1));
		float fConst52 = std::floor(fConst49);
		fConst53 = fConst49 - fConst52;
		iConst54 = std::min<int>(4097, std::max<int>(0, iConst50));
		fConst55 = fConst52 + (1.0f - fConst49);
		float fConst56 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.02674f * fConst0));
		int iConst57 = int(std::min<float>(65537.0f, fConst56));
		iConst58 = std::min<int>(65537, std::max<int>(0, iConst57 + 1));
		float fConst59 = std::floor(fConst56);
		fConst60 = fConst56 - fConst59;
		iConst61 = std::min<int>(65537, std::max<int>(0, iConst57));
		fConst62 = fConst59 + (1.0f - fConst56);
		float fConst63 = std::max<float>(0.0f, 0.0073958333f * fConst0 + -1.0f);
		int iConst64 = int(std::min<float>(4097.0f, fConst63));
		iConst65 = std::min<int>(4097, std::max<int>(0, iConst64 + 1));
		float fConst66 = std::floor(fConst63);
		fConst67 = fConst63 - fConst66;
		iConst68 = std::min<int>(4097, std::max<int>(0, iConst64));
		fConst69 = fConst66 + (1.0f - fConst63);
		float fConst70 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.0700494f * fConst0));
		int iConst71 = int(std::min<float>(65537.0f, fConst70));
		iConst72 = std::min<int>(65537, std::max<int>(0, iConst71 + 1));
		float fConst73 = std::floor(fConst70);
		fConst74 = fConst70 - fConst73;
		iConst75 = std::min<int>(65537, std::max<int>(0, iConst71));
		fConst76 = fConst73 + (1.0f - fConst70);
		float fConst77 = std::max<float>(0.0f, 0.0062916665f * fConst0 + -1.0f);
		int iConst78 = int(std::min<float>(4097.0f, fConst77));
		iConst79 = std::min<int>(4097, std::max<int>(0, iConst78 + 1));
		float fConst80 = std::floor(fConst77);
		fConst81 = fConst77 - fConst80;
		iConst82 = std::min<int>(4097, std::max<int>(0, iConst78));
		fConst83 = fConst80 + (1.0f - fConst77);
		float fConst84 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.05878435f * fConst0));
		int iConst85 = int(std::min<float>(65537.0f, fConst84));
		iConst86 = std::min<int>(65537, std::max<int>(0, iConst85 + 1));
		float fConst87 = std::floor(fConst84);
		fConst88 = fConst84 - fConst87;
		iConst89 = std::min<int>(65537, std::max<int>(0, iConst85));
		fConst90 = fConst87 + (1.0f - fConst84);
		float fConst91 = std::max<float>(0.0f, 0.0040833335f * fConst0 + -1.0f);
		int iConst92 = int(std::min<float>(4097.0f, fConst91));
		iConst93 = std::min<int>(4097, std::max<int>(0, iConst92 + 1));
		float fConst94 = std::floor(fConst91);
		fConst95 = fConst91 - fConst94;
		iConst96 = std::min<int>(4097, std::max<int>(0, iConst92));
		fConst97 = fConst94 + (1.0f - fConst91);
		float fConst98 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.04392436f * fConst0));
		int iConst99 = int(std::min<float>(65537.0f, fConst98));
		iConst100 = std::min<int>(65537, std::max<int>(0, iConst99 + 1));
		float fConst101 = std::floor(fConst98);
		fConst102 = fConst98 - fConst101;
		iConst103 = std::min<int>(65537, std::max<int>(0, iConst99));
		fConst104 = fConst101 + (1.0f - fConst98);
		float fConst105 = std::max<float>(0.0f, 0.0085f * fConst0 + -1.0f);
		int iConst106 = int(std::min<float>(4097.0f, fConst105));
		iConst107 = std::min<int>(4097, std::max<int>(0, iConst106 + 1));
		float fConst108 = std::floor(fConst105);
		fConst109 = fConst105 - fConst108;
		iConst110 = std::min<int>(4097, std::max<int>(0, iConst106));
		fConst111 = fConst108 + (1.0f - fConst105);
		float fConst112 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.08103809f * fConst0));
		int iConst113 = int(std::min<float>(65537.0f, fConst112));
		iConst114 = std::min<int>(65537, std::max<int>(0, iConst113 + 1));
		float fConst115 = std::floor(fConst112);
		fConst116 = fConst112 - fConst115;
		iConst117 = std::min<int>(65537, std::max<int>(0, iConst113));
		fConst118 = fConst115 + (1.0f - fConst112);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(12.0f);
		fHslider1 = FAUSTFLOAT(0.35f);
		fHslider2 = FAUSTFLOAT(7e+03f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec16[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec14[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 512; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec12[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 8192; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec10[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec21[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 1024; l7 = l7 + 1) {
			fVec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec19[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 8192; l9 = l9 + 1) {
			fVec3[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec17[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 1024; l11 = l11 + 1) {
			fVec4[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec25[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 16384; l13 = l13 + 1) {
			fVec5[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec23[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 256; l15 = l15 + 1) {
			fVec6[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec29[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 8192; l17 = l17 + 1) {
			fVec7[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec27[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2048; l19 = l19 + 1) {
			fVec8[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec33[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 16384; l21 = l21 + 1) {
			fVec9[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec31[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2048; l23 = l23 + 1) {
			fVec10[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec37[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 16384; l25 = l25 + 1) {
			fVec11[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec35[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 1024; l27 = l27 + 1) {
			fVec12[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec41[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 16384; l29 = l29 + 1) {
			fVec13[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec39[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2048; l31 = l31 + 1) {
			fVec14[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec45[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 16384; l33 = l33 + 1) {
			fVec15[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec43[l34] = 0.0f;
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
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec8[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec9[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 131072; l43 = l43 + 1) {
			fRec0[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 131072; l44 = l44 + 1) {
			fRec1[l44] = 0.0f;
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
	virtual Fr_shimmer* clone() {
		return new Fr_shimmer();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0115f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Damping", &fHslider2, FAUSTFLOAT(7e+03f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.5e+04f), FAUSTFLOAT(13.5f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "st");
		ui_interface->addHorizontalSlider("Interval", &fHslider0, FAUSTFLOAT(12.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Climb", &fHslider1, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0006f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider4, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(2.0f, 0.083333336f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst20 * float(fHslider2), 1.5676547f)));
		float fSlow3 = fSlow2 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 + 1.0f));
		float fSlow4 = 2.0f * fSlow3;
		float fSlow5 = float(fHslider3);
		float fSlow6 = std::pow(0.001f, 0.03186584f / fSlow5);
		float fSlow7 = std::pow(0.001f, 0.036863547f / fSlow5);
		float fSlow8 = std::pow(0.001f, 0.05081727f / fSlow5);
		float fSlow9 = std::pow(0.001f, 0.02674f / fSlow5);
		float fSlow10 = std::pow(0.001f, 0.0700494f / fSlow5);
		float fSlow11 = std::pow(0.001f, 0.05878435f / fSlow5);
		float fSlow12 = std::pow(0.001f, 0.04392436f / fSlow5);
		float fSlow13 = std::pow(0.001f, 0.08103809f / fSlow5);
		float fSlow14 = float(fHslider4);
		float fSlow15 = 1.0f - fSlow14;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec16[0] = std::fmod(fConst1 + (fRec16[1] + 1.0f - fSlow0), fConst1);
			float fTemp0 = std::max<float>(0.0f, fConst1 + fRec16[0]);
			int iTemp1 = int(std::min<float>(65537.0f, fTemp0));
			int iTemp2 = std::min<int>(65537, std::max<int>(0, iTemp1 + 1)) + 1;
			float fTemp3 = std::floor(fTemp0);
			float fTemp4 = fTemp0 - fTemp3;
			int iTemp5 = std::min<int>(65537, std::max<int>(0, iTemp1)) + 1;
			float fTemp6 = fTemp3 + (1.0f - fTemp0);
			float fTemp7 = std::min<float>(fConst2 * fRec16[0], 1.0f);
			float fTemp8 = 1.0f - fTemp7;
			float fTemp9 = std::max<float>(0.0f, fRec16[0]);
			int iTemp10 = int(std::min<float>(65537.0f, fTemp9));
			int iTemp11 = std::min<int>(65537, std::max<int>(0, iTemp10 + 1)) + 1;
			float fTemp12 = std::floor(fTemp9);
			float fTemp13 = fTemp9 - fTemp12;
			int iTemp14 = std::min<int>(65537, std::max<int>(0, iTemp10)) + 1;
			float fTemp15 = fTemp12 + (1.0f - fTemp9);
			float fTemp16 = fTemp7 * (fTemp15 * fRec1[(IOTA0 - iTemp14) & 131071] + fTemp13 * fRec1[(IOTA0 - iTemp11) & 131071]) + fTemp8 * (fTemp6 * fRec1[(IOTA0 - iTemp5) & 131071] + fTemp4 * fRec1[(IOTA0 - iTemp2) & 131071]) - fRec14[1];
			fRec14[0] = fRec14[1] + fConst5 * fTemp16;
			float fRec15 = fConst4 * fTemp16;
			float fTemp17 = float(input1[i0]);
			float fTemp18 = fTemp17 + fSlow1 * fRec15;
			float fTemp19 = fTemp18 - 0.6f * fRec12[1];
			fVec0[IOTA0 & 511] = fTemp19;
			fRec12[0] = fConst12 * fVec0[(IOTA0 - iConst11) & 511] + fConst10 * fVec0[(IOTA0 - iConst8) & 511];
			float fRec13 = 0.6f * fTemp19;
			float fTemp20 = fRec12[1] + fRec13 + fRec3[1];
			fVec1[IOTA0 & 8191] = fTemp20;
			float fTemp21 = fConst19 * fVec1[(IOTA0 - iConst18) & 8191] + fConst17 * fVec1[(IOTA0 - iConst15) & 8191] - fRec10[1];
			fRec10[0] = fRec10[1] + fSlow4 * fTemp21;
			float fRec11 = fRec10[1] + fSlow3 * fTemp21;
			float fTemp22 = fSlow6 * fRec11;
			float fTemp23 = (fRec0[(IOTA0 - iTemp14) & 131071] * fTemp15 + fTemp13 * fRec0[(IOTA0 - iTemp11) & 131071]) * fTemp7 + (fRec0[(IOTA0 - iTemp5) & 131071] * fTemp6 + fTemp4 * fRec0[(IOTA0 - iTemp2) & 131071]) * fTemp8 - fRec21[1];
			fRec21[0] = fRec21[1] + fConst5 * fTemp23;
			float fRec22 = fConst4 * fTemp23;
			float fTemp24 = float(input0[i0]);
			float fTemp25 = fTemp24 + fSlow1 * fRec22;
			float fTemp26 = fTemp25 - 0.6f * fRec19[1];
			fVec2[IOTA0 & 1023] = fTemp26;
			fRec19[0] = fConst27 * fVec2[(IOTA0 - iConst26) & 1023] + fConst25 * fVec2[(IOTA0 - iConst23) & 1023];
			float fRec20 = 0.6f * fTemp26;
			float fTemp27 = fRec19[1] + fRec20 + fRec4[1];
			fVec3[IOTA0 & 8191] = fTemp27;
			float fTemp28 = fConst34 * fVec3[(IOTA0 - iConst33) & 8191] + fConst32 * fVec3[(IOTA0 - iConst30) & 8191] - fRec17[1];
			fRec17[0] = fRec17[1] + fSlow4 * fTemp28;
			float fRec18 = fRec17[1] + fSlow3 * fTemp28;
			float fTemp29 = fSlow7 * fRec18;
			float fTemp30 = fTemp25 - 0.6f * fRec25[1];
			fVec4[IOTA0 & 1023] = fTemp30;
			fRec25[0] = fConst41 * fVec4[(IOTA0 - iConst40) & 1023] + fConst39 * fVec4[(IOTA0 - iConst37) & 1023];
			float fRec26 = 0.6f * fTemp30;
			float fTemp31 = fRec25[1] + fRec26 + fRec6[1];
			fVec5[IOTA0 & 16383] = fTemp31;
			float fTemp32 = fConst48 * fVec5[(IOTA0 - iConst47) & 16383] + fConst46 * fVec5[(IOTA0 - iConst44) & 16383] - fRec23[1];
			fRec23[0] = fRec23[1] + fSlow4 * fTemp32;
			float fRec24 = fRec23[1] + fSlow3 * fTemp32;
			float fTemp33 = fSlow8 * fRec24;
			float fTemp34 = fTemp25 - 0.6f * fRec29[1];
			fVec6[IOTA0 & 255] = fTemp34;
			fRec29[0] = fConst55 * fVec6[(IOTA0 - iConst54) & 255] + fConst53 * fVec6[(IOTA0 - iConst51) & 255];
			float fRec30 = 0.6f * fTemp34;
			float fTemp35 = fRec29[1] + fRec30 + fRec2[1];
			fVec7[IOTA0 & 8191] = fTemp35;
			float fTemp36 = fConst62 * fVec7[(IOTA0 - iConst61) & 8191] + fConst60 * fVec7[(IOTA0 - iConst58) & 8191] - fRec27[1];
			fRec27[0] = fRec27[1] + fSlow4 * fTemp36;
			float fRec28 = fRec27[1] + fSlow3 * fTemp36;
			float fTemp37 = fSlow9 * fRec28;
			float fTemp38 = fTemp37 + fTemp33;
			float fTemp39 = fTemp25 - 0.6f * fRec33[1];
			fVec8[IOTA0 & 2047] = fTemp39;
			fRec33[0] = fConst69 * fVec8[(IOTA0 - iConst68) & 2047] + fConst67 * fVec8[(IOTA0 - iConst65) & 2047];
			float fRec34 = 0.6f * fTemp39;
			float fTemp40 = fRec33[1] + fRec34 + fRec8[1];
			fVec9[IOTA0 & 16383] = fTemp40;
			float fTemp41 = fConst76 * fVec9[(IOTA0 - iConst75) & 16383] + fConst74 * fVec9[(IOTA0 - iConst72) & 16383] - fRec31[1];
			fRec31[0] = fRec31[1] + fSlow4 * fTemp41;
			float fRec32 = fRec31[1] + fSlow3 * fTemp41;
			float fTemp42 = fSlow10 * fRec32;
			float fTemp43 = fTemp42 + fTemp38 + fTemp29;
			float fTemp44 = fTemp18 - 0.6f * fRec37[1];
			fVec10[IOTA0 & 2047] = fTemp44;
			fRec37[0] = fConst83 * fVec10[(IOTA0 - iConst82) & 2047] + fConst81 * fVec10[(IOTA0 - iConst79) & 2047];
			float fRec38 = 0.6f * fTemp44;
			float fTemp45 = fRec37[1] + fRec38 + fRec7[1];
			fVec11[IOTA0 & 16383] = fTemp45;
			float fTemp46 = fConst90 * fVec11[(IOTA0 - iConst89) & 16383] + fConst88 * fVec11[(IOTA0 - iConst86) & 16383] - fRec35[1];
			fRec35[0] = fRec35[1] + fSlow4 * fTemp46;
			float fRec36 = fRec35[1] + fSlow3 * fTemp46;
			float fTemp47 = fSlow11 * fRec36;
			float fTemp48 = fTemp18 - 0.6f * fRec41[1];
			fVec12[IOTA0 & 1023] = fTemp48;
			fRec41[0] = fConst97 * fVec12[(IOTA0 - iConst96) & 1023] + fConst95 * fVec12[(IOTA0 - iConst93) & 1023];
			float fRec42 = 0.6f * fTemp48;
			float fTemp49 = fRec41[1] + fRec42 + fRec5[1];
			fVec13[IOTA0 & 16383] = fTemp49;
			float fTemp50 = fConst104 * fVec13[(IOTA0 - iConst103) & 16383] + fConst102 * fVec13[(IOTA0 - iConst100) & 16383] - fRec39[1];
			fRec39[0] = fRec39[1] + fSlow4 * fTemp50;
			float fRec40 = fRec39[1] + fSlow3 * fTemp50;
			float fTemp51 = fSlow12 * fRec40;
			float fTemp52 = fTemp18 - 0.6f * fRec45[1];
			fVec14[IOTA0 & 2047] = fTemp52;
			fRec45[0] = fConst111 * fVec14[(IOTA0 - iConst110) & 2047] + fConst109 * fVec14[(IOTA0 - iConst107) & 2047];
			float fRec46 = 0.6f * fTemp52;
			float fTemp53 = fRec45[1] + fRec46 + fRec9[1];
			fVec15[IOTA0 & 16383] = fTemp53;
			float fTemp54 = fConst118 * fVec15[(IOTA0 - iConst117) & 16383] + fConst116 * fVec15[(IOTA0 - iConst114) & 16383] - fRec43[1];
			fRec43[0] = fRec43[1] + fSlow4 * fTemp54;
			float fRec44 = fRec43[1] + fSlow3 * fTemp54;
			float fTemp55 = fSlow13 * fRec44;
			fRec2[0] = 0.35355338f * (fTemp55 + fTemp51 + fTemp47 + fTemp43 + fTemp22);
			fRec3[0] = 0.35355338f * (fTemp43 - (fTemp55 + fTemp22 + fTemp47 + fTemp51));
			float fTemp56 = fTemp29 + fTemp42;
			fRec4[0] = 0.35355338f * (fTemp47 + fTemp38 + fTemp22 - (fTemp55 + fTemp56 + fTemp51));
			fRec5[0] = 0.35355338f * (fTemp55 + fTemp38 + fTemp51 - (fTemp47 + fTemp56 + fTemp22));
			float fTemp57 = fTemp33 + fTemp42;
			float fTemp58 = fTemp37 + fTemp29;
			fRec6[0] = 0.35355338f * (fTemp51 + fTemp22 + fTemp58 - (fTemp55 + fTemp47 + fTemp57));
			fRec7[0] = 0.35355338f * (fTemp55 + fTemp47 + fTemp58 - (fTemp51 + fTemp22 + fTemp57));
			float fTemp59 = fTemp33 + fTemp29;
			float fTemp60 = fTemp37 + fTemp42;
			fRec8[0] = 0.35355338f * (fTemp55 + fTemp22 + fTemp60 - (fTemp51 + fTemp47 + fTemp59));
			fRec9[0] = 0.35355338f * (fTemp51 + fTemp47 + fTemp60 - (fTemp55 + fTemp22 + fTemp59));
			fRec0[IOTA0 & 131071] = fRec2[0] + fRec4[0] + fRec6[0] + fRec8[0];
			fRec1[IOTA0 & 131071] = fRec3[0] + fRec5[0] + fRec7[0] + fRec9[0];
			output0[i0] = FAUSTFLOAT(fSlow15 * fTemp24 + fSlow14 * fRec0[IOTA0 & 131071]);
			output1[i0] = FAUSTFLOAT(fSlow15 * fTemp17 + fSlow14 * fRec1[IOTA0 & 131071]);
			IOTA0 = IOTA0 + 1;
			fRec16[1] = fRec16[0];
			fRec14[1] = fRec14[0];
			fRec12[1] = fRec12[0];
			fRec10[1] = fRec10[0];
			fRec21[1] = fRec21[0];
			fRec19[1] = fRec19[0];
			fRec17[1] = fRec17[0];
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
			fRec45[1] = fRec45[0];
			fRec43[1] = fRec43[0];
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
dsp* makeFr_shimmer()    { return new Fr_shimmer(); }
