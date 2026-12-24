// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

/* link with : "" */
static float Fz_xylo_faustpower2_f(float value) {
	return value * value;
}
class Fz_xylo : public dsp {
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
	FAUSTFLOAT fHslider2;
	float fConst5;
	float fRec1[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	FAUSTFLOAT fHslider3;
 public:
	Fz_xylo() {}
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
		fConst4 = std::exp(-(2.5e+03f / fConst0));
		fConst5 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.18f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.5f);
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
	virtual Fz_xylo* clone() {
		return new Fz_xylo();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Mellow", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(0.18f), FAUSTFLOAT(0.03f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00097f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 19.6f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = tanhf(fConst3 / (0.25f * fSlow2 * float(fSlow1 < fConst1) + 0.0001f));
		float fSlow4 = Fz_xylo_faustpower2_f(fSlow3);
		float fSlow5 = fSlow4 + (1.0f - fSlow4) * Fz_xylo_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow1)));
		float fSlow6 = std::min<float>(fSlow3 / fSlow5, 3.4028235e+38f) + 1.0f;
		float fSlow7 = float(fButton0);
		float fSlow8 = float(fHslider2);
		float fSlow9 = Fz_xylo_faustpower2_f(fSlow3 + 1.0f);
		float fSlow10 = std::min<float>(fConst5 * (fSlow9 / (fSlow5 * (3.0f * fSlow8 + 1.0f))), 3.4028235e+38f);
		float fSlow11 = std::min<float>(4.0f * (fSlow5 / fSlow9), 3.4028235e+38f);
		float fSlow12 = 12.3f * fSlow0;
		float fSlow13 = tanhf(fConst3 / (0.33333334f * fSlow2 * float(fSlow12 < fConst1) + 0.0001f));
		float fSlow14 = Fz_xylo_faustpower2_f(fSlow13);
		float fSlow15 = fSlow14 + (1.0f - fSlow14) * Fz_xylo_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow12)));
		float fSlow16 = std::min<float>(fSlow13 / fSlow15, 3.4028235e+38f) + 1.0f;
		float fSlow17 = Fz_xylo_faustpower2_f(fSlow13 + 1.0f);
		float fSlow18 = std::min<float>(fConst5 * (fSlow17 / (fSlow15 * (2.0f * fSlow8 + 1.0f))), 3.4028235e+38f);
		float fSlow19 = std::min<float>(4.0f * (fSlow15 / fSlow17), 3.4028235e+38f);
		float fSlow20 = 6.01f * fSlow0;
		float fSlow21 = tanhf(fConst3 / (0.5f * fSlow2 * float(fSlow20 < fConst1) + 0.0001f));
		float fSlow22 = Fz_xylo_faustpower2_f(fSlow21);
		float fSlow23 = fSlow22 + (1.0f - fSlow22) * Fz_xylo_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow20)));
		float fSlow24 = std::min<float>(fSlow21 / fSlow23, 3.4028235e+38f) + 1.0f;
		float fSlow25 = Fz_xylo_faustpower2_f(fSlow21 + 1.0f);
		float fSlow26 = std::min<float>(fConst5 * (fSlow25 / (fSlow23 * (fSlow8 + 1.0f))), 3.4028235e+38f);
		float fSlow27 = std::min<float>(4.0f * (fSlow23 / fSlow25), 3.4028235e+38f);
		float fSlow28 = 2.0f * fSlow0;
		float fSlow29 = tanhf(fConst3 / (fSlow2 * float(fSlow28 < fConst1) + 0.0001f));
		float fSlow30 = Fz_xylo_faustpower2_f(fSlow29);
		float fSlow31 = fSlow30 + (1.0f - fSlow30) * Fz_xylo_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow28)));
		float fSlow32 = std::min<float>(fSlow29 / fSlow31, 3.4028235e+38f) + 1.0f;
		float fSlow33 = Fz_xylo_faustpower2_f(fSlow29 + 1.0f);
		float fSlow34 = std::min<float>(fConst5 * (fSlow33 / fSlow31), 3.4028235e+38f);
		float fSlow35 = std::min<float>(4.0f * (fSlow31 / fSlow33), 3.4028235e+38f);
		float fSlow36 = 1.6f * float(fHslider3);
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
			fRec1[0] = fRec1[1] + fSlow11 * (fSlow10 * fTemp4 - (fRec0[1] + fSlow6 * fRec1[1]));
			fRec4[0] = fRec4[1] + fRec5[1];
			fRec5[0] = fRec5[1] + fSlow19 * (fSlow18 * fTemp4 - (fRec4[1] + fSlow16 * fRec5[1]));
			fRec6[0] = fRec6[1] + fRec7[1];
			fRec7[0] = fRec7[1] + fSlow27 * (fSlow26 * fTemp4 - (fRec6[1] + fSlow24 * fRec7[1]));
			fRec8[0] = fRec8[1] + fRec9[1];
			fRec9[0] = fRec9[1] + fSlow35 * (fSlow34 * fTemp4 - (fRec8[1] + fSlow32 * fRec9[1]));
			output0[i0] = FAUSTFLOAT(fSlow36 * (fRec9[0] + fRec7[0] + fRec5[0] + fRec1[0]));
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
		}
	}
};
dsp* makeFz_xylo()    { return new Fz_xylo(); }

/* link with : "" */
static float Fz_glock_faustpower2_f(float value) {
	return value * value;
}
class Fz_glock : public dsp {
 private:
	int iRec0[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	FAUSTFLOAT fHslider0;
	float fRec2[2];
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	FAUSTFLOAT fHslider2;
	float fConst4;
	float fConst5;
	float fRec4[2];
	float fVec1[2];
	float fConst6;
	float fRec3[2];
	float fRec5[2];
	float fConst7;
	float fRec6[2];
	float fRec7[2];
	float fConst8;
	float fRec8[2];
	FAUSTFLOAT fHslider3;
 public:
	Fz_glock() {}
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
		fConst1 = std::exp(-(666.6667f / fConst0));
		fConst2 = 0.45f * fConst0;
		fConst3 = 3.1415927f / fConst0;
		fConst4 = 3.4538777f / fConst0;
		fConst5 = std::exp(-(2.5e+03f / fConst0));
		fConst6 = 2756.25f / fConst0;
		fConst7 = 4.41e+03f / fConst0;
		fConst8 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.2f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(1.4f);
		fHslider3 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec0[l0] = 0;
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
			fRec4[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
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
	virtual Fz_glock* clone() {
		return new Fz_glock();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(1.4f), FAUSTFLOAT(0.1f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0059f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Click", &fHslider0, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = 4.656613e-10f * float(fHslider0);
		float fSlow2 = float(fHslider1);
		float fSlow3 = 21.5f * fSlow2;
		float fSlow4 = float(fHslider2);
		float fSlow5 = tanhf(fConst4 / (0.25f * fSlow4 * float(fSlow3 < fConst2) + 0.0001f));
		float fSlow6 = Fz_glock_faustpower2_f(fSlow5);
		float fSlow7 = fSlow6 + (1.0f - fSlow6) * Fz_glock_faustpower2_f(std::sin(fConst3 * std::min<float>(fConst2, fSlow3)));
		float fSlow8 = std::min<float>(fSlow5 / fSlow7, 3.4028235e+38f) + 1.0f;
		float fSlow9 = Fz_glock_faustpower2_f(fSlow5 + 1.0f);
		float fSlow10 = std::min<float>(fConst6 * (fSlow9 / fSlow7), 3.4028235e+38f);
		float fSlow11 = std::min<float>(4.0f * (fSlow7 / fSlow9), 3.4028235e+38f);
		float fSlow12 = 11.04f * fSlow2;
		float fSlow13 = tanhf(fConst4 / (0.4f * fSlow4 * float(fSlow12 < fConst2) + 0.0001f));
		float fSlow14 = Fz_glock_faustpower2_f(fSlow13);
		float fSlow15 = fSlow14 + (1.0f - fSlow14) * Fz_glock_faustpower2_f(std::sin(fConst3 * std::min<float>(fConst2, fSlow12)));
		float fSlow16 = std::min<float>(fSlow13 / fSlow15, 3.4028235e+38f) + 1.0f;
		float fSlow17 = Fz_glock_faustpower2_f(fSlow13 + 1.0f);
		float fSlow18 = std::min<float>(fConst7 * (fSlow17 / fSlow15), 3.4028235e+38f);
		float fSlow19 = std::min<float>(4.0f * (fSlow15 / fSlow17), 3.4028235e+38f);
		float fSlow20 = 4.0f * fSlow2;
		float fSlow21 = tanhf(fConst4 / (fSlow4 * float(fSlow20 < fConst2) + 0.0001f));
		float fSlow22 = Fz_glock_faustpower2_f(fSlow21);
		float fSlow23 = fSlow22 + (1.0f - fSlow22) * Fz_glock_faustpower2_f(std::sin(fConst3 * std::min<float>(fConst2, fSlow20)));
		float fSlow24 = std::min<float>(fSlow21 / fSlow23, 3.4028235e+38f) + 1.0f;
		float fSlow25 = Fz_glock_faustpower2_f(fSlow21 + 1.0f);
		float fSlow26 = std::min<float>(fConst8 * (fSlow25 / fSlow23), 3.4028235e+38f);
		float fSlow27 = std::min<float>(4.0f * (fSlow23 / fSlow25), 3.4028235e+38f);
		float fSlow28 = 1.3f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iRec0[0] = 1103515245 * iRec0[1] + 12345;
			float fTemp0 = float(iRec0[0]);
			fVec0[0] = fSlow0;
			float fTemp1 = fSlow0 - fVec0[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec1[1]) ? 0.0f : fConst1);
			fRec1[0] = fTemp2 * (1.0f - fTemp3) + fRec1[1] * fTemp3;
			fRec2[0] = fRec2[1] + fRec3[1];
			float fTemp4 = ((fTemp2 > fRec4[1]) ? 0.0f : fConst5);
			fRec4[0] = fTemp2 * (1.0f - fTemp4) + fRec4[1] * fTemp4;
			float fTemp5 = fRec4[0] * (2.7939678e-10f * fTemp0 + 1.0f);
			fVec1[0] = fTemp5;
			float fTemp6 = fTemp5 + fVec1[1];
			fRec3[0] = fRec3[1] + fSlow11 * (fSlow10 * fTemp6 - (fRec2[1] + fSlow8 * fRec3[1]));
			fRec5[0] = fRec5[1] + fRec6[1];
			fRec6[0] = fRec6[1] + fSlow19 * (fSlow18 * fTemp6 - (fRec5[1] + fSlow16 * fRec6[1]));
			fRec7[0] = fRec7[1] + fRec8[1];
			fRec8[0] = fRec8[1] + fSlow27 * (fSlow26 * fTemp6 - (fRec7[1] + fSlow24 * fRec8[1]));
			output0[i0] = FAUSTFLOAT(fSlow28 * (fRec8[0] + fRec6[0] + fRec3[0] + fSlow1 * fRec1[0] * fTemp0));
			iRec0[1] = iRec0[0];
			fVec0[1] = fVec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec4[1] = fRec4[0];
			fVec1[1] = fVec1[0];
			fRec3[1] = fRec3[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
		}
	}
};
dsp* makeFz_glock()    { return new Fz_glock(); }

/* link with : "" */
static float Fz_bowl_faustpower2_f(float value) {
	return value * value;
}
class Fz_bowl : public dsp {
 private:
	float fRec0[2];
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst2;
	FAUSTFLOAT fHslider2;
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
	float fConst6;
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	float fConst7;
	float fRec11[2];
	float fRec12[2];
	float fRec13[2];
	float fRec14[2];
	float fConst8;
	float fRec15[2];
	float fRec16[2];
	float fRec17[2];
	FAUSTFLOAT fHslider3;
 public:
	Fz_bowl() {}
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
		fConst4 = std::exp(-(322.58066f / fConst0));
		fConst5 = 2396.739f / fConst0;
		fConst6 = 3242.647f / fConst0;
		fConst7 = 5011.364f / fConst0;
		fConst8 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.004f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(8.0f);
		fButton0 = FAUSTFLOAT(0.0f);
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
	virtual Fz_bowl* clone() {
		return new Fz_bowl();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Beating", &fHslider0, FAUSTFLOAT(0.004f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.02f), FAUSTFLOAT(2e-05f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(8.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0195f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider1);
		float fSlow1 = fSlow0 * (float(fHslider0) + 1.0f);
		float fSlow2 = 8.2f * fSlow1;
		float fSlow3 = float(fHslider2);
		float fSlow4 = tanhf(fConst3 / (0.27027026f * fSlow3 * float(fSlow2 < fConst1) + 0.0001f));
		float fSlow5 = Fz_bowl_faustpower2_f(fSlow4);
		float fSlow6 = fSlow5 + (1.0f - fSlow5) * Fz_bowl_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow2)));
		float fSlow7 = std::min<float>(fSlow4 / fSlow6, 3.4028235e+38f) + 1.0f;
		float fSlow8 = float(fButton0);
		float fSlow9 = Fz_bowl_faustpower2_f(fSlow4 + 1.0f);
		float fSlow10 = std::min<float>(fConst5 * (fSlow9 / fSlow6), 3.4028235e+38f);
		float fSlow11 = std::min<float>(4.0f * (fSlow6 / fSlow9), 3.4028235e+38f);
		float fSlow12 = 8.2f * fSlow0;
		float fSlow13 = tanhf(fConst3 / (0.27027026f * fSlow3 * float(fSlow12 < fConst1) + 0.0001f));
		float fSlow14 = Fz_bowl_faustpower2_f(fSlow13);
		float fSlow15 = fSlow14 + (1.0f - fSlow14) * Fz_bowl_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow12)));
		float fSlow16 = std::min<float>(fSlow13 / fSlow15, 3.4028235e+38f) + 1.0f;
		float fSlow17 = Fz_bowl_faustpower2_f(fSlow13 + 1.0f);
		float fSlow18 = std::min<float>(fConst5 * (fSlow17 / fSlow15), 3.4028235e+38f);
		float fSlow19 = std::min<float>(4.0f * (fSlow15 / fSlow17), 3.4028235e+38f);
		float fSlow20 = 5.15f * fSlow1;
		float fSlow21 = tanhf(fConst3 / (0.35714287f * fSlow3 * float(fSlow20 < fConst1) + 0.0001f));
		float fSlow22 = Fz_bowl_faustpower2_f(fSlow21);
		float fSlow23 = fSlow22 + (1.0f - fSlow22) * Fz_bowl_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow20)));
		float fSlow24 = std::min<float>(fSlow21 / fSlow23, 3.4028235e+38f) + 1.0f;
		float fSlow25 = Fz_bowl_faustpower2_f(fSlow21 + 1.0f);
		float fSlow26 = std::min<float>(fConst6 * (fSlow25 / fSlow23), 3.4028235e+38f);
		float fSlow27 = std::min<float>(4.0f * (fSlow23 / fSlow25), 3.4028235e+38f);
		float fSlow28 = 5.15f * fSlow0;
		float fSlow29 = tanhf(fConst3 / (0.35714287f * fSlow3 * float(fSlow28 < fConst1) + 0.0001f));
		float fSlow30 = Fz_bowl_faustpower2_f(fSlow29);
		float fSlow31 = fSlow30 + (1.0f - fSlow30) * Fz_bowl_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow28)));
		float fSlow32 = std::min<float>(fSlow29 / fSlow31, 3.4028235e+38f) + 1.0f;
		float fSlow33 = Fz_bowl_faustpower2_f(fSlow29 + 1.0f);
		float fSlow34 = std::min<float>(fConst6 * (fSlow33 / fSlow31), 3.4028235e+38f);
		float fSlow35 = std::min<float>(4.0f * (fSlow31 / fSlow33), 3.4028235e+38f);
		float fSlow36 = 2.71f * fSlow1;
		float fSlow37 = tanhf(fConst3 / (0.5263158f * fSlow3 * float(fSlow36 < fConst1) + 0.0001f));
		float fSlow38 = Fz_bowl_faustpower2_f(fSlow37);
		float fSlow39 = fSlow38 + (1.0f - fSlow38) * Fz_bowl_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow36)));
		float fSlow40 = std::min<float>(fSlow37 / fSlow39, 3.4028235e+38f) + 1.0f;
		float fSlow41 = Fz_bowl_faustpower2_f(fSlow37 + 1.0f);
		float fSlow42 = std::min<float>(fConst7 * (fSlow41 / fSlow39), 3.4028235e+38f);
		float fSlow43 = std::min<float>(4.0f * (fSlow39 / fSlow41), 3.4028235e+38f);
		float fSlow44 = 2.71f * fSlow0;
		float fSlow45 = tanhf(fConst3 / (0.5263158f * fSlow3 * float(fSlow44 < fConst1) + 0.0001f));
		float fSlow46 = Fz_bowl_faustpower2_f(fSlow45);
		float fSlow47 = fSlow46 + (1.0f - fSlow46) * Fz_bowl_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow44)));
		float fSlow48 = std::min<float>(fSlow45 / fSlow47, 3.4028235e+38f) + 1.0f;
		float fSlow49 = Fz_bowl_faustpower2_f(fSlow45 + 1.0f);
		float fSlow50 = std::min<float>(fConst7 * (fSlow49 / fSlow47), 3.4028235e+38f);
		float fSlow51 = std::min<float>(4.0f * (fSlow47 / fSlow49), 3.4028235e+38f);
		float fSlow52 = tanhf(fConst3 / (fSlow3 * float(fSlow1 < fConst1) + 0.0001f));
		float fSlow53 = Fz_bowl_faustpower2_f(fSlow52);
		float fSlow54 = fSlow53 + (1.0f - fSlow53) * Fz_bowl_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow1)));
		float fSlow55 = std::min<float>(fSlow52 / fSlow54, 3.4028235e+38f) + 1.0f;
		float fSlow56 = Fz_bowl_faustpower2_f(fSlow52 + 1.0f);
		float fSlow57 = std::min<float>(fConst8 * (fSlow56 / fSlow54), 3.4028235e+38f);
		float fSlow58 = std::min<float>(4.0f * (fSlow54 / fSlow56), 3.4028235e+38f);
		float fSlow59 = tanhf(fConst3 / (fSlow3 * float(fSlow0 < fConst1) + 0.0001f));
		float fSlow60 = Fz_bowl_faustpower2_f(fSlow59);
		float fSlow61 = fSlow60 + (1.0f - fSlow60) * Fz_bowl_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow0)));
		float fSlow62 = std::min<float>(fSlow59 / fSlow61, 3.4028235e+38f) + 1.0f;
		float fSlow63 = Fz_bowl_faustpower2_f(fSlow59 + 1.0f);
		float fSlow64 = std::min<float>(fConst8 * (fSlow63 / fSlow61), 3.4028235e+38f);
		float fSlow65 = std::min<float>(4.0f * (fSlow61 / fSlow63), 3.4028235e+38f);
		float fSlow66 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = fRec0[1] + fRec1[1];
			iRec2[0] = 1103515245 * iRec2[1] + 12345;
			fVec0[0] = fSlow8;
			float fTemp0 = fSlow8 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec3[1]) ? 0.0f : fConst4);
			fRec3[0] = fTemp1 * (1.0f - fTemp2) + fRec3[1] * fTemp2;
			float fTemp3 = fRec3[0] * (2.7939678e-10f * float(iRec2[0]) + 1.0f);
			fVec1[0] = fTemp3;
			float fTemp4 = fTemp3 + fVec1[1];
			fRec1[0] = fRec1[1] + fSlow11 * (fSlow10 * fTemp4 - (fRec0[1] + fSlow7 * fRec1[1]));
			fRec4[0] = fRec4[1] + fRec5[1];
			fRec5[0] = fRec5[1] + fSlow19 * (fSlow18 * fTemp4 - (fRec4[1] + fSlow16 * fRec5[1]));
			fRec6[0] = fRec6[1] + fRec7[1];
			fRec7[0] = fRec7[1] + fSlow27 * (fSlow26 * fTemp4 - (fRec6[1] + fSlow24 * fRec7[1]));
			fRec8[0] = fRec8[1] + fRec9[1];
			fRec9[0] = fRec9[1] + fSlow35 * (fSlow34 * fTemp4 - (fRec8[1] + fSlow32 * fRec9[1]));
			fRec10[0] = fRec10[1] + fRec11[1];
			fRec11[0] = fRec11[1] + fSlow43 * (fSlow42 * fTemp4 - (fRec10[1] + fSlow40 * fRec11[1]));
			fRec12[0] = fRec12[1] + fRec13[1];
			fRec13[0] = fRec13[1] + fSlow51 * (fSlow50 * fTemp4 - (fRec12[1] + fSlow48 * fRec13[1]));
			fRec14[0] = fRec14[1] + fRec15[1];
			fRec15[0] = fRec15[1] + fSlow58 * (fSlow57 * fTemp4 - (fRec14[1] + fSlow55 * fRec15[1]));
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
dsp* makeFz_bowl()    { return new Fz_bowl(); }

/* link with : "" */
static float Fz_steelpan_faustpower2_f(float value) {
	return value * value;
}
class Fz_steelpan : public dsp {
 private:
	float fRec1[2];
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	int iRec3[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	FAUSTFLOAT fHslider2;
	float fConst4;
	float fRec4[2];
	float fVec1[2];
	float fConst5;
	float fRec2[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fConst6;
	float fRec8[2];
	float fRec9[2];
	float fConst7;
	float fRec10[2];
	float fRec11[2];
	float fConst8;
	float fRec12[2];
	float fRec13[2];
	float fConst9;
	float fRec14[2];
	FAUSTFLOAT fHslider3;
	float fVec2[2];
	float fConst10;
	float fRec0[2];
	FAUSTFLOAT fHslider4;
 public:
	Fz_steelpan() {}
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
		fConst5 = 1102.5f / fConst0;
		fConst6 = 2205.0f / fConst0;
		fConst7 = 3858.75f / fConst0;
		fConst8 = 8.82e+03f / fConst0;
		fConst9 = 11025.0f / fConst0;
		fConst10 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.9f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.4f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec3[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec4[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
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
			fVec2[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec0[l17] = 0.0f;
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
	virtual Fz_steelpan* clone() {
		return new Fz_steelpan();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Stick", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.1f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0039f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Warp", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 5.2f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = tanhf(fConst3 / (0.33333334f * fSlow2 * float(fSlow1 < fConst1) + 0.0001f));
		float fSlow4 = Fz_steelpan_faustpower2_f(fSlow3);
		float fSlow5 = fSlow4 + (1.0f - fSlow4) * Fz_steelpan_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow1)));
		float fSlow6 = std::min<float>(fSlow3 / fSlow5, 3.4028235e+38f) + 1.0f;
		float fSlow7 = float(fButton0);
		float fSlow8 = 0.003f * (1.0f - float(fHslider2)) + 0.0004f;
		int iSlow9 = std::fabs(fSlow8) < 1.1920929e-07f;
		float fSlow10 = ((iSlow9) ? 0.0f : std::exp(-(fConst4 / ((iSlow9) ? 1.0f : fSlow8))));
		float fSlow11 = Fz_steelpan_faustpower2_f(fSlow3 + 1.0f);
		float fSlow12 = std::min<float>(fConst5 * (fSlow11 / fSlow5), 3.4028235e+38f);
		float fSlow13 = std::min<float>(4.0f * (fSlow5 / fSlow11), 3.4028235e+38f);
		float fSlow14 = 2.86f * fSlow0;
		float fSlow15 = tanhf(fConst3 / (0.3846154f * fSlow2 * float(fSlow14 < fConst1) + 0.0001f));
		float fSlow16 = Fz_steelpan_faustpower2_f(fSlow15);
		float fSlow17 = fSlow16 + (1.0f - fSlow16) * Fz_steelpan_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow14)));
		float fSlow18 = std::min<float>(fSlow15 / fSlow17, 3.4028235e+38f) + 1.0f;
		float fSlow19 = Fz_steelpan_faustpower2_f(fSlow15 + 1.0f);
		float fSlow20 = std::min<float>(fConst5 * (fSlow19 / fSlow17), 3.4028235e+38f);
		float fSlow21 = std::min<float>(4.0f * (fSlow17 / fSlow19), 3.4028235e+38f);
		float fSlow22 = 4.03f * fSlow0;
		float fSlow23 = tanhf(fConst3 / (0.45454547f * fSlow2 * float(fSlow22 < fConst1) + 0.0001f));
		float fSlow24 = Fz_steelpan_faustpower2_f(fSlow23);
		float fSlow25 = fSlow24 + (1.0f - fSlow24) * Fz_steelpan_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow22)));
		float fSlow26 = std::min<float>(fSlow23 / fSlow25, 3.4028235e+38f) + 1.0f;
		float fSlow27 = Fz_steelpan_faustpower2_f(fSlow23 + 1.0f);
		float fSlow28 = std::min<float>(fConst6 * (fSlow27 / fSlow25), 3.4028235e+38f);
		float fSlow29 = std::min<float>(4.0f * (fSlow25 / fSlow27), 3.4028235e+38f);
		float fSlow30 = 3.01f * fSlow0;
		float fSlow31 = tanhf(fConst3 / (0.5555556f * fSlow2 * float(fSlow30 < fConst1) + 0.0001f));
		float fSlow32 = Fz_steelpan_faustpower2_f(fSlow31);
		float fSlow33 = fSlow32 + (1.0f - fSlow32) * Fz_steelpan_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow30)));
		float fSlow34 = std::min<float>(fSlow31 / fSlow33, 3.4028235e+38f) + 1.0f;
		float fSlow35 = Fz_steelpan_faustpower2_f(fSlow31 + 1.0f);
		float fSlow36 = std::min<float>(fConst7 * (fSlow35 / fSlow33), 3.4028235e+38f);
		float fSlow37 = std::min<float>(4.0f * (fSlow33 / fSlow35), 3.4028235e+38f);
		float fSlow38 = 2.005f * fSlow0;
		float fSlow39 = tanhf(fConst3 / (0.71428573f * fSlow2 * float(fSlow38 < fConst1) + 0.0001f));
		float fSlow40 = Fz_steelpan_faustpower2_f(fSlow39);
		float fSlow41 = fSlow40 + (1.0f - fSlow40) * Fz_steelpan_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow38)));
		float fSlow42 = std::min<float>(fSlow39 / fSlow41, 3.4028235e+38f) + 1.0f;
		float fSlow43 = Fz_steelpan_faustpower2_f(fSlow39 + 1.0f);
		float fSlow44 = std::min<float>(fConst8 * (fSlow43 / fSlow41), 3.4028235e+38f);
		float fSlow45 = std::min<float>(4.0f * (fSlow41 / fSlow43), 3.4028235e+38f);
		float fSlow46 = tanhf(fConst3 / (fSlow2 * float(fSlow0 < fConst1) + 0.0001f));
		float fSlow47 = Fz_steelpan_faustpower2_f(fSlow46);
		float fSlow48 = fSlow47 + (1.0f - fSlow47) * Fz_steelpan_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow0)));
		float fSlow49 = std::min<float>(fSlow46 / fSlow48, 3.4028235e+38f) + 1.0f;
		float fSlow50 = Fz_steelpan_faustpower2_f(fSlow46 + 1.0f);
		float fSlow51 = std::min<float>(fConst9 * (fSlow50 / fSlow48), 3.4028235e+38f);
		float fSlow52 = std::min<float>(4.0f * (fSlow48 / fSlow50), 3.4028235e+38f);
		float fSlow53 = float(fHslider3);
		float fSlow54 = 1.2f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec1[0] = fRec1[1] + fRec2[1];
			iRec3[0] = 1103515245 * iRec3[1] + 12345;
			fVec0[0] = fSlow7;
			float fTemp0 = fSlow7 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec4[1]) ? 0.0f : fSlow10);
			fRec4[0] = fTemp1 * (1.0f - fTemp2) + fRec4[1] * fTemp2;
			float fTemp3 = fRec4[0] * (2.7939678e-10f * float(iRec3[0]) + 1.0f);
			fVec1[0] = fTemp3;
			float fTemp4 = fTemp3 + fVec1[1];
			fRec2[0] = fRec2[1] + fSlow13 * (fSlow12 * fTemp4 - (fRec1[1] + fSlow6 * fRec2[1]));
			fRec5[0] = fRec5[1] + fRec6[1];
			fRec6[0] = fRec6[1] + fSlow21 * (fSlow20 * fTemp4 - (fRec5[1] + fSlow18 * fRec6[1]));
			fRec7[0] = fRec7[1] + fRec8[1];
			fRec8[0] = fRec8[1] + fSlow29 * (fSlow28 * fTemp4 - (fRec7[1] + fSlow26 * fRec8[1]));
			fRec9[0] = fRec9[1] + fRec10[1];
			fRec10[0] = fRec10[1] + fSlow37 * (fSlow36 * fTemp4 - (fRec9[1] + fSlow34 * fRec10[1]));
			fRec11[0] = fRec11[1] + fRec12[1];
			fRec12[0] = fRec12[1] + fSlow45 * (fSlow44 * fTemp4 - (fRec11[1] + fSlow42 * fRec12[1]));
			fRec13[0] = fRec13[1] + fRec14[1];
			fRec14[0] = fRec14[1] + fSlow52 * (fSlow51 * fTemp4 - (fRec13[1] + fSlow49 * fRec14[1]));
			float fTemp5 = fRec14[0] + fRec12[0] + fRec10[0] + fRec8[0] + fRec6[0] + fRec2[0];
			float fTemp6 = fSlow53 * Fz_steelpan_faustpower2_f(fTemp5);
			fVec2[0] = fTemp5 + fTemp6;
			fRec0[0] = fTemp6 + fTemp5 + fConst10 * fRec0[1] - fVec2[1];
			output0[i0] = FAUSTFLOAT(fSlow54 * fRec0[0]);
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			fVec0[1] = fVec0[0];
			fRec4[1] = fRec4[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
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
			fVec2[1] = fVec2[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFz_steelpan()    { return new Fz_steelpan(); }

/* link with : "" */
class Fz_musicboxSIG0 {
  private:
	int iVec3[2];
	int iRec5[2];
  public:
	int getNumInputsFz_musicboxSIG0() {
		return 0;
	}
	int getNumOutputsFz_musicboxSIG0() {
		return 1;
	}
	void instanceInitFz_musicboxSIG0(int sample_rate) {
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iVec3[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec5[l7] = 0;
		}
	}
	void fillFz_musicboxSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec3[0] = 1;
			iRec5[0] = (iVec3[1] + iRec5[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec3[1] = iVec3[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fz_musicboxSIG0* newFz_musicboxSIG0() { return (Fz_musicboxSIG0*)new Fz_musicboxSIG0(); }
static void deleteFz_musicboxSIG0(Fz_musicboxSIG0* dsp) { delete dsp; }
static float ftbl0Fz_musicboxSIG0[65536];
static float Fz_musicbox_faustpower2_f(float value) {
	return value * value;
}
class Fz_musicbox : public dsp {
 private:
	int iVec0[2];
	int fSampleRate;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int IOTA0;
	float fVec2[4096];
	int iConst3;
	float fConst4;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider0;
	float fRec3[2];
	float fConst5;
	int iConst9;
	int iConst10;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst11;
	FAUSTFLOAT fHslider3;
	float fConst12;
	float fConst13;
	int iRec8[2];
	float fConst14;
	float fRec9[2];
	float fVec4[2];
	float fRec4[2];
	float fRec10[2];
	float fConst15;
	float fRec11[2];
	float fRec12[2];
	float fConst16;
	float fRec13[2];
	FAUSTFLOAT fHslider4;
 public:
	Fz_musicbox() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fz_musicboxSIG0* sig0 = newFz_musicboxSIG0();
		sig0->instanceInitFz_musicboxSIG0(sample_rate);
		sig0->fillFz_musicboxSIG0(65536, ftbl0Fz_musicboxSIG0);
		deleteFz_musicboxSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(10053.097f / fConst0, 1.5676547f)));
		fConst2 = -0.25f - fConst1;
		iConst3 = int(0.012f * fConst0);
		fConst4 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * (fConst1 + 0.25f) + 1.0f));
		fConst5 = 0.45f * fConst0;
		float fConst6 = 0.6f / fConst0;
		float fConst7 = 1.0737418e+09f * (fConst6 - std::rint(fConst6));
		float fConst8 = std::floor(fConst7);
		iConst9 = int(16777216.0f * (fConst7 - fConst8));
		iConst10 = int(fConst8);
		fConst11 = 3.1415927f / fConst0;
		fConst12 = 3.4538777f / fConst0;
		fConst13 = 1575.0f / fConst0;
		fConst14 = std::exp(-(2.5e+03f / fConst0));
		fConst15 = 2756.25f / fConst0;
		fConst16 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(0.003f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(1.3f);
		fHslider4 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		IOTA0 = 0;
		for (int l2 = 0; l2 < 4096; l2 = l2 + 1) {
			fVec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec3[l5] = 0.0f;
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
			fRec9[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec4[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec4[l13] = 0.0f;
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
	virtual Fz_musicbox* clone() {
		return new Fz_musicbox();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Tired", &fHslider1, FAUSTFLOAT(0.003f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.02f), FAUSTFLOAT(2e-05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(1.3f), FAUSTFLOAT(0.1f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0049f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Gears", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		float fSlow2 = float(fHslider1);
		float fSlow3 = float(fHslider2);
		float fSlow4 = 25.0f * fSlow3;
		float fSlow5 = float(fHslider3);
		float fSlow6 = 0.14285715f * fSlow5;
		float fSlow7 = 12.5f * fSlow3;
		float fSlow8 = 0.25f * fSlow5;
		float fSlow9 = 2.0f * fSlow3;
		float fSlow10 = 1.5f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec1[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			fVec2[IOTA0 & 4095] = fTemp1;
			float fTemp2 = fRec0[1] + fConst4 * (fVec2[(IOTA0 - iConst3) & 4095] + fConst2 * fRec0[1] - fRec1[1]);
			fRec0[0] = 2.0f * fTemp2 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fConst1 * fTemp2) - fRec1[1];
			float fRec2 = fTemp2;
			fRec3[0] = fRec3[1] + fRec4[1];
			int iTemp3 = 1 - iVec0[1];
			int iTemp4 = iConst9 + iRec7[1];
			iRec6[0] = ((iTemp3) ? 0 : (iConst10 + iRec6[1] + (iTemp4 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp3) ? 0 : iTemp4 & 16777215);
			float fTemp5 = fSlow2 * ftbl0Fz_musicboxSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))] + 1.0f;
			float fTemp6 = fSlow4 * fTemp5;
			float fTemp7 = tanhf(fConst12 / (fSlow6 * float(fTemp6 < fConst5) + 0.0001f));
			float fTemp8 = Fz_musicbox_faustpower2_f(fTemp7);
			float fTemp9 = fTemp8 + (1.0f - fTemp8) * Fz_musicbox_faustpower2_f(std::sin(fConst11 * std::min<float>(fConst5, fTemp6)));
			float fTemp10 = Fz_musicbox_faustpower2_f(fTemp7 + 1.0f);
			iRec8[0] = 1103515245 * iRec8[1] + 12345;
			float fTemp11 = ((fTemp1 > fRec9[1]) ? 0.0f : fConst14);
			fRec9[0] = fTemp1 * (1.0f - fTemp11) + fRec9[1] * fTemp11;
			float fTemp12 = fRec9[0] * (2.7939678e-10f * float(iRec8[0]) + 1.0f);
			fVec4[0] = fTemp12;
			float fTemp13 = fTemp12 + fVec4[1];
			fRec4[0] = fRec4[1] + std::min<float>(4.0f * (fTemp9 / fTemp10), 3.4028235e+38f) * (fTemp13 * std::min<float>(fConst13 * (fTemp10 / fTemp9), 3.4028235e+38f) - (fRec3[1] + fRec4[1] * (std::min<float>(fTemp7 / fTemp9, 3.4028235e+38f) + 1.0f)));
			fRec10[0] = fRec10[1] + fRec11[1];
			float fTemp14 = fSlow7 * fTemp5;
			float fTemp15 = tanhf(fConst12 / (fSlow8 * float(fTemp14 < fConst5) + 0.0001f));
			float fTemp16 = Fz_musicbox_faustpower2_f(fTemp15);
			float fTemp17 = fTemp16 + (1.0f - fTemp16) * Fz_musicbox_faustpower2_f(std::sin(fConst11 * std::min<float>(fConst5, fTemp14)));
			float fTemp18 = Fz_musicbox_faustpower2_f(fTemp15 + 1.0f);
			fRec11[0] = fRec11[1] + std::min<float>(4.0f * (fTemp17 / fTemp18), 3.4028235e+38f) * (fTemp13 * std::min<float>(fConst15 * (fTemp18 / fTemp17), 3.4028235e+38f) - (fRec10[1] + fRec11[1] * (std::min<float>(fTemp15 / fTemp17, 3.4028235e+38f) + 1.0f)));
			fRec12[0] = fRec12[1] + fRec13[1];
			float fTemp19 = fSlow9 * fTemp5;
			float fTemp20 = tanhf(fConst12 / (fSlow5 * float(fTemp19 < fConst5) + 0.0001f));
			float fTemp21 = Fz_musicbox_faustpower2_f(fTemp20);
			float fTemp22 = fTemp21 + (1.0f - fTemp21) * Fz_musicbox_faustpower2_f(std::sin(fConst11 * std::min<float>(fConst5, fTemp19)));
			float fTemp23 = Fz_musicbox_faustpower2_f(fTemp20 + 1.0f);
			fRec13[0] = fRec13[1] + std::min<float>(4.0f * (fTemp22 / fTemp23), 3.4028235e+38f) * (std::min<float>(fConst16 * (fTemp23 / fTemp22), 3.4028235e+38f) * fTemp13 - (fRec12[1] + fRec13[1] * (std::min<float>(fTemp20 / fTemp22, 3.4028235e+38f) + 1.0f)));
			output0[i0] = FAUSTFLOAT(fSlow10 * (fRec13[0] + fRec11[0] + fRec4[0] + fSlow1 * fRec2));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			IOTA0 = IOTA0 + 1;
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec3[1] = fRec3[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			fRec9[1] = fRec9[0];
			fVec4[1] = fVec4[0];
			fRec4[1] = fRec4[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
		}
	}
};
dsp* makeFz_musicbox()    { return new Fz_musicbox(); }

/* link with : "" */
static float Fx_rain_faustpower2_f(float value) {
	return value * value;
}
class Fx_rain : public dsp {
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
	float fRec2[2];
	float fConst2;
	float fConst3;
	float fRec5[2];
	float fRec6[2];
	int iRec7[2];
	float fRec4[2];
	FAUSTFLOAT fHslider2;
	float fConst4;
	FAUSTFLOAT fHslider3;
	float fConst5;
	FAUSTFLOAT fHslider4;
	float fConst6;
	int iRec9[2];
	int iRec10[2];
	float fVec2[2];
	float fVec3[2];
	float fRec8[2];
	int iRec11[2];
	float fVec4[2];
	float fConst7;
	float fRec3[2];
	FAUSTFLOAT fHslider5;
	float fRec13[2];
	float fConst9;
	float fConst10;
	float fRec16[2];
	float fRec17[2];
	float fRec15[2];
	float fConst11;
	int iRec19[2];
	int iRec20[2];
	float fVec5[2];
	float fVec6[2];
	float fRec18[2];
	float fVec7[2];
	float fRec14[2];
 public:
	Fx_rain() {}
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
		float fConst1 = 188.49556f / fConst0;
		fConst2 = std::cos(fConst1);
		fConst3 = std::sin(fConst1);
		fConst4 = 3.1415927f / fConst0;
		fConst5 = 3.4538777f / fConst0;
		fConst6 = 1.0f / fConst0;
		fConst7 = 11025.0f / fConst0;
		float fConst8 = 194.77875f / fConst0;
		fConst9 = std::cos(fConst8);
		fConst10 = std::sin(fConst8);
		fConst11 = 1.1f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.8f);
		fHslider1 = FAUSTFLOAT(0.3f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.03f);
		fHslider4 = FAUSTFLOAT(6e+01f);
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
			fRec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec6[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec7[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec9[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec10[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec2[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec3[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec8[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec11[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fVec4[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec3[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec13[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec16[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec17[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec15[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec19[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iRec20[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fVec5[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fVec6[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec18[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fVec7[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec14[l27] = 0.0f;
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
	virtual Fx_rain* clone() {
		return new Fx_rain();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Drops", &fHslider4, FAUSTFLOAT(6e+01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(0.898f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(0.03f), FAUSTFLOAT(0.004f), FAUSTFLOAT(0.4f), FAUSTFLOAT(0.000396f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.005f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.003995f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.02f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00598f));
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
		float fSlow6 = tanhf(fConst5 / float(fHslider3));
		float fSlow7 = Fx_rain_faustpower2_f(fSlow6);
		float fSlow8 = 1.0f - fSlow7;
		float fSlow9 = float(fHslider4);
		float fSlow10 = fConst6 * fSlow9;
		float fSlow11 = 1.0737418e+09f * (fSlow10 - std::rint(fSlow10));
		float fSlow12 = std::floor(fSlow11);
		int iSlow13 = int(16777216.0f * (fSlow11 - fSlow12));
		int iSlow14 = int(fSlow12);
		float fSlow15 = Fx_rain_faustpower2_f(fSlow6 + 1.0f);
		float fSlow16 = fConst7 * fSlow15;
		float fSlow17 = 4.0f / fSlow15;
		float fSlow18 = 2.5f * float(fHslider5);
		float fSlow19 = fConst11 * fSlow9;
		float fSlow20 = 1.0737418e+09f * (fSlow19 - std::rint(fSlow19));
		float fSlow21 = std::floor(fSlow20);
		int iSlow22 = int(16777216.0f * (fSlow20 - fSlow21));
		int iSlow23 = int(fSlow21);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0])));
			fRec2[0] = fRec2[1] + fRec3[1];
			fRec5[0] = fConst3 * fRec6[1] + fConst2 * fRec5[1];
			int iTemp1 = 1 - iVec0[1];
			float fTemp2 = float(iTemp1);
			fRec6[0] = fTemp2 + fConst2 * fRec6[1] - fConst3 * fRec5[1];
			iRec7[0] = 1103515245 * iRec7[1] + 12345;
			float fTemp3 = 4.656613e-10f * float(iRec7[0]);
			fRec4[0] = (((fRec5[1] <= 0.0f) & (fRec5[0] > 0.0f)) ? fTemp3 : fRec4[1]);
			float fTemp4 = fSlow7 + fSlow8 * Fx_rain_faustpower2_f(std::sin(fConst4 * std::min<float>(1.6e+04f, fSlow5 * (1.5f * (fRec4[0] + 1.0f) + 2.0f))));
			int iTemp5 = iSlow13 + iRec10[1];
			iRec9[0] = ((iTemp1) ? 0 : (iSlow14 + iRec9[1] + (iTemp5 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp1) ? 0 : iTemp5 & 16777215);
			float fTemp6 = float(iRec9[0] >> 6);
			fVec2[0] = fTemp6;
			float fTemp7 = fTemp6 - fVec2[1];
			fVec3[0] = fTemp7;
			fRec8[0] = ((((5.9604645e-08f * fVec3[1]) <= 0.0f) & ((5.9604645e-08f * fTemp7) > 0.0f)) ? fTemp3 : fRec8[1]);
			float fTemp8 = 0.5f * (fRec8[0] + 1.0f);
			int iTemp9 = 1103515245 * (iRec11[1] + 12345);
			iRec11[0] = 1103515245 * (iTemp9 + 12345);
			int iRec12 = iTemp9;
			float fTemp10 = float(iRec12);
			float fTemp11 = fTemp10 * float(((5.9604645e-08f * fTemp6) >= fTemp8) * ((5.9604645e-08f * fVec2[1]) < fTemp8));
			fVec4[0] = fTemp11;
			fRec3[0] = fRec3[1] + std::min<float>(fSlow17 * fTemp4, 3.4028235e+38f) * (4.656613e-10f * std::min<float>(fSlow16 / fTemp4, 3.4028235e+38f) * (fTemp11 + fVec4[1]) - (fRec2[1] + fRec3[1] * (std::min<float>(fSlow6 / fTemp4, 3.4028235e+38f) + 1.0f)));
			output0[i0] = FAUSTFLOAT(fSlow18 * fRec3[0] * fTemp0);
			fRec13[0] = fRec13[1] + fRec14[1];
			fRec16[0] = fConst10 * fRec17[1] + fConst9 * fRec16[1];
			fRec17[0] = fTemp2 + fConst9 * fRec17[1] - fConst10 * fRec16[1];
			fRec15[0] = (((fRec16[1] <= 0.0f) & (fRec16[0] > 0.0f)) ? fTemp3 : fRec15[1]);
			float fTemp12 = fSlow7 + fSlow8 * Fx_rain_faustpower2_f(std::sin(fConst4 * std::min<float>(1.6e+04f, fSlow5 * (1.5f * (fRec15[0] + 1.0f) + 2.0f))));
			int iTemp13 = iSlow22 + iRec20[1];
			iRec19[0] = ((iTemp1) ? 0 : (iSlow23 + iRec19[1] + (iTemp13 >> 24)) & 1073741823);
			iRec20[0] = ((iTemp1) ? 0 : iTemp13 & 16777215);
			float fTemp14 = float(iRec19[0] >> 6);
			fVec5[0] = fTemp14;
			float fTemp15 = fTemp14 - fVec5[1];
			fVec6[0] = fTemp15;
			fRec18[0] = ((((5.9604645e-08f * fVec6[1]) <= 0.0f) & ((5.9604645e-08f * fTemp15) > 0.0f)) ? fTemp3 : fRec18[1]);
			float fTemp16 = 0.5f * (fRec18[0] + 1.0f);
			float fTemp17 = fTemp10 * float(((5.9604645e-08f * fTemp14) >= fTemp16) * ((5.9604645e-08f * fVec5[1]) < fTemp16));
			fVec7[0] = fTemp17;
			fRec14[0] = fRec14[1] + std::min<float>(fSlow17 * fTemp12, 3.4028235e+38f) * (4.656613e-10f * std::min<float>(fSlow16 / fTemp12, 3.4028235e+38f) * (fTemp17 + fVec7[1]) - (fRec13[1] + fRec14[1] * (std::min<float>(fSlow6 / fTemp12, 3.4028235e+38f) + 1.0f)));
			output1[i0] = FAUSTFLOAT(fSlow18 * fRec14[0] * fTemp0);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			iRec7[1] = iRec7[0];
			fRec4[1] = fRec4[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			fVec2[1] = fVec2[0];
			fVec3[1] = fVec3[0];
			fRec8[1] = fRec8[0];
			iRec11[1] = iRec11[0];
			fVec4[1] = fVec4[0];
			fRec3[1] = fRec3[0];
			fRec13[1] = fRec13[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec15[1] = fRec15[0];
			iRec19[1] = iRec19[0];
			iRec20[1] = iRec20[0];
			fVec5[1] = fVec5[0];
			fVec6[1] = fVec6[0];
			fRec18[1] = fRec18[0];
			fVec7[1] = fVec7[0];
			fRec14[1] = fRec14[0];
		}
	}
};
dsp* makeFx_rain()    { return new Fx_rain(); }

/* link with : "" */
class Fx_wind : public dsp {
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
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec7[2];
	FAUSTFLOAT fHslider0;
	float fRec8[2];
	float fConst9;
	float fConst10;
	float fConst11;
	float fConst13;
	float fConst14;
	float fRec16[2];
	float fRec17[2];
	float fRec15[2];
	float fConst15;
	float fConst16;
	float fRec12[2];
	float fConst17;
	float fRec13[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst18;
	FAUSTFLOAT fHslider3;
	int iRec18[2];
	float fRec9[2];
	float fRec10[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fConst19;
	float fConst20;
	float fConst22;
	float fConst23;
	float fRec24[2];
	float fRec25[2];
	float fRec23[2];
	float fConst24;
	float fConst25;
	float fRec20[2];
	float fConst26;
	float fRec21[2];
	float fConst27;
	float fConst28;
	float fConst30;
	float fConst31;
	float fRec33[2];
	float fRec34[2];
	float fRec32[2];
	float fConst32;
	float fConst33;
	float fRec29[2];
	float fConst34;
	float fRec30[2];
	float fRec26[2];
	float fRec27[2];
 public:
	Fx_wind() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(3.455752f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 1.4142135f;
		float fConst3 = 6.911504f / fConst0;
		fConst4 = std::cos(fConst3);
		fConst5 = std::sin(fConst3);
		fConst6 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst7 = 2.0f * fConst6;
		fConst8 = 2.0f * fConst1;
		fConst9 = 1.0f / std::max<float>(1.0f, 0.4f * fConst0);
		fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(2.1991148f / fConst0, 1.5676547f)));
		fConst11 = fConst10 + 1.4142135f;
		float fConst12 = 4.3982296f / fConst0;
		fConst13 = std::cos(fConst12);
		fConst14 = std::sin(fConst12);
		fConst15 = fConst10 * std::min<float>(3.4028235e+38f, 1.0f / (fConst10 * fConst11 + 1.0f));
		fConst16 = 2.0f * fConst15;
		fConst17 = 2.0f * fConst10;
		fConst18 = 3.1415927f / fConst0;
		fConst19 = std::tan(std::max<float>(0.0f, std::min<float>(fConst12, 1.5676547f)));
		fConst20 = fConst19 + 1.4142135f;
		float fConst21 = 8.796459f / fConst0;
		fConst22 = std::cos(fConst21);
		fConst23 = std::sin(fConst21);
		fConst24 = fConst19 * std::min<float>(3.4028235e+38f, 1.0f / (fConst19 * fConst20 + 1.0f));
		fConst25 = 2.0f * fConst24;
		fConst26 = 2.0f * fConst19;
		fConst27 = std::tan(std::max<float>(0.0f, std::min<float>(2.8274333f / fConst0, 1.5676547f)));
		fConst28 = fConst27 + 1.4142135f;
		float fConst29 = 5.6548667f / fConst0;
		fConst30 = std::cos(fConst29);
		fConst31 = std::sin(fConst29);
		fConst32 = fConst27 * std::min<float>(3.4028235e+38f, 1.0f / (fConst27 * fConst28 + 1.0f));
		fConst33 = 2.0f * fConst32;
		fConst34 = 2.0f * fConst27;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.9f);
		fHslider1 = FAUSTFLOAT(0.2f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(22.0f);
		fHslider4 = FAUSTFLOAT(0.8f);
		fHslider5 = FAUSTFLOAT(6.0f);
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
			fRec16[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec17[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec15[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec12[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec13[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec18[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec9[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec10[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec24[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec25[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec23[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec20[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec21[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec33[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec34[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec32[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec29[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec30[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec26[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec27[l29] = 0.0f;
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
	virtual Fx_wind* clone() {
		return new Fx_wind();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Wander", &fHslider1, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Whistle", &fHslider3, FAUSTFLOAT(22.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(9e+01f), FAUSTFLOAT(0.088f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.03f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00597f));
		ui_interface->declare(&fHslider5, "4", "");
		ui_interface->addHorizontalSlider("Force", &fHslider5, FAUSTFLOAT(6.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.019f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow4 = float(fHslider1);
		float fSlow5 = fConst18 * float(fHslider2);
		float fSlow6 = 1.0f / float(fHslider3);
		float fSlow7 = std::max<float>(std::fabs(fSlow6), 1.0f);
		float fSlow8 = 1.0f / fSlow7;
		float fSlow9 = float(fHslider5) * float(fHslider4);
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
			fVec1[0] = fSlow0;
			iRec7[0] = iSlow1 * (iRec7[1] + 1);
			fRec8[0] = fSlow3 + fRec8[1] * float(fVec1[1] >= fSlow0);
			float fTemp4 = std::max<float>(0.0f, std::min<float>(fConst9 * fRec8[0], 1.0f) * (1.0f - fSlow2 * float(iRec7[0])));
			fRec16[0] = fConst14 * fRec17[1] + fConst13 * fRec16[1];
			fRec17[0] = fTemp0 + fConst13 * fRec17[1] - fConst14 * fRec16[1];
			fRec15[0] = (((fRec16[1] <= 0.0f) & (fRec16[0] > 0.0f)) ? fTemp1 : fRec15[1]);
			float fTemp5 = fRec15[0] - (fConst11 * fRec12[1] + fRec13[1]);
			fRec12[0] = fRec12[1] + fConst16 * fTemp5;
			float fTemp6 = fRec12[1] + fConst15 * fTemp5;
			fRec13[0] = fRec13[1] + fConst17 * fTemp6;
			float fRec14 = fRec13[1] + fConst10 * fTemp6;
			float fTemp7 = std::tan(std::max<float>(0.0f, std::min<float>(fSlow5 * (fSlow4 * fRec14 + 1.0f), 1.5676547f)));
			int iTemp8 = 1103515245 * (iRec18[1] + 12345);
			iRec18[0] = 1103515245 * (iTemp8 + 12345);
			int iRec19 = iTemp8;
			float fTemp9 = fRec9[1] + fSlow7 * fTemp7 * (4.656613e-10f * float(iRec18[0]) - fSlow8 * (fSlow6 * fRec9[1] + fSlow8 * (fSlow7 * fTemp7 * fRec9[1] + fRec10[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp7 * (fSlow6 + fTemp7) + 1.0f));
			fRec9[0] = 2.0f * fTemp9 - fRec9[1];
			fRec10[0] = 2.0f * (fRec10[1] + fSlow7 * fTemp7 * fTemp9) - fRec10[1];
			float fRec11 = fSlow8 * fTemp9;
			output0[i0] = FAUSTFLOAT(tanhf(fSlow9 * fRec11 * fTemp4 * (0.4f * fRec2 + 0.6f)));
			fRec24[0] = fConst23 * fRec25[1] + fConst22 * fRec24[1];
			fRec25[0] = fTemp0 + fConst22 * fRec25[1] - fConst23 * fRec24[1];
			fRec23[0] = (((fRec24[1] <= 0.0f) & (fRec24[0] > 0.0f)) ? fTemp1 : fRec23[1]);
			float fTemp10 = fRec23[0] - (fConst20 * fRec20[1] + fRec21[1]);
			fRec20[0] = fRec20[1] + fConst25 * fTemp10;
			float fTemp11 = fRec20[1] + fConst24 * fTemp10;
			fRec21[0] = fRec21[1] + fConst26 * fTemp11;
			float fRec22 = fRec21[1] + fConst19 * fTemp11;
			fRec33[0] = fConst31 * fRec34[1] + fConst30 * fRec33[1];
			fRec34[0] = fTemp0 + fConst30 * fRec34[1] - fConst31 * fRec33[1];
			fRec32[0] = (((fRec33[1] <= 0.0f) & (fRec33[0] > 0.0f)) ? fTemp1 : fRec32[1]);
			float fTemp12 = fRec32[0] - (fConst28 * fRec29[1] + fRec30[1]);
			fRec29[0] = fRec29[1] + fConst33 * fTemp12;
			float fTemp13 = fRec29[1] + fConst32 * fTemp12;
			fRec30[0] = fRec30[1] + fConst34 * fTemp13;
			float fRec31 = fRec30[1] + fConst27 * fTemp13;
			float fTemp14 = std::tan(std::max<float>(0.0f, std::min<float>(fSlow5 * (fSlow4 * fRec31 + 1.0f), 1.5676547f)));
			float fTemp15 = fRec26[1] + fSlow7 * fTemp14 * (4.656613e-10f * float(iRec19) - fSlow8 * (fSlow6 * fRec26[1] + fSlow8 * (fSlow7 * fTemp14 * fRec26[1] + fRec27[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp14 * (fSlow6 + fTemp14) + 1.0f));
			fRec26[0] = 2.0f * fTemp15 - fRec26[1];
			fRec27[0] = 2.0f * (fRec27[1] + fSlow7 * fTemp14 * fTemp15) - fRec27[1];
			float fRec28 = fSlow8 * fTemp15;
			output1[i0] = FAUSTFLOAT(tanhf(fSlow9 * fRec28 * fTemp4 * (0.4f * fRec22 + 0.6f)));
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
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec15[1] = fRec15[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			iRec18[1] = iRec18[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec23[1] = fRec23[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec32[1] = fRec32[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
		}
	}
};
dsp* makeFx_wind()    { return new Fx_wind(); }

class Fx_fire : public dsp {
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
	int iRec4[2];
	float fConst3;
	float fConst4;
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	float fConst6;
	float fConst8;
	float fConst9;
	float fRec10[2];
	float fRec11[2];
	int iRec12[2];
	float fRec9[2];
	float fConst10;
	float fConst11;
	float fRec6[2];
	float fConst12;
	float fRec7[2];
	FAUSTFLOAT fHslider2;
	float fConst13;
	float fRec16[4];
	float fRec13[2];
	float fRec14[2];
	FAUSTFLOAT fHslider3;
	float fConst14;
	FAUSTFLOAT fHslider4;
	float fConst15;
	int iRec21[2];
	int iRec22[2];
	float fVec2[2];
	float fVec3[2];
	float fRec20[2];
	float fRec17[2];
	float fRec18[2];
	FAUSTFLOAT fHslider5;
	float fRec23[2];
	float fConst16;
	float fConst17;
	float fConst19;
	float fConst20;
	float fRec29[2];
	float fRec30[2];
	float fRec28[2];
	float fConst21;
	float fConst22;
	float fRec25[2];
	float fConst23;
	float fRec26[2];
 public:
	Fx_fire() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.2f * fConst0);
		float fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(15707.963f / fConst0, 1.5676547f)));
		fConst3 = std::min<float>(3.4028235e+38f, 1.0f / (fConst2 + 1.0f));
		fConst4 = 2.0f * fConst2 * fConst3;
		fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(12.566371f / fConst0, 1.5676547f)));
		fConst6 = fConst5 + 1.4142135f;
		float fConst7 = 25.132742f / fConst0;
		fConst8 = std::cos(fConst7);
		fConst9 = std::sin(fConst7);
		fConst10 = fConst5 * std::min<float>(3.4028235e+38f, 1.0f / (fConst5 * fConst6 + 1.0f));
		fConst11 = 2.0f * fConst10;
		fConst12 = 2.0f * fConst5;
		fConst13 = 4.712389f / fConst0;
		fConst14 = 3.1415927f / fConst0;
		fConst15 = 1.0f / fConst0;
		fConst16 = std::tan(std::max<float>(0.0f, std::min<float>(15.707963f / fConst0, 1.5676547f)));
		fConst17 = fConst16 + 1.4142135f;
		float fConst18 = 31.415926f / fConst0;
		fConst19 = std::cos(fConst18);
		fConst20 = std::sin(fConst18);
		fConst21 = fConst16 * std::min<float>(3.4028235e+38f, 1.0f / (fConst16 * fConst17 + 1.0f));
		fConst22 = 2.0f * fConst21;
		fConst23 = 2.0f * fConst16;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.8f);
		fHslider1 = FAUSTFLOAT(0.05f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(1.5f);
		fHslider4 = FAUSTFLOAT(25.0f);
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
			iRec4[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec10[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec11[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec12[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec9[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec6[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec7[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 4; l12 = l12 + 1) {
			fRec16[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec13[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec14[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec21[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec22[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fVec2[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fVec3[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec20[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec17[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec18[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec23[l22] = 0.0f;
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
	virtual Fx_fire* clone() {
		return new Fx_fire();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Crackle", &fHslider4, FAUSTFLOAT(25.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.199f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Roar", &fHslider3, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.004f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Hiss", &fHslider1, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0004f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.03f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00597f));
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
		float fSlow4 = float(fHslider1);
		float fSlow5 = float(fHslider2);
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst13 * fSlow5, 1.5676547f)));
		float fSlow7 = fSlow6 + 1.4142135f;
		float fSlow8 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 * fSlow7 + 1.0f));
		float fSlow9 = 2.0f * fSlow8;
		float fSlow10 = 2.0f * fSlow6;
		float fSlow11 = float(fHslider3);
		float fSlow12 = std::tan(std::max<float>(0.0f, std::min<float>(fConst14 * std::min<float>(1.2e+04f, 8.0f * fSlow5), 1.5676547f)));
		float fSlow13 = -0.5f - fSlow12;
		float fSlow14 = fConst15 * float(fHslider4);
		float fSlow15 = 1.0737418e+09f * (fSlow14 - std::rint(fSlow14));
		float fSlow16 = std::floor(fSlow15);
		int iSlow17 = int(16777216.0f * (fSlow15 - fSlow16));
		int iSlow18 = int(fSlow16);
		float fSlow19 = fSlow12 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow12 * (fSlow12 + 0.5f) + 1.0f));
		float fSlow20 = float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fConst1 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0])));
			int iTemp1 = 1103515245 * (iRec4[1] + 12345);
			iRec4[0] = 1103515245 * (iTemp1 + 12345);
			int iRec5 = iTemp1;
			float fTemp2 = 4.656613e-10f * float(iRec4[0]) - fRec2[1];
			fRec2[0] = fRec2[1] + fConst4 * fTemp2;
			float fRec3 = fConst3 * fTemp2;
			fRec10[0] = fConst9 * fRec11[1] + fConst8 * fRec10[1];
			int iTemp3 = 1 - iVec0[1];
			float fTemp4 = float(iTemp3);
			fRec11[0] = fTemp4 + fConst8 * fRec11[1] - fConst9 * fRec10[1];
			iRec12[0] = 1103515245 * iRec12[1] + 12345;
			float fTemp5 = 4.656613e-10f * float(iRec12[0]);
			fRec9[0] = (((fRec10[1] <= 0.0f) & (fRec10[0] > 0.0f)) ? fTemp5 : fRec9[1]);
			float fTemp6 = fRec9[0] - (fConst6 * fRec6[1] + fRec7[1]);
			fRec6[0] = fRec6[1] + fConst11 * fTemp6;
			float fTemp7 = fRec6[1] + fConst10 * fTemp6;
			fRec7[0] = fRec7[1] + fConst12 * fTemp7;
			float fRec8 = fRec7[1] + fConst5 * fTemp7;
			fRec16[0] = 0.5221894f * fRec16[3] + fTemp5 + 2.494956f * fRec16[1] - 2.0172658f * fRec16[2];
			float fTemp8 = 0.095993534f * fRec16[1] + 0.004408786f * fRec16[3];
			float fTemp9 = 0.049922034f * fRec16[0] + 0.0506127f * fRec16[2];
			float fTemp10 = fTemp9 - (fTemp8 + fSlow7 * fRec13[1] + fRec14[1]);
			fRec13[0] = fRec13[1] + fSlow9 * fTemp10;
			float fTemp11 = fRec13[1] + fSlow8 * fTemp10;
			fRec14[0] = fRec14[1] + fSlow10 * fTemp11;
			float fRec15 = fRec14[1] + fSlow6 * fTemp11;
			int iTemp12 = iSlow17 + iRec22[1];
			iRec21[0] = ((iTemp3) ? 0 : (iSlow18 + iRec21[1] + (iTemp12 >> 24)) & 1073741823);
			iRec22[0] = ((iTemp3) ? 0 : iTemp12 & 16777215);
			float fTemp13 = float(iRec21[0] >> 6);
			fVec2[0] = fTemp13;
			float fTemp14 = fTemp13 - fVec2[1];
			fVec3[0] = fTemp14;
			fRec20[0] = ((((5.9604645e-08f * fVec3[1]) <= 0.0f) & ((5.9604645e-08f * fTemp14) > 0.0f)) ? fTemp5 : fRec20[1]);
			float fTemp15 = 0.5f * (fRec20[0] + 1.0f);
			float fTemp16 = float(iRec5);
			float fTemp17 = fRec17[1] + fSlow19 * (4.656613e-10f * fTemp16 * float(((5.9604645e-08f * fTemp13) >= fTemp15) * ((5.9604645e-08f * fVec2[1]) < fTemp15)) + fSlow13 * fRec17[1] - fRec18[1]);
			fRec17[0] = 2.0f * fTemp17 - fRec17[1];
			fRec18[0] = 2.0f * (fRec18[1] + fSlow12 * fTemp17) - fRec18[1];
			float fRec19 = fTemp17;
			float fTemp18 = 1.8f * fRec19;
			output0[i0] = FAUSTFLOAT(fSlow20 * (fTemp18 + fSlow11 * fRec15 * (0.3f * fRec8 + 0.7f) + fSlow4 * fRec3) * fTemp0);
			float fTemp19 = 4.656613e-10f * fTemp16 - fRec23[1];
			fRec23[0] = fRec23[1] + fConst4 * fTemp19;
			float fRec24 = fConst3 * fTemp19;
			fRec29[0] = fConst20 * fRec30[1] + fConst19 * fRec29[1];
			fRec30[0] = fTemp4 + fConst19 * fRec30[1] - fConst20 * fRec29[1];
			fRec28[0] = (((fRec29[1] <= 0.0f) & (fRec29[0] > 0.0f)) ? fTemp5 : fRec28[1]);
			float fTemp20 = fRec28[0] - (fConst17 * fRec25[1] + fRec26[1]);
			fRec25[0] = fRec25[1] + fConst22 * fTemp20;
			float fTemp21 = fRec25[1] + fConst21 * fTemp20;
			fRec26[0] = fRec26[1] + fConst23 * fTemp21;
			float fRec27 = fRec26[1] + fConst16 * fTemp21;
			output1[i0] = FAUSTFLOAT(fSlow20 * fTemp0 * (fTemp18 + fSlow11 * fRec15 * (0.3f * fRec27 + 0.7f) + fSlow4 * fRec24));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec4[1] = iRec4[0];
			fRec2[1] = fRec2[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			iRec12[1] = iRec12[0];
			fRec9[1] = fRec9[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec16[j0] = fRec16[j0 - 1];
			}
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			iRec21[1] = iRec21[0];
			iRec22[1] = iRec22[0];
			fVec2[1] = fVec2[0];
			fVec3[1] = fVec3[0];
			fRec20[1] = fRec20[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec23[1] = fRec23[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec28[1] = fRec28[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
		}
	}
};
dsp* makeFx_fire()    { return new Fx_fire(); }

class Fx_robotchat : public dsp {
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
	float fRec3[2];
	float fRec4[2];
	int iRec5[2];
	float fRec2[2];
	int iVec2[2];
	float fRec6[2];
	FAUSTFLOAT fHslider1;
	float fConst4;
	int iRec7[2];
	int iRec8[2];
	FAUSTFLOAT fHslider2;
	float fConst5;
	float fRec12[2];
	float fRec13[2];
	float fRec11[2];
	FAUSTFLOAT fHslider3;
	float fConst6;
	int iRec9[2];
	int iRec10[2];
	FAUSTFLOAT fHslider4;
	float fRec15[2];
	float fRec16[2];
	float fRec14[2];
	int iVec3[2];
	float fRec17[2];
	float fRec21[2];
	float fRec22[2];
	float fRec20[2];
	int iRec18[2];
	int iRec19[2];
 public:
	Fx_robotchat() {}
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
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.05f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.01f * fConst0);
		fConst3 = 10.681415f / fConst0;
		fConst4 = 3.1f / fConst0;
		fConst5 = 6.2831855f / fConst0;
		fConst6 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(9.0f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(5.0f);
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
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec5[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec2[l8] = 0;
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
			fRec12[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec13[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec11[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec9[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec10[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec15[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec16[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec14[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iVec3[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec17[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec21[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec22[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec20[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec18[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec19[l26] = 0;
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
	virtual Fx_robotchat* clone() {
		return new Fx_robotchat();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(9.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.029f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Steps", &fHslider3, FAUSTFLOAT(5.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Rough", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = float(fHslider0);
		float fSlow4 = fConst3 * fSlow3;
		float fSlow5 = std::cos(fSlow4);
		float fSlow6 = std::sin(fSlow4);
		float fSlow7 = float(fHslider1);
		float fSlow8 = fConst4 * fSlow7;
		float fSlow9 = 1.0737418e+09f * (fSlow8 - std::rint(fSlow8));
		float fSlow10 = std::floor(fSlow9);
		int iSlow11 = int(16777216.0f * (fSlow9 - fSlow10));
		int iSlow12 = int(fSlow10);
		float fSlow13 = 0.3f * float(fHslider2);
		float fSlow14 = fConst5 * fSlow3;
		float fSlow15 = std::cos(fSlow14);
		float fSlow16 = std::sin(fSlow14);
		float fSlow17 = 2.0f / float(fHslider3);
		float fSlow18 = fConst6 * fSlow7;
		float fSlow19 = 0.6f * float(fHslider4);
		float fSlow20 = fConst5 * (1.7f * fSlow3 + 1.0f);
		float fSlow21 = std::cos(fSlow20);
		float fSlow22 = std::sin(fSlow20);
		float fSlow23 = fConst5 * (fSlow3 + 0.7f);
		float fSlow24 = std::cos(fSlow23);
		float fSlow25 = std::sin(fSlow23);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0])));
			fRec3[0] = fSlow6 * fRec4[1] + fSlow5 * fRec3[1];
			int iTemp1 = 1 - iVec0[1];
			float fTemp2 = float(iTemp1);
			fRec4[0] = fTemp2 + fSlow5 * fRec4[1] - fSlow6 * fRec3[1];
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp3 = 4.656613e-10f * float(iRec5[0]);
			fRec2[0] = (((fRec3[1] <= 0.0f) & (fRec3[0] > 0.0f)) ? fTemp3 : fRec2[1]);
			int iTemp4 = fRec2[0] > -0.1f;
			iVec2[0] = iTemp4;
			fRec6[0] = 0.99f * (fRec6[1] + std::min<float>(3.4028235e+38f, float(iVec2[1] - iTemp4)));
			int iTemp5 = iSlow11 + iRec8[1];
			iRec7[0] = ((iTemp1) ? 0 : (iSlow12 + iRec7[1] + (iTemp5 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp1) ? 0 : iTemp5 & 16777215);
			float fTemp6 = 5.9604645e-08f * float(iRec7[0] >> 6);
			float fTemp7 = fSlow13 * std::sin(6.2831855f * (fTemp6 - std::floor(fTemp6)));
			fRec12[0] = fSlow16 * fRec13[1] + fSlow15 * fRec12[1];
			fRec13[0] = fTemp2 + fSlow15 * fRec13[1] - fSlow16 * fRec12[1];
			fRec11[0] = (((fRec12[1] <= 0.0f) & (fRec12[0] > 0.0f)) ? fTemp3 : fRec11[1]);
			float fTemp8 = fSlow18 * std::pow(2.0f, fSlow17 * std::floor(5.0f * fRec11[0]));
			float fTemp9 = 1.0737418e+09f * (fTemp8 - std::rint(fTemp8));
			float fTemp10 = std::floor(fTemp9);
			int iTemp11 = iRec10[1] + int(16777216.0f * (fTemp9 - fTemp10));
			iRec9[0] = ((iTemp1) ? 0 : (iRec9[1] + int(fTemp10) + (iTemp11 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp1) ? 0 : iTemp11 & 16777215);
			float fTemp12 = 5.9604645e-08f * float(iRec9[0] >> 6) + fTemp7;
			output0[i0] = FAUSTFLOAT(fSlow19 * std::sin(6.2831855f * (fTemp12 - std::floor(fTemp12))) * (fRec6[0] + float(iTemp4)) * fTemp0);
			fRec15[0] = fSlow22 * fRec16[1] + fSlow21 * fRec15[1];
			fRec16[0] = fTemp2 + fSlow21 * fRec16[1] - fSlow22 * fRec15[1];
			fRec14[0] = (((fRec15[1] <= 0.0f) & (fRec15[0] > 0.0f)) ? fTemp3 : fRec14[1]);
			int iTemp13 = fRec14[0] > -0.1f;
			iVec3[0] = iTemp13;
			fRec17[0] = 0.99f * (fRec17[1] + std::min<float>(3.4028235e+38f, float(iVec3[1] - iTemp13)));
			fRec21[0] = fSlow25 * fRec22[1] + fSlow24 * fRec21[1];
			fRec22[0] = fTemp2 + fSlow24 * fRec22[1] - fSlow25 * fRec21[1];
			fRec20[0] = (((fRec21[1] <= 0.0f) & (fRec21[0] > 0.0f)) ? fTemp3 : fRec20[1]);
			float fTemp14 = fSlow18 * std::pow(2.0f, fSlow17 * std::floor(5.0f * fRec20[0]));
			float fTemp15 = 1.0737418e+09f * (fTemp14 - std::rint(fTemp14));
			float fTemp16 = std::floor(fTemp15);
			int iTemp17 = iRec19[1] + int(16777216.0f * (fTemp15 - fTemp16));
			iRec18[0] = ((iTemp1) ? 0 : (iRec18[1] + int(fTemp16) + (iTemp17 >> 24)) & 1073741823);
			iRec19[0] = ((iTemp1) ? 0 : iTemp17 & 16777215);
			float fTemp18 = fTemp7 + 5.9604645e-08f * float(iRec18[0] >> 6);
			output1[i0] = FAUSTFLOAT(fSlow19 * fTemp0 * std::sin(6.2831855f * (fTemp18 - std::floor(fTemp18))) * (fRec17[0] + float(iTemp13)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			iRec5[1] = iRec5[0];
			fRec2[1] = fRec2[0];
			iVec2[1] = iVec2[0];
			fRec6[1] = fRec6[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec11[1] = fRec11[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec14[1] = fRec14[0];
			iVec3[1] = iVec3[0];
			fRec17[1] = fRec17[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec20[1] = fRec20[0];
			iRec18[1] = iRec18[0];
			iRec19[1] = iRec19[0];
		}
	}
};
dsp* makeFx_robotchat()    { return new Fx_robotchat(); }

static float Fx_shepard_faustpower2_f(float value) {
	return value * value;
}
class Fx_shepard : public dsp {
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
	int iRec2[2];
	int iRec3[2];
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fHslider2;
	float fConst3;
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
	FAUSTFLOAT fHslider3;
 public:
	Fx_shepard() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst2 = 0.125f / fConst0;
		fConst3 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(0.25f);
		fEntry0 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.8f);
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
	virtual Fx_shepard* clone() {
		return new Fx_shepard();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.03f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00497f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Climb", &fHslider1, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.02f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00298f));
		ui_interface->declare(&fEntry0, "3", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Down':0;'Up':1}");
		ui_interface->addNumEntry("Direction", &fEntry0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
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
		float fSlow2 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow3 = float(fSlow0 > 0.0f);
		float fSlow4 = fConst2 * float(fHslider1);
		float fSlow5 = 1.0737418e+09f * (fSlow4 - std::rint(fSlow4));
		float fSlow6 = std::floor(fSlow5);
		int iSlow7 = int(16777216.0f * (fSlow5 - fSlow6));
		int iSlow8 = int(fSlow6);
		float fSlow9 = float(fEntry0);
		float fSlow10 = 1.0f - fSlow9;
		float fSlow11 = 5.9604645e-08f * fSlow9;
		float fSlow12 = float(fHslider2);
		float fSlow13 = 0.35f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow7 + iRec3[1];
			iRec2[0] = ((iTemp0) ? 0 : (iSlow8 + iRec2[1] + (iTemp1 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec2[0] >> 6);
			float fTemp3 = fSlow11 * fTemp2 + fSlow10 * (1.0f - 5.9604645e-08f * fTemp2);
			float fTemp4 = fTemp3 + (0.875f - std::floor(fTemp3 + 0.875f));
			float fTemp5 = fSlow12 * std::pow(2.0f, 8.0f * fTemp4 + -4.0f);
			float fTemp6 = fConst3 * std::max<float>(16.0f, fTemp5);
			float fTemp7 = 1.0737418e+09f * (fTemp6 - std::rint(fTemp6));
			float fTemp8 = std::floor(fTemp7);
			int iTemp9 = iRec5[1] + int(16777216.0f * (fTemp7 - fTemp8));
			iRec4[0] = ((iTemp0) ? 0 : (iRec4[1] + int(fTemp8) + (iTemp9 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp0) ? 0 : iTemp9 & 16777215);
			float fTemp10 = 5.9604645e-08f * float(iRec4[0] >> 6);
			float fTemp11 = fTemp3 + (0.75f - std::floor(fTemp3 + 0.75f));
			float fTemp12 = fSlow12 * std::pow(2.0f, 8.0f * fTemp11 + -4.0f);
			float fTemp13 = fConst3 * std::max<float>(16.0f, fTemp12);
			float fTemp14 = 1.0737418e+09f * (fTemp13 - std::rint(fTemp13));
			float fTemp15 = std::floor(fTemp14);
			int iTemp16 = iRec7[1] + int(16777216.0f * (fTemp14 - fTemp15));
			iRec6[0] = ((iTemp0) ? 0 : (iRec6[1] + int(fTemp15) + (iTemp16 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp16 & 16777215);
			float fTemp17 = 5.9604645e-08f * float(iRec6[0] >> 6);
			float fTemp18 = fTemp3 + (0.625f - std::floor(fTemp3 + 0.625f));
			float fTemp19 = fSlow12 * std::pow(2.0f, 8.0f * fTemp18 + -4.0f);
			float fTemp20 = fConst3 * std::max<float>(16.0f, fTemp19);
			float fTemp21 = 1.0737418e+09f * (fTemp20 - std::rint(fTemp20));
			float fTemp22 = std::floor(fTemp21);
			int iTemp23 = iRec9[1] + int(16777216.0f * (fTemp21 - fTemp22));
			iRec8[0] = ((iTemp0) ? 0 : (iRec8[1] + int(fTemp22) + (iTemp23 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp0) ? 0 : iTemp23 & 16777215);
			float fTemp24 = 5.9604645e-08f * float(iRec8[0] >> 6);
			float fTemp25 = fTemp3 + (0.5f - std::floor(fTemp3 + 0.5f));
			float fTemp26 = fSlow12 * std::pow(2.0f, 8.0f * fTemp25 + -4.0f);
			float fTemp27 = fConst3 * std::max<float>(16.0f, fTemp26);
			float fTemp28 = 1.0737418e+09f * (fTemp27 - std::rint(fTemp27));
			float fTemp29 = std::floor(fTemp28);
			int iTemp30 = iRec11[1] + int(16777216.0f * (fTemp28 - fTemp29));
			iRec10[0] = ((iTemp0) ? 0 : (iRec10[1] + int(fTemp29) + (iTemp30 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp0) ? 0 : iTemp30 & 16777215);
			float fTemp31 = 5.9604645e-08f * float(iRec10[0] >> 6);
			float fTemp32 = fTemp3 + (0.375f - std::floor(fTemp3 + 0.375f));
			float fTemp33 = fSlow12 * std::pow(2.0f, 8.0f * fTemp32 + -4.0f);
			float fTemp34 = fConst3 * std::max<float>(16.0f, fTemp33);
			float fTemp35 = 1.0737418e+09f * (fTemp34 - std::rint(fTemp34));
			float fTemp36 = std::floor(fTemp35);
			int iTemp37 = iRec13[1] + int(16777216.0f * (fTemp35 - fTemp36));
			iRec12[0] = ((iTemp0) ? 0 : (iRec12[1] + int(fTemp36) + (iTemp37 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp0) ? 0 : iTemp37 & 16777215);
			float fTemp38 = 5.9604645e-08f * float(iRec12[0] >> 6);
			float fTemp39 = fTemp3 + (0.25f - std::floor(fTemp3 + 0.25f));
			float fTemp40 = fSlow12 * std::pow(2.0f, 8.0f * fTemp39 + -4.0f);
			float fTemp41 = fConst3 * std::max<float>(16.0f, fTemp40);
			float fTemp42 = 1.0737418e+09f * (fTemp41 - std::rint(fTemp41));
			float fTemp43 = std::floor(fTemp42);
			int iTemp44 = iRec15[1] + int(16777216.0f * (fTemp42 - fTemp43));
			iRec14[0] = ((iTemp0) ? 0 : (iRec14[1] + int(fTemp43) + (iTemp44 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp0) ? 0 : iTemp44 & 16777215);
			float fTemp45 = 5.9604645e-08f * float(iRec14[0] >> 6);
			float fTemp46 = fTemp3 + (0.125f - std::floor(fTemp3 + 0.125f));
			float fTemp47 = fSlow12 * std::pow(2.0f, 8.0f * fTemp46 + -4.0f);
			float fTemp48 = fConst3 * std::max<float>(16.0f, fTemp47);
			float fTemp49 = 1.0737418e+09f * (fTemp48 - std::rint(fTemp48));
			float fTemp50 = std::floor(fTemp49);
			int iTemp51 = iRec17[1] + int(16777216.0f * (fTemp49 - fTemp50));
			iRec16[0] = ((iTemp0) ? 0 : (iRec16[1] + int(fTemp50) + (iTemp51 >> 24)) & 1073741823);
			iRec17[0] = ((iTemp0) ? 0 : iTemp51 & 16777215);
			float fTemp52 = 5.9604645e-08f * float(iRec16[0] >> 6);
			float fTemp53 = fTemp3 - std::floor(fTemp3);
			float fTemp54 = fSlow12 * std::pow(2.0f, 8.0f * fTemp53 + -4.0f);
			float fTemp55 = fConst3 * std::max<float>(16.0f, fTemp54);
			float fTemp56 = 1.0737418e+09f * (fTemp55 - std::rint(fTemp55));
			float fTemp57 = std::floor(fTemp56);
			int iTemp58 = iRec19[1] + int(16777216.0f * (fTemp56 - fTemp57));
			iRec18[0] = ((iTemp0) ? 0 : (iRec18[1] + int(fTemp57) + (iTemp58 >> 24)) & 1073741823);
			iRec19[0] = ((iTemp0) ? 0 : iTemp58 & 16777215);
			float fTemp59 = 5.9604645e-08f * float(iRec18[0] >> 6);
			float fTemp60 = fSlow13 * (std::sin(6.2831855f * (fTemp59 - std::floor(fTemp59))) * float(fTemp54 < 1.8e+04f) * Fx_shepard_faustpower2_f(std::sin(3.1415927f * fTemp53)) + std::sin(6.2831855f * (fTemp52 - std::floor(fTemp52))) * float(fTemp47 < 1.8e+04f) * Fx_shepard_faustpower2_f(std::sin(3.1415927f * fTemp46)) + std::sin(6.2831855f * (fTemp45 - std::floor(fTemp45))) * float(fTemp40 < 1.8e+04f) * Fx_shepard_faustpower2_f(std::sin(3.1415927f * fTemp39)) + std::sin(6.2831855f * (fTemp38 - std::floor(fTemp38))) * float(fTemp33 < 1.8e+04f) * Fx_shepard_faustpower2_f(std::sin(3.1415927f * fTemp32)) + std::sin(6.2831855f * (fTemp31 - std::floor(fTemp31))) * float(fTemp26 < 1.8e+04f) * Fx_shepard_faustpower2_f(std::sin(3.1415927f * fTemp25)) + std::sin(6.2831855f * (fTemp24 - std::floor(fTemp24))) * float(fTemp19 < 1.8e+04f) * Fx_shepard_faustpower2_f(std::sin(3.1415927f * fTemp18)) + std::sin(6.2831855f * (fTemp17 - std::floor(fTemp17))) * float(fTemp12 < 1.8e+04f) * Fx_shepard_faustpower2_f(std::sin(3.1415927f * fTemp11)) + std::sin(6.2831855f * (fTemp10 - std::floor(fTemp10))) * float(fTemp5 < 1.8e+04f) * Fx_shepard_faustpower2_f(std::sin(3.1415927f * fTemp4))) * std::max<float>(0.0f, std::min<float>(fConst1 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0])));
			output0[i0] = FAUSTFLOAT(fTemp60);
			output1[i0] = FAUSTFLOAT(fTemp60);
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
		}
	}
};
dsp* makeFx_shepard()    { return new Fx_shepard(); }

/* link with : "" */
static float Fx_engine_faustpower4_f(float value) {
	return value * value * value * value;
}
class Fx_engine : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec1[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst2;
	int iRec4[2];
	int iRec5[2];
	int iRec6[2];
	float fConst4;
	float fConst5;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	float fConst6;
	float fConst7;
	float fConst8;
	float fConst9;
	float fConst11;
	float fConst12;
	float fRec19[2];
	float fRec20[2];
	float fRec18[2];
	float fConst13;
	float fConst14;
	float fRec15[2];
	float fConst15;
	float fRec16[2];
	int iRec13[2];
	int iRec14[2];
	float fVec2[2];
	float fRec10[2];
	float fRec11[2];
	float fRec7[2];
	float fRec8[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
 public:
	Fx_engine() {}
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
		fConst2 = 0.125f / fConst0;
		float fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(5654.8667f / fConst0, 1.5676547f)));
		fConst4 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst5 = 2.0f * fConst4;
		fConst6 = 9.738937f / fConst0;
		fConst7 = 1.5707964f / fConst0;
		fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(9.424778f / fConst0, 1.5676547f)));
		fConst9 = fConst8 + 1.4142135f;
		float fConst10 = 18.849556f / fConst0;
		fConst11 = std::cos(fConst10);
		fConst12 = std::sin(fConst10);
		fConst13 = fConst8 * std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * fConst9 + 1.0f));
		fConst14 = 2.0f * fConst13;
		fConst15 = 2.0f * fConst8;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(1.0f);
		fHslider4 = FAUSTFLOAT(1.0f);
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
			iRec4[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec5[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec6[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec2[l7] = 0.0f;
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
			fRec15[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec16[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec13[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec14[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fVec2[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec10[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec11[l17] = 0.0f;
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
	virtual Fx_engine* clone() {
		return new Fx_engine();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Metal", &fHslider3, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.004f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Exhaust", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Load", &fHslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.006f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Start", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.01f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00399f));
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
		float fSlow3 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = float(fHslider1);
		float fSlow5 = fConst2 * fSlow4;
		float fSlow6 = 1.0737418e+09f * (fSlow5 - std::rint(fSlow5));
		float fSlow7 = std::floor(fSlow6);
		int iSlow8 = int(16777216.0f * (fSlow6 - fSlow7));
		int iSlow9 = int(fSlow7);
		float fSlow10 = float(fHslider2);
		float fSlow11 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * fSlow4, 1.5676547f)));
		float fSlow12 = -0.25f - fSlow11;
		float fSlow13 = std::tan(std::max<float>(0.0f, std::min<float>(fConst7 * fSlow4, 1.5676547f)));
		float fSlow14 = -0.5f - fSlow13;
		float fSlow15 = fSlow13 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow13 * (fSlow13 + 0.5f) + 1.0f));
		float fSlow16 = fSlow11 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow11 * (fSlow11 + 0.25f) + 1.0f));
		float fSlow17 = float(fHslider3);
		float fSlow18 = float(fHslider4) + 1.0f;
		float fSlow19 = 0.8f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow8 + iRec5[1];
			iRec4[0] = ((iTemp0) ? 0 : (iSlow9 + iRec4[1] + (iTemp1 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			iRec6[0] = 1103515245 * iRec6[1] + 12345;
			float fTemp2 = float(iRec6[0]);
			float fTemp3 = 4.656613e-10f * fTemp2 * Fx_engine_faustpower4_f(5.9604645e-08f * float(iRec4[0] >> 6)) - fRec2[1];
			fRec2[0] = fRec2[1] + fConst5 * fTemp3;
			float fRec3 = fRec2[1] + fConst4 * fTemp3;
			fRec19[0] = fConst12 * fRec20[1] + fConst11 * fRec19[1];
			fRec20[0] = float(iTemp0) + fConst11 * fRec20[1] - fConst12 * fRec19[1];
			fRec18[0] = (((fRec19[1] <= 0.0f) & (fRec19[0] > 0.0f)) ? 4.656613e-10f * fTemp2 : fRec18[1]);
			float fTemp4 = fRec18[0] - (fConst9 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst14 * fTemp4;
			float fTemp5 = fRec15[1] + fConst13 * fTemp4;
			fRec16[0] = fRec16[1] + fConst15 * fTemp5;
			float fRec17 = fRec16[1] + fConst8 * fTemp5;
			float fTemp6 = fSlow5 * (0.03f * fRec17 + 1.0f);
			float fTemp7 = 1.0737418e+09f * (fTemp6 - std::rint(fTemp6));
			float fTemp8 = std::floor(fTemp7);
			int iTemp9 = iRec14[1] + int(16777216.0f * (fTemp7 - fTemp8));
			iRec13[0] = ((iTemp0) ? 0 : (iRec13[1] + int(fTemp8) + (iTemp9 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp0) ? 0 : iTemp9 & 16777215);
			float fTemp10 = float(iRec13[0] >> 6);
			fVec2[0] = fTemp10;
			float fTemp11 = fRec10[1] + fSlow15 * (float(20 * ((5.9604645e-08f * (fTemp10 - fVec2[1])) < 0.0f)) + fSlow14 * fRec10[1] - fRec11[1]);
			fRec10[0] = 2.0f * fTemp11 - fRec10[1];
			fRec11[0] = 2.0f * (fRec11[1] + fSlow13 * fTemp11) - fRec11[1];
			float fRec12 = fTemp11;
			float fTemp12 = fRec7[1] + fSlow16 * (fRec12 + fSlow12 * fRec7[1] - fRec8[1]);
			fRec7[0] = 2.0f * fTemp12 - fRec7[1];
			fRec8[0] = 2.0f * (fRec8[1] + fSlow11 * fTemp12) - fRec8[1];
			float fRec9 = fSlow17 * fTemp12;
			output0[i0] = FAUSTFLOAT(fSlow19 * tanhf(fSlow18 * (fRec12 + fRec9 + fSlow10 * fRec3)) * std::max<float>(0.0f, std::min<float>(fSlow3 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			fRec2[1] = fRec2[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec18[1] = fRec18[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			fVec2[1] = fVec2[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
		}
	}
};
dsp* makeFx_engine()    { return new Fx_engine(); }

static float Fx_swarm_faustpower2_f(float value) {
	return value * value;
}
class Fx_swarm : public dsp {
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
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	float fConst4;
	float fRec9[2];
	float fRec10[2];
	int iRec11[2];
	float fRec8[2];
	float fRec5[2];
	float fRec6[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst5;
	int iRec12[2];
	int iRec13[2];
	float fVec2[2];
	int IOTA0;
	float fVec3[8192];
	float fConst6;
	float fRec18[2];
	float fRec19[2];
	float fRec17[2];
	float fRec14[2];
	float fRec15[2];
	int iRec20[2];
	int iRec21[2];
	float fVec4[2];
	float fVec5[8192];
	float fRec26[2];
	float fRec27[2];
	float fRec25[2];
	float fRec22[2];
	float fRec23[2];
	int iRec28[2];
	int iRec29[2];
	float fVec6[2];
	float fVec7[8192];
	float fRec34[2];
	float fRec35[2];
	float fRec33[2];
	float fRec30[2];
	float fRec31[2];
	int iRec36[2];
	int iRec37[2];
	float fVec8[2];
	float fVec9[8192];
	float fRec42[2];
	float fRec43[2];
	float fRec41[2];
	float fRec38[2];
	float fRec39[2];
	int iRec44[2];
	int iRec45[2];
	float fVec10[2];
	float fVec11[8192];
	float fRec50[2];
	float fRec51[2];
	float fRec49[2];
	float fRec46[2];
	float fRec47[2];
	int iRec52[2];
	int iRec53[2];
	float fVec12[2];
	float fVec13[8192];
	float fRec58[2];
	float fRec59[2];
	float fRec57[2];
	float fRec54[2];
	float fRec55[2];
	int iRec60[2];
	int iRec61[2];
	float fVec14[2];
	float fVec15[8192];
	float fRec66[2];
	float fRec67[2];
	float fRec65[2];
	float fRec62[2];
	float fRec63[2];
	int iRec68[2];
	int iRec69[2];
	float fVec16[2];
	float fVec17[8192];
	float fVec18[2];
	float fConst7;
	float fRec4[2];
	FAUSTFLOAT fHslider4;
	float fRec2[2];
	FAUSTFLOAT fHslider5;
	float fRec77[2];
	float fRec78[2];
	float fRec76[2];
	float fRec73[2];
	float fRec74[2];
	int iRec79[2];
	int iRec80[2];
	float fVec19[2];
	float fVec20[8192];
	float fRec85[2];
	float fRec86[2];
	float fRec84[2];
	float fRec81[2];
	float fRec82[2];
	int iRec87[2];
	int iRec88[2];
	float fVec21[2];
	float fVec22[8192];
	float fRec93[2];
	float fRec94[2];
	float fRec92[2];
	float fRec89[2];
	float fRec90[2];
	int iRec95[2];
	int iRec96[2];
	float fVec23[2];
	float fVec24[8192];
	float fRec101[2];
	float fRec102[2];
	float fRec100[2];
	float fRec97[2];
	float fRec98[2];
	int iRec103[2];
	int iRec104[2];
	float fVec25[2];
	float fVec26[8192];
	float fRec109[2];
	float fRec110[2];
	float fRec108[2];
	float fRec105[2];
	float fRec106[2];
	int iRec111[2];
	int iRec112[2];
	float fVec27[2];
	float fVec28[8192];
	float fRec117[2];
	float fRec118[2];
	float fRec116[2];
	float fRec113[2];
	float fRec114[2];
	int iRec119[2];
	int iRec120[2];
	float fVec29[2];
	float fVec30[8192];
	float fRec125[2];
	float fRec126[2];
	float fRec124[2];
	float fRec121[2];
	float fRec122[2];
	int iRec127[2];
	int iRec128[2];
	float fVec31[2];
	float fVec32[8192];
	float fRec133[2];
	float fRec134[2];
	float fRec132[2];
	float fRec129[2];
	float fRec130[2];
	int iRec135[2];
	int iRec136[2];
	float fVec33[2];
	float fVec34[8192];
	float fVec35[2];
	float fRec72[2];
	float fRec70[2];
 public:
	Fx_swarm() {}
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
		fConst1 = 0.25f * fConst0;
		fConst2 = 1.0f / std::max<float>(1.0f, fConst1);
		fConst3 = 3.1415927f / fConst0;
		fConst4 = 6.2831855f / fConst0;
		fConst5 = 1.0f / fConst0;
		fConst6 = 0.8f * fConst0;
		fConst7 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(2.0f);
		fHslider2 = FAUSTFLOAT(0.05f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(3.5e+03f);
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
			fRec9[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec10[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec11[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec8[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec5[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec6[l9] = 0.0f;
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
		IOTA0 = 0;
		for (int l13 = 0; l13 < 8192; l13 = l13 + 1) {
			fVec3[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec18[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec19[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec17[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec14[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec15[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec20[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec21[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fVec4[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 8192; l22 = l22 + 1) {
			fVec5[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec26[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec27[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec25[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec22[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec23[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			iRec28[l28] = 0;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			iRec29[l29] = 0;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fVec6[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 8192; l31 = l31 + 1) {
			fVec7[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec34[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec35[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec33[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec30[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec31[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			iRec36[l37] = 0;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			iRec37[l38] = 0;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fVec8[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 8192; l40 = l40 + 1) {
			fVec9[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec42[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec43[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec41[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec38[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec39[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			iRec44[l46] = 0;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			iRec45[l47] = 0;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fVec10[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 8192; l49 = l49 + 1) {
			fVec11[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec50[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec51[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec49[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec46[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec47[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			iRec52[l55] = 0;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			iRec53[l56] = 0;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fVec12[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 8192; l58 = l58 + 1) {
			fVec13[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec58[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec59[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec57[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec54[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec55[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			iRec60[l64] = 0;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			iRec61[l65] = 0;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fVec14[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 8192; l67 = l67 + 1) {
			fVec15[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec66[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec67[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec65[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec62[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec63[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			iRec68[l73] = 0;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			iRec69[l74] = 0;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fVec16[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 8192; l76 = l76 + 1) {
			fVec17[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fVec18[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec4[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec2[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec77[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec78[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec76[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec73[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec74[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			iRec79[l85] = 0;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			iRec80[l86] = 0;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fVec19[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 8192; l88 = l88 + 1) {
			fVec20[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec85[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec86[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec84[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec81[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec82[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			iRec87[l94] = 0;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			iRec88[l95] = 0;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			fVec21[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 8192; l97 = l97 + 1) {
			fVec22[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			fRec93[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 2; l99 = l99 + 1) {
			fRec94[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = l100 + 1) {
			fRec92[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = l101 + 1) {
			fRec89[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = l102 + 1) {
			fRec90[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 2; l103 = l103 + 1) {
			iRec95[l103] = 0;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			iRec96[l104] = 0;
		}
		for (int l105 = 0; l105 < 2; l105 = l105 + 1) {
			fVec23[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 8192; l106 = l106 + 1) {
			fVec24[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec101[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = l108 + 1) {
			fRec102[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 2; l109 = l109 + 1) {
			fRec100[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 2; l110 = l110 + 1) {
			fRec97[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = l111 + 1) {
			fRec98[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			iRec103[l112] = 0;
		}
		for (int l113 = 0; l113 < 2; l113 = l113 + 1) {
			iRec104[l113] = 0;
		}
		for (int l114 = 0; l114 < 2; l114 = l114 + 1) {
			fVec25[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 8192; l115 = l115 + 1) {
			fVec26[l115] = 0.0f;
		}
		for (int l116 = 0; l116 < 2; l116 = l116 + 1) {
			fRec109[l116] = 0.0f;
		}
		for (int l117 = 0; l117 < 2; l117 = l117 + 1) {
			fRec110[l117] = 0.0f;
		}
		for (int l118 = 0; l118 < 2; l118 = l118 + 1) {
			fRec108[l118] = 0.0f;
		}
		for (int l119 = 0; l119 < 2; l119 = l119 + 1) {
			fRec105[l119] = 0.0f;
		}
		for (int l120 = 0; l120 < 2; l120 = l120 + 1) {
			fRec106[l120] = 0.0f;
		}
		for (int l121 = 0; l121 < 2; l121 = l121 + 1) {
			iRec111[l121] = 0;
		}
		for (int l122 = 0; l122 < 2; l122 = l122 + 1) {
			iRec112[l122] = 0;
		}
		for (int l123 = 0; l123 < 2; l123 = l123 + 1) {
			fVec27[l123] = 0.0f;
		}
		for (int l124 = 0; l124 < 8192; l124 = l124 + 1) {
			fVec28[l124] = 0.0f;
		}
		for (int l125 = 0; l125 < 2; l125 = l125 + 1) {
			fRec117[l125] = 0.0f;
		}
		for (int l126 = 0; l126 < 2; l126 = l126 + 1) {
			fRec118[l126] = 0.0f;
		}
		for (int l127 = 0; l127 < 2; l127 = l127 + 1) {
			fRec116[l127] = 0.0f;
		}
		for (int l128 = 0; l128 < 2; l128 = l128 + 1) {
			fRec113[l128] = 0.0f;
		}
		for (int l129 = 0; l129 < 2; l129 = l129 + 1) {
			fRec114[l129] = 0.0f;
		}
		for (int l130 = 0; l130 < 2; l130 = l130 + 1) {
			iRec119[l130] = 0;
		}
		for (int l131 = 0; l131 < 2; l131 = l131 + 1) {
			iRec120[l131] = 0;
		}
		for (int l132 = 0; l132 < 2; l132 = l132 + 1) {
			fVec29[l132] = 0.0f;
		}
		for (int l133 = 0; l133 < 8192; l133 = l133 + 1) {
			fVec30[l133] = 0.0f;
		}
		for (int l134 = 0; l134 < 2; l134 = l134 + 1) {
			fRec125[l134] = 0.0f;
		}
		for (int l135 = 0; l135 < 2; l135 = l135 + 1) {
			fRec126[l135] = 0.0f;
		}
		for (int l136 = 0; l136 < 2; l136 = l136 + 1) {
			fRec124[l136] = 0.0f;
		}
		for (int l137 = 0; l137 < 2; l137 = l137 + 1) {
			fRec121[l137] = 0.0f;
		}
		for (int l138 = 0; l138 < 2; l138 = l138 + 1) {
			fRec122[l138] = 0.0f;
		}
		for (int l139 = 0; l139 < 2; l139 = l139 + 1) {
			iRec127[l139] = 0;
		}
		for (int l140 = 0; l140 < 2; l140 = l140 + 1) {
			iRec128[l140] = 0;
		}
		for (int l141 = 0; l141 < 2; l141 = l141 + 1) {
			fVec31[l141] = 0.0f;
		}
		for (int l142 = 0; l142 < 8192; l142 = l142 + 1) {
			fVec32[l142] = 0.0f;
		}
		for (int l143 = 0; l143 < 2; l143 = l143 + 1) {
			fRec133[l143] = 0.0f;
		}
		for (int l144 = 0; l144 < 2; l144 = l144 + 1) {
			fRec134[l144] = 0.0f;
		}
		for (int l145 = 0; l145 < 2; l145 = l145 + 1) {
			fRec132[l145] = 0.0f;
		}
		for (int l146 = 0; l146 < 2; l146 = l146 + 1) {
			fRec129[l146] = 0.0f;
		}
		for (int l147 = 0; l147 < 2; l147 = l147 + 1) {
			fRec130[l147] = 0.0f;
		}
		for (int l148 = 0; l148 < 2; l148 = l148 + 1) {
			iRec135[l148] = 0;
		}
		for (int l149 = 0; l149 < 2; l149 = l149 + 1) {
			iRec136[l149] = 0;
		}
		for (int l150 = 0; l150 < 2; l150 = l150 + 1) {
			fVec33[l150] = 0.0f;
		}
		for (int l151 = 0; l151 < 8192; l151 = l151 + 1) {
			fVec34[l151] = 0.0f;
		}
		for (int l152 = 0; l152 < 2; l152 = l152 + 1) {
			fVec35[l152] = 0.0f;
		}
		for (int l153 = 0; l153 < 2; l153 = l153 + 1) {
			fRec72[l153] = 0.0f;
		}
		for (int l154 = 0; l154 < 2; l154 = l154 + 1) {
			fRec70[l154] = 0.0f;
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
	virtual Fx_swarm* clone() {
		return new Fx_swarm();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Disagree", &fHslider2, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0006f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Restless", &fHslider1, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0138f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider4, FAUSTFLOAT(3.5e+03f), FAUSTFLOAT(4e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.6f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.03f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00497f));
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
		float fSlow4 = float(fHslider1);
		float fSlow5 = fSlow4 + 2.17f;
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow5, 1.5676547f)));
		float fSlow7 = fSlow6 + 1.4142135f;
		float fSlow8 = fConst4 * fSlow5;
		float fSlow9 = std::cos(fSlow8);
		float fSlow10 = std::sin(fSlow8);
		float fSlow11 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 * fSlow7 + 1.0f));
		float fSlow12 = 2.0f * fSlow11;
		float fSlow13 = 2.0f * fSlow6;
		float fSlow14 = float(fHslider2);
		float fSlow15 = float(fHslider3);
		float fSlow16 = fSlow4 + 1.86f;
		float fSlow17 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow16, 1.5676547f)));
		float fSlow18 = fSlow17 + 1.4142135f;
		float fSlow19 = fConst4 * fSlow16;
		float fSlow20 = std::cos(fSlow19);
		float fSlow21 = std::sin(fSlow19);
		float fSlow22 = fSlow17 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow17 * fSlow18 + 1.0f));
		float fSlow23 = 2.0f * fSlow22;
		float fSlow24 = 2.0f * fSlow17;
		float fSlow25 = fSlow4 + 1.55f;
		float fSlow26 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow25, 1.5676547f)));
		float fSlow27 = fSlow26 + 1.4142135f;
		float fSlow28 = fConst4 * fSlow25;
		float fSlow29 = std::cos(fSlow28);
		float fSlow30 = std::sin(fSlow28);
		float fSlow31 = fSlow26 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow26 * fSlow27 + 1.0f));
		float fSlow32 = 2.0f * fSlow31;
		float fSlow33 = 2.0f * fSlow26;
		float fSlow34 = fSlow4 + 1.24f;
		float fSlow35 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow34, 1.5676547f)));
		float fSlow36 = fSlow35 + 1.4142135f;
		float fSlow37 = fConst4 * fSlow34;
		float fSlow38 = std::cos(fSlow37);
		float fSlow39 = std::sin(fSlow37);
		float fSlow40 = fSlow35 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow35 * fSlow36 + 1.0f));
		float fSlow41 = 2.0f * fSlow40;
		float fSlow42 = 2.0f * fSlow35;
		float fSlow43 = fSlow4 + 0.93f;
		float fSlow44 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow43, 1.5676547f)));
		float fSlow45 = fSlow44 + 1.4142135f;
		float fSlow46 = fConst4 * fSlow43;
		float fSlow47 = std::cos(fSlow46);
		float fSlow48 = std::sin(fSlow46);
		float fSlow49 = fSlow44 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow44 * fSlow45 + 1.0f));
		float fSlow50 = 2.0f * fSlow49;
		float fSlow51 = 2.0f * fSlow44;
		float fSlow52 = fSlow4 + 0.62f;
		float fSlow53 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow52, 1.5676547f)));
		float fSlow54 = fSlow53 + 1.4142135f;
		float fSlow55 = fConst4 * fSlow52;
		float fSlow56 = std::cos(fSlow55);
		float fSlow57 = std::sin(fSlow55);
		float fSlow58 = fSlow53 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow53 * fSlow54 + 1.0f));
		float fSlow59 = 2.0f * fSlow58;
		float fSlow60 = 2.0f * fSlow53;
		float fSlow61 = fSlow4 + 0.31f;
		float fSlow62 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow61, 1.5676547f)));
		float fSlow63 = fSlow62 + 1.4142135f;
		float fSlow64 = fConst4 * fSlow61;
		float fSlow65 = std::cos(fSlow64);
		float fSlow66 = std::sin(fSlow64);
		float fSlow67 = fSlow62 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow62 * fSlow63 + 1.0f));
		float fSlow68 = 2.0f * fSlow67;
		float fSlow69 = 2.0f * fSlow62;
		float fSlow70 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow4, 1.5676547f)));
		float fSlow71 = fSlow70 + 1.4142135f;
		float fSlow72 = fConst4 * fSlow4;
		float fSlow73 = std::cos(fSlow72);
		float fSlow74 = std::sin(fSlow72);
		float fSlow75 = fSlow70 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow70 * fSlow71 + 1.0f));
		float fSlow76 = 2.0f * fSlow75;
		float fSlow77 = 2.0f * fSlow70;
		float fSlow78 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * float(fHslider4), 1.5676547f)));
		float fSlow79 = fSlow78 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow78 + 1.0f));
		float fSlow80 = 2.0f * fSlow79;
		float fSlow81 = 0.2f * float(fHslider5);
		float fSlow82 = fSlow4 + 2.34f;
		float fSlow83 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow82, 1.5676547f)));
		float fSlow84 = fSlow83 + 1.4142135f;
		float fSlow85 = fConst4 * fSlow82;
		float fSlow86 = std::cos(fSlow85);
		float fSlow87 = std::sin(fSlow85);
		float fSlow88 = fSlow83 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow83 * fSlow84 + 1.0f));
		float fSlow89 = 2.0f * fSlow88;
		float fSlow90 = 2.0f * fSlow83;
		float fSlow91 = fSlow4 + 2.03f;
		float fSlow92 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow91, 1.5676547f)));
		float fSlow93 = fSlow92 + 1.4142135f;
		float fSlow94 = fConst4 * fSlow91;
		float fSlow95 = std::cos(fSlow94);
		float fSlow96 = std::sin(fSlow94);
		float fSlow97 = fSlow92 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow92 * fSlow93 + 1.0f));
		float fSlow98 = 2.0f * fSlow97;
		float fSlow99 = 2.0f * fSlow92;
		float fSlow100 = fSlow4 + 1.72f;
		float fSlow101 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow100, 1.5676547f)));
		float fSlow102 = fSlow101 + 1.4142135f;
		float fSlow103 = fConst4 * fSlow100;
		float fSlow104 = std::cos(fSlow103);
		float fSlow105 = std::sin(fSlow103);
		float fSlow106 = fSlow101 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow101 * fSlow102 + 1.0f));
		float fSlow107 = 2.0f * fSlow106;
		float fSlow108 = 2.0f * fSlow101;
		float fSlow109 = fSlow4 + 1.41f;
		float fSlow110 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow109, 1.5676547f)));
		float fSlow111 = fSlow110 + 1.4142135f;
		float fSlow112 = fConst4 * fSlow109;
		float fSlow113 = std::cos(fSlow112);
		float fSlow114 = std::sin(fSlow112);
		float fSlow115 = fSlow110 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow110 * fSlow111 + 1.0f));
		float fSlow116 = 2.0f * fSlow115;
		float fSlow117 = 2.0f * fSlow110;
		float fSlow118 = fSlow4 + 1.1f;
		float fSlow119 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow118, 1.5676547f)));
		float fSlow120 = fSlow119 + 1.4142135f;
		float fSlow121 = fConst4 * fSlow118;
		float fSlow122 = std::cos(fSlow121);
		float fSlow123 = std::sin(fSlow121);
		float fSlow124 = fSlow119 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow119 * fSlow120 + 1.0f));
		float fSlow125 = 2.0f * fSlow124;
		float fSlow126 = 2.0f * fSlow119;
		float fSlow127 = fSlow4 + 0.79f;
		float fSlow128 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow127, 1.5676547f)));
		float fSlow129 = fSlow128 + 1.4142135f;
		float fSlow130 = fConst4 * fSlow127;
		float fSlow131 = std::cos(fSlow130);
		float fSlow132 = std::sin(fSlow130);
		float fSlow133 = fSlow128 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow128 * fSlow129 + 1.0f));
		float fSlow134 = 2.0f * fSlow133;
		float fSlow135 = 2.0f * fSlow128;
		float fSlow136 = fSlow4 + 0.48f;
		float fSlow137 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow136, 1.5676547f)));
		float fSlow138 = fSlow137 + 1.4142135f;
		float fSlow139 = fConst4 * fSlow136;
		float fSlow140 = std::cos(fSlow139);
		float fSlow141 = std::sin(fSlow139);
		float fSlow142 = fSlow137 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow137 * fSlow138 + 1.0f));
		float fSlow143 = 2.0f * fSlow142;
		float fSlow144 = 2.0f * fSlow137;
		float fSlow145 = fSlow4 + 0.17f;
		float fSlow146 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow145, 1.5676547f)));
		float fSlow147 = fSlow146 + 1.4142135f;
		float fSlow148 = fConst4 * fSlow145;
		float fSlow149 = std::cos(fSlow148);
		float fSlow150 = std::sin(fSlow148);
		float fSlow151 = fSlow146 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow146 * fSlow147 + 1.0f));
		float fSlow152 = 2.0f * fSlow151;
		float fSlow153 = 2.0f * fSlow146;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0])));
			fRec9[0] = fSlow10 * fRec10[1] + fSlow9 * fRec9[1];
			int iTemp1 = 1 - iVec0[1];
			float fTemp2 = float(iTemp1);
			fRec10[0] = fTemp2 + fSlow9 * fRec10[1] - fSlow10 * fRec9[1];
			iRec11[0] = 1103515245 * iRec11[1] + 12345;
			float fTemp3 = 4.656613e-10f * float(iRec11[0]);
			fRec8[0] = (((fRec9[1] <= 0.0f) & (fRec9[0] > 0.0f)) ? fTemp3 : fRec8[1]);
			float fTemp4 = fRec8[0] - (fSlow7 * fRec5[1] + fRec6[1]);
			fRec5[0] = fRec5[1] + fSlow12 * fTemp4;
			float fTemp5 = fRec5[1] + fSlow11 * fTemp4;
			fRec6[0] = fRec6[1] + fSlow13 * fTemp5;
			float fRec7 = fRec6[1] + fSlow6 * fTemp5;
			float fTemp6 = std::max<float>(fSlow15 * (fSlow14 * fRec7 + 1.0f), 23.44895f);
			float fTemp7 = std::max<float>(2e+01f, std::fabs(fTemp6));
			float fTemp8 = fConst5 * fTemp7;
			float fTemp9 = 1.0737418e+09f * (fTemp8 - std::rint(fTemp8));
			float fTemp10 = std::floor(fTemp9);
			int iTemp11 = iRec13[1] + int(16777216.0f * (fTemp9 - fTemp10));
			iRec12[0] = ((iTemp1) ? 0 : (iRec12[1] + int(fTemp10) + (iTemp11 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp1) ? 0 : iTemp11 & 16777215);
			float fTemp12 = Fx_swarm_faustpower2_f(1.1920929e-07f * float(iRec12[0] >> 6) + -1.0f);
			fVec2[0] = fTemp12;
			float fTemp13 = float(iVec0[1]);
			float fTemp14 = fTemp13 * (fTemp12 - fVec2[1]) / fTemp7;
			fVec3[IOTA0 & 8191] = fTemp14;
			float fTemp15 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fTemp6));
			int iTemp16 = int(fTemp15);
			float fTemp17 = std::floor(fTemp15);
			fRec18[0] = fSlow21 * fRec19[1] + fSlow20 * fRec18[1];
			fRec19[0] = fTemp2 + fSlow20 * fRec19[1] - fSlow21 * fRec18[1];
			fRec17[0] = (((fRec18[1] <= 0.0f) & (fRec18[0] > 0.0f)) ? fTemp3 : fRec17[1]);
			float fTemp18 = fRec17[0] - (fSlow18 * fRec14[1] + fRec15[1]);
			fRec14[0] = fRec14[1] + fSlow23 * fTemp18;
			float fTemp19 = fRec14[1] + fSlow22 * fTemp18;
			fRec15[0] = fRec15[1] + fSlow24 * fTemp19;
			float fRec16 = fRec15[1] + fSlow17 * fTemp19;
			float fTemp20 = std::max<float>(fSlow15 * (fSlow14 * fRec16 + 1.0f), 23.44895f);
			float fTemp21 = std::max<float>(2e+01f, std::fabs(fTemp20));
			float fTemp22 = fConst5 * fTemp21;
			float fTemp23 = 1.0737418e+09f * (fTemp22 - std::rint(fTemp22));
			float fTemp24 = std::floor(fTemp23);
			int iTemp25 = iRec21[1] + int(16777216.0f * (fTemp23 - fTemp24));
			iRec20[0] = ((iTemp1) ? 0 : (iRec20[1] + int(fTemp24) + (iTemp25 >> 24)) & 1073741823);
			iRec21[0] = ((iTemp1) ? 0 : iTemp25 & 16777215);
			float fTemp26 = Fx_swarm_faustpower2_f(1.1920929e-07f * float(iRec20[0] >> 6) + -1.0f);
			fVec4[0] = fTemp26;
			float fTemp27 = fTemp13 * (fTemp26 - fVec4[1]) / fTemp21;
			fVec5[IOTA0 & 8191] = fTemp27;
			float fTemp28 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fTemp20));
			int iTemp29 = int(fTemp28);
			float fTemp30 = std::floor(fTemp28);
			fRec26[0] = fSlow30 * fRec27[1] + fSlow29 * fRec26[1];
			fRec27[0] = fTemp2 + fSlow29 * fRec27[1] - fSlow30 * fRec26[1];
			fRec25[0] = (((fRec26[1] <= 0.0f) & (fRec26[0] > 0.0f)) ? fTemp3 : fRec25[1]);
			float fTemp31 = fRec25[0] - (fSlow27 * fRec22[1] + fRec23[1]);
			fRec22[0] = fRec22[1] + fSlow32 * fTemp31;
			float fTemp32 = fRec22[1] + fSlow31 * fTemp31;
			fRec23[0] = fRec23[1] + fSlow33 * fTemp32;
			float fRec24 = fRec23[1] + fSlow26 * fTemp32;
			float fTemp33 = std::max<float>(fSlow15 * (fSlow14 * fRec24 + 1.0f), 23.44895f);
			float fTemp34 = std::max<float>(2e+01f, std::fabs(fTemp33));
			float fTemp35 = fConst5 * fTemp34;
			float fTemp36 = 1.0737418e+09f * (fTemp35 - std::rint(fTemp35));
			float fTemp37 = std::floor(fTemp36);
			int iTemp38 = iRec29[1] + int(16777216.0f * (fTemp36 - fTemp37));
			iRec28[0] = ((iTemp1) ? 0 : (iRec28[1] + int(fTemp37) + (iTemp38 >> 24)) & 1073741823);
			iRec29[0] = ((iTemp1) ? 0 : iTemp38 & 16777215);
			float fTemp39 = Fx_swarm_faustpower2_f(1.1920929e-07f * float(iRec28[0] >> 6) + -1.0f);
			fVec6[0] = fTemp39;
			float fTemp40 = fTemp13 * (fTemp39 - fVec6[1]) / fTemp34;
			fVec7[IOTA0 & 8191] = fTemp40;
			float fTemp41 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fTemp33));
			int iTemp42 = int(fTemp41);
			float fTemp43 = std::floor(fTemp41);
			fRec34[0] = fSlow39 * fRec35[1] + fSlow38 * fRec34[1];
			fRec35[0] = fTemp2 + fSlow38 * fRec35[1] - fSlow39 * fRec34[1];
			fRec33[0] = (((fRec34[1] <= 0.0f) & (fRec34[0] > 0.0f)) ? fTemp3 : fRec33[1]);
			float fTemp44 = fRec33[0] - (fSlow36 * fRec30[1] + fRec31[1]);
			fRec30[0] = fRec30[1] + fSlow41 * fTemp44;
			float fTemp45 = fRec30[1] + fSlow40 * fTemp44;
			fRec31[0] = fRec31[1] + fSlow42 * fTemp45;
			float fRec32 = fRec31[1] + fSlow35 * fTemp45;
			float fTemp46 = std::max<float>(fSlow15 * (fSlow14 * fRec32 + 1.0f), 23.44895f);
			float fTemp47 = std::max<float>(2e+01f, std::fabs(fTemp46));
			float fTemp48 = fConst5 * fTemp47;
			float fTemp49 = 1.0737418e+09f * (fTemp48 - std::rint(fTemp48));
			float fTemp50 = std::floor(fTemp49);
			int iTemp51 = iRec37[1] + int(16777216.0f * (fTemp49 - fTemp50));
			iRec36[0] = ((iTemp1) ? 0 : (iRec36[1] + int(fTemp50) + (iTemp51 >> 24)) & 1073741823);
			iRec37[0] = ((iTemp1) ? 0 : iTemp51 & 16777215);
			float fTemp52 = Fx_swarm_faustpower2_f(1.1920929e-07f * float(iRec36[0] >> 6) + -1.0f);
			fVec8[0] = fTemp52;
			float fTemp53 = fTemp13 * (fTemp52 - fVec8[1]) / fTemp47;
			fVec9[IOTA0 & 8191] = fTemp53;
			float fTemp54 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fTemp46));
			int iTemp55 = int(fTemp54);
			float fTemp56 = std::floor(fTemp54);
			fRec42[0] = fSlow48 * fRec43[1] + fSlow47 * fRec42[1];
			fRec43[0] = fTemp2 + fSlow47 * fRec43[1] - fSlow48 * fRec42[1];
			fRec41[0] = (((fRec42[1] <= 0.0f) & (fRec42[0] > 0.0f)) ? fTemp3 : fRec41[1]);
			float fTemp57 = fRec41[0] - (fSlow45 * fRec38[1] + fRec39[1]);
			fRec38[0] = fRec38[1] + fSlow50 * fTemp57;
			float fTemp58 = fRec38[1] + fSlow49 * fTemp57;
			fRec39[0] = fRec39[1] + fSlow51 * fTemp58;
			float fRec40 = fRec39[1] + fSlow44 * fTemp58;
			float fTemp59 = std::max<float>(fSlow15 * (fSlow14 * fRec40 + 1.0f), 23.44895f);
			float fTemp60 = std::max<float>(2e+01f, std::fabs(fTemp59));
			float fTemp61 = fConst5 * fTemp60;
			float fTemp62 = 1.0737418e+09f * (fTemp61 - std::rint(fTemp61));
			float fTemp63 = std::floor(fTemp62);
			int iTemp64 = iRec45[1] + int(16777216.0f * (fTemp62 - fTemp63));
			iRec44[0] = ((iTemp1) ? 0 : (iRec44[1] + int(fTemp63) + (iTemp64 >> 24)) & 1073741823);
			iRec45[0] = ((iTemp1) ? 0 : iTemp64 & 16777215);
			float fTemp65 = Fx_swarm_faustpower2_f(1.1920929e-07f * float(iRec44[0] >> 6) + -1.0f);
			fVec10[0] = fTemp65;
			float fTemp66 = fTemp13 * (fTemp65 - fVec10[1]) / fTemp60;
			fVec11[IOTA0 & 8191] = fTemp66;
			float fTemp67 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fTemp59));
			int iTemp68 = int(fTemp67);
			float fTemp69 = std::floor(fTemp67);
			fRec50[0] = fSlow57 * fRec51[1] + fSlow56 * fRec50[1];
			fRec51[0] = fTemp2 + fSlow56 * fRec51[1] - fSlow57 * fRec50[1];
			fRec49[0] = (((fRec50[1] <= 0.0f) & (fRec50[0] > 0.0f)) ? fTemp3 : fRec49[1]);
			float fTemp70 = fRec49[0] - (fSlow54 * fRec46[1] + fRec47[1]);
			fRec46[0] = fRec46[1] + fSlow59 * fTemp70;
			float fTemp71 = fRec46[1] + fSlow58 * fTemp70;
			fRec47[0] = fRec47[1] + fSlow60 * fTemp71;
			float fRec48 = fRec47[1] + fSlow53 * fTemp71;
			float fTemp72 = std::max<float>(fSlow15 * (fSlow14 * fRec48 + 1.0f), 23.44895f);
			float fTemp73 = std::max<float>(2e+01f, std::fabs(fTemp72));
			float fTemp74 = fConst5 * fTemp73;
			float fTemp75 = 1.0737418e+09f * (fTemp74 - std::rint(fTemp74));
			float fTemp76 = std::floor(fTemp75);
			int iTemp77 = iRec53[1] + int(16777216.0f * (fTemp75 - fTemp76));
			iRec52[0] = ((iTemp1) ? 0 : (iRec52[1] + int(fTemp76) + (iTemp77 >> 24)) & 1073741823);
			iRec53[0] = ((iTemp1) ? 0 : iTemp77 & 16777215);
			float fTemp78 = Fx_swarm_faustpower2_f(1.1920929e-07f * float(iRec52[0] >> 6) + -1.0f);
			fVec12[0] = fTemp78;
			float fTemp79 = fTemp13 * (fTemp78 - fVec12[1]) / fTemp73;
			fVec13[IOTA0 & 8191] = fTemp79;
			float fTemp80 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fTemp72));
			int iTemp81 = int(fTemp80);
			float fTemp82 = std::floor(fTemp80);
			fRec58[0] = fSlow66 * fRec59[1] + fSlow65 * fRec58[1];
			fRec59[0] = fTemp2 + fSlow65 * fRec59[1] - fSlow66 * fRec58[1];
			fRec57[0] = (((fRec58[1] <= 0.0f) & (fRec58[0] > 0.0f)) ? fTemp3 : fRec57[1]);
			float fTemp83 = fRec57[0] - (fSlow63 * fRec54[1] + fRec55[1]);
			fRec54[0] = fRec54[1] + fSlow68 * fTemp83;
			float fTemp84 = fRec54[1] + fSlow67 * fTemp83;
			fRec55[0] = fRec55[1] + fSlow69 * fTemp84;
			float fRec56 = fRec55[1] + fSlow62 * fTemp84;
			float fTemp85 = std::max<float>(fSlow15 * (fSlow14 * fRec56 + 1.0f), 23.44895f);
			float fTemp86 = std::max<float>(2e+01f, std::fabs(fTemp85));
			float fTemp87 = fConst5 * fTemp86;
			float fTemp88 = 1.0737418e+09f * (fTemp87 - std::rint(fTemp87));
			float fTemp89 = std::floor(fTemp88);
			int iTemp90 = iRec61[1] + int(16777216.0f * (fTemp88 - fTemp89));
			iRec60[0] = ((iTemp1) ? 0 : (iRec60[1] + int(fTemp89) + (iTemp90 >> 24)) & 1073741823);
			iRec61[0] = ((iTemp1) ? 0 : iTemp90 & 16777215);
			float fTemp91 = Fx_swarm_faustpower2_f(1.1920929e-07f * float(iRec60[0] >> 6) + -1.0f);
			fVec14[0] = fTemp91;
			float fTemp92 = fTemp13 * (fTemp91 - fVec14[1]) / fTemp86;
			fVec15[IOTA0 & 8191] = fTemp92;
			float fTemp93 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fTemp85));
			int iTemp94 = int(fTemp93);
			float fTemp95 = std::floor(fTemp93);
			fRec66[0] = fSlow74 * fRec67[1] + fSlow73 * fRec66[1];
			fRec67[0] = fTemp2 + fSlow73 * fRec67[1] - fSlow74 * fRec66[1];
			fRec65[0] = (((fRec66[1] <= 0.0f) & (fRec66[0] > 0.0f)) ? fTemp3 : fRec65[1]);
			float fTemp96 = fRec65[0] - (fSlow71 * fRec62[1] + fRec63[1]);
			fRec62[0] = fRec62[1] + fSlow76 * fTemp96;
			float fTemp97 = fRec62[1] + fSlow75 * fTemp96;
			fRec63[0] = fRec63[1] + fSlow77 * fTemp97;
			float fRec64 = fRec63[1] + fSlow70 * fTemp97;
			float fTemp98 = std::max<float>(fSlow15 * (fSlow14 * fRec64 + 1.0f), 23.44895f);
			float fTemp99 = std::max<float>(2e+01f, std::fabs(fTemp98));
			float fTemp100 = fConst5 * fTemp99;
			float fTemp101 = 1.0737418e+09f * (fTemp100 - std::rint(fTemp100));
			float fTemp102 = std::floor(fTemp101);
			int iTemp103 = iRec69[1] + int(16777216.0f * (fTemp101 - fTemp102));
			iRec68[0] = ((iTemp1) ? 0 : (iRec68[1] + int(fTemp102) + (iTemp103 >> 24)) & 1073741823);
			iRec69[0] = ((iTemp1) ? 0 : iTemp103 & 16777215);
			float fTemp104 = Fx_swarm_faustpower2_f(1.1920929e-07f * float(iRec68[0] >> 6) + -1.0f);
			fVec16[0] = fTemp104;
			float fTemp105 = fTemp13 * (fTemp104 - fVec16[1]) / fTemp99;
			fVec17[IOTA0 & 8191] = fTemp105;
			float fTemp106 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fTemp98));
			int iTemp107 = int(fTemp106);
			float fTemp108 = std::floor(fTemp106);
			float fTemp109 = fTemp105 - fVec17[(IOTA0 - iTemp107) & 8191] * (fTemp108 + (1.0f - fTemp106)) - (fTemp106 - fTemp108) * fVec17[(IOTA0 - (iTemp107 + 1)) & 8191] + (fTemp92 - fVec15[(IOTA0 - iTemp94) & 8191] * (fTemp95 + (1.0f - fTemp93)) - (fTemp93 - fTemp95) * fVec15[(IOTA0 - (iTemp94 + 1)) & 8191]) + (fTemp79 - fVec13[(IOTA0 - iTemp81) & 8191] * (fTemp82 + (1.0f - fTemp80)) - (fTemp80 - fTemp82) * fVec13[(IOTA0 - (iTemp81 + 1)) & 8191]) + (fTemp66 - fVec11[(IOTA0 - iTemp68) & 8191] * (fTemp69 + (1.0f - fTemp67)) - (fTemp67 - fTemp69) * fVec11[(IOTA0 - (iTemp68 + 1)) & 8191]) + (fTemp53 - fVec9[(IOTA0 - iTemp55) & 8191] * (fTemp56 + (1.0f - fTemp54)) - (fTemp54 - fTemp56) * fVec9[(IOTA0 - (iTemp55 + 1)) & 8191]) + (fTemp40 - fVec7[(IOTA0 - iTemp42) & 8191] * (fTemp43 + (1.0f - fTemp41)) - (fTemp41 - fTemp43) * fVec7[(IOTA0 - (iTemp42 + 1)) & 8191]) + (fTemp27 - fVec5[(IOTA0 - iTemp29) & 8191] * (fTemp30 + (1.0f - fTemp28)) - (fTemp28 - fTemp30) * fVec5[(IOTA0 - (iTemp29 + 1)) & 8191]) + (fTemp14 - fVec3[(IOTA0 - iTemp16) & 8191] * (fTemp17 + (1.0f - fTemp15)) - (fTemp15 - fTemp17) * fVec3[(IOTA0 - (iTemp16 + 1)) & 8191]);
			fVec18[0] = fTemp109;
			fRec4[0] = fConst7 * fRec4[1] + fConst1 * (fTemp109 - fVec18[1]);
			float fTemp110 = fRec4[0] - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow80 * fTemp110;
			float fRec3 = fRec2[1] + fSlow79 * fTemp110;
			output0[i0] = FAUSTFLOAT(fSlow81 * fRec3 * fTemp0);
			fRec77[0] = fSlow87 * fRec78[1] + fSlow86 * fRec77[1];
			fRec78[0] = fTemp2 + fSlow86 * fRec78[1] - fSlow87 * fRec77[1];
			fRec76[0] = (((fRec77[1] <= 0.0f) & (fRec77[0] > 0.0f)) ? fTemp3 : fRec76[1]);
			float fTemp111 = fRec76[0] - (fSlow84 * fRec73[1] + fRec74[1]);
			fRec73[0] = fRec73[1] + fSlow89 * fTemp111;
			float fTemp112 = fRec73[1] + fSlow88 * fTemp111;
			fRec74[0] = fRec74[1] + fSlow90 * fTemp112;
			float fRec75 = fRec74[1] + fSlow83 * fTemp112;
			float fTemp113 = std::max<float>(fSlow15 * (fSlow14 * fRec75 + 1.0f), 23.44895f);
			float fTemp114 = std::max<float>(2e+01f, std::fabs(fTemp113));
			float fTemp115 = fConst5 * fTemp114;
			float fTemp116 = 1.0737418e+09f * (fTemp115 - std::rint(fTemp115));
			float fTemp117 = std::floor(fTemp116);
			int iTemp118 = iRec80[1] + int(16777216.0f * (fTemp116 - fTemp117));
			iRec79[0] = ((iTemp1) ? 0 : (iRec79[1] + int(fTemp117) + (iTemp118 >> 24)) & 1073741823);
			iRec80[0] = ((iTemp1) ? 0 : iTemp118 & 16777215);
			float fTemp119 = Fx_swarm_faustpower2_f(1.1920929e-07f * float(iRec79[0] >> 6) + -1.0f);
			fVec19[0] = fTemp119;
			float fTemp120 = fTemp13 * (fTemp119 - fVec19[1]) / fTemp114;
			fVec20[IOTA0 & 8191] = fTemp120;
			float fTemp121 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fTemp113));
			int iTemp122 = int(fTemp121);
			float fTemp123 = std::floor(fTemp121);
			fRec85[0] = fSlow96 * fRec86[1] + fSlow95 * fRec85[1];
			fRec86[0] = fTemp2 + fSlow95 * fRec86[1] - fSlow96 * fRec85[1];
			fRec84[0] = (((fRec85[1] <= 0.0f) & (fRec85[0] > 0.0f)) ? fTemp3 : fRec84[1]);
			float fTemp124 = fRec84[0] - (fSlow93 * fRec81[1] + fRec82[1]);
			fRec81[0] = fRec81[1] + fSlow98 * fTemp124;
			float fTemp125 = fRec81[1] + fSlow97 * fTemp124;
			fRec82[0] = fRec82[1] + fSlow99 * fTemp125;
			float fRec83 = fRec82[1] + fSlow92 * fTemp125;
			float fTemp126 = std::max<float>(fSlow15 * (fSlow14 * fRec83 + 1.0f), 23.44895f);
			float fTemp127 = std::max<float>(2e+01f, std::fabs(fTemp126));
			float fTemp128 = fConst5 * fTemp127;
			float fTemp129 = 1.0737418e+09f * (fTemp128 - std::rint(fTemp128));
			float fTemp130 = std::floor(fTemp129);
			int iTemp131 = iRec88[1] + int(16777216.0f * (fTemp129 - fTemp130));
			iRec87[0] = ((iTemp1) ? 0 : (iRec87[1] + int(fTemp130) + (iTemp131 >> 24)) & 1073741823);
			iRec88[0] = ((iTemp1) ? 0 : iTemp131 & 16777215);
			float fTemp132 = Fx_swarm_faustpower2_f(1.1920929e-07f * float(iRec87[0] >> 6) + -1.0f);
			fVec21[0] = fTemp132;
			float fTemp133 = fTemp13 * (fTemp132 - fVec21[1]) / fTemp127;
			fVec22[IOTA0 & 8191] = fTemp133;
			float fTemp134 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fTemp126));
			int iTemp135 = int(fTemp134);
			float fTemp136 = std::floor(fTemp134);
			fRec93[0] = fSlow105 * fRec94[1] + fSlow104 * fRec93[1];
			fRec94[0] = fTemp2 + fSlow104 * fRec94[1] - fSlow105 * fRec93[1];
			fRec92[0] = (((fRec93[1] <= 0.0f) & (fRec93[0] > 0.0f)) ? fTemp3 : fRec92[1]);
			float fTemp137 = fRec92[0] - (fSlow102 * fRec89[1] + fRec90[1]);
			fRec89[0] = fRec89[1] + fSlow107 * fTemp137;
			float fTemp138 = fRec89[1] + fSlow106 * fTemp137;
			fRec90[0] = fRec90[1] + fSlow108 * fTemp138;
			float fRec91 = fRec90[1] + fSlow101 * fTemp138;
			float fTemp139 = std::max<float>(fSlow15 * (fSlow14 * fRec91 + 1.0f), 23.44895f);
			float fTemp140 = std::max<float>(2e+01f, std::fabs(fTemp139));
			float fTemp141 = fConst5 * fTemp140;
			float fTemp142 = 1.0737418e+09f * (fTemp141 - std::rint(fTemp141));
			float fTemp143 = std::floor(fTemp142);
			int iTemp144 = iRec96[1] + int(16777216.0f * (fTemp142 - fTemp143));
			iRec95[0] = ((iTemp1) ? 0 : (iRec95[1] + int(fTemp143) + (iTemp144 >> 24)) & 1073741823);
			iRec96[0] = ((iTemp1) ? 0 : iTemp144 & 16777215);
			float fTemp145 = Fx_swarm_faustpower2_f(1.1920929e-07f * float(iRec95[0] >> 6) + -1.0f);
			fVec23[0] = fTemp145;
			float fTemp146 = fTemp13 * (fTemp145 - fVec23[1]) / fTemp140;
			fVec24[IOTA0 & 8191] = fTemp146;
			float fTemp147 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fTemp139));
			int iTemp148 = int(fTemp147);
			float fTemp149 = std::floor(fTemp147);
			fRec101[0] = fSlow114 * fRec102[1] + fSlow113 * fRec101[1];
			fRec102[0] = fTemp2 + fSlow113 * fRec102[1] - fSlow114 * fRec101[1];
			fRec100[0] = (((fRec101[1] <= 0.0f) & (fRec101[0] > 0.0f)) ? fTemp3 : fRec100[1]);
			float fTemp150 = fRec100[0] - (fSlow111 * fRec97[1] + fRec98[1]);
			fRec97[0] = fRec97[1] + fSlow116 * fTemp150;
			float fTemp151 = fRec97[1] + fSlow115 * fTemp150;
			fRec98[0] = fRec98[1] + fSlow117 * fTemp151;
			float fRec99 = fRec98[1] + fSlow110 * fTemp151;
			float fTemp152 = std::max<float>(fSlow15 * (fSlow14 * fRec99 + 1.0f), 23.44895f);
			float fTemp153 = std::max<float>(2e+01f, std::fabs(fTemp152));
			float fTemp154 = fConst5 * fTemp153;
			float fTemp155 = 1.0737418e+09f * (fTemp154 - std::rint(fTemp154));
			float fTemp156 = std::floor(fTemp155);
			int iTemp157 = iRec104[1] + int(16777216.0f * (fTemp155 - fTemp156));
			iRec103[0] = ((iTemp1) ? 0 : (iRec103[1] + int(fTemp156) + (iTemp157 >> 24)) & 1073741823);
			iRec104[0] = ((iTemp1) ? 0 : iTemp157 & 16777215);
			float fTemp158 = Fx_swarm_faustpower2_f(1.1920929e-07f * float(iRec103[0] >> 6) + -1.0f);
			fVec25[0] = fTemp158;
			float fTemp159 = fTemp13 * (fTemp158 - fVec25[1]) / fTemp153;
			fVec26[IOTA0 & 8191] = fTemp159;
			float fTemp160 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fTemp152));
			int iTemp161 = int(fTemp160);
			float fTemp162 = std::floor(fTemp160);
			fRec109[0] = fSlow123 * fRec110[1] + fSlow122 * fRec109[1];
			fRec110[0] = fTemp2 + fSlow122 * fRec110[1] - fSlow123 * fRec109[1];
			fRec108[0] = (((fRec109[1] <= 0.0f) & (fRec109[0] > 0.0f)) ? fTemp3 : fRec108[1]);
			float fTemp163 = fRec108[0] - (fSlow120 * fRec105[1] + fRec106[1]);
			fRec105[0] = fRec105[1] + fSlow125 * fTemp163;
			float fTemp164 = fRec105[1] + fSlow124 * fTemp163;
			fRec106[0] = fRec106[1] + fSlow126 * fTemp164;
			float fRec107 = fRec106[1] + fSlow119 * fTemp164;
			float fTemp165 = std::max<float>(fSlow15 * (fSlow14 * fRec107 + 1.0f), 23.44895f);
			float fTemp166 = std::max<float>(2e+01f, std::fabs(fTemp165));
			float fTemp167 = fConst5 * fTemp166;
			float fTemp168 = 1.0737418e+09f * (fTemp167 - std::rint(fTemp167));
			float fTemp169 = std::floor(fTemp168);
			int iTemp170 = iRec112[1] + int(16777216.0f * (fTemp168 - fTemp169));
			iRec111[0] = ((iTemp1) ? 0 : (iRec111[1] + int(fTemp169) + (iTemp170 >> 24)) & 1073741823);
			iRec112[0] = ((iTemp1) ? 0 : iTemp170 & 16777215);
			float fTemp171 = Fx_swarm_faustpower2_f(1.1920929e-07f * float(iRec111[0] >> 6) + -1.0f);
			fVec27[0] = fTemp171;
			float fTemp172 = fTemp13 * (fTemp171 - fVec27[1]) / fTemp166;
			fVec28[IOTA0 & 8191] = fTemp172;
			float fTemp173 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fTemp165));
			int iTemp174 = int(fTemp173);
			float fTemp175 = std::floor(fTemp173);
			fRec117[0] = fSlow132 * fRec118[1] + fSlow131 * fRec117[1];
			fRec118[0] = fTemp2 + fSlow131 * fRec118[1] - fSlow132 * fRec117[1];
			fRec116[0] = (((fRec117[1] <= 0.0f) & (fRec117[0] > 0.0f)) ? fTemp3 : fRec116[1]);
			float fTemp176 = fRec116[0] - (fSlow129 * fRec113[1] + fRec114[1]);
			fRec113[0] = fRec113[1] + fSlow134 * fTemp176;
			float fTemp177 = fRec113[1] + fSlow133 * fTemp176;
			fRec114[0] = fRec114[1] + fSlow135 * fTemp177;
			float fRec115 = fRec114[1] + fSlow128 * fTemp177;
			float fTemp178 = std::max<float>(fSlow15 * (fSlow14 * fRec115 + 1.0f), 23.44895f);
			float fTemp179 = std::max<float>(2e+01f, std::fabs(fTemp178));
			float fTemp180 = fConst5 * fTemp179;
			float fTemp181 = 1.0737418e+09f * (fTemp180 - std::rint(fTemp180));
			float fTemp182 = std::floor(fTemp181);
			int iTemp183 = iRec120[1] + int(16777216.0f * (fTemp181 - fTemp182));
			iRec119[0] = ((iTemp1) ? 0 : (iRec119[1] + int(fTemp182) + (iTemp183 >> 24)) & 1073741823);
			iRec120[0] = ((iTemp1) ? 0 : iTemp183 & 16777215);
			float fTemp184 = Fx_swarm_faustpower2_f(1.1920929e-07f * float(iRec119[0] >> 6) + -1.0f);
			fVec29[0] = fTemp184;
			float fTemp185 = fTemp13 * (fTemp184 - fVec29[1]) / fTemp179;
			fVec30[IOTA0 & 8191] = fTemp185;
			float fTemp186 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fTemp178));
			int iTemp187 = int(fTemp186);
			float fTemp188 = std::floor(fTemp186);
			fRec125[0] = fSlow141 * fRec126[1] + fSlow140 * fRec125[1];
			fRec126[0] = fTemp2 + fSlow140 * fRec126[1] - fSlow141 * fRec125[1];
			fRec124[0] = (((fRec125[1] <= 0.0f) & (fRec125[0] > 0.0f)) ? fTemp3 : fRec124[1]);
			float fTemp189 = fRec124[0] - (fSlow138 * fRec121[1] + fRec122[1]);
			fRec121[0] = fRec121[1] + fSlow143 * fTemp189;
			float fTemp190 = fRec121[1] + fSlow142 * fTemp189;
			fRec122[0] = fRec122[1] + fSlow144 * fTemp190;
			float fRec123 = fRec122[1] + fSlow137 * fTemp190;
			float fTemp191 = std::max<float>(fSlow15 * (fSlow14 * fRec123 + 1.0f), 23.44895f);
			float fTemp192 = std::max<float>(2e+01f, std::fabs(fTemp191));
			float fTemp193 = fConst5 * fTemp192;
			float fTemp194 = 1.0737418e+09f * (fTemp193 - std::rint(fTemp193));
			float fTemp195 = std::floor(fTemp194);
			int iTemp196 = iRec128[1] + int(16777216.0f * (fTemp194 - fTemp195));
			iRec127[0] = ((iTemp1) ? 0 : (iRec127[1] + int(fTemp195) + (iTemp196 >> 24)) & 1073741823);
			iRec128[0] = ((iTemp1) ? 0 : iTemp196 & 16777215);
			float fTemp197 = Fx_swarm_faustpower2_f(1.1920929e-07f * float(iRec127[0] >> 6) + -1.0f);
			fVec31[0] = fTemp197;
			float fTemp198 = fTemp13 * (fTemp197 - fVec31[1]) / fTemp192;
			fVec32[IOTA0 & 8191] = fTemp198;
			float fTemp199 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fTemp191));
			int iTemp200 = int(fTemp199);
			float fTemp201 = std::floor(fTemp199);
			fRec133[0] = fSlow150 * fRec134[1] + fSlow149 * fRec133[1];
			fRec134[0] = fTemp2 + fSlow149 * fRec134[1] - fSlow150 * fRec133[1];
			fRec132[0] = (((fRec133[1] <= 0.0f) & (fRec133[0] > 0.0f)) ? fTemp3 : fRec132[1]);
			float fTemp202 = fRec132[0] - (fSlow147 * fRec129[1] + fRec130[1]);
			fRec129[0] = fRec129[1] + fSlow152 * fTemp202;
			float fTemp203 = fRec129[1] + fSlow151 * fTemp202;
			fRec130[0] = fRec130[1] + fSlow153 * fTemp203;
			float fRec131 = fRec130[1] + fSlow146 * fTemp203;
			float fTemp204 = std::max<float>(fSlow15 * (fSlow14 * fRec131 + 1.0f), 23.44895f);
			float fTemp205 = std::max<float>(2e+01f, std::fabs(fTemp204));
			float fTemp206 = fConst5 * fTemp205;
			float fTemp207 = 1.0737418e+09f * (fTemp206 - std::rint(fTemp206));
			float fTemp208 = std::floor(fTemp207);
			int iTemp209 = iRec136[1] + int(16777216.0f * (fTemp207 - fTemp208));
			iRec135[0] = ((iTemp1) ? 0 : (iRec135[1] + int(fTemp208) + (iTemp209 >> 24)) & 1073741823);
			iRec136[0] = ((iTemp1) ? 0 : iTemp209 & 16777215);
			float fTemp210 = Fx_swarm_faustpower2_f(1.1920929e-07f * float(iRec135[0] >> 6) + -1.0f);
			fVec33[0] = fTemp210;
			float fTemp211 = fTemp13 * (fTemp210 - fVec33[1]) / fTemp205;
			fVec34[IOTA0 & 8191] = fTemp211;
			float fTemp212 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst6 / fTemp204));
			int iTemp213 = int(fTemp212);
			float fTemp214 = std::floor(fTemp212);
			float fTemp215 = fTemp211 - fVec34[(IOTA0 - iTemp213) & 8191] * (fTemp214 + (1.0f - fTemp212)) - (fTemp212 - fTemp214) * fVec34[(IOTA0 - (iTemp213 + 1)) & 8191] + (fTemp198 - fVec32[(IOTA0 - iTemp200) & 8191] * (fTemp201 + (1.0f - fTemp199)) - (fTemp199 - fTemp201) * fVec32[(IOTA0 - (iTemp200 + 1)) & 8191]) + (fTemp185 - fVec30[(IOTA0 - iTemp187) & 8191] * (fTemp188 + (1.0f - fTemp186)) - (fTemp186 - fTemp188) * fVec30[(IOTA0 - (iTemp187 + 1)) & 8191]) + (fTemp172 - fVec28[(IOTA0 - iTemp174) & 8191] * (fTemp175 + (1.0f - fTemp173)) - (fTemp173 - fTemp175) * fVec28[(IOTA0 - (iTemp174 + 1)) & 8191]) + (fTemp159 - fVec26[(IOTA0 - iTemp161) & 8191] * (fTemp162 + (1.0f - fTemp160)) - (fTemp160 - fTemp162) * fVec26[(IOTA0 - (iTemp161 + 1)) & 8191]) + (fTemp146 - fVec24[(IOTA0 - iTemp148) & 8191] * (fTemp149 + (1.0f - fTemp147)) - (fTemp147 - fTemp149) * fVec24[(IOTA0 - (iTemp148 + 1)) & 8191]) + (fTemp133 - fVec22[(IOTA0 - iTemp135) & 8191] * (fTemp136 + (1.0f - fTemp134)) - (fTemp134 - fTemp136) * fVec22[(IOTA0 - (iTemp135 + 1)) & 8191]) + (fTemp120 - fVec20[(IOTA0 - iTemp122) & 8191] * (fTemp123 + (1.0f - fTemp121)) - (fTemp121 - fTemp123) * fVec20[(IOTA0 - (iTemp122 + 1)) & 8191]);
			fVec35[0] = fTemp215;
			fRec72[0] = fConst7 * fRec72[1] + fConst1 * (fTemp215 - fVec35[1]);
			float fTemp216 = fRec72[0] - fRec70[1];
			fRec70[0] = fRec70[1] + fSlow80 * fTemp216;
			float fRec71 = fRec70[1] + fSlow79 * fTemp216;
			output1[i0] = FAUSTFLOAT(fSlow81 * fRec71 * fTemp0);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			iRec11[1] = iRec11[0];
			fRec8[1] = fRec8[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
			fVec2[1] = fVec2[0];
			IOTA0 = IOTA0 + 1;
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec17[1] = fRec17[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			iRec20[1] = iRec20[0];
			iRec21[1] = iRec21[0];
			fVec4[1] = fVec4[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec25[1] = fRec25[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			iRec28[1] = iRec28[0];
			iRec29[1] = iRec29[0];
			fVec6[1] = fVec6[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec33[1] = fRec33[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			iRec36[1] = iRec36[0];
			iRec37[1] = iRec37[0];
			fVec8[1] = fVec8[0];
			fRec42[1] = fRec42[0];
			fRec43[1] = fRec43[0];
			fRec41[1] = fRec41[0];
			fRec38[1] = fRec38[0];
			fRec39[1] = fRec39[0];
			iRec44[1] = iRec44[0];
			iRec45[1] = iRec45[0];
			fVec10[1] = fVec10[0];
			fRec50[1] = fRec50[0];
			fRec51[1] = fRec51[0];
			fRec49[1] = fRec49[0];
			fRec46[1] = fRec46[0];
			fRec47[1] = fRec47[0];
			iRec52[1] = iRec52[0];
			iRec53[1] = iRec53[0];
			fVec12[1] = fVec12[0];
			fRec58[1] = fRec58[0];
			fRec59[1] = fRec59[0];
			fRec57[1] = fRec57[0];
			fRec54[1] = fRec54[0];
			fRec55[1] = fRec55[0];
			iRec60[1] = iRec60[0];
			iRec61[1] = iRec61[0];
			fVec14[1] = fVec14[0];
			fRec66[1] = fRec66[0];
			fRec67[1] = fRec67[0];
			fRec65[1] = fRec65[0];
			fRec62[1] = fRec62[0];
			fRec63[1] = fRec63[0];
			iRec68[1] = iRec68[0];
			iRec69[1] = iRec69[0];
			fVec16[1] = fVec16[0];
			fVec18[1] = fVec18[0];
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
			fRec77[1] = fRec77[0];
			fRec78[1] = fRec78[0];
			fRec76[1] = fRec76[0];
			fRec73[1] = fRec73[0];
			fRec74[1] = fRec74[0];
			iRec79[1] = iRec79[0];
			iRec80[1] = iRec80[0];
			fVec19[1] = fVec19[0];
			fRec85[1] = fRec85[0];
			fRec86[1] = fRec86[0];
			fRec84[1] = fRec84[0];
			fRec81[1] = fRec81[0];
			fRec82[1] = fRec82[0];
			iRec87[1] = iRec87[0];
			iRec88[1] = iRec88[0];
			fVec21[1] = fVec21[0];
			fRec93[1] = fRec93[0];
			fRec94[1] = fRec94[0];
			fRec92[1] = fRec92[0];
			fRec89[1] = fRec89[0];
			fRec90[1] = fRec90[0];
			iRec95[1] = iRec95[0];
			iRec96[1] = iRec96[0];
			fVec23[1] = fVec23[0];
			fRec101[1] = fRec101[0];
			fRec102[1] = fRec102[0];
			fRec100[1] = fRec100[0];
			fRec97[1] = fRec97[0];
			fRec98[1] = fRec98[0];
			iRec103[1] = iRec103[0];
			iRec104[1] = iRec104[0];
			fVec25[1] = fVec25[0];
			fRec109[1] = fRec109[0];
			fRec110[1] = fRec110[0];
			fRec108[1] = fRec108[0];
			fRec105[1] = fRec105[0];
			fRec106[1] = fRec106[0];
			iRec111[1] = iRec111[0];
			iRec112[1] = iRec112[0];
			fVec27[1] = fVec27[0];
			fRec117[1] = fRec117[0];
			fRec118[1] = fRec118[0];
			fRec116[1] = fRec116[0];
			fRec113[1] = fRec113[0];
			fRec114[1] = fRec114[0];
			iRec119[1] = iRec119[0];
			iRec120[1] = iRec120[0];
			fVec29[1] = fVec29[0];
			fRec125[1] = fRec125[0];
			fRec126[1] = fRec126[0];
			fRec124[1] = fRec124[0];
			fRec121[1] = fRec121[0];
			fRec122[1] = fRec122[0];
			iRec127[1] = iRec127[0];
			iRec128[1] = iRec128[0];
			fVec31[1] = fVec31[0];
			fRec133[1] = fRec133[0];
			fRec134[1] = fRec134[0];
			fRec132[1] = fRec132[0];
			fRec129[1] = fRec129[0];
			fRec130[1] = fRec130[0];
			iRec135[1] = iRec135[0];
			iRec136[1] = iRec136[0];
			fVec33[1] = fVec33[0];
			fVec35[1] = fVec35[0];
			fRec72[1] = fRec72[0];
			fRec70[1] = fRec70[0];
		}
	}
};
dsp* makeFx_swarm()    { return new Fx_swarm(); }

class Fx_datastream : public dsp {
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
	float fRec3[2];
	float fRec4[2];
	int iRec5[2];
	float fRec2[2];
	int iVec2[2];
	float fRec6[2];
	FAUSTFLOAT fHslider2;
	float fConst4;
	int iRec8[2];
	int iRec9[2];
	float fVec3[2];
	float fConst5;
	float fRec13[2];
	float fRec14[2];
	float fRec12[2];
	FAUSTFLOAT fHslider3;
	int iRec10[2];
	int iRec11[2];
	float fRec7[2];
	FAUSTFLOAT fHslider4;
	float fConst6;
	float fRec19[2];
	float fRec20[2];
	float fRec18[2];
	int iRec16[2];
	int iRec17[2];
	float fRec15[2];
 public:
	Fx_datastream() {}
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
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.05f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.005f * fConst0);
		fConst3 = 12.566371f / fConst0;
		fConst4 = 1.0f / fConst0;
		fConst5 = 6.2831855f / fConst0;
		fConst6 = 6.3460174f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(16.0f);
		fHslider2 = FAUSTFLOAT(1.2e+04f);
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
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec5[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec2[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec6[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec8[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec9[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec3[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec13[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec14[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec12[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec10[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec11[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec7[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec19[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec20[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec18[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iRec16[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			iRec17[l23] = 0;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec15[l24] = 0.0f;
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
	virtual Fx_datastream* clone() {
		return new Fx_datastream();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider1, FAUSTFLOAT(16.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.059f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider2, FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(4e+04f), FAUSTFLOAT(39.2f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Gaps", &fHslider0, FAUSTFLOAT(0.0f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.002f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = float(fHslider0) + -0.01f;
		float fSlow4 = float(fHslider1);
		float fSlow5 = fConst3 * fSlow4;
		float fSlow6 = std::cos(fSlow5);
		float fSlow7 = std::sin(fSlow5);
		float fSlow8 = fConst4 * float(fHslider2);
		float fSlow9 = 1.0737418e+09f * (fSlow8 - std::rint(fSlow8));
		float fSlow10 = std::floor(fSlow9);
		int iSlow11 = int(16777216.0f * (fSlow9 - fSlow10));
		int iSlow12 = int(fSlow10);
		float fSlow13 = fConst5 * fSlow4;
		float fSlow14 = std::cos(fSlow13);
		float fSlow15 = std::sin(fSlow13);
		float fSlow16 = fConst4 * float(fHslider3);
		float fSlow17 = 0.35f * float(fHslider4);
		float fSlow18 = fConst6 * fSlow4;
		float fSlow19 = std::cos(fSlow18);
		float fSlow20 = std::sin(fSlow18);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0])));
			fRec3[0] = fSlow7 * fRec4[1] + fSlow6 * fRec3[1];
			int iTemp1 = 1 - iVec0[1];
			float fTemp2 = float(iTemp1);
			fRec4[0] = fTemp2 + fSlow6 * fRec4[1] - fSlow7 * fRec3[1];
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp3 = 4.656613e-10f * float(iRec5[0]);
			fRec2[0] = (((fRec3[1] <= 0.0f) & (fRec3[0] > 0.0f)) ? fTemp3 : fRec2[1]);
			int iTemp4 = fRec2[0] > fSlow3;
			iVec2[0] = iTemp4;
			fRec6[0] = 0.9f * (fRec6[1] + std::min<float>(3.4028235e+38f, float(iVec2[1] - iTemp4)));
			float fTemp5 = fRec6[0] + float(iTemp4);
			int iTemp6 = iSlow11 + iRec9[1];
			iRec8[0] = ((iTemp1) ? 0 : (iSlow12 + iRec8[1] + (iTemp6 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp1) ? 0 : iTemp6 & 16777215);
			float fTemp7 = float(iRec8[0] >> 6);
			fVec3[0] = fTemp7;
			int iTemp8 = float((5.9604645e-08f * (fTemp7 - fVec3[1])) < 0.0f) > 0.5f;
			fRec13[0] = fSlow15 * fRec14[1] + fSlow14 * fRec13[1];
			fRec14[0] = fTemp2 + fSlow14 * fRec14[1] - fSlow15 * fRec13[1];
			fRec12[0] = (((fRec13[1] <= 0.0f) & (fRec13[0] > 0.0f)) ? fTemp3 : fRec12[1]);
			float fTemp9 = fSlow16 * float(int(3.5f * (fRec12[0] + 1.0f)) + 1);
			float fTemp10 = 1.0737418e+09f * (fTemp9 - std::rint(fTemp9));
			float fTemp11 = std::floor(fTemp10);
			int iTemp12 = iRec11[1] + int(16777216.0f * (fTemp10 - fTemp11));
			iRec10[0] = ((iTemp1) ? 0 : (iRec10[1] + int(fTemp11) + (iTemp12 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp1) ? 0 : iTemp12 & 16777215);
			fRec7[0] = ((iTemp8) ? 2.0f * float((5.9604645e-08f * float(iRec10[0] >> 6)) <= 0.5f) + -1.0f : fRec7[1]);
			output0[i0] = FAUSTFLOAT(fSlow17 * fRec7[0] * fTemp5 * fTemp0);
			fRec19[0] = fSlow20 * fRec20[1] + fSlow19 * fRec19[1];
			fRec20[0] = fTemp2 + fSlow19 * fRec20[1] - fSlow20 * fRec19[1];
			fRec18[0] = (((fRec19[1] <= 0.0f) & (fRec19[0] > 0.0f)) ? fTemp3 : fRec18[1]);
			float fTemp13 = fSlow16 * float(int(3.5f * (fRec18[0] + 1.0f)) + 1);
			float fTemp14 = 1.0737418e+09f * (fTemp13 - std::rint(fTemp13));
			float fTemp15 = std::floor(fTemp14);
			int iTemp16 = iRec17[1] + int(16777216.0f * (fTemp14 - fTemp15));
			iRec16[0] = ((iTemp1) ? 0 : (iRec16[1] + int(fTemp15) + (iTemp16 >> 24)) & 1073741823);
			iRec17[0] = ((iTemp1) ? 0 : iTemp16 & 16777215);
			fRec15[0] = ((iTemp8) ? 2.0f * float((5.9604645e-08f * float(iRec16[0] >> 6)) <= 0.5f) + -1.0f : fRec15[1]);
			output1[i0] = FAUSTFLOAT(fSlow17 * fRec15[0] * fTemp5 * fTemp0);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			iRec5[1] = iRec5[0];
			fRec2[1] = fRec2[0];
			iVec2[1] = iVec2[0];
			fRec6[1] = fRec6[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fVec3[1] = fVec3[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec12[1] = fRec12[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			fRec7[1] = fRec7[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec18[1] = fRec18[0];
			iRec16[1] = iRec16[0];
			iRec17[1] = iRec17[0];
			fRec15[1] = fRec15[0];
		}
	}
};
dsp* makeFx_datastream()    { return new Fx_datastream(); }

class Fx_whale : public dsp {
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
	int IOTA0;
	int iConst4;
	int iConst5;
	float fConst7;
	int iConst8;
	int iConst9;
	float fConst10;
	float fConst12;
	float fConst13;
	float fRec3[2];
	float fConst14;
	float fConst15;
	float fConst17;
	float fConst18;
	float fRec9[2];
	float fRec10[2];
	int iRec11[2];
	float fRec8[2];
	float fConst19;
	float fConst20;
	float fRec5[2];
	float fConst21;
	float fRec6[2];
	FAUSTFLOAT fHslider1;
	float fConst22;
	int iRec12[2];
	int iRec13[2];
	FAUSTFLOAT fHslider2;
	float fConst23;
	float fConst24;
	float fRec20[2];
	float fRec21[2];
	float fRec19[2];
	float fRec16[2];
	float fRec17[2];
	FAUSTFLOAT fHslider3;
	float fConst25;
	int iRec14[2];
	int iRec15[2];
	float fRec2[131072];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fVec2[4096];
	int iConst30;
	float fConst32;
	int iConst33;
	float fConst34;
 public:
	Fx_whale() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.4f * fConst0);
		float fConst2 = std::max<float>(0.0f, std::min<float>(0.41f * fConst0, 1.31e+05f));
		int iConst3 = int(std::min<float>(131073.0f, fConst2));
		iConst4 = std::min<int>(131073, std::max<int>(0, iConst3 + 1));
		iConst5 = iConst4 + 1;
		float fConst6 = std::floor(fConst2);
		fConst7 = fConst2 - fConst6;
		iConst8 = std::min<int>(131073, std::max<int>(0, iConst3));
		iConst9 = iConst8 + 1;
		fConst10 = fConst6 + (1.0f - fConst2);
		float fConst11 = std::tan(std::max<float>(0.0f, std::min<float>(3769.9111f / fConst0, 1.5676547f)));
		fConst12 = fConst11 * std::min<float>(3.4028235e+38f, 1.0f / (fConst11 + 1.0f));
		fConst13 = 2.0f * fConst12;
		fConst14 = std::tan(std::max<float>(0.0f, std::min<float>(2.8274333f / fConst0, 1.5676547f)));
		fConst15 = fConst14 + 1.4142135f;
		float fConst16 = 5.6548667f / fConst0;
		fConst17 = std::cos(fConst16);
		fConst18 = std::sin(fConst16);
		fConst19 = fConst14 * std::min<float>(3.4028235e+38f, 1.0f / (fConst14 * fConst15 + 1.0f));
		fConst20 = 2.0f * fConst19;
		fConst21 = 2.0f * fConst14;
		fConst22 = 0.5f / fConst0;
		fConst23 = 3.1415927f / fConst0;
		fConst24 = 6.2831855f / fConst0;
		fConst25 = 1.0f / fConst0;
		float fConst26 = 0.5f * fConst0;
		int iConst27 = int(fConst26) + 1;
		float fConst28 = std::max<float>(0.0f, std::min<float>(0.017f * fConst0, fConst26 + -2.0f));
		int iConst29 = int(std::min<float>(float(iConst27), fConst28));
		iConst30 = std::min<int>(iConst27, std::max<int>(0, iConst29 + 1));
		float fConst31 = std::floor(fConst28);
		fConst32 = fConst28 - fConst31;
		iConst33 = std::min<int>(iConst27, std::max<int>(0, iConst29));
		fConst34 = fConst31 + (1.0f - fConst28);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.5f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(0.6f);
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
		IOTA0 = 0;
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec9[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec10[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec11[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec8[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec5[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec6[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec12[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec13[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec20[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec21[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec19[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec16[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec17[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec14[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec15[l19] = 0;
		}
		for (int l20 = 0; l20 < 131072; l20 = l20 + 1) {
			fRec2[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 4096; l21 = l21 + 1) {
			fVec2[l21] = 0.0f;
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
	virtual Fx_whale* clone() {
		return new Fx_whale();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Slide", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Mood", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0029f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Distance", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00795f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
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
		float fSlow4 = float(fHslider1);
		float fSlow5 = fConst22 * fSlow4;
		float fSlow6 = 1.0737418e+09f * (fSlow5 - std::rint(fSlow5));
		float fSlow7 = std::floor(fSlow6);
		int iSlow8 = int(16777216.0f * (fSlow6 - fSlow7));
		int iSlow9 = int(fSlow7);
		float fSlow10 = float(fHslider2);
		float fSlow11 = std::tan(std::max<float>(0.0f, std::min<float>(fConst23 * fSlow10, 1.5676547f)));
		float fSlow12 = fSlow11 + 1.4142135f;
		float fSlow13 = fConst24 * fSlow10;
		float fSlow14 = std::cos(fSlow13);
		float fSlow15 = std::sin(fSlow13);
		float fSlow16 = fSlow11 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow11 * fSlow12 + 1.0f));
		float fSlow17 = 2.0f * fSlow16;
		float fSlow18 = 2.0f * fSlow11;
		float fSlow19 = float(fHslider3);
		float fSlow20 = fConst25 * fSlow4;
		float fSlow21 = float(fHslider4);
		float fSlow22 = float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = fConst10 * fRec2[(IOTA0 - iConst9) & 131071] + fConst7 * fRec2[(IOTA0 - iConst5) & 131071] - fRec3[1];
			fRec3[0] = fRec3[1] + fConst13 * fTemp0;
			float fRec4 = fRec3[1] + fConst12 * fTemp0;
			fRec9[0] = fConst18 * fRec10[1] + fConst17 * fRec9[1];
			int iTemp1 = 1 - iVec0[1];
			float fTemp2 = float(iTemp1);
			fRec10[0] = fTemp2 + fConst17 * fRec10[1] - fConst18 * fRec9[1];
			iRec11[0] = 1103515245 * iRec11[1] + 12345;
			float fTemp3 = 4.656613e-10f * float(iRec11[0]);
			fRec8[0] = (((fRec9[1] <= 0.0f) & (fRec9[0] > 0.0f)) ? fTemp3 : fRec8[1]);
			float fTemp4 = fRec8[0] - (fConst15 * fRec5[1] + fRec6[1]);
			fRec5[0] = fRec5[1] + fConst20 * fTemp4;
			float fTemp5 = fRec5[1] + fConst19 * fTemp4;
			fRec6[0] = fRec6[1] + fConst21 * fTemp5;
			float fRec7 = fRec6[1] + fConst14 * fTemp5;
			int iTemp6 = iSlow8 + iRec13[1];
			iRec12[0] = ((iTemp1) ? 0 : (iSlow9 + iRec12[1] + (iTemp6 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp1) ? 0 : iTemp6 & 16777215);
			float fTemp7 = 5.9604645e-08f * float(iRec12[0] >> 6);
			fRec20[0] = fSlow15 * fRec21[1] + fSlow14 * fRec20[1];
			fRec21[0] = fTemp2 + fSlow14 * fRec21[1] - fSlow15 * fRec20[1];
			fRec19[0] = (((fRec20[1] <= 0.0f) & (fRec20[0] > 0.0f)) ? fTemp3 : fRec19[1]);
			float fTemp8 = fRec19[0] - (fSlow12 * fRec16[1] + fRec17[1]);
			fRec16[0] = fRec16[1] + fSlow17 * fTemp8;
			float fTemp9 = fRec16[1] + fSlow16 * fTemp8;
			fRec17[0] = fRec17[1] + fSlow18 * fTemp9;
			float fRec18 = fRec17[1] + fSlow11 * fTemp9;
			float fTemp10 = fSlow20 * (fSlow19 * fRec18 + 1.0f);
			float fTemp11 = 1.0737418e+09f * (fTemp10 - std::rint(fTemp10));
			float fTemp12 = std::floor(fTemp11);
			int iTemp13 = iRec15[1] + int(16777216.0f * (fTemp11 - fTemp12));
			iRec14[0] = ((iTemp1) ? 0 : (iRec14[1] + int(fTemp12) + (iTemp13 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp1) ? 0 : iTemp13 & 16777215);
			float fTemp14 = 5.9604645e-08f * float(iRec14[0] >> 6) + 0.2f * std::sin(6.2831855f * (fTemp7 - std::floor(fTemp7)));
			float fTemp15 = 0.5f * std::sin(6.2831855f * (fTemp14 - std::floor(fTemp14))) * (fRec7 + 1.0f);
			fRec2[IOTA0 & 131071] = fTemp15 + 0.6f * fRec4;
			float fTemp16 = fSlow22 * (fTemp15 + fSlow21 * (fConst10 * fRec2[(IOTA0 - iConst8) & 131071] + fConst7 * fRec2[(IOTA0 - iConst4) & 131071])) * std::max<float>(0.0f, std::min<float>(fConst1 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0])));
			fVec2[IOTA0 & 4095] = fTemp16;
			output0[i0] = FAUSTFLOAT(fTemp16);
			output1[i0] = FAUSTFLOAT(fConst34 * fVec2[(IOTA0 - iConst33) & 4095] + fConst32 * fVec2[(IOTA0 - iConst30) & 4095]);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			IOTA0 = IOTA0 + 1;
			fRec3[1] = fRec3[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			iRec11[1] = iRec11[0];
			fRec8[1] = fRec8[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec19[1] = fRec19[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
		}
	}
};
dsp* makeFx_whale()    { return new Fx_whale(); }

static float Fx_stepseq_faustpower2_f(float value) {
	return value * value;
}
class Fx_stepseq : public dsp {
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
	FAUSTFLOAT fHslider0;
	float fConst3;
	int iRec2[2];
	int iRec3[2];
	FAUSTFLOAT fHslider1;
	float fVec2[2];
	float fRec4[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst4;
	FAUSTFLOAT fHslider4;
	float fConst5;
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
	FAUSTFLOAT fHslider7;
	int iRec10[2];
	int iRec11[2];
	float fRec5[2];
	float fRec6[2];
	FAUSTFLOAT fHslider8;
 public:
	Fx_stepseq() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.05f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.002f * fConst0);
		fConst3 = 8.0f / fConst0;
		fConst4 = 3.1415927f / fConst0;
		fConst5 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(2.0f);
		fHslider2 = FAUSTFLOAT(3e+03f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(4.0f);
		fHslider5 = FAUSTFLOAT(7.0f);
		fHslider6 = FAUSTFLOAT(12.0f);
		fHslider7 = FAUSTFLOAT(1e+01f);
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
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec3[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec8[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec9[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec10[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec11[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec5[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec6[l13] = 0.0f;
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
	virtual Fx_stepseq* clone() {
		return new Fx_stepseq();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Open", &fHslider2, FAUSTFLOAT(3e+03f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(1e+04f), FAUSTFLOAT(9.9f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->addHorizontalSlider("Edge", &fHslider4, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0113f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0039f));
		ui_interface->declare(&fHslider5, "4", "");
		ui_interface->addHorizontalSlider("Second", &fHslider5, FAUSTFLOAT(7.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider6, "5", "");
		ui_interface->addHorizontalSlider("Third", &fHslider6, FAUSTFLOAT(12.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider7, "6", "");
		ui_interface->addHorizontalSlider("Sixth", &fHslider7, FAUSTFLOAT(1e+01f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "7", "");
		ui_interface->addHorizontalSlider("Snap", &fHslider1, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0077f));
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider8, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = float(fHslider0);
		float fSlow4 = fConst3 * fSlow3;
		float fSlow5 = 1.0737418e+09f * (fSlow4 - std::rint(fSlow4));
		float fSlow6 = std::floor(fSlow5);
		int iSlow7 = int(16777216.0f * (fSlow5 - fSlow6));
		int iSlow8 = int(fSlow6);
		float fSlow9 = float(fHslider1);
		float fSlow10 = float(fHslider2);
		float fSlow11 = float(fHslider3);
		float fSlow12 = 2.0f * fSlow11;
		float fSlow13 = 1.0f / float(fHslider4);
		float fSlow14 = std::max<float>(std::fabs(fSlow13), 1.0f);
		float fSlow15 = 1.0f / fSlow14;
		float fSlow16 = fConst5 * fSlow3;
		float fSlow17 = 1.0737418e+09f * (fSlow16 - std::rint(fSlow16));
		float fSlow18 = std::floor(fSlow17);
		int iSlow19 = int(16777216.0f * (fSlow17 - fSlow18));
		int iSlow20 = int(fSlow18);
		float fSlow21 = float(fHslider5);
		float fSlow22 = float(fHslider6);
		float fSlow23 = float(fHslider7);
		float fSlow24 = 1.0f / Fx_stepseq_faustpower2_f(fSlow14);
		float fSlow25 = 0.7f * float(fHslider8);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow7 + iRec3[1];
			iRec2[0] = ((iTemp0) ? 0 : (iSlow8 + iRec2[1] + (iTemp1 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = std::pow(1.0f - 5.9604645e-08f * float(iRec2[0] >> 6), fSlow9);
			fVec2[0] = fTemp2;
			fRec4[0] = 0.9f * (fRec4[1] + std::min<float>(3.4028235e+38f, fVec2[1] - fTemp2));
			float fTemp3 = fRec4[0] + fTemp2;
			float fTemp4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * std::min<float>(1.5e+04f, fSlow12 + fSlow10 * fTemp3), 1.5676547f)));
			int iTemp5 = iSlow19 + iRec9[1];
			iRec8[0] = ((iTemp0) ? 0 : (iSlow20 + iRec8[1] + (iTemp5 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp0) ? 0 : iTemp5 & 16777215);
			int iTemp6 = int(4.7683716e-07f * float(iRec8[0] >> 6));
			float fTemp7 = std::fabs(fSlow11 * std::pow(2.0f, 0.083333336f * ((iTemp6 >= 4) ? ((iTemp6 >= 6) ? float(((iTemp6 >= 7) ? 7 : 12)) : ((iTemp6 >= 5) ? fSlow23 : 0.0f)) : ((iTemp6 >= 2) ? ((iTemp6 >= 3) ? 3.0f : fSlow22) : ((iTemp6 >= 1) ? fSlow21 : 0.0f)))));
			float fTemp8 = fConst5 * fTemp7;
			float fTemp9 = 1.0737418e+09f * (fTemp8 - std::floor(fTemp8));
			float fTemp10 = std::floor(fTemp9);
			int iTemp11 = iRec11[1] + int(16777216.0f * (fTemp9 - fTemp10));
			int iTemp12 = iRec10[1] + int(fTemp10) + (iTemp11 >> 24);
			iRec10[0] = iTemp12 & 1073741823;
			iRec11[0] = iTemp11 & 16777215;
			int iRec12 = iTemp12;
			float fTemp13 = float(iRec12 & 1073741823);
			float fTemp14 = fRec5[1] + fSlow14 * fTemp4 * (2.0f * ((iRec12 > 1073741823) ? 9.313226e-10f * fTemp13 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp7)) + 1.0f : 9.313226e-10f * fTemp13) + (-1.0f - (fTemp8 + fSlow15 * (fSlow13 * fRec5[1] + fSlow15 * (fSlow14 * fTemp4 * fRec5[1] + fRec6[1]))))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp4 * (fSlow13 + fTemp4) + 1.0f));
			fRec5[0] = 2.0f * fTemp14 - fRec5[1];
			float fTemp15 = fRec6[1] + fSlow14 * fTemp4 * fTemp14;
			fRec6[0] = 2.0f * fTemp15 - fRec6[1];
			float fRec7 = fSlow24 * fTemp15;
			output0[i0] = FAUSTFLOAT(fSlow25 * fRec7 * fTemp3 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			fVec2[1] = fVec2[0];
			fRec4[1] = fRec4[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFx_stepseq()    { return new Fx_stepseq(); }

/* link with : "" */
class Fc_tube3 : public dsp {
 private:
	float fConst0;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst5;
	float fConst6;
	float fRec5[2];
	float fConst8;
	float fConst9;
	float fRec3[2];
	float fVec0[2];
	float fConst10;
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst11;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	float fRec12[2];
	float fRec10[2];
	float fVec1[2];
	float fRec9[2];
	float fRec7[2];
 public:
	Fc_tube3() {}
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
		fConst0 = tanhf(0.1f);
		fConst1 = tanhf(-0.15f);
		fConst2 = tanhf(0.2f);
		float fConst3 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(188.49556f / fConst3, 1.5676547f)));
		fConst5 = std::min<float>(3.4028235e+38f, 1.0f / (fConst4 + 1.0f));
		fConst6 = 2.0f * fConst4 * fConst5;
		float fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(125.663704f / fConst3, 1.5676547f)));
		fConst8 = std::min<float>(3.4028235e+38f, 1.0f / (fConst7 + 1.0f));
		fConst9 = 2.0f * fConst7 * fConst8;
		fConst10 = std::pow(0.995f, 4.41e+04f / fConst3);
		fConst11 = 3.1415927f / fConst3;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(12.0f);
		fHslider1 = FAUSTFLOAT(9e+03f);
		fHslider2 = FAUSTFLOAT(-3.0f);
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
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec12[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec10[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec1[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec9[l8] = 0.0f;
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
	virtual Fc_tube3* clone() {
		return new Fc_tube3();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider0, FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(36.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(9e+03f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(16.5f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Output", &fHslider2, FAUSTFLOAT(-3.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.036f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst11 * float(fHslider1), 1.5676547f)));
		float fSlow2 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = std::pow(1e+01f, 0.05f * float(fHslider2));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow0 * float(input0[i0]) + 0.2f) - fRec5[1] - fConst2;
			fRec5[0] = fRec5[1] + fConst6 * fTemp0;
			float fRec6 = fConst5 * fTemp0;
			float fTemp1 = tanhf(1.8f * fRec6 + -0.15f) - fRec3[1] - fConst1;
			fRec3[0] = fRec3[1] + fConst9 * fTemp1;
			float fRec4 = fConst8 * fTemp1;
			float fTemp2 = tanhf(fRec4 + 0.1f);
			fVec0[0] = fTemp2 - fConst0;
			fRec2[0] = fTemp2 + fConst10 * fRec2[1] - fVec0[1] - fConst0;
			float fTemp3 = fRec2[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow3 * fTemp3;
			float fRec1 = fRec0[1] + fSlow2 * fTemp3;
			output0[i0] = FAUSTFLOAT(fSlow4 * fRec1);
			float fTemp4 = tanhf(fSlow0 * float(input1[i0]) + 0.2f) - fRec12[1] - fConst2;
			fRec12[0] = fRec12[1] + fConst6 * fTemp4;
			float fRec13 = fConst5 * fTemp4;
			float fTemp5 = tanhf(1.8f * fRec13 + -0.15f) - fRec10[1] - fConst1;
			fRec10[0] = fRec10[1] + fConst9 * fTemp5;
			float fRec11 = fConst8 * fTemp5;
			float fTemp6 = tanhf(fRec11 + 0.1f);
			fVec1[0] = fTemp6 - fConst0;
			fRec9[0] = fTemp6 + fConst10 * fRec9[1] - fVec1[1] - fConst0;
			float fTemp7 = fRec9[0] - fRec7[1];
			fRec7[0] = fRec7[1] + fSlow3 * fTemp7;
			float fRec8 = fRec7[1] + fSlow2 * fTemp7;
			output1[i0] = FAUSTFLOAT(fSlow4 * fRec8);
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
			fVec0[1] = fVec0[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec12[1] = fRec12[0];
			fRec10[1] = fRec10[0];
			fVec1[1] = fVec1[0];
			fRec9[1] = fRec9[0];
			fRec7[1] = fRec7[0];
		}
	}
};
dsp* makeFc_tube3()    { return new Fc_tube3(); }

class Fc_transist : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fVec0[2];
	int fSampleRate;
	float fConst1;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	float fVec1[2];
	float fRec5[2];
	float fRec3[2];
 public:
	Fc_transist() {}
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
		fConst1 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst2 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(24.0f);
		fHslider2 = FAUSTFLOAT(5e+03f);
		fHslider3 = FAUSTFLOAT(-6.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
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
	virtual Fc_transist* clone() {
		return new Fc_transist();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider1, FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(5e+03f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(13.1f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Output", &fHslider3, FAUSTFLOAT(-6.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Bias", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::max<float>(-0.35f, std::min<float>(1.0f, fSlow0));
		float fSlow2 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider2), 1.5676547f)));
		float fSlow4 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 + 1.0f));
		float fSlow5 = 2.0f * fSlow4;
		float fSlow6 = std::pow(1e+01f, 0.05f * float(fHslider3));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = std::max<float>(-0.35f, std::min<float>(1.0f, fSlow0 + fSlow2 * float(input0[i0])));
			fVec0[0] = fTemp0 - fSlow1;
			fRec2[0] = fConst1 * fRec2[1] + fTemp0 - fVec0[1] - fSlow1;
			float fTemp1 = fRec2[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow5 * fTemp1;
			float fRec1 = fRec0[1] + fSlow4 * fTemp1;
			output0[i0] = FAUSTFLOAT(fSlow6 * fRec1);
			float fTemp2 = std::max<float>(-0.35f, std::min<float>(1.0f, fSlow0 + fSlow2 * float(input1[i0])));
			fVec1[0] = fTemp2 - fSlow1;
			fRec5[0] = fConst1 * fRec5[1] + fTemp2 - fVec1[1] - fSlow1;
			float fTemp3 = fRec5[0] - fRec3[1];
			fRec3[0] = fRec3[1] + fSlow5 * fTemp3;
			float fRec4 = fRec3[1] + fSlow4 * fTemp3;
			output1[i0] = FAUSTFLOAT(fSlow6 * fRec4);
			fVec0[1] = fVec0[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fVec1[1] = fVec1[0];
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFc_transist()    { return new Fc_transist(); }

class Fc_rectify : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	int fSampleRate;
	float fConst1;
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst2;
	float fRec0[2];
	float fVec1[2];
	float fRec5[2];
	float fRec3[2];
 public:
	Fc_rectify() {}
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
		fConst1 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst2 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.8f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(7e+03f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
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
	virtual Fc_rectify* clone() {
		return new Fc_rectify();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(7e+03f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(17.2f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Flip", &fHslider0, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 1.0f - fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 1.6f * fSlow2;
		float fSlow4 = 1.0f - fSlow2;
		float fSlow5 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider2), 1.5676547f)));
		float fSlow6 = fSlow5 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow5 + 1.0f));
		float fSlow7 = 2.0f * fSlow6;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fSlow0 * std::fabs(fTemp0);
			float fTemp2 = fSlow1 * fTemp0;
			fVec0[0] = fTemp2 + fTemp1;
			fRec2[0] = fTemp1 + fConst1 * fRec2[1] + fTemp2 - fVec0[1];
			float fTemp3 = fSlow4 * fTemp0 + fSlow3 * fRec2[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow7 * fTemp3;
			float fRec1 = fRec0[1] + fSlow6 * fTemp3;
			output0[i0] = FAUSTFLOAT(fRec1);
			float fTemp4 = float(input1[i0]);
			float fTemp5 = fSlow0 * std::fabs(fTemp4);
			float fTemp6 = fSlow1 * fTemp4;
			fVec1[0] = fTemp6 + fTemp5;
			fRec5[0] = fTemp5 + fConst1 * fRec5[1] + fTemp6 - fVec1[1];
			float fTemp7 = fSlow4 * fTemp4 + fSlow3 * fRec5[0] - fRec3[1];
			fRec3[0] = fRec3[1] + fSlow7 * fTemp7;
			float fRec4 = fRec3[1] + fSlow6 * fTemp7;
			output1[i0] = FAUSTFLOAT(fRec4);
			fVec0[1] = fVec0[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fVec1[1] = fVec1[0];
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFc_rectify()    { return new Fc_rectify(); }

static float Fc_cheby_faustpower2_f(float value) {
	return value * value;
}
class Fc_cheby : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fVec0[2];
	int fSampleRate;
	float fConst0;
	float fRec0[2];
	float fVec1[2];
	float fRec1[2];
 public:
	Fc_cheby() {}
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
		fHslider0 = FAUSTFLOAT(0.1f);
		fHslider1 = FAUSTFLOAT(0.1f);
		fHslider2 = FAUSTFLOAT(0.3f);
		fHslider3 = FAUSTFLOAT(0.3f);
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
	virtual Fc_cheby* clone() {
		return new Fc_cheby();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Second", &fHslider2, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Third", &fHslider3, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Fourth", &fHslider1, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Fifth", &fHslider0, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 8.0f * float(fHslider1);
		float fSlow2 = 2.0f * float(fHslider2);
		float fSlow3 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = std::max<float>(-1.0f, std::min<float>(1.0f, float(input0[i0])));
			float fTemp1 = Fc_cheby_faustpower2_f(fTemp0);
			float fTemp2 = fTemp0 * (fSlow3 * (4.0f * fTemp1 + -3.0f) + fSlow2 * fTemp0 - fSlow1 * fTemp0 * (1.0f - fTemp1) + fSlow0 * (fTemp1 * (16.0f * fTemp1 + -2e+01f) + 5.0f) + 1.0f);
			fVec0[0] = fTemp2;
			fRec0[0] = fConst0 * fRec0[1] + fTemp2 - fVec0[1];
			output0[i0] = FAUSTFLOAT(fRec0[0]);
			float fTemp3 = std::max<float>(-1.0f, std::min<float>(1.0f, float(input1[i0])));
			float fTemp4 = Fc_cheby_faustpower2_f(fTemp3);
			float fTemp5 = fTemp3 * (fSlow3 * (4.0f * fTemp4 + -3.0f) + fSlow2 * fTemp3 - fSlow1 * fTemp3 * (1.0f - fTemp4) + fSlow0 * (fTemp4 * (16.0f * fTemp4 + -2e+01f) + 5.0f) + 1.0f);
			fVec1[0] = fTemp5;
			fRec1[0] = fConst0 * fRec1[1] + fTemp5 - fVec1[1];
			output1[i0] = FAUSTFLOAT(fRec1[0]);
			fVec0[1] = fVec0[0];
			fRec0[1] = fRec0[0];
			fVec1[1] = fVec1[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFc_cheby()    { return new Fc_cheby(); }

/* link with : "" */
class Fc_split : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec4[2];
	float fRec5[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	float fRec8[2];
	float fRec9[2];
	float fRec12[2];
	float fRec13[2];
	FAUSTFLOAT fHslider2;
	float fRec16[2];
	float fRec17[2];
	FAUSTFLOAT fHslider3;
	float fRec22[2];
	float fRec23[2];
	float fRec19[2];
	float fRec20[2];
	FAUSTFLOAT fHslider4;
	float fRec29[2];
	float fRec30[2];
	float fRec25[2];
	float fRec26[2];
	float fRec33[2];
	float fRec34[2];
	float fRec37[2];
	float fRec38[2];
	float fRec41[2];
	float fRec42[2];
	float fRec47[2];
	float fRec48[2];
	float fRec44[2];
	float fRec45[2];
 public:
	Fc_split() {}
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
		fHslider0 = FAUSTFLOAT(2e+02f);
		fHslider1 = FAUSTFLOAT(3.5e+03f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fHslider3 = FAUSTFLOAT(22.0f);
		fHslider4 = FAUSTFLOAT(1.0f);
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
			fRec8[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec9[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec12[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec13[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec16[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec17[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec22[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec23[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec19[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec20[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec29[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec30[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec25[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec26[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec33[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec34[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec37[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec38[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec41[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec42[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec47[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec48[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec44[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec45[l27] = 0.0f;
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
	virtual Fc_split* clone() {
		return new Fc_split();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Low split", &fHslider0, FAUSTFLOAT(2e+02f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(0.74f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("High split", &fHslider1, FAUSTFLOAT(3.5e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(7.8f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Lows", &fHslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Highs", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider3, "5", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider3, FAUSTFLOAT(22.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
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
		float fSlow5 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider1), 1.5676547f)));
		float fSlow6 = fSlow5 + 1.4142135f;
		float fSlow7 = fSlow5 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow5 * fSlow6 + 1.0f));
		float fSlow8 = 2.0f * fSlow7;
		float fSlow9 = 2.0f * fSlow5;
		float fSlow10 = float(fHslider2);
		float fSlow11 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow12 = 1.6f / std::sqrt(fSlow11);
		float fSlow13 = float(fHslider4);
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
			float fTemp6 = fRec7 + fRec3;
			float fTemp7 = fRec6 + fRec2;
			float fTemp8 = 1.4142135f * fTemp7 + fTemp6;
			float fTemp9 = fTemp0 - (fTemp8 + fSlow6 * fRec8[1] + fRec9[1]);
			fRec8[0] = fRec8[1] + fSlow8 * fTemp9;
			float fTemp10 = fRec8[1] + fSlow7 * fTemp9;
			fRec9[0] = fRec9[1] + fSlow9 * fTemp10;
			float fRec10 = fTemp10;
			float fRec11 = fRec9[1] + fSlow5 * fTemp10;
			float fTemp11 = fRec11 + fTemp6;
			float fTemp12 = fRec10 + fTemp7;
			float fTemp13 = 1.4142135f * fTemp12 + fTemp11;
			float fTemp14 = fTemp0 - (fTemp13 + fSlow6 * fRec12[1] + fRec13[1]);
			fRec12[0] = fRec12[1] + fSlow8 * fTemp14;
			float fTemp15 = fRec12[1] + fSlow7 * fTemp14;
			fRec13[0] = fRec13[1] + fSlow9 * fTemp15;
			float fRec14 = fTemp15;
			float fRec15 = fRec13[1] + fSlow5 * fTemp15;
			float fTemp16 = fRec11 - (fSlow6 * fRec16[1] + fRec17[1]);
			fRec16[0] = fRec16[1] + fSlow8 * fTemp16;
			float fTemp17 = fRec16[1] + fSlow7 * fTemp16;
			fRec17[0] = fRec17[1] + fSlow9 * fTemp17;
			float fRec18 = fRec17[1] + fSlow5 * fTemp17;
			float fTemp18 = fRec7 - (fSlow1 * fRec22[1] + fRec23[1]);
			fRec22[0] = fRec22[1] + fSlow3 * fTemp18;
			float fTemp19 = fRec22[1] + fSlow2 * fTemp18;
			fRec23[0] = fRec23[1] + fSlow4 * fTemp19;
			float fRec24 = fRec23[1] + fSlow0 * fTemp19;
			float fTemp20 = fRec24 - (fSlow6 * fRec19[1] + fRec20[1]);
			fRec19[0] = fRec19[1] + fSlow8 * fTemp20;
			float fTemp21 = fRec19[1] + fSlow7 * fTemp20;
			fRec20[0] = fRec20[1] + fSlow9 * fTemp21;
			float fRec21 = fTemp21;
			output0[i0] = FAUSTFLOAT(fSlow13 * (fRec24 - 2.828427f * fRec21) + fSlow12 * tanhf(fSlow11 * fRec18) + fSlow10 * (fTemp0 - (1.4142135f * (fRec14 + fTemp12) + fRec15 + fTemp11)));
			float fTemp22 = float(input1[i0]);
			float fTemp23 = fTemp22 - (fSlow1 * fRec29[1] + fRec30[1]);
			fRec29[0] = fRec29[1] + fSlow3 * fTemp23;
			float fTemp24 = fRec29[1] + fSlow2 * fTemp23;
			fRec30[0] = fRec30[1] + fSlow4 * fTemp24;
			float fRec31 = fTemp24;
			float fRec32 = fRec30[1] + fSlow0 * fTemp24;
			float fTemp25 = fRec32 + 1.4142135f * fRec31;
			float fTemp26 = fTemp22 - (fTemp25 + fSlow1 * fRec25[1] + fRec26[1]);
			fRec25[0] = fRec25[1] + fSlow3 * fTemp26;
			float fTemp27 = fRec25[1] + fSlow2 * fTemp26;
			fRec26[0] = fRec26[1] + fSlow4 * fTemp27;
			float fRec27 = fTemp27;
			float fRec28 = fRec26[1] + fSlow0 * fTemp27;
			float fTemp28 = fRec32 + fRec28;
			float fTemp29 = fRec31 + fRec27;
			float fTemp30 = 1.4142135f * fTemp29 + fTemp28;
			float fTemp31 = fTemp22 - (fTemp30 + fSlow6 * fRec33[1] + fRec34[1]);
			fRec33[0] = fRec33[1] + fSlow8 * fTemp31;
			float fTemp32 = fRec33[1] + fSlow7 * fTemp31;
			fRec34[0] = fRec34[1] + fSlow9 * fTemp32;
			float fRec35 = fTemp32;
			float fRec36 = fRec34[1] + fSlow5 * fTemp32;
			float fTemp33 = fRec36 + fTemp28;
			float fTemp34 = fRec35 + fTemp29;
			float fTemp35 = 1.4142135f * fTemp34 + fTemp33;
			float fTemp36 = fTemp22 - (fTemp35 + fSlow6 * fRec37[1] + fRec38[1]);
			fRec37[0] = fRec37[1] + fSlow8 * fTemp36;
			float fTemp37 = fRec37[1] + fSlow7 * fTemp36;
			fRec38[0] = fRec38[1] + fSlow9 * fTemp37;
			float fRec39 = fTemp37;
			float fRec40 = fRec38[1] + fSlow5 * fTemp37;
			float fTemp38 = fRec36 - (fSlow6 * fRec41[1] + fRec42[1]);
			fRec41[0] = fRec41[1] + fSlow8 * fTemp38;
			float fTemp39 = fRec41[1] + fSlow7 * fTemp38;
			fRec42[0] = fRec42[1] + fSlow9 * fTemp39;
			float fRec43 = fRec42[1] + fSlow5 * fTemp39;
			float fTemp40 = fRec32 - (fSlow1 * fRec47[1] + fRec48[1]);
			fRec47[0] = fRec47[1] + fSlow3 * fTemp40;
			float fTemp41 = fRec47[1] + fSlow2 * fTemp40;
			fRec48[0] = fRec48[1] + fSlow4 * fTemp41;
			float fRec49 = fRec48[1] + fSlow0 * fTemp41;
			float fTemp42 = fRec49 - (fSlow6 * fRec44[1] + fRec45[1]);
			fRec44[0] = fRec44[1] + fSlow8 * fTemp42;
			float fTemp43 = fRec44[1] + fSlow7 * fTemp42;
			fRec45[0] = fRec45[1] + fSlow9 * fTemp43;
			float fRec46 = fTemp43;
			output1[i0] = FAUSTFLOAT(fSlow13 * (fRec49 - 2.828427f * fRec46) + fSlow12 * tanhf(fSlow11 * fRec43) + fSlow10 * (fTemp22 - (1.4142135f * (fRec39 + fTemp34) + fRec40 + fTemp33)));
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec41[1] = fRec41[0];
			fRec42[1] = fRec42[0];
			fRec47[1] = fRec47[0];
			fRec48[1] = fRec48[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
		}
	}
};
dsp* makeFc_split()    { return new Fc_split(); }

/* link with : "" */
class Fc_crossover : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	int fSampleRate;
	float fConst0;
	float fRec0[2];
	float fRec2[2];
 public:
	Fc_crossover() {}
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
		fHslider0 = FAUSTFLOAT(0.12f);
		fHslider1 = FAUSTFLOAT(6.0f);
		fHslider2 = FAUSTFLOAT(8e+03f);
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
	virtual Fc_crossover* clone() {
		return new Fc_crossover();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider1, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(8e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(17.0f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Gap", &fHslider0, FAUSTFLOAT(0.12f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0006f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider2), 1.5676547f)));
		float fSlow3 = fSlow2 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow2 + 1.0f));
		float fSlow4 = 2.0f * fSlow3;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow1 * float(input0[i0]);
			float fTemp1 = tanhf(float((fTemp0 > 0.0f) - (fTemp0 < 0.0f)) * std::max<float>(0.0f, std::fabs(fTemp0) - fSlow0)) - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow4 * fTemp1;
			float fRec1 = fRec0[1] + fSlow3 * fTemp1;
			output0[i0] = FAUSTFLOAT(fRec1);
			float fTemp2 = fSlow1 * float(input1[i0]);
			float fTemp3 = tanhf(float((fTemp2 > 0.0f) - (fTemp2 < 0.0f)) * std::max<float>(0.0f, std::fabs(fTemp2) - fSlow0)) - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow4 * fTemp3;
			float fRec3 = fRec2[1] + fSlow3 * fTemp3;
			output1[i0] = FAUSTFLOAT(fRec3);
			fRec0[1] = fRec0[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFc_crossover()    { return new Fc_crossover(); }

class Fc_slewer : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	float fRec1[2];
	int fSampleRate;
 public:
	Fc_slewer() {}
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
		fHslider0 = FAUSTFLOAT(0.06f);
		fHslider1 = FAUSTFLOAT(6.0f);
		fHslider2 = FAUSTFLOAT(0.0f);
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
	virtual Fc_slewer* clone() {
		return new Fc_slewer();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider1, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Output", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.042f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.06f), FAUSTFLOAT(0.005f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.000595f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow2 = std::pow(1e+01f, 0.05f * float(fHslider2));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = fRec0[1] + std::max<float>(-fSlow0, std::min<float>(fSlow0, fSlow1 * float(input0[i0]) - fRec0[1]));
			output0[i0] = FAUSTFLOAT(fSlow2 * fRec0[0]);
			fRec1[0] = fRec1[1] + std::max<float>(-fSlow0, std::min<float>(fSlow0, fSlow1 * float(input1[i0]) - fRec1[1]));
			output1[i0] = FAUSTFLOAT(fSlow2 * fRec1[0]);
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFc_slewer()    { return new Fc_slewer(); }

class Fc_foldback : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fVec0[2];
	int fSampleRate;
	float fConst1;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	float fVec1[2];
	float fRec5[2];
	float fRec3[2];
 public:
	Fc_foldback() {}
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
		fConst1 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst2 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.2f);
		fHslider1 = FAUSTFLOAT(1e+01f);
		fHslider2 = FAUSTFLOAT(9e+03f);
		fHslider3 = FAUSTFLOAT(-3.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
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
	virtual Fc_foldback* clone() {
		return new Fc_foldback();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider1, FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider2, FAUSTFLOAT(9e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(17.0f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Output", &fHslider3, FAUSTFLOAT(-3.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Offset", &fHslider0, FAUSTFLOAT(0.2f), FAUSTFLOAT(-1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.002f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 2.0f * (std::fabs(0.25f * (fSlow0 + 1.0f) - std::floor(0.25f * fSlow0 + 0.75f)) + -0.25f);
		float fSlow2 = std::fabs(fSlow1 + (0.25f - std::floor(fSlow1 + 0.75f))) + -0.25f;
		float fSlow3 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider2), 1.5676547f)));
		float fSlow5 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 + 1.0f));
		float fSlow6 = 2.0f * fSlow5;
		float fSlow7 = std::pow(1e+01f, 0.05f * float(fHslider3));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow0 + fSlow3 * float(input0[i0]);
			float fTemp1 = 2.0f * (std::fabs(0.25f * (fTemp0 + 1.0f) - std::floor(0.25f * fTemp0 + 0.75f)) + -0.25f);
			float fTemp2 = std::fabs(fTemp1 + (0.25f - std::floor(fTemp1 + 0.75f))) + -0.25f - fSlow2;
			fVec0[0] = fTemp2;
			fRec2[0] = fConst1 * fRec2[1] + 4.0f * (fTemp2 - fVec0[1]);
			float fTemp3 = fRec2[0] - fRec0[1];
			fRec0[0] = fRec0[1] + fSlow6 * fTemp3;
			float fRec1 = fRec0[1] + fSlow5 * fTemp3;
			output0[i0] = FAUSTFLOAT(fSlow7 * fRec1);
			float fTemp4 = fSlow0 + fSlow3 * float(input1[i0]);
			float fTemp5 = 2.0f * (std::fabs(0.25f * (fTemp4 + 1.0f) - std::floor(0.25f * fTemp4 + 0.75f)) + -0.25f);
			float fTemp6 = fSlow2 - (std::fabs(fTemp5 + (0.25f - std::floor(fTemp5 + 0.75f))) + -0.25f);
			fVec1[0] = fTemp6;
			fRec5[0] = fConst1 * fRec5[1] - 4.0f * (fTemp6 - fVec1[1]);
			float fTemp7 = fRec5[0] - fRec3[1];
			fRec3[0] = fRec3[1] + fSlow6 * fTemp7;
			float fRec4 = fRec3[1] + fSlow5 * fTemp7;
			output1[i0] = FAUSTFLOAT(fSlow7 * fRec4);
			fVec0[1] = fVec0[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fVec1[1] = fVec1[0];
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFc_foldback()    { return new Fc_foldback(); }

class Fc_ampmod : public dsp {
 private:
	int IOTA0;
	float fVec0[8192];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	int iConst2;
	float fConst3;
	FAUSTFLOAT fHslider1;
	float fConst4;
	float fVec1[2];
	float fConst5;
	float fRec0[2];
	float fVec2[8192];
	float fVec3[2];
	float fRec1[2];
 public:
	Fc_ampmod() {}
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
		fConst5 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(0.003f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 8192; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 8192; l3 = l3 + 1) {
			fVec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec3[l4] = 0.0f;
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
	virtual Fc_ampmod* clone() {
		return new Fc_ampmod();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Late", &fHslider1, FAUSTFLOAT(0.003f), FAUSTFLOAT(0.0002f), FAUSTFLOAT(0.03f), FAUSTFLOAT(2.98e-05f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Mix", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 1.0f - fSlow0;
		float fSlow2 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider1), fConst4));
		int iSlow3 = int(std::min<float>(fConst3, fSlow2));
		int iSlow4 = std::min<int>(iConst2, std::max<int>(0, iSlow3 + 1));
		float fSlow5 = std::floor(fSlow2);
		float fSlow6 = fSlow2 - fSlow5;
		int iSlow7 = std::min<int>(iConst2, std::max<int>(0, iSlow3));
		float fSlow8 = fSlow5 + (1.0f - fSlow2);
		float fSlow9 = 5.0f * fSlow0;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fVec0[IOTA0 & 8191] = fTemp0;
			float fTemp1 = fSlow9 * fTemp0 * (fSlow8 * fVec0[(IOTA0 - iSlow7) & 8191] + fSlow6 * fVec0[(IOTA0 - iSlow4) & 8191]);
			fVec1[0] = fTemp1;
			fRec0[0] = fConst5 * fRec0[1] + fTemp1 - fVec1[1];
			output0[i0] = FAUSTFLOAT(fRec0[0] + fSlow1 * fTemp0);
			float fTemp2 = float(input1[i0]);
			fVec2[IOTA0 & 8191] = fTemp2;
			float fTemp3 = fSlow9 * fTemp2 * (fSlow8 * fVec2[(IOTA0 - iSlow7) & 8191] + fSlow6 * fVec2[(IOTA0 - iSlow4) & 8191]);
			fVec3[0] = fTemp3;
			fRec1[0] = fConst5 * fRec1[1] + fTemp3 - fVec3[1];
			output1[i0] = FAUSTFLOAT(fRec1[0] + fSlow1 * fTemp2);
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec0[1] = fRec0[0];
			fVec3[1] = fVec3[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFc_ampmod()    { return new Fc_ampmod(); }
