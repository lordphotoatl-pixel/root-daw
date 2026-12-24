// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

static float Fe_induct_faustpower2_f(float value) {
	return value * value;
}
class Fe_induct : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	FAUSTFLOAT fEntry0;
	float fRec5[2];
	float fRec6[2];
	FAUSTFLOAT fHslider2;
	float fRec2[2];
	float fRec3[2];
	float fConst6;
	float fConst7;
	float fConst8;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	float fRec9[2];
	float fRec16[2];
	float fRec17[2];
	float fRec13[2];
	float fRec14[2];
	float fRec11[2];
	float fRec20[2];
 public:
	Fe_induct() {}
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
		fConst3 = 8796.459f / fConst0;
		fConst4 = 3.1415927f / fConst0;
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(37699.113f / fConst0, 1.5676547f)));
		fConst6 = std::min<float>(3.4028235e+38f, 1.0f / (fConst5 + 1.0f));
		fConst7 = fConst5 * fConst6;
		fConst8 = 2.0f * fConst7;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.0f);
		fHslider1 = FAUSTFLOAT(1.6e+03f);
		fEntry0 = FAUSTFLOAT(2.0f);
		fHslider2 = FAUSTFLOAT(3.0f);
		fHslider3 = FAUSTFLOAT(3.0f);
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
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec16[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec17[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec13[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec14[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec11[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec20[l11] = 0.0f;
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
	virtual Fe_induct* clone() {
		return new Fe_induct();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Low", &fHslider2, FAUSTFLOAT(3.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fEntry0, "2", "");
		ui_interface->declare(&fEntry0, "style", "menu{'35':0;'60':1;'110':2;'220':3}");
		ui_interface->addNumEntry("Low at", &fEntry0, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Mid", &fHslider0, FAUSTFLOAT(2.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Mid at", &fHslider1, FAUSTFLOAT(1.6e+03f), FAUSTFLOAT(3.5e+02f), FAUSTFLOAT(7.2e+03f), FAUSTFLOAT(6.85f));
		ui_interface->declare(&fHslider3, "5", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("High", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(-15.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.03f));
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
		float fSlow10 = float(fEntry0);
		float fSlow11 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * float(((fSlow10 >= 2.0f) ? ((fSlow10 >= 3.0f) ? 220 : 110) : ((fSlow10 >= 1.0f) ? 60 : 35))), 1.5676547f)));
		float fSlow12 = fSlow11 + 1.4142135f;
		float fSlow13 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow11 * fSlow12 + 1.0f));
		float fSlow14 = 1.0f - std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow15 = ((iSlow1) ? fSlow4 : fSlow5);
		float fSlow16 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow17 = fSlow11 * fSlow13;
		float fSlow18 = fSlow9 * fSlow8;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fSlow11 * (fTemp0 - (fSlow12 * fRec5[1] + fRec6[1])) * fSlow13;
			fRec5[0] = fRec5[1] + 2.0f * fTemp1;
			float fTemp2 = fRec5[1] + fTemp1;
			float fTemp3 = fSlow11 * fTemp2;
			fRec6[0] = fRec6[1] + 2.0f * fTemp3;
			float fRec7 = fTemp2;
			float fRec8 = fRec6[1] + fTemp3;
			float fTemp4 = fTemp0 - (1.4142135f * fRec7 + fSlow14 * fRec8 + (fSlow6 * fRec2[1] + (fSlow7 * fSlow9 * fRec2[1] + fRec3[1]) / fSlow9) / fSlow9);
			float fTemp5 = fRec2[1] + fSlow7 * fSlow9 * fTemp4 * fSlow8;
			fRec2[0] = 2.0f * fTemp5 - fRec2[1];
			float fTemp6 = fRec3[1] + fSlow7 * fSlow9 * fTemp5;
			fRec3[0] = 2.0f * fTemp6 - fRec3[1];
			float fRec4 = fTemp4 * fSlow8 + (fTemp5 * fSlow15 + fTemp6 / fSlow9) / fSlow9;
			float fTemp7 = fRec4 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst8 * fTemp7;
			float fRec1 = fConst6 * fTemp7;
			float fTemp8 = fRec4 - fRec9[1];
			fRec9[0] = fRec9[1] + fConst8 * fTemp8;
			float fRec10 = fRec9[1] + fConst7 * fTemp8;
			float fTemp9 = fRec10 + fSlow16 * fRec1;
			output0[i0] = FAUSTFLOAT(1.1f * fTemp9 * (0.9f - 0.08748f * Fe_induct_faustpower2_f(fTemp9)));
			float fTemp10 = float(input1[i0]);
			float fTemp11 = fSlow17 * (fTemp10 - (fSlow12 * fRec16[1] + fRec17[1]));
			fRec16[0] = fRec16[1] + 2.0f * fTemp11;
			float fTemp12 = fRec16[1] + fTemp11;
			float fTemp13 = fSlow11 * fTemp12;
			fRec17[0] = fRec17[1] + 2.0f * fTemp13;
			float fRec18 = fTemp12;
			float fRec19 = fRec17[1] + fTemp13;
			float fTemp14 = fTemp10 - (1.4142135f * fRec18 + fSlow14 * fRec19 + (fSlow6 * fRec13[1] + (fSlow7 * fSlow9 * fRec13[1] + fRec14[1]) / fSlow9) / fSlow9);
			float fTemp15 = fRec13[1] + fSlow7 * fSlow18 * fTemp14;
			fRec13[0] = 2.0f * fTemp15 - fRec13[1];
			float fTemp16 = fRec14[1] + fSlow7 * fSlow9 * fTemp15;
			fRec14[0] = 2.0f * fTemp16 - fRec14[1];
			float fRec15 = fSlow8 * fTemp14 + (fSlow15 * fTemp15 + fTemp16 / fSlow9) / fSlow9;
			float fTemp17 = fRec15 - fRec11[1];
			fRec11[0] = fRec11[1] + fConst8 * fTemp17;
			float fRec12 = fConst6 * fTemp17;
			float fTemp18 = fRec15 - fRec20[1];
			fRec20[0] = fRec20[1] + fConst8 * fTemp18;
			float fRec21 = fRec20[1] + fConst7 * fTemp18;
			float fTemp19 = fRec21 + fSlow16 * fRec12;
			output1[i0] = FAUSTFLOAT(1.1f * fTemp19 * (0.9f - 0.08748f * Fe_induct_faustpower2_f(fTemp19)));
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec9[1] = fRec9[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec11[1] = fRec11[0];
			fRec20[1] = fRec20[0];
		}
	}
};
dsp* makeFe_induct()    { return new Fe_induct(); }

class Fe_tenband : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider1;
	float fConst6;
	float fConst7;
	FAUSTFLOAT fHslider2;
	float fConst9;
	float fConst10;
	FAUSTFLOAT fHslider3;
	float fConst12;
	float fConst13;
	FAUSTFLOAT fHslider4;
	float fConst15;
	float fConst16;
	FAUSTFLOAT fHslider5;
	float fConst18;
	float fConst19;
	FAUSTFLOAT fHslider6;
	float fConst21;
	float fConst22;
	FAUSTFLOAT fHslider7;
	float fConst24;
	float fConst25;
	FAUSTFLOAT fHslider8;
	float fConst27;
	float fConst28;
	FAUSTFLOAT fHslider9;
	float fConst30;
	float fConst31;
	float fRec27[2];
	float fRec28[2];
	float fRec24[2];
	float fRec25[2];
	float fRec21[2];
	float fRec22[2];
	float fRec18[2];
	float fRec19[2];
	float fRec15[2];
	float fRec16[2];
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
	float fRec57[2];
	float fRec58[2];
	float fRec54[2];
	float fRec55[2];
	float fRec51[2];
	float fRec52[2];
	float fRec48[2];
	float fRec49[2];
	float fRec45[2];
	float fRec46[2];
	float fRec42[2];
	float fRec43[2];
	float fRec39[2];
	float fRec40[2];
	float fRec36[2];
	float fRec37[2];
	float fRec33[2];
	float fRec34[2];
	float fRec30[2];
	float fRec31[2];
 public:
	Fe_tenband() {}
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
		float fConst2 = std::max<float>(0.001f, std::min<float>(1.584e+04f, fConst1)) / fConst0;
		fConst3 = 70371.67f / (fConst0 * std::sin(6.2831855f * fConst2));
		fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst2, 1.5676547f)));
		float fConst5 = std::max<float>(0.001f, std::min<float>(7.92e+03f, fConst1)) / fConst0;
		fConst6 = 35185.836f / (fConst0 * std::sin(6.2831855f * fConst5));
		fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst8 = std::max<float>(0.001f, std::min<float>(3.96e+03f, fConst1)) / fConst0;
		fConst9 = 17592.918f / (fConst0 * std::sin(6.2831855f * fConst8));
		fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst8, 1.5676547f)));
		float fConst11 = std::max<float>(0.001f, std::min<float>(1.98e+03f, fConst1)) / fConst0;
		fConst12 = 8796.459f / (fConst0 * std::sin(6.2831855f * fConst11));
		fConst13 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst11, 1.5676547f)));
		float fConst14 = std::max<float>(0.001f, std::min<float>(9.9e+02f, fConst1)) / fConst0;
		fConst15 = 4398.2295f / (fConst0 * std::sin(6.2831855f * fConst14));
		fConst16 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst14, 1.5676547f)));
		float fConst17 = std::max<float>(0.001f, std::min<float>(495.0f, fConst1)) / fConst0;
		fConst18 = 2199.1147f / (fConst0 * std::sin(6.2831855f * fConst17));
		fConst19 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst17, 1.5676547f)));
		float fConst20 = std::max<float>(0.001f, std::min<float>(247.5f, fConst1)) / fConst0;
		fConst21 = 1099.5574f / (fConst0 * std::sin(6.2831855f * fConst20));
		fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst20, 1.5676547f)));
		float fConst23 = std::max<float>(0.001f, std::min<float>(123.75f, fConst1)) / fConst0;
		fConst24 = 549.7787f / (fConst0 * std::sin(6.2831855f * fConst23));
		fConst25 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst23, 1.5676547f)));
		float fConst26 = std::max<float>(0.001f, std::min<float>(61.875f, fConst1)) / fConst0;
		fConst27 = 274.88934f / (fConst0 * std::sin(6.2831855f * fConst26));
		fConst28 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst26, 1.5676547f)));
		float fConst29 = std::max<float>(0.001f, std::min<float>(30.9375f, fConst1)) / fConst0;
		fConst30 = 137.44467f / (fConst0 * std::sin(6.2831855f * fConst29));
		fConst31 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst29, 1.5676547f)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(4.0f);
		fHslider1 = FAUSTFLOAT(3.0f);
		fHslider2 = FAUSTFLOAT(2.0f);
		fHslider3 = FAUSTFLOAT(1.0f);
		fHslider4 = FAUSTFLOAT(-1.0f);
		fHslider5 = FAUSTFLOAT(-3.0f);
		fHslider6 = FAUSTFLOAT(-2.0f);
		fHslider7 = FAUSTFLOAT(0.0f);
		fHslider8 = FAUSTFLOAT(3.0f);
		fHslider9 = FAUSTFLOAT(4.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec27[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec28[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec24[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec25[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec21[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec22[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec18[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec19[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec15[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec16[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec12[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec13[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec9[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec10[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec6[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec3[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec4[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec0[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec1[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec57[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec58[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec54[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec55[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec51[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec52[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec48[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec49[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec45[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec46[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec42[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec43[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec39[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec40[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec36[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec37[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec33[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec34[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec30[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec31[l39] = 0.0f;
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
	virtual Fe_tenband* clone() {
		return new Fe_tenband();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "10", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 16k", &fHslider0, FAUSTFLOAT(4.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider9, "1", "");
		ui_interface->declare(&fHslider9, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 31", &fHslider9, FAUSTFLOAT(4.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider8, "2", "");
		ui_interface->declare(&fHslider8, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 62", &fHslider8, FAUSTFLOAT(3.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider7, "3", "");
		ui_interface->declare(&fHslider7, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 125", &fHslider7, FAUSTFLOAT(0.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider6, "4", "");
		ui_interface->declare(&fHslider6, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 250", &fHslider6, FAUSTFLOAT(-2.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider5, "5", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 500", &fHslider5, FAUSTFLOAT(-3.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider4, "6", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 1k", &fHslider4, FAUSTFLOAT(-1.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider3, "7", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 2k", &fHslider3, FAUSTFLOAT(1.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider2, "8", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 4k", &fHslider2, FAUSTFLOAT(2.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider1, "9", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Hz 8k", &fHslider1, FAUSTFLOAT(3.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = fConst3 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0));
		float fSlow3 = ((iSlow1) ? fConst3 : fSlow2);
		float fSlow4 = std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * (fConst4 + fSlow3) + 1.0f));
		float fSlow5 = std::max<float>(std::fabs(fSlow3), 1.0f);
		float fSlow6 = float(fHslider1);
		int iSlow7 = fSlow6 > 0.0f;
		float fSlow8 = fConst6 * std::pow(1e+01f, 0.05f * std::fabs(fSlow6));
		float fSlow9 = ((iSlow7) ? fConst6 : fSlow8);
		float fSlow10 = std::min<float>(3.4028235e+38f, 1.0f / (fConst7 * (fConst7 + fSlow9) + 1.0f));
		float fSlow11 = std::max<float>(std::fabs(fSlow9), 1.0f);
		float fSlow12 = float(fHslider2);
		int iSlow13 = fSlow12 > 0.0f;
		float fSlow14 = fConst9 * std::pow(1e+01f, 0.05f * std::fabs(fSlow12));
		float fSlow15 = ((iSlow13) ? fConst9 : fSlow14);
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / (fConst10 * (fConst10 + fSlow15) + 1.0f));
		float fSlow17 = std::max<float>(std::fabs(fSlow15), 1.0f);
		float fSlow18 = float(fHslider3);
		int iSlow19 = fSlow18 > 0.0f;
		float fSlow20 = fConst12 * std::pow(1e+01f, 0.05f * std::fabs(fSlow18));
		float fSlow21 = ((iSlow19) ? fConst12 : fSlow20);
		float fSlow22 = std::min<float>(3.4028235e+38f, 1.0f / (fConst13 * (fConst13 + fSlow21) + 1.0f));
		float fSlow23 = std::max<float>(std::fabs(fSlow21), 1.0f);
		float fSlow24 = float(fHslider4);
		int iSlow25 = fSlow24 > 0.0f;
		float fSlow26 = fConst15 * std::pow(1e+01f, 0.05f * std::fabs(fSlow24));
		float fSlow27 = ((iSlow25) ? fConst15 : fSlow26);
		float fSlow28 = std::min<float>(3.4028235e+38f, 1.0f / (fConst16 * (fConst16 + fSlow27) + 1.0f));
		float fSlow29 = std::max<float>(std::fabs(fSlow27), 1.0f);
		float fSlow30 = float(fHslider5);
		int iSlow31 = fSlow30 > 0.0f;
		float fSlow32 = fConst18 * std::pow(1e+01f, 0.05f * std::fabs(fSlow30));
		float fSlow33 = ((iSlow31) ? fConst18 : fSlow32);
		float fSlow34 = std::min<float>(3.4028235e+38f, 1.0f / (fConst19 * (fConst19 + fSlow33) + 1.0f));
		float fSlow35 = std::max<float>(std::fabs(fSlow33), 1.0f);
		float fSlow36 = float(fHslider6);
		int iSlow37 = fSlow36 > 0.0f;
		float fSlow38 = fConst21 * std::pow(1e+01f, 0.05f * std::fabs(fSlow36));
		float fSlow39 = ((iSlow37) ? fConst21 : fSlow38);
		float fSlow40 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst22 + fSlow39) + 1.0f));
		float fSlow41 = std::max<float>(std::fabs(fSlow39), 1.0f);
		float fSlow42 = float(fHslider7);
		int iSlow43 = fSlow42 > 0.0f;
		float fSlow44 = fConst24 * std::pow(1e+01f, 0.05f * std::fabs(fSlow42));
		float fSlow45 = ((iSlow43) ? fConst24 : fSlow44);
		float fSlow46 = std::min<float>(3.4028235e+38f, 1.0f / (fConst25 * (fConst25 + fSlow45) + 1.0f));
		float fSlow47 = std::max<float>(std::fabs(fSlow45), 1.0f);
		float fSlow48 = float(fHslider8);
		int iSlow49 = fSlow48 > 0.0f;
		float fSlow50 = fConst27 * std::pow(1e+01f, 0.05f * std::fabs(fSlow48));
		float fSlow51 = ((iSlow49) ? fConst27 : fSlow50);
		float fSlow52 = std::min<float>(3.4028235e+38f, 1.0f / (fConst28 * (fConst28 + fSlow51) + 1.0f));
		float fSlow53 = std::max<float>(std::fabs(fSlow51), 1.0f);
		float fSlow54 = float(fHslider9);
		int iSlow55 = fSlow54 > 0.0f;
		float fSlow56 = fConst30 * std::pow(1e+01f, 0.05f * std::fabs(fSlow54));
		float fSlow57 = ((iSlow55) ? fConst30 : fSlow56);
		float fSlow58 = std::min<float>(3.4028235e+38f, 1.0f / (fConst31 * (fConst31 + fSlow57) + 1.0f));
		float fSlow59 = std::max<float>(std::fabs(fSlow57), 1.0f);
		float fSlow60 = ((iSlow55) ? fSlow56 : fConst30);
		float fSlow61 = ((iSlow49) ? fSlow50 : fConst27);
		float fSlow62 = ((iSlow43) ? fSlow44 : fConst24);
		float fSlow63 = ((iSlow37) ? fSlow38 : fConst21);
		float fSlow64 = ((iSlow31) ? fSlow32 : fConst18);
		float fSlow65 = ((iSlow25) ? fSlow26 : fConst15);
		float fSlow66 = ((iSlow19) ? fSlow20 : fConst12);
		float fSlow67 = ((iSlow13) ? fSlow14 : fConst9);
		float fSlow68 = ((iSlow7) ? fSlow8 : fConst6);
		float fSlow69 = ((iSlow1) ? fSlow2 : fConst3);
		float fSlow70 = fSlow59 * fSlow58;
		float fSlow71 = fSlow53 * fSlow52;
		float fSlow72 = fSlow47 * fSlow46;
		float fSlow73 = fSlow41 * fSlow40;
		float fSlow74 = fSlow35 * fSlow34;
		float fSlow75 = fSlow29 * fSlow28;
		float fSlow76 = fSlow23 * fSlow22;
		float fSlow77 = fSlow17 * fSlow16;
		float fSlow78 = fSlow11 * fSlow10;
		float fSlow79 = fSlow5 * fSlow4;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) - (fSlow57 * fRec27[1] + (fConst31 * fSlow59 * fRec27[1] + fRec28[1]) / fSlow59) / fSlow59;
			float fTemp1 = fRec27[1] + fConst31 * fSlow59 * fTemp0 * fSlow58;
			fRec27[0] = 2.0f * fTemp1 - fRec27[1];
			float fTemp2 = fRec28[1] + fConst31 * fSlow59 * fTemp1;
			fRec28[0] = 2.0f * fTemp2 - fRec28[1];
			float fRec29 = fTemp0 * fSlow58 + (fTemp1 * fSlow60 + fTemp2 / fSlow59) / fSlow59;
			float fTemp3 = fRec29 - (fSlow51 * fRec24[1] + (fConst28 * fSlow53 * fRec24[1] + fRec25[1]) / fSlow53) / fSlow53;
			float fTemp4 = fRec24[1] + fConst28 * fSlow53 * fTemp3 * fSlow52;
			fRec24[0] = 2.0f * fTemp4 - fRec24[1];
			float fTemp5 = fRec25[1] + fConst28 * fSlow53 * fTemp4;
			fRec25[0] = 2.0f * fTemp5 - fRec25[1];
			float fRec26 = fTemp3 * fSlow52 + (fTemp4 * fSlow61 + fTemp5 / fSlow53) / fSlow53;
			float fTemp6 = fRec26 - (fSlow45 * fRec21[1] + (fConst25 * fSlow47 * fRec21[1] + fRec22[1]) / fSlow47) / fSlow47;
			float fTemp7 = fRec21[1] + fConst25 * fSlow47 * fTemp6 * fSlow46;
			fRec21[0] = 2.0f * fTemp7 - fRec21[1];
			float fTemp8 = fRec22[1] + fConst25 * fSlow47 * fTemp7;
			fRec22[0] = 2.0f * fTemp8 - fRec22[1];
			float fRec23 = fTemp6 * fSlow46 + (fTemp7 * fSlow62 + fTemp8 / fSlow47) / fSlow47;
			float fTemp9 = fRec23 - (fSlow39 * fRec18[1] + (fConst22 * fSlow41 * fRec18[1] + fRec19[1]) / fSlow41) / fSlow41;
			float fTemp10 = fRec18[1] + fConst22 * fSlow41 * fTemp9 * fSlow40;
			fRec18[0] = 2.0f * fTemp10 - fRec18[1];
			float fTemp11 = fRec19[1] + fConst22 * fSlow41 * fTemp10;
			fRec19[0] = 2.0f * fTemp11 - fRec19[1];
			float fRec20 = fTemp9 * fSlow40 + (fTemp10 * fSlow63 + fTemp11 / fSlow41) / fSlow41;
			float fTemp12 = fRec20 - (fSlow33 * fRec15[1] + (fConst19 * fSlow35 * fRec15[1] + fRec16[1]) / fSlow35) / fSlow35;
			float fTemp13 = fRec15[1] + fConst19 * fSlow35 * fTemp12 * fSlow34;
			fRec15[0] = 2.0f * fTemp13 - fRec15[1];
			float fTemp14 = fRec16[1] + fConst19 * fSlow35 * fTemp13;
			fRec16[0] = 2.0f * fTemp14 - fRec16[1];
			float fRec17 = fTemp12 * fSlow34 + (fTemp13 * fSlow64 + fTemp14 / fSlow35) / fSlow35;
			float fTemp15 = fRec17 - (fSlow27 * fRec12[1] + (fConst16 * fSlow29 * fRec12[1] + fRec13[1]) / fSlow29) / fSlow29;
			float fTemp16 = fRec12[1] + fConst16 * fSlow29 * fTemp15 * fSlow28;
			fRec12[0] = 2.0f * fTemp16 - fRec12[1];
			float fTemp17 = fRec13[1] + fConst16 * fSlow29 * fTemp16;
			fRec13[0] = 2.0f * fTemp17 - fRec13[1];
			float fRec14 = fTemp15 * fSlow28 + (fTemp16 * fSlow65 + fTemp17 / fSlow29) / fSlow29;
			float fTemp18 = fRec14 - (fSlow21 * fRec9[1] + (fConst13 * fSlow23 * fRec9[1] + fRec10[1]) / fSlow23) / fSlow23;
			float fTemp19 = fRec9[1] + fConst13 * fSlow23 * fTemp18 * fSlow22;
			fRec9[0] = 2.0f * fTemp19 - fRec9[1];
			float fTemp20 = fRec10[1] + fConst13 * fSlow23 * fTemp19;
			fRec10[0] = 2.0f * fTemp20 - fRec10[1];
			float fRec11 = fTemp18 * fSlow22 + (fTemp19 * fSlow66 + fTemp20 / fSlow23) / fSlow23;
			float fTemp21 = fRec11 - (fSlow15 * fRec6[1] + (fConst10 * fSlow17 * fRec6[1] + fRec7[1]) / fSlow17) / fSlow17;
			float fTemp22 = fRec6[1] + fConst10 * fSlow17 * fTemp21 * fSlow16;
			fRec6[0] = 2.0f * fTemp22 - fRec6[1];
			float fTemp23 = fRec7[1] + fConst10 * fSlow17 * fTemp22;
			fRec7[0] = 2.0f * fTemp23 - fRec7[1];
			float fRec8 = fTemp21 * fSlow16 + (fTemp22 * fSlow67 + fTemp23 / fSlow17) / fSlow17;
			float fTemp24 = fRec8 - (fSlow9 * fRec3[1] + (fConst7 * fSlow11 * fRec3[1] + fRec4[1]) / fSlow11) / fSlow11;
			float fTemp25 = fRec3[1] + fConst7 * fSlow11 * fTemp24 * fSlow10;
			fRec3[0] = 2.0f * fTemp25 - fRec3[1];
			float fTemp26 = fRec4[1] + fConst7 * fSlow11 * fTemp25;
			fRec4[0] = 2.0f * fTemp26 - fRec4[1];
			float fRec5 = fTemp24 * fSlow10 + (fTemp25 * fSlow68 + fTemp26 / fSlow11) / fSlow11;
			float fTemp27 = fRec5 - (fSlow3 * fRec0[1] + (fConst4 * fSlow5 * fRec0[1] + fRec1[1]) / fSlow5) / fSlow5;
			float fTemp28 = fRec0[1] + fConst4 * fSlow5 * fTemp27 * fSlow4;
			fRec0[0] = 2.0f * fTemp28 - fRec0[1];
			float fTemp29 = fRec1[1] + fConst4 * fSlow5 * fTemp28;
			fRec1[0] = 2.0f * fTemp29 - fRec1[1];
			float fRec2 = fTemp27 * fSlow4 + (fTemp28 * fSlow69 + fTemp29 / fSlow5) / fSlow5;
			output0[i0] = FAUSTFLOAT(fRec2);
			float fTemp30 = float(input1[i0]) - (fSlow57 * fRec57[1] + (fConst31 * fSlow59 * fRec57[1] + fRec58[1]) / fSlow59) / fSlow59;
			float fTemp31 = fRec57[1] + fConst31 * fSlow70 * fTemp30;
			fRec57[0] = 2.0f * fTemp31 - fRec57[1];
			float fTemp32 = fRec58[1] + fConst31 * fSlow59 * fTemp31;
			fRec58[0] = 2.0f * fTemp32 - fRec58[1];
			float fRec59 = fSlow58 * fTemp30 + (fSlow60 * fTemp31 + fTemp32 / fSlow59) / fSlow59;
			float fTemp33 = fRec59 - (fSlow51 * fRec54[1] + (fConst28 * fSlow53 * fRec54[1] + fRec55[1]) / fSlow53) / fSlow53;
			float fTemp34 = fRec54[1] + fConst28 * fSlow71 * fTemp33;
			fRec54[0] = 2.0f * fTemp34 - fRec54[1];
			float fTemp35 = fRec55[1] + fConst28 * fSlow53 * fTemp34;
			fRec55[0] = 2.0f * fTemp35 - fRec55[1];
			float fRec56 = fSlow52 * fTemp33 + (fSlow61 * fTemp34 + fTemp35 / fSlow53) / fSlow53;
			float fTemp36 = fRec56 - (fSlow45 * fRec51[1] + (fConst25 * fSlow47 * fRec51[1] + fRec52[1]) / fSlow47) / fSlow47;
			float fTemp37 = fRec51[1] + fConst25 * fSlow72 * fTemp36;
			fRec51[0] = 2.0f * fTemp37 - fRec51[1];
			float fTemp38 = fRec52[1] + fConst25 * fSlow47 * fTemp37;
			fRec52[0] = 2.0f * fTemp38 - fRec52[1];
			float fRec53 = fSlow46 * fTemp36 + (fSlow62 * fTemp37 + fTemp38 / fSlow47) / fSlow47;
			float fTemp39 = fRec53 - (fSlow39 * fRec48[1] + (fConst22 * fSlow41 * fRec48[1] + fRec49[1]) / fSlow41) / fSlow41;
			float fTemp40 = fRec48[1] + fConst22 * fSlow73 * fTemp39;
			fRec48[0] = 2.0f * fTemp40 - fRec48[1];
			float fTemp41 = fRec49[1] + fConst22 * fSlow41 * fTemp40;
			fRec49[0] = 2.0f * fTemp41 - fRec49[1];
			float fRec50 = fSlow40 * fTemp39 + (fSlow63 * fTemp40 + fTemp41 / fSlow41) / fSlow41;
			float fTemp42 = fRec50 - (fSlow33 * fRec45[1] + (fConst19 * fSlow35 * fRec45[1] + fRec46[1]) / fSlow35) / fSlow35;
			float fTemp43 = fRec45[1] + fConst19 * fSlow74 * fTemp42;
			fRec45[0] = 2.0f * fTemp43 - fRec45[1];
			float fTemp44 = fRec46[1] + fConst19 * fSlow35 * fTemp43;
			fRec46[0] = 2.0f * fTemp44 - fRec46[1];
			float fRec47 = fSlow34 * fTemp42 + (fSlow64 * fTemp43 + fTemp44 / fSlow35) / fSlow35;
			float fTemp45 = fRec47 - (fSlow27 * fRec42[1] + (fConst16 * fSlow29 * fRec42[1] + fRec43[1]) / fSlow29) / fSlow29;
			float fTemp46 = fRec42[1] + fConst16 * fSlow75 * fTemp45;
			fRec42[0] = 2.0f * fTemp46 - fRec42[1];
			float fTemp47 = fRec43[1] + fConst16 * fSlow29 * fTemp46;
			fRec43[0] = 2.0f * fTemp47 - fRec43[1];
			float fRec44 = fSlow28 * fTemp45 + (fSlow65 * fTemp46 + fTemp47 / fSlow29) / fSlow29;
			float fTemp48 = fRec44 - (fSlow21 * fRec39[1] + (fConst13 * fSlow23 * fRec39[1] + fRec40[1]) / fSlow23) / fSlow23;
			float fTemp49 = fRec39[1] + fConst13 * fSlow76 * fTemp48;
			fRec39[0] = 2.0f * fTemp49 - fRec39[1];
			float fTemp50 = fRec40[1] + fConst13 * fSlow23 * fTemp49;
			fRec40[0] = 2.0f * fTemp50 - fRec40[1];
			float fRec41 = fSlow22 * fTemp48 + (fSlow66 * fTemp49 + fTemp50 / fSlow23) / fSlow23;
			float fTemp51 = fRec41 - (fSlow15 * fRec36[1] + (fConst10 * fSlow17 * fRec36[1] + fRec37[1]) / fSlow17) / fSlow17;
			float fTemp52 = fRec36[1] + fConst10 * fSlow77 * fTemp51;
			fRec36[0] = 2.0f * fTemp52 - fRec36[1];
			float fTemp53 = fRec37[1] + fConst10 * fSlow17 * fTemp52;
			fRec37[0] = 2.0f * fTemp53 - fRec37[1];
			float fRec38 = fSlow16 * fTemp51 + (fSlow67 * fTemp52 + fTemp53 / fSlow17) / fSlow17;
			float fTemp54 = fRec38 - (fSlow9 * fRec33[1] + (fConst7 * fSlow11 * fRec33[1] + fRec34[1]) / fSlow11) / fSlow11;
			float fTemp55 = fRec33[1] + fConst7 * fSlow78 * fTemp54;
			fRec33[0] = 2.0f * fTemp55 - fRec33[1];
			float fTemp56 = fRec34[1] + fConst7 * fSlow11 * fTemp55;
			fRec34[0] = 2.0f * fTemp56 - fRec34[1];
			float fRec35 = fSlow10 * fTemp54 + (fSlow68 * fTemp55 + fTemp56 / fSlow11) / fSlow11;
			float fTemp57 = fRec35 - (fSlow3 * fRec30[1] + (fConst4 * fSlow5 * fRec30[1] + fRec31[1]) / fSlow5) / fSlow5;
			float fTemp58 = fRec30[1] + fConst4 * fSlow79 * fTemp57;
			fRec30[0] = 2.0f * fTemp58 - fRec30[1];
			float fTemp59 = fRec31[1] + fConst4 * fSlow5 * fTemp58;
			fRec31[0] = 2.0f * fTemp59 - fRec31[1];
			float fRec32 = fSlow4 * fTemp57 + (fSlow69 * fTemp58 + fTemp59 / fSlow5) / fSlow5;
			output1[i0] = FAUSTFLOAT(fRec32);
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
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
			fRec57[1] = fRec57[0];
			fRec58[1] = fRec58[0];
			fRec54[1] = fRec54[0];
			fRec55[1] = fRec55[0];
			fRec51[1] = fRec51[0];
			fRec52[1] = fRec52[0];
			fRec48[1] = fRec48[0];
			fRec49[1] = fRec49[0];
			fRec45[1] = fRec45[0];
			fRec46[1] = fRec46[0];
			fRec42[1] = fRec42[0];
			fRec43[1] = fRec43[0];
			fRec39[1] = fRec39[0];
			fRec40[1] = fRec40[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
		}
	}
};
dsp* makeFe_tenband()    { return new Fe_tenband(); }

class Fe_dynlow : public dsp {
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
	Fe_dynlow() {}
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
		fConst2 = std::exp(-(4.0f / fConst0));
		fConst3 = std::exp(-(5e+01f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.1e+02f);
		fHslider1 = FAUSTFLOAT(5.0f);
		fHslider2 = FAUSTFLOAT(1.2f);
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
	virtual Fe_dynlow* clone() {
		return new Fe_dynlow();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Boost", &fHslider2, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Limit", &fHslider1, FAUSTFLOAT(5.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.019f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Frequency", &fHslider0, FAUSTFLOAT(1.1e+02f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(0.26f));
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
		float fSlow6 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - (fSlow1 * fRec1[1] + fRec2[1]);
			fRec1[0] = fRec1[1] + fSlow3 * fTemp1;
			float fTemp2 = fRec1[1] + fSlow2 * fTemp1;
			fRec2[0] = fRec2[1] + fSlow4 * fTemp2;
			float fRec3 = fRec2[1] + fSlow0 * fTemp2;
			float fTemp3 = std::fabs(fRec3);
			float fTemp4 = ((fTemp3 > fRec0[1]) ? fConst3 : fConst2);
			fRec0[0] = fTemp3 * (1.0f - fTemp4) + fRec0[1] * fTemp4;
			output0[i0] = FAUSTFLOAT(fTemp0 + fSlow6 * fRec3 * std::max<float>(0.0f, 1.0f - fSlow5 * fRec0[0]));
			float fTemp5 = float(input1[i0]);
			float fTemp6 = fTemp5 - (fSlow1 * fRec5[1] + fRec6[1]);
			fRec5[0] = fRec5[1] + fSlow3 * fTemp6;
			float fTemp7 = fRec5[1] + fSlow2 * fTemp6;
			fRec6[0] = fRec6[1] + fSlow4 * fTemp7;
			float fRec7 = fRec6[1] + fSlow0 * fTemp7;
			float fTemp8 = std::fabs(fRec7);
			float fTemp9 = ((fTemp8 > fRec4[1]) ? fConst3 : fConst2);
			fRec4[0] = fTemp8 * (1.0f - fTemp9) + fRec4[1] * fTemp9;
			output1[i0] = FAUSTFLOAT(fTemp5 + fSlow6 * fRec7 * std::max<float>(0.0f, 1.0f - fSlow5 * fRec4[0]));
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec4[1] = fRec4[0];
		}
	}
};
dsp* makeFe_dynlow()    { return new Fe_dynlow(); }

class Fe_match : public dsp {
 private:
	int fSampleRate;
	float fConst4;
	float fConst7;
	float fConst8;
	float fConst11;
	float fConst14;
	float fConst15;
	float fConst16;
	float fConst17;
	float fConst18;
	float fConst19;
	float fRec10[2];
	float fConst20;
	float fRec11[2];
	float fConst22;
	float fConst23;
	float fConst24;
	float fRec8[2];
	float fRec14[2];
	float fConst25;
	float fConst26;
	float fRec5[2];
	float fRec6[2];
	float fConst27;
	float fConst28;
	float fConst29;
	float fRec2[2];
	float fRec3[2];
	float fConst30;
	float fConst32;
	float fConst33;
	float fConst34;
	float fRec0[2];
	float fRec16[2];
	FAUSTFLOAT fHslider0;
	float fRec28[2];
	float fRec29[2];
	float fRec26[2];
	float fRec32[2];
	float fRec23[2];
	float fRec24[2];
	float fRec20[2];
	float fRec21[2];
	float fRec18[2];
	float fRec34[2];
 public:
	Fe_match() {}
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
		float fConst2 = std::max<float>(0.001f, std::min<float>(3.2e+03f, fConst1)) / fConst0;
		float fConst3 = fConst0 * std::sin(6.2831855f * fConst2);
		fConst4 = 16336.282f / fConst3;
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst2, 1.5676547f)));
		float fConst6 = std::max<float>(std::fabs(fConst4), 1.0f);
		fConst7 = fConst6 * fConst5;
		fConst8 = 1.0f / fConst6;
		float fConst9 = std::max<float>(0.001f, std::min<float>(3.1e+02f, fConst1)) / fConst0;
		float fConst10 = fConst0 * std::sin(6.2831855f * fConst9);
		fConst11 = 2444.2927f / fConst10;
		float fConst12 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst9, 1.5676547f)));
		float fConst13 = std::max<float>(std::fabs(fConst11), 1.0f);
		fConst14 = fConst13 * fConst12;
		fConst15 = 1.0f / fConst13;
		fConst16 = std::tan(std::max<float>(0.0f, std::min<float>(100.53097f / fConst0, 1.5676547f)));
		fConst17 = fConst16 + 1.4142135f;
		fConst18 = fConst16 * std::min<float>(3.4028235e+38f, 1.0f / (fConst16 * fConst17 + 1.0f));
		fConst19 = 2.0f * fConst18;
		fConst20 = 2.0f * fConst16;
		float fConst21 = std::tan(std::max<float>(0.0f, std::min<float>(298.4513f / fConst0, 1.5676547f)));
		fConst22 = std::min<float>(3.4028235e+38f, 1.0f / (fConst21 + 1.0f));
		fConst23 = fConst21 * fConst22;
		fConst24 = 2.0f * fConst23;
		fConst25 = std::min<float>(3.4028235e+38f, 1.0f / (fConst12 * (fConst11 + fConst12) + 1.0f));
		fConst26 = fConst14 * fConst25;
		fConst27 = 1633.6282f / fConst10;
		fConst28 = std::min<float>(3.4028235e+38f, 1.0f / (fConst5 * (fConst4 + fConst5) + 1.0f));
		fConst29 = fConst7 * fConst28;
		fConst30 = 19640.531f / fConst3;
		float fConst31 = std::tan(std::max<float>(0.0f, std::min<float>(29845.13f / fConst0, 1.5676547f)));
		fConst32 = std::min<float>(3.4028235e+38f, 1.0f / (fConst31 + 1.0f));
		fConst33 = fConst31 * fConst32;
		fConst34 = 2.0f * fConst33;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec10[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec11[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec8[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec14[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec6[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec0[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec16[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec28[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec29[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec26[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec32[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec23[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec24[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec20[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec21[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec18[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec34[l19] = 0.0f;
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
	virtual Fe_match* clone() {
		return new Fe_match();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Amount", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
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
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - (fConst17 * fRec10[1] + fRec11[1]);
			fRec10[0] = fRec10[1] + fConst19 * fTemp1;
			float fTemp2 = fRec10[1] + fConst18 * fTemp1;
			fRec11[0] = fRec11[1] + fConst20 * fTemp2;
			float fRec12 = fTemp2;
			float fRec13 = fRec11[1] + fConst16 * fTemp2;
			float fTemp3 = fRec13 + 1.4142135f * fRec12;
			float fTemp4 = fTemp0 - (fTemp3 + fRec8[1]);
			fRec8[0] = fRec8[1] + fConst24 * fTemp4;
			float fRec9 = fRec8[1] + fConst23 * fTemp4;
			float fTemp5 = fTemp0 - (fTemp3 + fRec14[1]);
			fRec14[0] = fRec14[1] + fConst24 * fTemp5;
			float fRec15 = fConst22 * fTemp5;
			float fTemp6 = fRec15 + 1.4125376f * fRec9 - fConst15 * (fConst15 * (fConst14 * fRec5[1] + fRec6[1]) + fConst11 * fRec5[1]);
			float fTemp7 = fRec5[1] + fConst26 * fTemp6;
			fRec5[0] = 2.0f * fTemp7 - fRec5[1];
			float fTemp8 = fRec6[1] + fConst14 * fTemp7;
			fRec6[0] = 2.0f * fTemp8 - fRec6[1];
			float fRec7 = fConst25 * fTemp6 + fConst15 * (fConst15 * fTemp8 + fConst27 * fTemp7);
			float fTemp9 = fRec7 - fConst8 * (fConst8 * (fConst7 * fRec2[1] + fRec3[1]) + fConst4 * fRec2[1]);
			float fTemp10 = fRec2[1] + fConst29 * fTemp9;
			fRec2[0] = 2.0f * fTemp10 - fRec2[1];
			float fTemp11 = fRec3[1] + fConst7 * fTemp10;
			fRec3[0] = 2.0f * fTemp11 - fRec3[1];
			float fRec4 = fConst28 * fTemp9 + fConst8 * (fConst8 * fTemp11 + fConst30 * fTemp10);
			float fTemp12 = fRec4 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst34 * fTemp12;
			float fRec1 = fConst32 * fTemp12;
			float fTemp13 = fRec4 - fRec16[1];
			fRec16[0] = fRec16[1] + fConst34 * fTemp13;
			float fRec17 = fRec16[1] + fConst33 * fTemp13;
			output0[i0] = FAUSTFLOAT(fSlow1 * fTemp0 + fSlow0 * (fRec17 + 1.5848932f * fRec1));
			float fTemp14 = float(input1[i0]);
			float fTemp15 = fTemp14 - (fConst17 * fRec28[1] + fRec29[1]);
			fRec28[0] = fRec28[1] + fConst19 * fTemp15;
			float fTemp16 = fRec28[1] + fConst18 * fTemp15;
			fRec29[0] = fRec29[1] + fConst20 * fTemp16;
			float fRec30 = fTemp16;
			float fRec31 = fRec29[1] + fConst16 * fTemp16;
			float fTemp17 = fRec31 + 1.4142135f * fRec30;
			float fTemp18 = fTemp14 - (fTemp17 + fRec26[1]);
			fRec26[0] = fRec26[1] + fConst24 * fTemp18;
			float fRec27 = fRec26[1] + fConst23 * fTemp18;
			float fTemp19 = fTemp14 - (fTemp17 + fRec32[1]);
			fRec32[0] = fRec32[1] + fConst24 * fTemp19;
			float fRec33 = fConst22 * fTemp19;
			float fTemp20 = fRec33 + 1.4125376f * fRec27 - fConst15 * (fConst15 * (fConst14 * fRec23[1] + fRec24[1]) + fConst11 * fRec23[1]);
			float fTemp21 = fRec23[1] + fConst26 * fTemp20;
			fRec23[0] = 2.0f * fTemp21 - fRec23[1];
			float fTemp22 = fRec24[1] + fConst14 * fTemp21;
			fRec24[0] = 2.0f * fTemp22 - fRec24[1];
			float fRec25 = fConst25 * fTemp20 + fConst15 * (fConst15 * fTemp22 + fConst27 * fTemp21);
			float fTemp23 = fRec25 - fConst8 * (fConst8 * (fConst7 * fRec20[1] + fRec21[1]) + fConst4 * fRec20[1]);
			float fTemp24 = fRec20[1] + fConst29 * fTemp23;
			fRec20[0] = 2.0f * fTemp24 - fRec20[1];
			float fTemp25 = fRec21[1] + fConst7 * fTemp24;
			fRec21[0] = 2.0f * fTemp25 - fRec21[1];
			float fRec22 = fConst28 * fTemp23 + fConst8 * (fConst8 * fTemp25 + fConst30 * fTemp24);
			float fTemp26 = fRec22 - fRec18[1];
			fRec18[0] = fRec18[1] + fConst34 * fTemp26;
			float fRec19 = fConst32 * fTemp26;
			float fTemp27 = fRec22 - fRec34[1];
			fRec34[0] = fRec34[1] + fConst34 * fTemp27;
			float fRec35 = fRec34[1] + fConst33 * fTemp27;
			output1[i0] = FAUSTFLOAT(fSlow1 * fTemp14 + fSlow0 * (fRec35 + 1.5848932f * fRec19));
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec8[1] = fRec8[0];
			fRec14[1] = fRec14[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec16[1] = fRec16[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec26[1] = fRec26[0];
			fRec32[1] = fRec32[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec18[1] = fRec18[0];
			fRec34[1] = fRec34[0];
		}
	}
};
dsp* makeFe_match()    { return new Fe_match(); }

class Fe_resfind : public dsp {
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
	float fRec3[2];
	float fRec4[2];
 public:
	Fe_resfind() {}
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
		fHslider0 = FAUSTFLOAT(-12.0f);
		fHslider1 = FAUSTFLOAT(9e+02f);
		fHslider2 = FAUSTFLOAT(14.0f);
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
	virtual Fe_resfind* clone() {
		return new Fe_resfind();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider0, FAUSTFLOAT(-12.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Sharpness", &fHslider2, FAUSTFLOAT(14.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.059f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Frequency", &fHslider1, FAUSTFLOAT(9e+02f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(13.96f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = float(fHslider1);
		float fSlow3 = std::max<float>(0.001f, std::min<float>(fSlow2, fConst1));
		float fSlow4 = float(fHslider2) * std::sin(fConst2 * fSlow3);
		float fSlow5 = fConst2 * (fSlow2 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0)) / fSlow4);
		float fSlow6 = fConst2 * (fSlow2 / fSlow4);
		float fSlow7 = ((iSlow1) ? fSlow6 : fSlow5);
		float fSlow8 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow3, 1.5676547f)));
		float fSlow9 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow8 * (fSlow8 + fSlow7) + 1.0f));
		float fSlow10 = std::max<float>(std::fabs(fSlow7), 1.0f);
		float fSlow11 = ((iSlow1) ? fSlow5 : fSlow6);
		float fSlow12 = fSlow10 * fSlow9;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) - (fSlow7 * fRec0[1] + (fSlow8 * fSlow10 * fRec0[1] + fRec1[1]) / fSlow10) / fSlow10;
			float fTemp1 = fRec0[1] + fSlow8 * fSlow10 * fTemp0 * fSlow9;
			fRec0[0] = 2.0f * fTemp1 - fRec0[1];
			float fTemp2 = fRec1[1] + fSlow8 * fSlow10 * fTemp1;
			fRec1[0] = 2.0f * fTemp2 - fRec1[1];
			float fRec2 = fTemp0 * fSlow9 + (fTemp1 * fSlow11 + fTemp2 / fSlow10) / fSlow10;
			output0[i0] = FAUSTFLOAT(fRec2);
			float fTemp3 = float(input1[i0]) - (fSlow7 * fRec3[1] + (fSlow8 * fSlow10 * fRec3[1] + fRec4[1]) / fSlow10) / fSlow10;
			float fTemp4 = fRec3[1] + fSlow8 * fSlow12 * fTemp3;
			fRec3[0] = 2.0f * fTemp4 - fRec3[1];
			float fTemp5 = fRec4[1] + fSlow8 * fSlow10 * fTemp4;
			fRec4[0] = 2.0f * fTemp5 - fRec4[1];
			float fRec5 = fSlow9 * fTemp3 + (fSlow11 * fTemp4 + fTemp5 / fSlow10) / fSlow10;
			output1[i0] = FAUSTFLOAT(fRec5);
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
		}
	}
};
dsp* makeFe_resfind()    { return new Fe_resfind(); }

class Fe_air2 : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	float fRec2[2];
 public:
	Fe_air2() {}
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
		fHslider0 = FAUSTFLOAT(1.1e+04f);
		fHslider1 = FAUSTFLOAT(1.2f);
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
	virtual Fe_air2* clone() {
		return new Fe_air2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Above", &fHslider0, FAUSTFLOAT(1.1e+04f), FAUSTFLOAT(5e+03f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(13.0f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Air", &fHslider1, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.004f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider0), 1.5676547f)));
		float fSlow1 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 + 1.0f));
		float fSlow2 = 2.0f * fSlow0 * fSlow1;
		float fSlow3 = float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow2 * fTemp1;
			float fRec1 = fSlow1 * fTemp1;
			output0[i0] = FAUSTFLOAT(fTemp0 + fSlow3 * fRec1);
			float fTemp2 = float(input1[i0]);
			float fTemp3 = fTemp2 - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow2 * fTemp3;
			float fRec3 = fSlow1 * fTemp3;
			output1[i0] = FAUSTFLOAT(fTemp2 + fSlow3 * fRec3);
			fRec0[1] = fRec0[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFe_air2()    { return new Fe_air2(); }

class Fe_bassmono : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst5;
	FAUSTFLOAT fHslider4;
	float fRec10[2];
	float fRec6[2];
	float fRec7[2];
	float fRec3[2];
	float fRec4[2];
	float fRec0[2];
	float fRec1[2];
	float fRec22[2];
	float fRec18[2];
	float fRec19[2];
	float fRec15[2];
	float fRec16[2];
	float fRec12[2];
	float fRec13[2];
 public:
	Fe_bassmono() {}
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
		fConst3 = 1130.9734f / fConst0;
		fConst4 = 3.1415927f / fConst0;
		fConst5 = 251.32741f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(4.0f);
		fHslider1 = FAUSTFLOAT(2.6e+02f);
		fHslider2 = FAUSTFLOAT(4.0f);
		fHslider3 = FAUSTFLOAT(62.0f);
		fHslider4 = FAUSTFLOAT(34.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec10[l0] = 0.0f;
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
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec22[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec18[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec19[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec15[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec16[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec12[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec13[l13] = 0.0f;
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
	virtual Fe_bassmono* clone() {
		return new Fe_bassmono();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tighten", &fHslider4, FAUSTFLOAT(34.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(8e+01f), FAUSTFLOAT(0.065f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Lift", &fHslider2, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Lift at", &fHslider3, FAUSTFLOAT(62.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(1.2e+02f), FAUSTFLOAT(0.08f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Clean", &fHslider0, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider1, "5", "");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Mud", &fHslider1, FAUSTFLOAT(2.6e+02f), FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(0.35f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = -fSlow0 > 0.0f;
		float fSlow2 = std::max<float>(0.001f, std::min<float>(float(fHslider1), fConst1));
		float fSlow3 = std::sin(fConst2 * fSlow2);
		float fSlow4 = fConst3 * (std::pow(1e+01f, 0.05f * std::fabs(-fSlow0)) / fSlow3);
		float fSlow5 = fConst3 / fSlow3;
		float fSlow6 = ((iSlow1) ? fSlow5 : fSlow4);
		float fSlow7 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * fSlow2, 1.5676547f)));
		float fSlow8 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow7 * (fSlow7 + fSlow6) + 1.0f));
		float fSlow9 = std::max<float>(std::fabs(fSlow6), 1.0f);
		float fSlow10 = float(fHslider2);
		int iSlow11 = fSlow10 > 0.0f;
		float fSlow12 = std::max<float>(0.001f, std::min<float>(float(fHslider3), fConst1));
		float fSlow13 = std::sin(fConst2 * fSlow12);
		float fSlow14 = fConst5 * (std::pow(1e+01f, 0.05f * std::fabs(fSlow10)) / fSlow13);
		float fSlow15 = fConst5 / fSlow13;
		float fSlow16 = ((iSlow11) ? fSlow15 : fSlow14);
		float fSlow17 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * fSlow12, 1.5676547f)));
		float fSlow18 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow17 * (fSlow17 + fSlow16) + 1.0f));
		float fSlow19 = std::max<float>(std::fabs(fSlow16), 1.0f);
		float fSlow20 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * float(fHslider4), 1.5676547f)));
		float fSlow21 = fSlow20 + 1.0f;
		float fSlow22 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow20 + 1.0f));
		float fSlow23 = 2.0f * fSlow20 * fSlow22;
		float fSlow24 = fSlow20 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow20 * fSlow21 + 1.0f));
		float fSlow25 = 2.0f * fSlow24;
		float fSlow26 = 2.0f * fSlow20;
		float fSlow27 = ((iSlow11) ? fSlow14 : fSlow15);
		float fSlow28 = ((iSlow1) ? fSlow4 : fSlow5);
		float fSlow29 = fSlow19 * fSlow18;
		float fSlow30 = fSlow9 * fSlow8;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) - fRec10[1];
			fRec10[0] = fRec10[1] + fSlow23 * fTemp0;
			float fRec11 = fSlow22 * fTemp0;
			float fTemp1 = fRec11 - (fSlow21 * fRec6[1] + fRec7[1]);
			fRec6[0] = fRec6[1] + fSlow25 * fTemp1;
			float fTemp2 = fRec6[1] + fSlow24 * fTemp1;
			fRec7[0] = fRec7[1] + fSlow26 * fTemp2;
			float fRec8 = fTemp2;
			float fRec9 = fRec7[1] + fSlow20 * fTemp2;
			float fTemp3 = fRec11 - (fRec9 + 1.0f * fRec8 + (fSlow16 * fRec3[1] + (fSlow17 * fSlow19 * fRec3[1] + fRec4[1]) / fSlow19) / fSlow19);
			float fTemp4 = fRec3[1] + fSlow17 * fSlow19 * fTemp3 * fSlow18;
			fRec3[0] = 2.0f * fTemp4 - fRec3[1];
			float fTemp5 = fRec4[1] + fSlow17 * fSlow19 * fTemp4;
			fRec4[0] = 2.0f * fTemp5 - fRec4[1];
			float fRec5 = fTemp3 * fSlow18 + (fTemp4 * fSlow27 + fTemp5 / fSlow19) / fSlow19;
			float fTemp6 = fRec5 - (fSlow6 * fRec0[1] + (fSlow7 * fSlow9 * fRec0[1] + fRec1[1]) / fSlow9) / fSlow9;
			float fTemp7 = fRec0[1] + fSlow7 * fSlow9 * fTemp6 * fSlow8;
			fRec0[0] = 2.0f * fTemp7 - fRec0[1];
			float fTemp8 = fRec1[1] + fSlow7 * fSlow9 * fTemp7;
			fRec1[0] = 2.0f * fTemp8 - fRec1[1];
			float fRec2 = fTemp6 * fSlow8 + (fTemp7 * fSlow28 + fTemp8 / fSlow9) / fSlow9;
			output0[i0] = FAUSTFLOAT(fRec2);
			float fTemp9 = float(input1[i0]) - fRec22[1];
			fRec22[0] = fRec22[1] + fSlow23 * fTemp9;
			float fRec23 = fSlow22 * fTemp9;
			float fTemp10 = fRec23 - (fSlow21 * fRec18[1] + fRec19[1]);
			fRec18[0] = fRec18[1] + fSlow25 * fTemp10;
			float fTemp11 = fRec18[1] + fSlow24 * fTemp10;
			fRec19[0] = fRec19[1] + fSlow26 * fTemp11;
			float fRec20 = fTemp11;
			float fRec21 = fRec19[1] + fSlow20 * fTemp11;
			float fTemp12 = fRec23 - (fRec21 + 1.0f * fRec20 + (fSlow16 * fRec15[1] + (fSlow17 * fSlow19 * fRec15[1] + fRec16[1]) / fSlow19) / fSlow19);
			float fTemp13 = fRec15[1] + fSlow17 * fSlow29 * fTemp12;
			fRec15[0] = 2.0f * fTemp13 - fRec15[1];
			float fTemp14 = fRec16[1] + fSlow17 * fSlow19 * fTemp13;
			fRec16[0] = 2.0f * fTemp14 - fRec16[1];
			float fRec17 = fSlow18 * fTemp12 + (fSlow27 * fTemp13 + fTemp14 / fSlow19) / fSlow19;
			float fTemp15 = fRec17 - (fSlow6 * fRec12[1] + (fSlow7 * fSlow9 * fRec12[1] + fRec13[1]) / fSlow9) / fSlow9;
			float fTemp16 = fRec12[1] + fSlow7 * fSlow30 * fTemp15;
			fRec12[0] = 2.0f * fTemp16 - fRec12[1];
			float fTemp17 = fRec13[1] + fSlow7 * fSlow9 * fTemp16;
			fRec13[0] = 2.0f * fTemp17 - fRec13[1];
			float fRec14 = fSlow8 * fTemp15 + (fSlow28 * fTemp16 + fTemp17 / fSlow9) / fSlow9;
			output1[i0] = FAUSTFLOAT(fRec14);
			fRec10[1] = fRec10[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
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
dsp* makeFe_bassmono()    { return new Fe_bassmono(); }

class Fw_phasewide : public dsp {
 private:
	float fVec0[2];
	float fRec17[2];
	int IOTA0;
	float fVec1[32];
	float fRec15[2];
	float fVec2[2];
	float fRec14[2];
	float fVec3[128];
	float fRec12[2];
	float fVec4[2];
	float fRec11[2];
	float fVec5[128];
	float fRec9[2];
	float fVec6[2];
	float fRec8[2];
	float fVec7[256];
	float fRec6[2];
	float fVec8[2];
	float fRec5[2];
	float fVec9[256];
	float fRec3[2];
	float fVec10[2];
	float fRec2[2];
	float fVec11[256];
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
 public:
	Fw_phasewide() {}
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
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec17[l1] = 0.0f;
		}
		IOTA0 = 0;
		for (int l2 = 0; l2 < 32; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec15[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec14[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 128; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec12[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec11[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 128; l10 = l10 + 1) {
			fVec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec9[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec8[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 256; l14 = l14 + 1) {
			fVec7[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec6[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fVec8[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec5[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 256; l18 = l18 + 1) {
			fVec9[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec3[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fVec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec2[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 256; l22 = l22 + 1) {
			fVec11[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec0[l23] = 0.0f;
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
	virtual Fw_phasewide* clone() {
		return new Fw_phasewide();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Width", &fHslider0, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = fTemp1 + fTemp0;
			fVec0[0] = fTemp2;
			fRec17[0] = 0.3f * fTemp2 + 0.5f * fVec0[1] - 0.6f * fRec17[1];
			float fTemp3 = fRec17[0] - 0.5f * fRec15[1];
			fVec1[IOTA0 & 31] = fTemp3;
			fRec15[0] = fVec1[(IOTA0 - 30) & 31];
			float fRec16 = 0.5f * fTemp3;
			float fTemp4 = fRec16 + fRec15[1];
			fVec2[0] = fTemp4;
			fRec14[0] = fVec2[1] - 0.5f * (fRec14[1] - fTemp4);
			float fTemp5 = fRec14[0] - 0.5f * fRec12[1];
			fVec3[IOTA0 & 127] = fTemp5;
			fRec12[0] = fVec3[(IOTA0 - 67) & 127];
			float fRec13 = 0.5f * fTemp5;
			float fTemp6 = fRec13 + fRec12[1];
			fVec4[0] = fTemp6;
			fRec11[0] = fVec4[1] - 0.4f * (fRec11[1] - fTemp6);
			float fTemp7 = fRec11[0] - 0.5f * fRec9[1];
			fVec5[IOTA0 & 127] = fTemp7;
			fRec9[0] = fVec5[(IOTA0 - 104) & 127];
			float fRec10 = 0.5f * fTemp7;
			float fTemp8 = fRec10 + fRec9[1];
			fVec6[0] = fTemp8;
			fRec8[0] = fVec6[1] - 0.3f * (fRec8[1] - fTemp8);
			float fTemp9 = fRec8[0] - 0.5f * fRec6[1];
			fVec7[IOTA0 & 255] = fTemp9;
			fRec6[0] = fVec7[(IOTA0 - 141) & 255];
			float fRec7 = 0.5f * fTemp9;
			float fTemp10 = fRec7 + fRec6[1];
			fVec8[0] = fTemp10;
			fRec5[0] = fVec8[1] - 0.2f * (fRec5[1] - fTemp10);
			float fTemp11 = fRec5[0] - 0.5f * fRec3[1];
			fVec9[IOTA0 & 255] = fTemp11;
			fRec3[0] = fVec9[(IOTA0 - 178) & 255];
			float fRec4 = 0.5f * fTemp11;
			float fTemp12 = fRec4 + fRec3[1];
			fVec10[0] = fTemp12;
			fRec2[0] = fVec10[1] - 0.1f * (fRec2[1] - fTemp12);
			float fTemp13 = fRec2[0] - 0.5f * fRec0[1];
			fVec11[IOTA0 & 255] = fTemp13;
			fRec0[0] = fVec11[(IOTA0 - 215) & 255];
			float fRec1 = 0.5f * fTemp13;
			float fTemp14 = fSlow0 * (fRec1 + fRec0[1]);
			output0[i0] = FAUSTFLOAT(fTemp1 + fTemp14);
			output1[i0] = FAUSTFLOAT(fTemp0 - fTemp14);
			fVec0[1] = fVec0[0];
			fRec17[1] = fRec17[0];
			IOTA0 = IOTA0 + 1;
			fRec15[1] = fRec15[0];
			fVec2[1] = fVec2[0];
			fRec14[1] = fRec14[0];
			fRec12[1] = fRec12[0];
			fVec4[1] = fVec4[0];
			fRec11[1] = fRec11[0];
			fRec9[1] = fRec9[0];
			fVec6[1] = fVec6[0];
			fRec8[1] = fRec8[0];
			fRec6[1] = fRec6[0];
			fVec8[1] = fVec8[0];
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
			fVec10[1] = fVec10[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFw_phasewide()    { return new Fw_phasewide(); }

class Fw_bandwide : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
 public:
	Fw_bandwide() {}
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
		fHslider0 = FAUSTFLOAT(1.5e+02f);
		fHslider1 = FAUSTFLOAT(2.5e+03f);
		fHslider2 = FAUSTFLOAT(1.2f);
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
	virtual Fw_bandwide* clone() {
		return new Fw_bandwide();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Mono below", &fHslider0, FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(0.57f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Wide above", &fHslider1, FAUSTFLOAT(2.5e+03f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.4f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Extra", &fHslider2, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider0), 1.5676547f)));
		float fSlow1 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 + 1.0f));
		float fSlow2 = 2.0f * fSlow0 * fSlow1;
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider1), 1.5676547f)));
		float fSlow4 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 + 1.0f));
		float fSlow5 = 2.0f * fSlow3 * fSlow4;
		float fSlow6 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = 0.5f * (fTemp1 + fTemp0);
			float fTemp3 = 0.5f * (fTemp1 - fTemp0);
			float fTemp4 = fTemp3 - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow2 * fTemp4;
			float fRec1 = fSlow1 * fTemp4;
			float fTemp5 = fTemp3 - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow5 * fTemp5;
			float fRec3 = fSlow4 * fTemp5;
			float fTemp6 = fSlow6 * fRec3;
			output0[i0] = FAUSTFLOAT(fTemp6 + fRec1 + fTemp2);
			output1[i0] = FAUSTFLOAT(fTemp2 - (fRec1 + fTemp6));
			fRec0[1] = fRec0[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFw_bandwide()    { return new Fw_bandwide(); }

class Fw_ambience : public dsp {
 private:
	int IOTA0;
	float fVec0[1024];
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fVec1[1024];
	float fRec2[2];
	int fSampleRate;
 public:
	Fw_ambience() {}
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
		fHslider0 = FAUSTFLOAT(1.2f);
		fHslider1 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 1024; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 1024; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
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
	virtual Fw_ambience* clone() {
		return new Fw_ambience();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Room", &fHslider0, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Front down", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 1.0f - 0.5f * float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = fTemp1 - (fTemp0 + 0.6f * fRec0[1]);
			fVec0[IOTA0 & 1023] = fTemp2;
			fRec0[0] = fVec0[(IOTA0 - 700) & 1023];
			float fRec1 = 0.6f * fTemp2;
			output0[i0] = FAUSTFLOAT(fSlow1 * fTemp1 + fSlow0 * (fRec1 + fRec0[1]));
			float fTemp3 = fTemp1 - (fTemp0 + 0.6f * fRec2[1]);
			fVec1[IOTA0 & 1023] = fTemp3;
			fRec2[0] = fVec1[(IOTA0 - 556) & 1023];
			float fRec3 = 0.6f * fTemp3;
			output1[i0] = FAUSTFLOAT(fSlow1 * fTemp0 - fSlow0 * (fRec3 + fRec2[1]));
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFw_ambience()    { return new Fw_ambience(); }

class Fw_combst : public dsp {
 private:
	int IOTA0;
	float fVec0[8192];
	int fSampleRate;
	float fConst0;
	int iConst2;
	float fConst3;
	FAUSTFLOAT fHslider0;
	float fConst4;
	FAUSTFLOAT fHslider1;
 public:
	Fw_combst() {}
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
		fConst4 = fConst1 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.011f);
		fHslider1 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 8192; l0 = l0 + 1) {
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
	virtual Fw_combst* clone() {
		return new Fw_combst();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Gap", &fHslider0, FAUSTFLOAT(0.011f), FAUSTFLOAT(0.002f), FAUSTFLOAT(0.03f), FAUSTFLOAT(2.8e-05f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Spread", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider0), fConst4));
		int iSlow1 = int(std::min<float>(fConst3, fSlow0));
		int iSlow2 = std::min<int>(iConst2, std::max<int>(0, iSlow1 + 1));
		float fSlow3 = std::floor(fSlow0);
		float fSlow4 = fSlow0 - fSlow3;
		int iSlow5 = std::min<int>(iConst2, std::max<int>(0, iSlow1));
		float fSlow6 = fSlow3 + (1.0f - fSlow0);
		float fSlow7 = float(fHslider1);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			fVec0[IOTA0 & 8191] = fTemp0;
			float fTemp1 = fSlow7 * (fSlow6 * fVec0[(IOTA0 - iSlow5) & 8191] + fSlow4 * fVec0[(IOTA0 - iSlow2) & 8191]);
			output0[i0] = FAUSTFLOAT(0.5f * (fTemp0 + fTemp1));
			output1[i0] = FAUSTFLOAT(0.5f * (fTemp0 - fTemp1));
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFw_combst()    { return new Fw_combst(); }

class Fw_rotateSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFw_rotateSIG0() {
		return 0;
	}
	int getNumOutputsFw_rotateSIG0() {
		return 1;
	}
	void instanceInitFw_rotateSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFw_rotateSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fw_rotateSIG0* newFw_rotateSIG0() { return (Fw_rotateSIG0*)new Fw_rotateSIG0(); }
static void deleteFw_rotateSIG0(Fw_rotateSIG0* dsp) { delete dsp; }
static float ftbl0Fw_rotateSIG0[65536];
class Fw_rotate : public dsp {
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
	Fw_rotate() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fw_rotateSIG0* sig0 = newFw_rotateSIG0();
		sig0->instanceInitFw_rotateSIG0(sample_rate);
		sig0->fillFw_rotateSIG0(65536, ftbl0Fw_rotateSIG0);
		deleteFw_rotateSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = 1.0f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(3e+01f);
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
	virtual Fw_rotate* clone() {
		return new Fw_rotate();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "deg");
		ui_interface->addHorizontalSlider("Turn", &fHslider2, FAUSTFLOAT(3e+01f), FAUSTFLOAT(-9e+01f), FAUSTFLOAT(9e+01f), FAUSTFLOAT(0.18f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "deg");
		ui_interface->addHorizontalSlider("Sway", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(9e+01f), FAUSTFLOAT(0.09f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.02f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00498f));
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
		float fSlow6 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 0.017453292f * (fSlow6 + fSlow5 * ftbl0Fw_rotateSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))]);
			float fTemp3 = std::sin(fTemp2);
			float fTemp4 = float(input1[i0]);
			float fTemp5 = std::cos(fTemp2);
			float fTemp6 = float(input0[i0]);
			output0[i0] = FAUSTFLOAT(fTemp6 * fTemp5 - fTemp4 * fTemp3);
			output1[i0] = FAUSTFLOAT(fTemp6 * fTemp3 + fTemp4 * fTemp5);
			iVec1[1] = iVec1[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
		}
	}
};
dsp* makeFw_rotate()    { return new Fw_rotate(); }

class Fw_binaural : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst2;
	float fConst3;
	int IOTA0;
	float fVec0[128];
	int iConst5;
	float fConst6;
	float fConst7;
	float fConst8;
	float fConst9;
	float fRec3[2];
	float fRec0[2];
	float fRec1[2];
	float fRec8[2];
	float fRec5[2];
	float fRec6[2];
 public:
	Fw_binaural() {}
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
		float fConst1 = std::max<float>(0.001f, std::min<float>(4.2e+03f, 0.499f * fConst0)) / fConst0;
		fConst2 = 15707.963f / (fConst0 * std::sin(6.2831855f * fConst1));
		fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst1, 1.5676547f)));
		float fConst4 = 0.5f * fConst0;
		iConst5 = int(fConst4) + 1;
		fConst6 = float(iConst5);
		fConst7 = 0.00033f * fConst0;
		fConst8 = fConst4 + -2.0f;
		fConst9 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5e+01f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 128; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec3[l1] = 0.0f;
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
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec6[l6] = 0.0f;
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
	virtual Fw_binaural* clone() {
		return new Fw_binaural();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "deg");
		ui_interface->addHorizontalSlider("Angle", &fHslider0, FAUSTFLOAT(5e+01f), FAUSTFLOAT(-1.8e+02f), FAUSTFLOAT(1.8e+02f), FAUSTFLOAT(0.36f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = 0.017453292f * float(fHslider0);
		float fSlow1 = 4.0f * std::cos(fSlow0);
		int iSlow2 = fSlow1 > 0.0f;
		float fSlow3 = fConst2 * std::pow(1e+01f, 0.05f * std::fabs(fSlow1));
		float fSlow4 = ((iSlow2) ? fConst2 : fSlow3);
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / (fConst3 * (fConst3 + fSlow4) + 1.0f));
		float fSlow6 = std::max<float>(std::fabs(fSlow4), 1.0f);
		float fSlow7 = std::sin(fSlow0);
		float fSlow8 = std::max<float>(0.0f, std::min<float>(fConst7 * (1.0f - fSlow7), fConst8));
		int iSlow9 = int(std::min<float>(fConst6, fSlow8));
		int iSlow10 = std::min<int>(iConst5, std::max<int>(0, iSlow9 + 1));
		float fSlow11 = std::floor(fSlow8);
		float fSlow12 = fSlow8 - fSlow11;
		int iSlow13 = std::min<int>(iConst5, std::max<int>(0, iSlow9));
		float fSlow14 = fSlow11 + (1.0f - fSlow8);
		float fSlow15 = std::tan(std::max<float>(0.0f, std::min<float>(fConst9 * (7.5e+03f * (fSlow7 + 1.0f) + 2.5e+03f), 1.5676547f)));
		float fSlow16 = fSlow15 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow15 + 1.0f));
		float fSlow17 = 2.0f * fSlow16;
		float fSlow18 = 0.45f * fSlow7 + 0.55f;
		float fSlow19 = ((iSlow2) ? fSlow3 : fConst2);
		float fSlow20 = std::sin(-fSlow0);
		float fSlow21 = std::max<float>(0.0f, std::min<float>(fConst7 * (1.0f - fSlow20), fConst8));
		int iSlow22 = int(std::min<float>(fConst6, fSlow21));
		int iSlow23 = std::min<int>(iConst5, std::max<int>(0, iSlow22 + 1));
		float fSlow24 = std::floor(fSlow21);
		float fSlow25 = fSlow21 - fSlow24;
		int iSlow26 = std::min<int>(iConst5, std::max<int>(0, iSlow22));
		float fSlow27 = fSlow24 + (1.0f - fSlow21);
		float fSlow28 = std::tan(std::max<float>(0.0f, std::min<float>(fConst9 * (7.5e+03f * (fSlow20 + 1.0f) + 2.5e+03f), 1.5676547f)));
		float fSlow29 = fSlow28 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow28 + 1.0f));
		float fSlow30 = 2.0f * fSlow29;
		float fSlow31 = 0.45f * fSlow20 + 0.55f;
		float fSlow32 = fSlow6 * fSlow5;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]) + float(input1[i0]);
			fVec0[IOTA0 & 127] = fTemp0;
			float fTemp1 = 0.5f * (fSlow14 * fVec0[(IOTA0 - iSlow13) & 127] + fSlow12 * fVec0[(IOTA0 - iSlow10) & 127]) - fRec3[1];
			fRec3[0] = fRec3[1] + fSlow17 * fTemp1;
			float fRec4 = fRec3[1] + fSlow16 * fTemp1;
			float fTemp2 = fSlow18 * fRec4 - (fSlow4 * fRec0[1] + (fConst3 * fSlow6 * fRec0[1] + fRec1[1]) / fSlow6) / fSlow6;
			float fTemp3 = fRec0[1] + fConst3 * fSlow6 * fTemp2 * fSlow5;
			fRec0[0] = 2.0f * fTemp3 - fRec0[1];
			float fTemp4 = fRec1[1] + fConst3 * fSlow6 * fTemp3;
			fRec1[0] = 2.0f * fTemp4 - fRec1[1];
			float fRec2 = fTemp2 * fSlow5 + (fTemp3 * fSlow19 + fTemp4 / fSlow6) / fSlow6;
			output0[i0] = FAUSTFLOAT(fRec2);
			float fTemp5 = 0.5f * (fSlow27 * fVec0[(IOTA0 - iSlow26) & 127] + fSlow25 * fVec0[(IOTA0 - iSlow23) & 127]) - fRec8[1];
			fRec8[0] = fRec8[1] + fSlow30 * fTemp5;
			float fRec9 = fRec8[1] + fSlow29 * fTemp5;
			float fTemp6 = fSlow31 * fRec9 - (fSlow4 * fRec5[1] + (fConst3 * fSlow6 * fRec5[1] + fRec6[1]) / fSlow6) / fSlow6;
			float fTemp7 = fRec5[1] + fConst3 * fSlow32 * fTemp6;
			fRec5[0] = 2.0f * fTemp7 - fRec5[1];
			float fTemp8 = fRec6[1] + fConst3 * fSlow6 * fTemp7;
			fRec6[0] = 2.0f * fTemp8 - fRec6[1];
			float fRec7 = fSlow5 * fTemp6 + (fSlow19 * fTemp7 + fTemp8 / fSlow6) / fSlow6;
			output1[i0] = FAUSTFLOAT(fRec7);
			IOTA0 = IOTA0 + 1;
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec8[1] = fRec8[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFw_binaural()    { return new Fw_binaural(); }

class Fv_vocode : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider2;
	int iRec6[2];
	float fRec0[2];
	float fRec1[2];
	float fConst3;
	float fConst4;
	float fConst5;
	float fRec8[2];
	float fRec9[2];
	FAUSTFLOAT fHslider3;
	float fConst6;
	float fRec7[2];
	float fRec11[2];
	float fRec12[2];
	float fConst7;
	float fConst8;
	float fConst9;
	float fRec15[2];
	float fRec16[2];
	float fRec14[2];
	float fRec18[2];
	float fRec19[2];
	float fConst10;
	float fConst11;
	float fConst12;
	float fRec22[2];
	float fRec23[2];
	float fRec21[2];
	float fRec25[2];
	float fRec26[2];
	float fConst13;
	float fConst14;
	float fConst15;
	float fRec29[2];
	float fRec30[2];
	float fRec28[2];
	float fRec32[2];
	float fRec33[2];
	float fConst16;
	float fConst17;
	float fConst18;
	float fRec36[2];
	float fRec37[2];
	float fRec35[2];
	float fRec39[2];
	float fRec40[2];
	float fConst19;
	float fConst20;
	float fConst21;
	float fRec43[2];
	float fRec44[2];
	float fRec42[2];
	float fRec46[2];
	float fRec47[2];
	float fConst22;
	float fConst23;
	float fConst24;
	float fRec50[2];
	float fRec51[2];
	float fRec49[2];
	float fRec53[2];
	float fRec54[2];
	float fConst25;
	float fConst26;
	float fConst27;
	float fRec57[2];
	float fRec58[2];
	float fRec56[2];
	float fRec60[2];
	float fRec61[2];
	float fConst28;
	float fConst29;
	float fConst30;
	float fRec64[2];
	float fRec65[2];
	float fRec63[2];
	float fRec67[2];
	float fRec68[2];
	float fConst31;
	float fConst32;
	float fConst33;
	float fRec71[2];
	float fRec72[2];
	float fRec70[2];
	FAUSTFLOAT fHslider4;
 public:
	Fv_vocode() {}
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
		fConst2 = 1.0f / fConst0;
		fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(29201.668f / fConst0, 1.5676547f)));
		fConst4 = -0.16666667f - fConst3;
		fConst5 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 * (fConst3 + 0.16666667f) + 1.0f));
		fConst6 = std::exp(-(333.33334f / fConst0));
		fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(18839.785f / fConst0, 1.5676547f)));
		fConst8 = -0.16666667f - fConst7;
		fConst9 = fConst7 * std::min<float>(3.4028235e+38f, 1.0f / (fConst7 * (fConst7 + 0.16666667f) + 1.0f));
		fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(12154.7f / fConst0, 1.5676547f)));
		fConst11 = -0.16666667f - fConst10;
		fConst12 = fConst10 * std::min<float>(3.4028235e+38f, 1.0f / (fConst10 * (fConst10 + 0.16666667f) + 1.0f));
		fConst13 = std::tan(std::max<float>(0.0f, std::min<float>(7841.742f / fConst0, 1.5676547f)));
		fConst14 = -0.16666667f - fConst13;
		fConst15 = fConst13 * std::min<float>(3.4028235e+38f, 1.0f / (fConst13 * (fConst13 + 0.16666667f) + 1.0f));
		fConst16 = std::tan(std::max<float>(0.0f, std::min<float>(5059.1885f / fConst0, 1.5676547f)));
		fConst17 = -0.16666667f - fConst16;
		fConst18 = fConst16 * std::min<float>(3.4028235e+38f, 1.0f / (fConst16 * (fConst16 + 0.16666667f) + 1.0f));
		fConst19 = std::tan(std::max<float>(0.0f, std::min<float>(3263.9927f / fConst0, 1.5676547f)));
		fConst20 = -0.16666667f - fConst19;
		fConst21 = fConst19 * std::min<float>(3.4028235e+38f, 1.0f / (fConst19 * (fConst19 + 0.16666667f) + 1.0f));
		fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(2105.8018f / fConst0, 1.5676547f)));
		fConst23 = -0.16666667f - fConst22;
		fConst24 = fConst22 * std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst22 + 0.16666667f) + 1.0f));
		fConst25 = std::tan(std::max<float>(0.0f, std::min<float>(1358.5818f / fConst0, 1.5676547f)));
		fConst26 = -0.16666667f - fConst25;
		fConst27 = fConst25 * std::min<float>(3.4028235e+38f, 1.0f / (fConst25 * (fConst25 + 0.16666667f) + 1.0f));
		fConst28 = std::tan(std::max<float>(0.0f, std::min<float>(876.50433f / fConst0, 1.5676547f)));
		fConst29 = -0.16666667f - fConst28;
		fConst30 = fConst28 * std::min<float>(3.4028235e+38f, 1.0f / (fConst28 * (fConst28 + 0.16666667f) + 1.0f));
		fConst31 = std::tan(std::max<float>(0.0f, std::min<float>(565.4867f / fConst0, 1.5676547f)));
		fConst32 = -0.16666667f - fConst31;
		fConst33 = fConst31 * std::min<float>(3.4028235e+38f, 1.0f / (fConst31 * (fConst31 + 0.16666667f) + 1.0f));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(1.1e+02f);
		fHslider2 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.03f);
		fHslider4 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec3[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec4[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec6[l2] = 0;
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
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec9[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec7[l7] = 0.0f;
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
	virtual Fv_vocode* clone() {
		return new Fv_vocode();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Blur", &fHslider3, FAUSTFLOAT(0.03f), FAUSTFLOAT(0.005f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.000495f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Pitch", &fHslider1, FAUSTFLOAT(1.1e+02f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(0.46f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Shift", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0015f));
		ui_interface->declare(&fHslider2, "5", "");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(1.5e+04f, 9295.18f * fSlow0), 1.5676547f)));
		float fSlow2 = -0.16666667f - fSlow1;
		float fSlow3 = std::fabs(float(fHslider1));
		float fSlow4 = fConst2 * fSlow3;
		float fSlow5 = 1.0737418e+09f * (fSlow4 - std::floor(fSlow4));
		float fSlow6 = std::floor(fSlow5);
		int iSlow7 = int(16777216.0f * (fSlow5 - fSlow6));
		int iSlow8 = int(fSlow6);
		float fSlow9 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow3));
		float fSlow10 = float(fHslider2);
		float fSlow11 = 4.656613e-10f * (1.0f - fSlow10);
		float fSlow12 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 * (fSlow1 + 0.16666667f) + 1.0f));
		float fSlow13 = float(fHslider3);
		int iSlow14 = std::fabs(fSlow13) < 1.1920929e-07f;
		float fSlow15 = ((iSlow14) ? 0.0f : std::exp(-(fConst2 / ((iSlow14) ? 1.0f : fSlow13))));
		float fSlow16 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(1.5e+04f, 5996.89f * fSlow0), 1.5676547f)));
		float fSlow17 = -0.16666667f - fSlow16;
		float fSlow18 = fSlow16 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow16 * (fSlow16 + 0.16666667f) + 1.0f));
		float fSlow19 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(1.5e+04f, 3868.9614f * fSlow0), 1.5676547f)));
		float fSlow20 = -0.16666667f - fSlow19;
		float fSlow21 = fSlow19 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow19 * (fSlow19 + 0.16666667f) + 1.0f));
		float fSlow22 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(1.5e+04f, 2496.104f * fSlow0), 1.5676547f)));
		float fSlow23 = -0.16666667f - fSlow22;
		float fSlow24 = fSlow22 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow22 * (fSlow22 + 0.16666667f) + 1.0f));
		float fSlow25 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(1.5e+04f, 1610.3898f * fSlow0), 1.5676547f)));
		float fSlow26 = -0.16666667f - fSlow25;
		float fSlow27 = fSlow25 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow25 * (fSlow25 + 0.16666667f) + 1.0f));
		float fSlow28 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(1.5e+04f, 1038.9612f * fSlow0), 1.5676547f)));
		float fSlow29 = -0.16666667f - fSlow28;
		float fSlow30 = fSlow28 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow28 * (fSlow28 + 0.16666667f) + 1.0f));
		float fSlow31 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(1.5e+04f, 670.2975f * fSlow0), 1.5676547f)));
		float fSlow32 = -0.16666667f - fSlow31;
		float fSlow33 = fSlow31 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow31 * (fSlow31 + 0.16666667f) + 1.0f));
		float fSlow34 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(1.5e+04f, 432.45f * fSlow0), 1.5676547f)));
		float fSlow35 = -0.16666667f - fSlow34;
		float fSlow36 = fSlow34 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow34 * (fSlow34 + 0.16666667f) + 1.0f));
		float fSlow37 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(1.5e+04f, 279.0f * fSlow0), 1.5676547f)));
		float fSlow38 = -0.16666667f - fSlow37;
		float fSlow39 = fSlow37 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow37 * (fSlow37 + 0.16666667f) + 1.0f));
		float fSlow40 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(1.5e+04f, 1.8e+02f * fSlow0), 1.5676547f)));
		float fSlow41 = -0.16666667f - fSlow40;
		float fSlow42 = fSlow40 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow40 * (fSlow40 + 0.16666667f) + 1.0f));
		float fSlow43 = float(fHslider4);
		float fSlow44 = 5.0f * fSlow43;
		float fSlow45 = 1.0f - fSlow43;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			int iTemp0 = iSlow7 + iRec4[1];
			int iTemp1 = iSlow8 + iRec3[1] + (iTemp0 >> 24);
			iRec3[0] = iTemp1 & 1073741823;
			iRec4[0] = iTemp0 & 16777215;
			int iRec5 = iTemp1;
			float fTemp2 = float(iRec5 & 1073741823);
			iRec6[0] = 1103515245 * iRec6[1] + 12345;
			float fTemp3 = fSlow11 * float(iRec6[0]) + fSlow10 * (2.0f * ((iRec5 > 1073741823) ? fSlow9 * fTemp2 + 1.0f : 9.313226e-10f * fTemp2) + -1.0f - fSlow4);
			float fTemp4 = fRec0[1] + fSlow12 * (fTemp3 + fSlow2 * fRec0[1] - fRec1[1]);
			fRec0[0] = 2.0f * fTemp4 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow1 * fTemp4) - fRec1[1];
			float fRec2 = fTemp4;
			float fTemp5 = float(input1[i0]);
			float fTemp6 = float(input0[i0]);
			float fTemp7 = 0.5f * (fTemp6 + fTemp5);
			float fTemp8 = fRec8[1] + fConst5 * (fTemp7 + fConst4 * fRec8[1] - fRec9[1]);
			fRec8[0] = 2.0f * fTemp8 - fRec8[1];
			fRec9[0] = 2.0f * (fRec9[1] + fConst3 * fTemp8) - fRec9[1];
			float fRec10 = fTemp8;
			float fTemp9 = std::fabs(fRec10);
			float fTemp10 = ((fTemp9 > fRec7[1]) ? fConst6 : fSlow15);
			fRec7[0] = fTemp9 * (1.0f - fTemp10) + fRec7[1] * fTemp10;
			float fTemp11 = fRec11[1] + fSlow18 * (fTemp3 + fSlow17 * fRec11[1] - fRec12[1]);
			fRec11[0] = 2.0f * fTemp11 - fRec11[1];
			fRec12[0] = 2.0f * (fRec12[1] + fSlow16 * fTemp11) - fRec12[1];
			float fRec13 = fTemp11;
			float fTemp12 = fRec15[1] + fConst9 * (fTemp7 + fConst8 * fRec15[1] - fRec16[1]);
			fRec15[0] = 2.0f * fTemp12 - fRec15[1];
			fRec16[0] = 2.0f * (fRec16[1] + fConst7 * fTemp12) - fRec16[1];
			float fRec17 = fTemp12;
			float fTemp13 = std::fabs(fRec17);
			float fTemp14 = ((fTemp13 > fRec14[1]) ? fConst6 : fSlow15);
			fRec14[0] = fTemp13 * (1.0f - fTemp14) + fRec14[1] * fTemp14;
			float fTemp15 = fRec18[1] + fSlow21 * (fTemp3 + fSlow20 * fRec18[1] - fRec19[1]);
			fRec18[0] = 2.0f * fTemp15 - fRec18[1];
			fRec19[0] = 2.0f * (fRec19[1] + fSlow19 * fTemp15) - fRec19[1];
			float fRec20 = fTemp15;
			float fTemp16 = fRec22[1] + fConst12 * (fTemp7 + fConst11 * fRec22[1] - fRec23[1]);
			fRec22[0] = 2.0f * fTemp16 - fRec22[1];
			fRec23[0] = 2.0f * (fRec23[1] + fConst10 * fTemp16) - fRec23[1];
			float fRec24 = fTemp16;
			float fTemp17 = std::fabs(fRec24);
			float fTemp18 = ((fTemp17 > fRec21[1]) ? fConst6 : fSlow15);
			fRec21[0] = fTemp17 * (1.0f - fTemp18) + fRec21[1] * fTemp18;
			float fTemp19 = fRec25[1] + fSlow24 * (fTemp3 + fSlow23 * fRec25[1] - fRec26[1]);
			fRec25[0] = 2.0f * fTemp19 - fRec25[1];
			fRec26[0] = 2.0f * (fRec26[1] + fSlow22 * fTemp19) - fRec26[1];
			float fRec27 = fTemp19;
			float fTemp20 = fRec29[1] + fConst15 * (fTemp7 + fConst14 * fRec29[1] - fRec30[1]);
			fRec29[0] = 2.0f * fTemp20 - fRec29[1];
			fRec30[0] = 2.0f * (fRec30[1] + fConst13 * fTemp20) - fRec30[1];
			float fRec31 = fTemp20;
			float fTemp21 = std::fabs(fRec31);
			float fTemp22 = ((fTemp21 > fRec28[1]) ? fConst6 : fSlow15);
			fRec28[0] = fTemp21 * (1.0f - fTemp22) + fRec28[1] * fTemp22;
			float fTemp23 = fRec32[1] + fSlow27 * (fTemp3 + fSlow26 * fRec32[1] - fRec33[1]);
			fRec32[0] = 2.0f * fTemp23 - fRec32[1];
			fRec33[0] = 2.0f * (fRec33[1] + fSlow25 * fTemp23) - fRec33[1];
			float fRec34 = fTemp23;
			float fTemp24 = fRec36[1] + fConst18 * (fTemp7 + fConst17 * fRec36[1] - fRec37[1]);
			fRec36[0] = 2.0f * fTemp24 - fRec36[1];
			fRec37[0] = 2.0f * (fRec37[1] + fConst16 * fTemp24) - fRec37[1];
			float fRec38 = fTemp24;
			float fTemp25 = std::fabs(fRec38);
			float fTemp26 = ((fTemp25 > fRec35[1]) ? fConst6 : fSlow15);
			fRec35[0] = fTemp25 * (1.0f - fTemp26) + fRec35[1] * fTemp26;
			float fTemp27 = fRec39[1] + fSlow30 * (fTemp3 + fSlow29 * fRec39[1] - fRec40[1]);
			fRec39[0] = 2.0f * fTemp27 - fRec39[1];
			fRec40[0] = 2.0f * (fRec40[1] + fSlow28 * fTemp27) - fRec40[1];
			float fRec41 = fTemp27;
			float fTemp28 = fRec43[1] + fConst21 * (fTemp7 + fConst20 * fRec43[1] - fRec44[1]);
			fRec43[0] = 2.0f * fTemp28 - fRec43[1];
			fRec44[0] = 2.0f * (fRec44[1] + fConst19 * fTemp28) - fRec44[1];
			float fRec45 = fTemp28;
			float fTemp29 = std::fabs(fRec45);
			float fTemp30 = ((fTemp29 > fRec42[1]) ? fConst6 : fSlow15);
			fRec42[0] = fTemp29 * (1.0f - fTemp30) + fRec42[1] * fTemp30;
			float fTemp31 = fRec46[1] + fSlow33 * (fTemp3 + fSlow32 * fRec46[1] - fRec47[1]);
			fRec46[0] = 2.0f * fTemp31 - fRec46[1];
			fRec47[0] = 2.0f * (fRec47[1] + fSlow31 * fTemp31) - fRec47[1];
			float fRec48 = fTemp31;
			float fTemp32 = fRec50[1] + fConst24 * (fTemp7 + fConst23 * fRec50[1] - fRec51[1]);
			fRec50[0] = 2.0f * fTemp32 - fRec50[1];
			fRec51[0] = 2.0f * (fRec51[1] + fConst22 * fTemp32) - fRec51[1];
			float fRec52 = fTemp32;
			float fTemp33 = std::fabs(fRec52);
			float fTemp34 = ((fTemp33 > fRec49[1]) ? fConst6 : fSlow15);
			fRec49[0] = fTemp33 * (1.0f - fTemp34) + fRec49[1] * fTemp34;
			float fTemp35 = fRec53[1] + fSlow36 * (fTemp3 + fSlow35 * fRec53[1] - fRec54[1]);
			fRec53[0] = 2.0f * fTemp35 - fRec53[1];
			fRec54[0] = 2.0f * (fRec54[1] + fSlow34 * fTemp35) - fRec54[1];
			float fRec55 = fTemp35;
			float fTemp36 = fRec57[1] + fConst27 * (fTemp7 + fConst26 * fRec57[1] - fRec58[1]);
			fRec57[0] = 2.0f * fTemp36 - fRec57[1];
			fRec58[0] = 2.0f * (fRec58[1] + fConst25 * fTemp36) - fRec58[1];
			float fRec59 = fTemp36;
			float fTemp37 = std::fabs(fRec59);
			float fTemp38 = ((fTemp37 > fRec56[1]) ? fConst6 : fSlow15);
			fRec56[0] = fTemp37 * (1.0f - fTemp38) + fRec56[1] * fTemp38;
			float fTemp39 = fRec60[1] + fSlow39 * (fTemp3 + fSlow38 * fRec60[1] - fRec61[1]);
			fRec60[0] = 2.0f * fTemp39 - fRec60[1];
			fRec61[0] = 2.0f * (fRec61[1] + fSlow37 * fTemp39) - fRec61[1];
			float fRec62 = fTemp39;
			float fTemp40 = fRec64[1] + fConst30 * (fTemp7 + fConst29 * fRec64[1] - fRec65[1]);
			fRec64[0] = 2.0f * fTemp40 - fRec64[1];
			fRec65[0] = 2.0f * (fRec65[1] + fConst28 * fTemp40) - fRec65[1];
			float fRec66 = fTemp40;
			float fTemp41 = std::fabs(fRec66);
			float fTemp42 = ((fTemp41 > fRec63[1]) ? fConst6 : fSlow15);
			fRec63[0] = fTemp41 * (1.0f - fTemp42) + fRec63[1] * fTemp42;
			float fTemp43 = fRec67[1] + fSlow42 * (fTemp3 + fSlow41 * fRec67[1] - fRec68[1]);
			fRec67[0] = 2.0f * fTemp43 - fRec67[1];
			fRec68[0] = 2.0f * (fRec68[1] + fSlow40 * fTemp43) - fRec68[1];
			float fRec69 = fTemp43;
			float fTemp44 = fRec71[1] + fConst33 * (fTemp7 + fConst32 * fRec71[1] - fRec72[1]);
			fRec71[0] = 2.0f * fTemp44 - fRec71[1];
			fRec72[0] = 2.0f * (fRec72[1] + fConst31 * fTemp44) - fRec72[1];
			float fRec73 = fTemp44;
			float fTemp45 = std::fabs(fRec73);
			float fTemp46 = ((fTemp45 > fRec70[1]) ? fConst6 : fSlow15);
			fRec70[0] = fTemp45 * (1.0f - fTemp46) + fRec70[1] * fTemp46;
			float fTemp47 = fSlow44 * (fRec70[0] * fRec69 + fRec63[0] * fRec62 + fRec56[0] * fRec55 + fRec49[0] * fRec48 + fRec42[0] * fRec41 + fRec35[0] * fRec34 + fRec28[0] * fRec27 + fRec21[0] * fRec20 + fRec14[0] * fRec13 + fRec7[0] * fRec2);
			output0[i0] = FAUSTFLOAT(fSlow45 * fTemp6 + fTemp47);
			output1[i0] = FAUSTFLOAT(fTemp47 + fSlow45 * fTemp5);
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			iRec6[1] = iRec6[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec7[1] = fRec7[0];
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
		}
	}
};
dsp* makeFv_vocode()    { return new Fv_vocode(); }

class Fv_resbank : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fRec0[2];
	float fRec1[2];
	float fConst2;
	float fRec3[2];
	float fRec4[2];
	float fConst3;
	float fRec6[2];
	float fRec7[2];
	float fConst4;
	float fRec9[2];
	float fRec10[2];
	float fConst5;
	float fRec12[2];
	float fRec13[2];
	float fConst6;
	float fRec15[2];
	float fRec16[2];
	FAUSTFLOAT fHslider2;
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
 public:
	Fv_resbank() {}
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
		fConst1 = 18.849556f / fConst0;
		fConst2 = 12.566371f / fConst0;
		fConst3 = 9.424778f / fConst0;
		fConst4 = 6.2831855f / fConst0;
		fConst5 = 4.712389f / fConst0;
		fConst6 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.1e+02f);
		fHslider1 = FAUSTFLOAT(9e+01f);
		fHslider2 = FAUSTFLOAT(0.6f);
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
	virtual Fv_resbank* clone() {
		return new Fv_resbank();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Root", &fHslider0, FAUSTFLOAT(1.1e+02f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(0.56f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(9e+01f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(0.59f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * fSlow0, 1.5676547f)));
		float fSlow2 = 1.0f / float(fHslider1);
		float fSlow3 = std::max<float>(std::fabs(fSlow2), 1.0f);
		float fSlow4 = fSlow3 * fSlow1;
		float fSlow5 = 1.0f / fSlow3;
		float fSlow6 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 * (fSlow2 + fSlow1) + 1.0f));
		float fSlow7 = 0.4f / fSlow3;
		float fSlow8 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * fSlow0, 1.5676547f)));
		float fSlow9 = fSlow3 * fSlow8;
		float fSlow10 = fSlow9 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow8 * (fSlow2 + fSlow8) + 1.0f));
		float fSlow11 = 0.45454547f / fSlow3;
		float fSlow12 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow0, 1.5676547f)));
		float fSlow13 = fSlow3 * fSlow12;
		float fSlow14 = fSlow13 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow12 * (fSlow2 + fSlow12) + 1.0f));
		float fSlow15 = 0.5263158f / fSlow3;
		float fSlow16 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * fSlow0, 1.5676547f)));
		float fSlow17 = fSlow3 * fSlow16;
		float fSlow18 = fSlow17 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow16 * (fSlow2 + fSlow16) + 1.0f));
		float fSlow19 = 0.625f / fSlow3;
		float fSlow20 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * fSlow0, 1.5676547f)));
		float fSlow21 = fSlow3 * fSlow20;
		float fSlow22 = fSlow21 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow20 * (fSlow2 + fSlow20) + 1.0f));
		float fSlow23 = 0.7692308f / fSlow3;
		float fSlow24 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * fSlow0, 1.5676547f)));
		float fSlow25 = fSlow3 * fSlow24;
		float fSlow26 = fSlow25 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow24 * (fSlow2 + fSlow24) + 1.0f));
		float fSlow27 = float(fHslider2);
		float fSlow28 = 2.5f * fSlow27;
		float fSlow29 = 1.0f - fSlow27;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fRec0[1] + fSlow6 * (fTemp0 - fSlow5 * (fSlow2 * fRec0[1] + fSlow5 * (fSlow4 * fRec0[1] + fRec1[1])));
			fRec0[0] = 2.0f * fTemp1 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow4 * fTemp1) - fRec1[1];
			float fRec2 = fSlow7 * fTemp1;
			float fTemp2 = fRec3[1] + fSlow10 * (fTemp0 - fSlow5 * (fSlow2 * fRec3[1] + fSlow5 * (fSlow9 * fRec3[1] + fRec4[1])));
			fRec3[0] = 2.0f * fTemp2 - fRec3[1];
			fRec4[0] = 2.0f * (fRec4[1] + fSlow9 * fTemp2) - fRec4[1];
			float fRec5 = fSlow11 * fTemp2;
			float fTemp3 = fRec6[1] + fSlow14 * (fTemp0 - fSlow5 * (fSlow2 * fRec6[1] + fSlow5 * (fSlow13 * fRec6[1] + fRec7[1])));
			fRec6[0] = 2.0f * fTemp3 - fRec6[1];
			fRec7[0] = 2.0f * (fRec7[1] + fSlow13 * fTemp3) - fRec7[1];
			float fRec8 = fSlow15 * fTemp3;
			float fTemp4 = fRec9[1] + fSlow18 * (fTemp0 - fSlow5 * (fSlow2 * fRec9[1] + fSlow5 * (fSlow17 * fRec9[1] + fRec10[1])));
			fRec9[0] = 2.0f * fTemp4 - fRec9[1];
			fRec10[0] = 2.0f * (fRec10[1] + fSlow17 * fTemp4) - fRec10[1];
			float fRec11 = fSlow19 * fTemp4;
			float fTemp5 = fRec12[1] + fSlow22 * (fTemp0 - fSlow5 * (fSlow2 * fRec12[1] + fSlow5 * (fSlow21 * fRec12[1] + fRec13[1])));
			fRec12[0] = 2.0f * fTemp5 - fRec12[1];
			fRec13[0] = 2.0f * (fRec13[1] + fSlow21 * fTemp5) - fRec13[1];
			float fRec14 = fSlow23 * fTemp5;
			float fTemp6 = fRec15[1] + fSlow26 * (fTemp0 - fSlow5 * (fSlow2 * fRec15[1] + fSlow5 * (fSlow25 * fRec15[1] + fRec16[1])));
			fRec15[0] = 2.0f * fTemp6 - fRec15[1];
			fRec16[0] = 2.0f * (fRec16[1] + fSlow25 * fTemp6) - fRec16[1];
			float fRec17 = fSlow5 * fTemp6;
			output0[i0] = FAUSTFLOAT(fSlow29 * fTemp0 + fSlow28 * (fRec17 + fRec14 + fRec11 + fRec8 + fRec5 + fRec2));
			float fTemp7 = float(input1[i0]);
			float fTemp8 = fRec18[1] + fSlow6 * (fTemp7 - fSlow5 * (fSlow2 * fRec18[1] + fSlow5 * (fSlow4 * fRec18[1] + fRec19[1])));
			fRec18[0] = 2.0f * fTemp8 - fRec18[1];
			fRec19[0] = 2.0f * (fRec19[1] + fSlow4 * fTemp8) - fRec19[1];
			float fRec20 = fSlow7 * fTemp8;
			float fTemp9 = fRec21[1] + fSlow10 * (fTemp7 - fSlow5 * (fSlow2 * fRec21[1] + fSlow5 * (fSlow9 * fRec21[1] + fRec22[1])));
			fRec21[0] = 2.0f * fTemp9 - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] + fSlow9 * fTemp9) - fRec22[1];
			float fRec23 = fSlow11 * fTemp9;
			float fTemp10 = fRec24[1] + fSlow14 * (fTemp7 - fSlow5 * (fSlow2 * fRec24[1] + fSlow5 * (fSlow13 * fRec24[1] + fRec25[1])));
			fRec24[0] = 2.0f * fTemp10 - fRec24[1];
			fRec25[0] = 2.0f * (fRec25[1] + fSlow13 * fTemp10) - fRec25[1];
			float fRec26 = fSlow15 * fTemp10;
			float fTemp11 = fRec27[1] + fSlow18 * (fTemp7 - fSlow5 * (fSlow2 * fRec27[1] + fSlow5 * (fSlow17 * fRec27[1] + fRec28[1])));
			fRec27[0] = 2.0f * fTemp11 - fRec27[1];
			fRec28[0] = 2.0f * (fRec28[1] + fSlow17 * fTemp11) - fRec28[1];
			float fRec29 = fSlow19 * fTemp11;
			float fTemp12 = fRec30[1] + fSlow22 * (fTemp7 - fSlow5 * (fSlow2 * fRec30[1] + fSlow5 * (fSlow21 * fRec30[1] + fRec31[1])));
			fRec30[0] = 2.0f * fTemp12 - fRec30[1];
			fRec31[0] = 2.0f * (fRec31[1] + fSlow21 * fTemp12) - fRec31[1];
			float fRec32 = fSlow23 * fTemp12;
			float fTemp13 = fRec33[1] + fSlow26 * (fTemp7 - fSlow5 * (fSlow2 * fRec33[1] + fSlow5 * (fSlow25 * fRec33[1] + fRec34[1])));
			fRec33[0] = 2.0f * fTemp13 - fRec33[1];
			fRec34[0] = 2.0f * (fRec34[1] + fSlow25 * fTemp13) - fRec34[1];
			float fRec35 = fSlow5 * fTemp13;
			output1[i0] = FAUSTFLOAT(fSlow29 * fTemp7 + fSlow28 * (fRec35 + fRec32 + fRec29 + fRec26 + fRec23 + fRec20));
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
		}
	}
};
dsp* makeFv_resbank()    { return new Fv_resbank(); }

class Fv_chordres : public dsp {
 private:
	int IOTA0;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider2;
	float fConst1;
	float fRec1[2];
	FAUSTFLOAT fHslider3;
	float fRec0[4096];
	FAUSTFLOAT fHslider4;
	float fRec4[2];
	float fRec3[4096];
	FAUSTFLOAT fHslider5;
	float fRec7[2];
	float fRec6[4096];
	float fRec10[2];
	float fRec9[4096];
	FAUSTFLOAT fHslider6;
	float fRec13[2];
	float fRec12[4096];
	float fRec16[2];
	float fRec15[4096];
	float fRec19[2];
	float fRec18[4096];
	float fRec22[2];
	float fRec21[4096];
 public:
	Fv_chordres() {}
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
		fHslider0 = FAUSTFLOAT(12.0f);
		fHslider1 = FAUSTFLOAT(1.1e+02f);
		fHslider2 = FAUSTFLOAT(5e+03f);
		fHslider3 = FAUSTFLOAT(2.0f);
		fHslider4 = FAUSTFLOAT(7.0f);
		fHslider5 = FAUSTFLOAT(4.0f);
		fHslider6 = FAUSTFLOAT(0.7f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 4096; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec4[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 4096; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec7[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 4096; l5 = l5 + 1) {
			fRec6[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec10[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 4096; l7 = l7 + 1) {
			fRec9[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec13[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 4096; l9 = l9 + 1) {
			fRec12[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec16[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 4096; l11 = l11 + 1) {
			fRec15[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec19[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 4096; l13 = l13 + 1) {
			fRec18[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec22[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 4096; l15 = l15 + 1) {
			fRec21[l15] = 0.0f;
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
	virtual Fv_chordres* clone() {
		return new Fv_chordres();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider6, "1", "");
		ui_interface->addHorizontalSlider("Strings", &fHslider6, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(5e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.5f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0078f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Root", &fHslider1, FAUSTFLOAT(1.1e+02f), FAUSTFLOAT(55.0f), FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(0.385f));
		ui_interface->declare(&fHslider5, "5", "");
		ui_interface->addHorizontalSlider("Third", &fHslider5, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(11.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider4, "6", "");
		ui_interface->addHorizontalSlider("Fifth", &fHslider4, FAUSTFLOAT(7.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider0, "7", "");
		ui_interface->addHorizontalSlider("Top", &fHslider0, FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider1);
		float fSlow1 = std::max<float>(0.0f, std::min<float>(fConst0 / (fSlow0 * std::pow(2.0f, 0.083333336f * float(fHslider0))), 1.31e+05f));
		int iSlow2 = int(std::min<float>(131073.0f, fSlow1));
		int iSlow3 = std::min<int>(131073, std::max<int>(0, iSlow2 + 1)) + 1;
		float fSlow4 = std::floor(fSlow1);
		float fSlow5 = fSlow1 - fSlow4;
		int iSlow6 = std::min<int>(131073, std::max<int>(0, iSlow2)) + 1;
		float fSlow7 = fSlow4 + (1.0f - fSlow1);
		float fSlow8 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider2), 1.5676547f)));
		float fSlow9 = fSlow8 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow8 + 1.0f));
		float fSlow10 = 2.0f * fSlow9;
		float fSlow11 = std::pow(0.001f, 1.0f / (fSlow0 * float(fHslider3)));
		float fSlow12 = std::max<float>(0.0f, std::min<float>(fConst0 / (fSlow0 * std::pow(2.0f, 0.083333336f * float(fHslider4))), 1.31e+05f));
		int iSlow13 = int(std::min<float>(131073.0f, fSlow12));
		int iSlow14 = std::min<int>(131073, std::max<int>(0, iSlow13 + 1)) + 1;
		float fSlow15 = std::floor(fSlow12);
		float fSlow16 = fSlow12 - fSlow15;
		int iSlow17 = std::min<int>(131073, std::max<int>(0, iSlow13)) + 1;
		float fSlow18 = fSlow15 + (1.0f - fSlow12);
		float fSlow19 = std::max<float>(0.0f, std::min<float>(fConst0 / (fSlow0 * std::pow(2.0f, 0.083333336f * float(fHslider5))), 1.31e+05f));
		int iSlow20 = int(std::min<float>(131073.0f, fSlow19));
		int iSlow21 = std::min<int>(131073, std::max<int>(0, iSlow20 + 1)) + 1;
		float fSlow22 = std::floor(fSlow19);
		float fSlow23 = fSlow19 - fSlow22;
		int iSlow24 = std::min<int>(131073, std::max<int>(0, iSlow20)) + 1;
		float fSlow25 = fSlow22 + (1.0f - fSlow19);
		float fSlow26 = std::max<float>(0.0f, std::min<float>(fConst0 / fSlow0, 1.31e+05f));
		int iSlow27 = int(std::min<float>(131073.0f, fSlow26));
		int iSlow28 = std::min<int>(131073, std::max<int>(0, iSlow27 + 1)) + 1;
		float fSlow29 = std::floor(fSlow26);
		float fSlow30 = fSlow26 - fSlow29;
		int iSlow31 = std::min<int>(131073, std::max<int>(0, iSlow27)) + 1;
		float fSlow32 = fSlow29 + (1.0f - fSlow26);
		float fSlow33 = float(fHslider6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow7 * fRec0[(IOTA0 - iSlow6) & 4095] + fSlow5 * fRec0[(IOTA0 - iSlow3) & 4095] - fRec1[1];
			fRec1[0] = fRec1[1] + fSlow10 * fTemp0;
			float fRec2 = fRec1[1] + fSlow9 * fTemp0;
			float fTemp1 = float(input0[i0]);
			float fTemp2 = 0.12f * fTemp1;
			fRec0[IOTA0 & 4095] = fTemp2 + fSlow11 * fRec2;
			float fTemp3 = fSlow18 * fRec3[(IOTA0 - iSlow17) & 4095] + fSlow16 * fRec3[(IOTA0 - iSlow14) & 4095] - fRec4[1];
			fRec4[0] = fRec4[1] + fSlow10 * fTemp3;
			float fRec5 = fRec4[1] + fSlow9 * fTemp3;
			fRec3[IOTA0 & 4095] = fTemp2 + fSlow11 * fRec5;
			float fTemp4 = fSlow25 * fRec6[(IOTA0 - iSlow24) & 4095] + fSlow23 * fRec6[(IOTA0 - iSlow21) & 4095] - fRec7[1];
			fRec7[0] = fRec7[1] + fSlow10 * fTemp4;
			float fRec8 = fRec7[1] + fSlow9 * fTemp4;
			fRec6[IOTA0 & 4095] = fTemp2 + fSlow11 * fRec8;
			float fTemp5 = fSlow32 * fRec9[(IOTA0 - iSlow31) & 4095] + fSlow30 * fRec9[(IOTA0 - iSlow28) & 4095] - fRec10[1];
			fRec10[0] = fRec10[1] + fSlow10 * fTemp5;
			float fRec11 = fRec10[1] + fSlow9 * fTemp5;
			fRec9[IOTA0 & 4095] = fSlow11 * fRec11 + fTemp2;
			output0[i0] = FAUSTFLOAT(fTemp1 + fSlow33 * (fRec9[IOTA0 & 4095] + fRec6[IOTA0 & 4095] + fRec3[IOTA0 & 4095] + fRec0[IOTA0 & 4095]));
			float fTemp6 = fSlow7 * fRec12[(IOTA0 - iSlow6) & 4095] + fSlow5 * fRec12[(IOTA0 - iSlow3) & 4095] - fRec13[1];
			fRec13[0] = fRec13[1] + fSlow10 * fTemp6;
			float fRec14 = fRec13[1] + fSlow9 * fTemp6;
			float fTemp7 = float(input1[i0]);
			float fTemp8 = 0.12f * fTemp7;
			fRec12[IOTA0 & 4095] = fTemp8 + fSlow11 * fRec14;
			float fTemp9 = fSlow18 * fRec15[(IOTA0 - iSlow17) & 4095] + fSlow16 * fRec15[(IOTA0 - iSlow14) & 4095] - fRec16[1];
			fRec16[0] = fRec16[1] + fSlow10 * fTemp9;
			float fRec17 = fRec16[1] + fSlow9 * fTemp9;
			fRec15[IOTA0 & 4095] = fTemp8 + fSlow11 * fRec17;
			float fTemp10 = fSlow25 * fRec18[(IOTA0 - iSlow24) & 4095] + fSlow23 * fRec18[(IOTA0 - iSlow21) & 4095] - fRec19[1];
			fRec19[0] = fRec19[1] + fSlow10 * fTemp10;
			float fRec20 = fRec19[1] + fSlow9 * fTemp10;
			fRec18[IOTA0 & 4095] = fTemp8 + fSlow11 * fRec20;
			float fTemp11 = fSlow32 * fRec21[(IOTA0 - iSlow31) & 4095] + fSlow30 * fRec21[(IOTA0 - iSlow28) & 4095] - fRec22[1];
			fRec22[0] = fRec22[1] + fSlow10 * fTemp11;
			float fRec23 = fRec22[1] + fSlow9 * fTemp11;
			fRec21[IOTA0 & 4095] = fSlow11 * fRec23 + fTemp8;
			output1[i0] = FAUSTFLOAT(fTemp7 + fSlow33 * (fRec21[IOTA0 & 4095] + fRec18[IOTA0 & 4095] + fRec15[IOTA0 & 4095] + fRec12[IOTA0 & 4095]));
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
			fRec4[1] = fRec4[0];
			fRec7[1] = fRec7[0];
			fRec10[1] = fRec10[0];
			fRec13[1] = fRec13[0];
			fRec16[1] = fRec16[0];
			fRec19[1] = fRec19[0];
			fRec22[1] = fRec22[0];
		}
	}
};
dsp* makeFv_chordres()    { return new Fv_chordres(); }

class Fv_freqshift : public dsp {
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
	FAUSTFLOAT fHslider1;
	float fRec13[3];
	float fRec12[3];
	float fRec11[3];
	float fRec10[3];
	FAUSTFLOAT fHslider2;
	float fRec14[2];
	float fRec15[2];
	float fRec19[3];
	float fRec18[3];
	float fRec17[3];
	float fRec16[3];
	float fVec2[2];
 public:
	Fv_freqshift() {}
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
		fHslider0 = FAUSTFLOAT(6e+01f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(2.0f);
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
	virtual Fv_freqshift* clone() {
		return new Fv_freqshift();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Shift", &fHslider0, FAUSTFLOAT(6e+01f), FAUSTFLOAT(-5e+02f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Sides", &fHslider2, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst0 * fSlow0;
		float fSlow2 = std::cos(fSlow1);
		float fSlow3 = std::sin(fSlow1);
		float fSlow4 = float(fHslider1);
		float fSlow5 = 1.0f - fSlow4;
		float fSlow6 = fConst0 * (float(fHslider2) + fSlow0);
		float fSlow7 = std::cos(fSlow6);
		float fSlow8 = std::sin(fSlow6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fRec3[0] = fTemp0 + 0.1617585f * fRec3[2];
			fRec2[0] = 0.1617585f * fRec3[0] + 0.73302895f * fRec2[2] - fRec3[2];
			fRec1[0] = 0.73302895f * fRec2[0] + 0.9453497f * fRec1[2] - fRec2[2];
			fRec0[0] = 0.9453497f * fRec1[0] + 0.99059916f * fRec0[2] - fRec1[2];
			iVec0[0] = 1;
			fRec4[0] = fSlow3 * fRec5[1] + fSlow2 * fRec4[1];
			float fTemp1 = float(1 - iVec0[1]);
			fRec5[0] = fTemp1 + fSlow2 * fRec5[1] - fSlow3 * fRec4[1];
			fRec9[0] = fTemp0 + 0.47940087f * fRec9[2];
			fRec8[0] = 0.47940087f * fRec9[0] + 0.8762185f * fRec8[2] - fRec9[2];
			fRec7[0] = 0.8762185f * fRec8[0] + 0.9765976f * fRec7[2] - fRec8[2];
			fRec6[0] = 0.9765976f * fRec7[0] + 0.9974992f * fRec6[2] - fRec7[2];
			fVec1[0] = 0.9974992f * fRec6[0] - fRec6[2];
			output0[i0] = FAUSTFLOAT(fSlow5 * fTemp0 + fSlow4 * (fRec4[0] * fVec1[1] - fRec5[0] * (0.99059916f * fRec0[0] - fRec0[2])));
			float fTemp2 = float(input1[i0]);
			fRec13[0] = fTemp2 + 0.1617585f * fRec13[2];
			fRec12[0] = 0.1617585f * fRec13[0] + 0.73302895f * fRec12[2] - fRec13[2];
			fRec11[0] = 0.73302895f * fRec12[0] + 0.9453497f * fRec11[2] - fRec12[2];
			fRec10[0] = 0.9453497f * fRec11[0] + 0.99059916f * fRec10[2] - fRec11[2];
			fRec14[0] = fSlow8 * fRec15[1] + fSlow7 * fRec14[1];
			fRec15[0] = fTemp1 + fSlow7 * fRec15[1] - fSlow8 * fRec14[1];
			fRec19[0] = fTemp2 + 0.47940087f * fRec19[2];
			fRec18[0] = 0.47940087f * fRec19[0] + 0.8762185f * fRec18[2] - fRec19[2];
			fRec17[0] = 0.8762185f * fRec18[0] + 0.9765976f * fRec17[2] - fRec18[2];
			fRec16[0] = 0.9765976f * fRec17[0] + 0.9974992f * fRec16[2] - fRec17[2];
			fVec2[0] = 0.9974992f * fRec16[0] - fRec16[2];
			output1[i0] = FAUSTFLOAT(fSlow5 * fTemp2 + fSlow4 * (fRec14[0] * fVec2[1] - fRec15[0] * (0.99059916f * fRec10[0] - fRec10[2])));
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
dsp* makeFv_freqshift()    { return new Fv_freqshift(); }

class Fv_barber : public dsp {
 private:
	int iVec0[2];
	float fRec4[3];
	float fRec3[3];
	float fRec2[3];
	float fRec1[3];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec5[2];
	float fRec6[2];
	float fRec10[3];
	float fRec9[3];
	float fRec8[3];
	float fRec7[3];
	float fVec1[2];
	int IOTA0;
	float fVec2[8192];
	int iConst3;
	float fConst4;
	FAUSTFLOAT fHslider1;
	float fConst5;
	float fConst6;
	FAUSTFLOAT fHslider2;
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
	float fVec4[8192];
	float fRec11[2];
 public:
	Fv_barber() {}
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
		float fConst2 = 0.5f * fConst0;
		iConst3 = int(fConst2) + 1;
		fConst4 = float(iConst3);
		fConst5 = 0.004f * fConst0;
		fConst6 = fConst2 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.2f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(0.75f);
		fHslider3 = FAUSTFLOAT(0.5f);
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
		for (int l12 = 0; l12 < 8192; l12 = l12 + 1) {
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
		for (int l23 = 0; l23 < 8192; l23 = l23 + 1) {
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
	virtual Fv_barber* clone() {
		return new Fv_barber();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rise", &fHslider0, FAUSTFLOAT(1.2f), FAUSTFLOAT(-8.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.016f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Size", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0079f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Feedback", &fHslider2, FAUSTFLOAT(0.75f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst1 * float(fHslider0);
		float fSlow1 = std::cos(fSlow0);
		float fSlow2 = std::sin(fSlow0);
		float fSlow3 = std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider1), fConst6));
		int iSlow4 = int(std::min<float>(fConst4, fSlow3));
		int iSlow5 = std::min<int>(iConst3, std::max<int>(0, iSlow4 + 1));
		float fSlow6 = std::floor(fSlow3);
		float fSlow7 = fSlow3 - fSlow6;
		int iSlow8 = std::min<int>(iConst3, std::max<int>(0, iSlow4));
		float fSlow9 = fSlow6 + (1.0f - fSlow3);
		float fSlow10 = float(fHslider2);
		float fSlow11 = float(fHslider3);
		float fSlow12 = 1.0f - fSlow11;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fRec4[0] = fRec0[1] + 0.1617585f * fRec4[2];
			fRec3[0] = 0.1617585f * fRec4[0] + 0.73302895f * fRec3[2] - fRec4[2];
			fRec2[0] = 0.73302895f * fRec3[0] + 0.9453497f * fRec2[2] - fRec3[2];
			fRec1[0] = 0.9453497f * fRec2[0] + 0.99059916f * fRec1[2] - fRec2[2];
			fRec5[0] = fSlow2 * fRec6[1] + fSlow1 * fRec5[1];
			fRec6[0] = float(1 - iVec0[1]) + fSlow1 * fRec6[1] - fSlow2 * fRec5[1];
			fRec10[0] = fRec0[1] + 0.47940087f * fRec10[2];
			fRec9[0] = 0.47940087f * fRec10[0] + 0.8762185f * fRec9[2] - fRec10[2];
			fRec8[0] = 0.8762185f * fRec9[0] + 0.9765976f * fRec8[2] - fRec9[2];
			fRec7[0] = 0.9765976f * fRec8[0] + 0.9974992f * fRec7[2] - fRec8[2];
			fVec1[0] = 0.9974992f * fRec7[0] - fRec7[2];
			float fTemp0 = fRec5[0] * fVec1[1] - fRec6[0] * (0.99059916f * fRec1[0] - fRec1[2]);
			fVec2[IOTA0 & 8191] = fTemp0;
			float fTemp1 = float(input0[i0]);
			fRec0[0] = fTemp1 + fSlow10 * (fSlow9 * fVec2[(IOTA0 - iSlow8) & 8191] + fSlow7 * fVec2[(IOTA0 - iSlow5) & 8191]);
			output0[i0] = FAUSTFLOAT(fSlow12 * fTemp1 + fSlow11 * fRec0[0]);
			fRec15[0] = fRec11[1] + 0.1617585f * fRec15[2];
			fRec14[0] = 0.1617585f * fRec15[0] + 0.73302895f * fRec14[2] - fRec15[2];
			fRec13[0] = 0.73302895f * fRec14[0] + 0.9453497f * fRec13[2] - fRec14[2];
			fRec12[0] = 0.9453497f * fRec13[0] + 0.99059916f * fRec12[2] - fRec13[2];
			fRec19[0] = fRec11[1] + 0.47940087f * fRec19[2];
			fRec18[0] = 0.47940087f * fRec19[0] + 0.8762185f * fRec18[2] - fRec19[2];
			fRec17[0] = 0.8762185f * fRec18[0] + 0.9765976f * fRec17[2] - fRec18[2];
			fRec16[0] = 0.9765976f * fRec17[0] + 0.9974992f * fRec16[2] - fRec17[2];
			fVec3[0] = 0.9974992f * fRec16[0] - fRec16[2];
			float fTemp2 = fRec5[0] * fVec3[1] - fRec6[0] * (0.99059916f * fRec12[0] - fRec12[2]);
			fVec4[IOTA0 & 8191] = fTemp2;
			float fTemp3 = float(input1[i0]);
			fRec11[0] = fTemp3 + fSlow10 * (fSlow9 * fVec4[(IOTA0 - iSlow8) & 8191] + fSlow7 * fVec4[(IOTA0 - iSlow5) & 8191]);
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
dsp* makeFv_barber()    { return new Fv_barber(); }

class Fv_stereoshift : public dsp {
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
	FAUSTFLOAT fHslider1;
	float fRec13[3];
	float fRec12[3];
	float fRec11[3];
	float fRec10[3];
	float fRec14[2];
	float fRec15[2];
	float fRec19[3];
	float fRec18[3];
	float fRec17[3];
	float fRec16[3];
	float fVec2[2];
 public:
	Fv_stereoshift() {}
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
		fHslider0 = FAUSTFLOAT(3.0f);
		fHslider1 = FAUSTFLOAT(0.7f);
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
	virtual Fv_stereoshift* clone() {
		return new Fv_stereoshift();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Amount", &fHslider0, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.05f), FAUSTFLOAT(8e+01f), FAUSTFLOAT(0.07995f));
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
		float fSlow4 = 1.0f - fSlow3;
		float fSlow5 = std::cos(-fSlow0);
		float fSlow6 = std::sin(-fSlow0);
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
			output0[i0] = FAUSTFLOAT(fSlow4 * fTemp0 + fSlow3 * (fRec4[0] * fVec1[1] - fRec5[0] * (0.99059916f * fRec0[0] - fRec0[2])));
			float fTemp2 = float(input1[i0]);
			fRec13[0] = fTemp2 + 0.1617585f * fRec13[2];
			fRec12[0] = 0.1617585f * fRec13[0] + 0.73302895f * fRec12[2] - fRec13[2];
			fRec11[0] = 0.73302895f * fRec12[0] + 0.9453497f * fRec11[2] - fRec12[2];
			fRec10[0] = 0.9453497f * fRec11[0] + 0.99059916f * fRec10[2] - fRec11[2];
			fRec14[0] = fSlow6 * fRec15[1] + fSlow5 * fRec14[1];
			fRec15[0] = fTemp1 + fSlow5 * fRec15[1] - fSlow6 * fRec14[1];
			fRec19[0] = fTemp2 + 0.47940087f * fRec19[2];
			fRec18[0] = 0.47940087f * fRec19[0] + 0.8762185f * fRec18[2] - fRec19[2];
			fRec17[0] = 0.8762185f * fRec18[0] + 0.9765976f * fRec17[2] - fRec18[2];
			fRec16[0] = 0.9765976f * fRec17[0] + 0.9974992f * fRec16[2] - fRec17[2];
			fVec2[0] = 0.9974992f * fRec16[0] - fRec16[2];
			output1[i0] = FAUSTFLOAT(fSlow4 * fTemp2 + fSlow3 * (fRec14[0] * fVec2[1] - fRec15[0] * (0.99059916f * fRec10[0] - fRec10[2])));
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
dsp* makeFv_stereoshift()    { return new Fv_stereoshift(); }

class Fv_bodies : public dsp {
 private:
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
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
	FAUSTFLOAT fHslider2;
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
 public:
	Fv_bodies() {}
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
		fEntry0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(18.0f);
		fHslider2 = FAUSTFLOAT(0.6f);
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
	virtual Fv_bodies* clone() {
		return new Fv_bodies();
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
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Size", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(0.84f));
		ui_interface->declare(&fEntry0, "3", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Box':0;'Pipe':1;'Pan':2;'Sheet':3}");
		ui_interface->addNumEntry("Object", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(18.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(1.2e+02f), FAUSTFLOAT(0.118f));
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
		int iSlow3 = fSlow0 >= 3.0f;
		float fSlow4 = fConst0 * float(fHslider0);
		float fSlow5 = std::tan(std::max<float>(0.0f, std::min<float>(fSlow4 * ((iSlow1) ? ((iSlow3) ? 5.93f : 13.3f) : ((iSlow2) ? 9.0f : 3.1f)), 1.5676547f)));
		float fSlow6 = 1.0f / float(fHslider1);
		float fSlow7 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow5 * (fSlow6 + fSlow5) + 1.0f));
		float fSlow8 = std::max<float>(std::fabs(fSlow6), 1.0f);
		float fSlow9 = 1.0f / fSlow8;
		float fSlow10 = 0.3846154f / fSlow8;
		float fSlow11 = std::tan(std::max<float>(0.0f, std::min<float>(fSlow4 * ((iSlow1) ? ((iSlow3) ? 3.77f : 8.93f) : ((iSlow2) ? 7.0f : 2.4f)), 1.5676547f)));
		float fSlow12 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow11 * (fSlow6 + fSlow11) + 1.0f));
		float fSlow13 = 0.45454547f / fSlow8;
		float fSlow14 = std::tan(std::max<float>(0.0f, std::min<float>(fSlow4 * ((iSlow1) ? ((iSlow3) ? 2.27f : 5.4f) : ((iSlow2) ? 5.0f : 1.83f)), 1.5676547f)));
		float fSlow15 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow14 * (fSlow6 + fSlow14) + 1.0f));
		float fSlow16 = 0.5555556f / fSlow8;
		float fSlow17 = std::tan(std::max<float>(0.0f, std::min<float>(fSlow4 * ((iSlow1) ? ((iSlow3) ? 1.41f : 2.76f) : ((iSlow2) ? 3.0f : 1.31f)), 1.5676547f)));
		float fSlow18 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow17 * (fSlow6 + fSlow17) + 1.0f));
		float fSlow19 = 0.71428573f / fSlow8;
		float fSlow20 = std::tan(std::max<float>(0.0f, std::min<float>(fSlow4, 1.5676547f)));
		float fSlow21 = fSlow8 * fSlow20;
		float fSlow22 = fSlow21 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow20 * (fSlow6 + fSlow20) + 1.0f));
		float fSlow23 = float(fHslider2);
		float fSlow24 = 1.6f * fSlow23;
		float fSlow25 = 1.0f - fSlow23;
		float fSlow26 = fSlow5 * fSlow7;
		float fSlow27 = fSlow11 * fSlow12;
		float fSlow28 = fSlow14 * fSlow15;
		float fSlow29 = fSlow17 * fSlow18;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fRec0[1] + fSlow8 * fSlow5 * (fTemp0 - fSlow9 * (fSlow6 * fRec0[1] + fSlow9 * (fSlow8 * fSlow5 * fRec0[1] + fRec1[1]))) * fSlow7;
			fRec0[0] = 2.0f * fTemp1 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow8 * fSlow5 * fTemp1) - fRec1[1];
			float fRec2 = fSlow10 * fTemp1;
			float fTemp2 = fRec3[1] + fSlow8 * fSlow11 * (fTemp0 - fSlow9 * (fSlow6 * fRec3[1] + fSlow9 * (fSlow8 * fSlow11 * fRec3[1] + fRec4[1]))) * fSlow12;
			fRec3[0] = 2.0f * fTemp2 - fRec3[1];
			fRec4[0] = 2.0f * (fRec4[1] + fSlow8 * fSlow11 * fTemp2) - fRec4[1];
			float fRec5 = fSlow13 * fTemp2;
			float fTemp3 = fRec6[1] + fSlow8 * fSlow14 * (fTemp0 - fSlow9 * (fSlow6 * fRec6[1] + fSlow9 * (fSlow8 * fSlow14 * fRec6[1] + fRec7[1]))) * fSlow15;
			fRec6[0] = 2.0f * fTemp3 - fRec6[1];
			fRec7[0] = 2.0f * (fRec7[1] + fSlow8 * fSlow14 * fTemp3) - fRec7[1];
			float fRec8 = fSlow16 * fTemp3;
			float fTemp4 = fRec9[1] + fSlow8 * fSlow17 * (fTemp0 - fSlow9 * (fSlow6 * fRec9[1] + fSlow9 * (fSlow8 * fSlow17 * fRec9[1] + fRec10[1]))) * fSlow18;
			fRec9[0] = 2.0f * fTemp4 - fRec9[1];
			fRec10[0] = 2.0f * (fRec10[1] + fSlow8 * fSlow17 * fTemp4) - fRec10[1];
			float fRec11 = fSlow19 * fTemp4;
			float fTemp5 = fRec12[1] + fSlow22 * (fTemp0 - fSlow9 * (fSlow6 * fRec12[1] + fSlow9 * (fSlow21 * fRec12[1] + fRec13[1])));
			fRec12[0] = 2.0f * fTemp5 - fRec12[1];
			fRec13[0] = 2.0f * (fRec13[1] + fSlow21 * fTemp5) - fRec13[1];
			float fRec14 = fSlow9 * fTemp5;
			output0[i0] = FAUSTFLOAT(fSlow25 * fTemp0 + fSlow24 * (fRec14 + fRec11 + fRec8 + fRec5 + fRec2));
			float fTemp6 = float(input1[i0]);
			float fTemp7 = fRec15[1] + fSlow8 * fSlow26 * (fTemp6 - fSlow9 * (fSlow6 * fRec15[1] + fSlow9 * (fSlow8 * fSlow5 * fRec15[1] + fRec16[1])));
			fRec15[0] = 2.0f * fTemp7 - fRec15[1];
			fRec16[0] = 2.0f * (fRec16[1] + fSlow8 * fSlow5 * fTemp7) - fRec16[1];
			float fRec17 = fSlow10 * fTemp7;
			float fTemp8 = fRec18[1] + fSlow8 * fSlow27 * (fTemp6 - fSlow9 * (fSlow6 * fRec18[1] + fSlow9 * (fSlow8 * fSlow11 * fRec18[1] + fRec19[1])));
			fRec18[0] = 2.0f * fTemp8 - fRec18[1];
			fRec19[0] = 2.0f * (fRec19[1] + fSlow8 * fSlow11 * fTemp8) - fRec19[1];
			float fRec20 = fSlow13 * fTemp8;
			float fTemp9 = fRec21[1] + fSlow8 * fSlow28 * (fTemp6 - fSlow9 * (fSlow6 * fRec21[1] + fSlow9 * (fSlow8 * fSlow14 * fRec21[1] + fRec22[1])));
			fRec21[0] = 2.0f * fTemp9 - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] + fSlow8 * fSlow14 * fTemp9) - fRec22[1];
			float fRec23 = fSlow16 * fTemp9;
			float fTemp10 = fRec24[1] + fSlow8 * fSlow29 * (fTemp6 - fSlow9 * (fSlow6 * fRec24[1] + fSlow9 * (fSlow8 * fSlow17 * fRec24[1] + fRec25[1])));
			fRec24[0] = 2.0f * fTemp10 - fRec24[1];
			fRec25[0] = 2.0f * (fRec25[1] + fSlow8 * fSlow17 * fTemp10) - fRec25[1];
			float fRec26 = fSlow19 * fTemp10;
			float fTemp11 = fRec27[1] + fSlow22 * (fTemp6 - fSlow9 * (fSlow6 * fRec27[1] + fSlow9 * (fSlow21 * fRec27[1] + fRec28[1])));
			fRec27[0] = 2.0f * fTemp11 - fRec27[1];
			fRec28[0] = 2.0f * (fRec28[1] + fSlow21 * fTemp11) - fRec28[1];
			float fRec29 = fSlow9 * fTemp11;
			output1[i0] = FAUSTFLOAT(fSlow25 * fTemp6 + fSlow24 * (fRec29 + fRec26 + fRec23 + fRec20 + fRec17));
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
		}
	}
};
dsp* makeFv_bodies()    { return new Fv_bodies(); }

class Fv_formshift : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	float fConst2;
	float fConst3;
	float fRec1[2];
	float fConst4;
	int IOTA0;
	float fVec0[131072];
	float fVec1[131072];
	FAUSTFLOAT fHslider1;
	float fVec2[131072];
	float fVec3[131072];
 public:
	Fv_formshift() {}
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
		fConst3 = float(int(0.025f * fConst0));
		fConst4 = 1.0f / float(int(0.012f * fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(5.0f);
		fHslider1 = FAUSTFLOAT(0.8f);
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
	virtual Fv_formshift* clone() {
		return new Fv_formshift();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "st");
		ui_interface->addHorizontalSlider("Shape", &fHslider0, FAUSTFLOAT(5.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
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
			fRec1[0] = std::fmod(fConst3 + (fRec1[1] + 1.0f - fSlow2), fConst3);
			float fTemp2 = std::min<float>(fConst4 * fRec1[0], 1.0f);
			float fTemp3 = 1.0f - fTemp2;
			float fTemp4 = float(input0[i0]);
			fVec0[IOTA0 & 131071] = fTemp4;
			float fTemp5 = std::max<float>(0.0f, fConst3 + fRec1[0]);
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
dsp* makeFv_formshift()    { return new Fv_formshift(); }

class Fv_harmon : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	float fConst2;
	int IOTA0;
	float fVec0[131072];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fRec1[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fRec2[2];
	FAUSTFLOAT fHslider5;
	float fVec1[131072];
 public:
	Fv_harmon() {}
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
		fHslider0 = FAUSTFLOAT(-12.0f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(12.0f);
		fHslider3 = FAUSTFLOAT(0.4f);
		fHslider4 = FAUSTFLOAT(7.0f);
		fHslider5 = FAUSTFLOAT(0.5f);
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
	virtual Fv_harmon* clone() {
		return new Fv_harmon();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("First", &fHslider4, FAUSTFLOAT(7.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider5, "2", "");
		ui_interface->addHorizontalSlider("First level", &fHslider5, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Second", &fHslider2, FAUSTFLOAT(12.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Second level", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Third", &fHslider0, FAUSTFLOAT(-12.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "6", "");
		ui_interface->addHorizontalSlider("Third level", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(2.0f, 0.083333336f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		float fSlow2 = std::pow(2.0f, 0.083333336f * float(fHslider2));
		float fSlow3 = float(fHslider3);
		float fSlow4 = std::pow(2.0f, 0.083333336f * float(fHslider4));
		float fSlow5 = float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = std::fmod(fConst1 + (fRec0[1] + 1.0f - fSlow0), fConst1);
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
			fRec1[0] = std::fmod(fConst1 + (fRec1[1] + 1.0f - fSlow2), fConst1);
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
			fRec2[0] = std::fmod(fConst1 + (fRec2[1] + 1.0f - fSlow4), fConst1);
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
			output0[i0] = FAUSTFLOAT(0.7f * (fTemp2 + fSlow5 * ((fVec0[(IOTA0 - iTemp48) & 131071] * fTemp47 + fTemp46 * fVec0[(IOTA0 - iTemp44) & 131071]) * fTemp33 + (fVec0[(IOTA0 - iTemp41) & 131071] * fTemp40 + fTemp39 * fVec0[(IOTA0 - iTemp37) & 131071]) * fTemp34) + fSlow3 * ((fVec0[(IOTA0 - iTemp32) & 131071] * fTemp31 + fTemp30 * fVec0[(IOTA0 - iTemp28) & 131071]) * fTemp17 + (fVec0[(IOTA0 - iTemp25) & 131071] * fTemp24 + fTemp23 * fVec0[(IOTA0 - iTemp21) & 131071]) * fTemp18) + fSlow1 * ((fVec0[(IOTA0 - iTemp16) & 131071] * fTemp15 + fTemp14 * fVec0[(IOTA0 - iTemp12) & 131071]) * fTemp0 + (fVec0[(IOTA0 - iTemp9) & 131071] * fTemp8 + fTemp7 * fVec0[(IOTA0 - iTemp5) & 131071]) * fTemp1)));
			float fTemp49 = float(input1[i0]);
			fVec1[IOTA0 & 131071] = fTemp49;
			output1[i0] = FAUSTFLOAT(0.7f * (fTemp49 + fSlow5 * (fTemp33 * (fVec1[(IOTA0 - iTemp48) & 131071] * fTemp47 + fTemp46 * fVec1[(IOTA0 - iTemp44) & 131071]) + fTemp34 * (fTemp40 * fVec1[(IOTA0 - iTemp41) & 131071] + fTemp39 * fVec1[(IOTA0 - iTemp37) & 131071])) + fSlow3 * (fTemp17 * (fVec1[(IOTA0 - iTemp32) & 131071] * fTemp31 + fTemp30 * fVec1[(IOTA0 - iTemp28) & 131071]) + fTemp18 * (fTemp24 * fVec1[(IOTA0 - iTemp25) & 131071] + fTemp23 * fVec1[(IOTA0 - iTemp21) & 131071])) + fSlow1 * (fTemp0 * (fVec1[(IOTA0 - iTemp16) & 131071] * fTemp15 + fTemp14 * fVec1[(IOTA0 - iTemp12) & 131071]) + fTemp1 * (fTemp8 * fVec1[(IOTA0 - iTemp9) & 131071] + fTemp7 * fVec1[(IOTA0 - iTemp5) & 131071]))));
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFv_harmon()    { return new Fv_harmon(); }

class Fv_detuned : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	float fConst2;
	int IOTA0;
	float fVec0[131072];
	FAUSTFLOAT fHslider1;
	float fRec1[2];
	float fVec1[131072];
 public:
	Fv_detuned() {}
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
		fHslider0 = FAUSTFLOAT(9.0f);
		fHslider1 = FAUSTFLOAT(0.8f);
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
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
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
	virtual Fv_detuned* clone() {
		return new Fv_detuned();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Cents", &fHslider0, FAUSTFLOAT(9.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.049f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Amount", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = 0.00083333335f * float(fHslider0);
		float fSlow1 = std::pow(2.0f, fSlow0);
		float fSlow2 = float(fHslider1);
		float fSlow3 = std::pow(2.0f, -fSlow0);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = std::fmod(fConst1 + (fRec0[1] + 1.0f - fSlow1), fConst1);
			float fTemp0 = std::min<float>(fConst2 * fRec0[0], 1.0f);
			float fTemp1 = float(input0[i0]);
			fVec0[IOTA0 & 131071] = fTemp1;
			float fTemp2 = std::max<float>(0.0f, fConst1 + fRec0[0]);
			int iTemp3 = int(std::min<float>(65537.0f, fTemp2));
			float fTemp4 = std::floor(fTemp2);
			float fTemp5 = std::max<float>(0.0f, fRec0[0]);
			int iTemp6 = int(std::min<float>(65537.0f, fTemp5));
			float fTemp7 = std::floor(fTemp5);
			output0[i0] = FAUSTFLOAT(0.75f * (fTemp1 + fSlow2 * ((fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6))) & 131071] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp6 + 1))) & 131071]) * fTemp0 + (fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3))) & 131071] * (fTemp4 + (1.0f - fTemp2)) + (fTemp2 - fTemp4) * fVec0[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp3 + 1))) & 131071]) * (1.0f - fTemp0))));
			fRec1[0] = std::fmod(fConst1 + (fRec1[1] + 1.0f - fSlow3), fConst1);
			float fTemp8 = std::min<float>(fConst2 * fRec1[0], 1.0f);
			float fTemp9 = float(input1[i0]);
			fVec1[IOTA0 & 131071] = fTemp9;
			float fTemp10 = std::max<float>(0.0f, fConst1 + fRec1[0]);
			int iTemp11 = int(std::min<float>(65537.0f, fTemp10));
			float fTemp12 = std::floor(fTemp10);
			float fTemp13 = std::max<float>(0.0f, fRec1[0]);
			int iTemp14 = int(std::min<float>(65537.0f, fTemp13));
			float fTemp15 = std::floor(fTemp13);
			output1[i0] = FAUSTFLOAT(0.75f * (fTemp9 + fSlow2 * ((fVec1[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp14))) & 131071] * (fTemp15 + (1.0f - fTemp13)) + (fTemp13 - fTemp15) * fVec1[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp14 + 1))) & 131071]) * fTemp8 + (fVec1[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp11))) & 131071] * (fTemp12 + (1.0f - fTemp10)) + (fTemp10 - fTemp12) * fVec1[(IOTA0 - std::min<int>(65537, std::max<int>(0, iTemp11 + 1))) & 131071]) * (1.0f - fTemp8))));
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFv_detuned()    { return new Fv_detuned(); }

class Fv_octaver : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	float fConst2;
	int IOTA0;
	float fVec0[131072];
	FAUSTFLOAT fHslider0;
	float fConst3;
	float fRec1[2];
	float fConst4;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fVec1[131072];
 public:
	Fv_octaver() {}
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
		fConst3 = float(int(0.06f * fConst0));
		fConst4 = 1.0f / float(int(0.03f * fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.35f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(0.7f);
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
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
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
	virtual Fv_octaver* clone() {
		return new Fv_octaver();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Dry", &fHslider2, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Below", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Above", &fHslider0, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = std::fmod(fConst1 + fRec0[1] + -1.0f, fConst1);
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
			fRec1[0] = std::fmod(fConst3 + fRec1[1] + 0.5f, fConst3);
			float fTemp17 = std::min<float>(fConst4 * fRec1[0], 1.0f);
			float fTemp18 = 1.0f - fTemp17;
			float fTemp19 = std::max<float>(0.0f, fConst3 + fRec1[0]);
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
			output0[i0] = FAUSTFLOAT(fSlow2 * fTemp2 + fSlow1 * ((fVec0[(IOTA0 - iTemp32) & 131071] * fTemp31 + fTemp30 * fVec0[(IOTA0 - iTemp28) & 131071]) * fTemp17 + (fVec0[(IOTA0 - iTemp25) & 131071] * fTemp24 + fTemp23 * fVec0[(IOTA0 - iTemp21) & 131071]) * fTemp18) + fSlow0 * ((fVec0[(IOTA0 - iTemp16) & 131071] * fTemp15 + fTemp14 * fVec0[(IOTA0 - iTemp12) & 131071]) * fTemp0 + (fVec0[(IOTA0 - iTemp9) & 131071] * fTemp8 + fTemp7 * fVec0[(IOTA0 - iTemp5) & 131071]) * fTemp1));
			float fTemp33 = float(input1[i0]);
			fVec1[IOTA0 & 131071] = fTemp33;
			output1[i0] = FAUSTFLOAT(fSlow2 * fTemp33 + fSlow1 * (fTemp17 * (fVec1[(IOTA0 - iTemp32) & 131071] * fTemp31 + fTemp30 * fVec1[(IOTA0 - iTemp28) & 131071]) + fTemp18 * (fTemp24 * fVec1[(IOTA0 - iTemp25) & 131071] + fTemp23 * fVec1[(IOTA0 - iTemp21) & 131071])) + fSlow0 * (fTemp0 * (fVec1[(IOTA0 - iTemp16) & 131071] * fTemp15 + fTemp14 * fVec1[(IOTA0 - iTemp12) & 131071]) + fTemp1 * (fTemp8 * fVec1[(IOTA0 - iTemp9) & 131071] + fTemp7 * fVec1[(IOTA0 - iTemp5) & 131071])));
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFv_octaver()    { return new Fv_octaver(); }
