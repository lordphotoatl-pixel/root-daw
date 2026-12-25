// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

class Fda_pump2 : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int iVec0[2];
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	int iRec0[2];
	int iRec1[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fVec1[2];
	float fRec2[2];
 public:
	Fda_pump2() {}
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
		fHslider0 = FAUSTFLOAT(0.12f);
		fHslider1 = FAUSTFLOAT(2.1f);
		fHslider2 = FAUSTFLOAT(0.4f);
		fHslider3 = FAUSTFLOAT(0.85f);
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
	virtual Fda_pump2* clone() {
		return new Fda_pump2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider3, FAUSTFLOAT(0.85f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Hold", &fHslider0, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0006f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Recover", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.00085f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Beats", &fHslider1, FAUSTFLOAT(2.1f), FAUSTFLOAT(0.5f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0055f));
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
		float fSlow6 = 1.0f / float(fHslider2);
		float fSlow7 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow5 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec0[0] >> 6);
			float fTemp3 = std::max<float>(0.0f, 1.0f - fSlow7 * (float(fTemp2 < fSlow0) + float(fTemp2 >= fSlow0) * std::max<float>(0.0f, 1.0f - fSlow6 * (fTemp2 - fSlow0))));
			fVec1[0] = fTemp3;
			fRec2[0] = 0.98f * (fRec2[1] + std::min<float>(3.4028235e+38f, fVec1[1] - fTemp3));
			float fTemp4 = fRec2[0] + fTemp3;
			output0[i0] = FAUSTFLOAT(float(input0[i0]) * fTemp4);
			output1[i0] = FAUSTFLOAT(float(input1[i0]) * fTemp4);
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFda_pump2()    { return new Fda_pump2(); }

static float Fda_riser_faustpower2_f(float value) {
	return value * value;
}
class Fda_riser : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	float fRec4[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	int IOTA0;
	float fConst3;
	float fConst4;
	float fRec6[2];
	float fVec1[131072];
	float fRec5[131072];
	float fConst5;
	float fRec8[2];
	float fConst6;
	float fRec0[2];
	float fRec1[2];
	float fConst7;
	float fConst8;
	float fRec9[2];
	int iRec13[2];
	float fRec10[2];
	float fRec11[2];
	FAUSTFLOAT fHslider1;
	float fRec20[2];
	float fVec2[131072];
	float fRec19[131072];
	float fRec15[2];
	float fRec16[2];
	float fRec22[2];
	float fRec23[2];
	float fRec24[2];
 public:
	Fda_riser() {}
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
		float fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(1256.6371f / fConst0, 1.5676547f)));
		fConst3 = std::min<float>(3.4028235e+38f, 1.0f / (fConst2 + 1.0f));
		fConst4 = 2.0f * fConst2 * fConst3;
		fConst5 = float(int(0.06f * fConst0));
		fConst6 = 1.0f / float(int(0.03f * fConst0));
		fConst7 = std::exp(-(1.6666666f / fConst0));
		fConst8 = std::exp(-(1e+02f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec4[l1] = 0.0f;
		}
		IOTA0 = 0;
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec6[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 131072; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec8[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec1[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec9[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec13[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec10[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec11[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec20[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 131072; l13 = l13 + 1) {
			fVec2[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 131072; l14 = l14 + 1) {
			fRec19[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec15[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec16[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec22[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec23[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec24[l19] = 0.0f;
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
	virtual Fda_riser* clone() {
		return new Fda_riser();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Noise", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Build", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
			fVec0[0] = fSlow0;
			fRec4[0] = 0.9995f * (std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0) + fRec4[1]);
			float fTemp0 = fSlow0 + fRec4[0];
			float fTemp1 = Fda_riser_faustpower2_f(fTemp0);
			float fTemp2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * (1.5e+03f * fTemp1 + 3e+01f), 1.5676547f)));
			float fTemp3 = fTemp2 + 1.4142135f;
			float fTemp4 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp2 * fTemp3 + 1.0f));
			float fTemp5 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.2f * (1.0f - fRec4[0] - fSlow0) + 0.06f), 1.31e+05f));
			int iTemp6 = int(std::min<float>(131073.0f, fTemp5));
			int iTemp7 = std::min<int>(131073, std::max<int>(0, iTemp6 + 1));
			int iTemp8 = iTemp7 + 1;
			float fTemp9 = std::floor(fTemp5);
			float fTemp10 = fTemp5 - fTemp9;
			float fTemp11 = fTemp9 + (1.0f - fTemp5);
			int iTemp12 = std::min<int>(131073, std::max<int>(0, iTemp6));
			int iTemp13 = iTemp12 + 1;
			float fTemp14 = fRec5[(IOTA0 - iTemp13) & 131071] * fTemp11 + fTemp10 * fRec5[(IOTA0 - iTemp8) & 131071] - fRec6[1];
			fRec6[0] = fRec6[1] + fConst4 * fTemp14;
			float fRec7 = fConst3 * fTemp14;
			float fTemp15 = float(input0[i0]);
			fVec1[IOTA0 & 131071] = fTemp15;
			fRec5[IOTA0 & 131071] = fTemp15 + 0.9f * fTemp0 * fRec7;
			float fTemp16 = fTemp10 * fRec5[(IOTA0 - iTemp7) & 131071];
			float fTemp17 = fTemp11 * fRec5[(IOTA0 - iTemp12) & 131071];
			fRec8[0] = std::fmod(fConst5 + fRec8[1] + (1.0f - std::pow(2.0f, fTemp0)), fConst5);
			float fTemp18 = std::min<float>(fConst6 * fRec8[0], 1.0f);
			float fTemp19 = 1.0f - fTemp18;
			float fTemp20 = std::max<float>(0.0f, fConst5 + fRec8[0]);
			int iTemp21 = int(std::min<float>(65537.0f, fTemp20));
			int iTemp22 = std::min<int>(65537, std::max<int>(0, iTemp21 + 1));
			float fTemp23 = std::floor(fTemp20);
			float fTemp24 = fTemp20 - fTemp23;
			float fTemp25 = fTemp23 + (1.0f - fTemp20);
			int iTemp26 = std::min<int>(65537, std::max<int>(0, iTemp21));
			float fTemp27 = std::max<float>(0.0f, fRec8[0]);
			int iTemp28 = int(std::min<float>(65537.0f, fTemp27));
			int iTemp29 = std::min<int>(65537, std::max<int>(0, iTemp28 + 1));
			float fTemp30 = std::floor(fTemp27);
			float fTemp31 = fTemp27 - fTemp30;
			float fTemp32 = fTemp30 + (1.0f - fTemp27);
			int iTemp33 = std::min<int>(65537, std::max<int>(0, iTemp28));
			float fTemp34 = (fVec1[(IOTA0 - iTemp33) & 131071] * fTemp32 + fTemp31 * fVec1[(IOTA0 - iTemp29) & 131071]) * fTemp18 + (fVec1[(IOTA0 - iTemp26) & 131071] * fTemp25 + fTemp24 * fVec1[(IOTA0 - iTemp22) & 131071]) * fTemp19;
			float fTemp35 = 1.0f - 0.5f * fTemp0;
			float fTemp36 = fTemp15 * fTemp35;
			float fTemp37 = fTemp36 + fTemp0 * (fTemp34 + fTemp17 + fTemp16);
			float fTemp38 = fTemp2 * (fTemp37 - (fTemp3 * fRec0[1] + fRec1[1])) * fTemp4;
			fRec0[0] = fRec0[1] + 2.0f * fTemp38;
			float fTemp39 = fRec0[1] + fTemp38;
			float fTemp40 = fTemp2 * fTemp39;
			fRec1[0] = fRec1[1] + 2.0f * fTemp40;
			float fRec2 = fTemp39;
			float fRec3 = fRec1[1] + fTemp40;
			float fTemp41 = fRec3 + 1.4142135f * fRec2;
			float fTemp42 = std::fabs(fTemp37 - fTemp41);
			float fTemp43 = ((fTemp42 > fRec9[1]) ? fConst8 : fConst7);
			fRec9[0] = fTemp42 * (1.0f - fTemp43) + fRec9[1] * fTemp43;
			float fTemp44 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * (9e+03f * fTemp1 + 3e+02f), 1.5676547f)));
			float fTemp45 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp44 * (fTemp44 + 0.33333334f) + 1.0f));
			float fTemp46 = -0.33333334f - fTemp44;
			int iTemp47 = 1103515245 * (iRec13[1] + 12345);
			iRec13[0] = 1103515245 * (iTemp47 + 12345);
			int iRec14 = iTemp47;
			float fTemp48 = fRec10[1] + fTemp44 * (4.656613e-10f * float(iRec13[0]) + fRec10[1] * fTemp46 - fRec11[1]) * fTemp45;
			fRec10[0] = 2.0f * fTemp48 - fRec10[1];
			fRec11[0] = 2.0f * (fRec11[1] + fTemp44 * fTemp48) - fRec11[1];
			float fRec12 = fTemp48;
			output0[i0] = FAUSTFLOAT(fTemp36 + fTemp0 * (fSlow1 * fTemp0 * fRec12 * std::min<float>(1.0f, 2e+01f * fRec9[0]) + fTemp16 + fTemp34 + fTemp17) - fTemp41);
			float fTemp49 = fTemp11 * fRec19[(IOTA0 - iTemp13) & 131071] + fTemp10 * fRec19[(IOTA0 - iTemp8) & 131071] - fRec20[1];
			fRec20[0] = fRec20[1] + fConst4 * fTemp49;
			float fRec21 = fConst3 * fTemp49;
			float fTemp50 = float(input1[i0]);
			fVec2[IOTA0 & 131071] = fTemp50;
			fRec19[IOTA0 & 131071] = fTemp50 + 0.9f * fTemp0 * fRec21;
			float fTemp51 = fTemp10 * fRec19[(IOTA0 - iTemp7) & 131071];
			float fTemp52 = fTemp11 * fRec19[(IOTA0 - iTemp12) & 131071];
			float fTemp53 = fTemp18 * (fVec2[(IOTA0 - iTemp33) & 131071] * fTemp32 + fTemp31 * fVec2[(IOTA0 - iTemp29) & 131071]) + fTemp19 * (fTemp25 * fVec2[(IOTA0 - iTemp26) & 131071] + fTemp24 * fVec2[(IOTA0 - iTemp22) & 131071]);
			float fTemp54 = fTemp50 * fTemp35;
			float fTemp55 = fTemp54 + fTemp0 * (fTemp53 + fTemp52 + fTemp51);
			float fTemp56 = fTemp2 * fTemp4 * (fTemp55 - (fTemp3 * fRec15[1] + fRec16[1]));
			fRec15[0] = fRec15[1] + 2.0f * fTemp56;
			float fTemp57 = fRec15[1] + fTemp56;
			float fTemp58 = fTemp2 * fTemp57;
			fRec16[0] = fRec16[1] + 2.0f * fTemp58;
			float fRec17 = fTemp57;
			float fRec18 = fRec16[1] + fTemp58;
			float fTemp59 = fRec18 + 1.4142135f * fRec17;
			float fTemp60 = std::fabs(fTemp55 - fTemp59);
			float fTemp61 = ((fTemp60 > fRec22[1]) ? fConst8 : fConst7);
			fRec22[0] = fTemp60 * (1.0f - fTemp61) + fRec22[1] * fTemp61;
			float fTemp62 = fRec23[1] + fTemp44 * fTemp45 * (4.656613e-10f * float(iRec14) + fTemp46 * fRec23[1] - fRec24[1]);
			fRec23[0] = 2.0f * fTemp62 - fRec23[1];
			fRec24[0] = 2.0f * (fRec24[1] + fTemp44 * fTemp62) - fRec24[1];
			float fRec25 = fTemp62;
			output1[i0] = FAUSTFLOAT(fTemp54 + fTemp0 * (fSlow1 * fTemp0 * fRec25 * std::min<float>(1.0f, 2e+01f * fRec22[0]) + fTemp51 + fTemp53 + fTemp52) - fTemp59);
			fVec0[1] = fVec0[0];
			fRec4[1] = fRec4[0];
			IOTA0 = IOTA0 + 1;
			fRec6[1] = fRec6[0];
			fRec8[1] = fRec8[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec9[1] = fRec9[0];
			iRec13[1] = iRec13[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec20[1] = fRec20[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
		}
	}
};
dsp* makeFda_riser()    { return new Fda_riser(); }

class Fda_trance : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int iVec0[2];
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	int iRec0[2];
	int iRec1[2];
	FAUSTFLOAT fHslider2;
	int iVec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider3;
 public:
	Fda_trance() {}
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
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(3.0f);
		fHslider3 = FAUSTFLOAT(1.0f);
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
			iVec1[l3] = 0;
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
	virtual Fda_trance* clone() {
		return new Fda_trance();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider3, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Skip", &fHslider2, FAUSTFLOAT(3.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Length", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0009f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Bars", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0019f));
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
		float fSlow7 = fSlow6 + -1.0f;
		float fSlow8 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow5 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 9.536743e-07f * float(iRec0[0] >> 6);
			int iTemp3 = (std::fmod(float(int(fTemp2)), fSlow6) < fSlow7) * ((fTemp2 - std::floor(fTemp2)) < fSlow0);
			iVec1[0] = iTemp3;
			fRec2[0] = 0.992f * (fRec2[1] + std::min<float>(3.4028235e+38f, float(iVec1[1] - iTemp3)));
			float fTemp4 = 1.0f - fSlow8 * (1.0f - (fRec2[0] + float(iTemp3)));
			output0[i0] = FAUSTFLOAT(float(input0[i0]) * fTemp4);
			output1[i0] = FAUSTFLOAT(float(input1[i0]) * fTemp4);
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			iVec1[1] = iVec1[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFda_trance()    { return new Fda_trance(); }

class Fda_talkfilterSIG0 {
  private:
	int iVec1[2];
	int iRec3[2];
  public:
	int getNumInputsFda_talkfilterSIG0() {
		return 0;
	}
	int getNumOutputsFda_talkfilterSIG0() {
		return 1;
	}
	void instanceInitFda_talkfilterSIG0(int sample_rate) {
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec3[l2] = 0;
		}
	}
	void fillFda_talkfilterSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec3[0] = (iVec1[1] + iRec3[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec3[0]));
			iVec1[1] = iVec1[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Fda_talkfilterSIG0* newFda_talkfilterSIG0() { return (Fda_talkfilterSIG0*)new Fda_talkfilterSIG0(); }
static void deleteFda_talkfilterSIG0(Fda_talkfilterSIG0* dsp) { delete dsp; }
static float ftbl0Fda_talkfilterSIG0[65536];
class Fda_talkfilter : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec4[2];
	int iRec5[2];
	FAUSTFLOAT fHslider1;
	float fConst2;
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
	Fda_talkfilter() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fda_talkfilterSIG0* sig0 = newFda_talkfilterSIG0();
		sig0->instanceInitFda_talkfilterSIG0(sample_rate);
		sig0->fillFda_talkfilterSIG0(65536, ftbl0Fda_talkfilterSIG0);
		deleteFda_talkfilterSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(1.0f);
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
	virtual Fda_talkfilter* clone() {
		return new Fda_talkfilter();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.05f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00795f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Range", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow6 = 175.0f * fSlow5;
		float fSlow7 = 0.5f * fSlow5;
		float fSlow8 = 275.0f * fSlow5;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec5[1];
			iRec4[0] = ((iTemp0) ? 0 : (iSlow4 + iRec4[1] + (iTemp1 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = ftbl0Fda_talkfilterSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec4[0] >> 6)), 65535))] + 1.0f;
			float fTemp3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (fSlow6 * fTemp2 + 2.3e+03f), 1.5676547f)));
			float fTemp4 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp3 * (fTemp3 + 0.1f) + 1.0f));
			float fTemp5 = -0.1f - fTemp3;
			float fTemp6 = float(input0[i0]);
			float fTemp7 = fRec0[1] + fTemp3 * (fTemp6 + fRec0[1] * fTemp5 - fRec1[1]) * fTemp4;
			fRec0[0] = 2.0f * fTemp7 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fTemp3 * fTemp7) - fRec1[1];
			float fRec2 = 0.5f * fTemp7;
			float fTemp8 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (9e+02f * (1.0f - fSlow7 * fTemp2) + 8.7e+02f), 1.5676547f)));
			float fTemp9 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp8 * (fTemp8 + 0.11111111f) + 1.0f));
			float fTemp10 = -0.11111111f - fTemp8;
			float fTemp11 = fRec6[1] + fTemp8 * (fTemp6 + fRec6[1] * fTemp10 - fRec7[1]) * fTemp9;
			fRec6[0] = 2.0f * fTemp11 - fRec6[1];
			fRec7[0] = 2.0f * (fRec7[1] + fTemp8 * fTemp11) - fRec7[1];
			float fRec8 = 0.8f * fTemp11;
			float fTemp12 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (fSlow8 * fTemp2 + 3e+02f), 1.5676547f)));
			float fTemp13 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp12 * (fTemp12 + 0.14285715f) + 1.0f));
			float fTemp14 = -0.14285715f - fTemp12;
			float fTemp15 = fRec9[1] + fTemp12 * (fTemp6 + fRec9[1] * fTemp14 - fRec10[1]) * fTemp13;
			fRec9[0] = 2.0f * fTemp15 - fRec9[1];
			fRec10[0] = 2.0f * (fRec10[1] + fTemp12 * fTemp15) - fRec10[1];
			float fRec11 = fTemp15;
			output0[i0] = FAUSTFLOAT(1.6f * (fRec11 + fRec8 + fRec2));
			float fTemp16 = float(input1[i0]);
			float fTemp17 = fRec12[1] + fTemp3 * fTemp4 * (fTemp16 + fTemp5 * fRec12[1] - fRec13[1]);
			fRec12[0] = 2.0f * fTemp17 - fRec12[1];
			fRec13[0] = 2.0f * (fRec13[1] + fTemp3 * fTemp17) - fRec13[1];
			float fRec14 = 0.5f * fTemp17;
			float fTemp18 = fRec15[1] + fTemp8 * fTemp9 * (fTemp16 + fTemp10 * fRec15[1] - fRec16[1]);
			fRec15[0] = 2.0f * fTemp18 - fRec15[1];
			fRec16[0] = 2.0f * (fRec16[1] + fTemp8 * fTemp18) - fRec16[1];
			float fRec17 = 0.8f * fTemp18;
			float fTemp19 = fRec18[1] + fTemp12 * fTemp13 * (fTemp16 + fTemp14 * fRec18[1] - fRec19[1]);
			fRec18[0] = 2.0f * fTemp19 - fRec18[1];
			fRec19[0] = 2.0f * (fRec19[1] + fTemp12 * fTemp19) - fRec19[1];
			float fRec20 = fTemp19;
			output1[i0] = FAUSTFLOAT(1.6f * (fRec20 + fRec17 + fRec14));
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
dsp* makeFda_talkfilter()    { return new Fda_talkfilter(); }

/* link with : "" */
class Fda_growlizerSIG0 {
  private:
	int iVec1[2];
	int iRec3[2];
  public:
	int getNumInputsFda_growlizerSIG0() {
		return 0;
	}
	int getNumOutputsFda_growlizerSIG0() {
		return 1;
	}
	void instanceInitFda_growlizerSIG0(int sample_rate) {
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec3[l2] = 0;
		}
	}
	void fillFda_growlizerSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec3[0] = (iVec1[1] + iRec3[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec3[0]));
			iVec1[1] = iVec1[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Fda_growlizerSIG0* newFda_growlizerSIG0() { return (Fda_growlizerSIG0*)new Fda_growlizerSIG0(); }
static void deleteFda_growlizerSIG0(Fda_growlizerSIG0* dsp) { delete dsp; }
static float ftbl0Fda_growlizerSIG0[65536];
class Fda_growlizer : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec4[2];
	int iRec5[2];
	FAUSTFLOAT fHslider1;
	float fVec2[2];
	float fRec6[2];
	float fConst2;
	FAUSTFLOAT fHslider2;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider3;
	float fConst3;
	float fRec7[2];
	float fRec8[2];
	float fRec10[2];
	float fRec11[2];
	float fRec13[2];
	float fRec14[2];
 public:
	Fda_growlizer() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fda_growlizerSIG0* sig0 = newFda_growlizerSIG0();
		sig0->instanceInitFda_growlizerSIG0(sample_rate);
		sig0->fillFda_growlizerSIG0(65536, ftbl0Fda_growlizerSIG0);
		deleteFda_growlizerSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 3.1415927f / fConst0;
		fConst3 = 471.2389f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fEntry0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(3.0f);
		fHslider1 = FAUSTFLOAT(0.9f);
		fHslider2 = FAUSTFLOAT(2e+01f);
		fHslider3 = FAUSTFLOAT(0.8f);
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
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec13[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec14[l14] = 0.0f;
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
	virtual Fda_growlizer* clone() {
		return new Fda_growlizer();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider2, FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.04f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Throat", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fEntry0, "3", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Sine':0;'Saw':1;'Square':2}");
		ui_interface->addNumEntry("Wave", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Wobble", &fHslider1, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(16.0f), FAUSTFLOAT(0.0158f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fEntry0);
		int iSlow1 = fSlow0 >= 2.0f;
		int iSlow2 = fSlow0 >= 1.0f;
		float fSlow3 = fConst1 * float(fHslider0);
		float fSlow4 = 1.0737418e+09f * (fSlow3 - std::rint(fSlow3));
		float fSlow5 = std::floor(fSlow4);
		int iSlow6 = int(16777216.0f * (fSlow4 - fSlow5));
		int iSlow7 = int(fSlow5);
		float fSlow8 = 0.5f * float(fHslider1);
		float fSlow9 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow10 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow6 + iRec5[1];
			iRec4[0] = ((iTemp0) ? 0 : (iSlow7 + iRec4[1] + (iTemp1 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec4[0] >> 6);
			float fTemp3 = fSlow8 * (((iSlow1) ? 2.0f * float((5.9604645e-08f * fTemp2) <= 0.5f) + -1.0f : ((iSlow2) ? 1.0f - 1.1920929e-07f * fTemp2 : ftbl0Fda_growlizerSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * fTemp2), 65535))])) + 1.0f);
			fVec2[0] = fTemp3;
			fRec6[0] = 0.998f * (fRec6[1] + std::min<float>(3.4028235e+38f, fVec2[1] - fTemp3));
			float fTemp4 = fRec6[0] + fTemp3;
			float fTemp5 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (1.4e+03f * fTemp4 + 5e+02f), 1.5676547f)));
			float fTemp6 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp5 * (fTemp5 + 0.125f) + 1.0f));
			float fTemp7 = -0.125f - fTemp5;
			float fTemp8 = tanhf(fSlow9 * float(input0[i0]));
			float fTemp9 = fRec0[1] + fTemp5 * (fTemp8 + fRec0[1] * fTemp7 - fRec1[1]) * fTemp6;
			fRec0[0] = 2.0f * fTemp9 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fTemp5 * fTemp9) - fRec1[1];
			float fRec2 = fTemp9;
			float fTemp10 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * std::pow(24.0f, fTemp4), 1.5676547f)));
			float fTemp11 = std::min<float>(3.4028235e+38f, 1.0f / (fTemp10 * (fTemp10 + 0.25f) + 1.0f));
			float fTemp12 = -0.25f - fTemp10;
			float fTemp13 = fRec7[1] + fTemp10 * (fTemp8 + fRec7[1] * fTemp12 - fRec8[1]) * fTemp11;
			fRec7[0] = 2.0f * fTemp13 - fRec7[1];
			float fTemp14 = fRec8[1] + fTemp10 * fTemp13;
			fRec8[0] = 2.0f * fTemp14 - fRec8[1];
			float fRec9 = fTemp14;
			output0[i0] = FAUSTFLOAT(0.6f * tanhf(fRec9 + fSlow10 * fRec2));
			float fTemp15 = tanhf(fSlow9 * float(input1[i0]));
			float fTemp16 = fRec10[1] + fTemp5 * fTemp6 * (fTemp15 + fTemp7 * fRec10[1] - fRec11[1]);
			fRec10[0] = 2.0f * fTemp16 - fRec10[1];
			fRec11[0] = 2.0f * (fRec11[1] + fTemp5 * fTemp16) - fRec11[1];
			float fRec12 = fTemp16;
			float fTemp17 = fRec13[1] + fTemp10 * fTemp11 * (fTemp15 + fTemp12 * fRec13[1] - fRec14[1]);
			fRec13[0] = 2.0f * fTemp17 - fRec13[1];
			float fTemp18 = fRec14[1] + fTemp10 * fTemp17;
			fRec14[0] = 2.0f * fTemp18 - fRec14[1];
			float fRec15 = fTemp18;
			output1[i0] = FAUSTFLOAT(0.6f * tanhf(fRec15 + fSlow10 * fRec12));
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
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
		}
	}
};
dsp* makeFda_growlizer()    { return new Fda_growlizer(); }

/* link with : "" */
static float Fda_acidbox_faustpower2_f(float value) {
	return value * value;
}
static float Fda_acidbox_faustpower4_f(float value) {
	return value * value * value * value;
}
static float Fda_acidbox_faustpower3_f(float value) {
	return value * value * value;
}
class Fda_acidbox : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec5[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst3;
	FAUSTFLOAT fHslider3;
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
	Fda_acidbox() {}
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
		fConst3 = 6.2831855f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.18f);
		fHslider1 = FAUSTFLOAT(3.0f);
		fHslider2 = FAUSTFLOAT(0.25f);
		fHslider3 = FAUSTFLOAT(11.0f);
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
	virtual Fda_acidbox* clone() {
		return new Fda_acidbox();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider0, FAUSTFLOAT(0.18f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00148f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Bite", &fHslider1, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider2, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0006f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Squeak", &fHslider3, FAUSTFLOAT(11.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.0173f));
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
		float fSlow5 = float(fHslider3) + -0.70710677f;
		float fSlow6 = 0.0051455377f * fSlow5;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec5[1]) ? fConst2 : fSlow2);
			fRec5[0] = fTemp1 * (1.0f - fTemp2) + fRec5[1] * fTemp2;
			float fTemp3 = std::min<float>(0.92f, fSlow4 + 0.35f * std::min<float>(1.0f, fSlow3 * fRec5[0]) + 0.15f);
			float fTemp4 = std::tan(fConst3 * std::pow(1e+01f, 3.0f * fTemp3 + 1.0f));
			float fTemp5 = fTemp4 + 1.0f;
			float fTemp6 = fTemp4 * (1.0f - 0.25f * (fTemp4 / fTemp5)) + 1.0f;
			float fTemp7 = 0.5f * (fRec0[1] * fTemp4 / fTemp5) + fRec1[1];
			float fTemp8 = fTemp4 * fTemp7 / fTemp6;
			float fTemp9 = 0.5f * fTemp8;
			float fTemp10 = fTemp5 * fTemp6;
			float fTemp11 = Fda_acidbox_faustpower2_f(fTemp4);
			float fTemp12 = fTemp4 * (1.0f - 0.25f * (fTemp4 / fTemp6)) + 1.0f;
			float fTemp13 = fTemp9 + fRec2[1];
			float fTemp14 = fTemp4 * fTemp13 / fTemp12;
			float fTemp15 = fTemp6 * fTemp12;
			float fTemp16 = fTemp4 * (1.0f - 0.5f * (fTemp4 / fTemp12)) + 1.0f;
			float fTemp17 = fTemp14 + fRec3[1];
			float fTemp18 = 17.0f - 9.7f * std::pow(fTemp3, 1e+01f);
			float fTemp19 = std::max<float>(-1.0f, std::min<float>(1.0f, 2e+02f * fTemp0));
			float fTemp20 = fTemp4 * ((1.5f * fTemp19 * (1.0f - 0.33333334f * Fda_acidbox_faustpower2_f(fTemp19)) - fSlow5 * (fTemp18 * (0.0411643f * fRec0[1] + 0.02058215f * fTemp8 + 0.02058215f * fTemp14 + 0.0051455377f * (Fda_acidbox_faustpower3_f(fTemp4) * fTemp17 / (fTemp15 * fTemp16))) / fTemp5)) * (0.5f * (fTemp11 / (fTemp12 * fTemp16)) + 1.0f) / (fSlow6 * (Fda_acidbox_faustpower4_f(fTemp4) * fTemp18 / (fTemp10 * fTemp12 * fTemp16)) + 1.0f) + (fTemp13 + 0.5f * (fTemp4 * fTemp17 / fTemp16)) / fTemp12 - fRec3[1]) / fTemp5;
			float fTemp21 = fTemp4 * (0.5f * ((fRec3[1] + fTemp20) * (0.25f * (fTemp11 / fTemp15) + 1.0f) + (fTemp7 + 0.5f * fTemp14) / fTemp6) - fRec2[1]) / fTemp5;
			float fTemp22 = fTemp4 * (0.5f * ((fRec2[1] + fTemp21) * (0.25f * (fTemp11 / fTemp10) + 1.0f) + (fRec0[1] + fTemp9) / fTemp5) - fRec1[1]) / fTemp5;
			float fTemp23 = fTemp4 * (0.5f * (fRec1[1] + fTemp22) - fRec0[1]) / fTemp5;
			fRec0[0] = fRec0[1] + 2.0f * fTemp23;
			fRec1[0] = fRec1[1] + 2.0f * fTemp22;
			fRec2[0] = fRec2[1] + 2.0f * fTemp21;
			fRec3[0] = fRec3[1] + 2.0f * fTemp20;
			float fRec4 = fRec0[1] + fTemp23;
			output0[i0] = FAUSTFLOAT(tanhf(fRec4));
			float fTemp24 = float(input1[i0]);
			float fTemp25 = std::fabs(fTemp24);
			float fTemp26 = ((fTemp25 > fRec11[1]) ? fConst2 : fSlow2);
			fRec11[0] = fTemp25 * (1.0f - fTemp26) + fRec11[1] * fTemp26;
			float fTemp27 = std::min<float>(0.92f, fSlow4 + 0.35f * std::min<float>(1.0f, fSlow3 * fRec11[0]) + 0.15f);
			float fTemp28 = std::tan(fConst3 * std::pow(1e+01f, 3.0f * fTemp27 + 1.0f));
			float fTemp29 = fTemp28 + 1.0f;
			float fTemp30 = fTemp28 * (1.0f - 0.25f * (fTemp28 / fTemp29)) + 1.0f;
			float fTemp31 = 0.5f * (fRec6[1] * fTemp28 / fTemp29) + fRec7[1];
			float fTemp32 = fTemp28 * fTemp31 / fTemp30;
			float fTemp33 = 0.5f * fTemp32;
			float fTemp34 = fTemp29 * fTemp30;
			float fTemp35 = Fda_acidbox_faustpower2_f(fTemp28);
			float fTemp36 = fTemp28 * (1.0f - 0.25f * (fTemp28 / fTemp30)) + 1.0f;
			float fTemp37 = fTemp33 + fRec8[1];
			float fTemp38 = fTemp28 * fTemp37 / fTemp36;
			float fTemp39 = fTemp30 * fTemp36;
			float fTemp40 = fTemp28 * (1.0f - 0.5f * (fTemp28 / fTemp36)) + 1.0f;
			float fTemp41 = fTemp38 + fRec9[1];
			float fTemp42 = 17.0f - 9.7f * std::pow(fTemp27, 1e+01f);
			float fTemp43 = std::max<float>(-1.0f, std::min<float>(1.0f, 2e+02f * fTemp24));
			float fTemp44 = fTemp28 * ((1.5f * fTemp43 * (1.0f - 0.33333334f * Fda_acidbox_faustpower2_f(fTemp43)) - fSlow5 * (fTemp42 * (0.0411643f * fRec6[1] + 0.02058215f * fTemp32 + 0.02058215f * fTemp38 + 0.0051455377f * (Fda_acidbox_faustpower3_f(fTemp28) * fTemp41 / (fTemp39 * fTemp40))) / fTemp29)) * (0.5f * (fTemp35 / (fTemp36 * fTemp40)) + 1.0f) / (fSlow6 * (Fda_acidbox_faustpower4_f(fTemp28) * fTemp42 / (fTemp34 * fTemp36 * fTemp40)) + 1.0f) + (fTemp37 + 0.5f * (fTemp28 * fTemp41 / fTemp40)) / fTemp36 - fRec9[1]) / fTemp29;
			float fTemp45 = fTemp28 * (0.5f * ((fRec9[1] + fTemp44) * (0.25f * (fTemp35 / fTemp39) + 1.0f) + (fTemp31 + 0.5f * fTemp38) / fTemp30) - fRec8[1]) / fTemp29;
			float fTemp46 = fTemp28 * (0.5f * ((fRec8[1] + fTemp45) * (0.25f * (fTemp35 / fTemp34) + 1.0f) + (fRec6[1] + fTemp33) / fTemp29) - fRec7[1]) / fTemp29;
			float fTemp47 = fTemp28 * (0.5f * (fRec7[1] + fTemp46) - fRec6[1]) / fTemp29;
			fRec6[0] = fRec6[1] + 2.0f * fTemp47;
			fRec7[0] = fRec7[1] + 2.0f * fTemp46;
			fRec8[0] = fRec8[1] + 2.0f * fTemp45;
			fRec9[0] = fRec9[1] + 2.0f * fTemp44;
			float fRec10 = fRec6[1] + fTemp47;
			output1[i0] = FAUSTFLOAT(tanhf(fRec10));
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
dsp* makeFda_acidbox()    { return new Fda_acidbox(); }

/* link with : "" */
class Fda_stab : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	float fConst2;
	int IOTA0;
	float fVec0[131072];
	FAUSTFLOAT fHslider0;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fVec1[131072];
 public:
	Fda_stab() {}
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
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.7f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(8.0f);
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
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 131072; l4 = l4 + 1) {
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
	virtual Fda_stab* clone() {
		return new Fda_stab();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Minor", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Fifth", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Seventh", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Rave", &fHslider3, FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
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
		float fSlow3 = 0.7f * std::pow(1e+01f, 0.05f * float(fHslider3));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = std::fmod(fConst1 + fRec0[1] + -0.7817974f, fConst1);
			float fTemp0 = std::min<float>(fConst2 * fRec0[0], 1.0f);
			float fTemp1 = 1.0f - fTemp0;
			float fTemp2 = float(input0[i0]);
			fVec0[IOTA0 & 131071] = fTemp2;
			float fTemp3 = std::max<float>(0.0f, fConst1 + fRec0[0]);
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
			fRec1[0] = std::fmod(fConst1 + fRec1[1] + -0.49830708f, fConst1);
			float fTemp17 = std::min<float>(fConst2 * fRec1[0], 1.0f);
			float fTemp18 = 1.0f - fTemp17;
			float fTemp19 = std::max<float>(0.0f, fConst1 + fRec1[0]);
			int iTemp20 = int(std::min<float>(65537.0f, fTemp19));
			int iTemp21 = std::min<int>(65537, std::max<int>(0, iTemp20 + 1));
			float fTemp22 = std::floor(fTemp19);
			float fTemp23 = fTemp19 - fTemp22;
			float fTemp24 = fTemp22 + (1.0f - fTemp19);
			int iTemp25 = std::min<int>(65537, std::max<int>(0, iTemp20));
			float fTemp26 = std::max<float>(0.0f, fRec1[0]);
			int iTemp27 = int(std::min<float>(65537.0f, fTemp26));
			int iTemp28 = std::min<int>(65537, std::max<int>(0, iTemp27 + 1));
			float fTemp29 = std::floor(fTemp26);
			float fTemp30 = fTemp26 - fTemp29;
			float fTemp31 = fTemp29 + (1.0f - fTemp26);
			int iTemp32 = std::min<int>(65537, std::max<int>(0, iTemp27));
			fRec2[0] = std::fmod(fConst1 + fRec2[1] + -0.18920712f, fConst1);
			float fTemp33 = std::min<float>(fConst2 * fRec2[0], 1.0f);
			float fTemp34 = 1.0f - fTemp33;
			float fTemp35 = std::max<float>(0.0f, fConst1 + fRec2[0]);
			int iTemp36 = int(std::min<float>(65537.0f, fTemp35));
			int iTemp37 = std::min<int>(65537, std::max<int>(0, iTemp36 + 1));
			float fTemp38 = std::floor(fTemp35);
			float fTemp39 = fTemp35 - fTemp38;
			float fTemp40 = fTemp38 + (1.0f - fTemp35);
			int iTemp41 = std::min<int>(65537, std::max<int>(0, iTemp36));
			float fTemp42 = std::max<float>(0.0f, fRec2[0]);
			int iTemp43 = int(std::min<float>(65537.0f, fTemp42));
			int iTemp44 = std::min<int>(65537, std::max<int>(0, iTemp43 + 1));
			float fTemp45 = std::floor(fTemp42);
			float fTemp46 = fTemp42 - fTemp45;
			float fTemp47 = fTemp45 + (1.0f - fTemp42);
			int iTemp48 = std::min<int>(65537, std::max<int>(0, iTemp43));
			output0[i0] = FAUSTFLOAT(0.001953125f * std::floor(512.0f * tanhf(fSlow3 * (0.6f * fTemp2 + fSlow2 * ((fVec0[(IOTA0 - iTemp48) & 131071] * fTemp47 + fTemp46 * fVec0[(IOTA0 - iTemp44) & 131071]) * fTemp33 + (fVec0[(IOTA0 - iTemp41) & 131071] * fTemp40 + fTemp39 * fVec0[(IOTA0 - iTemp37) & 131071]) * fTemp34) + fSlow1 * ((fVec0[(IOTA0 - iTemp32) & 131071] * fTemp31 + fTemp30 * fVec0[(IOTA0 - iTemp28) & 131071]) * fTemp17 + (fVec0[(IOTA0 - iTemp25) & 131071] * fTemp24 + fTemp23 * fVec0[(IOTA0 - iTemp21) & 131071]) * fTemp18) + fSlow0 * ((fVec0[(IOTA0 - iTemp16) & 131071] * fTemp15 + fTemp14 * fVec0[(IOTA0 - iTemp12) & 131071]) * fTemp0 + (fVec0[(IOTA0 - iTemp9) & 131071] * fTemp8 + fTemp7 * fVec0[(IOTA0 - iTemp5) & 131071]) * fTemp1))) + 0.5f));
			float fTemp49 = float(input1[i0]);
			fVec1[IOTA0 & 131071] = fTemp49;
			output1[i0] = FAUSTFLOAT(0.001953125f * std::floor(512.0f * tanhf(fSlow3 * (0.6f * fTemp49 + fSlow2 * (fTemp33 * (fVec1[(IOTA0 - iTemp48) & 131071] * fTemp47 + fTemp46 * fVec1[(IOTA0 - iTemp44) & 131071]) + fTemp34 * (fTemp40 * fVec1[(IOTA0 - iTemp41) & 131071] + fTemp39 * fVec1[(IOTA0 - iTemp37) & 131071])) + fSlow1 * (fTemp17 * (fVec1[(IOTA0 - iTemp32) & 131071] * fTemp31 + fTemp30 * fVec1[(IOTA0 - iTemp28) & 131071]) + fTemp18 * (fTemp24 * fVec1[(IOTA0 - iTemp25) & 131071] + fTemp23 * fVec1[(IOTA0 - iTemp21) & 131071])) + fSlow0 * (fTemp0 * (fVec1[(IOTA0 - iTemp16) & 131071] * fTemp15 + fTemp14 * fVec1[(IOTA0 - iTemp12) & 131071]) + fTemp1 * (fTemp8 * fVec1[(IOTA0 - iTemp9) & 131071] + fTemp7 * fVec1[(IOTA0 - iTemp5) & 131071])))) + 0.5f));
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFda_stab()    { return new Fda_stab(); }

static float Fda_dubsiren_faustpower2_f(float value) {
	return value * value;
}
class Fda_dubsiren : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider1;
	int iRec3[2];
	int iRec4[2];
	float fVec1[2];
	int IOTA0;
	float fVec2[1024];
	float fConst2;
	float fConst3;
	float fConst4;
	float fRec5[2];
	FAUSTFLOAT fHslider2;
	float fConst5;
	int iConst8;
	int iConst9;
	float fConst11;
	int iConst12;
	int iConst13;
	float fConst14;
	float fConst16;
	float fConst17;
	float fRec6[2];
	float fRec0[65536];
 public:
	Fda_dubsiren() {}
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
		fConst2 = 0.5f * fConst0;
		fConst3 = std::exp(-(1.6666666f / fConst0));
		fConst4 = std::exp(-(1e+02f / fConst0));
		fConst5 = 0.0625f * fConst0;
		float fConst6 = std::max<float>(0.0f, std::min<float>(0.31f * fConst0, 1.31e+05f));
		int iConst7 = int(std::min<float>(131073.0f, fConst6));
		iConst8 = std::min<int>(131073, std::max<int>(0, iConst7 + 1));
		iConst9 = iConst8 + 1;
		float fConst10 = std::floor(fConst6);
		fConst11 = fConst6 - fConst10;
		iConst12 = std::min<int>(131073, std::max<int>(0, iConst7));
		iConst13 = iConst12 + 1;
		fConst14 = fConst10 + (1.0f - fConst6);
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(5654.8667f / fConst0, 1.5676547f)));
		fConst16 = fConst15 * std::min<float>(3.4028235e+38f, 1.0f / (fConst15 + 1.0f));
		fConst17 = 2.0f * fConst16;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.0f);
		fHslider1 = FAUSTFLOAT(6.2e+02f);
		fHslider2 = FAUSTFLOAT(0.3f);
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
			iRec3[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec4[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		IOTA0 = 0;
		for (int l6 = 0; l6 < 1024; l6 = l6 + 1) {
			fVec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec6[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 65536; l9 = l9 + 1) {
			fRec0[l9] = 0.0f;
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
	virtual Fda_dubsiren* clone() {
		return new Fda_dubsiren();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Pitch", &fHslider1, FAUSTFLOAT(6.2e+02f), FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.85f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0117f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Siren", &fHslider2, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow6 = fConst5 * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = std::max<float>(fSlow5 * (2.9802322e-08f * float(iRec1[0] >> 6) + 1.0f), 23.44895f);
			float fTemp3 = std::max<float>(2e+01f, std::fabs(fTemp2));
			float fTemp4 = fConst1 * fTemp3;
			float fTemp5 = 1.0737418e+09f * (fTemp4 - std::rint(fTemp4));
			float fTemp6 = std::floor(fTemp5);
			int iTemp7 = iRec4[1] + int(16777216.0f * (fTemp5 - fTemp6));
			iRec3[0] = ((iTemp0) ? 0 : (iRec3[1] + int(fTemp6) + (iTemp7 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp7 & 16777215);
			float fTemp8 = Fda_dubsiren_faustpower2_f(1.1920929e-07f * float(iRec3[0] >> 6) + -1.0f);
			fVec1[0] = fTemp8;
			float fTemp9 = float(iVec0[1]) * (fTemp8 - fVec1[1]) / fTemp3;
			fVec2[IOTA0 & 1023] = fTemp9;
			float fTemp10 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst2 / fTemp2));
			int iTemp11 = int(fTemp10);
			float fTemp12 = std::floor(fTemp10);
			float fTemp13 = float(input0[i0]);
			float fTemp14 = float(input1[i0]);
			float fTemp15 = std::fabs(std::fabs(fTemp14) + std::fabs(fTemp13));
			float fTemp16 = ((fTemp15 > fRec5[1]) ? fConst4 : fConst3);
			fRec5[0] = fTemp15 * (1.0f - fTemp16) + fRec5[1] * fTemp16;
			float fTemp17 = fConst14 * fRec0[(IOTA0 - iConst13) & 65535] + fConst11 * fRec0[(IOTA0 - iConst9) & 65535] - fRec6[1];
			fRec6[0] = fRec6[1] + fConst17 * fTemp17;
			float fRec7 = fRec6[1] + fConst16 * fTemp17;
			fRec0[IOTA0 & 65535] = 0.6f * fRec7 + fSlow6 * std::min<float>(1.0f, 2e+01f * fRec5[0]) * (fTemp9 - fVec2[(IOTA0 - iTemp11) & 1023] * (fTemp12 + (1.0f - fTemp10)) - (fTemp10 - fTemp12) * fVec2[(IOTA0 - (iTemp11 + 1)) & 1023]);
			float fTemp18 = fConst14 * fRec0[(IOTA0 - iConst12) & 65535];
			float fTemp19 = fConst11 * fRec0[(IOTA0 - iConst8) & 65535];
			output0[i0] = FAUSTFLOAT(fTemp19 + fTemp13 + fTemp18);
			output1[i0] = FAUSTFLOAT(fTemp19 + fTemp14 + fTemp18);
			iVec0[1] = iVec0[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec1[1] = fVec1[0];
			IOTA0 = IOTA0 + 1;
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFda_dubsiren()    { return new Fda_dubsiren(); }

class Fda_tapestopperSIG0 {
  private:
	int iVec2[2];
	int iRec0[2];
  public:
	int getNumInputsFda_tapestopperSIG0() {
		return 0;
	}
	int getNumOutputsFda_tapestopperSIG0() {
		return 1;
	}
	void instanceInitFda_tapestopperSIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec0[l3] = 0;
		}
	}
	void fillFda_tapestopperSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec0[0] = (iVec2[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec2[1] = iVec2[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fda_tapestopperSIG0* newFda_tapestopperSIG0() { return (Fda_tapestopperSIG0*)new Fda_tapestopperSIG0(); }
static void deleteFda_tapestopperSIG0(Fda_tapestopperSIG0* dsp) { delete dsp; }
static float ftbl0Fda_tapestopperSIG0[65536];
class Fda_tapestopper : public dsp {
 private:
	int IOTA0;
	float fVec0[131072];
	int iVec1[2];
	int fSampleRate;
	float fConst0;
	int iConst4;
	int iConst5;
	int iRec1[2];
	int iRec2[2];
	FAUSTFLOAT fHslider0;
	float fVec3[2];
	FAUSTFLOAT fHslider1;
	float fConst6;
	float fRec3[2];
	float fVec4[131072];
 public:
	Fda_tapestopper() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fda_tapestopperSIG0* sig0 = newFda_tapestopperSIG0();
		sig0->instanceInitFda_tapestopperSIG0(sample_rate);
		sig0->fillFda_tapestopperSIG0(65536, ftbl0Fda_tapestopperSIG0);
		deleteFda_tapestopperSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = 1.3f / fConst0;
		float fConst2 = 1.0737418e+09f * (fConst1 - std::rint(fConst1));
		float fConst3 = std::floor(fConst2);
		iConst4 = int(16777216.0f * (fConst2 - fConst3));
		iConst5 = int(fConst3);
		fConst6 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(0.5f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 131072; l0 = l0 + 1) {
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
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 131072; l8 = l8 + 1) {
			fVec4[l8] = 0.0f;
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
	virtual Fda_tapestopper* clone() {
		return new Fda_tapestopper();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Stop", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Slow down", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00195f));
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
		float fSlow3 = ((iSlow2) ? 0.0f : std::exp(-(fConst6 / ((iSlow2) ? 1.0f : fSlow1))));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[IOTA0 & 131071] = fTemp0;
			iVec1[0] = 1;
			int iTemp1 = 1 - iVec1[1];
			int iTemp2 = iConst4 + iRec2[1];
			iRec1[0] = ((iTemp1) ? 0 : (iConst5 + iRec1[1] + (iTemp2 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			fVec3[0] = fSlow0;
			fRec3[0] = fSlow3 * (std::min<float>(3.4028235e+38f, fVec3[1] - fSlow0) + fRec3[1]);
			float fTemp3 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow0 + fRec3[0]) * (0.004f * ftbl0Fda_tapestopperSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))] + 1.2f), 1.31e+05f));
			int iTemp4 = int(std::min<float>(131073.0f, fTemp3));
			int iTemp5 = std::min<int>(131073, std::max<int>(0, iTemp4 + 1));
			float fTemp6 = std::floor(fTemp3);
			float fTemp7 = fTemp3 - fTemp6;
			float fTemp8 = fTemp6 + (1.0f - fTemp3);
			int iTemp9 = std::min<int>(131073, std::max<int>(0, iTemp4));
			output0[i0] = FAUSTFLOAT(fVec0[(IOTA0 - iTemp9) & 131071] * fTemp8 + fTemp7 * fVec0[(IOTA0 - iTemp5) & 131071]);
			float fTemp10 = float(input1[i0]);
			fVec4[IOTA0 & 131071] = fTemp10;
			output1[i0] = FAUSTFLOAT(fTemp8 * fVec4[(IOTA0 - iTemp9) & 131071] + fTemp7 * fVec4[(IOTA0 - iTemp5) & 131071]);
			IOTA0 = IOTA0 + 1;
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fVec3[1] = fVec3[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFda_tapestopper()    { return new Fda_tapestopper(); }

class Fhh_vinylsampSIG0 {
  private:
	int iVec2[2];
	int iRec4[2];
  public:
	int getNumInputsFhh_vinylsampSIG0() {
		return 0;
	}
	int getNumOutputsFhh_vinylsampSIG0() {
		return 1;
	}
	void instanceInitFhh_vinylsampSIG0(int sample_rate) {
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec4[l3] = 0;
		}
	}
	void fillFhh_vinylsampSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec4[0] = (iVec2[1] + iRec4[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec4[0]));
			iVec2[1] = iVec2[0];
			iRec4[1] = iRec4[0];
		}
	}
};
static Fhh_vinylsampSIG0* newFhh_vinylsampSIG0() { return (Fhh_vinylsampSIG0*)new Fhh_vinylsampSIG0(); }
static void deleteFhh_vinylsampSIG0(Fhh_vinylsampSIG0* dsp) { delete dsp; }
static float ftbl0Fhh_vinylsampSIG0[65536];
class Fhh_vinylsamp : public dsp {
 private:
	int iVec0[2];
	int IOTA0;
	float fVec1[4096];
	int fSampleRate;
	float fConst0;
	int iConst2;
	float fConst3;
	int iConst7;
	int iConst8;
	int iRec5[2];
	int iRec6[2];
	FAUSTFLOAT fHslider0;
	float fConst9;
	float fConst11;
	float fConst12;
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst13;
	float fRec0[2];
	int iRec8[2];
	float fRec7[4];
	int iConst17;
	int iConst18;
	int iRec10[2];
	int iRec11[2];
	float fVec3[2];
	float fVec4[2];
	float fRec9[2];
	int iRec12[2];
	float fConst19;
	float fConst20;
	float fRec14[2];
	FAUSTFLOAT fHslider2;
	float fVec5[4096];
	float fRec17[2];
	float fRec15[2];
	float fRec19[2];
 public:
	Fhh_vinylsamp() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fhh_vinylsampSIG0* sig0 = newFhh_vinylsampSIG0();
		sig0->instanceInitFhh_vinylsampSIG0(sample_rate);
		sig0->fillFhh_vinylsampSIG0(65536, ftbl0Fhh_vinylsampSIG0);
		deleteFhh_vinylsampSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = 0.5f * fConst0;
		iConst2 = int(fConst1) + 1;
		fConst3 = float(iConst2);
		float fConst4 = 0.55f / fConst0;
		float fConst5 = 1.0737418e+09f * (fConst4 - std::rint(fConst4));
		float fConst6 = std::floor(fConst5);
		iConst7 = int(16777216.0f * (fConst5 - fConst6));
		iConst8 = int(fConst6);
		fConst9 = fConst1 + -2.0f;
		float fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(188.49556f / fConst0, 1.5676547f)));
		fConst11 = std::min<float>(3.4028235e+38f, 1.0f / (fConst10 + 1.0f));
		fConst12 = 2.0f * fConst10 * fConst11;
		fConst13 = 3.1415927f / fConst0;
		float fConst14 = 9.0f / fConst0;
		float fConst15 = 1.0737418e+09f * (fConst14 - std::rint(fConst14));
		float fConst16 = std::floor(fConst15);
		iConst17 = int(16777216.0f * (fConst15 - fConst16));
		iConst18 = int(fConst16);
		fConst19 = std::exp(-(1.6666666f / fConst0));
		fConst20 = std::exp(-(1e+02f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(7e+03f);
		fHslider2 = FAUSTFLOAT(0.35f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 4096; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec5[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec6[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec0[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec8[l8] = 0;
		}
		for (int l9 = 0; l9 < 4; l9 = l9 + 1) {
			fRec7[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec10[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec11[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec3[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fVec4[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec9[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec12[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec14[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 4096; l17 = l17 + 1) {
			fVec5[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec17[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec15[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec19[l20] = 0.0f;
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
	virtual Fhh_vinylsamp* clone() {
		return new Fhh_vinylsamp();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Warp", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Dull", &fHslider1, FAUSTFLOAT(7e+03f), FAUSTFLOAT(1.8e+03f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(12.2f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Crackle", &fHslider2, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = 0.004f * float(fHslider0);
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst13 * float(fHslider1), 1.5676547f)));
		float fSlow2 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			float fTemp0 = float(input0[i0]);
			fVec1[IOTA0 & 4095] = fTemp0;
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iConst7 + iRec6[1];
			iRec5[0] = ((iTemp1) ? 0 : (iConst8 + iRec5[1] + (iTemp2 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow0 * ftbl0Fhh_vinylsampSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec5[0] >> 6)), 65535))] + 0.01f), fConst9));
			int iTemp4 = int(std::min<float>(fConst3, fTemp3));
			int iTemp5 = std::min<int>(iConst2, std::max<int>(0, iTemp4 + 1));
			float fTemp6 = std::floor(fTemp3);
			float fTemp7 = fTemp3 - fTemp6;
			float fTemp8 = fTemp6 + (1.0f - fTemp3);
			int iTemp9 = std::min<int>(iConst2, std::max<int>(0, iTemp4));
			float fTemp10 = fVec1[(IOTA0 - iTemp9) & 4095] * fTemp8 + fTemp7 * fVec1[(IOTA0 - iTemp5) & 4095] - fRec2[1];
			fRec2[0] = fRec2[1] + fConst12 * fTemp10;
			float fRec3 = fConst11 * fTemp10;
			float fTemp11 = fRec3 - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow3 * fTemp11;
			float fRec1 = fRec0[1] + fSlow2 * fTemp11;
			float fTemp12 = std::fabs(fRec1);
			float fTemp13 = float((fRec1 > 0.0f) - (fRec1 < 0.0f));
			iRec8[0] = 1103515245 * iRec8[1] + 12345;
			float fTemp14 = 4.656613e-10f * float(iRec8[0]);
			fRec7[0] = 0.5221894f * fRec7[3] + fTemp14 + 2.494956f * fRec7[1] - 2.0172658f * fRec7[2];
			int iTemp15 = iConst17 + iRec11[1];
			iRec10[0] = ((iTemp1) ? 0 : (iConst18 + iRec10[1] + (iTemp15 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp1) ? 0 : iTemp15 & 16777215);
			float fTemp16 = float(iRec10[0] >> 6);
			fVec3[0] = fTemp16;
			float fTemp17 = fTemp16 - fVec3[1];
			fVec4[0] = fTemp17;
			fRec9[0] = ((((5.9604645e-08f * fVec4[1]) <= 0.0f) & ((5.9604645e-08f * fTemp17) > 0.0f)) ? fTemp14 : fRec9[1]);
			float fTemp18 = 0.5f * (fRec9[0] + 1.0f);
			int iTemp19 = 1103515245 * (iRec12[1] + 12345);
			iRec12[0] = 1103515245 * (iTemp19 + 12345);
			int iRec13 = iTemp19;
			float fTemp20 = 2.3283064e-10f * float(iRec13) * float(((5.9604645e-08f * fTemp16) >= fTemp18) * ((5.9604645e-08f * fVec3[1]) < fTemp18)) + 0.02f * (0.049922034f * fRec7[0] + 0.0506127f * fRec7[2] - (0.095993534f * fRec7[1] + 0.004408786f * fRec7[3]));
			float fTemp21 = std::fabs(2.6596432f * fTemp13 * (1.0f - std::exp(-(0.6f * fTemp12))));
			float fTemp22 = ((fTemp21 > fRec14[1]) ? fConst20 : fConst19);
			fRec14[0] = fTemp21 * (1.0f - fTemp22) + fRec14[1] * fTemp22;
			output0[i0] = FAUSTFLOAT(fSlow4 * std::min<float>(1.0f, 2e+01f * fRec14[0]) * fTemp20 + 2.6596432f * fTemp13 * (1.0f - std::exp(-0.6f * fTemp12)));
			float fTemp23 = float(input1[i0]);
			fVec5[IOTA0 & 4095] = fTemp23;
			float fTemp24 = fTemp8 * fVec5[(IOTA0 - iTemp9) & 4095] + fTemp7 * fVec5[(IOTA0 - iTemp5) & 4095] - fRec17[1];
			fRec17[0] = fRec17[1] + fConst12 * fTemp24;
			float fRec18 = fConst11 * fTemp24;
			float fTemp25 = fRec18 - fRec15[1];
			fRec15[0] = fRec15[1] + fSlow3 * fTemp25;
			float fRec16 = fRec15[1] + fSlow2 * fTemp25;
			float fTemp26 = std::fabs(fRec16);
			float fTemp27 = float((fRec16 > 0.0f) - (fRec16 < 0.0f));
			float fTemp28 = std::fabs(2.6596432f * fTemp27 * (1.0f - std::exp(-(0.6f * fTemp26))));
			float fTemp29 = ((fTemp28 > fRec19[1]) ? fConst20 : fConst19);
			fRec19[0] = fTemp28 * (1.0f - fTemp29) + fRec19[1] * fTemp29;
			output1[i0] = FAUSTFLOAT(fSlow4 * fTemp20 * std::min<float>(1.0f, 2e+01f * fRec19[0]) + 2.6596432f * fTemp27 * (1.0f - std::exp(-0.6f * fTemp26)));
			iVec0[1] = iVec0[0];
			IOTA0 = IOTA0 + 1;
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			iRec8[1] = iRec8[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec7[j0] = fRec7[j0 - 1];
			}
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			fVec3[1] = fVec3[0];
			fVec4[1] = fVec4[0];
			fRec9[1] = fRec9[0];
			iRec12[1] = iRec12[0];
			fRec14[1] = fRec14[0];
			fRec17[1] = fRec17[0];
			fRec15[1] = fRec15[0];
			fRec19[1] = fRec19[0];
		}
	}
};
dsp* makeFhh_vinylsamp()    { return new Fhh_vinylsamp(); }

/* link with : "" */
class Fhh_808ize : public dsp {
 private:
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	int IOTA0;
	int iConst4;
	float fConst5;
	FAUSTFLOAT fHslider0;
	float fConst6;
	float fConst8;
	float fConst9;
	float fRec4[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst10;
	float fRec9[2];
	float fRec6[2];
	float fRec7[2];
	float fRec3[8192];
	FAUSTFLOAT fHslider3;
	int iRec11[2];
	float fConst11;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider4;
 public:
	Fhh_808ize() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(2827.4333f / fConst0, 1.5676547f)));
		fConst2 = -0.33333334f - fConst1;
		float fConst3 = 0.5f * fConst0;
		iConst4 = int(fConst3) + 1;
		fConst5 = float(iConst4);
		fConst6 = fConst3 + -2.0f;
		float fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(1256.6371f / fConst0, 1.5676547f)));
		fConst8 = fConst7 * std::min<float>(3.4028235e+38f, 1.0f / (fConst7 + 1.0f));
		fConst9 = 2.0f * fConst8;
		fConst10 = 3.1415927f / fConst0;
		fConst11 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * (fConst1 + 0.33333334f) + 1.0f));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(48.0f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(1.1e+02f);
		fHslider3 = FAUSTFLOAT(0.6f);
		fHslider4 = FAUSTFLOAT(0.3f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec4[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec9[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec6[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec7[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 8192; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec11[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec1[l7] = 0.0f;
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
	virtual Fhh_808ize* clone() {
		return new Fhh_808ize();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Below", &fHslider2, FAUSTFLOAT(1.1e+02f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(0.17f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tuned", &fHslider0, FAUSTFLOAT(48.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(9e+01f), FAUSTFLOAT(0.06f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Longer", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.93f), FAUSTFLOAT(0.00093f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Boom", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Rattle", &fHslider4, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::max<float>(0.0f, std::min<float>(fConst0 / float(fHslider0), fConst6));
		int iSlow1 = int(std::min<float>(fConst5, fSlow0));
		int iSlow2 = std::min<int>(iConst4, std::max<int>(0, iSlow1 + 1)) + 1;
		float fSlow3 = std::floor(fSlow0);
		float fSlow4 = fSlow0 - fSlow3;
		int iSlow5 = std::min<int>(iConst4, std::max<int>(0, iSlow1)) + 1;
		float fSlow6 = fSlow3 + (1.0f - fSlow0);
		float fSlow7 = float(fHslider1);
		float fSlow8 = std::tan(std::max<float>(0.0f, std::min<float>(fConst10 * float(fHslider2), 1.5676547f)));
		float fSlow9 = fSlow8 + 1.0f;
		float fSlow10 = fSlow8 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow8 + 1.0f));
		float fSlow11 = 2.0f * fSlow10;
		float fSlow12 = fSlow8 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow8 * fSlow9 + 1.0f));
		float fSlow13 = 2.0f * fSlow12;
		float fSlow14 = 2.0f * fSlow8;
		float fSlow15 = float(fHslider3);
		float fSlow16 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow6 * fRec3[(IOTA0 - iSlow5) & 8191] + fSlow4 * fRec3[(IOTA0 - iSlow2) & 8191] - fRec4[1];
			fRec4[0] = fRec4[1] + fConst9 * fTemp0;
			float fRec5 = fRec4[1] + fConst8 * fTemp0;
			float fTemp1 = float(input1[i0]);
			float fTemp2 = float(input0[i0]);
			float fTemp3 = 0.5f * (fTemp2 + fTemp1) - fRec9[1];
			fRec9[0] = fRec9[1] + fSlow11 * fTemp3;
			float fRec10 = fRec9[1] + fSlow10 * fTemp3;
			float fTemp4 = fRec10 - (fSlow9 * fRec6[1] + fRec7[1]);
			fRec6[0] = fRec6[1] + fSlow13 * fTemp4;
			float fTemp5 = fRec6[1] + fSlow12 * fTemp4;
			fRec7[0] = fRec7[1] + fSlow14 * fTemp5;
			float fRec8 = fRec7[1] + fSlow8 * fTemp5;
			fRec3[IOTA0 & 8191] = fRec8 + fSlow7 * fRec5;
			float fTemp6 = fSlow15 * fRec3[IOTA0 & 8191];
			iRec11[0] = 1103515245 * iRec11[1] + 12345;
			float fTemp7 = fRec0[1] + fConst11 * (4.656613e-10f * float(iRec11[0]) * float(std::fabs(fTemp6) > 0.25f) + fConst2 * fRec0[1] - fRec1[1]);
			fRec0[0] = 2.0f * fTemp7 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fConst1 * fTemp7) - fRec1[1];
			float fRec2 = fTemp7;
			float fTemp8 = tanhf(fTemp6 + fSlow16 * fRec2);
			output0[i0] = FAUSTFLOAT(fTemp2 + fTemp8);
			output1[i0] = FAUSTFLOAT(fTemp1 + fTemp8);
			IOTA0 = IOTA0 + 1;
			fRec4[1] = fRec4[0];
			fRec9[1] = fRec9[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			iRec11[1] = iRec11[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFhh_808ize()    { return new Fhh_808ize(); }

class Fhh_chop : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec0[2];
	int iRec1[2];
	int IOTA0;
	float fVec1[131072];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
	float fVec2[131072];
 public:
	Fhh_chop() {}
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
		fConst1 = 0.125f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.18f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(2.0f);
		fHslider5 = FAUSTFLOAT(5.0f);
		fHslider6 = FAUSTFLOAT(1.0f);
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
		for (int l4 = 0; l4 < 131072; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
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
	virtual Fhh_chop* clone() {
		return new Fhh_chop();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Pad 2", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(7.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Pad 3", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(7.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Pad 4", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(7.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->addHorizontalSlider("Pad 6", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(7.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider5, "5", "");
		ui_interface->addHorizontalSlider("Pad 7", &fHslider5, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(7.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider6, "6", "");
		ui_interface->addHorizontalSlider("Pad 8", &fHslider6, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(7.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider0, "7", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Pad length", &fHslider0, FAUSTFLOAT(0.18f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.00055f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst1 / fSlow0;
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = float(fHslider1);
		float fSlow7 = float(fHslider2);
		float fSlow8 = float(fHslider3);
		float fSlow9 = float(fHslider4);
		float fSlow10 = float(fHslider5);
		float fSlow11 = float(fHslider6);
		float fSlow12 = fConst0 * fSlow0;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow5 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 4.7683716e-07f * float(iRec0[0] >> 6);
			float fTemp3 = std::floor(fTemp2);
			float fTemp4 = std::min<float>(1.0f, 4e+01f * std::min<float>(fTemp2 - fTemp3, fTemp3 + (1.0f - fTemp2)));
			float fTemp5 = float(input0[i0]);
			fVec1[IOTA0 & 131071] = fTemp5;
			int iTemp6 = int(fTemp2);
			float fTemp7 = std::max<float>(0.0f, std::min<float>(fSlow12 * ((iTemp6 >= 4) ? ((iTemp6 >= 6) ? ((iTemp6 >= 7) ? fSlow11 : fSlow10) : ((iTemp6 >= 5) ? fSlow9 : 0.0f)) : ((iTemp6 >= 2) ? ((iTemp6 >= 3) ? fSlow8 : fSlow7) : ((iTemp6 >= 1) ? fSlow6 : 0.0f))), 1.31e+05f));
			int iTemp8 = int(std::min<float>(131073.0f, fTemp7));
			int iTemp9 = std::min<int>(131073, std::max<int>(0, iTemp8 + 1));
			float fTemp10 = std::floor(fTemp7);
			float fTemp11 = fTemp7 - fTemp10;
			float fTemp12 = fTemp10 + (1.0f - fTemp7);
			int iTemp13 = std::min<int>(131073, std::max<int>(0, iTemp8));
			output0[i0] = FAUSTFLOAT((fVec1[(IOTA0 - iTemp13) & 131071] * fTemp12 + fTemp11 * fVec1[(IOTA0 - iTemp9) & 131071]) * fTemp4);
			float fTemp14 = float(input1[i0]);
			fVec2[IOTA0 & 131071] = fTemp14;
			output1[i0] = FAUSTFLOAT(fTemp4 * (fTemp12 * fVec2[(IOTA0 - iTemp13) & 131071] + fTemp11 * fVec2[(IOTA0 - iTemp9) & 131071]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFhh_chop()    { return new Fhh_chop(); }

class Fhh_knock : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst2;
	float fConst3;
	float fConst4;
	float fConst5;
	float fRec3[2];
	float fConst6;
	float fConst7;
	float fRec4[2];
	FAUSTFLOAT fHslider1;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	float fRec8[2];
	float fRec9[2];
	float fRec5[2];
	float fRec6[2];
 public:
	Fhh_knock() {}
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
		float fConst1 = std::max<float>(0.001f, std::min<float>(75.0f, 0.499f * fConst0)) / fConst0;
		fConst2 = 376.99112f / (fConst0 * std::sin(6.2831855f * fConst1));
		fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst1, 1.5676547f)));
		fConst4 = std::exp(-(2e+01f / fConst0));
		fConst5 = std::exp(-(66.666664f / fConst0));
		fConst6 = std::exp(-(33.333332f / fConst0));
		fConst7 = std::exp(-(2e+03f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5.0f);
		fHslider1 = FAUSTFLOAT(3.0f);
		fHslider2 = FAUSTFLOAT(4.0f);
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
			fRec8[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec9[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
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
	virtual Fhh_knock* clone() {
		return new Fhh_knock();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Punch", &fHslider1, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Weight", &fHslider0, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Clip", &fHslider2, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.018f));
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
		float fSlow6 = float(fHslider1);
		float fSlow7 = ((iSlow1) ? fSlow2 : fConst2);
		float fSlow8 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow9 = fSlow5 * fSlow4;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = std::fabs(fTemp0);
			float fTemp2 = ((fTemp1 > fRec3[1]) ? fConst5 : fConst4);
			fRec3[0] = fTemp1 * (1.0f - fTemp2) + fRec3[1] * fTemp2;
			float fTemp3 = ((fTemp1 > fRec4[1]) ? fConst7 : fConst6);
			fRec4[0] = fTemp1 * (1.0f - fTemp3) + fRec4[1] * fTemp3;
			float fTemp4 = fTemp0 * (fSlow6 * std::max<float>(0.0f, fRec4[0] - fRec3[0]) + 1.0f) - (fSlow3 * fRec0[1] + (fConst3 * fSlow5 * fRec0[1] + fRec1[1]) / fSlow5) / fSlow5;
			float fTemp5 = fRec0[1] + fConst3 * fSlow5 * fTemp4 * fSlow4;
			fRec0[0] = 2.0f * fTemp5 - fRec0[1];
			float fTemp6 = fRec1[1] + fConst3 * fSlow5 * fTemp5;
			fRec1[0] = 2.0f * fTemp6 - fRec1[1];
			float fRec2 = fTemp4 * fSlow4 + (fTemp5 * fSlow7 + fTemp6 / fSlow5) / fSlow5;
			output0[i0] = FAUSTFLOAT(0.85f * std::max<float>(-1.0f, std::min<float>(1.0f, fSlow8 * fRec2)));
			float fTemp7 = float(input1[i0]);
			float fTemp8 = std::fabs(fTemp7);
			float fTemp9 = ((fTemp8 > fRec8[1]) ? fConst5 : fConst4);
			fRec8[0] = fTemp8 * (1.0f - fTemp9) + fRec8[1] * fTemp9;
			float fTemp10 = ((fTemp8 > fRec9[1]) ? fConst7 : fConst6);
			fRec9[0] = fTemp8 * (1.0f - fTemp10) + fRec9[1] * fTemp10;
			float fTemp11 = fTemp7 * (fSlow6 * std::max<float>(0.0f, fRec9[0] - fRec8[0]) + 1.0f) - (fSlow3 * fRec5[1] + (fConst3 * fSlow5 * fRec5[1] + fRec6[1]) / fSlow5) / fSlow5;
			float fTemp12 = fRec5[1] + fConst3 * fSlow9 * fTemp11;
			fRec5[0] = 2.0f * fTemp12 - fRec5[1];
			float fTemp13 = fRec6[1] + fConst3 * fSlow5 * fTemp12;
			fRec6[0] = 2.0f * fTemp13 - fRec6[1];
			float fRec7 = fSlow4 * fTemp11 + (fSlow7 * fTemp12 + fTemp13 / fSlow5) / fSlow5;
			output1[i0] = FAUSTFLOAT(0.85f * std::max<float>(-1.0f, std::min<float>(1.0f, fSlow8 * fRec7)));
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFhh_knock()    { return new Fhh_knock(); }

class Fhh_screwed : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec2[2];
	float fConst2;
	int IOTA0;
	float fVec0[131072];
	float fVec1[65536];
	int iConst4;
	float fConst5;
	FAUSTFLOAT fHslider1;
	float fConst6;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst7;
	float fRec0[2];
	float fVec2[131072];
	float fVec3[65536];
	float fRec3[2];
 public:
	Fhh_screwed() {}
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
		fConst6 = fConst3 + -2.0f;
		fConst7 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(-4.0f);
		fHslider1 = FAUSTFLOAT(0.05f);
		fHslider2 = FAUSTFLOAT(0.35f);
		fHslider3 = FAUSTFLOAT(5e+03f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec2[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 65536; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 131072; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 65536; l5 = l5 + 1) {
			fVec3[l5] = 0.0f;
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
	virtual Fhh_screwed* clone() {
		return new Fhh_screwed();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "st");
		ui_interface->addHorizontalSlider("Down", &fHslider0, FAUSTFLOAT(-4.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Lag", &fHslider1, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0003f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Double", &fHslider2, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Syrup", &fHslider3, FAUSTFLOAT(5e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(12.8f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(2.0f, 0.083333336f * float(fHslider0));
		float fSlow1 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider1), fConst6));
		int iSlow2 = int(std::min<float>(fConst5, fSlow1));
		int iSlow3 = std::min<int>(iConst4, std::max<int>(0, iSlow2 + 1));
		float fSlow4 = std::floor(fSlow1);
		float fSlow5 = fSlow1 - fSlow4;
		int iSlow6 = std::min<int>(iConst4, std::max<int>(0, iSlow2));
		float fSlow7 = fSlow4 + (1.0f - fSlow1);
		float fSlow8 = float(fHslider2);
		float fSlow9 = std::tan(std::max<float>(0.0f, std::min<float>(fConst7 * float(fHslider3), 1.5676547f)));
		float fSlow10 = fSlow9 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow9 + 1.0f));
		float fSlow11 = 2.0f * fSlow10;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec2[0] = std::fmod(fConst1 + (fRec2[1] + 1.0f - fSlow0), fConst1);
			float fTemp0 = std::min<float>(fConst2 * fRec2[0], 1.0f);
			float fTemp1 = 1.0f - fTemp0;
			float fTemp2 = float(input0[i0]);
			fVec0[IOTA0 & 131071] = fTemp2;
			float fTemp3 = std::max<float>(0.0f, fConst1 + fRec2[0]);
			int iTemp4 = int(std::min<float>(65537.0f, fTemp3));
			int iTemp5 = std::min<int>(65537, std::max<int>(0, iTemp4 + 1));
			float fTemp6 = std::floor(fTemp3);
			float fTemp7 = fTemp3 - fTemp6;
			float fTemp8 = fTemp6 + (1.0f - fTemp3);
			int iTemp9 = std::min<int>(65537, std::max<int>(0, iTemp4));
			float fTemp10 = std::max<float>(0.0f, fRec2[0]);
			int iTemp11 = int(std::min<float>(65537.0f, fTemp10));
			int iTemp12 = std::min<int>(65537, std::max<int>(0, iTemp11 + 1));
			float fTemp13 = std::floor(fTemp10);
			float fTemp14 = fTemp10 - fTemp13;
			float fTemp15 = fTemp13 + (1.0f - fTemp10);
			int iTemp16 = std::min<int>(65537, std::max<int>(0, iTemp11));
			float fTemp17 = (fVec0[(IOTA0 - iTemp16) & 131071] * fTemp15 + fTemp14 * fVec0[(IOTA0 - iTemp12) & 131071]) * fTemp0 + (fVec0[(IOTA0 - iTemp9) & 131071] * fTemp8 + fTemp7 * fVec0[(IOTA0 - iTemp5) & 131071]) * fTemp1;
			fVec1[IOTA0 & 65535] = fTemp17;
			float fTemp18 = fTemp17 + fSlow8 * (fSlow7 * fVec1[(IOTA0 - iSlow6) & 65535] + fSlow5 * fVec1[(IOTA0 - iSlow3) & 65535]) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow11 * fTemp18;
			float fRec1 = fRec0[1] + fSlow10 * fTemp18;
			output0[i0] = FAUSTFLOAT(2.5414941f * float((fRec1 > 0.0f) - (fRec1 < 0.0f)) * (1.0f - std::exp(-0.5f * std::fabs(fRec1))));
			float fTemp19 = float(input1[i0]);
			fVec2[IOTA0 & 131071] = fTemp19;
			float fTemp20 = fTemp0 * (fVec2[(IOTA0 - iTemp16) & 131071] * fTemp15 + fTemp14 * fVec2[(IOTA0 - iTemp12) & 131071]) + fTemp1 * (fTemp8 * fVec2[(IOTA0 - iTemp9) & 131071] + fTemp7 * fVec2[(IOTA0 - iTemp5) & 131071]);
			fVec3[IOTA0 & 65535] = fTemp20;
			float fTemp21 = fTemp20 + fSlow8 * (fSlow7 * fVec3[(IOTA0 - iSlow6) & 65535] + fSlow5 * fVec3[(IOTA0 - iSlow3) & 65535]) - fRec3[1];
			fRec3[0] = fRec3[1] + fSlow11 * fTemp21;
			float fRec4 = fRec3[1] + fSlow10 * fTemp21;
			output1[i0] = FAUSTFLOAT(2.5414941f * float((fRec4 > 0.0f) - (fRec4 < 0.0f)) * (1.0f - std::exp(-0.5f * std::fabs(fRec4))));
			fRec2[1] = fRec2[0];
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFhh_screwed()    { return new Fhh_screwed(); }

class Fhh_radioedit : public dsp {
 private:
	int iVec0[2];
	int fSampleRate;
	int iConst4;
	int iConst5;
	int iRec0[2];
	int iRec1[2];
	int IOTA0;
	float fVec1[131072];
	float fConst6;
	FAUSTFLOAT fHslider0;
	float fConst7;
	float fConst8;
	float fRec2[2];
	int iVec2[2];
	float fRec3[2];
	int iConst13;
	float fConst15;
	int iConst16;
	float fConst17;
	float fVec3[131072];
	float fRec4[2];
	int iVec4[2];
	float fRec5[2];
 public:
	Fhh_radioedit() {}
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
		float fConst1 = 6.6666665f / fConst0;
		float fConst2 = 1.0737418e+09f * (fConst1 - std::rint(fConst1));
		float fConst3 = std::floor(fConst2);
		iConst4 = int(16777216.0f * (fConst2 - fConst3));
		iConst5 = int(fConst3);
		fConst6 = 0.3f * fConst0;
		fConst7 = std::exp(-(8.333333f / fConst0));
		fConst8 = std::exp(-(5e+02f / fConst0));
		float fConst9 = 0.5f * fConst0;
		int iConst10 = int(fConst9) + 1;
		float fConst11 = std::max<float>(0.0f, std::min<float>(0.0f, fConst9 + -2.0f));
		int iConst12 = int(std::min<float>(float(iConst10), fConst11));
		iConst13 = std::min<int>(iConst10, std::max<int>(0, iConst12 + 1));
		float fConst14 = std::floor(fConst11);
		fConst15 = fConst11 - fConst14;
		iConst16 = std::min<int>(iConst10, std::max<int>(0, iConst12));
		fConst17 = fConst14 + (1.0f - fConst11);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.35f);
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
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iVec2[l5] = 0;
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
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iVec4[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec5[l10] = 0.0f;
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
	virtual Fhh_radioedit* clone() {
		return new Fhh_radioedit();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Louder than", &fHslider0, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00098f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iConst4 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iConst5 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec0[0] >> 6);
			float fTemp3 = fTemp2 + (0.5f - std::floor(fTemp2 + 0.5f));
			float fTemp4 = std::sin(3.1415927f * fTemp3);
			float fTemp5 = float(input0[i0]);
			fVec1[IOTA0 & 131071] = fTemp5;
			float fTemp6 = std::max<float>(0.0f, std::min<float>(fConst6 * fTemp3, 1.31e+05f));
			int iTemp7 = int(std::min<float>(131073.0f, fTemp6));
			int iTemp8 = std::min<int>(131073, std::max<int>(0, iTemp7 + 1));
			float fTemp9 = std::floor(fTemp6);
			float fTemp10 = fTemp6 - fTemp9;
			float fTemp11 = fTemp9 + (1.0f - fTemp6);
			int iTemp12 = std::min<int>(131073, std::max<int>(0, iTemp7));
			float fTemp13 = fTemp2 - std::floor(fTemp2);
			float fTemp14 = std::sin(3.1415927f * fTemp13);
			float fTemp15 = std::max<float>(0.0f, std::min<float>(fConst6 * fTemp13, 1.31e+05f));
			int iTemp16 = int(std::min<float>(131073.0f, fTemp15));
			int iTemp17 = std::min<int>(131073, std::max<int>(0, iTemp16 + 1));
			float fTemp18 = std::floor(fTemp15);
			float fTemp19 = fTemp15 - fTemp18;
			float fTemp20 = fTemp18 + (1.0f - fTemp15);
			int iTemp21 = std::min<int>(131073, std::max<int>(0, iTemp16));
			float fTemp22 = std::fabs(fTemp5);
			float fTemp23 = ((fTemp22 > fRec2[1]) ? fConst8 : fConst7);
			fRec2[0] = fTemp22 * (1.0f - fTemp23) + fRec2[1] * fTemp23;
			int iTemp24 = fRec2[0] > fSlow0;
			iVec2[0] = iTemp24;
			fRec3[0] = 0.995f * (fRec3[1] + std::min<float>(3.4028235e+38f, float(iVec2[1] - iTemp24)));
			float fTemp25 = fRec3[0] + float(iTemp24);
			output0[i0] = FAUSTFLOAT((fConst17 * fVec1[(IOTA0 - iConst16) & 131071] + fConst15 * fVec1[(IOTA0 - iConst13) & 131071]) * (1.0f - fTemp25) + fTemp25 * ((fVec1[(IOTA0 - iTemp21) & 131071] * fTemp20 + fTemp19 * fVec1[(IOTA0 - iTemp17) & 131071]) * fTemp14 + (fVec1[(IOTA0 - iTemp12) & 131071] * fTemp11 + fTemp10 * fVec1[(IOTA0 - iTemp8) & 131071]) * fTemp4));
			float fTemp26 = float(input1[i0]);
			fVec3[IOTA0 & 131071] = fTemp26;
			float fTemp27 = std::fabs(fTemp26);
			float fTemp28 = ((fTemp27 > fRec4[1]) ? fConst8 : fConst7);
			fRec4[0] = fTemp27 * (1.0f - fTemp28) + fRec4[1] * fTemp28;
			int iTemp29 = fRec4[0] > fSlow0;
			iVec4[0] = iTemp29;
			fRec5[0] = 0.995f * (fRec5[1] + std::min<float>(3.4028235e+38f, float(iVec4[1] - iTemp29)));
			float fTemp30 = fRec5[0] + float(iTemp29);
			output1[i0] = FAUSTFLOAT((fConst17 * fVec3[(IOTA0 - iConst16) & 131071] + fConst15 * fVec3[(IOTA0 - iConst13) & 131071]) * (1.0f - fTemp30) + fTemp30 * (fTemp14 * (fTemp20 * fVec3[(IOTA0 - iTemp21) & 131071] + fTemp19 * fVec3[(IOTA0 - iTemp17) & 131071]) + fTemp4 * (fTemp11 * fVec3[(IOTA0 - iTemp12) & 131071] + fTemp10 * fVec3[(IOTA0 - iTemp8) & 131071])));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			IOTA0 = IOTA0 + 1;
			fRec2[1] = fRec2[0];
			iVec2[1] = iVec2[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			iVec4[1] = iVec4[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFhh_radioedit()    { return new Fhh_radioedit(); }

class Fhh_mpcswing : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst2;
	float fConst3;
	FAUSTFLOAT fHslider1;
	float fConst4;
	FAUSTFLOAT fHslider2;
	float fConst5;
	int iRec9[2];
	int iRec10[2];
	float fVec1[2];
	FAUSTFLOAT fHslider3;
	float fRec8[2];
	float fRec6[2];
	float fRec3[2];
	float fRec4[2];
	float fRec0[2];
	float fRec1[2];
	float fRec19[2];
	float fRec17[2];
	float fRec14[2];
	float fRec15[2];
	float fRec11[2];
	float fRec12[2];
 public:
	Fhh_mpcswing() {}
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
		float fConst1 = std::max<float>(0.001f, std::min<float>(1e+02f, 0.499f * fConst0)) / fConst0;
		fConst2 = 502.65482f / (fConst0 * std::sin(6.2831855f * fConst1));
		fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst1, 1.5676547f)));
		fConst4 = 3.1415927f / fConst0;
		fConst5 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.0f);
		fHslider1 = FAUSTFLOAT(9.5e+03f);
		fHslider2 = FAUSTFLOAT(3.1e+04f);
		fHslider3 = FAUSTFLOAT(6.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec9[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec10[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec8[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec6[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec0[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec1[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec19[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec17[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec14[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec15[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec11[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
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
	virtual Fhh_mpcswing* clone() {
		return new Fhh_mpcswing();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Input", &fHslider3, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider2, FAUSTFLOAT(3.1e+04f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(4e+04f), FAUSTFLOAT(32.0f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Filter", &fHslider1, FAUSTFLOAT(9.5e+03f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(14.0f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Thump", &fHslider0, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.009f));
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
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * float(fHslider1), 1.5676547f)));
		float fSlow7 = fSlow6 + 1.0f;
		float fSlow8 = fConst5 * float(fHslider2);
		float fSlow9 = 1.0737418e+09f * (fSlow8 - std::rint(fSlow8));
		float fSlow10 = std::floor(fSlow9);
		int iSlow11 = int(16777216.0f * (fSlow9 - fSlow10));
		int iSlow12 = int(fSlow10);
		float fSlow13 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow14 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 + 1.0f));
		float fSlow15 = 2.0f * fSlow14;
		float fSlow16 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 * fSlow7 + 1.0f));
		float fSlow17 = 2.0f * fSlow16;
		float fSlow18 = 2.0f * fSlow6;
		float fSlow19 = ((iSlow1) ? fSlow2 : fConst2);
		float fSlow20 = fSlow5 * fSlow4;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow11 + iRec10[1];
			iRec9[0] = ((iTemp0) ? 0 : (iSlow12 + iRec9[1] + (iTemp1 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec9[0] >> 6);
			fVec1[0] = fTemp2;
			int iTemp3 = float((5.9604645e-08f * (fTemp2 - fVec1[1])) < 0.0f) > 0.5f;
			float fTemp4 = fSlow13 * float(input0[i0]);
			fRec8[0] = ((iTemp3) ? 3.0332448f * float((fTemp4 > 0.0f) - (fTemp4 < 0.0f)) * (1.0f - std::exp(-(0.4f * std::fabs(fTemp4)))) : fRec8[1]);
			float fTemp5 = 0.00048828125f * std::floor(2048.0f * fRec8[0] + 0.5f) - fRec6[1];
			fRec6[0] = fRec6[1] + fSlow15 * fTemp5;
			float fRec7 = fRec6[1] + fSlow14 * fTemp5;
			float fTemp6 = fRec7 - (fSlow7 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow17 * fTemp6;
			float fTemp7 = fRec3[1] + fSlow16 * fTemp6;
			fRec4[0] = fRec4[1] + fSlow18 * fTemp7;
			float fRec5 = fRec4[1] + fSlow6 * fTemp7;
			float fTemp8 = fRec5 - (fSlow3 * fRec0[1] + (fConst3 * fSlow5 * fRec0[1] + fRec1[1]) / fSlow5) / fSlow5;
			float fTemp9 = fRec0[1] + fConst3 * fSlow5 * fTemp8 * fSlow4;
			fRec0[0] = 2.0f * fTemp9 - fRec0[1];
			float fTemp10 = fRec1[1] + fConst3 * fSlow5 * fTemp9;
			fRec1[0] = 2.0f * fTemp10 - fRec1[1];
			float fRec2 = fTemp8 * fSlow4 + (fTemp9 * fSlow19 + fTemp10 / fSlow5) / fSlow5;
			output0[i0] = FAUSTFLOAT(fRec2);
			float fTemp11 = fSlow13 * float(input1[i0]);
			fRec19[0] = ((iTemp3) ? 3.0332448f * float((fTemp11 > 0.0f) - (fTemp11 < 0.0f)) * (1.0f - std::exp(-(0.4f * std::fabs(fTemp11)))) : fRec19[1]);
			float fTemp12 = 0.00048828125f * std::floor(2048.0f * fRec19[0] + 0.5f) - fRec17[1];
			fRec17[0] = fRec17[1] + fSlow15 * fTemp12;
			float fRec18 = fRec17[1] + fSlow14 * fTemp12;
			float fTemp13 = fRec18 - (fSlow7 * fRec14[1] + fRec15[1]);
			fRec14[0] = fRec14[1] + fSlow17 * fTemp13;
			float fTemp14 = fRec14[1] + fSlow16 * fTemp13;
			fRec15[0] = fRec15[1] + fSlow18 * fTemp14;
			float fRec16 = fRec15[1] + fSlow6 * fTemp14;
			float fTemp15 = fRec16 - (fSlow3 * fRec11[1] + (fConst3 * fSlow5 * fRec11[1] + fRec12[1]) / fSlow5) / fSlow5;
			float fTemp16 = fRec11[1] + fConst3 * fSlow20 * fTemp15;
			fRec11[0] = 2.0f * fTemp16 - fRec11[1];
			float fTemp17 = fRec12[1] + fConst3 * fSlow5 * fTemp16;
			fRec12[0] = 2.0f * fTemp17 - fRec12[1];
			float fRec13 = fSlow4 * fTemp15 + (fSlow19 * fTemp16 + fTemp17 / fSlow5) / fSlow5;
			output1[i0] = FAUSTFLOAT(fRec13);
			iVec0[1] = iVec0[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			fVec1[1] = fVec1[0];
			fRec8[1] = fRec8[0];
			fRec6[1] = fRec6[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec19[1] = fRec19[0];
			fRec17[1] = fRec17[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
		}
	}
};
dsp* makeFhh_mpcswing()    { return new Fhh_mpcswing(); }

class Fmx_glue : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	float fRec0[2];
	float fConst3;
	float fConst4;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
 public:
	Fmx_glue() {}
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
		fConst1 = std::exp(-(11.111111f / fConst0));
		fConst2 = 1.0f / fConst0;
		fConst3 = std::exp(-(1.4285715f / fConst0));
		fConst4 = std::exp(-(12.5f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.02f);
		fHslider1 = FAUSTFLOAT(22.0f);
		fHslider2 = FAUSTFLOAT(3.0f);
		fHslider3 = FAUSTFLOAT(3.0f);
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
	virtual Fmx_glue* clone() {
		return new Fmx_glue();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider0, FAUSTFLOAT(0.02f), FAUSTFLOAT(0.001f), FAUSTFLOAT(0.1f), FAUSTFLOAT(9.9e-05f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Threshold", &fHslider1, FAUSTFLOAT(22.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(45.0f), FAUSTFLOAT(0.045f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Ratio", &fHslider2, FAUSTFLOAT(3.0f), FAUSTFLOAT(1.2f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0088f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Makeup", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.015f));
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
		float fSlow4 = 0.05f * (1.0f / float(fHslider2) + -1.0f);
		float fSlow5 = std::pow(1e+01f, 0.05f * float(fHslider3));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = float(input1[i0]);
			float fTemp2 = std::max<float>(std::fabs(fTemp0), std::fabs(fTemp1));
			float fTemp3 = ((fTemp2 > fRec0[1]) ? fSlow2 : fConst1);
			fRec0[0] = fTemp2 * (1.0f - fTemp3) + fRec0[1] * fTemp3;
			float fTemp4 = ((fTemp2 > fRec1[1]) ? fConst4 : fConst3);
			fRec1[0] = fTemp2 * (1.0f - fTemp4) + fRec1[1] * fTemp4;
			float fTemp5 = std::pow(1e+01f, fSlow4 * std::max<float>(0.0f, fSlow3 + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(fRec0[0], fRec1[0])))));
			output0[i0] = FAUSTFLOAT(fSlow5 * fTemp0 * fTemp5);
			output1[i0] = FAUSTFLOAT(fSlow5 * fTemp1 * fTemp5);
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFmx_glue()    { return new Fmx_glue(); }

/* link with : "" */
class Fmx_bassfocus : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec4[2];
	float fRec5[2];
	float fRec0[2];
	float fRec1[2];
	float fRec11[2];
	float fRec12[2];
	float fRec8[2];
	float fRec9[2];
	float fRec15[2];
	float fRec16[2];
	FAUSTFLOAT fHslider1;
	float fRec18[2];
	FAUSTFLOAT fHslider2;
	float fRec20[2];
	float fRec21[2];
 public:
	Fmx_bassfocus() {}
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
		fHslider0 = FAUSTFLOAT(1.3e+02f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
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
			fRec11[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec12[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec8[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec9[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec15[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec16[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec18[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec20[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec21[l12] = 0.0f;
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
	virtual Fmx_bassfocus* clone() {
		return new Fmx_bassfocus();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Line", &fHslider0, FAUSTFLOAT(1.3e+02f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(0.24f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Weight", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Small speakers", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.4142135f;
		float fSlow2 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = 2.0f * fSlow0;
		float fSlow5 = 0.5f * float(fHslider1);
		float fSlow6 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 + 1.0f));
		float fSlow7 = 2.0f * fSlow0 * fSlow6;
		float fSlow8 = 0.18f * float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - (fSlow1 * fRec4[1] + fRec5[1]);
			fRec4[0] = fRec4[1] + fSlow3 * fTemp1;
			float fTemp2 = fRec4[1] + fSlow2 * fTemp1;
			fRec5[0] = fRec5[1] + fSlow4 * fTemp2;
			float fRec6 = fTemp2;
			float fRec7 = fRec5[1] + fSlow0 * fTemp2;
			float fTemp3 = fRec7 + 1.4142135f * fRec6;
			float fTemp4 = fTemp0 - (fTemp3 + fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow3 * fTemp4;
			float fTemp5 = fRec0[1] + fSlow2 * fTemp4;
			fRec1[0] = fRec1[1] + fSlow4 * fTemp5;
			float fRec2 = fTemp5;
			float fRec3 = fRec1[1] + fSlow0 * fTemp5;
			float fTemp6 = float(input1[i0]);
			float fTemp7 = fTemp6 - (fSlow1 * fRec11[1] + fRec12[1]);
			fRec11[0] = fRec11[1] + fSlow3 * fTemp7;
			float fTemp8 = fRec11[1] + fSlow2 * fTemp7;
			fRec12[0] = fRec12[1] + fSlow4 * fTemp8;
			float fRec13 = fTemp8;
			float fRec14 = fRec12[1] + fSlow0 * fTemp8;
			float fTemp9 = fRec14 - (fSlow1 * fRec8[1] + fRec9[1]);
			fRec8[0] = fRec8[1] + fSlow3 * fTemp9;
			float fTemp10 = fRec8[1] + fSlow2 * fTemp9;
			fRec9[0] = fRec9[1] + fSlow4 * fTemp10;
			float fRec10 = fRec9[1] + fSlow0 * fTemp10;
			float fTemp11 = fRec7 - (fSlow1 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fSlow3 * fTemp11;
			float fTemp12 = fRec15[1] + fSlow2 * fTemp11;
			fRec16[0] = fRec16[1] + fSlow4 * fTemp12;
			float fRec17 = fRec16[1] + fSlow0 * fTemp12;
			float fTemp13 = fRec17 + fRec10;
			float fTemp14 = fSlow5 * fTemp13;
			float fTemp15 = tanhf(4.0f * fTemp13) - (2.0f * fTemp13 + fRec18[1]);
			fRec18[0] = fRec18[1] + fSlow7 * fTemp15;
			float fRec19 = fSlow6 * fTemp15;
			float fTemp16 = fSlow8 * fRec19;
			output0[i0] = FAUSTFLOAT(fTemp16 + fTemp0 + fTemp14 - (1.4142135f * (fRec6 + fRec2) + fRec7 + fRec3));
			float fTemp17 = fRec14 + 1.4142135f * fRec13;
			float fTemp18 = fTemp6 - (fTemp17 + fSlow1 * fRec20[1] + fRec21[1]);
			fRec20[0] = fRec20[1] + fSlow3 * fTemp18;
			float fTemp19 = fRec20[1] + fSlow2 * fTemp18;
			fRec21[0] = fRec21[1] + fSlow4 * fTemp19;
			float fRec22 = fTemp19;
			float fRec23 = fRec21[1] + fSlow0 * fTemp19;
			output1[i0] = FAUSTFLOAT(fTemp16 + fTemp6 + fTemp14 - (1.4142135f * (fRec13 + fRec22) + fRec14 + fRec23));
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec18[1] = fRec18[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
		}
	}
};
dsp* makeFmx_bassfocus()    { return new Fmx_bassfocus(); }

class Fmx_dimension : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	int IOTA0;
	float fRec1[16384];
	int iConst4;
	float fConst6;
	int iConst7;
	float fConst8;
	int iConst11;
	float fConst13;
	int iConst14;
	float fConst15;
	int iConst18;
	float fConst20;
	int iConst21;
	float fConst22;
	int iConst25;
	float fConst27;
	int iConst28;
	float fConst29;
	int iConst32;
	float fConst34;
	int iConst35;
	float fConst36;
	FAUSTFLOAT fHslider1;
	float fRec2[2];
	float fRec3[16384];
 public:
	Fmx_dimension() {}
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
		fConst1 = 50265.484f / fConst0;
		float fConst2 = std::max<float>(0.0f, 0.0583f * fConst0);
		int iConst3 = int(std::min<float>(8193.0f, fConst2));
		iConst4 = std::min<int>(8193, std::max<int>(0, iConst3 + 1));
		float fConst5 = std::floor(fConst2);
		fConst6 = fConst2 - fConst5;
		iConst7 = std::min<int>(8193, std::max<int>(0, iConst3));
		fConst8 = fConst5 + (1.0f - fConst2);
		float fConst9 = std::max<float>(0.0f, 0.0397f * fConst0);
		int iConst10 = int(std::min<float>(8193.0f, fConst9));
		iConst11 = std::min<int>(8193, std::max<int>(0, iConst10 + 1));
		float fConst12 = std::floor(fConst9);
		fConst13 = fConst9 - fConst12;
		iConst14 = std::min<int>(8193, std::max<int>(0, iConst10));
		fConst15 = fConst12 + (1.0f - fConst9);
		float fConst16 = std::max<float>(0.0f, 0.0249f * fConst0);
		int iConst17 = int(std::min<float>(8193.0f, fConst16));
		iConst18 = std::min<int>(8193, std::max<int>(0, iConst17 + 1));
		float fConst19 = std::floor(fConst16);
		fConst20 = fConst16 - fConst19;
		iConst21 = std::min<int>(8193, std::max<int>(0, iConst17));
		fConst22 = fConst19 + (1.0f - fConst16);
		float fConst23 = std::max<float>(0.0f, 0.0139f * fConst0);
		int iConst24 = int(std::min<float>(8193.0f, fConst23));
		iConst25 = std::min<int>(8193, std::max<int>(0, iConst24 + 1));
		float fConst26 = std::floor(fConst23);
		fConst27 = fConst23 - fConst26;
		iConst28 = std::min<int>(8193, std::max<int>(0, iConst24));
		fConst29 = fConst26 + (1.0f - fConst23);
		float fConst30 = std::max<float>(0.0f, 0.0067f * fConst0);
		int iConst31 = int(std::min<float>(8193.0f, fConst30));
		iConst32 = std::min<int>(8193, std::max<int>(0, iConst31 + 1));
		float fConst33 = std::floor(fConst30);
		fConst34 = fConst30 - fConst33;
		iConst35 = std::min<int>(8193, std::max<int>(0, iConst31));
		fConst36 = fConst33 + (1.0f - fConst30);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(1.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 16384; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 16384; l3 = l3 + 1) {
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
	virtual Fmx_dimension* clone() {
		return new Fmx_dimension();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Away", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Walls", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * (1.0f - 0.75f * fSlow0), 1.5676547f)));
		float fSlow2 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = 0.45f * fSlow0 * float(fHslider1);
		float fSlow5 = 1.0f - 0.5f * fSlow0;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow3 * fTemp0;
			fRec1[IOTA0 & 16383] = fRec0[1] + fSlow2 * fTemp0;
			output0[i0] = FAUSTFLOAT(fSlow5 * fRec1[IOTA0 & 16383] + fSlow4 * (fConst36 * fRec1[(IOTA0 - iConst35) & 16383] + fConst34 * fRec1[(IOTA0 - iConst32) & 16383] + 0.75f * (fConst29 * fRec1[(IOTA0 - iConst28) & 16383] + fConst27 * fRec1[(IOTA0 - iConst25) & 16383]) + 0.5625f * (fConst22 * fRec1[(IOTA0 - iConst21) & 16383] + fConst20 * fRec1[(IOTA0 - iConst18) & 16383]) + 0.421875f * (fConst15 * fRec1[(IOTA0 - iConst14) & 16383] + fConst13 * fRec1[(IOTA0 - iConst11) & 16383]) + 0.31640625f * (fConst8 * fRec1[(IOTA0 - iConst7) & 16383] + fConst6 * fRec1[(IOTA0 - iConst4) & 16383])));
			float fTemp1 = float(input1[i0]) - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow3 * fTemp1;
			fRec3[IOTA0 & 16383] = fRec2[1] + fSlow2 * fTemp1;
			output1[i0] = FAUSTFLOAT(fSlow5 * fRec3[IOTA0 & 16383] + fSlow4 * (fConst36 * fRec3[(IOTA0 - iConst35) & 16383] + fConst34 * fRec3[(IOTA0 - iConst32) & 16383] + 0.75f * (fConst29 * fRec3[(IOTA0 - iConst28) & 16383] + fConst27 * fRec3[(IOTA0 - iConst25) & 16383]) + 0.5625f * (fConst22 * fRec3[(IOTA0 - iConst21) & 16383] + fConst20 * fRec3[(IOTA0 - iConst18) & 16383]) + 0.421875f * (fConst15 * fRec3[(IOTA0 - iConst14) & 16383] + fConst13 * fRec3[(IOTA0 - iConst11) & 16383]) + 0.31640625f * (fConst8 * fRec3[(IOTA0 - iConst7) & 16383] + fConst6 * fRec3[(IOTA0 - iConst4) & 16383])));
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFmx_dimension()    { return new Fmx_dimension(); }

class Fmx_harmonicbal : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fRec1[2];
	float fRec2[2];
	float fConst4;
	float fConst5;
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst6;
	float fConst7;
	float fConst8;
	float fRec5[2];
	float fRec6[2];
	float fRec4[2];
	float fConst9;
	float fConst10;
	float fConst11;
	float fRec9[2];
	float fRec10[2];
	float fRec8[2];
	float fConst12;
	float fConst13;
	float fConst14;
	float fRec13[2];
	float fRec14[2];
	float fRec12[2];
	float fConst15;
	float fConst16;
	float fConst17;
	float fRec17[2];
	float fRec18[2];
	float fRec16[2];
	float fConst18;
	float fConst19;
	float fConst20;
	float fRec21[2];
	float fRec22[2];
	float fRec20[2];
	float fRec25[2];
	float fRec26[2];
	float fRec24[2];
	float fRec29[2];
	float fRec30[2];
	float fRec28[2];
	float fRec33[2];
	float fRec34[2];
	float fRec32[2];
	float fRec37[2];
	float fRec38[2];
	float fRec36[2];
	float fRec41[2];
	float fRec42[2];
	float fRec40[2];
	float fRec45[2];
	float fRec46[2];
	float fRec44[2];
 public:
	Fmx_harmonicbal() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(29861.154f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 1.0f;
		fConst3 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst4 = std::exp(-(1.25f / fConst0));
		fConst5 = std::exp(-(2e+01f / fConst0));
		fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(11485.06f / fConst0, 1.5676547f)));
		fConst7 = fConst6 + 1.0f;
		fConst8 = fConst6 * std::min<float>(3.4028235e+38f, 1.0f / (fConst6 * fConst7 + 1.0f));
		fConst9 = std::tan(std::max<float>(0.0f, std::min<float>(4417.3306f / fConst0, 1.5676547f)));
		fConst10 = fConst9 + 1.0f;
		fConst11 = fConst9 * std::min<float>(3.4028235e+38f, 1.0f / (fConst9 * fConst10 + 1.0f));
		fConst12 = std::tan(std::max<float>(0.0f, std::min<float>(1698.9733f / fConst0, 1.5676547f)));
		fConst13 = fConst12 + 1.0f;
		fConst14 = fConst12 * std::min<float>(3.4028235e+38f, 1.0f / (fConst12 * fConst13 + 1.0f));
		fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(653.4513f / fConst0, 1.5676547f)));
		fConst16 = fConst15 + 1.0f;
		fConst17 = fConst15 * std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * fConst16 + 1.0f));
		fConst18 = std::tan(std::max<float>(0.0f, std::min<float>(251.32741f / fConst0, 1.5676547f)));
		fConst19 = fConst18 + 1.0f;
		fConst20 = fConst18 * std::min<float>(3.4028235e+38f, 1.0f / (fConst18 * fConst19 + 1.0f));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.09f);
		fHslider1 = FAUSTFLOAT(0.6f);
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
			fRec5[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec9[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec10[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec8[l8] = 0.0f;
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
			fRec17[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec18[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec16[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec21[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec22[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec20[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec25[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec26[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec24[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec29[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec30[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec28[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec33[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec34[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec32[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec37[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec38[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec36[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec41[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec42[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec40[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec45[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec46[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec44[l35] = 0.0f;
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
	virtual Fmx_harmonicbal* clone() {
		return new Fmx_harmonicbal();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Aim", &fHslider0, FAUSTFLOAT(0.09f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.3f), FAUSTFLOAT(0.00028f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Pull", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0) + 0.01f;
		float fSlow1 = float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fRec1[1] + fConst3 * (fTemp0 - (fRec2[1] + fConst2 * fRec1[1]));
			fRec1[0] = 2.0f * fTemp1 - fRec1[1];
			fRec2[0] = 2.0f * (fRec2[1] + fConst1 * fTemp1) - fRec2[1];
			float fRec3 = fTemp1;
			float fTemp2 = std::fabs(fRec3);
			float fTemp3 = ((fTemp2 > fRec0[1]) ? fConst5 : fConst4);
			fRec0[0] = fTemp2 * (1.0f - fTemp3) + fRec0[1] * fTemp3;
			float fTemp4 = fRec5[1] + fConst8 * (fTemp0 - (fRec6[1] + fConst7 * fRec5[1]));
			fRec5[0] = 2.0f * fTemp4 - fRec5[1];
			fRec6[0] = 2.0f * (fRec6[1] + fConst6 * fTemp4) - fRec6[1];
			float fRec7 = fTemp4;
			float fTemp5 = std::fabs(fRec7);
			float fTemp6 = ((fTemp5 > fRec4[1]) ? fConst5 : fConst4);
			fRec4[0] = fTemp5 * (1.0f - fTemp6) + fRec4[1] * fTemp6;
			float fTemp7 = fRec9[1] + fConst11 * (fTemp0 - (fRec10[1] + fConst10 * fRec9[1]));
			fRec9[0] = 2.0f * fTemp7 - fRec9[1];
			fRec10[0] = 2.0f * (fRec10[1] + fConst9 * fTemp7) - fRec10[1];
			float fRec11 = fTemp7;
			float fTemp8 = std::fabs(fRec11);
			float fTemp9 = ((fTemp8 > fRec8[1]) ? fConst5 : fConst4);
			fRec8[0] = fTemp8 * (1.0f - fTemp9) + fRec8[1] * fTemp9;
			float fTemp10 = fRec13[1] + fConst14 * (fTemp0 - (fRec14[1] + fConst13 * fRec13[1]));
			fRec13[0] = 2.0f * fTemp10 - fRec13[1];
			fRec14[0] = 2.0f * (fRec14[1] + fConst12 * fTemp10) - fRec14[1];
			float fRec15 = fTemp10;
			float fTemp11 = std::fabs(fRec15);
			float fTemp12 = ((fTemp11 > fRec12[1]) ? fConst5 : fConst4);
			fRec12[0] = fTemp11 * (1.0f - fTemp12) + fRec12[1] * fTemp12;
			float fTemp13 = fRec17[1] + fConst17 * (fTemp0 - (fRec18[1] + fConst16 * fRec17[1]));
			fRec17[0] = 2.0f * fTemp13 - fRec17[1];
			fRec18[0] = 2.0f * (fRec18[1] + fConst15 * fTemp13) - fRec18[1];
			float fRec19 = fTemp13;
			float fTemp14 = std::fabs(fRec19);
			float fTemp15 = ((fTemp14 > fRec16[1]) ? fConst5 : fConst4);
			fRec16[0] = fTemp14 * (1.0f - fTemp15) + fRec16[1] * fTemp15;
			float fTemp16 = fRec21[1] + fConst20 * (fTemp0 - (fRec22[1] + fConst19 * fRec21[1]));
			fRec21[0] = 2.0f * fTemp16 - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] + fConst18 * fTemp16) - fRec22[1];
			float fRec23 = fTemp16;
			float fTemp17 = std::fabs(fRec23);
			float fTemp18 = ((fTemp17 > fRec20[1]) ? fConst5 : fConst4);
			fRec20[0] = fTemp17 * (1.0f - fTemp18) + fRec20[1] * fTemp18;
			output0[i0] = FAUSTFLOAT(0.9f * (fRec23 * std::min<float>(4.0f, std::pow(fSlow0 / (fRec20[0] + 0.01f), fSlow1)) + fRec19 * std::min<float>(4.0f, std::pow(fSlow0 / (1.5f * fRec16[0] + 0.01f), fSlow1)) + fRec15 * std::min<float>(4.0f, std::pow(fSlow0 / (2.0f * fRec12[0] + 0.01f), fSlow1)) + fRec11 * std::min<float>(4.0f, std::pow(fSlow0 / (2.5f * fRec8[0] + 0.01f), fSlow1)) + fRec7 * std::min<float>(4.0f, std::pow(fSlow0 / (3.0f * fRec4[0] + 0.01f), fSlow1)) + fRec3 * std::min<float>(4.0f, std::pow(fSlow0 / (3.5f * fRec0[0] + 0.01f), fSlow1))));
			float fTemp19 = float(input1[i0]);
			float fTemp20 = fRec25[1] + fConst3 * (fTemp19 - (fRec26[1] + fConst2 * fRec25[1]));
			fRec25[0] = 2.0f * fTemp20 - fRec25[1];
			fRec26[0] = 2.0f * (fRec26[1] + fConst1 * fTemp20) - fRec26[1];
			float fRec27 = fTemp20;
			float fTemp21 = std::fabs(fRec27);
			float fTemp22 = ((fTemp21 > fRec24[1]) ? fConst5 : fConst4);
			fRec24[0] = fTemp21 * (1.0f - fTemp22) + fRec24[1] * fTemp22;
			float fTemp23 = fRec29[1] + fConst8 * (fTemp19 - (fRec30[1] + fConst7 * fRec29[1]));
			fRec29[0] = 2.0f * fTemp23 - fRec29[1];
			fRec30[0] = 2.0f * (fRec30[1] + fConst6 * fTemp23) - fRec30[1];
			float fRec31 = fTemp23;
			float fTemp24 = std::fabs(fRec31);
			float fTemp25 = ((fTemp24 > fRec28[1]) ? fConst5 : fConst4);
			fRec28[0] = fTemp24 * (1.0f - fTemp25) + fRec28[1] * fTemp25;
			float fTemp26 = fRec33[1] + fConst11 * (fTemp19 - (fRec34[1] + fConst10 * fRec33[1]));
			fRec33[0] = 2.0f * fTemp26 - fRec33[1];
			fRec34[0] = 2.0f * (fRec34[1] + fConst9 * fTemp26) - fRec34[1];
			float fRec35 = fTemp26;
			float fTemp27 = std::fabs(fRec35);
			float fTemp28 = ((fTemp27 > fRec32[1]) ? fConst5 : fConst4);
			fRec32[0] = fTemp27 * (1.0f - fTemp28) + fRec32[1] * fTemp28;
			float fTemp29 = fRec37[1] + fConst14 * (fTemp19 - (fRec38[1] + fConst13 * fRec37[1]));
			fRec37[0] = 2.0f * fTemp29 - fRec37[1];
			fRec38[0] = 2.0f * (fRec38[1] + fConst12 * fTemp29) - fRec38[1];
			float fRec39 = fTemp29;
			float fTemp30 = std::fabs(fRec39);
			float fTemp31 = ((fTemp30 > fRec36[1]) ? fConst5 : fConst4);
			fRec36[0] = fTemp30 * (1.0f - fTemp31) + fRec36[1] * fTemp31;
			float fTemp32 = fRec41[1] + fConst17 * (fTemp19 - (fRec42[1] + fConst16 * fRec41[1]));
			fRec41[0] = 2.0f * fTemp32 - fRec41[1];
			fRec42[0] = 2.0f * (fRec42[1] + fConst15 * fTemp32) - fRec42[1];
			float fRec43 = fTemp32;
			float fTemp33 = std::fabs(fRec43);
			float fTemp34 = ((fTemp33 > fRec40[1]) ? fConst5 : fConst4);
			fRec40[0] = fTemp33 * (1.0f - fTemp34) + fRec40[1] * fTemp34;
			float fTemp35 = fRec45[1] + fConst20 * (fTemp19 - (fRec46[1] + fConst19 * fRec45[1]));
			fRec45[0] = 2.0f * fTemp35 - fRec45[1];
			fRec46[0] = 2.0f * (fRec46[1] + fConst18 * fTemp35) - fRec46[1];
			float fRec47 = fTemp35;
			float fTemp36 = std::fabs(fRec47);
			float fTemp37 = ((fTemp36 > fRec44[1]) ? fConst5 : fConst4);
			fRec44[0] = fTemp36 * (1.0f - fTemp37) + fRec44[1] * fTemp37;
			output1[i0] = FAUSTFLOAT(0.9f * (fRec47 * std::min<float>(4.0f, std::pow(fSlow0 / (fRec44[0] + 0.01f), fSlow1)) + fRec43 * std::min<float>(4.0f, std::pow(fSlow0 / (1.5f * fRec40[0] + 0.01f), fSlow1)) + fRec39 * std::min<float>(4.0f, std::pow(fSlow0 / (2.0f * fRec36[0] + 0.01f), fSlow1)) + fRec35 * std::min<float>(4.0f, std::pow(fSlow0 / (2.5f * fRec32[0] + 0.01f), fSlow1)) + fRec31 * std::min<float>(4.0f, std::pow(fSlow0 / (3.0f * fRec28[0] + 0.01f), fSlow1)) + fRec27 * std::min<float>(4.0f, std::pow(fSlow0 / (3.5f * fRec24[0] + 0.01f), fSlow1))));
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec4[1] = fRec4[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec8[1] = fRec8[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec12[1] = fRec12[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec16[1] = fRec16[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec20[1] = fRec20[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec28[1] = fRec28[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec32[1] = fRec32[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec36[1] = fRec36[0];
			fRec41[1] = fRec41[0];
			fRec42[1] = fRec42[0];
			fRec40[1] = fRec40[0];
			fRec45[1] = fRec45[0];
			fRec46[1] = fRec46[0];
			fRec44[1] = fRec44[0];
		}
	}
};
dsp* makeFmx_harmonicbal()    { return new Fmx_harmonicbal(); }

class Fmx_sideshape : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst2;
	float fConst3;
	FAUSTFLOAT fHslider1;
	float fConst4;
	float fRec5[2];
	float fRec6[2];
	float fRec2[2];
	float fRec3[2];
	float fConst6;
	float fConst7;
	float fConst8;
	float fRec0[2];
	float fRec9[2];
	FAUSTFLOAT fHslider2;
 public:
	Fmx_sideshape() {}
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
		float fConst1 = std::max<float>(0.001f, std::min<float>(1.8e+03f, 0.499f * fConst0)) / fConst0;
		fConst2 = 9424.778f / (fConst0 * std::sin(6.2831855f * fConst1));
		fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst1, 1.5676547f)));
		fConst4 = 3.1415927f / fConst0;
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(21991.148f / fConst0, 1.5676547f)));
		fConst6 = std::min<float>(3.4028235e+38f, 1.0f / (fConst5 + 1.0f));
		fConst7 = fConst5 * fConst6;
		fConst8 = 2.0f * fConst7;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.0f);
		fHslider1 = FAUSTFLOAT(1.6e+02f);
		fHslider2 = FAUSTFLOAT(5.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec5[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec6[l1] = 0.0f;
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
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec9[l5] = 0.0f;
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
	virtual Fmx_sideshape* clone() {
		return new Fmx_sideshape();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Side low cut", &fHslider1, FAUSTFLOAT(1.6e+02f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(0.57f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Side middle", &fHslider0, FAUSTFLOAT(3.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Side top", &fHslider2, FAUSTFLOAT(5.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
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
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * float(fHslider1), 1.5676547f)));
		float fSlow7 = fSlow6 + 1.4142135f;
		float fSlow8 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 * fSlow7 + 1.0f));
		float fSlow9 = 2.0f * fSlow8;
		float fSlow10 = 2.0f * fSlow6;
		float fSlow11 = ((iSlow1) ? fSlow2 : fConst2);
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider2));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = 0.5f * (fTemp1 + fTemp0);
			float fTemp3 = 0.5f * (fTemp1 - fTemp0);
			float fTemp4 = fTemp3 - (fSlow7 * fRec5[1] + fRec6[1]);
			fRec5[0] = fRec5[1] + fSlow9 * fTemp4;
			float fTemp5 = fRec5[1] + fSlow8 * fTemp4;
			fRec6[0] = fRec6[1] + fSlow10 * fTemp5;
			float fRec7 = fTemp5;
			float fRec8 = fRec6[1] + fSlow6 * fTemp5;
			float fTemp6 = fTemp3 - (fRec8 + 1.4142135f * fRec7 + (fSlow3 * fRec2[1] + (fConst3 * fSlow5 * fRec2[1] + fRec3[1]) / fSlow5) / fSlow5);
			float fTemp7 = fRec2[1] + fConst3 * fSlow5 * fTemp6 * fSlow4;
			fRec2[0] = 2.0f * fTemp7 - fRec2[1];
			float fTemp8 = fRec3[1] + fConst3 * fSlow5 * fTemp7;
			fRec3[0] = 2.0f * fTemp8 - fRec3[1];
			float fRec4 = fTemp6 * fSlow4 + (fTemp7 * fSlow11 + fTemp8 / fSlow5) / fSlow5;
			float fTemp9 = fRec4 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst8 * fTemp9;
			float fRec1 = fRec0[1] + fConst7 * fTemp9;
			float fTemp10 = fRec4 - fRec9[1];
			fRec9[0] = fRec9[1] + fConst8 * fTemp10;
			float fRec10 = fConst6 * fTemp10;
			float fTemp11 = fSlow12 * fRec10;
			output0[i0] = FAUSTFLOAT(fTemp11 + fRec1 + fTemp2);
			output1[i0] = FAUSTFLOAT(fTemp2 - (fRec1 + fTemp11));
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec9[1] = fRec9[0];
		}
	}
};
dsp* makeFmx_sideshape()    { return new Fmx_sideshape(); }

class Fmx_unmask : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	float fRec2[2];
	float fConst2;
	float fConst3;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fRec5[2];
	float fRec6[2];
	float fRec4[2];
 public:
	Fmx_unmask() {}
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
		fConst3 = std::exp(-(1e+02f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.2e+02f);
		fHslider1 = FAUSTFLOAT(8.0f);
		fHslider2 = FAUSTFLOAT(0.75f);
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
			fRec5[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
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
	virtual Fmx_unmask* clone() {
		return new Fmx_unmask();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Mud", &fHslider0, FAUSTFLOAT(3.2e+02f), FAUSTFLOAT(1.2e+02f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(0.78f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Sensitivity", &fHslider1, FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Clear", &fHslider2, FAUSTFLOAT(0.75f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = -0.90909094f - fSlow0;
		float fSlow2 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * (fSlow0 + 0.90909094f) + 1.0f));
		float fSlow3 = float(fHslider1);
		float fSlow4 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fRec1[1] + fSlow2 * (fTemp0 + fSlow1 * fRec1[1] - fRec2[1]);
			fRec1[0] = 2.0f * fTemp1 - fRec1[1];
			fRec2[0] = 2.0f * (fRec2[1] + fSlow0 * fTemp1) - fRec2[1];
			float fRec3 = fTemp1;
			float fTemp2 = std::fabs(fRec3);
			float fTemp3 = ((fTemp2 > fRec0[1]) ? fConst3 : fConst2);
			fRec0[0] = fTemp2 * (1.0f - fTemp3) + fRec0[1] * fTemp3;
			output0[i0] = FAUSTFLOAT(fTemp0 - fSlow4 * fRec3 * std::min<float>(1.0f, fSlow3 * fRec0[0]));
			float fTemp4 = float(input1[i0]);
			float fTemp5 = fRec5[1] + fSlow2 * (fTemp4 + fSlow1 * fRec5[1] - fRec6[1]);
			fRec5[0] = 2.0f * fTemp5 - fRec5[1];
			fRec6[0] = 2.0f * (fRec6[1] + fSlow0 * fTemp5) - fRec6[1];
			float fRec7 = fTemp5;
			float fTemp6 = std::fabs(fRec7);
			float fTemp7 = ((fTemp6 > fRec4[1]) ? fConst3 : fConst2);
			fRec4[0] = fTemp6 * (1.0f - fTemp7) + fRec4[1] * fTemp7;
			output1[i0] = FAUSTFLOAT(fTemp4 - fSlow4 * fRec7 * std::min<float>(1.0f, fSlow3 * fRec4[0]));
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec4[1] = fRec4[0];
		}
	}
};
dsp* makeFmx_unmask()    { return new Fmx_unmask(); }

class Fmx_monoverb : public dsp {
 private:
	int IOTA0;
	float fVec0[512];
	int fSampleRate;
	int iConst3;
	float fConst5;
	int iConst6;
	float fConst7;
	float fRec10[2];
	float fVec1[8192];
	int iConst10;
	float fConst12;
	int iConst13;
	float fConst14;
	FAUSTFLOAT fHslider0;
	float fConst15;
	float fRec8[2];
	FAUSTFLOAT fHslider1;
	float fVec2[1024];
	int iConst18;
	float fConst20;
	int iConst21;
	float fConst22;
	float fRec14[2];
	float fVec3[8192];
	int iConst25;
	float fConst27;
	int iConst28;
	float fConst29;
	float fRec12[2];
	float fVec4[1024];
	int iConst32;
	float fConst34;
	int iConst35;
	float fConst36;
	float fRec18[2];
	float fVec5[8192];
	int iConst39;
	float fConst41;
	int iConst42;
	float fConst43;
	float fRec16[2];
	float fVec6[256];
	int iConst46;
	float fConst48;
	int iConst49;
	float fConst50;
	float fRec22[2];
	float fVec7[4096];
	int iConst53;
	float fConst55;
	int iConst56;
	float fConst57;
	float fRec20[2];
	float fVec8[2048];
	int iConst60;
	float fConst62;
	int iConst63;
	float fConst64;
	float fRec26[2];
	float fVec9[16384];
	int iConst67;
	float fConst69;
	int iConst70;
	float fConst71;
	float fRec24[2];
	float fVec10[2048];
	int iConst74;
	float fConst76;
	int iConst77;
	float fConst78;
	float fRec30[2];
	float fVec11[8192];
	int iConst81;
	float fConst83;
	int iConst84;
	float fConst85;
	float fRec28[2];
	float fVec12[1024];
	int iConst88;
	float fConst90;
	int iConst91;
	float fConst92;
	float fRec34[2];
	float fVec13[8192];
	int iConst95;
	float fConst97;
	int iConst98;
	float fConst99;
	float fRec32[2];
	float fVec14[2048];
	int iConst102;
	float fConst104;
	int iConst105;
	float fConst106;
	float fRec38[2];
	float fVec15[16384];
	int iConst109;
	float fConst111;
	int iConst112;
	float fConst113;
	float fRec36[2];
	float fRec0[2];
	float fRec1[2];
	float fRec2[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	FAUSTFLOAT fHslider2;
 public:
	Fmx_monoverb() {}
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
		float fConst8 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.022761313f * fConst0));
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
		float fConst23 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.026331104f * fConst0));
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
		float fConst37 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.03629805f * fConst0));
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
		float fConst51 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.0191f * fConst0));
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
		float fConst65 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.050035283f * fConst0));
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
		float fConst79 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.041988824f * fConst0));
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
		float fConst93 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.031374544f * fConst0));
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
		float fConst107 = std::max<float>(0.0f, std::min<float>(6.5e+04f, 0.05788435f * fConst0));
		int iConst108 = int(std::min<float>(65537.0f, fConst107));
		iConst109 = std::min<int>(65537, std::max<int>(0, iConst108 + 1));
		float fConst110 = std::floor(fConst107);
		fConst111 = fConst107 - fConst110;
		iConst112 = std::min<int>(65537, std::max<int>(0, iConst108));
		fConst113 = fConst110 + (1.0f - fConst107);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5e+03f);
		fHslider1 = FAUSTFLOAT(1.6f);
		fHslider2 = FAUSTFLOAT(0.35f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 512; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec10[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 8192; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec8[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 1024; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec14[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 8192; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec12[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 1024; l8 = l8 + 1) {
			fVec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec18[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 8192; l10 = l10 + 1) {
			fVec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec16[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 256; l12 = l12 + 1) {
			fVec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec22[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 4096; l14 = l14 + 1) {
			fVec7[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec20[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2048; l16 = l16 + 1) {
			fVec8[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec26[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 16384; l18 = l18 + 1) {
			fVec9[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec24[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2048; l20 = l20 + 1) {
			fVec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec30[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 8192; l22 = l22 + 1) {
			fVec11[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec28[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 1024; l24 = l24 + 1) {
			fVec12[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec34[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 8192; l26 = l26 + 1) {
			fVec13[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec32[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2048; l28 = l28 + 1) {
			fVec14[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec38[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 16384; l30 = l30 + 1) {
			fVec15[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec36[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec0[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec1[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec2[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec3[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec4[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec5[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec6[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec7[l39] = 0.0f;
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
	virtual Fmx_monoverb* clone() {
		return new Fmx_monoverb();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider1, FAUSTFLOAT(1.6f), FAUSTFLOAT(0.2f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0058f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(5e+03f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.1f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Level", &fHslider2, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow4 = std::pow(0.001f, 0.022761313f / fSlow3);
		float fSlow5 = std::pow(0.001f, 0.026331104f / fSlow3);
		float fSlow6 = std::pow(0.001f, 0.03629805f / fSlow3);
		float fSlow7 = std::pow(0.001f, 0.0191f / fSlow3);
		float fSlow8 = std::pow(0.001f, 0.050035283f / fSlow3);
		float fSlow9 = std::pow(0.001f, 0.041988824f / fSlow3);
		float fSlow10 = std::pow(0.001f, 0.031374544f / fSlow3);
		float fSlow11 = std::pow(0.001f, 0.05788435f / fSlow3);
		float fSlow12 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = fTemp1 + fTemp0;
			float fTemp3 = fTemp2 - 0.6f * fRec10[1];
			fVec0[IOTA0 & 511] = fTemp3;
			fRec10[0] = fConst7 * fVec0[(IOTA0 - iConst6) & 511] + fConst5 * fVec0[(IOTA0 - iConst3) & 511];
			float fRec11 = 0.6f * fTemp3;
			float fTemp4 = fRec10[1] + fRec11 + fRec1[1];
			fVec1[IOTA0 & 8191] = fTemp4;
			float fTemp5 = fConst14 * fVec1[(IOTA0 - iConst13) & 8191] + fConst12 * fVec1[(IOTA0 - iConst10) & 8191] - fRec8[1];
			fRec8[0] = fRec8[1] + fSlow2 * fTemp5;
			float fRec9 = fRec8[1] + fSlow1 * fTemp5;
			float fTemp6 = fSlow4 * fRec9;
			float fTemp7 = fTemp2 - 0.6f * fRec14[1];
			fVec2[IOTA0 & 1023] = fTemp7;
			fRec14[0] = fConst22 * fVec2[(IOTA0 - iConst21) & 1023] + fConst20 * fVec2[(IOTA0 - iConst18) & 1023];
			float fRec15 = 0.6f * fTemp7;
			float fTemp8 = fRec14[1] + fRec15 + fRec2[1];
			fVec3[IOTA0 & 8191] = fTemp8;
			float fTemp9 = fConst29 * fVec3[(IOTA0 - iConst28) & 8191] + fConst27 * fVec3[(IOTA0 - iConst25) & 8191] - fRec12[1];
			fRec12[0] = fRec12[1] + fSlow2 * fTemp9;
			float fRec13 = fRec12[1] + fSlow1 * fTemp9;
			float fTemp10 = fSlow5 * fRec13;
			float fTemp11 = fTemp2 - 0.6f * fRec18[1];
			fVec4[IOTA0 & 1023] = fTemp11;
			fRec18[0] = fConst36 * fVec4[(IOTA0 - iConst35) & 1023] + fConst34 * fVec4[(IOTA0 - iConst32) & 1023];
			float fRec19 = 0.6f * fTemp11;
			float fTemp12 = fRec18[1] + fRec19 + fRec4[1];
			fVec5[IOTA0 & 8191] = fTemp12;
			float fTemp13 = fConst43 * fVec5[(IOTA0 - iConst42) & 8191] + fConst41 * fVec5[(IOTA0 - iConst39) & 8191] - fRec16[1];
			fRec16[0] = fRec16[1] + fSlow2 * fTemp13;
			float fRec17 = fRec16[1] + fSlow1 * fTemp13;
			float fTemp14 = fSlow6 * fRec17;
			float fTemp15 = fTemp2 - 0.6f * fRec22[1];
			fVec6[IOTA0 & 255] = fTemp15;
			fRec22[0] = fConst50 * fVec6[(IOTA0 - iConst49) & 255] + fConst48 * fVec6[(IOTA0 - iConst46) & 255];
			float fRec23 = 0.6f * fTemp15;
			float fTemp16 = fRec22[1] + fRec23 + fRec0[1];
			fVec7[IOTA0 & 4095] = fTemp16;
			float fTemp17 = fConst57 * fVec7[(IOTA0 - iConst56) & 4095] + fConst55 * fVec7[(IOTA0 - iConst53) & 4095] - fRec20[1];
			fRec20[0] = fRec20[1] + fSlow2 * fTemp17;
			float fRec21 = fRec20[1] + fSlow1 * fTemp17;
			float fTemp18 = fSlow7 * fRec21;
			float fTemp19 = fTemp18 + fTemp14;
			float fTemp20 = fTemp2 - 0.6f * fRec26[1];
			fVec8[IOTA0 & 2047] = fTemp20;
			fRec26[0] = fConst64 * fVec8[(IOTA0 - iConst63) & 2047] + fConst62 * fVec8[(IOTA0 - iConst60) & 2047];
			float fRec27 = 0.6f * fTemp20;
			float fTemp21 = fRec26[1] + fRec27 + fRec6[1];
			fVec9[IOTA0 & 16383] = fTemp21;
			float fTemp22 = fConst71 * fVec9[(IOTA0 - iConst70) & 16383] + fConst69 * fVec9[(IOTA0 - iConst67) & 16383] - fRec24[1];
			fRec24[0] = fRec24[1] + fSlow2 * fTemp22;
			float fRec25 = fRec24[1] + fSlow1 * fTemp22;
			float fTemp23 = fSlow8 * fRec25;
			float fTemp24 = fTemp23 + fTemp19 + fTemp10;
			float fTemp25 = fTemp2 - 0.6f * fRec30[1];
			fVec10[IOTA0 & 2047] = fTemp25;
			fRec30[0] = fConst78 * fVec10[(IOTA0 - iConst77) & 2047] + fConst76 * fVec10[(IOTA0 - iConst74) & 2047];
			float fRec31 = 0.6f * fTemp25;
			float fTemp26 = fRec30[1] + fRec31 + fRec5[1];
			fVec11[IOTA0 & 8191] = fTemp26;
			float fTemp27 = fConst85 * fVec11[(IOTA0 - iConst84) & 8191] + fConst83 * fVec11[(IOTA0 - iConst81) & 8191] - fRec28[1];
			fRec28[0] = fRec28[1] + fSlow2 * fTemp27;
			float fRec29 = fRec28[1] + fSlow1 * fTemp27;
			float fTemp28 = fSlow9 * fRec29;
			float fTemp29 = fTemp2 - 0.6f * fRec34[1];
			fVec12[IOTA0 & 1023] = fTemp29;
			fRec34[0] = fConst92 * fVec12[(IOTA0 - iConst91) & 1023] + fConst90 * fVec12[(IOTA0 - iConst88) & 1023];
			float fRec35 = 0.6f * fTemp29;
			float fTemp30 = fRec34[1] + fRec35 + fRec3[1];
			fVec13[IOTA0 & 8191] = fTemp30;
			float fTemp31 = fConst99 * fVec13[(IOTA0 - iConst98) & 8191] + fConst97 * fVec13[(IOTA0 - iConst95) & 8191] - fRec32[1];
			fRec32[0] = fRec32[1] + fSlow2 * fTemp31;
			float fRec33 = fRec32[1] + fSlow1 * fTemp31;
			float fTemp32 = fSlow10 * fRec33;
			float fTemp33 = fTemp2 - 0.6f * fRec38[1];
			fVec14[IOTA0 & 2047] = fTemp33;
			fRec38[0] = fConst106 * fVec14[(IOTA0 - iConst105) & 2047] + fConst104 * fVec14[(IOTA0 - iConst102) & 2047];
			float fRec39 = 0.6f * fTemp33;
			float fTemp34 = fRec38[1] + fRec39 + fRec7[1];
			fVec15[IOTA0 & 16383] = fTemp34;
			float fTemp35 = fConst113 * fVec15[(IOTA0 - iConst112) & 16383] + fConst111 * fVec15[(IOTA0 - iConst109) & 16383] - fRec36[1];
			fRec36[0] = fRec36[1] + fSlow2 * fTemp35;
			float fRec37 = fRec36[1] + fSlow1 * fTemp35;
			float fTemp36 = fSlow11 * fRec37;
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
			float fTemp42 = fSlow12 * (fRec0[0] + fRec2[0] + fRec4[0] + fRec6[0] - (fRec1[0] + fRec3[0] + fRec5[0] + fRec7[0]));
			output0[i0] = FAUSTFLOAT(fTemp1 + fTemp42);
			output1[i0] = FAUSTFLOAT(fTemp0 - fTemp42);
			IOTA0 = IOTA0 + 1;
			fRec10[1] = fRec10[0];
			fRec8[1] = fRec8[0];
			fRec14[1] = fRec14[0];
			fRec12[1] = fRec12[0];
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
dsp* makeFmx_monoverb()    { return new Fmx_monoverb(); }

/* link with : "" */
class Fmx_vintageeq : public dsp {
 private:
	float fConst0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst4;
	float fConst5;
	FAUSTFLOAT fHslider1;
	float fConst7;
	float fConst8;
	float fConst10;
	float fConst11;
	float fConst12;
	float fRec8[2];
	FAUSTFLOAT fHslider2;
	float fRec10[2];
	float fRec5[2];
	float fRec6[2];
	float fRec2[2];
	float fRec3[2];
	float fConst14;
	float fConst15;
	float fConst16;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	float fRec12[2];
	float fRec22[2];
	float fRec24[2];
	float fRec19[2];
	float fRec20[2];
	float fRec16[2];
	float fRec17[2];
	float fRec14[2];
	float fRec26[2];
 public:
	Fmx_vintageeq() {}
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
		fConst0 = tanhf(0.05f);
		float fConst1 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst2 = 0.499f * fConst1;
		float fConst3 = std::max<float>(0.001f, std::min<float>(3e+03f, fConst2)) / fConst1;
		fConst4 = 18849.557f / (fConst1 * std::sin(6.2831855f * fConst3));
		fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst3, 1.5676547f)));
		float fConst6 = std::max<float>(0.001f, std::min<float>(5e+02f, fConst2)) / fConst1;
		fConst7 = 3769.9111f / (fConst1 * std::sin(6.2831855f * fConst6));
		fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst6, 1.5676547f)));
		float fConst9 = std::tan(std::max<float>(0.0f, std::min<float>(345.5752f / fConst1, 1.5676547f)));
		fConst10 = std::min<float>(3.4028235e+38f, 1.0f / (fConst9 + 1.0f));
		fConst11 = fConst9 * fConst10;
		fConst12 = 2.0f * fConst11;
		float fConst13 = std::tan(std::max<float>(0.0f, std::min<float>(28274.334f / fConst1, 1.5676547f)));
		fConst14 = std::min<float>(3.4028235e+38f, 1.0f / (fConst13 + 1.0f));
		fConst15 = fConst13 * fConst14;
		fConst16 = 2.0f * fConst15;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.0f);
		fHslider1 = FAUSTFLOAT(-2.0f);
		fHslider2 = FAUSTFLOAT(4.0f);
		fHslider3 = FAUSTFLOAT(3.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec8[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec10[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec5[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec6[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec12[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec22[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec24[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec19[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec20[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec16[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec17[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec14[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec26[l15] = 0.0f;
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
	virtual Fmx_vintageeq* clone() {
		return new Fmx_vintageeq();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Bottom", &fHslider2, FAUSTFLOAT(4.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Body", &fHslider1, FAUSTFLOAT(-2.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Bite", &fHslider0, FAUSTFLOAT(2.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Top", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = fConst4 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0));
		float fSlow3 = ((iSlow1) ? fConst4 : fSlow2);
		float fSlow4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst5 * (fConst5 + fSlow3) + 1.0f));
		float fSlow5 = std::max<float>(std::fabs(fSlow3), 1.0f);
		float fSlow6 = float(fHslider1);
		int iSlow7 = fSlow6 > 0.0f;
		float fSlow8 = fConst7 * std::pow(1e+01f, 0.05f * std::fabs(fSlow6));
		float fSlow9 = ((iSlow7) ? fConst7 : fSlow8);
		float fSlow10 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst8 + fSlow9) + 1.0f));
		float fSlow11 = std::max<float>(std::fabs(fSlow9), 1.0f);
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow13 = ((iSlow7) ? fSlow8 : fConst7);
		float fSlow14 = ((iSlow1) ? fSlow2 : fConst4);
		float fSlow15 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow16 = fSlow11 * fSlow10;
		float fSlow17 = fSlow5 * fSlow4;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - fRec8[1];
			fRec8[0] = fRec8[1] + fConst12 * fTemp1;
			float fRec9 = fRec8[1] + fConst11 * fTemp1;
			float fTemp2 = fTemp0 - fRec10[1];
			fRec10[0] = fRec10[1] + fConst12 * fTemp2;
			float fRec11 = fConst10 * fTemp2;
			float fTemp3 = tanhf(fRec11 + fSlow12 * fRec9 + 0.05f) - (fSlow9 * fRec5[1] + (fConst8 * fSlow11 * fRec5[1] + fRec6[1]) / fSlow11) / fSlow11 - fConst0;
			float fTemp4 = fRec5[1] + fConst8 * fSlow11 * fTemp3 * fSlow10;
			fRec5[0] = 2.0f * fTemp4 - fRec5[1];
			float fTemp5 = fRec6[1] + fConst8 * fSlow11 * fTemp4;
			fRec6[0] = 2.0f * fTemp5 - fRec6[1];
			float fRec7 = fTemp3 * fSlow10 + (fTemp4 * fSlow13 + fTemp5 / fSlow11) / fSlow11;
			float fTemp6 = tanhf(fRec7 + 0.05f) - (fSlow3 * fRec2[1] + (fConst5 * fSlow5 * fRec2[1] + fRec3[1]) / fSlow5) / fSlow5 - fConst0;
			float fTemp7 = fRec2[1] + fConst5 * fSlow5 * fTemp6 * fSlow4;
			fRec2[0] = 2.0f * fTemp7 - fRec2[1];
			float fTemp8 = fRec3[1] + fConst5 * fSlow5 * fTemp7;
			fRec3[0] = 2.0f * fTemp8 - fRec3[1];
			float fRec4 = fTemp6 * fSlow4 + (fTemp7 * fSlow14 + fTemp8 / fSlow5) / fSlow5;
			float fTemp9 = tanhf(fRec4 + 0.05f);
			float fTemp10 = fTemp9 - fRec0[1] - fConst0;
			fRec0[0] = fRec0[1] + fConst16 * fTemp10;
			float fRec1 = fConst14 * fTemp10;
			float fTemp11 = fTemp9 - fRec12[1] - fConst0;
			fRec12[0] = fRec12[1] + fConst16 * fTemp11;
			float fRec13 = fRec12[1] + fConst15 * fTemp11;
			output0[i0] = FAUSTFLOAT(fRec13 + fSlow15 * fRec1);
			float fTemp12 = float(input1[i0]);
			float fTemp13 = fTemp12 - fRec22[1];
			fRec22[0] = fRec22[1] + fConst12 * fTemp13;
			float fRec23 = fRec22[1] + fConst11 * fTemp13;
			float fTemp14 = fTemp12 - fRec24[1];
			fRec24[0] = fRec24[1] + fConst12 * fTemp14;
			float fRec25 = fConst10 * fTemp14;
			float fTemp15 = tanhf(fRec25 + fSlow12 * fRec23 + 0.05f) - (fSlow9 * fRec19[1] + (fConst8 * fSlow11 * fRec19[1] + fRec20[1]) / fSlow11) / fSlow11 - fConst0;
			float fTemp16 = fRec19[1] + fConst8 * fSlow16 * fTemp15;
			fRec19[0] = 2.0f * fTemp16 - fRec19[1];
			float fTemp17 = fRec20[1] + fConst8 * fSlow11 * fTemp16;
			fRec20[0] = 2.0f * fTemp17 - fRec20[1];
			float fRec21 = fSlow10 * fTemp15 + (fSlow13 * fTemp16 + fTemp17 / fSlow11) / fSlow11;
			float fTemp18 = tanhf(fRec21 + 0.05f) - (fSlow3 * fRec16[1] + (fConst5 * fSlow5 * fRec16[1] + fRec17[1]) / fSlow5) / fSlow5 - fConst0;
			float fTemp19 = fRec16[1] + fConst5 * fSlow17 * fTemp18;
			fRec16[0] = 2.0f * fTemp19 - fRec16[1];
			float fTemp20 = fRec17[1] + fConst5 * fSlow5 * fTemp19;
			fRec17[0] = 2.0f * fTemp20 - fRec17[1];
			float fRec18 = fSlow4 * fTemp18 + (fSlow14 * fTemp19 + fTemp20 / fSlow5) / fSlow5;
			float fTemp21 = tanhf(fRec18 + 0.05f);
			float fTemp22 = fTemp21 - fRec14[1] - fConst0;
			fRec14[0] = fRec14[1] + fConst16 * fTemp22;
			float fRec15 = fConst14 * fTemp22;
			float fTemp23 = fTemp21 - fRec26[1] - fConst0;
			fRec26[0] = fRec26[1] + fConst16 * fTemp23;
			float fRec27 = fRec26[1] + fConst15 * fTemp23;
			output1[i0] = FAUSTFLOAT(fRec27 + fSlow15 * fRec15);
			fRec8[1] = fRec8[0];
			fRec10[1] = fRec10[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec12[1] = fRec12[0];
			fRec22[1] = fRec22[0];
			fRec24[1] = fRec24[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec14[1] = fRec14[0];
			fRec26[1] = fRec26[0];
		}
	}
};
dsp* makeFmx_vintageeq()    { return new Fmx_vintageeq(); }
