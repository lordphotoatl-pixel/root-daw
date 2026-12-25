// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

class Fp_pwmpadSIG0 {
  private:
	int iVec4[2];
	int iRec8[2];
  public:
	int getNumInputsFp_pwmpadSIG0() {
		return 0;
	}
	int getNumOutputsFp_pwmpadSIG0() {
		return 1;
	}
	void instanceInitFp_pwmpadSIG0(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec4[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec8[l9] = 0;
		}
	}
	void fillFp_pwmpadSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec4[0] = 1;
			iRec8[0] = (iVec4[1] + iRec8[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec8[0]));
			iVec4[1] = iVec4[0];
			iRec8[1] = iRec8[0];
		}
	}
};
static Fp_pwmpadSIG0* newFp_pwmpadSIG0() { return (Fp_pwmpadSIG0*)new Fp_pwmpadSIG0(); }
static void deleteFp_pwmpadSIG0(Fp_pwmpadSIG0* dsp) { delete dsp; }
static float Fp_pwmpad_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Fp_pwmpadSIG0[65536];
class Fp_pwmpad : public dsp {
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
	float fConst2;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst3;
	FAUSTFLOAT fHslider4;
	float fConst4;
	int iRec6[2];
	int iRec7[2];
	float fVec2[2];
	float fConst5;
	int IOTA0;
	float fVec3[8192];
	FAUSTFLOAT fHslider5;
	int iRec9[2];
	int iRec10[2];
	float fVec5[2];
	float fConst6;
	float fRec5[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider6;
	int iRec15[2];
	int iRec16[2];
	float fVec6[2];
	float fVec7[8192];
	float fConst7;
	int iRec17[2];
	int iRec18[2];
	float fVec8[2];
	float fRec14[2];
	float fRec11[2];
	float fRec12[2];
 public:
	Fp_pwmpad() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fp_pwmpadSIG0* sig0 = newFp_pwmpadSIG0();
		sig0->instanceInitFp_pwmpadSIG0(sample_rate);
		sig0->fillFp_pwmpadSIG0(65536, ftbl0Fp_pwmpadSIG0);
		deleteFp_pwmpadSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 1.5f * fConst0);
		fConst3 = 3.1415927f / fConst0;
		fConst4 = 1.0f / fConst0;
		fConst5 = 0.25f * fConst0;
		fConst6 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst7 = 1.31f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.2f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.4f);
		fHslider3 = FAUSTFLOAT(1.6e+03f);
		fHslider4 = FAUSTFLOAT(2.2e+02f);
		fHslider5 = FAUSTFLOAT(0.27f);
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
		IOTA0 = 0;
		for (int l7 = 0; l7 < 8192; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec9[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec10[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec5[l12] = 0.0f;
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
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec15[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec16[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fVec6[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 8192; l19 = l19 + 1) {
			fVec7[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec17[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec18[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fVec8[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec14[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec11[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec12[l25] = 0.0f;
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
	virtual Fp_pwmpad* clone() {
		return new Fp_pwmpad();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider5, "1", "");
		ui_interface->declare(&fHslider5, "scale", "log");
		ui_interface->declare(&fHslider5, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider5, FAUSTFLOAT(0.27f), FAUSTFLOAT(0.03f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00497f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider3, FAUSTFLOAT(1.6e+03f), FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.85f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Bloom", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00499f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.05f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00795f));
		ui_interface->addHorizontalSlider("freq", &fHslider4, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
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
		float fSlow5 = 1.5e+03f * float(fHslider2);
		float fSlow6 = float(fHslider3);
		float fSlow7 = float(fHslider4);
		float fSlow8 = std::max<float>(0.9985f * fSlow7, 23.44895f);
		float fSlow9 = std::max<float>(2e+01f, std::fabs(fSlow8));
		float fSlow10 = fConst4 * fSlow9;
		float fSlow11 = 1.0737418e+09f * (fSlow10 - std::rint(fSlow10));
		float fSlow12 = std::floor(fSlow11);
		int iSlow13 = int(16777216.0f * (fSlow11 - fSlow12));
		int iSlow14 = int(fSlow12);
		float fSlow15 = fConst5 / fSlow9;
		float fSlow16 = float(fHslider5);
		float fSlow17 = fConst4 * fSlow16;
		float fSlow18 = 1.0737418e+09f * (fSlow17 - std::rint(fSlow17));
		float fSlow19 = std::floor(fSlow18);
		int iSlow20 = int(16777216.0f * (fSlow18 - fSlow19));
		int iSlow21 = int(fSlow19);
		float fSlow22 = fConst0 / fSlow8;
		float fSlow23 = 0.7f * float(fHslider6);
		float fSlow24 = std::max<float>(1.0015f * fSlow7, 23.44895f);
		float fSlow25 = std::max<float>(2e+01f, std::fabs(fSlow24));
		float fSlow26 = fConst4 * fSlow25;
		float fSlow27 = 1.0737418e+09f * (fSlow26 - std::rint(fSlow26));
		float fSlow28 = std::floor(fSlow27);
		int iSlow29 = int(16777216.0f * (fSlow27 - fSlow28));
		int iSlow30 = int(fSlow28);
		float fSlow31 = fConst5 / fSlow25;
		float fSlow32 = fConst7 * fSlow16;
		float fSlow33 = 1.0737418e+09f * (fSlow32 - std::rint(fSlow32));
		float fSlow34 = std::floor(fSlow33);
		int iSlow35 = int(16777216.0f * (fSlow33 - fSlow34));
		int iSlow36 = int(fSlow34);
		float fSlow37 = fConst0 / fSlow24;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = float(iRec0[0]);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp1 = std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], 1.0f) * (1.0f - fSlow2 * fTemp0));
			float fTemp2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * (fSlow6 + fSlow5 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) - fConst1 * fTemp0)), 1.5676547f)));
			float fTemp3 = fTemp2 + 1.4142135f;
			float fTemp4 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp2 * fTemp3 + 1.0f));
			int iTemp5 = 1 - iVec0[1];
			int iTemp6 = iSlow13 + iRec7[1];
			iRec6[0] = ((iTemp5) ? 0 : (iSlow14 + iRec6[1] + (iTemp6 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp5) ? 0 : iTemp6 & 16777215);
			float fTemp7 = Fp_pwmpad_faustpower2_f(1.1920929e-07f * float(iRec6[0] >> 6) + -1.0f);
			fVec2[0] = fTemp7;
			float fTemp8 = float(iVec0[1]);
			float fTemp9 = fSlow15 * fTemp8 * (fTemp7 - fVec2[1]);
			fVec3[IOTA0 & 8191] = fTemp9;
			int iTemp10 = iSlow20 + iRec10[1];
			iRec9[0] = ((iTemp5) ? 0 : (iSlow21 + iRec9[1] + (iTemp10 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp5) ? 0 : iTemp10 & 16777215);
			float fTemp11 = std::max<float>(0.0f, std::min<float>(8191.0f, fSlow22 * (0.5f - 0.4f * ftbl0Fp_pwmpadSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec9[0] >> 6)), 65535))])));
			int iTemp12 = int(fTemp11);
			float fTemp13 = std::floor(fTemp11);
			float fTemp14 = fVec3[(IOTA0 - iTemp12) & 8191] * (fTemp13 + (1.0f - fTemp11)) + (fTemp11 - fTemp13) * fVec3[(IOTA0 - (iTemp12 + 1)) & 8191];
			fVec5[0] = fTemp9 - fTemp14;
			fRec5[0] = fConst6 * fRec5[1] + fTemp9 - (fTemp14 + fVec5[1]);
			float fTemp15 = fTemp2 * (fRec5[0] - (fTemp3 * fRec2[1] + fRec3[1])) * fTemp4;
			fRec2[0] = fRec2[1] + 2.0f * fTemp15;
			float fTemp16 = fRec2[1] + fTemp15;
			float fTemp17 = fTemp2 * fTemp16;
			fRec3[0] = fRec3[1] + 2.0f * fTemp17;
			float fRec4 = fRec3[1] + fTemp17;
			output0[i0] = FAUSTFLOAT(fSlow23 * fRec4 * fTemp1);
			int iTemp18 = iSlow29 + iRec16[1];
			iRec15[0] = ((iTemp5) ? 0 : (iSlow30 + iRec15[1] + (iTemp18 >> 24)) & 1073741823);
			iRec16[0] = ((iTemp5) ? 0 : iTemp18 & 16777215);
			float fTemp19 = Fp_pwmpad_faustpower2_f(1.1920929e-07f * float(iRec15[0] >> 6) + -1.0f);
			fVec6[0] = fTemp19;
			float fTemp20 = fSlow31 * fTemp8 * (fTemp19 - fVec6[1]);
			fVec7[IOTA0 & 8191] = fTemp20;
			int iTemp21 = iSlow35 + iRec18[1];
			iRec17[0] = ((iTemp5) ? 0 : (iSlow36 + iRec17[1] + (iTemp21 >> 24)) & 1073741823);
			iRec18[0] = ((iTemp5) ? 0 : iTemp21 & 16777215);
			float fTemp22 = std::max<float>(0.0f, std::min<float>(8191.0f, fSlow37 * (0.5f - 0.4f * ftbl0Fp_pwmpadSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec17[0] >> 6)), 65535))])));
			int iTemp23 = int(fTemp22);
			float fTemp24 = std::floor(fTemp22);
			float fTemp25 = fVec7[(IOTA0 - iTemp23) & 8191] * (fTemp24 + (1.0f - fTemp22)) + (fTemp22 - fTemp24) * fVec7[(IOTA0 - (iTemp23 + 1)) & 8191];
			fVec8[0] = fTemp20 - fTemp25;
			fRec14[0] = fConst6 * fRec14[1] + fTemp20 - (fTemp25 + fVec8[1]);
			float fTemp26 = fTemp2 * fTemp4 * (fRec14[0] - (fTemp3 * fRec11[1] + fRec12[1]));
			fRec11[0] = fRec11[1] + 2.0f * fTemp26;
			float fTemp27 = fRec11[1] + fTemp26;
			float fTemp28 = fTemp2 * fTemp27;
			fRec12[0] = fRec12[1] + 2.0f * fTemp28;
			float fRec13 = fRec12[1] + fTemp28;
			output1[i0] = FAUSTFLOAT(fSlow23 * fRec13 * fTemp1);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fVec2[1] = fVec2[0];
			IOTA0 = IOTA0 + 1;
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			fVec5[1] = fVec5[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			iRec15[1] = iRec15[0];
			iRec16[1] = iRec16[0];
			fVec6[1] = fVec6[0];
			iRec17[1] = iRec17[0];
			iRec18[1] = iRec18[0];
			fVec8[1] = fVec8[0];
			fRec14[1] = fRec14[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
		}
	}
};
dsp* makeFp_pwmpad()    { return new Fp_pwmpad(); }

class Fp_drift : public dsp {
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
	float fConst2;
	float fRec6[2];
	float fRec7[2];
	int iRec8[2];
	float fRec5[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fConst3;
	int iRec9[2];
	int iRec10[2];
	FAUSTFLOAT fHslider5;
	float fConst4;
	float fConst5;
	float fRec15[2];
	float fRec16[2];
	float fRec14[2];
	float fRec11[2];
	float fRec12[2];
	float fConst6;
	int iRec17[2];
	int iRec18[2];
	float fConst7;
	float fConst8;
	float fRec23[2];
	float fRec24[2];
	float fRec22[2];
	float fRec19[2];
	float fRec20[2];
	float fConst9;
	int iRec25[2];
	int iRec26[2];
	float fConst10;
	float fConst11;
	float fRec31[2];
	float fRec32[2];
	float fRec30[2];
	float fRec27[2];
	float fRec28[2];
	float fConst12;
	int iRec33[2];
	int iRec34[2];
	float fConst13;
	float fConst14;
	float fRec39[2];
	float fRec40[2];
	float fRec38[2];
	float fRec35[2];
	float fRec36[2];
	float fConst15;
	int iRec41[2];
	int iRec42[2];
	float fConst16;
	float fConst17;
	float fRec47[2];
	float fRec48[2];
	float fRec46[2];
	float fRec43[2];
	float fRec44[2];
	float fConst18;
	int iRec49[2];
	int iRec50[2];
	float fConst19;
	float fConst20;
	float fRec55[2];
	float fRec56[2];
	float fRec54[2];
	float fRec51[2];
	float fRec52[2];
	float fConst21;
	int iRec57[2];
	int iRec58[2];
	float fConst22;
	float fConst23;
	float fRec63[2];
	float fRec64[2];
	float fRec62[2];
	float fRec59[2];
	float fRec60[2];
	float fConst24;
	int iRec65[2];
	int iRec66[2];
	float fConst25;
	float fConst26;
	float fRec71[2];
	float fRec72[2];
	float fRec70[2];
	float fRec67[2];
	float fRec68[2];
	float fConst27;
	int iRec73[2];
	int iRec74[2];
	float fConst28;
	float fConst29;
	float fRec79[2];
	float fRec80[2];
	float fRec78[2];
	float fRec75[2];
	float fRec76[2];
	float fConst30;
	int iRec81[2];
	int iRec82[2];
	FAUSTFLOAT fHslider6;
	float fConst31;
	float fConst32;
	float fRec87[2];
	float fRec88[2];
	float fRec86[2];
	float fRec83[2];
	float fRec84[2];
	float fConst33;
	float fConst34;
	float fRec93[2];
	float fRec94[2];
	float fRec92[2];
	float fRec89[2];
	float fRec90[2];
	float fConst35;
	float fConst36;
	float fRec99[2];
	float fRec100[2];
	float fRec98[2];
	float fRec95[2];
	float fRec96[2];
	float fConst37;
	float fConst38;
	float fRec105[2];
	float fRec106[2];
	float fRec104[2];
	float fRec101[2];
	float fRec102[2];
	float fConst39;
	float fConst40;
	float fRec111[2];
	float fRec112[2];
	float fRec110[2];
	float fRec107[2];
	float fRec108[2];
	float fConst41;
	float fConst42;
	float fRec117[2];
	float fRec118[2];
	float fRec116[2];
	float fRec113[2];
	float fRec114[2];
	float fConst43;
	float fConst44;
	float fRec123[2];
	float fRec124[2];
	float fRec122[2];
	float fRec119[2];
	float fRec120[2];
	float fConst45;
	float fConst46;
	float fRec129[2];
	float fRec130[2];
	float fRec128[2];
	float fRec125[2];
	float fRec126[2];
	float fConst47;
	float fConst48;
	float fRec135[2];
	float fRec136[2];
	float fRec134[2];
	float fRec131[2];
	float fRec132[2];
	float fConst49;
	float fConst50;
	float fRec141[2];
	float fRec142[2];
	float fRec140[2];
	float fRec137[2];
	float fRec138[2];
 public:
	Fp_drift() {}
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
		fConst1 = 6.817256f / fConst0;
		fConst2 = 13.634512f / fConst0;
		fConst3 = 1e+01f / fConst0;
		fConst4 = 6.4088492f / fConst0;
		fConst5 = 12.8176985f / fConst0;
		fConst6 = 9.0f / fConst0;
		fConst7 = 6.000442f / fConst0;
		fConst8 = 12.000884f / fConst0;
		fConst9 = 8.0f / fConst0;
		fConst10 = 5.592035f / fConst0;
		fConst11 = 11.18407f / fConst0;
		fConst12 = 7.0f / fConst0;
		fConst13 = 5.183628f / fConst0;
		fConst14 = 10.367256f / fConst0;
		fConst15 = 6.0f / fConst0;
		fConst16 = 4.775221f / fConst0;
		fConst17 = 9.550442f / fConst0;
		fConst18 = 5.0f / fConst0;
		fConst19 = 4.3668137f / fConst0;
		fConst20 = 8.733627f / fConst0;
		fConst21 = 4.0f / fConst0;
		fConst22 = 3.9584067f / fConst0;
		fConst23 = 7.9168134f / fConst0;
		fConst24 = 3.0f / fConst0;
		fConst25 = 3.5499997f / fConst0;
		fConst26 = 7.0999994f / fConst0;
		fConst27 = 2.0f / fConst0;
		fConst28 = 3.1415927f / fConst0;
		fConst29 = 6.2831855f / fConst0;
		fConst30 = 1.0f / fConst0;
		fConst31 = 8.1053095f / fConst0;
		fConst32 = 16.210619f / fConst0;
		fConst33 = 7.696902f / fConst0;
		fConst34 = 15.393804f / fConst0;
		fConst35 = 7.288495f / fConst0;
		fConst36 = 14.57699f / fConst0;
		fConst37 = 6.880088f / fConst0;
		fConst38 = 13.760176f / fConst0;
		fConst39 = 6.4716806f / fConst0;
		fConst40 = 12.943361f / fConst0;
		fConst41 = 6.063274f / fConst0;
		fConst42 = 12.126548f / fConst0;
		fConst43 = 5.6548667f / fConst0;
		fConst44 = 11.309733f / fConst0;
		fConst45 = 5.24646f / fConst0;
		fConst46 = 10.49292f / fConst0;
		fConst47 = 4.8380527f / fConst0;
		fConst48 = 9.6761055f / fConst0;
		fConst49 = 4.4296455f / fConst0;
		fConst50 = 8.859291f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.8f);
		fHslider1 = FAUSTFLOAT(0.9f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fHslider3 = FAUSTFLOAT(0.6f);
		fHslider4 = FAUSTFLOAT(2.2e+02f);
		fHslider5 = FAUSTFLOAT(1.0f);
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
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec8[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec3[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec9[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec10[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec15[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec16[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec14[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec11[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec12[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec17[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec18[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec23[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec24[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec22[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec19[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec20[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			iRec25[l24] = 0;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec26[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec31[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec32[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec30[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec27[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec28[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			iRec33[l31] = 0;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			iRec34[l32] = 0;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec39[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec40[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec38[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec35[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec36[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			iRec41[l38] = 0;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			iRec42[l39] = 0;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec47[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec48[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec46[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec43[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec44[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			iRec49[l45] = 0;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			iRec50[l46] = 0;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec55[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec56[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec54[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec51[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec52[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			iRec57[l52] = 0;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			iRec58[l53] = 0;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec63[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec64[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec62[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec59[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec60[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			iRec65[l59] = 0;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			iRec66[l60] = 0;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec71[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec72[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec70[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec67[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec68[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			iRec73[l66] = 0;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			iRec74[l67] = 0;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec79[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec80[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec78[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec75[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec76[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			iRec81[l73] = 0;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			iRec82[l74] = 0;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec87[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec88[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec86[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec83[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec84[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec93[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec94[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec92[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec89[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec90[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fRec99[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec100[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec98[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec95[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec96[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec105[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec106[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec104[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec101[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec102[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fRec111[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			fRec112[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			fRec110[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			fRec107[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 2; l99 = l99 + 1) {
			fRec108[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = l100 + 1) {
			fRec117[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = l101 + 1) {
			fRec118[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = l102 + 1) {
			fRec116[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 2; l103 = l103 + 1) {
			fRec113[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			fRec114[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = l105 + 1) {
			fRec123[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = l106 + 1) {
			fRec124[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec122[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = l108 + 1) {
			fRec119[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 2; l109 = l109 + 1) {
			fRec120[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 2; l110 = l110 + 1) {
			fRec129[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = l111 + 1) {
			fRec130[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			fRec128[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = l113 + 1) {
			fRec125[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 2; l114 = l114 + 1) {
			fRec126[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 2; l115 = l115 + 1) {
			fRec135[l115] = 0.0f;
		}
		for (int l116 = 0; l116 < 2; l116 = l116 + 1) {
			fRec136[l116] = 0.0f;
		}
		for (int l117 = 0; l117 < 2; l117 = l117 + 1) {
			fRec134[l117] = 0.0f;
		}
		for (int l118 = 0; l118 < 2; l118 = l118 + 1) {
			fRec131[l118] = 0.0f;
		}
		for (int l119 = 0; l119 < 2; l119 = l119 + 1) {
			fRec132[l119] = 0.0f;
		}
		for (int l120 = 0; l120 < 2; l120 = l120 + 1) {
			fRec141[l120] = 0.0f;
		}
		for (int l121 = 0; l121 < 2; l121 = l121 + 1) {
			fRec142[l121] = 0.0f;
		}
		for (int l122 = 0; l122 < 2; l122 = l122 + 1) {
			fRec140[l122] = 0.0f;
		}
		for (int l123 = 0; l123 < 2; l123 = l123 + 1) {
			fRec137[l123] = 0.0f;
		}
		for (int l124 = 0; l124 < 2; l124 = l124 + 1) {
			fRec138[l124] = 0.0f;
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
	virtual Fp_drift* clone() {
		return new Fp_drift();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Wind", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Change", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00595f));
		ui_interface->declare(&fHslider5, "3", "");
		ui_interface->addHorizontalSlider("Dark", &fHslider5, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0017f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.02f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00598f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(1.8f), FAUSTFLOAT(0.05f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.00895f));
		ui_interface->addHorizontalSlider("freq", &fHslider4, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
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
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow5, 1.5676547f)));
		float fSlow7 = fSlow6 + 1.4142135f;
		float fSlow8 = fConst2 * fSlow5;
		float fSlow9 = std::cos(fSlow8);
		float fSlow10 = std::sin(fSlow8);
		float fSlow11 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 * fSlow7 + 1.0f));
		float fSlow12 = 2.0f * fSlow11;
		float fSlow13 = 2.0f * fSlow6;
		float fSlow14 = float(fHslider3);
		float fSlow15 = float(fHslider4);
		float fSlow16 = fConst3 * fSlow15 * (0.0108f * fSlow14 + 1.0f);
		float fSlow17 = 1.0737418e+09f * (fSlow16 - std::rint(fSlow16));
		float fSlow18 = std::floor(fSlow17);
		int iSlow19 = int(16777216.0f * (fSlow17 - fSlow18));
		int iSlow20 = int(fSlow18);
		float fSlow21 = float(fHslider5);
		float fSlow22 = 1.0f / std::pow(1e+01f, fSlow21);
		float fSlow23 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * fSlow5, 1.5676547f)));
		float fSlow24 = fSlow23 + 1.4142135f;
		float fSlow25 = fConst5 * fSlow5;
		float fSlow26 = std::cos(fSlow25);
		float fSlow27 = std::sin(fSlow25);
		float fSlow28 = fSlow23 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow23 * fSlow24 + 1.0f));
		float fSlow29 = 2.0f * fSlow28;
		float fSlow30 = 2.0f * fSlow23;
		float fSlow31 = fConst6 * fSlow15 * (0.0096f * fSlow14 + 1.0f);
		float fSlow32 = 1.0737418e+09f * (fSlow31 - std::rint(fSlow31));
		float fSlow33 = std::floor(fSlow32);
		int iSlow34 = int(16777216.0f * (fSlow32 - fSlow33));
		int iSlow35 = int(fSlow33);
		float fSlow36 = 1.0f / std::pow(9.0f, fSlow21);
		float fSlow37 = std::tan(std::max<float>(0.0f, std::min<float>(fConst7 * fSlow5, 1.5676547f)));
		float fSlow38 = fSlow37 + 1.4142135f;
		float fSlow39 = fConst8 * fSlow5;
		float fSlow40 = std::cos(fSlow39);
		float fSlow41 = std::sin(fSlow39);
		float fSlow42 = fSlow37 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow37 * fSlow38 + 1.0f));
		float fSlow43 = 2.0f * fSlow42;
		float fSlow44 = 2.0f * fSlow37;
		float fSlow45 = fConst9 * fSlow15 * (0.0084f * fSlow14 + 1.0f);
		float fSlow46 = 1.0737418e+09f * (fSlow45 - std::rint(fSlow45));
		float fSlow47 = std::floor(fSlow46);
		int iSlow48 = int(16777216.0f * (fSlow46 - fSlow47));
		int iSlow49 = int(fSlow47);
		float fSlow50 = 1.0f / std::pow(8.0f, fSlow21);
		float fSlow51 = std::tan(std::max<float>(0.0f, std::min<float>(fConst10 * fSlow5, 1.5676547f)));
		float fSlow52 = fSlow51 + 1.4142135f;
		float fSlow53 = fConst11 * fSlow5;
		float fSlow54 = std::cos(fSlow53);
		float fSlow55 = std::sin(fSlow53);
		float fSlow56 = fSlow51 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow51 * fSlow52 + 1.0f));
		float fSlow57 = 2.0f * fSlow56;
		float fSlow58 = 2.0f * fSlow51;
		float fSlow59 = fConst12 * fSlow15 * (0.0072f * fSlow14 + 1.0f);
		float fSlow60 = 1.0737418e+09f * (fSlow59 - std::rint(fSlow59));
		float fSlow61 = std::floor(fSlow60);
		int iSlow62 = int(16777216.0f * (fSlow60 - fSlow61));
		int iSlow63 = int(fSlow61);
		float fSlow64 = 1.0f / std::pow(7.0f, fSlow21);
		float fSlow65 = std::tan(std::max<float>(0.0f, std::min<float>(fConst13 * fSlow5, 1.5676547f)));
		float fSlow66 = fSlow65 + 1.4142135f;
		float fSlow67 = fConst14 * fSlow5;
		float fSlow68 = std::cos(fSlow67);
		float fSlow69 = std::sin(fSlow67);
		float fSlow70 = fSlow65 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow65 * fSlow66 + 1.0f));
		float fSlow71 = 2.0f * fSlow70;
		float fSlow72 = 2.0f * fSlow65;
		float fSlow73 = fConst15 * fSlow15 * (0.006f * fSlow14 + 1.0f);
		float fSlow74 = 1.0737418e+09f * (fSlow73 - std::rint(fSlow73));
		float fSlow75 = std::floor(fSlow74);
		int iSlow76 = int(16777216.0f * (fSlow74 - fSlow75));
		int iSlow77 = int(fSlow75);
		float fSlow78 = 1.0f / std::pow(6.0f, fSlow21);
		float fSlow79 = std::tan(std::max<float>(0.0f, std::min<float>(fConst16 * fSlow5, 1.5676547f)));
		float fSlow80 = fSlow79 + 1.4142135f;
		float fSlow81 = fConst17 * fSlow5;
		float fSlow82 = std::cos(fSlow81);
		float fSlow83 = std::sin(fSlow81);
		float fSlow84 = fSlow79 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow79 * fSlow80 + 1.0f));
		float fSlow85 = 2.0f * fSlow84;
		float fSlow86 = 2.0f * fSlow79;
		float fSlow87 = fConst18 * fSlow15 * (0.0048f * fSlow14 + 1.0f);
		float fSlow88 = 1.0737418e+09f * (fSlow87 - std::rint(fSlow87));
		float fSlow89 = std::floor(fSlow88);
		int iSlow90 = int(16777216.0f * (fSlow88 - fSlow89));
		int iSlow91 = int(fSlow89);
		float fSlow92 = 1.0f / std::pow(5.0f, fSlow21);
		float fSlow93 = std::tan(std::max<float>(0.0f, std::min<float>(fConst19 * fSlow5, 1.5676547f)));
		float fSlow94 = fSlow93 + 1.4142135f;
		float fSlow95 = fConst20 * fSlow5;
		float fSlow96 = std::cos(fSlow95);
		float fSlow97 = std::sin(fSlow95);
		float fSlow98 = fSlow93 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow93 * fSlow94 + 1.0f));
		float fSlow99 = 2.0f * fSlow98;
		float fSlow100 = 2.0f * fSlow93;
		float fSlow101 = fConst21 * fSlow15 * (0.0036f * fSlow14 + 1.0f);
		float fSlow102 = 1.0737418e+09f * (fSlow101 - std::rint(fSlow101));
		float fSlow103 = std::floor(fSlow102);
		int iSlow104 = int(16777216.0f * (fSlow102 - fSlow103));
		int iSlow105 = int(fSlow103);
		float fSlow106 = 1.0f / std::pow(4.0f, fSlow21);
		float fSlow107 = std::tan(std::max<float>(0.0f, std::min<float>(fConst22 * fSlow5, 1.5676547f)));
		float fSlow108 = fSlow107 + 1.4142135f;
		float fSlow109 = fConst23 * fSlow5;
		float fSlow110 = std::cos(fSlow109);
		float fSlow111 = std::sin(fSlow109);
		float fSlow112 = fSlow107 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow107 * fSlow108 + 1.0f));
		float fSlow113 = 2.0f * fSlow112;
		float fSlow114 = 2.0f * fSlow107;
		float fSlow115 = fConst24 * fSlow15 * (0.0024f * fSlow14 + 1.0f);
		float fSlow116 = 1.0737418e+09f * (fSlow115 - std::rint(fSlow115));
		float fSlow117 = std::floor(fSlow116);
		int iSlow118 = int(16777216.0f * (fSlow116 - fSlow117));
		int iSlow119 = int(fSlow117);
		float fSlow120 = 1.0f / std::pow(3.0f, fSlow21);
		float fSlow121 = std::tan(std::max<float>(0.0f, std::min<float>(fConst25 * fSlow5, 1.5676547f)));
		float fSlow122 = fSlow121 + 1.4142135f;
		float fSlow123 = fConst26 * fSlow5;
		float fSlow124 = std::cos(fSlow123);
		float fSlow125 = std::sin(fSlow123);
		float fSlow126 = fSlow121 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow121 * fSlow122 + 1.0f));
		float fSlow127 = 2.0f * fSlow126;
		float fSlow128 = 2.0f * fSlow121;
		float fSlow129 = fConst27 * fSlow15 * (0.0012f * fSlow14 + 1.0f);
		float fSlow130 = 1.0737418e+09f * (fSlow129 - std::rint(fSlow129));
		float fSlow131 = std::floor(fSlow130);
		int iSlow132 = int(16777216.0f * (fSlow130 - fSlow131));
		int iSlow133 = int(fSlow131);
		float fSlow134 = 1.0f / std::pow(2.0f, fSlow21);
		float fSlow135 = std::tan(std::max<float>(0.0f, std::min<float>(fConst28 * fSlow5, 1.5676547f)));
		float fSlow136 = fSlow135 + 1.4142135f;
		float fSlow137 = fConst29 * fSlow5;
		float fSlow138 = std::cos(fSlow137);
		float fSlow139 = std::sin(fSlow137);
		float fSlow140 = fSlow135 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow135 * fSlow136 + 1.0f));
		float fSlow141 = 2.0f * fSlow140;
		float fSlow142 = 2.0f * fSlow135;
		float fSlow143 = fConst30 * fSlow15;
		float fSlow144 = 1.0737418e+09f * (fSlow143 - std::rint(fSlow143));
		float fSlow145 = std::floor(fSlow144);
		int iSlow146 = int(16777216.0f * (fSlow144 - fSlow145));
		int iSlow147 = int(fSlow145);
		float fSlow148 = 1.0f / std::pow(1.0f, fSlow21);
		float fSlow149 = 0.4f * float(fHslider6);
		float fSlow150 = std::tan(std::max<float>(0.0f, std::min<float>(fConst31 * fSlow5, 1.5676547f)));
		float fSlow151 = fSlow150 + 1.4142135f;
		float fSlow152 = fConst32 * fSlow5;
		float fSlow153 = std::cos(fSlow152);
		float fSlow154 = std::sin(fSlow152);
		float fSlow155 = fSlow150 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow150 * fSlow151 + 1.0f));
		float fSlow156 = 2.0f * fSlow155;
		float fSlow157 = 2.0f * fSlow150;
		float fSlow158 = std::tan(std::max<float>(0.0f, std::min<float>(fConst33 * fSlow5, 1.5676547f)));
		float fSlow159 = fSlow158 + 1.4142135f;
		float fSlow160 = fConst34 * fSlow5;
		float fSlow161 = std::cos(fSlow160);
		float fSlow162 = std::sin(fSlow160);
		float fSlow163 = fSlow158 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow158 * fSlow159 + 1.0f));
		float fSlow164 = 2.0f * fSlow163;
		float fSlow165 = 2.0f * fSlow158;
		float fSlow166 = std::tan(std::max<float>(0.0f, std::min<float>(fConst35 * fSlow5, 1.5676547f)));
		float fSlow167 = fSlow166 + 1.4142135f;
		float fSlow168 = fConst36 * fSlow5;
		float fSlow169 = std::cos(fSlow168);
		float fSlow170 = std::sin(fSlow168);
		float fSlow171 = fSlow166 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow166 * fSlow167 + 1.0f));
		float fSlow172 = 2.0f * fSlow171;
		float fSlow173 = 2.0f * fSlow166;
		float fSlow174 = std::tan(std::max<float>(0.0f, std::min<float>(fConst37 * fSlow5, 1.5676547f)));
		float fSlow175 = fSlow174 + 1.4142135f;
		float fSlow176 = fConst38 * fSlow5;
		float fSlow177 = std::cos(fSlow176);
		float fSlow178 = std::sin(fSlow176);
		float fSlow179 = fSlow174 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow174 * fSlow175 + 1.0f));
		float fSlow180 = 2.0f * fSlow179;
		float fSlow181 = 2.0f * fSlow174;
		float fSlow182 = std::tan(std::max<float>(0.0f, std::min<float>(fConst39 * fSlow5, 1.5676547f)));
		float fSlow183 = fSlow182 + 1.4142135f;
		float fSlow184 = fConst40 * fSlow5;
		float fSlow185 = std::cos(fSlow184);
		float fSlow186 = std::sin(fSlow184);
		float fSlow187 = fSlow182 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow182 * fSlow183 + 1.0f));
		float fSlow188 = 2.0f * fSlow187;
		float fSlow189 = 2.0f * fSlow182;
		float fSlow190 = std::tan(std::max<float>(0.0f, std::min<float>(fConst41 * fSlow5, 1.5676547f)));
		float fSlow191 = fSlow190 + 1.4142135f;
		float fSlow192 = fConst42 * fSlow5;
		float fSlow193 = std::cos(fSlow192);
		float fSlow194 = std::sin(fSlow192);
		float fSlow195 = fSlow190 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow190 * fSlow191 + 1.0f));
		float fSlow196 = 2.0f * fSlow195;
		float fSlow197 = 2.0f * fSlow190;
		float fSlow198 = std::tan(std::max<float>(0.0f, std::min<float>(fConst43 * fSlow5, 1.5676547f)));
		float fSlow199 = fSlow198 + 1.4142135f;
		float fSlow200 = fConst44 * fSlow5;
		float fSlow201 = std::cos(fSlow200);
		float fSlow202 = std::sin(fSlow200);
		float fSlow203 = fSlow198 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow198 * fSlow199 + 1.0f));
		float fSlow204 = 2.0f * fSlow203;
		float fSlow205 = 2.0f * fSlow198;
		float fSlow206 = std::tan(std::max<float>(0.0f, std::min<float>(fConst45 * fSlow5, 1.5676547f)));
		float fSlow207 = fSlow206 + 1.4142135f;
		float fSlow208 = fConst46 * fSlow5;
		float fSlow209 = std::cos(fSlow208);
		float fSlow210 = std::sin(fSlow208);
		float fSlow211 = fSlow206 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow206 * fSlow207 + 1.0f));
		float fSlow212 = 2.0f * fSlow211;
		float fSlow213 = 2.0f * fSlow206;
		float fSlow214 = std::tan(std::max<float>(0.0f, std::min<float>(fConst47 * fSlow5, 1.5676547f)));
		float fSlow215 = fSlow214 + 1.4142135f;
		float fSlow216 = fConst48 * fSlow5;
		float fSlow217 = std::cos(fSlow216);
		float fSlow218 = std::sin(fSlow216);
		float fSlow219 = fSlow214 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow214 * fSlow215 + 1.0f));
		float fSlow220 = 2.0f * fSlow219;
		float fSlow221 = 2.0f * fSlow214;
		float fSlow222 = std::tan(std::max<float>(0.0f, std::min<float>(fConst49 * fSlow5, 1.5676547f)));
		float fSlow223 = fSlow222 + 1.4142135f;
		float fSlow224 = fConst50 * fSlow5;
		float fSlow225 = std::cos(fSlow224);
		float fSlow226 = std::sin(fSlow224);
		float fSlow227 = fSlow222 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow222 * fSlow223 + 1.0f));
		float fSlow228 = 2.0f * fSlow227;
		float fSlow229 = 2.0f * fSlow222;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0])));
			fRec6[0] = fSlow10 * fRec7[1] + fSlow9 * fRec6[1];
			int iTemp1 = 1 - iVec0[1];
			float fTemp2 = float(iTemp1);
			fRec7[0] = fTemp2 + fSlow9 * fRec7[1] - fSlow10 * fRec6[1];
			iRec8[0] = 1103515245 * iRec8[1] + 12345;
			float fTemp3 = 4.656613e-10f * float(iRec8[0]);
			fRec5[0] = (((fRec6[1] <= 0.0f) & (fRec6[0] > 0.0f)) ? fTemp3 : fRec5[1]);
			float fTemp4 = fRec5[0] - (fSlow7 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fSlow12 * fTemp4;
			float fTemp5 = fRec2[1] + fSlow11 * fTemp4;
			fRec3[0] = fRec3[1] + fSlow13 * fTemp5;
			float fRec4 = fRec3[1] + fSlow6 * fTemp5;
			int iTemp6 = iSlow19 + iRec10[1];
			iRec9[0] = ((iTemp1) ? 0 : (iSlow20 + iRec9[1] + (iTemp6 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp1) ? 0 : iTemp6 & 16777215);
			float fTemp7 = 5.9604645e-08f * float(iRec9[0] >> 6);
			float fTemp8 = std::sin(6.2831855f * (fTemp7 - std::floor(fTemp7)));
			fRec15[0] = fSlow27 * fRec16[1] + fSlow26 * fRec15[1];
			fRec16[0] = fTemp2 + fSlow26 * fRec16[1] - fSlow27 * fRec15[1];
			fRec14[0] = (((fRec15[1] <= 0.0f) & (fRec15[0] > 0.0f)) ? fTemp3 : fRec14[1]);
			float fTemp9 = fRec14[0] - (fSlow24 * fRec11[1] + fRec12[1]);
			fRec11[0] = fRec11[1] + fSlow29 * fTemp9;
			float fTemp10 = fRec11[1] + fSlow28 * fTemp9;
			fRec12[0] = fRec12[1] + fSlow30 * fTemp10;
			float fRec13 = fRec12[1] + fSlow23 * fTemp10;
			int iTemp11 = iSlow34 + iRec18[1];
			iRec17[0] = ((iTemp1) ? 0 : (iSlow35 + iRec17[1] + (iTemp11 >> 24)) & 1073741823);
			iRec18[0] = ((iTemp1) ? 0 : iTemp11 & 16777215);
			float fTemp12 = 5.9604645e-08f * float(iRec17[0] >> 6);
			float fTemp13 = std::sin(6.2831855f * (fTemp12 - std::floor(fTemp12)));
			fRec23[0] = fSlow41 * fRec24[1] + fSlow40 * fRec23[1];
			fRec24[0] = fTemp2 + fSlow40 * fRec24[1] - fSlow41 * fRec23[1];
			fRec22[0] = (((fRec23[1] <= 0.0f) & (fRec23[0] > 0.0f)) ? fTemp3 : fRec22[1]);
			float fTemp14 = fRec22[0] - (fSlow38 * fRec19[1] + fRec20[1]);
			fRec19[0] = fRec19[1] + fSlow43 * fTemp14;
			float fTemp15 = fRec19[1] + fSlow42 * fTemp14;
			fRec20[0] = fRec20[1] + fSlow44 * fTemp15;
			float fRec21 = fRec20[1] + fSlow37 * fTemp15;
			int iTemp16 = iSlow48 + iRec26[1];
			iRec25[0] = ((iTemp1) ? 0 : (iSlow49 + iRec25[1] + (iTemp16 >> 24)) & 1073741823);
			iRec26[0] = ((iTemp1) ? 0 : iTemp16 & 16777215);
			float fTemp17 = 5.9604645e-08f * float(iRec25[0] >> 6);
			float fTemp18 = std::sin(6.2831855f * (fTemp17 - std::floor(fTemp17)));
			fRec31[0] = fSlow55 * fRec32[1] + fSlow54 * fRec31[1];
			fRec32[0] = fTemp2 + fSlow54 * fRec32[1] - fSlow55 * fRec31[1];
			fRec30[0] = (((fRec31[1] <= 0.0f) & (fRec31[0] > 0.0f)) ? fTemp3 : fRec30[1]);
			float fTemp19 = fRec30[0] - (fSlow52 * fRec27[1] + fRec28[1]);
			fRec27[0] = fRec27[1] + fSlow57 * fTemp19;
			float fTemp20 = fRec27[1] + fSlow56 * fTemp19;
			fRec28[0] = fRec28[1] + fSlow58 * fTemp20;
			float fRec29 = fRec28[1] + fSlow51 * fTemp20;
			int iTemp21 = iSlow62 + iRec34[1];
			iRec33[0] = ((iTemp1) ? 0 : (iSlow63 + iRec33[1] + (iTemp21 >> 24)) & 1073741823);
			iRec34[0] = ((iTemp1) ? 0 : iTemp21 & 16777215);
			float fTemp22 = 5.9604645e-08f * float(iRec33[0] >> 6);
			float fTemp23 = std::sin(6.2831855f * (fTemp22 - std::floor(fTemp22)));
			fRec39[0] = fSlow69 * fRec40[1] + fSlow68 * fRec39[1];
			fRec40[0] = fTemp2 + fSlow68 * fRec40[1] - fSlow69 * fRec39[1];
			fRec38[0] = (((fRec39[1] <= 0.0f) & (fRec39[0] > 0.0f)) ? fTemp3 : fRec38[1]);
			float fTemp24 = fRec38[0] - (fSlow66 * fRec35[1] + fRec36[1]);
			fRec35[0] = fRec35[1] + fSlow71 * fTemp24;
			float fTemp25 = fRec35[1] + fSlow70 * fTemp24;
			fRec36[0] = fRec36[1] + fSlow72 * fTemp25;
			float fRec37 = fRec36[1] + fSlow65 * fTemp25;
			int iTemp26 = iSlow76 + iRec42[1];
			iRec41[0] = ((iTemp1) ? 0 : (iSlow77 + iRec41[1] + (iTemp26 >> 24)) & 1073741823);
			iRec42[0] = ((iTemp1) ? 0 : iTemp26 & 16777215);
			float fTemp27 = 5.9604645e-08f * float(iRec41[0] >> 6);
			float fTemp28 = std::sin(6.2831855f * (fTemp27 - std::floor(fTemp27)));
			fRec47[0] = fSlow83 * fRec48[1] + fSlow82 * fRec47[1];
			fRec48[0] = fTemp2 + fSlow82 * fRec48[1] - fSlow83 * fRec47[1];
			fRec46[0] = (((fRec47[1] <= 0.0f) & (fRec47[0] > 0.0f)) ? fTemp3 : fRec46[1]);
			float fTemp29 = fRec46[0] - (fSlow80 * fRec43[1] + fRec44[1]);
			fRec43[0] = fRec43[1] + fSlow85 * fTemp29;
			float fTemp30 = fRec43[1] + fSlow84 * fTemp29;
			fRec44[0] = fRec44[1] + fSlow86 * fTemp30;
			float fRec45 = fRec44[1] + fSlow79 * fTemp30;
			int iTemp31 = iSlow90 + iRec50[1];
			iRec49[0] = ((iTemp1) ? 0 : (iSlow91 + iRec49[1] + (iTemp31 >> 24)) & 1073741823);
			iRec50[0] = ((iTemp1) ? 0 : iTemp31 & 16777215);
			float fTemp32 = 5.9604645e-08f * float(iRec49[0] >> 6);
			float fTemp33 = std::sin(6.2831855f * (fTemp32 - std::floor(fTemp32)));
			fRec55[0] = fSlow97 * fRec56[1] + fSlow96 * fRec55[1];
			fRec56[0] = fTemp2 + fSlow96 * fRec56[1] - fSlow97 * fRec55[1];
			fRec54[0] = (((fRec55[1] <= 0.0f) & (fRec55[0] > 0.0f)) ? fTemp3 : fRec54[1]);
			float fTemp34 = fRec54[0] - (fSlow94 * fRec51[1] + fRec52[1]);
			fRec51[0] = fRec51[1] + fSlow99 * fTemp34;
			float fTemp35 = fRec51[1] + fSlow98 * fTemp34;
			fRec52[0] = fRec52[1] + fSlow100 * fTemp35;
			float fRec53 = fRec52[1] + fSlow93 * fTemp35;
			int iTemp36 = iSlow104 + iRec58[1];
			iRec57[0] = ((iTemp1) ? 0 : (iSlow105 + iRec57[1] + (iTemp36 >> 24)) & 1073741823);
			iRec58[0] = ((iTemp1) ? 0 : iTemp36 & 16777215);
			float fTemp37 = 5.9604645e-08f * float(iRec57[0] >> 6);
			float fTemp38 = std::sin(6.2831855f * (fTemp37 - std::floor(fTemp37)));
			fRec63[0] = fSlow111 * fRec64[1] + fSlow110 * fRec63[1];
			fRec64[0] = fTemp2 + fSlow110 * fRec64[1] - fSlow111 * fRec63[1];
			fRec62[0] = (((fRec63[1] <= 0.0f) & (fRec63[0] > 0.0f)) ? fTemp3 : fRec62[1]);
			float fTemp39 = fRec62[0] - (fSlow108 * fRec59[1] + fRec60[1]);
			fRec59[0] = fRec59[1] + fSlow113 * fTemp39;
			float fTemp40 = fRec59[1] + fSlow112 * fTemp39;
			fRec60[0] = fRec60[1] + fSlow114 * fTemp40;
			float fRec61 = fRec60[1] + fSlow107 * fTemp40;
			int iTemp41 = iSlow118 + iRec66[1];
			iRec65[0] = ((iTemp1) ? 0 : (iSlow119 + iRec65[1] + (iTemp41 >> 24)) & 1073741823);
			iRec66[0] = ((iTemp1) ? 0 : iTemp41 & 16777215);
			float fTemp42 = 5.9604645e-08f * float(iRec65[0] >> 6);
			float fTemp43 = std::sin(6.2831855f * (fTemp42 - std::floor(fTemp42)));
			fRec71[0] = fSlow125 * fRec72[1] + fSlow124 * fRec71[1];
			fRec72[0] = fTemp2 + fSlow124 * fRec72[1] - fSlow125 * fRec71[1];
			fRec70[0] = (((fRec71[1] <= 0.0f) & (fRec71[0] > 0.0f)) ? fTemp3 : fRec70[1]);
			float fTemp44 = fRec70[0] - (fSlow122 * fRec67[1] + fRec68[1]);
			fRec67[0] = fRec67[1] + fSlow127 * fTemp44;
			float fTemp45 = fRec67[1] + fSlow126 * fTemp44;
			fRec68[0] = fRec68[1] + fSlow128 * fTemp45;
			float fRec69 = fRec68[1] + fSlow121 * fTemp45;
			int iTemp46 = iSlow132 + iRec74[1];
			iRec73[0] = ((iTemp1) ? 0 : (iSlow133 + iRec73[1] + (iTemp46 >> 24)) & 1073741823);
			iRec74[0] = ((iTemp1) ? 0 : iTemp46 & 16777215);
			float fTemp47 = 5.9604645e-08f * float(iRec73[0] >> 6);
			float fTemp48 = std::sin(6.2831855f * (fTemp47 - std::floor(fTemp47)));
			fRec79[0] = fSlow139 * fRec80[1] + fSlow138 * fRec79[1];
			fRec80[0] = fTemp2 + fSlow138 * fRec80[1] - fSlow139 * fRec79[1];
			fRec78[0] = (((fRec79[1] <= 0.0f) & (fRec79[0] > 0.0f)) ? fTemp3 : fRec78[1]);
			float fTemp49 = fRec78[0] - (fSlow136 * fRec75[1] + fRec76[1]);
			fRec75[0] = fRec75[1] + fSlow141 * fTemp49;
			float fTemp50 = fRec75[1] + fSlow140 * fTemp49;
			fRec76[0] = fRec76[1] + fSlow142 * fTemp50;
			float fRec77 = fRec76[1] + fSlow135 * fTemp50;
			int iTemp51 = iSlow146 + iRec82[1];
			iRec81[0] = ((iTemp1) ? 0 : (iSlow147 + iRec81[1] + (iTemp51 >> 24)) & 1073741823);
			iRec82[0] = ((iTemp1) ? 0 : iTemp51 & 16777215);
			float fTemp52 = 5.9604645e-08f * float(iRec81[0] >> 6);
			float fTemp53 = std::sin(6.2831855f * (fTemp52 - std::floor(fTemp52)));
			output0[i0] = FAUSTFLOAT(fSlow149 * (fSlow148 * fTemp53 * (fRec77 + 1.0f) + fSlow134 * fTemp48 * (fRec69 + 1.0f) + fSlow120 * fTemp43 * (fRec61 + 1.0f) + fSlow106 * fTemp38 * (fRec53 + 1.0f) + fSlow92 * fTemp33 * (fRec45 + 1.0f) + fSlow78 * fTemp28 * (fRec37 + 1.0f) + fSlow64 * fTemp23 * (fRec29 + 1.0f) + fSlow50 * fTemp18 * (fRec21 + 1.0f) + fSlow36 * fTemp13 * (fRec13 + 1.0f) + fSlow22 * fTemp8 * (fRec4 + 1.0f)) * fTemp0);
			fRec87[0] = fSlow154 * fRec88[1] + fSlow153 * fRec87[1];
			fRec88[0] = fTemp2 + fSlow153 * fRec88[1] - fSlow154 * fRec87[1];
			fRec86[0] = (((fRec87[1] <= 0.0f) & (fRec87[0] > 0.0f)) ? fTemp3 : fRec86[1]);
			float fTemp54 = fRec86[0] - (fSlow151 * fRec83[1] + fRec84[1]);
			fRec83[0] = fRec83[1] + fSlow156 * fTemp54;
			float fTemp55 = fRec83[1] + fSlow155 * fTemp54;
			fRec84[0] = fRec84[1] + fSlow157 * fTemp55;
			float fRec85 = fRec84[1] + fSlow150 * fTemp55;
			fRec93[0] = fSlow162 * fRec94[1] + fSlow161 * fRec93[1];
			fRec94[0] = fTemp2 + fSlow161 * fRec94[1] - fSlow162 * fRec93[1];
			fRec92[0] = (((fRec93[1] <= 0.0f) & (fRec93[0] > 0.0f)) ? fTemp3 : fRec92[1]);
			float fTemp56 = fRec92[0] - (fSlow159 * fRec89[1] + fRec90[1]);
			fRec89[0] = fRec89[1] + fSlow164 * fTemp56;
			float fTemp57 = fRec89[1] + fSlow163 * fTemp56;
			fRec90[0] = fRec90[1] + fSlow165 * fTemp57;
			float fRec91 = fRec90[1] + fSlow158 * fTemp57;
			fRec99[0] = fSlow170 * fRec100[1] + fSlow169 * fRec99[1];
			fRec100[0] = fTemp2 + fSlow169 * fRec100[1] - fSlow170 * fRec99[1];
			fRec98[0] = (((fRec99[1] <= 0.0f) & (fRec99[0] > 0.0f)) ? fTemp3 : fRec98[1]);
			float fTemp58 = fRec98[0] - (fSlow167 * fRec95[1] + fRec96[1]);
			fRec95[0] = fRec95[1] + fSlow172 * fTemp58;
			float fTemp59 = fRec95[1] + fSlow171 * fTemp58;
			fRec96[0] = fRec96[1] + fSlow173 * fTemp59;
			float fRec97 = fRec96[1] + fSlow166 * fTemp59;
			fRec105[0] = fSlow178 * fRec106[1] + fSlow177 * fRec105[1];
			fRec106[0] = fTemp2 + fSlow177 * fRec106[1] - fSlow178 * fRec105[1];
			fRec104[0] = (((fRec105[1] <= 0.0f) & (fRec105[0] > 0.0f)) ? fTemp3 : fRec104[1]);
			float fTemp60 = fRec104[0] - (fSlow175 * fRec101[1] + fRec102[1]);
			fRec101[0] = fRec101[1] + fSlow180 * fTemp60;
			float fTemp61 = fRec101[1] + fSlow179 * fTemp60;
			fRec102[0] = fRec102[1] + fSlow181 * fTemp61;
			float fRec103 = fRec102[1] + fSlow174 * fTemp61;
			fRec111[0] = fSlow186 * fRec112[1] + fSlow185 * fRec111[1];
			fRec112[0] = fTemp2 + fSlow185 * fRec112[1] - fSlow186 * fRec111[1];
			fRec110[0] = (((fRec111[1] <= 0.0f) & (fRec111[0] > 0.0f)) ? fTemp3 : fRec110[1]);
			float fTemp62 = fRec110[0] - (fSlow183 * fRec107[1] + fRec108[1]);
			fRec107[0] = fRec107[1] + fSlow188 * fTemp62;
			float fTemp63 = fRec107[1] + fSlow187 * fTemp62;
			fRec108[0] = fRec108[1] + fSlow189 * fTemp63;
			float fRec109 = fRec108[1] + fSlow182 * fTemp63;
			fRec117[0] = fSlow194 * fRec118[1] + fSlow193 * fRec117[1];
			fRec118[0] = fTemp2 + fSlow193 * fRec118[1] - fSlow194 * fRec117[1];
			fRec116[0] = (((fRec117[1] <= 0.0f) & (fRec117[0] > 0.0f)) ? fTemp3 : fRec116[1]);
			float fTemp64 = fRec116[0] - (fSlow191 * fRec113[1] + fRec114[1]);
			fRec113[0] = fRec113[1] + fSlow196 * fTemp64;
			float fTemp65 = fRec113[1] + fSlow195 * fTemp64;
			fRec114[0] = fRec114[1] + fSlow197 * fTemp65;
			float fRec115 = fRec114[1] + fSlow190 * fTemp65;
			fRec123[0] = fSlow202 * fRec124[1] + fSlow201 * fRec123[1];
			fRec124[0] = fTemp2 + fSlow201 * fRec124[1] - fSlow202 * fRec123[1];
			fRec122[0] = (((fRec123[1] <= 0.0f) & (fRec123[0] > 0.0f)) ? fTemp3 : fRec122[1]);
			float fTemp66 = fRec122[0] - (fSlow199 * fRec119[1] + fRec120[1]);
			fRec119[0] = fRec119[1] + fSlow204 * fTemp66;
			float fTemp67 = fRec119[1] + fSlow203 * fTemp66;
			fRec120[0] = fRec120[1] + fSlow205 * fTemp67;
			float fRec121 = fRec120[1] + fSlow198 * fTemp67;
			fRec129[0] = fSlow210 * fRec130[1] + fSlow209 * fRec129[1];
			fRec130[0] = fTemp2 + fSlow209 * fRec130[1] - fSlow210 * fRec129[1];
			fRec128[0] = (((fRec129[1] <= 0.0f) & (fRec129[0] > 0.0f)) ? fTemp3 : fRec128[1]);
			float fTemp68 = fRec128[0] - (fSlow207 * fRec125[1] + fRec126[1]);
			fRec125[0] = fRec125[1] + fSlow212 * fTemp68;
			float fTemp69 = fRec125[1] + fSlow211 * fTemp68;
			fRec126[0] = fRec126[1] + fSlow213 * fTemp69;
			float fRec127 = fRec126[1] + fSlow206 * fTemp69;
			fRec135[0] = fSlow218 * fRec136[1] + fSlow217 * fRec135[1];
			fRec136[0] = fTemp2 + fSlow217 * fRec136[1] - fSlow218 * fRec135[1];
			fRec134[0] = (((fRec135[1] <= 0.0f) & (fRec135[0] > 0.0f)) ? fTemp3 : fRec134[1]);
			float fTemp70 = fRec134[0] - (fSlow215 * fRec131[1] + fRec132[1]);
			fRec131[0] = fRec131[1] + fSlow220 * fTemp70;
			float fTemp71 = fRec131[1] + fSlow219 * fTemp70;
			fRec132[0] = fRec132[1] + fSlow221 * fTemp71;
			float fRec133 = fRec132[1] + fSlow214 * fTemp71;
			fRec141[0] = fSlow226 * fRec142[1] + fSlow225 * fRec141[1];
			fRec142[0] = fTemp2 + fSlow225 * fRec142[1] - fSlow226 * fRec141[1];
			fRec140[0] = (((fRec141[1] <= 0.0f) & (fRec141[0] > 0.0f)) ? fTemp3 : fRec140[1]);
			float fTemp72 = fRec140[0] - (fSlow223 * fRec137[1] + fRec138[1]);
			fRec137[0] = fRec137[1] + fSlow228 * fTemp72;
			float fTemp73 = fRec137[1] + fSlow227 * fTemp72;
			fRec138[0] = fRec138[1] + fSlow229 * fTemp73;
			float fRec139 = fRec138[1] + fSlow222 * fTemp73;
			output1[i0] = FAUSTFLOAT(fSlow149 * fTemp0 * (fSlow148 * fTemp53 * (fRec139 + 1.0f) + fSlow134 * fTemp48 * (fRec133 + 1.0f) + fSlow120 * fTemp43 * (fRec127 + 1.0f) + fSlow106 * fTemp38 * (fRec121 + 1.0f) + fSlow92 * fTemp33 * (fRec115 + 1.0f) + fSlow78 * fTemp28 * (fRec109 + 1.0f) + fSlow64 * fTemp23 * (fRec103 + 1.0f) + fSlow50 * fTemp18 * (fRec97 + 1.0f) + fSlow36 * fTemp13 * (fRec91 + 1.0f) + fSlow22 * fTemp8 * (fRec85 + 1.0f)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			iRec8[1] = iRec8[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec14[1] = fRec14[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			iRec17[1] = iRec17[0];
			iRec18[1] = iRec18[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec22[1] = fRec22[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			iRec25[1] = iRec25[0];
			iRec26[1] = iRec26[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec30[1] = fRec30[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			iRec33[1] = iRec33[0];
			iRec34[1] = iRec34[0];
			fRec39[1] = fRec39[0];
			fRec40[1] = fRec40[0];
			fRec38[1] = fRec38[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			iRec41[1] = iRec41[0];
			iRec42[1] = iRec42[0];
			fRec47[1] = fRec47[0];
			fRec48[1] = fRec48[0];
			fRec46[1] = fRec46[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
			iRec49[1] = iRec49[0];
			iRec50[1] = iRec50[0];
			fRec55[1] = fRec55[0];
			fRec56[1] = fRec56[0];
			fRec54[1] = fRec54[0];
			fRec51[1] = fRec51[0];
			fRec52[1] = fRec52[0];
			iRec57[1] = iRec57[0];
			iRec58[1] = iRec58[0];
			fRec63[1] = fRec63[0];
			fRec64[1] = fRec64[0];
			fRec62[1] = fRec62[0];
			fRec59[1] = fRec59[0];
			fRec60[1] = fRec60[0];
			iRec65[1] = iRec65[0];
			iRec66[1] = iRec66[0];
			fRec71[1] = fRec71[0];
			fRec72[1] = fRec72[0];
			fRec70[1] = fRec70[0];
			fRec67[1] = fRec67[0];
			fRec68[1] = fRec68[0];
			iRec73[1] = iRec73[0];
			iRec74[1] = iRec74[0];
			fRec79[1] = fRec79[0];
			fRec80[1] = fRec80[0];
			fRec78[1] = fRec78[0];
			fRec75[1] = fRec75[0];
			fRec76[1] = fRec76[0];
			iRec81[1] = iRec81[0];
			iRec82[1] = iRec82[0];
			fRec87[1] = fRec87[0];
			fRec88[1] = fRec88[0];
			fRec86[1] = fRec86[0];
			fRec83[1] = fRec83[0];
			fRec84[1] = fRec84[0];
			fRec93[1] = fRec93[0];
			fRec94[1] = fRec94[0];
			fRec92[1] = fRec92[0];
			fRec89[1] = fRec89[0];
			fRec90[1] = fRec90[0];
			fRec99[1] = fRec99[0];
			fRec100[1] = fRec100[0];
			fRec98[1] = fRec98[0];
			fRec95[1] = fRec95[0];
			fRec96[1] = fRec96[0];
			fRec105[1] = fRec105[0];
			fRec106[1] = fRec106[0];
			fRec104[1] = fRec104[0];
			fRec101[1] = fRec101[0];
			fRec102[1] = fRec102[0];
			fRec111[1] = fRec111[0];
			fRec112[1] = fRec112[0];
			fRec110[1] = fRec110[0];
			fRec107[1] = fRec107[0];
			fRec108[1] = fRec108[0];
			fRec117[1] = fRec117[0];
			fRec118[1] = fRec118[0];
			fRec116[1] = fRec116[0];
			fRec113[1] = fRec113[0];
			fRec114[1] = fRec114[0];
			fRec123[1] = fRec123[0];
			fRec124[1] = fRec124[0];
			fRec122[1] = fRec122[0];
			fRec119[1] = fRec119[0];
			fRec120[1] = fRec120[0];
			fRec129[1] = fRec129[0];
			fRec130[1] = fRec130[0];
			fRec128[1] = fRec128[0];
			fRec125[1] = fRec125[0];
			fRec126[1] = fRec126[0];
			fRec135[1] = fRec135[0];
			fRec136[1] = fRec136[0];
			fRec134[1] = fRec134[0];
			fRec131[1] = fRec131[0];
			fRec132[1] = fRec132[0];
			fRec141[1] = fRec141[0];
			fRec142[1] = fRec142[0];
			fRec140[1] = fRec140[0];
			fRec137[1] = fRec137[0];
			fRec138[1] = fRec138[0];
		}
	}
};
dsp* makeFp_drift()    { return new Fp_drift(); }

class Fp_warmfmSIG0 {
  private:
	int iVec2[2];
	int iRec2[2];
  public:
	int getNumInputsFp_warmfmSIG0() {
		return 0;
	}
	int getNumOutputsFp_warmfmSIG0() {
		return 1;
	}
	void instanceInitFp_warmfmSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
		}
	}
	void fillFp_warmfmSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec2[0] = (iVec2[1] + iRec2[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec2[0]));
			iVec2[1] = iVec2[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fp_warmfmSIG0* newFp_warmfmSIG0() { return (Fp_warmfmSIG0*)new Fp_warmfmSIG0(); }
static void deleteFp_warmfmSIG0(Fp_warmfmSIG0* dsp) { delete dsp; }
class Fp_warmfmSIG1 {
  private:
	int iVec3[2];
	int iRec9[2];
  public:
	int getNumInputsFp_warmfmSIG1() {
		return 0;
	}
	int getNumOutputsFp_warmfmSIG1() {
		return 1;
	}
	void instanceInitFp_warmfmSIG1(int sample_rate) {
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iVec3[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec9[l13] = 0;
		}
	}
	void fillFp_warmfmSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec3[0] = 1;
			iRec9[0] = (iVec3[1] + iRec9[1]) % 65536;
			table[i2] = std::cos(9.58738e-05f * float(iRec9[0]));
			iVec3[1] = iVec3[0];
			iRec9[1] = iRec9[0];
		}
	}
};
static Fp_warmfmSIG1* newFp_warmfmSIG1() { return (Fp_warmfmSIG1*)new Fp_warmfmSIG1(); }
static void deleteFp_warmfmSIG1(Fp_warmfmSIG1* dsp) { delete dsp; }
static float ftbl0Fp_warmfmSIG0[65536];
static float ftbl1Fp_warmfmSIG1[65536];
class Fp_warmfm : public dsp {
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
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	int iRec5[2];
	int iRec6[2];
	FAUSTFLOAT fHslider5;
	float fConst2;
	int iRec7[2];
	int iRec8[2];
	FAUSTFLOAT fHslider6;
	float fConst3;
	int iRec10[2];
	int iRec11[2];
 public:
	Fp_warmfm() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fp_warmfmSIG0* sig0 = newFp_warmfmSIG0();
		sig0->instanceInitFp_warmfmSIG0(sample_rate);
		sig0->fillFp_warmfmSIG0(65536, ftbl0Fp_warmfmSIG0);
		Fp_warmfmSIG1* sig1 = newFp_warmfmSIG1();
		sig1->instanceInitFp_warmfmSIG1(sample_rate);
		sig1->fillFp_warmfmSIG1(65536, ftbl1Fp_warmfmSIG1);
		deleteFp_warmfmSIG0(sig0);
		deleteFp_warmfmSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 0.9985f / fConst0;
		fConst3 = 1.0015f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.3f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(0.21f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(1.0f);
		fHslider5 = FAUSTFLOAT(0.35f);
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
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec10[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec11[l15] = 0;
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
	virtual Fp_warmfm* clone() {
		return new Fp_warmfm();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Ratio", &fHslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0045f));
		ui_interface->declare(&fHslider5, "2", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider5, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Lean", &fHslider2, FAUSTFLOAT(0.21f), FAUSTFLOAT(0.03f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00397f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00499f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(1.3f), FAUSTFLOAT(0.05f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00795f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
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
		float fSlow11 = fConst1 * float(fHslider4) * fSlow10;
		float fSlow12 = 1.0737418e+09f * (fSlow11 - std::rint(fSlow11));
		float fSlow13 = std::floor(fSlow12);
		int iSlow14 = int(16777216.0f * (fSlow12 - fSlow13));
		int iSlow15 = int(fSlow13);
		float fSlow16 = 0.5f * float(fHslider5);
		float fSlow17 = fConst2 * fSlow10;
		float fSlow18 = 1.0737418e+09f * (fSlow17 - std::rint(fSlow17));
		float fSlow19 = std::floor(fSlow18);
		int iSlow20 = int(16777216.0f * (fSlow18 - fSlow19));
		int iSlow21 = int(fSlow19);
		float fSlow22 = 0.8f * float(fHslider6);
		float fSlow23 = fConst3 * fSlow10;
		float fSlow24 = 1.0737418e+09f * (fSlow23 - std::rint(fSlow23));
		float fSlow25 = std::floor(fSlow24);
		int iSlow26 = int(16777216.0f * (fSlow24 - fSlow25));
		int iSlow27 = int(fSlow25);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0])));
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow8 + iRec4[1];
			iRec3[0] = ((iTemp1) ? 0 : (iSlow9 + iRec3[1] + (iTemp2 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			int iTemp3 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535));
			float fTemp4 = ftbl0Fp_warmfmSIG0[iTemp3];
			int iTemp5 = iSlow14 + iRec6[1];
			iRec5[0] = ((iTemp1) ? 0 : (iSlow15 + iRec5[1] + (iTemp5 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp1) ? 0 : iTemp5 & 16777215);
			float fTemp6 = 5.9604645e-08f * float(iRec5[0] >> 6);
			float fTemp7 = std::sin(6.2831855f * (fTemp6 - std::floor(fTemp6)));
			int iTemp8 = iSlow20 + iRec8[1];
			iRec7[0] = ((iTemp1) ? 0 : (iSlow21 + iRec7[1] + (iTemp8 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp1) ? 0 : iTemp8 & 16777215);
			float fTemp9 = 5.9604645e-08f * float(iRec7[0] >> 6) + fSlow16 * fTemp7 * (fTemp4 + 1.0f);
			output0[i0] = FAUSTFLOAT(fSlow22 * std::sin(6.2831855f * (fTemp9 - std::floor(fTemp9))) * fTemp0);
			int iTemp10 = iSlow26 + iRec11[1];
			iRec10[0] = ((iTemp1) ? 0 : (iSlow27 + iRec10[1] + (iTemp10 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp1) ? 0 : iTemp10 & 16777215);
			float fTemp11 = 5.9604645e-08f * float(iRec10[0] >> 6) + fSlow16 * fTemp7 * (0.0707372f * fTemp4 + 0.997495f * ftbl1Fp_warmfmSIG1[iTemp3] + 1.0f);
			output1[i0] = FAUSTFLOAT(fSlow22 * fTemp0 * std::sin(6.2831855f * (fTemp11 - std::floor(fTemp11))));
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
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
		}
	}
};
dsp* makeFp_warmfm()    { return new Fp_warmfm(); }

class Fp_organumSIG0 {
  private:
	int iVec2[2];
	int iRec4[2];
  public:
	int getNumInputsFp_organumSIG0() {
		return 0;
	}
	int getNumOutputsFp_organumSIG0() {
		return 1;
	}
	void instanceInitFp_organumSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec4[l5] = 0;
		}
	}
	void fillFp_organumSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec4[0] = (iVec2[1] + iRec4[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec4[0]));
			iVec2[1] = iVec2[0];
			iRec4[1] = iRec4[0];
		}
	}
};
static Fp_organumSIG0* newFp_organumSIG0() { return (Fp_organumSIG0*)new Fp_organumSIG0(); }
static void deleteFp_organumSIG0(Fp_organumSIG0* dsp) { delete dsp; }
static float ftbl0Fp_organumSIG0[65536];
class Fp_organum : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec3[2];
	FAUSTFLOAT fHslider1;
	float fConst1;
	FAUSTFLOAT fHslider2;
	float fConst2;
	int iRec5[2];
	int iRec6[2];
	float fConst3;
	float fConst4;
	int iRec7[2];
	int iRec8[2];
	float fConst5;
	float fConst6;
	int iRec9[2];
	int iRec10[2];
	float fConst7;
	float fConst8;
	int iRec11[2];
	int iRec12[2];
	float fConst9;
	float fConst10;
	int iRec13[2];
	int iRec14[2];
	float fConst11;
	int iRec15[2];
	int iRec16[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fConst12;
	float fRec0[2];
	float fConst13;
	int iRec19[2];
	int iRec20[2];
	float fConst14;
	int iRec21[2];
	int iRec22[2];
	float fConst15;
	int iRec23[2];
	int iRec24[2];
	float fConst16;
	int iRec25[2];
	int iRec26[2];
	float fConst17;
	int iRec27[2];
	int iRec28[2];
	float fRec17[2];
 public:
	Fp_organum() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fp_organumSIG0* sig0 = newFp_organumSIG0();
		sig0->instanceInitFp_organumSIG0(sample_rate);
		sig0->fillFp_organumSIG0(65536, ftbl0Fp_organumSIG0);
		deleteFp_organumSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 6.0f * fConst0;
		fConst2 = 3.984f / fConst0;
		fConst3 = 5.0f * fConst0;
		fConst4 = 2.9904f / fConst0;
		fConst5 = 4.0f * fConst0;
		fConst6 = 1.9952f / fConst0;
		fConst7 = 3.0f * fConst0;
		fConst8 = 1.4976f / fConst0;
		fConst9 = 2.0f * fConst0;
		fConst10 = 0.9992f / fConst0;
		fConst11 = 0.5f / fConst0;
		fConst12 = 3.1415927f / fConst0;
		fConst13 = 4.016f / fConst0;
		fConst14 = 3.0096f / fConst0;
		fConst15 = 2.0048f / fConst0;
		fConst16 = 1.5024f / fConst0;
		fConst17 = 1.0008f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.5f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.8f);
		fHslider4 = FAUSTFLOAT(4e+03f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec5[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec6[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec7[l8] = 0;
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
			iRec11[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec12[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec13[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec14[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec15[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec16[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec0[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec19[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec20[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec21[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iRec22[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			iRec23[l23] = 0;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			iRec24[l24] = 0;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec25[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec26[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			iRec27[l27] = 0;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			iRec28[l28] = 0;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec17[l29] = 0.0f;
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
	virtual Fp_organum* clone() {
		return new Fp_organum();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Arrival", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.01f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00299f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00795f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider4, FAUSTFLOAT(4e+03f), FAUSTFLOAT(4e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.6f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow3 = 0.33333334f / fSlow2;
		float fSlow4 = float(fSlow0 > 0.0f);
		float fSlow5 = float(fHslider1);
		float fSlow6 = 0.33333334f / std::max<float>(1.0f, fConst1 * fSlow5);
		float fSlow7 = float(fHslider2);
		float fSlow8 = fConst2 * fSlow7;
		float fSlow9 = 1.0737418e+09f * (fSlow8 - std::rint(fSlow8));
		float fSlow10 = std::floor(fSlow9);
		int iSlow11 = int(16777216.0f * (fSlow9 - fSlow10));
		int iSlow12 = int(fSlow10);
		float fSlow13 = 0.3846154f / fSlow2;
		float fSlow14 = 0.3846154f / std::max<float>(1.0f, fConst3 * fSlow5);
		float fSlow15 = fConst4 * fSlow7;
		float fSlow16 = 1.0737418e+09f * (fSlow15 - std::rint(fSlow15));
		float fSlow17 = std::floor(fSlow16);
		int iSlow18 = int(16777216.0f * (fSlow16 - fSlow17));
		int iSlow19 = int(fSlow17);
		float fSlow20 = 0.45454547f / fSlow2;
		float fSlow21 = 0.45454547f / std::max<float>(1.0f, fConst5 * fSlow5);
		float fSlow22 = fConst6 * fSlow7;
		float fSlow23 = 1.0737418e+09f * (fSlow22 - std::rint(fSlow22));
		float fSlow24 = std::floor(fSlow23);
		int iSlow25 = int(16777216.0f * (fSlow23 - fSlow24));
		int iSlow26 = int(fSlow24);
		float fSlow27 = 0.5555556f / fSlow2;
		float fSlow28 = 0.5555556f / std::max<float>(1.0f, fConst7 * fSlow5);
		float fSlow29 = fConst8 * fSlow7;
		float fSlow30 = 1.0737418e+09f * (fSlow29 - std::rint(fSlow29));
		float fSlow31 = std::floor(fSlow30);
		int iSlow32 = int(16777216.0f * (fSlow30 - fSlow31));
		int iSlow33 = int(fSlow31);
		float fSlow34 = 0.71428573f / fSlow2;
		float fSlow35 = 0.71428573f / std::max<float>(1.0f, fConst9 * fSlow5);
		float fSlow36 = fConst10 * fSlow7;
		float fSlow37 = 1.0737418e+09f * (fSlow36 - std::rint(fSlow36));
		float fSlow38 = std::floor(fSlow37);
		int iSlow39 = int(16777216.0f * (fSlow37 - fSlow38));
		int iSlow40 = int(fSlow38);
		float fSlow41 = 1.0f / fSlow2;
		float fSlow42 = 1.0f / std::max<float>(1.0f, fConst0 * fSlow5);
		float fSlow43 = fConst11 * fSlow7;
		float fSlow44 = 1.0737418e+09f * (fSlow43 - std::rint(fSlow43));
		float fSlow45 = std::floor(fSlow44);
		int iSlow46 = int(16777216.0f * (fSlow44 - fSlow45));
		int iSlow47 = int(fSlow45);
		float fSlow48 = 0.38f * float(fHslider3);
		float fSlow49 = std::tan(std::max<float>(0.0f, std::min<float>(fConst12 * float(fHslider4), 1.5676547f)));
		float fSlow50 = fSlow49 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow49 + 1.0f));
		float fSlow51 = 2.0f * fSlow50;
		float fSlow52 = fConst13 * fSlow7;
		float fSlow53 = 1.0737418e+09f * (fSlow52 - std::rint(fSlow52));
		float fSlow54 = std::floor(fSlow53);
		int iSlow55 = int(16777216.0f * (fSlow53 - fSlow54));
		int iSlow56 = int(fSlow54);
		float fSlow57 = fConst14 * fSlow7;
		float fSlow58 = 1.0737418e+09f * (fSlow57 - std::rint(fSlow57));
		float fSlow59 = std::floor(fSlow58);
		int iSlow60 = int(16777216.0f * (fSlow58 - fSlow59));
		int iSlow61 = int(fSlow59);
		float fSlow62 = fConst15 * fSlow7;
		float fSlow63 = 1.0737418e+09f * (fSlow62 - std::rint(fSlow62));
		float fSlow64 = std::floor(fSlow63);
		int iSlow65 = int(16777216.0f * (fSlow63 - fSlow64));
		int iSlow66 = int(fSlow64);
		float fSlow67 = fConst16 * fSlow7;
		float fSlow68 = 1.0737418e+09f * (fSlow67 - std::rint(fSlow67));
		float fSlow69 = std::floor(fSlow68);
		int iSlow70 = int(16777216.0f * (fSlow68 - fSlow69));
		int iSlow71 = int(fSlow69);
		float fSlow72 = fConst17 * fSlow7;
		float fSlow73 = 1.0737418e+09f * (fSlow72 - std::rint(fSlow72));
		float fSlow74 = std::floor(fSlow73);
		int iSlow75 = int(16777216.0f * (fSlow73 - fSlow74));
		int iSlow76 = int(fSlow74);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec2[0] = iSlow1 * (iRec2[1] + 1);
			float fTemp0 = float(iRec2[0]);
			fRec3[0] = fSlow4 + fRec3[1] * float(fVec1[1] >= fSlow0);
			float fTemp1 = std::max<float>(0.0f, std::min<float>(fSlow6 * fRec3[0], 0.33333334f) - fSlow3 * fTemp0);
			int iTemp2 = 1 - iVec0[1];
			int iTemp3 = iSlow11 + iRec6[1];
			iRec5[0] = ((iTemp2) ? 0 : (iSlow12 + iRec5[1] + (iTemp3 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp2) ? 0 : iTemp3 & 16777215);
			float fTemp4 = std::max<float>(0.0f, std::min<float>(fSlow14 * fRec3[0], 0.3846154f) - fSlow13 * fTemp0);
			int iTemp5 = iSlow18 + iRec8[1];
			iRec7[0] = ((iTemp2) ? 0 : (iSlow19 + iRec7[1] + (iTemp5 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp2) ? 0 : iTemp5 & 16777215);
			float fTemp6 = std::max<float>(0.0f, std::min<float>(fSlow21 * fRec3[0], 0.45454547f) - fSlow20 * fTemp0);
			int iTemp7 = iSlow25 + iRec10[1];
			iRec9[0] = ((iTemp2) ? 0 : (iSlow26 + iRec9[1] + (iTemp7 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp2) ? 0 : iTemp7 & 16777215);
			float fTemp8 = std::max<float>(0.0f, std::min<float>(fSlow28 * fRec3[0], 0.5555556f) - fSlow27 * fTemp0);
			int iTemp9 = iSlow32 + iRec12[1];
			iRec11[0] = ((iTemp2) ? 0 : (iSlow33 + iRec11[1] + (iTemp9 >> 24)) & 1073741823);
			iRec12[0] = ((iTemp2) ? 0 : iTemp9 & 16777215);
			float fTemp10 = std::max<float>(0.0f, std::min<float>(fSlow35 * fRec3[0], 0.71428573f) - fSlow34 * fTemp0);
			int iTemp11 = iSlow39 + iRec14[1];
			iRec13[0] = ((iTemp2) ? 0 : (iSlow40 + iRec13[1] + (iTemp11 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp2) ? 0 : iTemp11 & 16777215);
			int iTemp12 = iSlow46 + iRec16[1];
			iRec15[0] = ((iTemp2) ? 0 : (iSlow47 + iRec15[1] + (iTemp12 >> 24)) & 1073741823);
			iRec16[0] = ((iTemp2) ? 0 : iTemp12 & 16777215);
			float fTemp13 = ftbl0Fp_organumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec15[0] >> 6)), 65535))] * std::max<float>(0.0f, std::min<float>(fSlow42 * fRec3[0], 1.0f) - fSlow41 * fTemp0);
			float fTemp14 = fSlow48 * (fTemp13 + ftbl0Fp_organumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec13[0] >> 6)), 65535))] * fTemp10 + ftbl0Fp_organumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec11[0] >> 6)), 65535))] * fTemp8 + ftbl0Fp_organumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec9[0] >> 6)), 65535))] * fTemp6 + ftbl0Fp_organumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec7[0] >> 6)), 65535))] * fTemp4 + ftbl0Fp_organumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec5[0] >> 6)), 65535))] * fTemp1) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow51 * fTemp14;
			float fRec1 = fRec0[1] + fSlow50 * fTemp14;
			output0[i0] = FAUSTFLOAT(fRec1);
			int iTemp15 = iSlow55 + iRec20[1];
			iRec19[0] = ((iTemp2) ? 0 : (iSlow56 + iRec19[1] + (iTemp15 >> 24)) & 1073741823);
			iRec20[0] = ((iTemp2) ? 0 : iTemp15 & 16777215);
			int iTemp16 = iSlow60 + iRec22[1];
			iRec21[0] = ((iTemp2) ? 0 : (iSlow61 + iRec21[1] + (iTemp16 >> 24)) & 1073741823);
			iRec22[0] = ((iTemp2) ? 0 : iTemp16 & 16777215);
			int iTemp17 = iSlow65 + iRec24[1];
			iRec23[0] = ((iTemp2) ? 0 : (iSlow66 + iRec23[1] + (iTemp17 >> 24)) & 1073741823);
			iRec24[0] = ((iTemp2) ? 0 : iTemp17 & 16777215);
			int iTemp18 = iSlow70 + iRec26[1];
			iRec25[0] = ((iTemp2) ? 0 : (iSlow71 + iRec25[1] + (iTemp18 >> 24)) & 1073741823);
			iRec26[0] = ((iTemp2) ? 0 : iTemp18 & 16777215);
			int iTemp19 = iSlow75 + iRec28[1];
			iRec27[0] = ((iTemp2) ? 0 : (iSlow76 + iRec27[1] + (iTemp19 >> 24)) & 1073741823);
			iRec28[0] = ((iTemp2) ? 0 : iTemp19 & 16777215);
			float fTemp20 = fSlow48 * (fTemp13 + fTemp10 * ftbl0Fp_organumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec27[0] >> 6)), 65535))] + fTemp8 * ftbl0Fp_organumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec25[0] >> 6)), 65535))] + fTemp6 * ftbl0Fp_organumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec23[0] >> 6)), 65535))] + fTemp4 * ftbl0Fp_organumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec21[0] >> 6)), 65535))] + fTemp1 * ftbl0Fp_organumSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec19[0] >> 6)), 65535))]) - fRec17[1];
			fRec17[0] = fRec17[1] + fSlow51 * fTemp20;
			float fRec18 = fRec17[1] + fSlow50 * fTemp20;
			output1[i0] = FAUSTFLOAT(fRec18);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec2[1] = iRec2[0];
			fRec3[1] = fRec3[0];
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
			fRec0[1] = fRec0[0];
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
			fRec17[1] = fRec17[0];
		}
	}
};
dsp* makeFp_organum()    { return new Fp_organum(); }

/* link with : "" */
class Fp_noisepad : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	float fRec4[2];
	float fRec5[2];
	int iRec6[2];
	float fRec3[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec7[2];
	FAUSTFLOAT fHslider1;
	float fRec8[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	int iRec15[2];
	float fRec12[2];
	float fRec13[2];
	float fRec9[2];
	float fRec10[2];
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
	float fRec20[2];
	float fRec21[2];
	float fRec17[2];
	float fRec18[2];
 public:
	Fp_noisepad() {}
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
		fConst2 = 6.2831855f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.5f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(1.6f);
		fHslider2 = FAUSTFLOAT(0.9f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(18.0f);
		fHslider5 = FAUSTFLOAT(0.8f);
		fHslider6 = FAUSTFLOAT(5.0f);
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
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec1[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec7[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec8[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec15[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec12[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec13[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec9[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec10[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec20[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec21[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec17[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec18[l18] = 0.0f;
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
	virtual Fp_noisepad* clone() {
		return new Fp_noisepad();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Tuned", &fHslider4, FAUSTFLOAT(18.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(9e+01f), FAUSTFLOAT(0.088f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider2, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.02f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00598f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider1, FAUSTFLOAT(1.6f), FAUSTFLOAT(0.05f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.00895f));
		ui_interface->declare(&fHslider6, "4", "");
		ui_interface->addHorizontalSlider("Force", &fHslider6, FAUSTFLOAT(5.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.011f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Gusts", &fHslider0, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0079f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow0, 1.5676547f)));
		float fSlow2 = fSlow1 + 1.4142135f;
		float fSlow3 = fConst2 * fSlow0;
		float fSlow4 = std::cos(fSlow3);
		float fSlow5 = std::sin(fSlow3);
		float fSlow6 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 * fSlow2 + 1.0f));
		float fSlow7 = 2.0f * fSlow6;
		float fSlow8 = 2.0f * fSlow1;
		float fSlow9 = float(fButton0);
		int iSlow10 = fSlow9 == 0.0f;
		float fSlow11 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider1));
		float fSlow12 = float(fSlow9 > 0.0f);
		float fSlow13 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider2));
		float fSlow14 = float(fHslider3);
		float fSlow15 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * fSlow14, 1.5676547f)));
		float fSlow16 = -0.05f - fSlow15;
		float fSlow17 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow14, 1.5676547f)));
		float fSlow18 = 1.0f / float(fHslider4);
		float fSlow19 = std::max<float>(std::fabs(fSlow18), 1.0f);
		float fSlow20 = fSlow19 * fSlow17;
		float fSlow21 = 1.0f / fSlow19;
		float fSlow22 = fSlow20 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow17 * (fSlow18 + fSlow17) + 1.0f));
		float fSlow23 = fSlow15 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow15 * (fSlow15 + 0.05f) + 1.0f));
		float fSlow24 = float(fHslider6) * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fRec4[0] = fSlow5 * fRec5[1] + fSlow4 * fRec4[1];
			fRec5[0] = float(1 - iVec0[1]) + fSlow4 * fRec5[1] - fSlow5 * fRec4[1];
			iRec6[0] = 1103515245 * iRec6[1] + 12345;
			fRec3[0] = (((fRec4[1] <= 0.0f) & (fRec4[0] > 0.0f)) ? 4.656613e-10f * float(iRec6[0]) : fRec3[1]);
			float fTemp0 = fRec3[0] - (fSlow2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow7 * fTemp0;
			float fTemp1 = fRec0[1] + fSlow6 * fTemp0;
			fRec1[0] = fRec1[1] + fSlow8 * fTemp1;
			float fRec2 = fRec1[1] + fSlow1 * fTemp1;
			float fTemp2 = 0.3f * fRec2 + 0.7f;
			fVec1[0] = fSlow9;
			iRec7[0] = iSlow10 * (iRec7[1] + 1);
			fRec8[0] = fSlow12 + fRec8[1] * float(fVec1[1] >= fSlow9);
			float fTemp3 = std::max<float>(0.0f, std::min<float>(fSlow13 * fRec8[0], 1.0f) * (1.0f - fSlow11 * float(iRec7[0])));
			int iTemp4 = 1103515245 * (iRec15[1] + 12345);
			iRec15[0] = 1103515245 * (iTemp4 + 12345);
			int iRec16 = iTemp4;
			float fTemp5 = fRec12[1] + fSlow22 * (4.656613e-10f * float(iRec15[0]) - fSlow21 * (fSlow18 * fRec12[1] + fSlow21 * (fSlow20 * fRec12[1] + fRec13[1])));
			fRec12[0] = 2.0f * fTemp5 - fRec12[1];
			fRec13[0] = 2.0f * (fRec13[1] + fSlow20 * fTemp5) - fRec13[1];
			float fRec14 = fSlow21 * fTemp5;
			float fTemp6 = fRec9[1] + fSlow23 * (fRec14 + fSlow16 * fRec9[1] - fRec10[1]);
			fRec9[0] = 2.0f * fTemp6 - fRec9[1];
			fRec10[0] = 2.0f * (fRec10[1] + fSlow15 * fTemp6) - fRec10[1];
			float fRec11 = fTemp6;
			output0[i0] = FAUSTFLOAT(tanhf(fSlow24 * (fRec14 + 0.5f * fRec11) * fTemp3 * fTemp2));
			float fTemp7 = fRec20[1] + fSlow22 * (4.656613e-10f * float(iRec16) - fSlow21 * (fSlow18 * fRec20[1] + fSlow21 * (fSlow20 * fRec20[1] + fRec21[1])));
			fRec20[0] = 2.0f * fTemp7 - fRec20[1];
			fRec21[0] = 2.0f * (fRec21[1] + fSlow20 * fTemp7) - fRec21[1];
			float fRec22 = fSlow21 * fTemp7;
			float fTemp8 = fRec17[1] + fSlow23 * (fRec22 + fSlow16 * fRec17[1] - fRec18[1]);
			fRec17[0] = 2.0f * fTemp8 - fRec17[1];
			fRec18[0] = 2.0f * (fRec18[1] + fSlow15 * fTemp8) - fRec18[1];
			float fRec19 = fTemp8;
			output1[i0] = FAUSTFLOAT(tanhf(fSlow24 * fTemp3 * fTemp2 * (fRec22 + 0.5f * fRec19)));
			iVec0[1] = iVec0[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			iRec6[1] = iRec6[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fVec1[1] = fVec1[0];
			iRec7[1] = iRec7[0];
			fRec8[1] = fRec8[0];
			iRec15[1] = iRec15[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
		}
	}
};
dsp* makeFp_noisepad()    { return new Fp_noisepad(); }

static float Fp_reversepad_faustpower2_f(float value) {
	return value * value;
}
class Fp_reversepad : public dsp {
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
	FAUSTFLOAT fHslider2;
	float fConst5;
	int iRec5[2];
	int iRec6[2];
	int iRec8[2];
	int iRec9[2];
	int iRec11[2];
	int iRec12[2];
	int iRec14[2];
	int iRec15[2];
	int iRec17[2];
	int iRec18[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider3;
	int IOTA0;
	float fVec1[4096];
	int iConst10;
	float fConst12;
	int iConst13;
	float fConst14;
 public:
	Fp_reversepad() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.02f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.001f * fConst0);
		fConst3 = 1.0f / std::max<float>(1.0f, 0.05f * fConst0);
		fConst4 = 3.1415927f / fConst0;
		fConst5 = 1.0f / fConst0;
		float fConst6 = 0.5f * fConst0;
		int iConst7 = int(fConst6) + 1;
		float fConst8 = std::max<float>(0.0f, std::min<float>(0.011f * fConst0, fConst6 + -2.0f));
		int iConst9 = int(std::min<float>(float(iConst7), fConst8));
		iConst10 = std::min<int>(iConst7, std::max<int>(0, iConst9 + 1));
		float fConst11 = std::floor(fConst8);
		fConst12 = fConst8 - fConst11;
		iConst13 = std::min<int>(iConst7, std::max<int>(0, iConst9));
		fConst14 = fConst11 + (1.0f - fConst8);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.4f);
		fHslider1 = FAUSTFLOAT(7e+03f);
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
			iRec6[l4] = 0;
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
			iRec17[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec18[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec2[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec3[l14] = 0.0f;
		}
		IOTA0 = 0;
		for (int l15 = 0; l15 < 4096; l15 = l15 + 1) {
			fVec1[l15] = 0.0f;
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
	virtual Fp_reversepad* clone() {
		return new Fp_reversepad();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Open", &fHslider1, FAUSTFLOAT(7e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.5e+04f), FAUSTFLOAT(14.5f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Grow", &fHslider0, FAUSTFLOAT(1.4f), FAUSTFLOAT(0.1f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0079f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = float(fHslider1);
		float fSlow5 = float(fHslider2);
		float fSlow6 = std::fabs(1.0089117f * fSlow5);
		float fSlow7 = fConst5 * fSlow6;
		float fSlow8 = std::fabs(1.0049335f * fSlow5);
		float fSlow9 = fConst5 * fSlow8;
		float fSlow10 = 1.0737418e+09f * (fSlow9 - std::floor(fSlow9));
		float fSlow11 = std::floor(fSlow10);
		int iSlow12 = int(16777216.0f * (fSlow10 - fSlow11));
		int iSlow13 = int(fSlow11);
		float fSlow14 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow8));
		float fSlow15 = std::fabs(1.0009708f * fSlow5);
		float fSlow16 = fConst5 * fSlow15;
		float fSlow17 = 1.0737418e+09f * (fSlow16 - std::floor(fSlow16));
		float fSlow18 = std::floor(fSlow17);
		int iSlow19 = int(16777216.0f * (fSlow17 - fSlow18));
		int iSlow20 = int(fSlow18);
		float fSlow21 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow15));
		float fSlow22 = std::fabs(0.9970239f * fSlow5);
		float fSlow23 = fConst5 * fSlow22;
		float fSlow24 = 1.0737418e+09f * (fSlow23 - std::floor(fSlow23));
		float fSlow25 = std::floor(fSlow24);
		int iSlow26 = int(16777216.0f * (fSlow24 - fSlow25));
		int iSlow27 = int(fSlow25);
		float fSlow28 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow22));
		float fSlow29 = std::fabs(0.9930925f * fSlow5);
		float fSlow30 = fConst5 * fSlow29;
		float fSlow31 = 1.0737418e+09f * (fSlow30 - std::floor(fSlow30));
		float fSlow32 = std::floor(fSlow31);
		int iSlow33 = int(16777216.0f * (fSlow31 - fSlow32));
		int iSlow34 = int(fSlow32);
		float fSlow35 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow29));
		float fSlow36 = fConst5 * (fSlow22 + fSlow29 + fSlow8 + fSlow15);
		float fSlow37 = 1.0737418e+09f * (fSlow7 - std::floor(fSlow7));
		float fSlow38 = std::floor(fSlow37);
		int iSlow39 = int(16777216.0f * (fSlow37 - fSlow38));
		int iSlow40 = int(fSlow38);
		float fSlow41 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow6));
		float fSlow42 = 0.6f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = float(iRec0[0]);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			float fTemp1 = Fp_reversepad_faustpower2_f(std::max<float>(0.0f, std::min<float>(fSlow3 * fRec1[0], 1.0f) - fConst3 * fTemp0));
			float fTemp2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * (fSlow4 * fTemp1 + 3e+02f), 1.5676547f)));
			float fTemp3 = fTemp2 + 1.4142135f;
			int iTemp4 = iSlow12 + iRec6[1];
			int iTemp5 = iSlow13 + iRec5[1] + (iTemp4 >> 24);
			iRec5[0] = iTemp5 & 1073741823;
			iRec6[0] = iTemp4 & 16777215;
			int iRec7 = iTemp5;
			float fTemp6 = float(iRec7 & 1073741823);
			int iTemp7 = iSlow19 + iRec9[1];
			int iTemp8 = iSlow20 + iRec8[1] + (iTemp7 >> 24);
			iRec8[0] = iTemp8 & 1073741823;
			iRec9[0] = iTemp7 & 16777215;
			int iRec10 = iTemp8;
			float fTemp9 = float(iRec10 & 1073741823);
			int iTemp10 = iSlow26 + iRec12[1];
			int iTemp11 = iSlow27 + iRec11[1] + (iTemp10 >> 24);
			iRec11[0] = iTemp11 & 1073741823;
			iRec12[0] = iTemp10 & 16777215;
			int iRec13 = iTemp11;
			float fTemp12 = float(iRec13 & 1073741823);
			int iTemp13 = iSlow33 + iRec15[1];
			int iTemp14 = iSlow34 + iRec14[1] + (iTemp13 >> 24);
			iRec14[0] = iTemp14 & 1073741823;
			iRec15[0] = iTemp13 & 16777215;
			int iRec16 = iTemp14;
			float fTemp15 = float(iRec16 & 1073741823);
			int iTemp16 = iSlow39 + iRec18[1];
			int iTemp17 = iSlow40 + iRec17[1] + (iTemp16 >> 24);
			iRec17[0] = iTemp17 & 1073741823;
			iRec18[0] = iTemp16 & 16777215;
			int iRec19 = iTemp17;
			float fTemp18 = float(iRec19 & 1073741823);
			float fTemp19 = 0.4472136f * (2.0f * ((iRec19 > 1073741823) ? fSlow41 * fTemp18 + 1.0f : 9.313226e-10f * fTemp18) + (-1.0f - (fSlow36 + 2.0f * (1.0f - (((iRec16 > 1073741823) ? fSlow35 * fTemp15 + 1.0f : 9.313226e-10f * fTemp15) + ((iRec13 > 1073741823) ? fSlow28 * fTemp12 + 1.0f : 9.313226e-10f * fTemp12)) + (1.0f - (((iRec10 > 1073741823) ? fSlow21 * fTemp9 + 1.0f : 9.313226e-10f * fTemp9) + ((iRec7 > 1073741823) ? fSlow14 * fTemp6 + 1.0f : 9.313226e-10f * fTemp6)))))) - fSlow7);
			float fTemp20 = fTemp2 * (fTemp19 - (fTemp3 * fRec2[1] + fRec3[1])) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp2 * fTemp3 + 1.0f));
			fRec2[0] = fRec2[1] + 2.0f * fTemp20;
			float fTemp21 = fRec2[1] + fTemp20;
			float fTemp22 = fTemp2 * fTemp21;
			fRec3[0] = fRec3[1] + 2.0f * fTemp22;
			float fRec4 = fRec3[1] + fTemp22;
			float fTemp23 = fSlow42 * fRec4 * fTemp1 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) - fConst1 * fTemp0);
			fVec1[IOTA0 & 4095] = fTemp23;
			output0[i0] = FAUSTFLOAT(fTemp23);
			output1[i0] = FAUSTFLOAT(fConst14 * fVec1[(IOTA0 - iConst13) & 4095] + fConst12 * fVec1[(IOTA0 - iConst10) & 4095]);
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			iRec17[1] = iRec17[0];
			iRec18[1] = iRec18[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFp_reversepad()    { return new Fp_reversepad(); }

class Fp_phasepadSIG0 {
  private:
	int iVec3[2];
	int iRec19[2];
  public:
	int getNumInputsFp_phasepadSIG0() {
		return 0;
	}
	int getNumOutputsFp_phasepadSIG0() {
		return 1;
	}
	void instanceInitFp_phasepadSIG0(int sample_rate) {
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iVec3[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec19[l12] = 0;
		}
	}
	void fillFp_phasepadSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec3[0] = 1;
			iRec19[0] = (iVec3[1] + iRec19[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec19[0]));
			iVec3[1] = iVec3[0];
			iRec19[1] = iRec19[0];
		}
	}
};
static Fp_phasepadSIG0* newFp_phasepadSIG0() { return (Fp_phasepadSIG0*)new Fp_phasepadSIG0(); }
static void deleteFp_phasepadSIG0(Fp_phasepadSIG0* dsp) { delete dsp; }
class Fp_phasepadSIG1 {
  private:
	int iVec4[2];
	int iRec30[2];
  public:
	int getNumInputsFp_phasepadSIG1() {
		return 0;
	}
	int getNumOutputsFp_phasepadSIG1() {
		return 1;
	}
	void instanceInitFp_phasepadSIG1(int sample_rate) {
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iVec4[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			iRec30[l23] = 0;
		}
	}
	void fillFp_phasepadSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec4[0] = 1;
			iRec30[0] = (iVec4[1] + iRec30[1]) % 65536;
			table[i2] = std::cos(9.58738e-05f * float(iRec30[0]));
			iVec4[1] = iVec4[0];
			iRec30[1] = iRec30[0];
		}
	}
};
static Fp_phasepadSIG1* newFp_phasepadSIG1() { return (Fp_phasepadSIG1*)new Fp_phasepadSIG1(); }
static void deleteFp_phasepadSIG1(Fp_phasepadSIG1* dsp) { delete dsp; }
static float ftbl0Fp_phasepadSIG0[65536];
static float ftbl1Fp_phasepadSIG1[65536];
class Fp_phasepad : public dsp {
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
	int iRec4[2];
	int iRec5[2];
	int iRec7[2];
	int iRec8[2];
	int iRec10[2];
	int iRec11[2];
	float fVec2[2];
	FAUSTFLOAT fHslider3;
	int iRec20[2];
	int iRec21[2];
	float fRec18[2];
	float fRec17[2];
	float fRec16[2];
	float fRec15[2];
	float fRec14[2];
	float fRec13[2];
	FAUSTFLOAT fHslider4;
	float fConst2;
	float fRec2[2];
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
	float fRec29[2];
	float fRec28[2];
	float fRec27[2];
	float fRec26[2];
	float fRec25[2];
	float fRec24[2];
	float fRec22[2];
 public:
	Fp_phasepad() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fp_phasepadSIG0* sig0 = newFp_phasepadSIG0();
		sig0->instanceInitFp_phasepadSIG0(sample_rate);
		sig0->fillFp_phasepadSIG0(65536, ftbl0Fp_phasepadSIG0);
		Fp_phasepadSIG1* sig1 = newFp_phasepadSIG1();
		sig1->instanceInitFp_phasepadSIG1(sample_rate);
		sig1->fillFp_phasepadSIG1(65536, ftbl1Fp_phasepadSIG1);
		deleteFp_phasepadSIG0(sig0);
		deleteFp_phasepadSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.1f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.17f);
		fHslider4 = FAUSTFLOAT(6e+03f);
		fHslider5 = FAUSTFLOAT(0.8f);
		fHslider6 = FAUSTFLOAT(1.0f);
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
			iRec4[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec5[l5] = 0;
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
			fVec2[l10] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec20[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec21[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec18[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec17[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec16[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec15[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec14[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec13[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec2[l21] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec29[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec28[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec27[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec26[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec25[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec24[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec22[l30] = 0.0f;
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
	virtual Fp_phasepad* clone() {
		return new Fp_phasepad();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Sweep", &fHslider3, FAUSTFLOAT(0.17f), FAUSTFLOAT(0.02f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00398f));
		ui_interface->declare(&fHslider6, "2", "");
		ui_interface->addHorizontalSlider("Width", &fHslider6, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider4, FAUSTFLOAT(6e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(1.5e+04f), FAUSTFLOAT(14.3f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00499f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(1.1f), FAUSTFLOAT(0.05f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00795f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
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
		float fSlow4 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider1));
		float fSlow5 = float(fHslider2);
		float fSlow6 = std::fabs(1.006188f * fSlow5);
		float fSlow7 = fConst1 * fSlow6;
		float fSlow8 = std::fabs(1.0004853f * fSlow5);
		float fSlow9 = fConst1 * fSlow8;
		float fSlow10 = 1.0737418e+09f * (fSlow9 - std::floor(fSlow9));
		float fSlow11 = std::floor(fSlow10);
		int iSlow12 = int(16777216.0f * (fSlow10 - fSlow11));
		int iSlow13 = int(fSlow11);
		float fSlow14 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow8));
		float fSlow15 = std::fabs(0.9948149f * fSlow5);
		float fSlow16 = fConst1 * fSlow15;
		float fSlow17 = 1.0737418e+09f * (fSlow16 - std::floor(fSlow16));
		float fSlow18 = std::floor(fSlow17);
		int iSlow19 = int(16777216.0f * (fSlow17 - fSlow18));
		int iSlow20 = int(fSlow18);
		float fSlow21 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow15));
		float fSlow22 = fConst1 * (fSlow8 + fSlow15);
		float fSlow23 = 1.0737418e+09f * (fSlow7 - std::floor(fSlow7));
		float fSlow24 = std::floor(fSlow23);
		int iSlow25 = int(16777216.0f * (fSlow23 - fSlow24));
		int iSlow26 = int(fSlow24);
		float fSlow27 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow6));
		float fSlow28 = fConst1 * float(fHslider3);
		float fSlow29 = 1.0737418e+09f * (fSlow28 - std::rint(fSlow28));
		float fSlow30 = std::floor(fSlow29);
		int iSlow31 = int(16777216.0f * (fSlow29 - fSlow30));
		int iSlow32 = int(fSlow30);
		float fSlow33 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider4), 1.5676547f)));
		float fSlow34 = fSlow33 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow33 + 1.0f));
		float fSlow35 = 2.0f * fSlow34;
		float fSlow36 = 0.4f * float(fHslider5);
		float fSlow37 = float(fHslider6);
		float fSlow38 = std::sin(fSlow37);
		float fSlow39 = std::cos(fSlow37);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0])));
			int iTemp1 = iSlow12 + iRec5[1];
			int iTemp2 = iSlow13 + iRec4[1] + (iTemp1 >> 24);
			iRec4[0] = iTemp2 & 1073741823;
			iRec5[0] = iTemp1 & 16777215;
			int iRec6 = iTemp2;
			float fTemp3 = float(iRec6 & 1073741823);
			int iTemp4 = iSlow19 + iRec8[1];
			int iTemp5 = iSlow20 + iRec7[1] + (iTemp4 >> 24);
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
			float fTemp10 = 2.0f * ((iRec12 > 1073741823) ? fSlow27 * fTemp9 + 1.0f : 9.313226e-10f * fTemp9) + (-1.0f - (fSlow22 + 2.0f * (1.0f - (((iRec9 > 1073741823) ? fSlow21 * fTemp6 + 1.0f : 9.313226e-10f * fTemp6) + ((iRec6 > 1073741823) ? fSlow14 * fTemp3 + 1.0f : 9.313226e-10f * fTemp3))))) - fSlow7;
			fVec2[0] = fTemp10;
			float fTemp11 = 0.57735026f * fTemp10;
			int iTemp12 = 1 - iVec0[1];
			int iTemp13 = iSlow31 + iRec21[1];
			iRec20[0] = ((iTemp12) ? 0 : (iSlow32 + iRec20[1] + (iTemp13 >> 24)) & 1073741823);
			iRec21[0] = ((iTemp12) ? 0 : iTemp13 & 16777215);
			int iTemp14 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec20[0] >> 6)), 65535));
			float fTemp15 = ftbl0Fp_phasepadSIG0[iTemp14];
			float fTemp16 = 0.2f * fTemp15 + 0.75f;
			fRec18[0] = fTemp16 * fRec18[1] - 0.57735026f * (fTemp10 * fTemp16 - fVec2[1]);
			fRec17[0] = fRec18[1] + fTemp16 * (fRec17[1] - fRec18[0]);
			fRec16[0] = fRec17[1] + fTemp16 * (fRec16[1] - fRec17[0]);
			fRec15[0] = fRec16[1] + fTemp16 * (fRec15[1] - fRec16[0]);
			fRec14[0] = fRec15[1] + fTemp16 * (fRec14[1] - fRec15[0]);
			fRec13[0] = fRec14[1] + fTemp16 * (fRec13[1] - fRec14[0]);
			float fTemp17 = fRec13[0] + fTemp11 - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow35 * fTemp17;
			float fRec3 = fRec2[1] + fSlow34 * fTemp17;
			output0[i0] = FAUSTFLOAT(fSlow36 * fRec3 * fTemp0);
			float fTemp18 = 0.2f * (fSlow39 * fTemp15 + fSlow38 * ftbl1Fp_phasepadSIG1[iTemp14]) + 0.75f;
			fRec29[0] = fTemp18 * fRec29[1] + 0.57735026f * (fVec2[1] - fTemp10 * fTemp18);
			fRec28[0] = fRec29[1] + fTemp18 * (fRec28[1] - fRec29[0]);
			fRec27[0] = fRec28[1] + fTemp18 * (fRec27[1] - fRec28[0]);
			fRec26[0] = fRec27[1] + fTemp18 * (fRec26[1] - fRec27[0]);
			fRec25[0] = fRec26[1] + fTemp18 * (fRec25[1] - fRec26[0]);
			fRec24[0] = fRec25[1] + fTemp18 * (fRec24[1] - fRec25[0]);
			float fTemp19 = fRec24[0] + fTemp11 - fRec22[1];
			fRec22[0] = fRec22[1] + fSlow35 * fTemp19;
			float fRec23 = fRec22[1] + fSlow34 * fTemp19;
			output1[i0] = FAUSTFLOAT(fSlow36 * fRec23 * fTemp0);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			fVec2[1] = fVec2[0];
			iRec20[1] = iRec20[0];
			iRec21[1] = iRec21[0];
			fRec18[1] = fRec18[0];
			fRec17[1] = fRec17[0];
			fRec16[1] = fRec16[0];
			fRec15[1] = fRec15[0];
			fRec14[1] = fRec14[0];
			fRec13[1] = fRec13[0];
			fRec2[1] = fRec2[0];
			fRec29[1] = fRec29[0];
			fRec28[1] = fRec28[0];
			fRec27[1] = fRec27[0];
			fRec26[1] = fRec26[0];
			fRec25[1] = fRec25[0];
			fRec24[1] = fRec24[0];
			fRec22[1] = fRec22[0];
		}
	}
};
dsp* makeFp_phasepad()    { return new Fp_phasepad(); }

/* link with : "" */
class Fp_bowed : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	int iRec6[2];
	float fConst2;
	float fConst3;
	float fRec4[2];
	FAUSTFLOAT fHslider2;
	int IOTA0;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fConst4;
	float fRec8[2];
	float fRec3[16384];
	float fConst5;
	float fRec2[2];
	FAUSTFLOAT fHslider5;
	float fRec12[2];
	float fRec14[2];
	float fRec11[16384];
	float fRec10[2];
 public:
	Fp_bowed() {}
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
		float fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(9424.778f / fConst0, 1.5676547f)));
		fConst2 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 + 1.0f));
		fConst3 = 2.0f * fConst2;
		fConst4 = 3.1415927f / fConst0;
		fConst5 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.8f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(0.7f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(5e+03f);
		fHslider5 = FAUSTFLOAT(0.8f);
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
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec4[l4] = 0.0f;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec8[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 16384; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec12[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec14[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 16384; l10 = l10 + 1) {
			fRec11[l10] = 0.0f;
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
	virtual Fp_bowed* clone() {
		return new Fp_bowed();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Rosin", &fHslider2, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.02f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00398f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.05f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00595f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider4, FAUSTFLOAT(5e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(13.3f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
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
		float fSlow4 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider1));
		float fSlow5 = 0.16f * float(fHslider2);
		float fSlow6 = fConst0 / float(fHslider3);
		float fSlow7 = fSlow6 + -4.499995f;
		int iSlow8 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow7)));
		int iSlow9 = std::min<int>(8196, std::max<int>(0, iSlow8 + 4)) + 1;
		float fSlow10 = std::floor(fSlow7);
		float fSlow11 = fSlow6 + (-6.0f - fSlow10);
		float fSlow12 = fSlow6 + (-5.0f - fSlow10);
		float fSlow13 = fSlow6 + (-4.0f - fSlow10);
		float fSlow14 = fSlow6 + (-3.0f - fSlow10);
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
		float fSlow26 = fSlow6 + (-7.0f - fSlow10);
		float fSlow27 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * float(fHslider4), 1.5676547f)));
		float fSlow28 = fSlow27 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow27 + 1.0f));
		float fSlow29 = 2.0f * fSlow28;
		float fSlow30 = float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = fSlow2 * float(iRec0[0]);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec0[1] >= fSlow0);
			float fTemp1 = std::min<float>(fSlow4 * fRec1[0], 1.0f);
			float fTemp2 = std::max<float>(0.0f, fTemp1 * (1.0f - fTemp0));
			float fTemp3 = std::max<float>(0.0f, fTemp1 - fTemp0);
			int iTemp4 = 1103515245 * (iRec6[1] + 12345);
			iRec6[0] = 1103515245 * (iTemp4 + 12345);
			int iRec7 = iTemp4;
			float fTemp5 = 4.656613e-10f * float(iRec6[0]) - fRec4[1];
			fRec4[0] = fRec4[1] + fConst3 * fTemp5;
			float fRec5 = fRec4[1] + fConst2 * fTemp5;
			float fTemp6 = fSlow26 * (fSlow11 * (fSlow12 * (fSlow25 * fRec3[(IOTA0 - iSlow24) & 16383] - fSlow23 * fRec3[(IOTA0 - iSlow22) & 16383]) + fSlow21 * fRec3[(IOTA0 - iSlow20) & 16383]) - fSlow19 * fRec3[(IOTA0 - iSlow18) & 16383]) + fSlow17 * fRec3[(IOTA0 - iSlow9) & 16383] - fRec8[1];
			fRec8[0] = fRec8[1] + fSlow29 * fTemp6;
			float fRec9 = fRec8[1] + fSlow28 * fTemp6;
			fRec3[IOTA0 & 16383] = 0.997f * tanhf(fRec9) + fSlow5 * fRec5 * fTemp3;
			fRec2[0] = fRec3[IOTA0 & 16383] + fConst5 * fRec2[1] - fRec3[(IOTA0 - 1) & 16383];
			output0[i0] = FAUSTFLOAT(fSlow30 * fRec2[0] * fTemp2);
			float fTemp7 = 4.656613e-10f * float(iRec7) - fRec12[1];
			fRec12[0] = fRec12[1] + fConst3 * fTemp7;
			float fRec13 = fRec12[1] + fConst2 * fTemp7;
			float fTemp8 = fSlow26 * (fSlow11 * (fSlow12 * (fSlow25 * fRec11[(IOTA0 - iSlow24) & 16383] - fSlow23 * fRec11[(IOTA0 - iSlow22) & 16383]) + fSlow21 * fRec11[(IOTA0 - iSlow20) & 16383]) - fSlow19 * fRec11[(IOTA0 - iSlow18) & 16383]) + fSlow17 * fRec11[(IOTA0 - iSlow9) & 16383] - fRec14[1];
			fRec14[0] = fRec14[1] + fSlow29 * fTemp8;
			float fRec15 = fRec14[1] + fSlow28 * fTemp8;
			fRec11[IOTA0 & 16383] = 0.997f * tanhf(fRec15) + fSlow5 * fRec13 * fTemp3;
			fRec10[0] = fRec11[IOTA0 & 16383] + fConst5 * fRec10[1] - fRec11[(IOTA0 - 1) & 16383];
			output1[i0] = FAUSTFLOAT(fSlow30 * fRec10[0] * fTemp2);
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			fRec4[1] = fRec4[0];
			IOTA0 = IOTA0 + 1;
			fRec8[1] = fRec8[0];
			fRec2[1] = fRec2[0];
			fRec12[1] = fRec12[0];
			fRec14[1] = fRec14[0];
			fRec10[1] = fRec10[0];
		}
	}
};
dsp* makeFp_bowed()    { return new Fp_bowed(); }

/* link with : "" */
static float Fp_crystal_faustpower2_f(float value) {
	return value * value;
}
class Fp_crystal : public dsp {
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
	float fConst5;
	float fRec5[2];
	float fConst6;
	FAUSTFLOAT fHslider3;
	float fConst7;
	FAUSTFLOAT fHslider4;
	int iRec8[2];
	int iRec9[2];
	float fVec4[2];
	float fVec5[2];
	int iRec10[2];
	float fRec7[2];
	int iRec11[2];
	float fVec6[2];
	FAUSTFLOAT fHslider5;
	float fConst8;
	float fRec6[2];
	FAUSTFLOAT fHslider6;
	int iRec14[2];
	int iRec15[2];
	float fVec7[2];
	float fVec8[4096];
	float fRec13[2];
	float fConst9;
	float fRec16[2];
	float fConst10;
	int iRec19[2];
	int iRec20[2];
	float fVec9[2];
	float fVec10[2];
	float fRec18[2];
	float fVec11[2];
	float fRec17[2];
 public:
	Fp_crystal() {}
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
		fConst2 = 0.25f * fConst0;
		fConst3 = 0.5f * fConst0;
		fConst4 = 1.0f - 48.0f / fConst0;
		fConst5 = 2.4f / fConst0;
		fConst6 = 3.1415927f / fConst0;
		fConst7 = 3.4538777f / fConst0;
		fConst8 = 11025.0f / fConst0;
		fConst9 = 2.4024f / fConst0;
		fConst10 = 1.3f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.6f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.4f);
		fHslider4 = FAUSTFLOAT(7.0f);
		fHslider5 = FAUSTFLOAT(1.4f);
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
			fRec5[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec8[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec9[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec4[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fVec5[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec10[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec11[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fVec6[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec6[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec14[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec15[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fVec7[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 4096; l22 = l22 + 1) {
			fVec8[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec13[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec16[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec19[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec20[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fVec9[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fVec10[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec18[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fVec11[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec17[l31] = 0.0f;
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
	virtual Fp_crystal* clone() {
		return new Fp_crystal();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Sparks", &fHslider4, FAUSTFLOAT(7.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.0395f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.03f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00197f));
		ui_interface->declare(&fHslider5, "3", "");
		ui_interface->addHorizontalSlider("Shine", &fHslider5, FAUSTFLOAT(1.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.004f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00499f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(1.6f), FAUSTFLOAT(0.05f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.00895f));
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
		float fSlow6 = std::max<float>(fSlow5, 23.44895f);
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
		float fSlow20 = fConst5 * fSlow5;
		float fSlow21 = tanhf(fConst7 / float(fHslider3));
		float fSlow22 = Fp_crystal_faustpower2_f(fSlow21);
		float fSlow23 = 1.0f - fSlow22;
		float fSlow24 = fSlow22 + fSlow23 * Fp_crystal_faustpower2_f(std::sin(fConst6 * std::min<float>(1.6e+04f, 4.0f * fSlow5)));
		float fSlow25 = std::min<float>(fSlow21 / fSlow24, 3.4028235e+38f) + 1.0f;
		float fSlow26 = float(fHslider4);
		float fSlow27 = fConst1 * fSlow26;
		float fSlow28 = 1.0737418e+09f * (fSlow27 - std::rint(fSlow27));
		float fSlow29 = std::floor(fSlow28);
		int iSlow30 = int(16777216.0f * (fSlow28 - fSlow29));
		int iSlow31 = int(fSlow29);
		float fSlow32 = Fp_crystal_faustpower2_f(fSlow21 + 1.0f);
		float fSlow33 = float(fHslider5) * fSlow32;
		float fSlow34 = 4.656613e-10f * std::min<float>(fConst8 * (fSlow33 / fSlow24), 3.4028235e+38f);
		float fSlow35 = std::min<float>(4.0f * (fSlow24 / fSlow32), 3.4028235e+38f);
		float fSlow36 = float(fHslider6);
		float fSlow37 = std::max<float>(1.001f * fSlow5, 23.44895f);
		float fSlow38 = std::max<float>(2e+01f, std::fabs(fSlow37));
		float fSlow39 = fConst1 * fSlow38;
		float fSlow40 = 1.0737418e+09f * (fSlow39 - std::rint(fSlow39));
		float fSlow41 = std::floor(fSlow40);
		int iSlow42 = int(16777216.0f * (fSlow40 - fSlow41));
		int iSlow43 = int(fSlow41);
		float fSlow44 = fConst2 / fSlow38;
		float fSlow45 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst3 / fSlow37));
		int iSlow46 = int(fSlow45);
		int iSlow47 = iSlow46 + 1;
		float fSlow48 = std::floor(fSlow45);
		float fSlow49 = fSlow45 - fSlow48;
		float fSlow50 = fSlow48 + (1.0f - fSlow45);
		float fSlow51 = fConst9 * fSlow5;
		float fSlow52 = fSlow22 + fSlow23 * Fp_crystal_faustpower2_f(std::sin(fConst6 * std::min<float>(1.6e+04f, 7.0f * fSlow5)));
		float fSlow53 = std::min<float>(fSlow21 / fSlow52, 3.4028235e+38f) + 1.0f;
		float fSlow54 = fConst10 * fSlow26;
		float fSlow55 = 1.0737418e+09f * (fSlow54 - std::rint(fSlow54));
		float fSlow56 = std::floor(fSlow55);
		int iSlow57 = int(16777216.0f * (fSlow55 - fSlow56));
		int iSlow58 = int(fSlow56);
		float fSlow59 = 4.656613e-10f * std::min<float>(fConst8 * (fSlow33 / fSlow52), 3.4028235e+38f);
		float fSlow60 = std::min<float>(4.0f * (fSlow52 / fSlow32), 3.4028235e+38f);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0])));
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow11 + iRec4[1];
			iRec3[0] = ((iTemp1) ? 0 : (iSlow12 + iRec3[1] + (iTemp2 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = Fp_crystal_faustpower2_f(1.1920929e-07f * float(iRec3[0] >> 6) + -1.0f);
			fVec2[0] = fTemp3;
			float fTemp4 = float(iVec0[1]);
			float fTemp5 = fSlow13 * fTemp4 * (fTemp3 - fVec2[1]);
			fVec3[IOTA0 & 4095] = fTemp5;
			fRec2[0] = fConst4 * fRec2[1] + fTemp5 - (fSlow19 * fVec3[(IOTA0 - iSlow15) & 4095] + fSlow18 * fVec3[(IOTA0 - iSlow16) & 4095]);
			fRec5[0] = fRec5[1] + fRec6[1];
			int iTemp6 = iSlow30 + iRec9[1];
			iRec8[0] = ((iTemp1) ? 0 : (iSlow31 + iRec8[1] + (iTemp6 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp1) ? 0 : iTemp6 & 16777215);
			float fTemp7 = float(iRec8[0] >> 6);
			fVec4[0] = fTemp7;
			float fTemp8 = fTemp7 - fVec4[1];
			fVec5[0] = fTemp8;
			iRec10[0] = 1103515245 * iRec10[1] + 12345;
			float fTemp9 = 4.656613e-10f * float(iRec10[0]);
			fRec7[0] = ((((5.9604645e-08f * fVec5[1]) <= 0.0f) & ((5.9604645e-08f * fTemp8) > 0.0f)) ? fTemp9 : fRec7[1]);
			float fTemp10 = 0.5f * (fRec7[0] + 1.0f);
			int iTemp11 = 1103515245 * (iRec11[1] + 12345);
			iRec11[0] = 1103515245 * (iTemp11 + 12345);
			int iRec12 = iTemp11;
			float fTemp12 = float(iRec12);
			float fTemp13 = fTemp12 * float(((5.9604645e-08f * fTemp7) >= fTemp10) * ((5.9604645e-08f * fVec4[1]) < fTemp10));
			fVec6[0] = fTemp13;
			fRec6[0] = fRec6[1] + fSlow35 * (fSlow34 * (fTemp13 + fVec6[1]) - (fRec5[1] + fSlow25 * fRec6[1]));
			output0[i0] = FAUSTFLOAT(fSlow36 * (fRec6[0] + fSlow20 * fRec2[0]) * fTemp0);
			int iTemp14 = iSlow42 + iRec15[1];
			iRec14[0] = ((iTemp1) ? 0 : (iSlow43 + iRec14[1] + (iTemp14 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp1) ? 0 : iTemp14 & 16777215);
			float fTemp15 = Fp_crystal_faustpower2_f(1.1920929e-07f * float(iRec14[0] >> 6) + -1.0f);
			fVec7[0] = fTemp15;
			float fTemp16 = fSlow44 * fTemp4 * (fTemp15 - fVec7[1]);
			fVec8[IOTA0 & 4095] = fTemp16;
			fRec13[0] = fConst4 * fRec13[1] + fTemp16 - (fSlow50 * fVec8[(IOTA0 - iSlow46) & 4095] + fSlow49 * fVec8[(IOTA0 - iSlow47) & 4095]);
			fRec16[0] = fRec16[1] + fRec17[1];
			int iTemp17 = iSlow57 + iRec20[1];
			iRec19[0] = ((iTemp1) ? 0 : (iSlow58 + iRec19[1] + (iTemp17 >> 24)) & 1073741823);
			iRec20[0] = ((iTemp1) ? 0 : iTemp17 & 16777215);
			float fTemp18 = float(iRec19[0] >> 6);
			fVec9[0] = fTemp18;
			float fTemp19 = fTemp18 - fVec9[1];
			fVec10[0] = fTemp19;
			fRec18[0] = ((((5.9604645e-08f * fVec10[1]) <= 0.0f) & ((5.9604645e-08f * fTemp19) > 0.0f)) ? fTemp9 : fRec18[1]);
			float fTemp20 = 0.5f * (fRec18[0] + 1.0f);
			float fTemp21 = fTemp12 * float(((5.9604645e-08f * fTemp18) >= fTemp20) * ((5.9604645e-08f * fVec9[1]) < fTemp20));
			fVec11[0] = fTemp21;
			fRec17[0] = fRec17[1] + fSlow60 * (fSlow59 * (fTemp21 + fVec11[1]) - (fRec16[1] + fSlow53 * fRec17[1]));
			output1[i0] = FAUSTFLOAT(fSlow36 * fTemp0 * (fRec17[0] + fSlow51 * fRec13[0]));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec2[1] = fVec2[0];
			IOTA0 = IOTA0 + 1;
			fRec2[1] = fRec2[0];
			fRec5[1] = fRec5[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fVec4[1] = fVec4[0];
			fVec5[1] = fVec5[0];
			iRec10[1] = iRec10[0];
			fRec7[1] = fRec7[0];
			iRec11[1] = iRec11[0];
			fVec6[1] = fVec6[0];
			fRec6[1] = fRec6[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			fVec7[1] = fVec7[0];
			fRec13[1] = fRec13[0];
			fRec16[1] = fRec16[0];
			iRec19[1] = iRec19[0];
			iRec20[1] = iRec20[0];
			fVec9[1] = fVec9[0];
			fVec10[1] = fVec10[0];
			fRec18[1] = fRec18[0];
			fVec11[1] = fVec11[0];
			fRec17[1] = fRec17[0];
		}
	}
};
dsp* makeFp_crystal()    { return new Fp_crystal(); }

/* link with : "" */
static float Fq_nylon_faustpower2_f(float value) {
	return value * value;
}
class Fq_nylon : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec1[2];
	float fConst2;
	float fRec2[2];
	float fConst7;
	int iRec6[2];
	float fRec5[4];
	float fConst8;
	float fRec7[2];
	int IOTA0;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fVec1[2];
	FAUSTFLOAT fHslider2;
	float fRec4[16384];
	float fConst10;
	float fConst11;
	float fRec3[2];
	float fRec8[2];
	float fConst13;
	float fConst14;
	float fConst15;
	float fRec9[2];
	float fRec10[2];
	float fConst17;
	float fConst18;
	float fConst19;
	float fRec11[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
 public:
	Fq_nylon() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
		float fConst3 = tanhf(38.37642f / fConst0);
		float fConst4 = Fq_nylon_faustpower2_f(fConst3);
		float fConst5 = 1.0f - fConst4;
		float fConst6 = fConst4 + Fq_nylon_faustpower2_f(std::sin(1288.053f / fConst0)) * fConst5;
		fConst7 = std::min<float>(fConst3 / fConst6, 3.4028235e+38f) + 1.0f;
		fConst8 = std::exp(-(4e+02f / fConst0));
		float fConst9 = Fq_nylon_faustpower2_f(fConst3 + 1.0f);
		fConst10 = std::min<float>(1323.0f * (fConst9 / (fConst0 * fConst6)), 3.4028235e+38f);
		fConst11 = std::min<float>(4.0f * (fConst6 / fConst9), 3.4028235e+38f);
		float fConst12 = fConst4 + Fq_nylon_faustpower2_f(std::sin(637.7433f / fConst0)) * fConst5;
		fConst13 = std::min<float>(fConst3 / fConst12, 3.4028235e+38f) + 1.0f;
		fConst14 = std::min<float>(1323.0f * (fConst9 / (fConst0 * fConst12)), 3.4028235e+38f);
		fConst15 = std::min<float>(4.0f * (fConst12 / fConst9), 3.4028235e+38f);
		float fConst16 = fConst4 + Fq_nylon_faustpower2_f(std::sin(329.86722f / fConst0)) * fConst5;
		fConst17 = std::min<float>(fConst3 / fConst16, 3.4028235e+38f) + 1.0f;
		fConst18 = std::min<float>(1323.0f * (fConst9 / (fConst0 * fConst16)), 3.4028235e+38f);
		fConst19 = std::min<float>(4.0f * (fConst16 / fConst9), 3.4028235e+38f);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.45f);
		fHslider2 = FAUSTFLOAT(2.0f);
		fHslider3 = FAUSTFLOAT(0.8f);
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
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec6[l4] = 0;
		}
		for (int l5 = 0; l5 < 4; l5 = l5 + 1) {
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec7[l6] = 0.0f;
		}
		IOTA0 = 0;
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec1[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 16384; l8 = l8 + 1) {
			fRec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec3[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec8[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec9[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec10[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec11[l13] = 0.0f;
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
	virtual Fq_nylon* clone() {
		return new Fq_nylon();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0078f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Bright", &fHslider1, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Box", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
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
		float fSlow4 = float(fHslider1);
		float fSlow5 = std::max<float>(3.0f, fSlow4 + fConst0 / fSlow3 + -3.5f);
		float fSlow6 = fSlow5 + -1.499995f;
		int iSlow7 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow6)));
		int iSlow8 = std::min<int>(8196, std::max<int>(0, iSlow7 + 4)) + 1;
		float fSlow9 = std::floor(fSlow6);
		float fSlow10 = fSlow5 + (-3.0f - fSlow9);
		float fSlow11 = fSlow5 + (-2.0f - fSlow9);
		float fSlow12 = fSlow5 + (-1.0f - fSlow9);
		float fSlow13 = fSlow5 - fSlow9;
		float fSlow14 = fSlow13 * fSlow12;
		float fSlow15 = fSlow14 * fSlow11;
		float fSlow16 = 0.041666668f * fSlow15 * fSlow10;
		int iSlow17 = std::min<int>(8196, std::max<int>(0, iSlow7 + 3)) + 1;
		float fSlow18 = 0.16666667f * fSlow15;
		int iSlow19 = std::min<int>(8196, std::max<int>(0, iSlow7 + 2)) + 1;
		float fSlow20 = 0.25f * fSlow14;
		int iSlow21 = std::min<int>(8196, std::max<int>(0, iSlow7 + 1)) + 1;
		float fSlow22 = 0.16666667f * fSlow13;
		int iSlow23 = std::min<int>(8196, std::max<int>(0, iSlow7)) + 1;
		float fSlow24 = 0.041666668f * fSlow12;
		float fSlow25 = fSlow5 + (-4.0f - fSlow9);
		float fSlow26 = 1.0f - fSlow4;
		float fSlow27 = fSlow4 + 1.0f;
		float fSlow28 = 0.5f * std::pow(0.001f, 1.0f / (fSlow3 * float(fHslider2)));
		float fSlow29 = float(fHslider3);
		float fSlow30 = 1.5f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			fRec2[0] = fRec2[1] + fRec3[1];
			iRec6[0] = 1103515245 * iRec6[1] + 12345;
			fRec5[0] = 0.5221894f * fRec5[3] + 4.656613e-10f * float(iRec6[0]) + 2.494956f * fRec5[1] - 2.0172658f * fRec5[2];
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec7[1]) ? 0.0f : fConst8);
			fRec7[0] = fTemp1 * (1.0f - fTemp2) + fRec7[1] * fTemp2;
			float fTemp3 = fSlow25 * (fSlow10 * (fSlow11 * (fSlow24 * fRec4[(IOTA0 - iSlow23) & 16383] - fSlow22 * fRec4[(IOTA0 - iSlow21) & 16383]) + fSlow20 * fRec4[(IOTA0 - iSlow19) & 16383]) - fSlow18 * fRec4[(IOTA0 - iSlow17) & 16383]) + fSlow16 * fRec4[(IOTA0 - iSlow8) & 16383];
			fVec1[0] = fTemp3;
			fRec4[IOTA0 & 16383] = fSlow28 * (fSlow27 * fTemp3 + fSlow26 * fVec1[1]) + 2.5f * fRec7[0] * (0.049922034f * fRec5[0] + 0.0506127f * fRec5[2] - (0.095993534f * fRec5[1] + 0.004408786f * fRec5[3]));
			float fTemp4 = fRec4[IOTA0 & 16383];
			float fTemp5 = fTemp4 + fRec4[(IOTA0 - 1) & 16383];
			fRec3[0] = fRec3[1] + fConst11 * (fConst10 * fTemp5 - (fRec2[1] + fConst7 * fRec3[1]));
			fRec8[0] = fRec8[1] + fRec9[1];
			fRec9[0] = fRec9[1] + fConst15 * (fConst14 * fTemp5 - (fRec8[1] + fConst13 * fRec9[1]));
			fRec10[0] = fRec10[1] + fRec11[1];
			fRec11[0] = fRec11[1] + fConst19 * (fConst18 * fTemp5 - (fRec10[1] + fConst17 * fRec11[1]));
			output0[i0] = FAUSTFLOAT(fSlow30 * (fTemp4 + fSlow29 * (fRec11[0] + fRec9[0] + fRec3[0])) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			iRec6[1] = iRec6[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec5[j0] = fRec5[j0 - 1];
			}
			fRec7[1] = fRec7[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec3[1] = fRec3[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
		}
	}
};
dsp* makeFq_nylon()    { return new Fq_nylon(); }

class Fq_harp : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec1[2];
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	int iRec6[2];
	float fConst3;
	float fRec7[2];
	float fRec3[2];
	float fRec4[2];
	int IOTA0;
	float fRec5[8192];
	float fConst4;
	int iConst5;
	float fConst6;
	FAUSTFLOAT fHslider2;
	float fConst7;
	float fVec1[2];
	FAUSTFLOAT fHslider3;
	float fRec2[16384];
	FAUSTFLOAT fHslider4;
 public:
	Fq_harp() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
		fConst2 = 3.1415927f / fConst0;
		fConst3 = std::exp(-(666.6667f / fConst0));
		fConst4 = 0.5f * fConst0;
		iConst5 = int(fConst4) + 1;
		fConst6 = float(iConst5);
		fConst7 = fConst4 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.6f);
		fHslider1 = FAUSTFLOAT(2.6e+03f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(4.0f);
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
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec7[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec4[l6] = 0.0f;
		}
		IOTA0 = 0;
		for (int l7 = 0; l7 < 8192; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec1[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 16384; l9 = l9 + 1) {
			fRec2[l9] = 0.0f;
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
	virtual Fq_harp* clone() {
		return new Fq_harp();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0117f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Finger", &fHslider1, FAUSTFLOAT(2.6e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.5f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(1.6f), FAUSTFLOAT(0.05f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00595f));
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
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider1), 1.5676547f)));
		float fSlow5 = fSlow4 + 1.4142135f;
		float fSlow6 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 * fSlow5 + 1.0f));
		float fSlow7 = 2.0f * fSlow6;
		float fSlow8 = 2.0f * fSlow4;
		float fSlow9 = float(fHslider2);
		float fSlow10 = std::max<float>(0.0f, std::min<float>(fConst4 / fSlow9, fConst7));
		int iSlow11 = int(std::min<float>(fConst6, fSlow10));
		int iSlow12 = std::min<int>(iConst5, std::max<int>(0, iSlow11 + 1));
		float fSlow13 = std::floor(fSlow10);
		float fSlow14 = fSlow10 - fSlow13;
		int iSlow15 = std::min<int>(iConst5, std::max<int>(0, iSlow11));
		float fSlow16 = fSlow13 + (1.0f - fSlow10);
		float fSlow17 = std::max<float>(3.0f, fConst0 / fSlow9 + -2.75f);
		float fSlow18 = fSlow17 + -1.499995f;
		int iSlow19 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow18)));
		int iSlow20 = std::min<int>(8196, std::max<int>(0, iSlow19 + 4)) + 1;
		float fSlow21 = std::floor(fSlow18);
		float fSlow22 = fSlow17 + (-3.0f - fSlow21);
		float fSlow23 = fSlow17 + (-2.0f - fSlow21);
		float fSlow24 = fSlow17 + (-1.0f - fSlow21);
		float fSlow25 = fSlow17 - fSlow21;
		float fSlow26 = fSlow25 * fSlow24;
		float fSlow27 = fSlow26 * fSlow23;
		float fSlow28 = 0.041666668f * fSlow27 * fSlow22;
		int iSlow29 = std::min<int>(8196, std::max<int>(0, iSlow19 + 3)) + 1;
		float fSlow30 = 0.16666667f * fSlow27;
		int iSlow31 = std::min<int>(8196, std::max<int>(0, iSlow19 + 2)) + 1;
		float fSlow32 = 0.25f * fSlow26;
		int iSlow33 = std::min<int>(8196, std::max<int>(0, iSlow19 + 1)) + 1;
		float fSlow34 = 0.16666667f * fSlow25;
		int iSlow35 = std::min<int>(8196, std::max<int>(0, iSlow19)) + 1;
		float fSlow36 = 0.041666668f * fSlow24;
		float fSlow37 = fSlow17 + (-4.0f - fSlow21);
		float fSlow38 = std::pow(0.001f, 1.0f / (fSlow9 * float(fHslider3)));
		float fSlow39 = 1.6f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec6[0] = 1103515245 * iRec6[1] + 12345;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec7[1]) ? 0.0f : fConst3);
			fRec7[0] = fTemp1 * (1.0f - fTemp2) + fRec7[1] * fTemp2;
			float fTemp3 = 9.313226e-10f * fRec7[0] * float(iRec6[0]);
			float fTemp4 = fTemp3 - (fSlow5 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow7 * fTemp4;
			float fTemp5 = fRec3[1] + fSlow6 * fTemp4;
			fRec4[0] = fRec4[1] + fSlow8 * fTemp5;
			fRec5[IOTA0 & 8191] = fRec4[1] + fSlow4 * fTemp5;
			float fTemp6 = fSlow37 * (fSlow22 * (fSlow23 * (fSlow36 * fRec2[(IOTA0 - iSlow35) & 16383] - fSlow34 * fRec2[(IOTA0 - iSlow33) & 16383]) + fSlow32 * fRec2[(IOTA0 - iSlow31) & 16383]) - fSlow30 * fRec2[(IOTA0 - iSlow29) & 16383]) + fSlow28 * fRec2[(IOTA0 - iSlow20) & 16383];
			fVec1[0] = fTemp6;
			fRec2[IOTA0 & 16383] = fRec5[IOTA0 & 8191] + fSlow38 * (0.875f * fTemp6 + 0.125f * fVec1[1]) - (fSlow16 * fRec5[(IOTA0 - iSlow15) & 8191] + fSlow14 * fRec5[(IOTA0 - iSlow12) & 8191]);
			output0[i0] = FAUSTFLOAT(fSlow39 * fRec2[IOTA0 & 16383] * std::max<float>(0.0f, std::min<float>(fConst1 * fRec1[0], 1.0f) - fSlow2 * float(iRec0[0])));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
		}
	}
};
dsp* makeFq_harp()    { return new Fq_harp(); }

static float Fq_koto_faustpower2_f(float value) {
	return value * value;
}
class Fq_koto : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec1[2];
	float fConst2;
	int iRec4[2];
	float fConst3;
	float fRec5[2];
	FAUSTFLOAT fHslider0;
	float fConst4;
	float fRec6[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	int IOTA0;
	float fVec1[2];
	float fRec3[16384];
	FAUSTFLOAT fHslider4;
	float fVec2[2];
	float fConst5;
	float fRec2[2];
	FAUSTFLOAT fHslider5;
 public:
	Fq_koto() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.4f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
		fConst3 = std::exp(-(1111.1111f / fConst0));
		fConst4 = 1.0f / fConst0;
		fConst5 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.2f);
		fHslider1 = FAUSTFLOAT(0.03f);
		fHslider2 = FAUSTFLOAT(2.4f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(0.4f);
		fHslider5 = FAUSTFLOAT(0.8f);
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
			iRec4[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec6[l5] = 0.0f;
		}
		IOTA0 = 0;
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 16384; l7 = l7 + 1) {
			fRec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec2[l9] = 0.0f;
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
	virtual Fq_koto* clone() {
		return new Fq_koto();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Bend", &fHslider1, FAUSTFLOAT(0.03f), FAUSTFLOAT(-0.1f), FAUSTFLOAT(0.12f), FAUSTFLOAT(0.00022f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Bend time", &fHslider0, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00148f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(2.4f), FAUSTFLOAT(0.2f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0078f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->addHorizontalSlider("Buzz", &fHslider4, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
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
		float fSlow3 = float(fHslider0);
		int iSlow4 = std::fabs(fSlow3) < 1.1920929e-07f;
		float fSlow5 = ((iSlow4) ? 0.0f : std::exp(-(fConst4 / ((iSlow4) ? 1.0f : fSlow3))));
		float fSlow6 = float(fHslider1);
		float fSlow7 = float(fHslider3);
		float fSlow8 = 1.0f / (fSlow7 * float(fHslider2));
		float fSlow9 = fConst0 / fSlow7;
		float fSlow10 = float(fHslider4);
		float fSlow11 = 1.3f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec4[0] = 1103515245 * iRec4[1] + 12345;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec5[1]) ? 0.0f : fConst3);
			fRec5[0] = fTemp1 * (1.0f - fTemp2) + fRec5[1] * fTemp2;
			float fTemp3 = ((fTemp1 > fRec6[1]) ? 0.0f : fSlow5);
			fRec6[0] = fTemp1 * (1.0f - fTemp3) + fRec6[1] * fTemp3;
			float fTemp4 = fSlow6 * (1.0f - fRec6[0]) + 1.0f;
			float fTemp5 = std::max<float>(3.0f, fSlow9 / fTemp4 + -2.6f);
			float fTemp6 = fTemp5 + -1.499995f;
			int iTemp7 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fTemp6)));
			float fTemp8 = std::floor(fTemp6);
			float fTemp9 = fTemp5 + (-3.0f - fTemp8);
			float fTemp10 = fTemp5 + (-2.0f - fTemp8);
			float fTemp11 = fTemp5 + (-1.0f - fTemp8);
			float fTemp12 = fTemp5 - fTemp8;
			float fTemp13 = fTemp12 * fTemp11;
			float fTemp14 = fTemp13 * fTemp10;
			float fTemp15 = (fTemp5 + (-4.0f - fTemp8)) * (fTemp9 * (fTemp10 * (0.041666668f * fRec3[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp7)) + 1)) & 16383] * fTemp11 - 0.16666667f * fTemp12 * fRec3[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp7 + 1)) + 1)) & 16383]) + 0.25f * fTemp13 * fRec3[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp7 + 2)) + 1)) & 16383]) - 0.16666667f * fTemp14 * fRec3[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp7 + 3)) + 1)) & 16383]) + 0.041666668f * fTemp14 * fTemp9 * fRec3[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp7 + 4)) + 1)) & 16383];
			fVec1[0] = fTemp15;
			fRec3[IOTA0 & 16383] = (0.95f * fTemp15 + 0.05f * fVec1[1]) * std::pow(0.001f, fSlow8 / fTemp4) + 9.313226e-10f * fRec5[0] * float(iRec4[0]);
			float fTemp16 = fRec3[IOTA0 & 16383];
			float fTemp17 = fSlow10 * Fq_koto_faustpower2_f(fTemp16);
			fVec2[0] = fTemp17;
			fRec2[0] = fConst5 * fRec2[1] + fTemp17 - fVec2[1];
			output0[i0] = FAUSTFLOAT(fSlow11 * (fTemp16 + fRec2[0]) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec4[1] = iRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fVec2[1] = fVec2[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFq_koto()    { return new Fq_koto(); }

/* link with : "" */
static float Fq_sitar_faustpower2_f(float value) {
	return value * value;
}
class Fq_sitar : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec1[2];
	float fConst2;
	float fRec3[2];
	FAUSTFLOAT fHslider0;
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst6;
	int iRec6[2];
	float fConst7;
	float fRec7[2];
	int IOTA0;
	FAUSTFLOAT fHslider1;
	float fConst9;
	float fConst10;
	float fRec8[2];
	FAUSTFLOAT fHslider2;
	float fRec5[16384];
	FAUSTFLOAT fHslider3;
	float fVec1[2];
	float fConst12;
	float fConst13;
	float fRec4[2];
	float fRec10[2];
	float fConst14;
	float fRec11[2];
	float fRec12[2];
	float fConst15;
	float fRec13[2];
	float fVec2[2];
	float fConst16;
	float fRec2[2];
	FAUSTFLOAT fHslider4;
 public:
	Fq_sitar() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.5f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
		fConst3 = 4.712389f / fConst0;
		fConst4 = tanhf(1.381551f / fConst0);
		fConst5 = Fq_sitar_faustpower2_f(fConst4);
		fConst6 = 1.0f - fConst5;
		fConst7 = std::exp(-(1e+03f / fConst0));
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst0, 1.5676547f)));
		fConst9 = fConst8 * std::min<float>(3.4028235e+38f, 1.0f / (fConst8 + 1.0f));
		fConst10 = 2.0f * fConst9;
		float fConst11 = Fq_sitar_faustpower2_f(fConst4 + 1.0f);
		fConst12 = 220.5f * (fConst11 / fConst0);
		fConst13 = 4.0f / fConst11;
		fConst14 = 6.2831855f / fConst0;
		fConst15 = 9.424778f / fConst0;
		fConst16 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(7.0f);
		fHslider2 = FAUSTFLOAT(5.0f);
		fHslider3 = FAUSTFLOAT(0.3f);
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
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec6[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec7[l5] = 0.0f;
		}
		IOTA0 = 0;
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec8[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 16384; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec1[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec10[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec11[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec12[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec13[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fVec2[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec2[l15] = 0.0f;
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
	virtual Fq_sitar* clone() {
		return new Fq_sitar();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Curve", &fHslider1, FAUSTFLOAT(7.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(25.0f), FAUSTFLOAT(0.025f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0135f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Sympathy", &fHslider3, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow4 = fConst5 + fConst6 * Fq_sitar_faustpower2_f(std::sin(fConst3 * fSlow3));
		float fSlow5 = std::min<float>(fConst4 / fSlow4, 3.4028235e+38f) + 1.0f;
		float fSlow6 = float(fHslider1);
		float fSlow7 = fConst0 / fSlow3;
		float fSlow8 = std::pow(0.001f, 1.0f / (fSlow3 * float(fHslider2)));
		float fSlow9 = float(fHslider3);
		float fSlow10 = std::min<float>(fConst12 / fSlow4, 3.4028235e+38f);
		float fSlow11 = std::min<float>(fConst13 * fSlow4, 3.4028235e+38f);
		float fSlow12 = fConst5 + fConst6 * Fq_sitar_faustpower2_f(std::sin(fConst14 * fSlow3));
		float fSlow13 = std::min<float>(fConst4 / fSlow12, 3.4028235e+38f) + 1.0f;
		float fSlow14 = std::min<float>(fConst12 / fSlow12, 3.4028235e+38f);
		float fSlow15 = std::min<float>(fConst13 * fSlow12, 3.4028235e+38f);
		float fSlow16 = fConst5 + fConst6 * Fq_sitar_faustpower2_f(std::sin(fConst15 * fSlow3));
		float fSlow17 = std::min<float>(fConst4 / fSlow16, 3.4028235e+38f) + 1.0f;
		float fSlow18 = std::min<float>(fConst12 / fSlow16, 3.4028235e+38f);
		float fSlow19 = std::min<float>(fConst13 * fSlow16, 3.4028235e+38f);
		float fSlow20 = 1.4f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			fRec3[0] = fRec3[1] + fRec4[1];
			iRec6[0] = 1103515245 * iRec6[1] + 12345;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec7[1]) ? 0.0f : fConst7);
			fRec7[0] = fTemp1 * (1.0f - fTemp2) + fRec7[1] * fTemp2;
			float fTemp3 = fSlow6 * std::fabs(fRec5[(IOTA0 - 1) & 16383]);
			float fTemp4 = fSlow7 + (-4.499995f - fTemp3);
			int iTemp5 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fTemp4)));
			float fTemp6 = fTemp3 + std::floor(fTemp4);
			float fTemp7 = fSlow7 + (-6.0f - fTemp6);
			float fTemp8 = fSlow7 + (-5.0f - fTemp6);
			float fTemp9 = fSlow7 + (-4.0f - fTemp6);
			float fTemp10 = fSlow7 + (-3.0f - fTemp6);
			float fTemp11 = fTemp10 * fTemp9;
			float fTemp12 = fTemp11 * fTemp8;
			float fTemp13 = (fSlow7 + (-7.0f - fTemp6)) * (fTemp7 * (fTemp8 * (0.041666668f * fRec5[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp5)) + 1)) & 16383] * fTemp9 - 0.16666667f * fTemp10 * fRec5[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp5 + 1)) + 1)) & 16383]) + 0.25f * fTemp11 * fRec5[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp5 + 2)) + 1)) & 16383]) - 0.16666667f * fTemp12 * fRec5[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp5 + 3)) + 1)) & 16383]) + 0.041666668f * fTemp12 * fTemp7 * fRec5[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp5 + 4)) + 1)) & 16383] - fRec8[1];
			fRec8[0] = fRec8[1] + fConst10 * fTemp13;
			float fRec9 = fRec8[1] + fConst9 * fTemp13;
			fRec5[IOTA0 & 16383] = fSlow8 * fRec9 + 8.381903e-10f * fRec7[0] * float(iRec6[0]);
			float fTemp14 = fRec5[IOTA0 & 16383];
			float fTemp15 = fSlow9 * fTemp14;
			fVec1[0] = fTemp15;
			float fTemp16 = fTemp15 + fVec1[1];
			fRec4[0] = fRec4[1] + fSlow11 * (fSlow10 * fTemp16 - (fRec3[1] + fSlow5 * fRec4[1]));
			fRec10[0] = fRec10[1] + fRec11[1];
			fRec11[0] = fRec11[1] + fSlow15 * (fSlow14 * fTemp16 - (fRec10[1] + fSlow13 * fRec11[1]));
			fRec12[0] = fRec12[1] + fRec13[1];
			fRec13[0] = fRec13[1] + fSlow19 * (fSlow18 * fTemp16 - (fRec12[1] + fSlow17 * fRec13[1]));
			float fTemp17 = fRec13[0] + fRec11[0] + fTemp14 + fRec4[0];
			fVec2[0] = fTemp17;
			fRec2[0] = fConst16 * fRec2[1] + fTemp17 - fVec2[1];
			output0[i0] = FAUSTFLOAT(fSlow20 * fRec2[0] * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fRec3[1] = fRec3[0];
			iRec6[1] = iRec6[0];
			fRec7[1] = fRec7[0];
			IOTA0 = IOTA0 + 1;
			fRec8[1] = fRec8[0];
			fVec1[1] = fVec1[0];
			fRec4[1] = fRec4[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fVec2[1] = fVec2[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFq_sitar()    { return new Fq_sitar(); }

/* link with : "" */
static float Fq_banjo_faustpower2_f(float value) {
	return value * value;
}
class Fq_banjo : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec1[2];
	float fConst2;
	float fRec2[2];
	float fConst6;
	int iRec5[2];
	float fConst7;
	float fRec6[2];
	int IOTA0;
	FAUSTFLOAT fHslider0;
	float fVec1[2];
	FAUSTFLOAT fHslider1;
	float fRec4[16384];
	FAUSTFLOAT fHslider2;
	float fConst9;
	float fConst10;
	float fRec3[2];
	float fConst12;
	float fConst13;
	float fRec7[2];
	float fRec9[2];
	float fConst17;
	float fConst19;
	float fConst20;
	float fRec10[2];
	FAUSTFLOAT fHslider3;
 public:
	Fq_banjo() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.08f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
		float fConst3 = tanhf(86.34694f / fConst0);
		float fConst4 = Fq_banjo_faustpower2_f(fConst3);
		float fConst5 = fConst4 + Fq_banjo_faustpower2_f(std::sin(1947.7875f / fConst0)) * (1.0f - fConst4);
		fConst6 = std::min<float>(fConst3 / fConst5, 3.4028235e+38f) + 1.0f;
		fConst7 = std::exp(-(1428.5714f / fConst0));
		float fConst8 = Fq_banjo_faustpower2_f(fConst3 + 1.0f);
		fConst9 = 11025.0f * (fConst8 / (fConst0 * fConst5));
		fConst10 = std::min<float>(4.0f * (fConst5 / fConst8), 3.4028235e+38f);
		float fConst11 = std::tan(std::max<float>(0.0f, std::min<float>(785.3982f / fConst0, 1.5676547f)));
		fConst12 = std::min<float>(3.4028235e+38f, 1.0f / (fConst11 + 1.0f));
		fConst13 = 2.0f * fConst11 * fConst12;
		float fConst14 = tanhf(115.12926f / fConst0);
		float fConst15 = Fq_banjo_faustpower2_f(fConst14);
		float fConst16 = fConst15 + Fq_banjo_faustpower2_f(std::sin(3801.3271f / fConst0)) * (1.0f - fConst15);
		fConst17 = std::min<float>(fConst14 / fConst16, 3.4028235e+38f) + 1.0f;
		float fConst18 = Fq_banjo_faustpower2_f(fConst14 + 1.0f);
		fConst19 = 7717.5f * (fConst18 / (fConst0 * fConst16));
		fConst20 = std::min<float>(4.0f * (fConst16 / fConst18), 3.4028235e+38f);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.7f);
		fHslider2 = FAUSTFLOAT(0.35f);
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
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec5[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec6[l5] = 0.0f;
		}
		IOTA0 = 0;
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 16384; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec7[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec9[l10] = 0.0f;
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
	virtual Fq_banjo* clone() {
		return new Fq_banjo();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.1f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0029f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Skin", &fHslider2, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = float(fHslider0);
		float fSlow4 = std::max<float>(3.0f, fConst0 / fSlow3 + -2.53f);
		float fSlow5 = fSlow4 + -1.499995f;
		int iSlow6 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow5)));
		int iSlow7 = std::min<int>(8196, std::max<int>(0, iSlow6 + 4)) + 1;
		float fSlow8 = std::floor(fSlow5);
		float fSlow9 = fSlow4 + (-3.0f - fSlow8);
		float fSlow10 = fSlow4 + (-2.0f - fSlow8);
		float fSlow11 = fSlow4 + (-1.0f - fSlow8);
		float fSlow12 = fSlow4 - fSlow8;
		float fSlow13 = fSlow12 * fSlow11;
		float fSlow14 = fSlow13 * fSlow10;
		float fSlow15 = 0.041666668f * fSlow14 * fSlow9;
		int iSlow16 = std::min<int>(8196, std::max<int>(0, iSlow6 + 3)) + 1;
		float fSlow17 = 0.16666667f * fSlow14;
		int iSlow18 = std::min<int>(8196, std::max<int>(0, iSlow6 + 2)) + 1;
		float fSlow19 = 0.25f * fSlow13;
		int iSlow20 = std::min<int>(8196, std::max<int>(0, iSlow6 + 1)) + 1;
		float fSlow21 = 0.16666667f * fSlow12;
		int iSlow22 = std::min<int>(8196, std::max<int>(0, iSlow6)) + 1;
		float fSlow23 = 0.041666668f * fSlow11;
		float fSlow24 = fSlow4 + (-4.0f - fSlow8);
		float fSlow25 = std::pow(0.001f, 1.0f / (fSlow3 * float(fHslider1)));
		float fSlow26 = float(fHslider2);
		float fSlow27 = std::min<float>(fConst9 * fSlow26, 3.4028235e+38f);
		float fSlow28 = std::min<float>(fConst19 * fSlow26, 3.4028235e+38f);
		float fSlow29 = 1.8f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			fRec2[0] = fRec2[1] + fRec3[1];
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec6[1]) ? 0.0f : fConst7);
			fRec6[0] = fTemp1 * (1.0f - fTemp2) + fRec6[1] * fTemp2;
			float fTemp3 = fSlow24 * (fSlow9 * (fSlow10 * (fSlow23 * fRec4[(IOTA0 - iSlow22) & 16383] - fSlow21 * fRec4[(IOTA0 - iSlow20) & 16383]) + fSlow19 * fRec4[(IOTA0 - iSlow18) & 16383]) - fSlow17 * fRec4[(IOTA0 - iSlow16) & 16383]) + fSlow15 * fRec4[(IOTA0 - iSlow7) & 16383];
			fVec1[0] = fTemp3;
			fRec4[IOTA0 & 16383] = fSlow25 * (0.985f * fTemp3 + 0.015f * fVec1[1]) + 9.313226e-10f * fRec6[0] * float(iRec5[0]);
			float fTemp4 = fRec4[IOTA0 & 16383];
			float fTemp5 = fTemp4 + fRec4[(IOTA0 - 1) & 16383];
			fRec3[0] = fRec3[1] + fConst10 * (fSlow27 * fTemp5 - (fRec2[1] + fConst6 * fRec3[1]));
			float fTemp6 = fTemp4 - fRec7[1];
			fRec7[0] = fRec7[1] + fConst13 * fTemp6;
			float fRec8 = fConst12 * fTemp6;
			fRec9[0] = fRec9[1] + fRec10[1];
			fRec10[0] = fRec10[1] + fConst20 * (fSlow28 * fTemp5 - (fRec9[1] + fConst17 * fRec10[1]));
			output0[i0] = FAUSTFLOAT(fSlow29 * (fRec10[0] + fRec8 + fRec3[0]) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			iRec5[1] = iRec5[0];
			fRec6[1] = fRec6[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec3[1] = fRec3[0];
			fRec7[1] = fRec7[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
		}
	}
};
dsp* makeFq_banjo()    { return new Fq_banjo(); }

static float Fq_pluckfilter_faustpower2_f(float value) {
	return value * value;
}
class Fq_pluckfilter : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec0[2];
	int iRec4[2];
	float fConst2;
	float fConst3;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst4;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	int iRec5[2];
	int iRec6[2];
	int iRec8[2];
	int iRec9[2];
	int iRec11[2];
	int iRec12[2];
	int iRec14[2];
	int iRec15[2];
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider6;
 public:
	Fq_pluckfilter() {}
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
		fConst2 = std::max<float>(1.0f, 0.001f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.45f);
		fHslider1 = FAUSTFLOAT(0.12f);
		fHslider2 = FAUSTFLOAT(7e+03f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(2.0f);
		fHslider5 = FAUSTFLOAT(0.12f);
		fHslider6 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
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
			iRec5[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec6[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec8[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec9[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec11[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec12[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec14[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec15[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec1[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec2[l13] = 0.0f;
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
	virtual Fq_pluckfilter* clone() {
		return new Fq_pluckfilter();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider5, "1", "");
		ui_interface->addHorizontalSlider("Spread", &fHslider5, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0006f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Open", &fHslider2, FAUSTFLOAT(7e+03f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(13.7f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Blink", &fHslider1, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00148f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->addHorizontalSlider("Edge", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0093f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider0, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.05f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00295f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider6, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		int iSlow2 = std::fabs(fSlow1) < 1.1920929e-07f;
		float fSlow3 = ((iSlow2) ? 0.0f : std::exp(-(fConst1 / ((iSlow2) ? 1.0f : fSlow1))));
		float fSlow4 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider1));
		float fSlow5 = float(fHslider2);
		float fSlow6 = float(fHslider3);
		float fSlow7 = float(fHslider4);
		float fSlow8 = 1.0f / fSlow7;
		float fSlow9 = std::max<float>(std::fabs(fSlow8), 1.0f);
		float fSlow10 = 1.0f / Fq_pluckfilter_faustpower2_f(fSlow9);
		float fSlow11 = 1.0f / (fSlow7 * fSlow9);
		float fSlow12 = float(fHslider5);
		float fSlow13 = 0.083333336f * fSlow12;
		float fSlow14 = std::fabs(fSlow6 * std::pow(2.0f, fSlow13 + 0.0021f));
		float fSlow15 = fConst1 * fSlow14;
		float fSlow16 = 1.0737418e+09f * (fSlow15 - std::floor(fSlow15));
		float fSlow17 = std::floor(fSlow16);
		int iSlow18 = int(16777216.0f * (fSlow16 - fSlow17));
		int iSlow19 = int(fSlow17);
		float fSlow20 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow14));
		float fSlow21 = std::fabs(fSlow6 * std::pow(2.0f, 0.027777778f * fSlow12 + 0.0014f));
		float fSlow22 = fConst1 * fSlow21;
		float fSlow23 = 1.0737418e+09f * (fSlow22 - std::floor(fSlow22));
		float fSlow24 = std::floor(fSlow23);
		int iSlow25 = int(16777216.0f * (fSlow23 - fSlow24));
		int iSlow26 = int(fSlow24);
		float fSlow27 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow21));
		float fSlow28 = std::fabs(fSlow6 * std::pow(2.0f, 0.0007f - 0.027777778f * fSlow12));
		float fSlow29 = fConst1 * fSlow28;
		float fSlow30 = 1.0737418e+09f * (fSlow29 - std::floor(fSlow29));
		float fSlow31 = std::floor(fSlow30);
		int iSlow32 = int(16777216.0f * (fSlow30 - fSlow31));
		int iSlow33 = int(fSlow31);
		float fSlow34 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow28));
		float fSlow35 = std::fabs(fSlow6 * std::pow(2.0f, -fSlow13));
		float fSlow36 = fConst1 * fSlow35;
		float fSlow37 = 1.0737418e+09f * (fSlow36 - std::floor(fSlow36));
		float fSlow38 = std::floor(fSlow37);
		int iSlow39 = int(16777216.0f * (fSlow37 - fSlow38));
		int iSlow40 = int(fSlow38);
		float fSlow41 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow35));
		float fSlow42 = fConst1 * (fSlow14 + fSlow35 + fSlow28 + fSlow21);
		float fSlow43 = 0.8f * float(fHslider6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			fVec1[0] = fTemp1;
			float fTemp2 = ((fTemp1 > fRec0[1]) ? 0.0f : fSlow3);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			iRec4[0] = (iRec4[1] + (iRec4[1] > 0)) * (fTemp1 <= fVec1[1]) + (fTemp1 > fVec1[1]);
			float fTemp3 = float(iRec4[0]);
			float fTemp4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * std::min<float>(1.6e+04f, fSlow6 + fSlow5 * std::max<float>(0.0f, std::min<float>(fConst3 * fTemp3, fSlow4 * (fConst2 - fTemp3) + 1.0f)) + 2e+02f), 1.5676547f)));
			int iTemp5 = iSlow18 + iRec6[1];
			int iTemp6 = iSlow19 + iRec5[1] + (iTemp5 >> 24);
			iRec5[0] = iTemp6 & 1073741823;
			iRec6[0] = iTemp5 & 16777215;
			int iRec7 = iTemp6;
			float fTemp7 = float(iRec7 & 1073741823);
			int iTemp8 = iSlow25 + iRec9[1];
			int iTemp9 = iSlow26 + iRec8[1] + (iTemp8 >> 24);
			iRec8[0] = iTemp9 & 1073741823;
			iRec9[0] = iTemp8 & 16777215;
			int iRec10 = iTemp9;
			float fTemp10 = float(iRec10 & 1073741823);
			int iTemp11 = iSlow32 + iRec12[1];
			int iTemp12 = iSlow33 + iRec11[1] + (iTemp11 >> 24);
			iRec11[0] = iTemp12 & 1073741823;
			iRec12[0] = iTemp11 & 16777215;
			int iRec13 = iTemp12;
			float fTemp13 = float(iRec13 & 1073741823);
			int iTemp14 = iSlow39 + iRec15[1];
			int iTemp15 = iSlow40 + iRec14[1] + (iTemp14 >> 24);
			iRec14[0] = iTemp15 & 1073741823;
			iRec15[0] = iTemp14 & 16777215;
			int iRec16 = iTemp15;
			float fTemp16 = float(iRec16 & 1073741823);
			float fTemp17 = fRec1[1] - fSlow9 * fTemp4 * (0.5f * (fSlow42 + 2.0f * (1.0f - (((iRec16 > 1073741823) ? fSlow41 * fTemp16 + 1.0f : 9.313226e-10f * fTemp16) + ((iRec13 > 1073741823) ? fSlow34 * fTemp13 + 1.0f : 9.313226e-10f * fTemp13)) + (1.0f - (((iRec10 > 1073741823) ? fSlow27 * fTemp10 + 1.0f : 9.313226e-10f * fTemp10) + ((iRec7 > 1073741823) ? fSlow20 * fTemp7 + 1.0f : 9.313226e-10f * fTemp7))))) + fSlow11 * fRec1[1] + fSlow10 * (fSlow9 * fTemp4 * fRec1[1] + fRec2[1])) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp4 * (fSlow8 + fTemp4) + 1.0f));
			fRec1[0] = 2.0f * fTemp17 - fRec1[1];
			float fTemp18 = fRec2[1] + fSlow9 * fTemp4 * fTemp17;
			fRec2[0] = 2.0f * fTemp18 - fRec2[1];
			float fRec3 = fSlow10 * fTemp18;
			output0[i0] = FAUSTFLOAT(fSlow43 * fRec3 * fRec0[0]);
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
			fRec0[1] = fRec0[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFq_pluckfilter()    { return new Fq_pluckfilter(); }

class Fq_marimbasyn : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	int iRec0[2];
	int iRec1[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	float fConst2;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider3;
	float fRec5[2];
	FAUSTFLOAT fHslider4;
 public:
	Fq_marimbasyn() {}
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
		fConst1 = 1.0f / fConst0;
		fConst2 = std::exp(-(2e+01f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(4.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fHslider3 = FAUSTFLOAT(0.35f);
		fHslider4 = FAUSTFLOAT(0.8f);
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
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec3[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec4[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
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
	virtual Fq_marimbasyn* clone() {
		return new Fq_marimbasyn();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider3, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.04f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00196f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Overtone", &fHslider1, FAUSTFLOAT(4.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(11.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Knock", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst1 * float(fHslider1) * fSlow0;
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = float(fButton0);
		float fSlow7 = float(fHslider2);
		float fSlow8 = fConst1 * fSlow0;
		float fSlow9 = 1.0737418e+09f * (fSlow8 - std::rint(fSlow8));
		float fSlow10 = std::floor(fSlow9);
		int iSlow11 = int(16777216.0f * (fSlow9 - fSlow10));
		int iSlow12 = int(fSlow10);
		float fSlow13 = float(fHslider3);
		int iSlow14 = std::fabs(fSlow13) < 1.1920929e-07f;
		float fSlow15 = ((iSlow14) ? 0.0f : std::exp(-(fConst1 / ((iSlow14) ? 1.0f : fSlow13))));
		float fSlow16 = 0.8f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow5 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec0[0] >> 6);
			fVec1[0] = fSlow6;
			float fTemp3 = fSlow6 - fVec1[1];
			float fTemp4 = fTemp3 * float(fTemp3 > 0.0f);
			float fTemp5 = ((fTemp4 > fRec2[1]) ? 0.0f : fConst2);
			fRec2[0] = fTemp4 * (1.0f - fTemp5) + fRec2[1] * fTemp5;
			int iTemp6 = iSlow11 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow12 + iRec3[1] + (iTemp6 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp6 & 16777215);
			float fTemp7 = 5.9604645e-08f * float(iRec3[0] >> 6);
			float fTemp8 = ((fTemp4 > fRec5[1]) ? 0.0f : fSlow15);
			fRec5[0] = fTemp4 * (1.0f - fTemp8) + fRec5[1] * fTemp8;
			output0[i0] = FAUSTFLOAT(fSlow16 * (fRec5[0] * std::sin(6.2831855f * (fTemp7 - std::floor(fTemp7))) + fSlow7 * fRec2[0] * std::sin(6.2831855f * (fTemp2 - std::floor(fTemp2)))));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFq_marimbasyn()    { return new Fq_marimbasyn(); }

/* link with : "" */
static float Fq_kalimba_faustpower2_f(float value) {
	return value * value;
}
class Fq_kalimba : public dsp {
 private:
	float fRec0[2];
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	int iRec2[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fConst4;
	float fRec3[2];
	float fVec1[2];
	float fConst5;
	float fRec1[2];
	float fRec4[2];
	float fConst6;
	float fRec5[2];
	float fRec6[2];
	float fConst7;
	float fRec7[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
 public:
	Fq_kalimba() {}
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
		fConst1 = 0.45f * fConst0;
		fConst2 = 3.1415927f / fConst0;
		fConst3 = 3.4538777f / fConst0;
		fConst4 = std::exp(-(526.3158f / fConst0));
		fConst5 = 1323.0f / fConst0;
		fConst6 = 3307.5f / fConst0;
		fConst7 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(1.1f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec2[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec6[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec7[l9] = 0.0f;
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
	virtual Fq_kalimba* clone() {
		return new Fq_kalimba();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(1.1f), FAUSTFLOAT(0.1f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0049f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Caps", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 11.9f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = tanhf(fConst3 / (0.14285715f * fSlow2 * float(fSlow1 < fConst1) + 0.0001f));
		float fSlow4 = Fq_kalimba_faustpower2_f(fSlow3);
		float fSlow5 = fSlow4 + (1.0f - fSlow4) * Fq_kalimba_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow1)));
		float fSlow6 = std::min<float>(fSlow3 / fSlow5, 3.4028235e+38f) + 1.0f;
		float fSlow7 = float(fButton0);
		float fSlow8 = Fq_kalimba_faustpower2_f(fSlow3 + 1.0f);
		float fSlow9 = std::min<float>(fConst5 * (fSlow8 / fSlow5), 3.4028235e+38f);
		float fSlow10 = std::min<float>(4.0f * (fSlow5 / fSlow8), 3.4028235e+38f);
		float fSlow11 = 5.42f * fSlow0;
		float fSlow12 = tanhf(fConst3 / (0.25f * fSlow2 * float(fSlow11 < fConst1) + 0.0001f));
		float fSlow13 = Fq_kalimba_faustpower2_f(fSlow12);
		float fSlow14 = fSlow13 + (1.0f - fSlow13) * Fq_kalimba_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow11)));
		float fSlow15 = std::min<float>(fSlow12 / fSlow14, 3.4028235e+38f) + 1.0f;
		float fSlow16 = Fq_kalimba_faustpower2_f(fSlow12 + 1.0f);
		float fSlow17 = std::min<float>(fConst6 * (fSlow16 / fSlow14), 3.4028235e+38f);
		float fSlow18 = std::min<float>(4.0f * (fSlow14 / fSlow16), 3.4028235e+38f);
		float fSlow19 = tanhf(fConst3 / (fSlow2 * float(fSlow0 < fConst1) + 0.0001f));
		float fSlow20 = Fq_kalimba_faustpower2_f(fSlow19);
		float fSlow21 = fSlow20 + (1.0f - fSlow20) * Fq_kalimba_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow0)));
		float fSlow22 = std::min<float>(fSlow19 / fSlow21, 3.4028235e+38f) + 1.0f;
		float fSlow23 = Fq_kalimba_faustpower2_f(fSlow19 + 1.0f);
		float fSlow24 = std::min<float>(fConst7 * (fSlow23 / fSlow21), 3.4028235e+38f);
		float fSlow25 = std::min<float>(4.0f * (fSlow21 / fSlow23), 3.4028235e+38f);
		float fSlow26 = 3.259629e-10f * float(fHslider2);
		float fSlow27 = 1.4f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = fRec0[1] + fRec1[1];
			iRec2[0] = 1103515245 * iRec2[1] + 12345;
			float fTemp0 = float(iRec2[0]);
			fVec0[0] = fSlow7;
			float fTemp1 = fSlow7 - fVec0[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec3[1]) ? 0.0f : fConst4);
			fRec3[0] = fTemp2 * (1.0f - fTemp3) + fRec3[1] * fTemp3;
			float fTemp4 = fRec3[0] * (2.7939678e-10f * fTemp0 + 1.0f);
			fVec1[0] = fTemp4;
			float fTemp5 = fTemp4 + fVec1[1];
			fRec1[0] = fRec1[1] + fSlow10 * (fSlow9 * fTemp5 - (fRec0[1] + fSlow6 * fRec1[1]));
			fRec4[0] = fRec4[1] + fRec5[1];
			fRec5[0] = fRec5[1] + fSlow18 * (fSlow17 * fTemp5 - (fRec4[1] + fSlow15 * fRec5[1]));
			fRec6[0] = fRec6[1] + fRec7[1];
			fRec7[0] = fRec7[1] + fSlow25 * (fSlow24 * fTemp5 - (fRec6[1] + fSlow22 * fRec7[1]));
			float fTemp6 = fRec7[0] + fRec5[0] + fRec1[0];
			output0[i0] = FAUSTFLOAT(fSlow27 * (fTemp6 + fSlow26 * fTemp6 * fTemp0 * float(std::fabs(fTemp6) > 0.12f)));
			fRec0[1] = fRec0[0];
			iRec2[1] = iRec2[0];
			fVec0[1] = fVec0[0];
			fRec3[1] = fRec3[0];
			fVec1[1] = fVec1[0];
			fRec1[1] = fRec1[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
		}
	}
};
dsp* makeFq_kalimba()    { return new Fq_kalimba(); }

class Fq_wirepluck : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec1[2];
	float fConst2;
	int iRec3[2];
	float fConst3;
	float fRec4[2];
	int IOTA0;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fVec1[2];
	float fRec14[2];
	float fRec13[2];
	float fRec12[2];
	float fRec11[2];
	float fRec10[2];
	float fRec9[2];
	float fRec8[2];
	float fRec7[2];
	float fConst5;
	float fConst6;
	float fRec5[2];
	FAUSTFLOAT fHslider2;
	float fRec2[16384];
	FAUSTFLOAT fHslider3;
 public:
	Fq_wirepluck() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.3f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
		fConst3 = std::exp(-(1e+03f / fConst0));
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(25132.742f / fConst0, 1.5676547f)));
		fConst5 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 + 1.0f));
		fConst6 = 2.0f * fConst5;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(3.0f);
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
			iRec3[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec4[l4] = 0.0f;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec14[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec13[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec12[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec11[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec10[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec9[l11] = 0.0f;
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
		for (int l15 = 0; l15 < 16384; l15 = l15 + 1) {
			fRec2[l15] = 0.0f;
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
	virtual Fq_wirepluck* clone() {
		return new Fq_wirepluck();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0097f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Chirp", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = float(fHslider0);
		float fSlow4 = float(fHslider1);
		float fSlow5 = std::max<float>(4.0f, fConst0 / fSlow4 + (-3.0f - 2e+01f * fSlow3));
		float fSlow6 = fSlow5 + -1.499995f;
		int iSlow7 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow6)));
		int iSlow8 = std::min<int>(8196, std::max<int>(0, iSlow7 + 4)) + 1;
		float fSlow9 = std::floor(fSlow6);
		float fSlow10 = fSlow5 + (-3.0f - fSlow9);
		float fSlow11 = fSlow5 + (-2.0f - fSlow9);
		float fSlow12 = fSlow5 + (-1.0f - fSlow9);
		float fSlow13 = fSlow5 - fSlow9;
		float fSlow14 = fSlow13 * fSlow12;
		float fSlow15 = fSlow14 * fSlow11;
		float fSlow16 = 0.041666668f * fSlow15 * fSlow10;
		int iSlow17 = std::min<int>(8196, std::max<int>(0, iSlow7 + 3)) + 1;
		float fSlow18 = 0.16666667f * fSlow15;
		int iSlow19 = std::min<int>(8196, std::max<int>(0, iSlow7 + 2)) + 1;
		float fSlow20 = 0.25f * fSlow14;
		int iSlow21 = std::min<int>(8196, std::max<int>(0, iSlow7 + 1)) + 1;
		float fSlow22 = 0.16666667f * fSlow13;
		int iSlow23 = std::min<int>(8196, std::max<int>(0, iSlow7)) + 1;
		float fSlow24 = 0.041666668f * fSlow12;
		float fSlow25 = fSlow5 + (-4.0f - fSlow9);
		float fSlow26 = 0.75f * fSlow3;
		float fSlow27 = std::pow(0.001f, 1.0f / (fSlow4 * float(fHslider2)));
		float fSlow28 = 1.4f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec3[0] = 1103515245 * iRec3[1] + 12345;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec4[1]) ? 0.0f : fConst3);
			fRec4[0] = fTemp1 * (1.0f - fTemp2) + fRec4[1] * fTemp2;
			float fTemp3 = fSlow25 * (fSlow10 * (fSlow11 * (fSlow24 * fRec2[(IOTA0 - iSlow23) & 16383] - fSlow22 * fRec2[(IOTA0 - iSlow21) & 16383]) + fSlow20 * fRec2[(IOTA0 - iSlow19) & 16383]) - fSlow18 * fRec2[(IOTA0 - iSlow17) & 16383]) + fSlow16 * fRec2[(IOTA0 - iSlow8) & 16383];
			fVec1[0] = fTemp3;
			fRec14[0] = fVec1[1] + fSlow26 * (fRec14[1] - fTemp3);
			fRec13[0] = fRec14[1] + fSlow26 * (fRec13[1] - fRec14[0]);
			fRec12[0] = fRec13[1] + fSlow26 * (fRec12[1] - fRec13[0]);
			fRec11[0] = fRec12[1] + fSlow26 * (fRec11[1] - fRec12[0]);
			fRec10[0] = fRec11[1] + fSlow26 * (fRec10[1] - fRec11[0]);
			fRec9[0] = fRec10[1] + fSlow26 * (fRec9[1] - fRec10[0]);
			fRec8[0] = fRec9[1] + fSlow26 * (fRec8[1] - fRec9[0]);
			fRec7[0] = fRec8[1] + fSlow26 * (fRec7[1] - fRec8[0]);
			float fTemp4 = fRec7[0] - fRec5[1];
			fRec5[0] = fRec5[1] + fConst6 * fTemp4;
			float fRec6 = fRec5[1] + fConst5 * fTemp4;
			fRec2[IOTA0 & 16383] = fSlow27 * fRec6 + 6.9849193e-10f * fRec4[0] * float(iRec3[0]);
			output0[i0] = FAUSTFLOAT(fSlow28 * fRec2[IOTA0 & 16383] * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			fRec4[1] = fRec4[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec14[1] = fRec14[0];
			fRec13[1] = fRec13[0];
			fRec12[1] = fRec12[0];
			fRec11[1] = fRec11[0];
			fRec10[1] = fRec10[0];
			fRec9[1] = fRec9[0];
			fRec8[1] = fRec8[0];
			fRec7[1] = fRec7[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFq_wirepluck()    { return new Fq_wirepluck(); }

class Fq_dulcimer : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec1[2];
	float fConst1;
	int IOTA0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fVec1[2];
	FAUSTFLOAT fHslider3;
	int iRec5[2];
	FAUSTFLOAT fHslider4;
	float fConst2;
	float fRec6[2];
	float fRec4[16384];
	float fVec2[2];
	float fRec7[16384];
	float fConst4;
	float fConst5;
	float fRec2[2];
	FAUSTFLOAT fHslider5;
 public:
	Fq_dulcimer() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
		fConst2 = 1.0f / fConst0;
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(471.2389f / fConst0, 1.5676547f)));
		fConst4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = 2.0f * fConst3 * fConst4;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(0.003f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(0.8f);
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
		IOTA0 = 0;
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec5[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec6[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 16384; l6 = l6 + 1) {
			fRec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 16384; l8 = l8 + 1) {
			fRec7[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec2[l9] = 0.0f;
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
	virtual Fq_dulcimer* clone() {
		return new Fq_dulcimer();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Apart", &fHslider1, FAUSTFLOAT(0.003f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.012f), FAUSTFLOAT(1.2e-05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0088f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Hammer", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.05f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00495f));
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
		float fSlow4 = float(fHslider1) + 1.0f;
		float fSlow5 = float(fHslider2);
		float fSlow6 = std::max<float>(3.0f, fConst0 / (fSlow5 * fSlow4) + -2.62f);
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
		float fSlow27 = fSlow5 * float(fHslider3);
		float fSlow28 = std::pow(0.001f, 1.0f / (fSlow27 * fSlow4));
		float fSlow29 = 0.003f * (1.0f - float(fHslider4)) + 0.0004f;
		int iSlow30 = std::fabs(fSlow29) < 1.1920929e-07f;
		float fSlow31 = ((iSlow30) ? 0.0f : std::exp(-(fConst2 / ((iSlow30) ? 1.0f : fSlow29))));
		float fSlow32 = std::max<float>(3.0f, fConst0 / fSlow5 + -2.62f);
		float fSlow33 = fSlow32 + -1.499995f;
		int iSlow34 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow33)));
		int iSlow35 = std::min<int>(8196, std::max<int>(0, iSlow34 + 4)) + 1;
		float fSlow36 = std::floor(fSlow33);
		float fSlow37 = fSlow32 + (-3.0f - fSlow36);
		float fSlow38 = fSlow32 + (-2.0f - fSlow36);
		float fSlow39 = fSlow32 + (-1.0f - fSlow36);
		float fSlow40 = fSlow32 - fSlow36;
		float fSlow41 = fSlow40 * fSlow39;
		float fSlow42 = fSlow41 * fSlow38;
		float fSlow43 = 0.041666668f * fSlow42 * fSlow37;
		int iSlow44 = std::min<int>(8196, std::max<int>(0, iSlow34 + 3)) + 1;
		float fSlow45 = 0.16666667f * fSlow42;
		int iSlow46 = std::min<int>(8196, std::max<int>(0, iSlow34 + 2)) + 1;
		float fSlow47 = 0.25f * fSlow41;
		int iSlow48 = std::min<int>(8196, std::max<int>(0, iSlow34 + 1)) + 1;
		float fSlow49 = 0.16666667f * fSlow40;
		int iSlow50 = std::min<int>(8196, std::max<int>(0, iSlow34)) + 1;
		float fSlow51 = 0.041666668f * fSlow39;
		float fSlow52 = fSlow32 + (-4.0f - fSlow36);
		float fSlow53 = std::pow(0.001f, 1.0f / fSlow27);
		float fSlow54 = 0.9f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec0[1] >= fSlow0);
			float fTemp0 = fSlow26 * (fSlow11 * (fSlow12 * (fSlow25 * fRec4[(IOTA0 - iSlow24) & 16383] - fSlow23 * fRec4[(IOTA0 - iSlow22) & 16383]) + fSlow21 * fRec4[(IOTA0 - iSlow20) & 16383]) - fSlow19 * fRec4[(IOTA0 - iSlow18) & 16383]) + fSlow17 * fRec4[(IOTA0 - iSlow9) & 16383];
			fVec1[0] = fTemp0;
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp1 = fSlow0 - fVec0[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec6[1]) ? 0.0f : fSlow31);
			fRec6[0] = fTemp2 * (1.0f - fTemp3) + fRec6[1] * fTemp3;
			float fTemp4 = 1.1f * fRec6[0] * (2.7939678e-10f * float(iRec5[0]) + 1.0f);
			fRec4[IOTA0 & 16383] = fTemp4 + fSlow28 * (0.94f * fTemp0 + 0.06f * fVec1[1]);
			float fTemp5 = fSlow52 * (fSlow37 * (fSlow38 * (fSlow51 * fRec7[(IOTA0 - iSlow50) & 16383] - fSlow49 * fRec7[(IOTA0 - iSlow48) & 16383]) + fSlow47 * fRec7[(IOTA0 - iSlow46) & 16383]) - fSlow45 * fRec7[(IOTA0 - iSlow44) & 16383]) + fSlow43 * fRec7[(IOTA0 - iSlow35) & 16383];
			fVec2[0] = fTemp5;
			fRec7[IOTA0 & 16383] = fSlow53 * (0.94f * fTemp5 + 0.06f * fVec2[1]) + fTemp4;
			float fTemp6 = fRec7[IOTA0 & 16383] + fRec4[IOTA0 & 16383] - fRec2[1];
			fRec2[0] = fRec2[1] + fConst5 * fTemp6;
			float fRec3 = fConst4 * fTemp6;
			output0[i0] = FAUSTFLOAT(fSlow54 * fRec3 * std::max<float>(0.0f, std::min<float>(fConst1 * fRec1[0], 1.0f) - fSlow2 * float(iRec0[0])));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			iRec5[1] = iRec5[0];
			fRec6[1] = fRec6[0];
			fVec2[1] = fVec2[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFq_dulcimer()    { return new Fq_dulcimer(); }

/* link with : "" */
static float Fz_tubular_faustpower2_f(float value) {
	return value * value;
}
class Fz_tubular : public dsp {
 private:
	float fRec0[2];
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	int iRec2[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	FAUSTFLOAT fHslider2;
	float fConst4;
	float fRec3[2];
	float fVec1[2];
	float fConst5;
	float fRec1[2];
	float fRec4[2];
	float fConst6;
	float fRec5[2];
	float fRec6[2];
	float fConst7;
	float fRec7[2];
	float fRec8[2];
	float fConst8;
	float fRec9[2];
	float fRec10[2];
	float fConst9;
	float fRec11[2];
	float fRec12[2];
	float fConst10;
	float fRec13[2];
	float fRec14[2];
	float fConst11;
	float fRec15[2];
	FAUSTFLOAT fHslider3;
 public:
	Fz_tubular() {}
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
		fConst1 = 0.45f * fConst0;
		fConst2 = 3.1415927f / fConst0;
		fConst3 = 3.4538777f / fConst0;
		fConst4 = 1.0f / fConst0;
		fConst5 = 3556.4517f / fConst0;
		fConst6 = 4009.0908f / fConst0;
		fConst7 = 4593.75f / fConst0;
		fConst8 = 5378.049f / fConst0;
		fConst9 = 6485.294f / fConst0;
		fConst10 = 8166.6665f / fConst0;
		fConst11 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(4.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec2[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec6[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec7[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec8[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec9[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec10[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec11[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec12[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec13[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec14[l16] = 0.0f;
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
	virtual Fz_tubular* clone() {
		return new Fz_tubular();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Hardness", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0117f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 6.0f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = tanhf(fConst3 / (0.29411766f * fSlow2 * float(fSlow1 < fConst1) + 0.0001f));
		float fSlow4 = Fz_tubular_faustpower2_f(fSlow3);
		float fSlow5 = fSlow4 + (1.0f - fSlow4) * Fz_tubular_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow1)));
		float fSlow6 = std::min<float>(fSlow3 / fSlow5, 3.4028235e+38f) + 1.0f;
		float fSlow7 = float(fButton0);
		float fSlow8 = 0.003f * (1.0f - float(fHslider2)) + 0.0004f;
		int iSlow9 = std::fabs(fSlow8) < 1.1920929e-07f;
		float fSlow10 = ((iSlow9) ? 0.0f : std::exp(-(fConst4 / ((iSlow9) ? 1.0f : fSlow8))));
		float fSlow11 = Fz_tubular_faustpower2_f(fSlow3 + 1.0f);
		float fSlow12 = std::min<float>(fConst5 * (fSlow11 / fSlow5), 3.4028235e+38f);
		float fSlow13 = std::min<float>(4.0f * (fSlow5 / fSlow11), 3.4028235e+38f);
		float fSlow14 = 5.48f * fSlow0;
		float fSlow15 = tanhf(fConst3 / (0.33333334f * fSlow2 * float(fSlow14 < fConst1) + 0.0001f));
		float fSlow16 = Fz_tubular_faustpower2_f(fSlow15);
		float fSlow17 = fSlow16 + (1.0f - fSlow16) * Fz_tubular_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow14)));
		float fSlow18 = std::min<float>(fSlow15 / fSlow17, 3.4028235e+38f) + 1.0f;
		float fSlow19 = Fz_tubular_faustpower2_f(fSlow15 + 1.0f);
		float fSlow20 = std::min<float>(fConst6 * (fSlow19 / fSlow17), 3.4028235e+38f);
		float fSlow21 = std::min<float>(4.0f * (fSlow17 / fSlow19), 3.4028235e+38f);
		float fSlow22 = 4.0f * fSlow0;
		float fSlow23 = tanhf(fConst3 / (0.3846154f * fSlow2 * float(fSlow22 < fConst1) + 0.0001f));
		float fSlow24 = Fz_tubular_faustpower2_f(fSlow23);
		float fSlow25 = fSlow24 + (1.0f - fSlow24) * Fz_tubular_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow22)));
		float fSlow26 = std::min<float>(fSlow23 / fSlow25, 3.4028235e+38f) + 1.0f;
		float fSlow27 = Fz_tubular_faustpower2_f(fSlow23 + 1.0f);
		float fSlow28 = std::min<float>(fConst7 * (fSlow27 / fSlow25), 3.4028235e+38f);
		float fSlow29 = std::min<float>(4.0f * (fSlow25 / fSlow27), 3.4028235e+38f);
		float fSlow30 = 3.42f * fSlow0;
		float fSlow31 = tanhf(fConst3 / (0.45454547f * fSlow2 * float(fSlow30 < fConst1) + 0.0001f));
		float fSlow32 = Fz_tubular_faustpower2_f(fSlow31);
		float fSlow33 = fSlow32 + (1.0f - fSlow32) * Fz_tubular_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow30)));
		float fSlow34 = std::min<float>(fSlow31 / fSlow33, 3.4028235e+38f) + 1.0f;
		float fSlow35 = Fz_tubular_faustpower2_f(fSlow31 + 1.0f);
		float fSlow36 = std::min<float>(fConst8 * (fSlow35 / fSlow33), 3.4028235e+38f);
		float fSlow37 = std::min<float>(4.0f * (fSlow33 / fSlow35), 3.4028235e+38f);
		float fSlow38 = 2.38f * fSlow0;
		float fSlow39 = tanhf(fConst3 / (0.5555556f * fSlow2 * float(fSlow38 < fConst1) + 0.0001f));
		float fSlow40 = Fz_tubular_faustpower2_f(fSlow39);
		float fSlow41 = fSlow40 + (1.0f - fSlow40) * Fz_tubular_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow38)));
		float fSlow42 = std::min<float>(fSlow39 / fSlow41, 3.4028235e+38f) + 1.0f;
		float fSlow43 = Fz_tubular_faustpower2_f(fSlow39 + 1.0f);
		float fSlow44 = std::min<float>(fConst9 * (fSlow43 / fSlow41), 3.4028235e+38f);
		float fSlow45 = std::min<float>(4.0f * (fSlow41 / fSlow43), 3.4028235e+38f);
		float fSlow46 = 1.84f * fSlow0;
		float fSlow47 = tanhf(fConst3 / (0.71428573f * fSlow2 * float(fSlow46 < fConst1) + 0.0001f));
		float fSlow48 = Fz_tubular_faustpower2_f(fSlow47);
		float fSlow49 = fSlow48 + (1.0f - fSlow48) * Fz_tubular_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow46)));
		float fSlow50 = std::min<float>(fSlow47 / fSlow49, 3.4028235e+38f) + 1.0f;
		float fSlow51 = Fz_tubular_faustpower2_f(fSlow47 + 1.0f);
		float fSlow52 = std::min<float>(fConst10 * (fSlow51 / fSlow49), 3.4028235e+38f);
		float fSlow53 = std::min<float>(4.0f * (fSlow49 / fSlow51), 3.4028235e+38f);
		float fSlow54 = 1.12f * fSlow0;
		float fSlow55 = tanhf(fConst3 / (fSlow2 * float(fSlow54 < fConst1) + 0.0001f));
		float fSlow56 = Fz_tubular_faustpower2_f(fSlow55);
		float fSlow57 = fSlow56 + (1.0f - fSlow56) * Fz_tubular_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow54)));
		float fSlow58 = std::min<float>(fSlow55 / fSlow57, 3.4028235e+38f) + 1.0f;
		float fSlow59 = Fz_tubular_faustpower2_f(fSlow55 + 1.0f);
		float fSlow60 = std::min<float>(fConst11 * (fSlow59 / fSlow57), 3.4028235e+38f);
		float fSlow61 = std::min<float>(4.0f * (fSlow57 / fSlow59), 3.4028235e+38f);
		float fSlow62 = 0.8f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = fRec0[1] + fRec1[1];
			iRec2[0] = 1103515245 * iRec2[1] + 12345;
			fVec0[0] = fSlow7;
			float fTemp0 = fSlow7 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec3[1]) ? 0.0f : fSlow10);
			fRec3[0] = fTemp1 * (1.0f - fTemp2) + fRec3[1] * fTemp2;
			float fTemp3 = fRec3[0] * (2.7939678e-10f * float(iRec2[0]) + 1.0f);
			fVec1[0] = fTemp3;
			float fTemp4 = fTemp3 + fVec1[1];
			fRec1[0] = fRec1[1] + fSlow13 * (fSlow12 * fTemp4 - (fRec0[1] + fSlow6 * fRec1[1]));
			fRec4[0] = fRec4[1] + fRec5[1];
			fRec5[0] = fRec5[1] + fSlow21 * (fSlow20 * fTemp4 - (fRec4[1] + fSlow18 * fRec5[1]));
			fRec6[0] = fRec6[1] + fRec7[1];
			fRec7[0] = fRec7[1] + fSlow29 * (fSlow28 * fTemp4 - (fRec6[1] + fSlow26 * fRec7[1]));
			fRec8[0] = fRec8[1] + fRec9[1];
			fRec9[0] = fRec9[1] + fSlow37 * (fSlow36 * fTemp4 - (fRec8[1] + fSlow34 * fRec9[1]));
			fRec10[0] = fRec10[1] + fRec11[1];
			fRec11[0] = fRec11[1] + fSlow45 * (fSlow44 * fTemp4 - (fRec10[1] + fSlow42 * fRec11[1]));
			fRec12[0] = fRec12[1] + fRec13[1];
			fRec13[0] = fRec13[1] + fSlow53 * (fSlow52 * fTemp4 - (fRec12[1] + fSlow50 * fRec13[1]));
			fRec14[0] = fRec14[1] + fRec15[1];
			fRec15[0] = fRec15[1] + fSlow61 * (fSlow60 * fTemp4 - (fRec14[1] + fSlow58 * fRec15[1]));
			output0[i0] = FAUSTFLOAT(fSlow62 * (fRec15[0] + fRec13[0] + fRec11[0] + fRec9[0] + fRec7[0] + fRec5[0] + fRec1[0]));
			fRec0[1] = fRec0[0];
			iRec2[1] = iRec2[0];
			fVec0[1] = fVec0[0];
			fRec3[1] = fRec3[0];
			fVec1[1] = fVec1[0];
			fRec1[1] = fRec1[0];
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
dsp* makeFz_tubular()    { return new Fz_tubular(); }

/* link with : "" */
static float Fz_churchbell_faustpower2_f(float value) {
	return value * value;
}
class Fz_churchbell : public dsp {
 private:
	float fRec0[2];
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	int iRec2[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fConst4;
	float fRec3[2];
	float fVec1[2];
	float fConst5;
	float fRec1[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fConst6;
	float fRec9[2];
	float fRec10[2];
	float fRec11[2];
	float fRec12[2];
	FAUSTFLOAT fHslider2;
	float fConst7;
	float fRec13[2];
	float fRec14[2];
	float fRec15[2];
	float fRec16[2];
	float fConst8;
	float fRec17[2];
	FAUSTFLOAT fHslider3;
 public:
	Fz_churchbell() {}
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
		fConst1 = 0.45f * fConst0;
		fConst2 = 3.1415927f / fConst0;
		fConst3 = 3.4538777f / fConst0;
		fConst4 = std::exp(-(1e+03f / fConst0));
		fConst5 = 4.41e+03f / fConst0;
		fConst6 = 11025.0f / fConst0;
		fConst7 = 8.82e+03f / fConst0;
		fConst8 = 5512.5f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(5.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(1.2f);
		fHslider3 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec2[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec6[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec7[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec8[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec9[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec10[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec11[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec12[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec13[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec14[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec15[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec16[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec17[l19] = 0.0f;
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
	virtual Fz_churchbell* clone() {
		return new Fz_churchbell();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Third", &fHslider2, FAUSTFLOAT(1.2f), FAUSTFLOAT(1.1f), FAUSTFLOAT(1.35f), FAUSTFLOAT(0.00025f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.4f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0136f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 4.0f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = tanhf(fConst3 / (0.1923077f * fSlow2 * float(fSlow1 < fConst1) + 0.0001f));
		float fSlow4 = Fz_churchbell_faustpower2_f(fSlow3);
		float fSlow5 = fSlow4 + (1.0f - fSlow4) * Fz_churchbell_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow1)));
		float fSlow6 = std::min<float>(fSlow3 / fSlow5, 3.4028235e+38f) + 1.0f;
		float fSlow7 = float(fButton0);
		float fSlow8 = Fz_churchbell_faustpower2_f(fSlow3 + 1.0f);
		float fSlow9 = std::min<float>(fConst5 * (fSlow8 / fSlow5), 3.4028235e+38f);
		float fSlow10 = std::min<float>(4.0f * (fSlow5 / fSlow8), 3.4028235e+38f);
		float fSlow11 = 2.67f * fSlow0;
		float fSlow12 = tanhf(fConst3 / (0.2173913f * fSlow2 * float(fSlow11 < fConst1) + 0.0001f));
		float fSlow13 = Fz_churchbell_faustpower2_f(fSlow12);
		float fSlow14 = fSlow13 + (1.0f - fSlow13) * Fz_churchbell_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow11)));
		float fSlow15 = std::min<float>(fSlow12 / fSlow14, 3.4028235e+38f) + 1.0f;
		float fSlow16 = Fz_churchbell_faustpower2_f(fSlow12 + 1.0f);
		float fSlow17 = std::min<float>(fConst5 * (fSlow16 / fSlow14), 3.4028235e+38f);
		float fSlow18 = std::min<float>(4.0f * (fSlow14 / fSlow16), 3.4028235e+38f);
		float fSlow19 = 2.5f * fSlow0;
		float fSlow20 = tanhf(fConst3 / (0.25f * fSlow2 * float(fSlow19 < fConst1) + 0.0001f));
		float fSlow21 = Fz_churchbell_faustpower2_f(fSlow20);
		float fSlow22 = fSlow21 + (1.0f - fSlow21) * Fz_churchbell_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow19)));
		float fSlow23 = std::min<float>(fSlow20 / fSlow22, 3.4028235e+38f) + 1.0f;
		float fSlow24 = Fz_churchbell_faustpower2_f(fSlow20 + 1.0f);
		float fSlow25 = std::min<float>(fConst5 * (fSlow24 / fSlow22), 3.4028235e+38f);
		float fSlow26 = std::min<float>(4.0f * (fSlow22 / fSlow24), 3.4028235e+38f);
		float fSlow27 = 2.0f * fSlow0;
		float fSlow28 = tanhf(fConst3 / (0.29411766f * fSlow2 * float(fSlow27 < fConst1) + 0.0001f));
		float fSlow29 = Fz_churchbell_faustpower2_f(fSlow28);
		float fSlow30 = fSlow29 + (1.0f - fSlow29) * Fz_churchbell_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow27)));
		float fSlow31 = std::min<float>(fSlow28 / fSlow30, 3.4028235e+38f) + 1.0f;
		float fSlow32 = Fz_churchbell_faustpower2_f(fSlow28 + 1.0f);
		float fSlow33 = std::min<float>(fConst6 * (fSlow32 / fSlow30), 3.4028235e+38f);
		float fSlow34 = std::min<float>(4.0f * (fSlow30 / fSlow32), 3.4028235e+38f);
		float fSlow35 = 1.5f * fSlow0;
		float fSlow36 = tanhf(fConst3 / (0.35714287f * fSlow2 * float(fSlow35 < fConst1) + 0.0001f));
		float fSlow37 = Fz_churchbell_faustpower2_f(fSlow36);
		float fSlow38 = fSlow37 + (1.0f - fSlow37) * Fz_churchbell_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow35)));
		float fSlow39 = std::min<float>(fSlow36 / fSlow38, 3.4028235e+38f) + 1.0f;
		float fSlow40 = Fz_churchbell_faustpower2_f(fSlow36 + 1.0f);
		float fSlow41 = std::min<float>(fConst5 * (fSlow40 / fSlow38), 3.4028235e+38f);
		float fSlow42 = std::min<float>(4.0f * (fSlow38 / fSlow40), 3.4028235e+38f);
		float fSlow43 = fSlow0 * float(fHslider2);
		float fSlow44 = tanhf(fConst3 / (0.45454547f * fSlow2 * float(fSlow43 < fConst1) + 0.0001f));
		float fSlow45 = Fz_churchbell_faustpower2_f(fSlow44);
		float fSlow46 = fSlow45 + (1.0f - fSlow45) * Fz_churchbell_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow43)));
		float fSlow47 = std::min<float>(fSlow44 / fSlow46, 3.4028235e+38f) + 1.0f;
		float fSlow48 = Fz_churchbell_faustpower2_f(fSlow44 + 1.0f);
		float fSlow49 = std::min<float>(fConst7 * (fSlow48 / fSlow46), 3.4028235e+38f);
		float fSlow50 = std::min<float>(4.0f * (fSlow46 / fSlow48), 3.4028235e+38f);
		float fSlow51 = tanhf(fConst3 / (0.625f * fSlow2 * float(fSlow0 < fConst1) + 0.0001f));
		float fSlow52 = Fz_churchbell_faustpower2_f(fSlow51);
		float fSlow53 = fSlow52 + (1.0f - fSlow52) * Fz_churchbell_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow0)));
		float fSlow54 = std::min<float>(fSlow51 / fSlow53, 3.4028235e+38f) + 1.0f;
		float fSlow55 = Fz_churchbell_faustpower2_f(fSlow51 + 1.0f);
		float fSlow56 = std::min<float>(fConst7 * (fSlow55 / fSlow53), 3.4028235e+38f);
		float fSlow57 = std::min<float>(4.0f * (fSlow53 / fSlow55), 3.4028235e+38f);
		float fSlow58 = 0.5f * fSlow0;
		float fSlow59 = tanhf(fConst3 / (fSlow2 * float(fSlow58 < fConst1) + 0.0001f));
		float fSlow60 = Fz_churchbell_faustpower2_f(fSlow59);
		float fSlow61 = fSlow60 + (1.0f - fSlow60) * Fz_churchbell_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow58)));
		float fSlow62 = std::min<float>(fSlow59 / fSlow61, 3.4028235e+38f) + 1.0f;
		float fSlow63 = Fz_churchbell_faustpower2_f(fSlow59 + 1.0f);
		float fSlow64 = std::min<float>(fConst8 * (fSlow63 / fSlow61), 3.4028235e+38f);
		float fSlow65 = std::min<float>(4.0f * (fSlow61 / fSlow63), 3.4028235e+38f);
		float fSlow66 = 0.75f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = fRec0[1] + fRec1[1];
			iRec2[0] = 1103515245 * iRec2[1] + 12345;
			fVec0[0] = fSlow7;
			float fTemp0 = fSlow7 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec3[1]) ? 0.0f : fConst4);
			fRec3[0] = fTemp1 * (1.0f - fTemp2) + fRec3[1] * fTemp2;
			float fTemp3 = fRec3[0] * (2.7939678e-10f * float(iRec2[0]) + 1.0f);
			fVec1[0] = fTemp3;
			float fTemp4 = fTemp3 + fVec1[1];
			fRec1[0] = fRec1[1] + fSlow10 * (fSlow9 * fTemp4 - (fRec0[1] + fSlow6 * fRec1[1]));
			fRec4[0] = fRec4[1] + fRec5[1];
			fRec5[0] = fRec5[1] + fSlow18 * (fSlow17 * fTemp4 - (fRec4[1] + fSlow15 * fRec5[1]));
			fRec6[0] = fRec6[1] + fRec7[1];
			fRec7[0] = fRec7[1] + fSlow26 * (fSlow25 * fTemp4 - (fRec6[1] + fSlow23 * fRec7[1]));
			fRec8[0] = fRec8[1] + fRec9[1];
			fRec9[0] = fRec9[1] + fSlow34 * (fSlow33 * fTemp4 - (fRec8[1] + fSlow31 * fRec9[1]));
			fRec10[0] = fRec10[1] + fRec11[1];
			fRec11[0] = fRec11[1] + fSlow42 * (fSlow41 * fTemp4 - (fRec10[1] + fSlow39 * fRec11[1]));
			fRec12[0] = fRec12[1] + fRec13[1];
			fRec13[0] = fRec13[1] + fSlow50 * (fSlow49 * fTemp4 - (fRec12[1] + fSlow47 * fRec13[1]));
			fRec14[0] = fRec14[1] + fRec15[1];
			fRec15[0] = fRec15[1] + fSlow57 * (fSlow56 * fTemp4 - (fRec14[1] + fSlow54 * fRec15[1]));
			fRec16[0] = fRec16[1] + fRec17[1];
			fRec17[0] = fRec17[1] + fSlow65 * (fSlow64 * fTemp4 - (fRec16[1] + fSlow62 * fRec17[1]));
			output0[i0] = FAUSTFLOAT(fSlow66 * (fRec17[0] + fRec15[0] + fRec13[0] + fRec11[0] + fRec9[0] + fRec7[0] + fRec5[0] + fRec1[0]));
			fRec0[1] = fRec0[0];
			iRec2[1] = iRec2[0];
			fVec0[1] = fVec0[0];
			fRec3[1] = fRec3[0];
			fVec1[1] = fVec1[0];
			fRec1[1] = fRec1[0];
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
		}
	}
};
dsp* makeFz_churchbell()    { return new Fz_churchbell(); }

class Fz_fmbellSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFz_fmbellSIG0() {
		return 0;
	}
	int getNumOutputsFz_fmbellSIG0() {
		return 1;
	}
	void instanceInitFz_fmbellSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFz_fmbellSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fz_fmbellSIG0* newFz_fmbellSIG0() { return (Fz_fmbellSIG0*)new Fz_fmbellSIG0(); }
static void deleteFz_fmbellSIG0(Fz_fmbellSIG0* dsp) { delete dsp; }
static float ftbl0Fz_fmbellSIG0[65536];
class Fz_fmbell : public dsp {
 private:
	int iVec1[2];
	int fSampleRate;
	int iConst4;
	int iConst5;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst6;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fButton0;
	float fVec2[2];
	FAUSTFLOAT fHslider2;
	float fRec5[2];
	FAUSTFLOAT fHslider3;
	int iRec6[2];
	int iRec7[2];
	float fRec8[2];
	FAUSTFLOAT fHslider4;
 public:
	Fz_fmbell() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fz_fmbellSIG0* sig0 = newFz_fmbellSIG0();
		sig0->instanceInitFz_fmbellSIG0(sample_rate);
		sig0->fillFz_fmbellSIG0(65536, ftbl0Fz_fmbellSIG0);
		deleteFz_fmbellSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = 3.0f / fConst0;
		float fConst2 = 1.0737418e+09f * (fConst1 - std::rint(fConst1));
		float fConst3 = std::floor(fConst2);
		iConst4 = int(16777216.0f * (fConst2 - fConst3));
		iConst5 = int(fConst3);
		fConst6 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(1.4f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(2.5f);
		fHslider3 = FAUSTFLOAT(1.1f);
		fHslider4 = FAUSTFLOAT(0.8f);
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
			iRec3[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec4[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec5[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec6[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec7[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec8[l11] = 0.0f;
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
	virtual Fz_fmbell* clone() {
		return new Fz_fmbell();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Ratio", &fHslider1, FAUSTFLOAT(1.4f), FAUSTFLOAT(0.5f), FAUSTFLOAT(7.0f), FAUSTFLOAT(0.0065f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Metal", &fHslider3, FAUSTFLOAT(1.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(2.5f), FAUSTFLOAT(0.2f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0098f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst6 * float(fHslider1) * fSlow0;
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = float(fButton0);
		float fSlow7 = float(fHslider2);
		float fSlow8 = 0.6f * fSlow7;
		int iSlow9 = std::fabs(fSlow8) < 1.1920929e-07f;
		float fSlow10 = ((iSlow9) ? 0.0f : std::exp(-(fConst6 / ((iSlow9) ? 1.0f : fSlow8))));
		float fSlow11 = float(fHslider3);
		float fSlow12 = fConst6 * fSlow0;
		float fSlow13 = 1.0737418e+09f * (fSlow12 - std::rint(fSlow12));
		float fSlow14 = std::floor(fSlow13);
		int iSlow15 = int(16777216.0f * (fSlow13 - fSlow14));
		int iSlow16 = int(fSlow14);
		int iSlow17 = std::fabs(fSlow7) < 1.1920929e-07f;
		float fSlow18 = ((iSlow17) ? 0.0f : std::exp(-(fConst6 / ((iSlow17) ? 1.0f : fSlow7))));
		float fSlow19 = 0.7f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iConst4 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iConst5 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = iSlow4 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow5 + iRec3[1] + (iTemp2 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp2 & 16777215);
			float fTemp3 = 5.9604645e-08f * float(iRec3[0] >> 6);
			fVec2[0] = fSlow6;
			float fTemp4 = fSlow6 - fVec2[1];
			float fTemp5 = fTemp4 * float(fTemp4 > 0.0f);
			float fTemp6 = ((fTemp5 > fRec5[1]) ? 0.0f : fSlow10);
			fRec5[0] = fTemp5 * (1.0f - fTemp6) + fRec5[1] * fTemp6;
			int iTemp7 = iSlow15 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow16 + iRec6[1] + (iTemp7 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp7 & 16777215);
			float fTemp8 = 5.9604645e-08f * float(iRec6[0] >> 6) + fSlow11 * fRec5[0] * std::sin(6.2831855f * (fTemp3 - std::floor(fTemp3)));
			float fTemp9 = ((fTemp5 > fRec8[1]) ? 0.0f : fSlow18);
			fRec8[0] = fTemp5 * (1.0f - fTemp9) + fRec8[1] * fTemp9;
			output0[i0] = FAUSTFLOAT(fSlow19 * fRec8[0] * std::sin(6.2831855f * (fTemp8 - std::floor(fTemp8))) * (0.1f * ftbl0Fz_fmbellSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))] + 1.0f));
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec2[1] = fVec2[0];
			fRec5[1] = fRec5[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fRec8[1] = fRec8[0];
		}
	}
};
dsp* makeFz_fmbell()    { return new Fz_fmbell(); }

/* link with : "" */
class Fz_vibesSIG0 {
  private:
	int iVec2[2];
	int iRec2[2];
  public:
	int getNumInputsFz_vibesSIG0() {
		return 0;
	}
	int getNumOutputsFz_vibesSIG0() {
		return 1;
	}
	void instanceInitFz_vibesSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
		}
	}
	void fillFz_vibesSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec2[0] = (iVec2[1] + iRec2[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec2[0]));
			iVec2[1] = iVec2[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fz_vibesSIG0* newFz_vibesSIG0() { return (Fz_vibesSIG0*)new Fz_vibesSIG0(); }
static void deleteFz_vibesSIG0(Fz_vibesSIG0* dsp) { delete dsp; }
static float ftbl0Fz_vibesSIG0[65536];
static float Fz_vibes_faustpower2_f(float value) {
	return value * value;
}
class Fz_vibes : public dsp {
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
	float fRec5[2];
	float fConst3;
	FAUSTFLOAT fHslider3;
	float fConst4;
	FAUSTFLOAT fHslider4;
	float fConst5;
	int iRec7[2];
	FAUSTFLOAT fHslider5;
	float fRec8[2];
	float fVec3[2];
	float fConst6;
	float fRec6[2];
	float fRec9[2];
	float fConst7;
	float fRec10[2];
	float fRec11[2];
	float fConst8;
	float fRec12[2];
	float fRec13[2];
	float fConst9;
	float fRec14[2];
	FAUSTFLOAT fHslider6;
 public:
	Fz_vibes() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fz_vibesSIG0* sig0 = newFz_vibesSIG0();
		sig0->instanceInitFz_vibesSIG0(sample_rate);
		sig0->fillFz_vibesSIG0(65536, ftbl0Fz_vibesSIG0);
		deleteFz_vibesSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
		fConst2 = 1.0f / fConst0;
		fConst3 = 0.45f * fConst0;
		fConst4 = 3.1415927f / fConst0;
		fConst5 = 3.4538777f / fConst0;
		fConst6 = 1575.0f / fConst0;
		fConst7 = 2205.0f / fConst0;
		fConst8 = 3675.0f / fConst0;
		fConst9 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.2f);
		fHslider1 = FAUSTFLOAT(5.0f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(3.0f);
		fHslider5 = FAUSTFLOAT(0.3f);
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
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec3[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec4[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec5[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec7[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec8[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec3[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec9[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec10[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec11[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec12[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec13[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec14[l18] = 0.0f;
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
	virtual Fz_vibes* clone() {
		return new Fz_vibes();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider5, "1", "");
		ui_interface->addHorizontalSlider("Hardness", &fHslider5, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider4, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0088f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Fan", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Motor", &fHslider1, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0085f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Pedal", &fHslider0, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.05f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00595f));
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
		float fSlow4 = fConst2 * float(fHslider1);
		float fSlow5 = 1.0737418e+09f * (fSlow4 - std::rint(fSlow4));
		float fSlow6 = std::floor(fSlow5);
		int iSlow7 = int(16777216.0f * (fSlow5 - fSlow6));
		int iSlow8 = int(fSlow6);
		float fSlow9 = 0.5f * float(fHslider2);
		float fSlow10 = float(fHslider3);
		float fSlow11 = 18.4f * fSlow10;
		float fSlow12 = float(fHslider4);
		float fSlow13 = tanhf(fConst5 / (0.14285715f * fSlow12 * float(fSlow11 < fConst3) + 0.0001f));
		float fSlow14 = Fz_vibes_faustpower2_f(fSlow13);
		float fSlow15 = fSlow14 + (1.0f - fSlow14) * Fz_vibes_faustpower2_f(std::sin(fConst4 * std::min<float>(fConst3, fSlow11)));
		float fSlow16 = std::min<float>(fSlow13 / fSlow15, 3.4028235e+38f) + 1.0f;
		float fSlow17 = 0.003f * (1.0f - float(fHslider5)) + 0.0004f;
		int iSlow18 = std::fabs(fSlow17) < 1.1920929e-07f;
		float fSlow19 = ((iSlow18) ? 0.0f : std::exp(-(fConst2 / ((iSlow18) ? 1.0f : fSlow17))));
		float fSlow20 = Fz_vibes_faustpower2_f(fSlow13 + 1.0f);
		float fSlow21 = std::min<float>(fConst6 * (fSlow20 / fSlow15), 3.4028235e+38f);
		float fSlow22 = std::min<float>(4.0f * (fSlow15 / fSlow20), 3.4028235e+38f);
		float fSlow23 = 10.7f * fSlow10;
		float fSlow24 = tanhf(fConst5 / (0.2f * fSlow12 * float(fSlow23 < fConst3) + 0.0001f));
		float fSlow25 = Fz_vibes_faustpower2_f(fSlow24);
		float fSlow26 = fSlow25 + (1.0f - fSlow25) * Fz_vibes_faustpower2_f(std::sin(fConst4 * std::min<float>(fConst3, fSlow23)));
		float fSlow27 = std::min<float>(fSlow24 / fSlow26, 3.4028235e+38f) + 1.0f;
		float fSlow28 = Fz_vibes_faustpower2_f(fSlow24 + 1.0f);
		float fSlow29 = std::min<float>(fConst7 * (fSlow28 / fSlow26), 3.4028235e+38f);
		float fSlow30 = std::min<float>(4.0f * (fSlow26 / fSlow28), 3.4028235e+38f);
		float fSlow31 = 3.98f * fSlow10;
		float fSlow32 = tanhf(fConst5 / (0.33333334f * fSlow12 * float(fSlow31 < fConst3) + 0.0001f));
		float fSlow33 = Fz_vibes_faustpower2_f(fSlow32);
		float fSlow34 = fSlow33 + (1.0f - fSlow33) * Fz_vibes_faustpower2_f(std::sin(fConst4 * std::min<float>(fConst3, fSlow31)));
		float fSlow35 = std::min<float>(fSlow32 / fSlow34, 3.4028235e+38f) + 1.0f;
		float fSlow36 = Fz_vibes_faustpower2_f(fSlow32 + 1.0f);
		float fSlow37 = std::min<float>(fConst8 * (fSlow36 / fSlow34), 3.4028235e+38f);
		float fSlow38 = std::min<float>(4.0f * (fSlow34 / fSlow36), 3.4028235e+38f);
		float fSlow39 = tanhf(fConst5 / (fSlow12 * float(fSlow10 < fConst3) + 0.0001f));
		float fSlow40 = Fz_vibes_faustpower2_f(fSlow39);
		float fSlow41 = fSlow40 + (1.0f - fSlow40) * Fz_vibes_faustpower2_f(std::sin(fConst4 * std::min<float>(fConst3, fSlow10)));
		float fSlow42 = std::min<float>(fSlow39 / fSlow41, 3.4028235e+38f) + 1.0f;
		float fSlow43 = Fz_vibes_faustpower2_f(fSlow39 + 1.0f);
		float fSlow44 = std::min<float>(fConst9 * (fSlow43 / fSlow41), 3.4028235e+38f);
		float fSlow45 = std::min<float>(4.0f * (fSlow41 / fSlow43), 3.4028235e+38f);
		float fSlow46 = 1.5f * float(fHslider6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow7 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow8 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			fRec5[0] = fRec5[1] + fRec6[1];
			iRec7[0] = 1103515245 * iRec7[1] + 12345;
			float fTemp2 = fSlow0 - fVec1[1];
			float fTemp3 = fTemp2 * float(fTemp2 > 0.0f);
			float fTemp4 = ((fTemp3 > fRec8[1]) ? 0.0f : fSlow19);
			fRec8[0] = fTemp3 * (1.0f - fTemp4) + fRec8[1] * fTemp4;
			float fTemp5 = fRec8[0] * (2.7939678e-10f * float(iRec7[0]) + 1.0f);
			fVec3[0] = fTemp5;
			float fTemp6 = fTemp5 + fVec3[1];
			fRec6[0] = fRec6[1] + fSlow22 * (fSlow21 * fTemp6 - (fRec5[1] + fSlow16 * fRec6[1]));
			fRec9[0] = fRec9[1] + fRec10[1];
			fRec10[0] = fRec10[1] + fSlow30 * (fSlow29 * fTemp6 - (fRec9[1] + fSlow27 * fRec10[1]));
			fRec11[0] = fRec11[1] + fRec12[1];
			fRec12[0] = fRec12[1] + fSlow38 * (fSlow37 * fTemp6 - (fRec11[1] + fSlow35 * fRec12[1]));
			fRec13[0] = fRec13[1] + fRec14[1];
			fRec14[0] = fRec14[1] + fSlow45 * (fSlow44 * fTemp6 - (fRec13[1] + fSlow42 * fRec14[1]));
			output0[i0] = FAUSTFLOAT(fSlow46 * (fRec14[0] + fRec12[0] + fRec10[0] + fRec6[0]) * (1.0f - fSlow9 * (ftbl0Fz_vibesSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))] + 1.0f)) * std::max<float>(0.0f, std::min<float>(fConst1 * fRec1[0], 1.0f) - fSlow2 * float(iRec0[0])));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fRec5[1] = fRec5[0];
			iRec7[1] = iRec7[0];
			fRec8[1] = fRec8[0];
			fVec3[1] = fVec3[0];
			fRec6[1] = fRec6[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
		}
	}
};
dsp* makeFz_vibes()    { return new Fz_vibes(); }

/* link with : "" */
static float Fz_marimba_faustpower2_f(float value) {
	return value * value;
}
class Fz_marimba : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec3[2];
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	int iRec5[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	FAUSTFLOAT fHslider2;
	float fConst4;
	float fRec6[2];
	float fVec1[2];
	float fConst5;
	float fRec4[2];
	float fRec7[2];
	float fConst6;
	float fRec8[2];
	float fRec9[2];
	float fConst7;
	float fRec10[2];
	float fRec11[2];
	float fConst8;
	float fRec12[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
 public:
	Fz_marimba() {}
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
		fConst2 = 0.45f * fConst0;
		fConst3 = 3.4538777f / fConst0;
		fConst4 = 1.0f / fConst0;
		fConst5 = 2120.1924f / fConst0;
		fConst6 = 2901.3157f / fConst0;
		fConst7 = 4593.75f / fConst0;
		fConst8 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.55f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.35f);
		fHslider3 = FAUSTFLOAT(0.8f);
		fHslider4 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec5[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec6[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec7[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec8[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec9[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec10[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec11[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec12[l11] = 0.0f;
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
	virtual Fz_marimba* clone() {
		return new Fz_marimba();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Hardness", &fHslider2, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.05f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00295f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Pipe", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow0, 1.5676547f)));
		float fSlow2 = -0.071428575f - fSlow1;
		float fSlow3 = 16.3f * fSlow0;
		float fSlow4 = float(fHslider1);
		float fSlow5 = tanhf(fConst3 / (0.11764706f * fSlow4 * float(fSlow3 < fConst2) + 0.0001f));
		float fSlow6 = Fz_marimba_faustpower2_f(fSlow5);
		float fSlow7 = fSlow6 + (1.0f - fSlow6) * Fz_marimba_faustpower2_f(std::sin(fConst1 * std::min<float>(fConst2, fSlow3)));
		float fSlow8 = std::min<float>(fSlow5 / fSlow7, 3.4028235e+38f) + 1.0f;
		float fSlow9 = float(fButton0);
		float fSlow10 = 0.003f * (1.0f - float(fHslider2)) + 0.0004f;
		int iSlow11 = std::fabs(fSlow10) < 1.1920929e-07f;
		float fSlow12 = ((iSlow11) ? 0.0f : std::exp(-(fConst4 / ((iSlow11) ? 1.0f : fSlow10))));
		float fSlow13 = Fz_marimba_faustpower2_f(fSlow5 + 1.0f);
		float fSlow14 = std::min<float>(fConst5 * (fSlow13 / fSlow7), 3.4028235e+38f);
		float fSlow15 = std::min<float>(4.0f * (fSlow7 / fSlow13), 3.4028235e+38f);
		float fSlow16 = 9.2f * fSlow0;
		float fSlow17 = tanhf(fConst3 / (0.16666667f * fSlow4 * float(fSlow16 < fConst2) + 0.0001f));
		float fSlow18 = Fz_marimba_faustpower2_f(fSlow17);
		float fSlow19 = fSlow18 + (1.0f - fSlow18) * Fz_marimba_faustpower2_f(std::sin(fConst1 * std::min<float>(fConst2, fSlow16)));
		float fSlow20 = std::min<float>(fSlow17 / fSlow19, 3.4028235e+38f) + 1.0f;
		float fSlow21 = Fz_marimba_faustpower2_f(fSlow17 + 1.0f);
		float fSlow22 = std::min<float>(fConst6 * (fSlow21 / fSlow19), 3.4028235e+38f);
		float fSlow23 = std::min<float>(4.0f * (fSlow19 / fSlow21), 3.4028235e+38f);
		float fSlow24 = 3.93f * fSlow0;
		float fSlow25 = tanhf(fConst3 / (0.2857143f * fSlow4 * float(fSlow24 < fConst2) + 0.0001f));
		float fSlow26 = Fz_marimba_faustpower2_f(fSlow25);
		float fSlow27 = fSlow26 + (1.0f - fSlow26) * Fz_marimba_faustpower2_f(std::sin(fConst1 * std::min<float>(fConst2, fSlow24)));
		float fSlow28 = std::min<float>(fSlow25 / fSlow27, 3.4028235e+38f) + 1.0f;
		float fSlow29 = Fz_marimba_faustpower2_f(fSlow25 + 1.0f);
		float fSlow30 = std::min<float>(fConst7 * (fSlow29 / fSlow27), 3.4028235e+38f);
		float fSlow31 = std::min<float>(4.0f * (fSlow27 / fSlow29), 3.4028235e+38f);
		float fSlow32 = tanhf(fConst3 / (fSlow4 * float(fSlow0 < fConst2) + 0.0001f));
		float fSlow33 = Fz_marimba_faustpower2_f(fSlow32);
		float fSlow34 = fSlow33 + (1.0f - fSlow33) * Fz_marimba_faustpower2_f(std::sin(fConst1 * std::min<float>(fConst2, fSlow0)));
		float fSlow35 = std::min<float>(fSlow32 / fSlow34, 3.4028235e+38f) + 1.0f;
		float fSlow36 = Fz_marimba_faustpower2_f(fSlow32 + 1.0f);
		float fSlow37 = std::min<float>(fConst8 * (fSlow36 / fSlow34), 3.4028235e+38f);
		float fSlow38 = std::min<float>(4.0f * (fSlow34 / fSlow36), 3.4028235e+38f);
		float fSlow39 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 * (fSlow1 + 0.071428575f) + 1.0f));
		float fSlow40 = float(fHslider3);
		float fSlow41 = 1.4f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec3[0] = fRec3[1] + fRec4[1];
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			fVec0[0] = fSlow9;
			float fTemp0 = fSlow9 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec6[1]) ? 0.0f : fSlow12);
			fRec6[0] = fTemp1 * (1.0f - fTemp2) + fRec6[1] * fTemp2;
			float fTemp3 = fRec6[0] * (2.7939678e-10f * float(iRec5[0]) + 1.0f);
			fVec1[0] = fTemp3;
			float fTemp4 = fTemp3 + fVec1[1];
			fRec4[0] = fRec4[1] + fSlow15 * (fSlow14 * fTemp4 - (fRec3[1] + fSlow8 * fRec4[1]));
			fRec7[0] = fRec7[1] + fRec8[1];
			fRec8[0] = fRec8[1] + fSlow23 * (fSlow22 * fTemp4 - (fRec7[1] + fSlow20 * fRec8[1]));
			fRec9[0] = fRec9[1] + fRec10[1];
			fRec10[0] = fRec10[1] + fSlow31 * (fSlow30 * fTemp4 - (fRec9[1] + fSlow28 * fRec10[1]));
			fRec11[0] = fRec11[1] + fRec12[1];
			fRec12[0] = fRec12[1] + fSlow38 * (fSlow37 * fTemp4 - (fRec11[1] + fSlow35 * fRec12[1]));
			float fTemp5 = fRec12[0] + fRec10[0] + fRec8[0] + fRec4[0];
			float fTemp6 = fRec0[1] + fSlow39 * (fTemp5 + fSlow2 * fRec0[1] - fRec1[1]);
			fRec0[0] = 2.0f * fTemp6 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow1 * fTemp6) - fRec1[1];
			float fRec2 = fSlow40 * fTemp6;
			output0[i0] = FAUSTFLOAT(fSlow41 * (fTemp5 + fRec2));
			fRec3[1] = fRec3[0];
			iRec5[1] = iRec5[0];
			fVec0[1] = fVec0[0];
			fRec6[1] = fRec6[0];
			fVec1[1] = fVec1[0];
			fRec4[1] = fRec4[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFz_marimba()    { return new Fz_marimba(); }
