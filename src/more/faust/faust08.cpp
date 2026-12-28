// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

/* link with : "" */
static float Fd_triangle_faustpower2_f(float value) {
	return value * value;
}
class Fd_triangle : public dsp {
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
	FAUSTFLOAT fHslider2;
 public:
	Fd_triangle() {}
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
		fConst5 = 3242.647f / fConst0;
		fConst6 = 3675.0f / fConst0;
		fConst7 = 4240.385f / fConst0;
		fConst8 = 5011.364f / fConst0;
		fConst9 = 6125.0f / fConst0;
		fConst10 = 7875.0f / fConst0;
		fConst11 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(2.5f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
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
	virtual Fd_triangle* clone() {
		return new Fd_triangle();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(2.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0079f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 31.9f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = tanhf(fConst3 / (0.45454547f * fSlow2 * float(fSlow1 < fConst1) + 0.0001f));
		float fSlow4 = Fd_triangle_faustpower2_f(fSlow3);
		float fSlow5 = fSlow4 + (1.0f - fSlow4) * Fd_triangle_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow1)));
		float fSlow6 = std::min<float>(fSlow3 / fSlow5, 3.4028235e+38f) + 1.0f;
		float fSlow7 = float(fButton0);
		float fSlow8 = Fd_triangle_faustpower2_f(fSlow3 + 1.0f);
		float fSlow9 = std::min<float>(fConst5 * (fSlow8 / fSlow5), 3.4028235e+38f);
		float fSlow10 = std::min<float>(4.0f * (fSlow5 / fSlow8), 3.4028235e+38f);
		float fSlow11 = 26.7f * fSlow0;
		float fSlow12 = tanhf(fConst3 / (0.5f * fSlow2 * float(fSlow11 < fConst1) + 0.0001f));
		float fSlow13 = Fd_triangle_faustpower2_f(fSlow12);
		float fSlow14 = fSlow13 + (1.0f - fSlow13) * Fd_triangle_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow11)));
		float fSlow15 = std::min<float>(fSlow12 / fSlow14, 3.4028235e+38f) + 1.0f;
		float fSlow16 = Fd_triangle_faustpower2_f(fSlow12 + 1.0f);
		float fSlow17 = std::min<float>(fConst6 * (fSlow16 / fSlow14), 3.4028235e+38f);
		float fSlow18 = std::min<float>(4.0f * (fSlow14 / fSlow16), 3.4028235e+38f);
		float fSlow19 = 22.4f * fSlow0;
		float fSlow20 = tanhf(fConst3 / (0.5555556f * fSlow2 * float(fSlow19 < fConst1) + 0.0001f));
		float fSlow21 = Fd_triangle_faustpower2_f(fSlow20);
		float fSlow22 = fSlow21 + (1.0f - fSlow21) * Fd_triangle_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow19)));
		float fSlow23 = std::min<float>(fSlow20 / fSlow22, 3.4028235e+38f) + 1.0f;
		float fSlow24 = Fd_triangle_faustpower2_f(fSlow20 + 1.0f);
		float fSlow25 = std::min<float>(fConst7 * (fSlow24 / fSlow22), 3.4028235e+38f);
		float fSlow26 = std::min<float>(4.0f * (fSlow22 / fSlow24), 3.4028235e+38f);
		float fSlow27 = 17.9f * fSlow0;
		float fSlow28 = tanhf(fConst3 / (0.625f * fSlow2 * float(fSlow27 < fConst1) + 0.0001f));
		float fSlow29 = Fd_triangle_faustpower2_f(fSlow28);
		float fSlow30 = fSlow29 + (1.0f - fSlow29) * Fd_triangle_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow27)));
		float fSlow31 = std::min<float>(fSlow28 / fSlow30, 3.4028235e+38f) + 1.0f;
		float fSlow32 = Fd_triangle_faustpower2_f(fSlow28 + 1.0f);
		float fSlow33 = std::min<float>(fConst8 * (fSlow32 / fSlow30), 3.4028235e+38f);
		float fSlow34 = std::min<float>(4.0f * (fSlow30 / fSlow32), 3.4028235e+38f);
		float fSlow35 = 13.6f * fSlow0;
		float fSlow36 = tanhf(fConst3 / (0.71428573f * fSlow2 * float(fSlow35 < fConst1) + 0.0001f));
		float fSlow37 = Fd_triangle_faustpower2_f(fSlow36);
		float fSlow38 = fSlow37 + (1.0f - fSlow37) * Fd_triangle_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow35)));
		float fSlow39 = std::min<float>(fSlow36 / fSlow38, 3.4028235e+38f) + 1.0f;
		float fSlow40 = Fd_triangle_faustpower2_f(fSlow36 + 1.0f);
		float fSlow41 = std::min<float>(fConst9 * (fSlow40 / fSlow38), 3.4028235e+38f);
		float fSlow42 = std::min<float>(4.0f * (fSlow38 / fSlow40), 3.4028235e+38f);
		float fSlow43 = 9.17f * fSlow0;
		float fSlow44 = tanhf(fConst3 / (0.8333333f * fSlow2 * float(fSlow43 < fConst1) + 0.0001f));
		float fSlow45 = Fd_triangle_faustpower2_f(fSlow44);
		float fSlow46 = fSlow45 + (1.0f - fSlow45) * Fd_triangle_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow43)));
		float fSlow47 = std::min<float>(fSlow44 / fSlow46, 3.4028235e+38f) + 1.0f;
		float fSlow48 = Fd_triangle_faustpower2_f(fSlow44 + 1.0f);
		float fSlow49 = std::min<float>(fConst10 * (fSlow48 / fSlow46), 3.4028235e+38f);
		float fSlow50 = std::min<float>(4.0f * (fSlow46 / fSlow48), 3.4028235e+38f);
		float fSlow51 = 6.0f * fSlow0;
		float fSlow52 = tanhf(fConst3 / (fSlow2 * float(fSlow51 < fConst1) + 0.0001f));
		float fSlow53 = Fd_triangle_faustpower2_f(fSlow52);
		float fSlow54 = fSlow53 + (1.0f - fSlow53) * Fd_triangle_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow51)));
		float fSlow55 = std::min<float>(fSlow52 / fSlow54, 3.4028235e+38f) + 1.0f;
		float fSlow56 = Fd_triangle_faustpower2_f(fSlow52 + 1.0f);
		float fSlow57 = std::min<float>(fConst11 * (fSlow56 / fSlow54), 3.4028235e+38f);
		float fSlow58 = std::min<float>(4.0f * (fSlow54 / fSlow56), 3.4028235e+38f);
		float fSlow59 = 1.2f * float(fHslider2);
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
			fRec15[0] = fRec15[1] + fSlow58 * (fSlow57 * fTemp4 - (fRec14[1] + fSlow55 * fRec15[1]));
			output0[i0] = FAUSTFLOAT(fSlow59 * (fRec15[0] + fRec13[0] + fRec11[0] + fRec9[0] + fRec7[0] + fRec5[0] + fRec1[0]));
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
dsp* makeFd_triangle()    { return new Fd_triangle(); }

/* link with : "" */
static float Fd_wood_faustpower2_f(float value) {
	return value * value;
}
class Fd_wood : public dsp {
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
	FAUSTFLOAT fHslider3;
	float fConst7;
	float fRec7[2];
	float fRec8[2];
	float fConst8;
	float fRec9[2];
	FAUSTFLOAT fHslider4;
 public:
	Fd_wood() {}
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
		fConst5 = 2756.25f / fConst0;
		fConst6 = 3675.0f / fConst0;
		fConst7 = 5512.5f / fConst0;
		fConst8 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.09f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
		fHslider3 = FAUSTFLOAT(1.0f);
		fHslider4 = FAUSTFLOAT(0.8f);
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
	virtual Fd_wood* clone() {
		return new Fd_wood();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Hardness", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Slot", &fHslider3, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(1.6f), FAUSTFLOAT(0.0009f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(0.09f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.00058f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 8.4f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = tanhf(fConst3 / (0.25f * fSlow2 * float(fSlow1 < fConst1) + 0.0001f));
		float fSlow4 = Fd_wood_faustpower2_f(fSlow3);
		float fSlow5 = fSlow4 + (1.0f - fSlow4) * Fd_wood_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow1)));
		float fSlow6 = std::min<float>(fSlow3 / fSlow5, 3.4028235e+38f) + 1.0f;
		float fSlow7 = float(fButton0);
		float fSlow8 = 0.003f * (1.0f - float(fHslider2)) + 0.0004f;
		int iSlow9 = std::fabs(fSlow8) < 1.1920929e-07f;
		float fSlow10 = ((iSlow9) ? 0.0f : std::exp(-(fConst4 / ((iSlow9) ? 1.0f : fSlow8))));
		float fSlow11 = Fd_wood_faustpower2_f(fSlow3 + 1.0f);
		float fSlow12 = std::min<float>(fConst5 * (fSlow11 / fSlow5), 3.4028235e+38f);
		float fSlow13 = std::min<float>(4.0f * (fSlow5 / fSlow11), 3.4028235e+38f);
		float fSlow14 = 5.1f * fSlow0;
		float fSlow15 = tanhf(fConst3 / (0.33333334f * fSlow2 * float(fSlow14 < fConst1) + 0.0001f));
		float fSlow16 = Fd_wood_faustpower2_f(fSlow15);
		float fSlow17 = fSlow16 + (1.0f - fSlow16) * Fd_wood_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow14)));
		float fSlow18 = std::min<float>(fSlow15 / fSlow17, 3.4028235e+38f) + 1.0f;
		float fSlow19 = Fd_wood_faustpower2_f(fSlow15 + 1.0f);
		float fSlow20 = std::min<float>(fConst6 * (fSlow19 / fSlow17), 3.4028235e+38f);
		float fSlow21 = std::min<float>(4.0f * (fSlow17 / fSlow19), 3.4028235e+38f);
		float fSlow22 = 3.18f * fSlow0 * float(fHslider3);
		float fSlow23 = tanhf(fConst3 / (0.5f * fSlow2 * float(fSlow22 < fConst1) + 0.0001f));
		float fSlow24 = Fd_wood_faustpower2_f(fSlow23);
		float fSlow25 = fSlow24 + (1.0f - fSlow24) * Fd_wood_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow22)));
		float fSlow26 = std::min<float>(fSlow23 / fSlow25, 3.4028235e+38f) + 1.0f;
		float fSlow27 = Fd_wood_faustpower2_f(fSlow23 + 1.0f);
		float fSlow28 = std::min<float>(fConst7 * (fSlow27 / fSlow25), 3.4028235e+38f);
		float fSlow29 = std::min<float>(4.0f * (fSlow25 / fSlow27), 3.4028235e+38f);
		float fSlow30 = 2.0f * fSlow0;
		float fSlow31 = tanhf(fConst3 / (fSlow2 * float(fSlow30 < fConst1) + 0.0001f));
		float fSlow32 = Fd_wood_faustpower2_f(fSlow31);
		float fSlow33 = fSlow32 + (1.0f - fSlow32) * Fd_wood_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow30)));
		float fSlow34 = std::min<float>(fSlow31 / fSlow33, 3.4028235e+38f) + 1.0f;
		float fSlow35 = Fd_wood_faustpower2_f(fSlow31 + 1.0f);
		float fSlow36 = std::min<float>(fConst8 * (fSlow35 / fSlow33), 3.4028235e+38f);
		float fSlow37 = std::min<float>(4.0f * (fSlow33 / fSlow35), 3.4028235e+38f);
		float fSlow38 = 2.0f * float(fHslider4);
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
			output0[i0] = FAUSTFLOAT(fSlow38 * (fRec9[0] + fRec7[0] + fRec5[0] + fRec1[0]));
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
dsp* makeFd_wood()    { return new Fd_wood(); }

class Fd_zapSIG0 {
  private:
	int iVec0[2];
	int iRec0[2];
  public:
	int getNumInputsFd_zapSIG0() {
		return 0;
	}
	int getNumOutputsFd_zapSIG0() {
		return 1;
	}
	void instanceInitFd_zapSIG0(int sample_rate) {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec0[l1] = 0;
		}
	}
	void fillFd_zapSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec0[0] = 1;
			iRec0[0] = (iVec0[1] + iRec0[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec0[0]));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
		}
	}
};
static Fd_zapSIG0* newFd_zapSIG0() { return (Fd_zapSIG0*)new Fd_zapSIG0(); }
static void deleteFd_zapSIG0(Fd_zapSIG0* dsp) { delete dsp; }
static float ftbl0Fd_zapSIG0[65536];
class Fd_zap : public dsp {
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
	float fRec4[2];
	FAUSTFLOAT fHslider4;
 public:
	Fd_zap() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fd_zapSIG0* sig0 = newFd_zapSIG0();
		sig0->instanceInitFd_zapSIG0(sample_rate);
		sig0->fillFd_zapSIG0(65536, ftbl0Fd_zapSIG0);
		deleteFd_zapSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = 1.0f / std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.03f);
		fHslider1 = FAUSTFLOAT(24.0f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.14f);
		fHslider4 = FAUSTFLOAT(0.8f);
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
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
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
	virtual Fd_zap* clone() {
		return new Fd_zap();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Range", &fHslider1, FAUSTFLOAT(24.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.058f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider0, FAUSTFLOAT(0.03f), FAUSTFLOAT(0.005f), FAUSTFLOAT(0.4f), FAUSTFLOAT(0.000395f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider3, FAUSTFLOAT(0.14f), FAUSTFLOAT(0.03f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00097f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		int iSlow7 = std::fabs(fSlow6) < 1.1920929e-07f;
		float fSlow8 = ((iSlow7) ? 0.0f : std::exp(-(fConst0 / ((iSlow7) ? 1.0f : fSlow6))));
		float fSlow9 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec1[0] = 1;
			int iTemp0 = 1 - iVec1[1];
			fVec2[0] = fSlow0;
			float fTemp1 = fSlow0 - fVec2[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec3[1]) ? 0.0f : fSlow3);
			fRec3[0] = fTemp2 * (1.0f - fTemp3) + fRec3[1] * fTemp3;
			float fTemp4 = fSlow5 * (fSlow4 * fRec3[0] + 0.5f);
			float fTemp5 = 1.0737418e+09f * (fTemp4 - std::rint(fTemp4));
			float fTemp6 = std::floor(fTemp5);
			int iTemp7 = iRec2[1] + int(16777216.0f * (fTemp5 - fTemp6));
			iRec1[0] = ((iTemp0) ? 0 : (iRec1[1] + int(fTemp6) + (iTemp7 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp7 & 16777215);
			float fTemp8 = ((fTemp2 > fRec4[1]) ? 0.0f : fSlow8);
			fRec4[0] = fTemp2 * (1.0f - fTemp8) + fRec4[1] * fTemp8;
			output0[i0] = FAUSTFLOAT(fSlow9 * fRec4[0] * ftbl0Fd_zapSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec1[0] >> 6)), 65535))]);
			iVec1[1] = iVec1[0];
			fVec2[1] = fVec2[0];
			fRec3[1] = fRec3[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fRec4[1] = fRec4[0];
		}
	}
};
dsp* makeFd_zap()    { return new Fd_zap(); }

class Fd_glitch : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec1[2];
	int iRec2[2];
	float fVec1[2];
	FAUSTFLOAT fButton0;
	float fVec2[2];
	int iRec4[2];
	float fRec3[2];
	float fRec11[2];
	FAUSTFLOAT fHslider1;
	int iRec9[2];
	int iRec10[2];
	int iRec12[2];
	float fRec15[2];
	float fConst2;
	int iRec13[2];
	int iRec14[2];
	float fRec18[2];
	float fConst3;
	int iRec16[2];
	int iRec17[2];
	float fRec20[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fRec19[2];
	float fRec0[2];
	FAUSTFLOAT fHslider4;
 public:
	Fd_glitch() {}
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
		fConst2 = 7.0f / fConst0;
		fConst3 = 3.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.4e+04f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(0.05f);
		fHslider4 = FAUSTFLOAT(0.8f);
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
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec4[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec11[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec9[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec10[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec12[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec15[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec13[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec14[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec18[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec16[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec17[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec20[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec19[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec0[l19] = 0.0f;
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
	virtual Fd_glitch* clone() {
		return new Fd_glitch();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider3, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.005f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.000595f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Chaos", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Rate", &fHslider0, FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(4e+04f), FAUSTFLOAT(38.5f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = fConst1 * float(fHslider0);
		float fSlow1 = 1.0737418e+09f * (fSlow0 - std::rint(fSlow0));
		float fSlow2 = std::floor(fSlow1);
		int iSlow3 = int(16777216.0f * (fSlow1 - fSlow2));
		int iSlow4 = int(fSlow2);
		float fSlow5 = float(fButton0);
		float fSlow6 = float(fHslider1);
		float fSlow7 = fConst1 * fSlow6;
		float fSlow8 = fConst2 * fSlow6;
		float fSlow9 = fConst3 * fSlow6;
		float fSlow10 = 2.0f * float(fHslider2);
		float fSlow11 = float(fHslider3);
		float fSlow12 = 0.7f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec2[1];
			iRec1[0] = ((iTemp0) ? 0 : (iSlow4 + iRec1[1] + (iTemp1 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec1[0] >> 6);
			fVec1[0] = fTemp2;
			fVec2[0] = fSlow5;
			float fTemp3 = fSlow5 - fVec2[1];
			float fTemp4 = fTemp3 * float(fTemp3 > 0.0f);
			int iTemp5 = int(fTemp4);
			int iTemp6 = 1103515245 * (iRec4[1] + 12345);
			int iTemp7 = 1103515245 * (iTemp6 + 12345);
			int iTemp8 = 1103515245 * (iTemp7 + 12345);
			int iTemp9 = 1103515245 * (iTemp8 + 12345);
			int iTemp10 = 1103515245 * (iTemp9 + 12345);
			int iTemp11 = 1103515245 * (iTemp10 + 12345);
			int iTemp12 = 1103515245 * (iTemp11 + 12345);
			iRec4[0] = 1103515245 * (iTemp12 + 12345);
			int iRec5 = iTemp12;
			int iRec6 = iTemp11;
			int iRec7 = iTemp10;
			int iRec8 = iTemp9;
			fRec3[0] = ((iTemp5) ? 0.5f * (4.656613e-10f * float(iRec7) + 1.0f) : fRec3[1]);
			int iTemp13 = int(2.99f * fRec3[0]);
			fRec11[0] = ((iTemp5) ? 0.5f * (4.656613e-10f * float(iRec4[0]) + 1.0f) : fRec11[1]);
			float fTemp14 = fSlow7 * (std::floor(8.0f * fRec11[0]) + 1.0f);
			float fTemp15 = 1.0737418e+09f * (fTemp14 - std::rint(fTemp14));
			float fTemp16 = std::floor(fTemp15);
			int iTemp17 = iRec10[1] + int(16777216.0f * (fTemp15 - fTemp16));
			iRec9[0] = ((iTemp0) ? 0 : (iRec9[1] + int(fTemp16) + (iTemp17 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp0) ? 0 : iTemp17 & 16777215);
			iRec12[0] = 1103515245 * iRec12[1] + 12345;
			fRec15[0] = ((iTemp5) ? 0.5f * (4.656613e-10f * float(iRec6) + 1.0f) : fRec15[1]);
			float fTemp18 = fSlow8 * fRec15[0];
			float fTemp19 = 1.0737418e+09f * (fTemp18 - std::rint(fTemp18));
			float fTemp20 = std::floor(fTemp19);
			int iTemp21 = iRec14[1] + int(16777216.0f * (fTemp19 - fTemp20));
			iRec13[0] = ((iTemp0) ? 0 : (iRec13[1] + int(fTemp20) + (iTemp21 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp0) ? 0 : iTemp21 & 16777215);
			float fTemp22 = 5.9604645e-08f * float(iRec13[0] >> 6);
			fRec18[0] = ((iTemp5) ? 0.5f * (4.656613e-10f * float(iRec5) + 1.0f) : fRec18[1]);
			float fTemp23 = fSlow9 * (4.0f * fRec18[0] + 1.0f);
			float fTemp24 = 1.0737418e+09f * (fTemp23 - std::rint(fTemp23));
			float fTemp25 = std::floor(fTemp24);
			int iTemp26 = iRec17[1] + int(16777216.0f * (fTemp24 - fTemp25));
			iRec16[0] = ((iTemp0) ? 0 : (iRec16[1] + int(fTemp25) + (iTemp26 >> 24)) & 1073741823);
			iRec17[0] = ((iTemp0) ? 0 : iTemp26 & 16777215);
			float fTemp27 = 5.9604645e-08f * float(iRec16[0] >> 6) + 2.0f * std::sin(6.2831855f * (fTemp22 - std::floor(fTemp22)));
			fRec20[0] = ((iTemp5) ? 0.5f * (4.656613e-10f * float(iRec8) + 1.0f) : fRec20[1]);
			float fTemp28 = fSlow11 * (fSlow10 * fRec20[0] + 0.3f);
			int iTemp29 = std::fabs(fTemp28) < 1.1920929e-07f;
			float fTemp30 = ((fTemp4 > fRec19[1]) ? 0.0f : ((iTemp29) ? 0.0f : std::exp(-(fConst1 / ((iTemp29) ? 1.0f : fTemp28)))));
			fRec19[0] = fTemp4 * (1.0f - fTemp30) + fRec19[1] * fTemp30;
			fRec0[0] = ((float((5.9604645e-08f * (fTemp2 - fVec1[1])) < 0.0f) > 0.5f) ? fRec19[0] * ((iTemp13 >= 2) ? std::sin(6.2831855f * (fTemp27 - std::floor(fTemp27))) : ((iTemp13 >= 1) ? 4.656613e-10f * float(iRec12[0]) : 2.0f * float((5.9604645e-08f * float(iRec9[0] >> 6)) <= 0.5f) + -1.0f)) : fRec0[1]);
			output0[i0] = FAUSTFLOAT(fSlow12 * fRec0[0]);
			iVec0[1] = iVec0[0];
			iRec1[1] = iRec1[0];
			iRec2[1] = iRec2[0];
			fVec1[1] = fVec1[0];
			fVec2[1] = fVec2[0];
			iRec4[1] = iRec4[0];
			fRec3[1] = fRec3[0];
			fRec11[1] = fRec11[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			iRec12[1] = iRec12[0];
			fRec15[1] = fRec15[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			fRec18[1] = fRec18[0];
			iRec16[1] = iRec16[0];
			iRec17[1] = iRec17[0];
			fRec20[1] = fRec20[0];
			fRec19[1] = fRec19[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFd_glitch()    { return new Fd_glitch(); }

/* link with : "" */
class Fd_boomSIG0 {
  private:
	int iVec2[2];
	int iRec7[2];
  public:
	int getNumInputsFd_boomSIG0() {
		return 0;
	}
	int getNumOutputsFd_boomSIG0() {
		return 1;
	}
	void instanceInitFd_boomSIG0(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec2[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec7[l9] = 0;
		}
	}
	void fillFd_boomSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec7[0] = (iVec2[1] + iRec7[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec7[0]));
			iVec2[1] = iVec2[0];
			iRec7[1] = iRec7[0];
		}
	}
};
static Fd_boomSIG0* newFd_boomSIG0() { return (Fd_boomSIG0*)new Fd_boomSIG0(); }
static void deleteFd_boomSIG0(Fd_boomSIG0* dsp) { delete dsp; }
static float ftbl0Fd_boomSIG0[65536];
class Fd_boom : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	float fConst2;
	float fRec4[2];
	float fConst3;
	int iRec6[2];
	float fRec5[4];
	float fRec1[2];
	float fRec2[2];
	float fConst4;
	float fRec10[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider2;
	float fRec11[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	int IOTA0;
	float fVec3[4096];
	int iConst6;
	int iConst7;
 public:
	Fd_boom() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fd_boomSIG0* sig0 = newFd_boomSIG0();
		sig0->instanceInitFd_boomSIG0(sample_rate);
		sig0->fillFd_boomSIG0(65536, ftbl0Fd_boomSIG0);
		deleteFd_boomSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = std::exp(-(4.0f / fConst0));
		fConst3 = 3.1415927f / fConst0;
		fConst4 = std::exp(-(11.111111f / fConst0));
		fConst5 = 0.25f / fConst0;
		iConst6 = int(0.013f * fConst0);
		iConst7 = int(0.019f * fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.7f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(1.6f);
		fHslider3 = FAUSTFLOAT(1.5f);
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
			fRec4[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec6[l4] = 0;
		}
		for (int l5 = 0; l5 < 4; l5 = l5 + 1) {
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec2[l7] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec10[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec8[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec9[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec11[l13] = 0.0f;
		}
		IOTA0 = 0;
		for (int l14 = 0; l14 < 4096; l14 = l14 + 1) {
			fVec3[l14] = 0.0f;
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
	virtual Fd_boom* clone() {
		return new Fd_boom();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider2, FAUSTFLOAT(1.6f), FAUSTFLOAT(0.3f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0057f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Rubble", &fHslider0, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00395f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Dirt", &fHslider3, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		int iSlow2 = std::fabs(fSlow1) < 1.1920929e-07f;
		float fSlow3 = ((iSlow2) ? 0.0f : std::exp(-(fConst1 / ((iSlow2) ? 1.0f : fSlow1))));
		float fSlow4 = fConst5 * float(fHslider1);
		float fSlow5 = float(fHslider2);
		int iSlow6 = std::fabs(fSlow5) < 1.1920929e-07f;
		float fSlow7 = ((iSlow6) ? 0.0f : std::exp(-(fConst1 / ((iSlow6) ? 1.0f : fSlow5))));
		float fSlow8 = float(fHslider3) + 1.0f;
		float fSlow9 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec1[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? 0.0f : fSlow3);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			float fTemp3 = ((fTemp1 > fRec4[1]) ? 0.0f : fConst2);
			fRec4[0] = fTemp1 * (1.0f - fTemp3) + fRec4[1] * fTemp3;
			float fTemp4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * (3e+03f * fRec4[0] + 2e+02f), 1.5676547f)));
			float fTemp5 = fTemp4 + 1.4142135f;
			iRec6[0] = 1103515245 * iRec6[1] + 12345;
			fRec5[0] = 0.5221894f * fRec5[3] + 4.656613e-10f * float(iRec6[0]) + 2.494956f * fRec5[1] - 2.0172658f * fRec5[2];
			float fTemp6 = 0.095993534f * fRec5[1] + 0.004408786f * fRec5[3];
			float fTemp7 = 0.049922034f * fRec5[0] + 0.0506127f * fRec5[2];
			float fTemp8 = fTemp4 * (fTemp7 - (fTemp6 + fTemp5 * fRec1[1] + fRec2[1])) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp4 * fTemp5 + 1.0f));
			fRec1[0] = fRec1[1] + 2.0f * fTemp8;
			float fTemp9 = fRec1[1] + fTemp8;
			float fTemp10 = fTemp4 * fTemp9;
			fRec2[0] = fRec2[1] + 2.0f * fTemp10;
			float fRec3 = fRec2[1] + fTemp10;
			int iTemp11 = 1 - iVec0[1];
			float fTemp12 = ((fTemp1 > fRec10[1]) ? 0.0f : fConst4);
			fRec10[0] = fTemp1 * (1.0f - fTemp12) + fRec10[1] * fTemp12;
			float fTemp13 = fSlow4 * (2.0f * fRec10[0] + 1.0f);
			float fTemp14 = 1.0737418e+09f * (fTemp13 - std::rint(fTemp13));
			float fTemp15 = std::floor(fTemp14);
			int iTemp16 = iRec9[1] + int(16777216.0f * (fTemp14 - fTemp15));
			iRec8[0] = ((iTemp11) ? 0 : (iRec8[1] + int(fTemp15) + (iTemp16 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp11) ? 0 : iTemp16 & 16777215);
			float fTemp17 = ((fTemp1 > fRec11[1]) ? 0.0f : fSlow7);
			fRec11[0] = fTemp1 * (1.0f - fTemp17) + fRec11[1] * fTemp17;
			float fTemp18 = fSlow9 * tanhf(fSlow8 * (1.4f * fRec11[0] * ftbl0Fd_boomSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec8[0] >> 6)), 65535))] + 2.0f * fRec3 * fRec0[0]));
			fVec3[IOTA0 & 4095] = fTemp18;
			output0[i0] = FAUSTFLOAT(fTemp18 + 0.7f * fVec3[(IOTA0 - iConst6) & 4095]);
			output1[i0] = FAUSTFLOAT(fTemp18 + 0.7f * fVec3[(IOTA0 - iConst7) & 4095]);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			fRec0[1] = fRec0[0];
			fRec4[1] = fRec4[0];
			iRec6[1] = iRec6[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec5[j0] = fRec5[j0 - 1];
			}
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec10[1] = fRec10[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fRec11[1] = fRec11[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFd_boom()    { return new Fd_boom(); }

/* link with : "" */
static float Fd_stomp2_faustpower2_f(float value) {
	return value * value;
}
class Fd_stomp2 : public dsp {
 private:
	int iVec0[2];
	int fSampleRate;
	int iConst4;
	int iConst5;
	int iRec3[2];
	int iRec4[2];
	float fVec1[2];
	float fVec2[2];
	int iRec5[2];
	float fRec2[2];
	int iRec6[2];
	FAUSTFLOAT fButton0;
	float fVec3[2];
	float fConst6;
	float fRec8[2];
	FAUSTFLOAT fHslider0;
	float fConst8;
	float fConst9;
	float fRec0[2];
	float fRec9[2];
	FAUSTFLOAT fHslider1;
	float fConst10;
	float fConst11;
	float fConst12;
	float fConst13;
	float fConst14;
	float fRec11[2];
	float fVec4[2];
	float fConst16;
	float fConst17;
	float fRec10[2];
	float fRec12[2];
	float fConst18;
	float fConst19;
	float fConst20;
	float fConst21;
	float fConst23;
	float fConst24;
	float fRec13[2];
	float fRec14[2];
	float fConst25;
	FAUSTFLOAT fHslider2;
	float fConst26;
	float fConst27;
	float fRec15[2];
	FAUSTFLOAT fHslider3;
 public:
	Fd_stomp2() {}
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
		float fConst1 = 7e+02f / fConst0;
		float fConst2 = 1.0737418e+09f * (fConst1 - std::rint(fConst1));
		float fConst3 = std::floor(fConst2);
		iConst4 = int(16777216.0f * (fConst2 - fConst3));
		iConst5 = int(fConst3);
		fConst6 = std::exp(-(6.6666665f / fConst0));
		float fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(6283.1855f / fConst0, 1.5676547f)));
		fConst8 = std::min<float>(3.4028235e+38f, 1.0f / (fConst7 + 1.0f));
		fConst9 = 2.0f * fConst7 * fConst8;
		fConst10 = 5.969026f / fConst0;
		fConst11 = tanhf(69.07755f / fConst0);
		fConst12 = Fd_stomp2_faustpower2_f(fConst11);
		fConst13 = 1.0f - fConst12;
		fConst14 = std::exp(-(2.5e+02f / fConst0));
		float fConst15 = Fd_stomp2_faustpower2_f(fConst11 + 1.0f);
		fConst16 = 11025.0f * (fConst15 / fConst0);
		fConst17 = 4.0f / fConst15;
		fConst18 = 2.4190264f / fConst0;
		fConst19 = tanhf(34.538776f / fConst0);
		fConst20 = Fd_stomp2_faustpower2_f(fConst19);
		fConst21 = 1.0f - fConst20;
		float fConst22 = Fd_stomp2_faustpower2_f(fConst19 + 1.0f);
		fConst23 = 2.205e+04f * (fConst22 / fConst0);
		fConst24 = 4.0f / fConst22;
		fConst25 = 1.5707964f / fConst0;
		fConst26 = 3.4538777f / fConst0;
		fConst27 = 33075.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.18f);
		fHslider3 = FAUSTFLOAT(0.8f);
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
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec5[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec6[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec8[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec0[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec9[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec11[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fVec4[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec10[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec12[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec13[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec14[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec15[l18] = 0.0f;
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
	virtual Fd_stomp2* clone() {
		return new Fd_stomp2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Floor", &fHslider2, FAUSTFLOAT(0.18f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Dust", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow3 = fConst12 + fConst13 * Fd_stomp2_faustpower2_f(std::sin(fConst10 * fSlow2));
		float fSlow4 = std::min<float>(fConst11 / fSlow3, 3.4028235e+38f) + 1.0f;
		float fSlow5 = 4.656613e-10f * std::min<float>(fConst16 / fSlow3, 3.4028235e+38f);
		float fSlow6 = std::min<float>(fConst17 * fSlow3, 3.4028235e+38f);
		float fSlow7 = fConst20 + fConst21 * Fd_stomp2_faustpower2_f(std::sin(fConst18 * fSlow2));
		float fSlow8 = std::min<float>(fConst19 / fSlow7, 3.4028235e+38f) + 1.0f;
		float fSlow9 = 4.656613e-10f * std::min<float>(fConst23 / fSlow7, 3.4028235e+38f);
		float fSlow10 = std::min<float>(fConst24 * fSlow7, 3.4028235e+38f);
		float fSlow11 = tanhf(fConst26 / float(fHslider2));
		float fSlow12 = Fd_stomp2_faustpower2_f(fSlow11);
		float fSlow13 = fSlow12 + (1.0f - fSlow12) * Fd_stomp2_faustpower2_f(std::sin(fConst25 * fSlow2));
		float fSlow14 = std::min<float>(fSlow11 / fSlow13, 3.4028235e+38f) + 1.0f;
		float fSlow15 = Fd_stomp2_faustpower2_f(fSlow11 + 1.0f);
		float fSlow16 = 4.656613e-10f * std::min<float>(fConst27 * (fSlow15 / fSlow13), 3.4028235e+38f);
		float fSlow17 = std::min<float>(4.0f * (fSlow13 / fSlow15), 3.4028235e+38f);
		float fSlow18 = 0.9f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iConst4 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iConst5 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec3[0] >> 6);
			fVec1[0] = fTemp2;
			float fTemp3 = fTemp2 - fVec1[1];
			fVec2[0] = fTemp3;
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp4 = float(iRec5[0]);
			fRec2[0] = ((((5.9604645e-08f * fVec2[1]) <= 0.0f) & ((5.9604645e-08f * fTemp3) > 0.0f)) ? 4.656613e-10f * fTemp4 : fRec2[1]);
			float fTemp5 = 0.5f * (fRec2[0] + 1.0f);
			int iTemp6 = 1103515245 * (iRec6[1] + 12345);
			iRec6[0] = 1103515245 * (iTemp6 + 12345);
			int iRec7 = iTemp6;
			fVec3[0] = fSlow0;
			float fTemp7 = fSlow0 - fVec3[1];
			float fTemp8 = fTemp7 * float(fTemp7 > 0.0f);
			float fTemp9 = ((fTemp8 > fRec8[1]) ? 0.0f : fConst6);
			fRec8[0] = fTemp8 * (1.0f - fTemp9) + fRec8[1] * fTemp9;
			float fTemp10 = fSlow1 * fRec8[0] * float(iRec7) * float(((5.9604645e-08f * fTemp2) >= fTemp5) * ((5.9604645e-08f * fVec1[1]) < fTemp5)) - fRec0[1];
			fRec0[0] = fRec0[1] + fConst9 * fTemp10;
			float fRec1 = fConst8 * fTemp10;
			fRec9[0] = fRec9[1] + fRec10[1];
			float fTemp11 = ((fTemp8 > fRec11[1]) ? 0.0f : fConst14);
			fRec11[0] = fTemp8 * (1.0f - fTemp11) + fRec11[1] * fTemp11;
			float fTemp12 = fRec11[0] * fTemp4;
			fVec4[0] = fTemp12;
			float fTemp13 = fTemp12 + fVec4[1];
			fRec10[0] = fRec10[1] + fSlow6 * (fSlow5 * fTemp13 - (fRec9[1] + fSlow4 * fRec10[1]));
			fRec12[0] = fRec12[1] + fRec13[1];
			fRec13[0] = fRec13[1] + fSlow10 * (fSlow9 * fTemp13 - (fRec12[1] + fSlow8 * fRec13[1]));
			fRec14[0] = fRec14[1] + fRec15[1];
			fRec15[0] = fRec15[1] + fSlow17 * (fSlow16 * fTemp13 - (fRec14[1] + fSlow14 * fRec15[1]));
			output0[i0] = FAUSTFLOAT(tanhf(fSlow18 * (fRec15[0] + fRec13[0] + fRec10[0] + fRec1)));
			iVec0[1] = iVec0[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec1[1] = fVec1[0];
			fVec2[1] = fVec2[0];
			iRec5[1] = iRec5[0];
			fRec2[1] = fRec2[0];
			iRec6[1] = iRec6[0];
			fVec3[1] = fVec3[0];
			fRec8[1] = fRec8[0];
			fRec0[1] = fRec0[0];
			fRec9[1] = fRec9[0];
			fRec11[1] = fRec11[0];
			fVec4[1] = fVec4[0];
			fRec10[1] = fRec10[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
		}
	}
};
dsp* makeFd_stomp2()    { return new Fd_stomp2(); }

class Fd_snap : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int IOTA0;
	float fVec1[16384];
	float fConst2;
	float fRec3[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst3;
	float fRec4[2];
	int iRec5[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider4;
 public:
	Fd_snap() {}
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
		fConst1 = 25.132742f / fConst0;
		fConst2 = std::exp(-(666.6667f / fConst0));
		fConst3 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(3.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.018f);
		fHslider3 = FAUSTFLOAT(0.02f);
		fHslider4 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 16384; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec3[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec4[l3] = 0.0f;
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
	virtual Fd_snap* clone() {
		return new Fd_snap();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Slide", &fHslider2, FAUSTFLOAT(0.018f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.06f), FAUSTFLOAT(6e-05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider3, FAUSTFLOAT(0.02f), FAUSTFLOAT(0.005f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.000195f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider1, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.8f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0092f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		int iSlow6 = int(fConst0 * float(fHslider2));
		float fSlow7 = float(fHslider3);
		int iSlow8 = std::fabs(fSlow7) < 1.1920929e-07f;
		float fSlow9 = ((iSlow8) ? 0.0f : std::exp(-(fConst3 / ((iSlow8) ? 1.0f : fSlow7))));
		float fSlow10 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * (fSlow1 + fSlow0) + 1.0f));
		float fSlow11 = 2.0f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow5;
			float fTemp0 = fSlow5 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			fVec1[IOTA0 & 16383] = fTemp1;
			float fTemp2 = ((fTemp1 > fRec3[1]) ? 0.0f : fConst2);
			fRec3[0] = fTemp1 * (1.0f - fTemp2) + fRec3[1] * fTemp2;
			float fTemp3 = fVec1[(IOTA0 - iSlow6) & 16383];
			float fTemp4 = ((fTemp3 > fRec4[1]) ? 0.0f : fSlow9);
			fRec4[0] = fTemp3 * (1.0f - fTemp4) + fRec4[1] * fTemp4;
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp5 = fRec0[1] + fSlow10 * (4.656613e-10f * float(iRec5[0]) * (fRec4[0] + 0.5f * fRec3[0]) - fSlow4 * (fSlow1 * fRec0[1] + fSlow4 * (fSlow3 * fRec0[1] + fRec1[1])));
			fRec0[0] = 2.0f * fTemp5 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow3 * fTemp5) - fRec1[1];
			float fRec2 = fSlow4 * fTemp5;
			output0[i0] = FAUSTFLOAT(fSlow11 * fRec2);
			fVec0[1] = fVec0[0];
			IOTA0 = IOTA0 + 1;
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			iRec5[1] = iRec5[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFd_snap()    { return new Fd_snap(); }

class Fd_gong : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iVec1[2];
	float fVec2[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	float fConst1;
	FAUSTFLOAT fHslider2;
	float fConst2;
	int iRec1[2];
	int iRec2[2];
	float fConst3;
	float fConst4;
	int iRec3[2];
	int iRec4[2];
	float fConst5;
	float fConst6;
	int iRec5[2];
	int iRec6[2];
	float fConst7;
	float fConst8;
	int iRec7[2];
	int iRec8[2];
	float fConst9;
	float fConst10;
	int iRec9[2];
	int iRec10[2];
	float fConst11;
	float fConst12;
	int iRec11[2];
	int iRec12[2];
	float fConst13;
	float fConst14;
	int iRec13[2];
	int iRec14[2];
	float fConst15;
	float fConst16;
	int iRec15[2];
	int iRec16[2];
	float fConst17;
	float fConst18;
	int iRec17[2];
	int iRec18[2];
	float fConst19;
	float fConst20;
	float fConst21;
	int iRec19[2];
	int iRec20[2];
	FAUSTFLOAT fHslider3;
 public:
	Fd_gong() {}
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
		fConst1 = 0.30769232f * fConst0;
		fConst2 = 4.559f / fConst0;
		fConst3 = 0.33333334f * fConst0;
		fConst4 = 4.024f / fConst0;
		fConst5 = 0.36363637f * fConst0;
		fConst6 = 3.51f / fConst0;
		fConst7 = 0.4f * fConst0;
		fConst8 = 3.017f / fConst0;
		fConst9 = 0.44444445f * fConst0;
		fConst10 = 2.545f / fConst0;
		fConst11 = 0.5f * fConst0;
		fConst12 = 2.094f / fConst0;
		fConst13 = 0.5714286f * fConst0;
		fConst14 = 1.664f / fConst0;
		fConst15 = 0.6666667f * fConst0;
		fConst16 = 1.255f / fConst0;
		fConst17 = 0.8f * fConst0;
		fConst18 = 0.867f / fConst0;
		fConst19 = std::max<float>(1.0f, 0.002f * fConst0);
		fConst20 = 1.0f / fConst19;
		fConst21 = 0.5f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.09f);
		fHslider1 = FAUSTFLOAT(4.0f);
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
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec1[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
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
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec17[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec18[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iRec19[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			iRec20[l23] = 0;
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
	virtual Fd_gong* clone() {
		return new Fd_gong();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Swell", &fHslider0, FAUSTFLOAT(0.09f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0003f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0115f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fHslider0);
		float fSlow2 = std::max<float>(1.0f, fConst0 * (9.0f * fSlow1 + 0.002f));
		float fSlow3 = 1.0f / fSlow2;
		float fSlow4 = float(fHslider1);
		float fSlow5 = 1.0f / std::max<float>(1.0f, fConst1 * fSlow4);
		float fSlow6 = float(fHslider2);
		float fSlow7 = fConst2 * fSlow6;
		float fSlow8 = 1.0737418e+09f * (fSlow7 - std::rint(fSlow7));
		float fSlow9 = std::floor(fSlow8);
		int iSlow10 = int(16777216.0f * (fSlow8 - fSlow9));
		int iSlow11 = int(fSlow9);
		float fSlow12 = std::max<float>(1.0f, fConst0 * (8.0f * fSlow1 + 0.002f));
		float fSlow13 = 1.0f / fSlow12;
		float fSlow14 = 1.0f / std::max<float>(1.0f, fConst3 * fSlow4);
		float fSlow15 = fConst4 * fSlow6;
		float fSlow16 = 1.0737418e+09f * (fSlow15 - std::rint(fSlow15));
		float fSlow17 = std::floor(fSlow16);
		int iSlow18 = int(16777216.0f * (fSlow16 - fSlow17));
		int iSlow19 = int(fSlow17);
		float fSlow20 = std::max<float>(1.0f, fConst0 * (7.0f * fSlow1 + 0.002f));
		float fSlow21 = 1.0f / fSlow20;
		float fSlow22 = 1.0f / std::max<float>(1.0f, fConst5 * fSlow4);
		float fSlow23 = fConst6 * fSlow6;
		float fSlow24 = 1.0737418e+09f * (fSlow23 - std::rint(fSlow23));
		float fSlow25 = std::floor(fSlow24);
		int iSlow26 = int(16777216.0f * (fSlow24 - fSlow25));
		int iSlow27 = int(fSlow25);
		float fSlow28 = std::max<float>(1.0f, fConst0 * (6.0f * fSlow1 + 0.002f));
		float fSlow29 = 1.0f / fSlow28;
		float fSlow30 = 1.0f / std::max<float>(1.0f, fConst7 * fSlow4);
		float fSlow31 = fConst8 * fSlow6;
		float fSlow32 = 1.0737418e+09f * (fSlow31 - std::rint(fSlow31));
		float fSlow33 = std::floor(fSlow32);
		int iSlow34 = int(16777216.0f * (fSlow32 - fSlow33));
		int iSlow35 = int(fSlow33);
		float fSlow36 = std::max<float>(1.0f, fConst0 * (5.0f * fSlow1 + 0.002f));
		float fSlow37 = 1.0f / fSlow36;
		float fSlow38 = 1.0f / std::max<float>(1.0f, fConst9 * fSlow4);
		float fSlow39 = fConst10 * fSlow6;
		float fSlow40 = 1.0737418e+09f * (fSlow39 - std::rint(fSlow39));
		float fSlow41 = std::floor(fSlow40);
		int iSlow42 = int(16777216.0f * (fSlow40 - fSlow41));
		int iSlow43 = int(fSlow41);
		float fSlow44 = std::max<float>(1.0f, fConst0 * (4.0f * fSlow1 + 0.002f));
		float fSlow45 = 1.0f / fSlow44;
		float fSlow46 = 1.0f / std::max<float>(1.0f, fConst11 * fSlow4);
		float fSlow47 = fConst12 * fSlow6;
		float fSlow48 = 1.0737418e+09f * (fSlow47 - std::rint(fSlow47));
		float fSlow49 = std::floor(fSlow48);
		int iSlow50 = int(16777216.0f * (fSlow48 - fSlow49));
		int iSlow51 = int(fSlow49);
		float fSlow52 = std::max<float>(1.0f, fConst0 * (3.0f * fSlow1 + 0.002f));
		float fSlow53 = 1.0f / fSlow52;
		float fSlow54 = 1.0f / std::max<float>(1.0f, fConst13 * fSlow4);
		float fSlow55 = fConst14 * fSlow6;
		float fSlow56 = 1.0737418e+09f * (fSlow55 - std::rint(fSlow55));
		float fSlow57 = std::floor(fSlow56);
		int iSlow58 = int(16777216.0f * (fSlow56 - fSlow57));
		int iSlow59 = int(fSlow57);
		float fSlow60 = std::max<float>(1.0f, fConst0 * (2.0f * fSlow1 + 0.002f));
		float fSlow61 = 1.0f / fSlow60;
		float fSlow62 = 1.0f / std::max<float>(1.0f, fConst15 * fSlow4);
		float fSlow63 = fConst16 * fSlow6;
		float fSlow64 = 1.0737418e+09f * (fSlow63 - std::rint(fSlow63));
		float fSlow65 = std::floor(fSlow64);
		int iSlow66 = int(16777216.0f * (fSlow64 - fSlow65));
		int iSlow67 = int(fSlow65);
		float fSlow68 = std::max<float>(1.0f, fConst0 * (fSlow1 + 0.002f));
		float fSlow69 = 1.0f / fSlow68;
		float fSlow70 = 1.0f / std::max<float>(1.0f, fConst17 * fSlow4);
		float fSlow71 = fConst18 * fSlow6;
		float fSlow72 = 1.0737418e+09f * (fSlow71 - std::rint(fSlow71));
		float fSlow73 = std::floor(fSlow72);
		int iSlow74 = int(16777216.0f * (fSlow72 - fSlow73));
		int iSlow75 = int(fSlow73);
		float fSlow76 = 1.0f / std::max<float>(1.0f, fConst0 * fSlow4);
		float fSlow77 = fConst21 * fSlow6;
		float fSlow78 = 1.0737418e+09f * (fSlow77 - std::rint(fSlow77));
		float fSlow79 = std::floor(fSlow78);
		int iSlow80 = int(16777216.0f * (fSlow78 - fSlow79));
		int iSlow81 = int(fSlow79);
		float fSlow82 = 0.35f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iVec1[0] = 1;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			fVec2[0] = fTemp1;
			iRec0[0] = (iRec0[1] + (iRec0[1] > 0)) * (fTemp1 <= fVec2[1]) + (fTemp1 > fVec2[1]);
			float fTemp2 = float(iRec0[0]);
			int iTemp3 = 1 - iVec1[1];
			int iTemp4 = iSlow10 + iRec2[1];
			iRec1[0] = ((iTemp3) ? 0 : (iSlow11 + iRec1[1] + (iTemp4 >> 24)) & 1073741823);
			iRec2[0] = ((iTemp3) ? 0 : iTemp4 & 16777215);
			float fTemp5 = 5.9604645e-08f * float(iRec1[0] >> 6);
			int iTemp6 = iSlow18 + iRec4[1];
			iRec3[0] = ((iTemp3) ? 0 : (iSlow19 + iRec3[1] + (iTemp6 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp3) ? 0 : iTemp6 & 16777215);
			float fTemp7 = 5.9604645e-08f * float(iRec3[0] >> 6);
			int iTemp8 = iSlow26 + iRec6[1];
			iRec5[0] = ((iTemp3) ? 0 : (iSlow27 + iRec5[1] + (iTemp8 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp3) ? 0 : iTemp8 & 16777215);
			float fTemp9 = 5.9604645e-08f * float(iRec5[0] >> 6);
			int iTemp10 = iSlow34 + iRec8[1];
			iRec7[0] = ((iTemp3) ? 0 : (iSlow35 + iRec7[1] + (iTemp10 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp3) ? 0 : iTemp10 & 16777215);
			float fTemp11 = 5.9604645e-08f * float(iRec7[0] >> 6);
			int iTemp12 = iSlow42 + iRec10[1];
			iRec9[0] = ((iTemp3) ? 0 : (iSlow43 + iRec9[1] + (iTemp12 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp3) ? 0 : iTemp12 & 16777215);
			float fTemp13 = 5.9604645e-08f * float(iRec9[0] >> 6);
			int iTemp14 = iSlow50 + iRec12[1];
			iRec11[0] = ((iTemp3) ? 0 : (iSlow51 + iRec11[1] + (iTemp14 >> 24)) & 1073741823);
			iRec12[0] = ((iTemp3) ? 0 : iTemp14 & 16777215);
			float fTemp15 = 5.9604645e-08f * float(iRec11[0] >> 6);
			int iTemp16 = iSlow58 + iRec14[1];
			iRec13[0] = ((iTemp3) ? 0 : (iSlow59 + iRec13[1] + (iTemp16 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp3) ? 0 : iTemp16 & 16777215);
			float fTemp17 = 5.9604645e-08f * float(iRec13[0] >> 6);
			int iTemp18 = iSlow66 + iRec16[1];
			iRec15[0] = ((iTemp3) ? 0 : (iSlow67 + iRec15[1] + (iTemp18 >> 24)) & 1073741823);
			iRec16[0] = ((iTemp3) ? 0 : iTemp18 & 16777215);
			float fTemp19 = 5.9604645e-08f * float(iRec15[0] >> 6);
			int iTemp20 = iSlow74 + iRec18[1];
			iRec17[0] = ((iTemp3) ? 0 : (iSlow75 + iRec17[1] + (iTemp20 >> 24)) & 1073741823);
			iRec18[0] = ((iTemp3) ? 0 : iTemp20 & 16777215);
			float fTemp21 = 5.9604645e-08f * float(iRec17[0] >> 6);
			int iTemp22 = iSlow80 + iRec20[1];
			iRec19[0] = ((iTemp3) ? 0 : (iSlow81 + iRec19[1] + (iTemp22 >> 24)) & 1073741823);
			iRec20[0] = ((iTemp3) ? 0 : iTemp22 & 16777215);
			float fTemp23 = 5.9604645e-08f * float(iRec19[0] >> 6);
			output0[i0] = FAUSTFLOAT(fSlow82 * (std::sin(6.2831855f * (fTemp23 - std::floor(fTemp23))) * std::max<float>(0.0f, std::min<float>(fConst20 * fTemp2, fSlow76 * (fConst19 - fTemp2) + 1.0f)) + 0.7407407f * std::sin(6.2831855f * (fTemp21 - std::floor(fTemp21))) * std::max<float>(0.0f, std::min<float>(fSlow69 * fTemp2, fSlow70 * (fSlow68 - fTemp2) + 1.0f)) + 0.5882353f * std::sin(6.2831855f * (fTemp19 - std::floor(fTemp19))) * std::max<float>(0.0f, std::min<float>(fSlow61 * fTemp2, fSlow62 * (fSlow60 - fTemp2) + 1.0f)) + 0.4878049f * std::sin(6.2831855f * (fTemp17 - std::floor(fTemp17))) * std::max<float>(0.0f, std::min<float>(fSlow53 * fTemp2, fSlow54 * (fSlow52 - fTemp2) + 1.0f)) + 0.41666666f * std::sin(6.2831855f * (fTemp15 - std::floor(fTemp15))) * std::max<float>(0.0f, std::min<float>(fSlow45 * fTemp2, fSlow46 * (fSlow44 - fTemp2) + 1.0f)) + 0.36363637f * std::sin(6.2831855f * (fTemp13 - std::floor(fTemp13))) * std::max<float>(0.0f, std::min<float>(fSlow37 * fTemp2, fSlow38 * (fSlow36 - fTemp2) + 1.0f)) + 0.32258064f * std::sin(6.2831855f * (fTemp11 - std::floor(fTemp11))) * std::max<float>(0.0f, std::min<float>(fSlow29 * fTemp2, fSlow30 * (fSlow28 - fTemp2) + 1.0f)) + 0.28985506f * std::sin(6.2831855f * (fTemp9 - std::floor(fTemp9))) * std::max<float>(0.0f, std::min<float>(fSlow21 * fTemp2, fSlow22 * (fSlow20 - fTemp2) + 1.0f)) + 0.2631579f * std::sin(6.2831855f * (fTemp7 - std::floor(fTemp7))) * std::max<float>(0.0f, std::min<float>(fSlow13 * fTemp2, fSlow14 * (fSlow12 - fTemp2) + 1.0f)) + 0.24096386f * std::sin(6.2831855f * (fTemp5 - std::floor(fTemp5))) * std::max<float>(0.0f, std::min<float>(fSlow3 * fTemp2, fSlow5 * (fSlow2 - fTemp2) + 1.0f))));
			fVec0[1] = fVec0[0];
			iVec1[1] = iVec1[0];
			fVec2[1] = fVec2[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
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
		}
	}
};
dsp* makeFd_gong()    { return new Fd_gong(); }

class Fy_opto : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	float fConst3;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
 public:
	Fy_opto() {}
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
		fConst2 = std::exp(-(16.666666f / fConst0));
		fConst3 = std::exp(-(1e+02f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.2f);
		fHslider1 = FAUSTFLOAT(28.0f);
		fHslider2 = FAUSTFLOAT(6.0f);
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
	virtual Fy_opto* clone() {
		return new Fy_opto();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Memory", &fHslider0, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.2f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0038f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Hold", &fHslider1, FAUSTFLOAT(28.0f), FAUSTFLOAT(6.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.044f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Makeup", &fHslider2, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.024f));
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
		float fSlow4 = std::pow(1e+01f, 0.05f * float(fHslider2));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = float(input1[i0]);
			float fTemp2 = std::max<float>(std::fabs(fTemp0), std::fabs(fTemp1));
			float fTemp3 = ((fTemp2 > fRec0[1]) ? fConst2 : fSlow2);
			fRec0[0] = fTemp2 * (1.0f - fTemp3) + fRec0[1] * fTemp3;
			float fTemp4 = ((fTemp2 > fRec1[1]) ? fConst3 : fConst2);
			fRec1[0] = fTemp2 * (1.0f - fTemp4) + fRec1[1] * fTemp4;
			float fTemp5 = std::pow(1e+01f, -0.033f * std::max<float>(0.0f, fSlow3 + 2e+01f * std::log10(std::max<float>(1.1754944e-38f, 0.5f * (fRec1[0] + fRec0[0])))));
			output0[i0] = FAUSTFLOAT(fSlow4 * fTemp0 * fTemp5);
			output1[i0] = FAUSTFLOAT(fSlow4 * fTemp1 * fTemp5);
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFy_opto()    { return new Fy_opto(); }

/* link with : "" */
class Fy_varimu : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
 public:
	Fy_varimu() {}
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
		fConst2 = std::exp(-(66.666664f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(6.0f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(6.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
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
	virtual Fy_varimu* clone() {
		return new Fy_varimu();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.05f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00195f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Squeeze", &fHslider1, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Warmth", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.1f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0019f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Makeup", &fHslider3, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.024f));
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
		float fSlow5 = 2.4f * fSlow4;
		float fSlow6 = 0.41666666f * (std::pow(1e+01f, 0.05f * float(fHslider3)) / fSlow4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = float(input1[i0]);
			float fTemp2 = std::max<float>(std::fabs(fTemp0), std::fabs(fTemp1));
			float fTemp3 = ((fTemp2 > fRec0[1]) ? fConst2 : fSlow2);
			fRec0[0] = fTemp2 * (1.0f - fTemp3) + fRec0[1] * fTemp3;
			float fTemp4 = std::pow(fSlow3 * fRec0[0], 1.4f) + 1.0f;
			output0[i0] = FAUSTFLOAT(fSlow6 * tanhf(fSlow5 * (fTemp0 / fTemp4)));
			output1[i0] = FAUSTFLOAT(fSlow6 * tanhf(fSlow5 * (fTemp1 / fTemp4)));
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFy_varimu()    { return new Fy_varimu(); }

static float Fy_diodebr_faustpower2_f(float value) {
	return value * value;
}
class Fy_diodebr : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
 public:
	Fy_diodebr() {}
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
		fConst2 = std::exp(-(333.33334f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(-26.0f);
		fHslider1 = FAUSTFLOAT(0.1f);
		fHslider2 = FAUSTFLOAT(5.0f);
		fHslider3 = FAUSTFLOAT(0.6f);
		fHslider4 = FAUSTFLOAT(8.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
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
	virtual Fy_diodebr* clone() {
		return new Fy_diodebr();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Threshold", &fHslider0, FAUSTFLOAT(-26.0f), FAUSTFLOAT(-5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Ratio", &fHslider2, FAUSTFLOAT(5.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.0185f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider1, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.03f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00097f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Grit", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Makeup", &fHslider4, FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.024f));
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
		float fSlow3 = ((iSlow2) ? 0.0f : std::exp(-(fConst1 / ((iSlow2) ? 1.0f : fSlow1))));
		float fSlow4 = 0.05f * (1.0f / float(fHslider2) + -1.0f);
		float fSlow5 = 0.3f * float(fHslider3);
		float fSlow6 = std::pow(1e+01f, 0.05f * float(fHslider4));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = float(input1[i0]);
			float fTemp2 = std::max<float>(std::fabs(fTemp0), std::fabs(fTemp1));
			float fTemp3 = ((fTemp2 > fRec0[1]) ? fConst2 : fSlow3);
			fRec0[0] = fTemp2 * (1.0f - fTemp3) + fRec0[1] * fTemp3;
			float fTemp4 = std::pow(1e+01f, fSlow4 * std::max<float>(0.0f, 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec0[0])) - fSlow0));
			float fTemp5 = Fy_diodebr_faustpower2_f(fTemp4);
			output0[i0] = FAUSTFLOAT(fSlow6 * fTemp0 * fTemp4 * (1.0f - fSlow5 * Fy_diodebr_faustpower2_f(fTemp0) * fTemp5));
			output1[i0] = FAUSTFLOAT(fSlow6 * fTemp1 * fTemp4 * (1.0f - fSlow5 * Fy_diodebr_faustpower2_f(fTemp1) * fTemp5));
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFy_diodebr()    { return new Fy_diodebr(); }

/* link with : "" */
class Fy_allin : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
 public:
	Fy_allin() {}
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
		fConst2 = std::exp(-(5e+03f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.06f);
		fHslider1 = FAUSTFLOAT(36.0f);
		fHslider2 = FAUSTFLOAT(24.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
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
	virtual Fy_allin* clone() {
		return new Fy_allin();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.06f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.00048f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Input", &fHslider1, FAUSTFLOAT(36.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Output", &fHslider2, FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.04f));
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
		float fSlow4 = std::pow(1e+01f, 0.05f * float(fHslider2));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = float(input1[i0]);
			float fTemp2 = std::max<float>(std::fabs(fTemp0), std::fabs(fTemp1));
			float fTemp3 = ((fTemp2 > fRec0[1]) ? fConst2 : fSlow2);
			fRec0[0] = fTemp2 * (1.0f - fTemp3) + fRec0[1] * fTemp3;
			float fTemp4 = 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec0[0]));
			float fTemp5 = std::pow(1e+01f, -0.05f * (1.05f - 0.12f * std::sin(fTemp4)) * std::max<float>(0.0f, fSlow3 + fTemp4));
			output0[i0] = FAUSTFLOAT(tanhf(fSlow4 * fTemp0 * fTemp5));
			output1[i0] = FAUSTFLOAT(tanhf(fSlow4 * fTemp1 * fTemp5));
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFy_allin()    { return new Fy_allin(); }

class Fy_upward : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fVec0[2];
	float fRec1[2];
 public:
	Fy_upward() {}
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
		fConst2 = std::exp(-(1e+02f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(18.0f);
		fHslider1 = FAUSTFLOAT(0.15f);
		fHslider2 = FAUSTFLOAT(-24.0f);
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
	virtual Fy_upward* clone() {
		return new Fy_upward();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Speed", &fHslider1, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00098f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Most", &fHslider0, FAUSTFLOAT(18.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(36.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Below", &fHslider2, FAUSTFLOAT(-24.0f), FAUSTFLOAT(-5e+01f), FAUSTFLOAT(-6.0f), FAUSTFLOAT(0.044f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Amount", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow3 = ((iSlow2) ? 0.0f : std::exp(-(fConst1 / ((iSlow2) ? 1.0f : fSlow1))));
		float fSlow4 = float(fHslider2);
		float fSlow5 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = float(input1[i0]);
			float fTemp2 = std::max<float>(std::fabs(fTemp0), std::fabs(fTemp1));
			float fTemp3 = ((fTemp2 > fRec0[1]) ? fConst2 : fSlow3);
			fRec0[0] = fTemp2 * (1.0f - fTemp3) + fRec0[1] * fTemp3;
			float fTemp4 = 2e+01f * std::log10(std::max<float>(1.1754944e-38f, std::max<float>(0.0005f, fRec0[0])));
			float fTemp5 = float(fTemp4 > -6e+01f) * std::min<float>(fSlow0, std::max<float>(0.0f, fSlow5 * (fSlow4 - fTemp4)));
			fVec0[0] = fTemp5;
			fRec1[0] = 0.999f * (fRec1[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp5));
			float fTemp6 = std::pow(1e+01f, 0.05f * (fRec1[0] + fTemp5));
			output0[i0] = FAUSTFLOAT(fTemp0 * fTemp6);
			output1[i0] = FAUSTFLOAT(fTemp1 * fTemp6);
			fRec0[1] = fRec0[0];
			fVec0[1] = fVec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFy_upward()    { return new Fy_upward(); }

class Fy_multi3 : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fRec5[2];
	float fRec6[2];
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	float fRec9[2];
	float fRec10[2];
	float fRec13[2];
	float fRec14[2];
	float fRec21[2];
	float fRec22[2];
	float fRec17[2];
	float fRec18[2];
	float fRec25[2];
	float fRec26[2];
	float fRec29[2];
	float fRec30[2];
	float fConst2;
	float fConst3;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	float fRec34[2];
	float fRec35[2];
	float fRec37[2];
	float fRec38[2];
	float fConst4;
	float fConst5;
	float fRec33[2];
	float fRec44[2];
	float fRec45[2];
	float fRec41[2];
	float fRec42[2];
	float fRec50[2];
	float fRec51[2];
	float fRec47[2];
	float fRec48[2];
	float fConst6;
	float fConst7;
	float fRec40[2];
	FAUSTFLOAT fHslider4;
 public:
	Fy_multi3() {}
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
		fConst2 = std::exp(-(12.0f / fConst0));
		fConst3 = std::exp(-(3.5e+02f / fConst0));
		fConst4 = std::exp(-(8.0f / fConst0));
		fConst5 = std::exp(-(2e+02f / fConst0));
		fConst6 = std::exp(-(4.0f / fConst0));
		fConst7 = std::exp(-(5e+01f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(-28.0f);
		fHslider1 = FAUSTFLOAT(1.8e+02f);
		fHslider2 = FAUSTFLOAT(3e+03f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(5.0f);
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
			fRec9[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec10[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec13[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec14[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec21[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec22[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec17[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec18[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec25[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec26[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec29[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec30[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec0[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec34[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec35[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec37[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec38[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec33[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec44[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec45[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec41[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec42[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec50[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec51[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec47[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec48[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec40[l30] = 0.0f;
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
	virtual Fy_multi3* clone() {
		return new Fy_multi3();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Low split", &fHslider1, FAUSTFLOAT(1.8e+02f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(6e+02f), FAUSTFLOAT(0.54f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("High split", &fHslider2, FAUSTFLOAT(3e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.0f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Makeup", &fHslider4, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Threshold", &fHslider0, FAUSTFLOAT(-28.0f), FAUSTFLOAT(-5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider3, "5", "");
		ui_interface->addHorizontalSlider("Ratio", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.011f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider1), 1.5676547f)));
		float fSlow2 = fSlow1 + 1.4142135f;
		float fSlow3 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 * fSlow2 + 1.0f));
		float fSlow4 = 2.0f * fSlow3;
		float fSlow5 = 2.0f * fSlow1;
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider2), 1.5676547f)));
		float fSlow7 = fSlow6 + 1.4142135f;
		float fSlow8 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 * fSlow7 + 1.0f));
		float fSlow9 = 2.0f * fSlow8;
		float fSlow10 = 2.0f * fSlow6;
		float fSlow11 = 0.05f * (1.0f / float(fHslider3) + -1.0f);
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider4));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - (fSlow2 * fRec5[1] + fRec6[1]);
			fRec5[0] = fRec5[1] + fSlow4 * fTemp1;
			float fTemp2 = fRec5[1] + fSlow3 * fTemp1;
			fRec6[0] = fRec6[1] + fSlow5 * fTemp2;
			float fRec7 = fTemp2;
			float fRec8 = fRec6[1] + fSlow1 * fTemp2;
			float fTemp3 = fRec8 + 1.4142135f * fRec7;
			float fTemp4 = fTemp0 - (fTemp3 + fSlow2 * fRec1[1] + fRec2[1]);
			fRec1[0] = fRec1[1] + fSlow4 * fTemp4;
			float fTemp5 = fRec1[1] + fSlow3 * fTemp4;
			fRec2[0] = fRec2[1] + fSlow5 * fTemp5;
			float fRec3 = fTemp5;
			float fRec4 = fRec2[1] + fSlow1 * fTemp5;
			float fTemp6 = fRec8 + fRec4;
			float fTemp7 = fRec7 + fRec3;
			float fTemp8 = 1.4142135f * fTemp7 + fTemp6;
			float fTemp9 = fTemp0 - (fTemp8 + fSlow7 * fRec9[1] + fRec10[1]);
			fRec9[0] = fRec9[1] + fSlow9 * fTemp9;
			float fTemp10 = fRec9[1] + fSlow8 * fTemp9;
			fRec10[0] = fRec10[1] + fSlow10 * fTemp10;
			float fRec11 = fTemp10;
			float fRec12 = fRec10[1] + fSlow6 * fTemp10;
			float fTemp11 = fRec12 + fTemp6;
			float fTemp12 = fRec11 + fTemp7;
			float fTemp13 = 1.4142135f * fTemp12 + fTemp11;
			float fTemp14 = fTemp0 - (fTemp13 + fSlow7 * fRec13[1] + fRec14[1]);
			fRec13[0] = fRec13[1] + fSlow9 * fTemp14;
			float fTemp15 = fRec13[1] + fSlow8 * fTemp14;
			fRec14[0] = fRec14[1] + fSlow10 * fTemp15;
			float fRec15 = fTemp15;
			float fRec16 = fRec14[1] + fSlow6 * fTemp15;
			float fTemp16 = fTemp0 - (1.4142135f * (fRec15 + fTemp12) + fRec16 + fTemp11);
			float fTemp17 = float(input1[i0]);
			float fTemp18 = fTemp17 - (fSlow2 * fRec21[1] + fRec22[1]);
			fRec21[0] = fRec21[1] + fSlow4 * fTemp18;
			float fTemp19 = fRec21[1] + fSlow3 * fTemp18;
			fRec22[0] = fRec22[1] + fSlow5 * fTemp19;
			float fRec23 = fTemp19;
			float fRec24 = fRec22[1] + fSlow1 * fTemp19;
			float fTemp20 = fRec24 + 1.4142135f * fRec23;
			float fTemp21 = fTemp17 - (fTemp20 + fSlow2 * fRec17[1] + fRec18[1]);
			fRec17[0] = fRec17[1] + fSlow4 * fTemp21;
			float fTemp22 = fRec17[1] + fSlow3 * fTemp21;
			fRec18[0] = fRec18[1] + fSlow5 * fTemp22;
			float fRec19 = fTemp22;
			float fRec20 = fRec18[1] + fSlow1 * fTemp22;
			float fTemp23 = fRec24 + fRec20;
			float fTemp24 = fRec23 + fRec19;
			float fTemp25 = 1.4142135f * fTemp24 + fTemp23;
			float fTemp26 = fTemp17 - (fTemp25 + fSlow7 * fRec25[1] + fRec26[1]);
			fRec25[0] = fRec25[1] + fSlow9 * fTemp26;
			float fTemp27 = fRec25[1] + fSlow8 * fTemp26;
			fRec26[0] = fRec26[1] + fSlow10 * fTemp27;
			float fRec27 = fTemp27;
			float fRec28 = fRec26[1] + fSlow6 * fTemp27;
			float fTemp28 = fRec28 + fTemp23;
			float fTemp29 = fRec27 + fTemp24;
			float fTemp30 = 1.4142135f * fTemp29 + fTemp28;
			float fTemp31 = fTemp17 - (fTemp30 + fSlow7 * fRec29[1] + fRec30[1]);
			fRec29[0] = fRec29[1] + fSlow9 * fTemp31;
			float fTemp32 = fRec29[1] + fSlow8 * fTemp31;
			fRec30[0] = fRec30[1] + fSlow10 * fTemp32;
			float fRec31 = fTemp32;
			float fRec32 = fRec30[1] + fSlow6 * fTemp32;
			float fTemp33 = fTemp17 - (1.4142135f * (fRec31 + fTemp29) + fRec32 + fTemp28);
			float fTemp34 = std::max<float>(std::fabs(fTemp16), std::fabs(fTemp33));
			float fTemp35 = ((fTemp34 > fRec0[1]) ? fConst3 : fConst2);
			fRec0[0] = fTemp34 * (1.0f - fTemp35) + fRec0[1] * fTemp35;
			float fTemp36 = std::pow(1e+01f, fSlow11 * std::max<float>(0.0f, 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec0[0])) + 8.0f - fSlow0));
			float fTemp37 = fRec12 - (fSlow7 * fRec34[1] + fRec35[1]);
			fRec34[0] = fRec34[1] + fSlow9 * fTemp37;
			float fTemp38 = fRec34[1] + fSlow8 * fTemp37;
			fRec35[0] = fRec35[1] + fSlow10 * fTemp38;
			float fRec36 = fRec35[1] + fSlow6 * fTemp38;
			float fTemp39 = fRec28 - (fSlow7 * fRec37[1] + fRec38[1]);
			fRec37[0] = fRec37[1] + fSlow9 * fTemp39;
			float fTemp40 = fRec37[1] + fSlow8 * fTemp39;
			fRec38[0] = fRec38[1] + fSlow10 * fTemp40;
			float fRec39 = fRec38[1] + fSlow6 * fTemp40;
			float fTemp41 = std::max<float>(std::fabs(fRec36), std::fabs(fRec39));
			float fTemp42 = ((fTemp41 > fRec33[1]) ? fConst5 : fConst4);
			fRec33[0] = fTemp41 * (1.0f - fTemp42) + fRec33[1] * fTemp42;
			float fTemp43 = std::pow(1e+01f, fSlow11 * std::max<float>(0.0f, 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec33[0])) + 4.0f - fSlow0));
			float fTemp44 = fRec8 - (fSlow2 * fRec44[1] + fRec45[1]);
			fRec44[0] = fRec44[1] + fSlow4 * fTemp44;
			float fTemp45 = fRec44[1] + fSlow3 * fTemp44;
			fRec45[0] = fRec45[1] + fSlow5 * fTemp45;
			float fRec46 = fRec45[1] + fSlow1 * fTemp45;
			float fTemp46 = fRec46 - (fSlow7 * fRec41[1] + fRec42[1]);
			fRec41[0] = fRec41[1] + fSlow9 * fTemp46;
			float fTemp47 = fRec41[1] + fSlow8 * fTemp46;
			fRec42[0] = fRec42[1] + fSlow10 * fTemp47;
			float fRec43 = fTemp47;
			float fTemp48 = fRec46 - 2.828427f * fRec43;
			float fTemp49 = fRec24 - (fSlow2 * fRec50[1] + fRec51[1]);
			fRec50[0] = fRec50[1] + fSlow4 * fTemp49;
			float fTemp50 = fRec50[1] + fSlow3 * fTemp49;
			fRec51[0] = fRec51[1] + fSlow5 * fTemp50;
			float fRec52 = fRec51[1] + fSlow1 * fTemp50;
			float fTemp51 = fRec52 - (fSlow7 * fRec47[1] + fRec48[1]);
			fRec47[0] = fRec47[1] + fSlow9 * fTemp51;
			float fTemp52 = fRec47[1] + fSlow8 * fTemp51;
			fRec48[0] = fRec48[1] + fSlow10 * fTemp52;
			float fRec49 = fTemp52;
			float fTemp53 = fRec52 - 2.828427f * fRec49;
			float fTemp54 = std::max<float>(std::fabs(fTemp48), std::fabs(fTemp53));
			float fTemp55 = ((fTemp54 > fRec40[1]) ? fConst7 : fConst6);
			fRec40[0] = fTemp54 * (1.0f - fTemp55) + fRec40[1] * fTemp55;
			float fTemp56 = std::pow(1e+01f, fSlow11 * std::max<float>(0.0f, 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec40[0])) - fSlow0));
			output0[i0] = FAUSTFLOAT(fSlow12 * (fTemp48 * fTemp56 + fRec36 * fTemp43 + fTemp16 * fTemp36));
			output1[i0] = FAUSTFLOAT(fSlow12 * (fTemp53 * fTemp56 + fRec39 * fTemp43 + fTemp33 * fTemp36));
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec0[1] = fRec0[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec33[1] = fRec33[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
			fRec41[1] = fRec41[0];
			fRec42[1] = fRec42[0];
			fRec50[1] = fRec50[0];
			fRec51[1] = fRec51[0];
			fRec47[1] = fRec47[0];
			fRec48[1] = fRec48[0];
			fRec40[1] = fRec40[0];
		}
	}
};
dsp* makeFy_multi3()    { return new Fy_multi3(); }

class Fy_deharsh : public dsp {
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
	Fy_deharsh() {}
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
		fConst2 = std::exp(-(12.5f / fConst0));
		fConst3 = std::exp(-(5e+02f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.2e+03f);
		fHslider1 = FAUSTFLOAT(12.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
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
	virtual Fy_deharsh* clone() {
		return new Fy_deharsh();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Sensitivity", &fHslider1, FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(6e+01f), FAUSTFLOAT(0.06f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Frequency", &fHslider0, FAUSTFLOAT(3.2e+03f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.2f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = -0.33333334f - fSlow0;
		float fSlow2 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * (fSlow0 + 0.33333334f) + 1.0f));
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
			output0[i0] = FAUSTFLOAT(fTemp0 + fSlow4 * fRec3 * std::min<float>(1.0f, std::max<float>(0.0f, fSlow3 * fRec0[0] + -0.2f)));
			float fTemp4 = float(input1[i0]);
			float fTemp5 = fRec5[1] + fSlow2 * (fTemp4 + fSlow1 * fRec5[1] - fRec6[1]);
			fRec5[0] = 2.0f * fTemp5 - fRec5[1];
			fRec6[0] = 2.0f * (fRec6[1] + fSlow0 * fTemp5) - fRec6[1];
			float fRec7 = fTemp5;
			float fTemp6 = std::fabs(fRec7);
			float fTemp7 = ((fTemp6 > fRec4[1]) ? fConst3 : fConst2);
			fRec4[0] = fTemp6 * (1.0f - fTemp7) + fRec4[1] * fTemp7;
			output1[i0] = FAUSTFLOAT(fTemp4 + fSlow4 * fRec7 * std::min<float>(1.0f, std::max<float>(0.0f, fSlow3 * fRec4[0] + -0.2f)));
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec4[1] = fRec4[0];
		}
	}
};
dsp* makeFy_deharsh()    { return new Fy_deharsh(); }

class Fy_transient2 : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	float fConst3;
	float fRec1[2];
	FAUSTFLOAT fHslider0;
	float fConst4;
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	float fVec0[2];
	float fRec3[2];
 public:
	Fy_transient2() {}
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
		fConst1 = std::exp(-(2e+01f / fConst0));
		fConst2 = std::exp(-(5e+01f / fConst0));
		fConst3 = std::exp(-(2.5f / fConst0));
		fConst4 = std::exp(-(2e+03f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(1.0f);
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
			fVec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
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
	virtual Fy_transient2* clone() {
		return new Fy_transient2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Knock", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(-2.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.005f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Tail", &fHslider0, FAUSTFLOAT(0.0f), FAUSTFLOAT(-2.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.005f));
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
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = std::fabs(0.5f * (fTemp1 + fTemp0));
			float fTemp3 = ((fTemp2 > fRec0[1]) ? fConst2 : fConst1);
			fRec0[0] = fTemp2 * (1.0f - fTemp3) + fRec0[1] * fTemp3;
			float fTemp4 = fRec0[0] + 0.001f;
			float fTemp5 = ((fTemp2 > fRec1[1]) ? fConst2 : fConst3);
			fRec1[0] = fTemp2 * (1.0f - fTemp5) + fRec1[1] * fTemp5;
			float fTemp6 = ((fTemp2 > fRec2[1]) ? fConst4 : fConst1);
			fRec2[0] = fTemp2 * (1.0f - fTemp6) + fRec2[1] * fTemp6;
			float fTemp7 = std::pow(1e+01f, 0.05f * std::max<float>(-18.0f, std::min<float>(18.0f, 2e+01f * (fSlow1 * std::log10(std::max<float>(1.1754944e-38f, (fRec2[0] + 0.001f) / fTemp4)) + fSlow0 * std::log10(std::max<float>(1.1754944e-38f, (fRec1[0] + 0.001f) / fTemp4))))));
			fVec0[0] = fTemp7;
			fRec3[0] = 0.95f * (fRec3[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp7));
			float fTemp8 = fRec3[0] + fTemp7;
			output0[i0] = FAUSTFLOAT(fTemp1 * fTemp8);
			output1[i0] = FAUSTFLOAT(fTemp0 * fTemp8);
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fVec0[1] = fVec0[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFy_transient2()    { return new Fy_transient2(); }

class Fy_gatehold : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	float fConst3;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
 public:
	Fy_gatehold() {}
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
		fConst2 = std::exp(-(2e+03f / fConst0));
		fConst3 = std::exp(-(1.25e+03f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.03f);
		fHslider1 = FAUSTFLOAT(0.08f);
		fHslider2 = FAUSTFLOAT(0.06f);
		fHslider3 = FAUSTFLOAT(-6e+01f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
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
	virtual Fy_gatehold* clone() {
		return new Fy_gatehold();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Hold", &fHslider1, FAUSTFLOAT(0.08f), FAUSTFLOAT(0.005f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.000595f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Threshold", &fHslider0, FAUSTFLOAT(0.03f), FAUSTFLOAT(0.001f), FAUSTFLOAT(0.4f), FAUSTFLOAT(0.000399f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Close", &fHslider2, FAUSTFLOAT(0.06f), FAUSTFLOAT(0.005f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.000795f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Floor", &fHslider3, FAUSTFLOAT(-6e+01f), FAUSTFLOAT(-8e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.08f));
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
		float fSlow3 = ((iSlow2) ? 0.0f : std::exp(-(fConst1 / ((iSlow2) ? 1.0f : fSlow1))));
		float fSlow4 = float(fHslider2);
		int iSlow5 = std::fabs(fSlow4) < 1.1920929e-07f;
		float fSlow6 = ((iSlow5) ? 0.0f : std::exp(-(fConst1 / ((iSlow5) ? 1.0f : fSlow4))));
		float fSlow7 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow8 = 1.0f - fSlow7;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = float(input1[i0]);
			float fTemp2 = std::fabs(std::max<float>(std::fabs(fTemp0), std::fabs(fTemp1)));
			float fTemp3 = ((fTemp2 > fRec1[1]) ? fConst2 : fSlow3);
			fRec1[0] = fTemp2 * (1.0f - fTemp3) + fRec1[1] * fTemp3;
			float fTemp4 = float(fRec1[0] > fSlow0);
			float fTemp5 = ((fTemp4 > fRec0[1]) ? fConst3 : fSlow6);
			fRec0[0] = fTemp4 * (1.0f - fTemp5) + fRec0[1] * fTemp5;
			float fTemp6 = fSlow7 + fSlow8 * fRec0[0];
			output0[i0] = FAUSTFLOAT(fTemp0 * fTemp6);
			output1[i0] = FAUSTFLOAT(fTemp1 * fTemp6);
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFy_gatehold()    { return new Fy_gatehold(); }

class Fy_pumper : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	int iRec0[2];
	int iRec1[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
 public:
	Fy_pumper() {}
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
		fHslider0 = FAUSTFLOAT(2.0f);
		fHslider1 = FAUSTFLOAT(2.5f);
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
	virtual Fy_pumper* clone() {
		return new Fy_pumper();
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
		ui_interface->addHorizontalSlider("Beats", &fHslider0, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0075f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Curve", &fHslider1, FAUSTFLOAT(2.5f), FAUSTFLOAT(0.5f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0075f));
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
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow4 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 1.0f - fSlow6 * std::pow(1.0f - 5.9604645e-08f * float(iRec0[0] >> 6), fSlow5);
			output0[i0] = FAUSTFLOAT(float(input0[i0]) * fTemp2);
			output1[i0] = FAUSTFLOAT(float(input1[i0]) * fTemp2);
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
		}
	}
};
dsp* makeFy_pumper()    { return new Fy_pumper(); }

class Fy_leveler : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fRec1[2];
 public:
	Fy_leveler() {}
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
		fConst2 = std::exp(-(2.5f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(15.0f);
		fHslider1 = FAUSTFLOAT(2.0f);
		fHslider2 = FAUSTFLOAT(0.2f);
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
	virtual Fy_leveler* clone() {
		return new Fy_leveler();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Patience", &fHslider1, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0077f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Most", &fHslider0, FAUSTFLOAT(15.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Aim", &fHslider2, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.03f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.00057f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		int iSlow2 = std::fabs(fSlow1) < 1.1920929e-07f;
		float fSlow3 = ((iSlow2) ? 0.0f : std::exp(-(fConst1 / ((iSlow2) ? 1.0f : fSlow1))));
		float fSlow4 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = float(input1[i0]);
			float fTemp2 = std::max<float>(std::fabs(fTemp0), std::fabs(fTemp1));
			float fTemp3 = ((fTemp2 > fRec0[1]) ? fConst2 : fSlow3);
			fRec0[0] = fTemp2 * (1.0f - fTemp3) + fRec0[1] * fTemp3;
			float fTemp4 = std::min<float>(fSlow0, fSlow4 / std::max<float>(0.003f, fRec0[0]));
			fVec0[0] = fTemp4;
			fRec1[0] = 0.9998f * (fRec1[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp4));
			float fTemp5 = fRec1[0] + fTemp4;
			output0[i0] = FAUSTFLOAT(fTemp0 * fTemp5);
			output1[i0] = FAUSTFLOAT(fTemp1 * fTemp5);
			fRec0[1] = fRec0[0];
			fVec0[1] = fVec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFy_leveler()    { return new Fy_leveler(); }

/* link with : "" */
class Fy_clip3 : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	int fSampleRate;
 public:
	Fy_clip3() {}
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
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(-3.0f);
		fHslider2 = FAUSTFLOAT(6.0f);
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
	virtual Fy_clip3* clone() {
		return new Fy_clip3();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Input", &fHslider2, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Ceiling", &fHslider1, FAUSTFLOAT(-3.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Softness", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow2 = fSlow1 * (1.0f - fSlow0);
		float fSlow3 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow4 = fSlow0 + 0.0001f;
		float fSlow5 = 1.0f / (fSlow1 * fSlow4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow3 * float(input0[i0]);
			float fTemp1 = std::fabs(fTemp0);
			output0[i0] = FAUSTFLOAT(float((fTemp0 > 0.0f) - (fTemp0 < 0.0f)) * ((fTemp1 < fSlow2) ? fTemp1 : fSlow1 * (fSlow4 * tanhf(fSlow5 * (fTemp1 - fSlow2)) + 1.0f - fSlow0)));
			float fTemp2 = fSlow3 * float(input1[i0]);
			float fTemp3 = std::fabs(fTemp2);
			output1[i0] = FAUSTFLOAT(float((fTemp2 > 0.0f) - (fTemp2 < 0.0f)) * ((fTemp3 < fSlow2) ? fTemp3 : fSlow1 * (fSlow4 * tanhf(fSlow5 * (fTemp3 - fSlow2)) + 1.0f - fSlow0)));
		}
	}
};
dsp* makeFy_clip3()    { return new Fy_clip3(); }

class Fy_msc : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fRec0[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
 public:
	Fy_msc() {}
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
		fConst2 = std::exp(-(125.0f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.0f);
		fHslider1 = FAUSTFLOAT(-26.0f);
		fHslider2 = FAUSTFLOAT(0.15f);
		fHslider3 = FAUSTFLOAT(4.0f);
		fHslider4 = FAUSTFLOAT(5.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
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
	virtual Fy_msc* clone() {
		return new Fy_msc();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider2, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.03f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00097f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Threshold", &fHslider1, FAUSTFLOAT(-26.0f), FAUSTFLOAT(-5e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.05f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Ratio", &fHslider3, FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.019f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Middle", &fHslider4, FAUSTFLOAT(5.0f), FAUSTFLOAT(-6.0f), FAUSTFLOAT(18.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Sides", &fHslider0, FAUSTFLOAT(2.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.024f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = float(fHslider1);
		float fSlow2 = float(fHslider2);
		int iSlow3 = std::fabs(fSlow2) < 1.1920929e-07f;
		float fSlow4 = ((iSlow3) ? 0.0f : std::exp(-(fConst1 / ((iSlow3) ? 1.0f : fSlow2))));
		float fSlow5 = 0.05f * (1.0f / float(fHslider3) + -1.0f);
		float fSlow6 = std::pow(1e+01f, 0.05f * float(fHslider4));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = fSlow0 * (fTemp1 - fTemp0);
			float fTemp3 = fTemp1 + fTemp0;
			float fTemp4 = std::fabs(0.5f * fTemp3);
			float fTemp5 = ((fTemp4 > fRec0[1]) ? fConst2 : fSlow4);
			fRec0[0] = fTemp4 * (1.0f - fTemp5) + fRec0[1] * fTemp5;
			float fTemp6 = fSlow6 * fTemp3 * std::pow(1e+01f, fSlow5 * std::max<float>(0.0f, 2e+01f * std::log10(std::max<float>(1.1754944e-38f, fRec0[0])) - fSlow1));
			output0[i0] = FAUSTFLOAT(0.5f * (fTemp6 + fTemp2));
			output1[i0] = FAUSTFLOAT(0.5f * (fTemp6 - fTemp2));
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFy_msc()    { return new Fy_msc(); }

class Fy_keyed : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fConst3;
	float fRec0[2];
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	float fRec5[2];
	float fRec7[2];
	float fRec8[2];
	float fRec6[2];
	float fVec1[2];
	float fRec11[2];
 public:
	Fy_keyed() {}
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
		fConst2 = 1.0f / fConst0;
		fConst3 = std::exp(-(2e+03f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3e+03f);
		fHslider1 = FAUSTFLOAT(0.07f);
		fHslider2 = FAUSTFLOAT(2e+01f);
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
			fVec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec8[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec6[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec1[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec11[l9] = 0.0f;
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
	virtual Fy_keyed* clone() {
		return new Fy_keyed();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Listen", &fHslider0, FAUSTFLOAT(3e+03f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.7f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Hold", &fHslider1, FAUSTFLOAT(0.07f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.00059f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Sensitivity", &fHslider2, FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.099f));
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
		int iSlow6 = std::fabs(fSlow5) < 1.1920929e-07f;
		float fSlow7 = ((iSlow6) ? 0.0f : std::exp(-(fConst2 / ((iSlow6) ? 1.0f : fSlow5))));
		float fSlow8 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - (fSlow1 * fRec1[1] + fRec2[1]);
			fRec1[0] = fRec1[1] + fSlow3 * fTemp1;
			float fTemp2 = fRec1[1] + fSlow2 * fTemp1;
			fRec2[0] = fRec2[1] + fSlow4 * fTemp2;
			float fRec3 = fTemp2;
			float fRec4 = fRec2[1] + fSlow0 * fTemp2;
			float fTemp3 = std::fabs(fTemp0 - (fRec4 + 1.4142135f * fRec3));
			float fTemp4 = ((fTemp3 > fRec0[1]) ? fConst3 : fSlow7);
			fRec0[0] = fTemp3 * (1.0f - fTemp4) + fRec0[1] * fTemp4;
			float fTemp5 = std::min<float>(1.0f, fSlow8 * fRec0[0]);
			fVec0[0] = fTemp5;
			fRec5[0] = 0.98f * (fRec5[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fTemp5));
			output0[i0] = FAUSTFLOAT(fTemp0 * (fRec5[0] + fTemp5));
			float fTemp6 = float(input1[i0]);
			float fTemp7 = fTemp6 - (fSlow1 * fRec7[1] + fRec8[1]);
			fRec7[0] = fRec7[1] + fSlow3 * fTemp7;
			float fTemp8 = fRec7[1] + fSlow2 * fTemp7;
			fRec8[0] = fRec8[1] + fSlow4 * fTemp8;
			float fRec9 = fTemp8;
			float fRec10 = fRec8[1] + fSlow0 * fTemp8;
			float fTemp9 = std::fabs(fTemp6 - (fRec10 + 1.4142135f * fRec9));
			float fTemp10 = ((fTemp9 > fRec6[1]) ? fConst3 : fSlow7);
			fRec6[0] = fTemp9 * (1.0f - fTemp10) + fRec6[1] * fTemp10;
			float fTemp11 = std::min<float>(1.0f, fSlow8 * fRec6[0]);
			fVec1[0] = fTemp11;
			fRec11[0] = 0.98f * (fRec11[1] + std::min<float>(3.4028235e+38f, fVec1[1] - fTemp11));
			output1[i0] = FAUSTFLOAT(fTemp6 * (fRec11[0] + fTemp11));
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec0[1] = fRec0[0];
			fVec0[1] = fVec0[0];
			fRec5[1] = fRec5[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec6[1] = fRec6[0];
			fVec1[1] = fVec1[0];
			fRec11[1] = fRec11[0];
		}
	}
};
dsp* makeFy_keyed()    { return new Fy_keyed(); }

class Fy_limit2 : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int IOTA0;
	float fVec0[256];
	float fVec1[256];
	float fVec2[2];
	float fVec3[3];
	float fVec4[5];
	float fVec5[9];
	float fVec6[32];
	float fVec7[64];
	float fVec8[128];
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider2;
	float fConst2;
	float fRec0[2];
 public:
	Fy_limit2() {}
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
		fConst1 = std::exp(-(2.5e+03f / fConst0));
		fConst2 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(-1.0f);
		fHslider1 = FAUSTFLOAT(6.0f);
		fHslider2 = FAUSTFLOAT(0.08f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 256; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 256; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 3; l3 = l3 + 1) {
			fVec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 5; l4 = l4 + 1) {
			fVec4[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 9; l5 = l5 + 1) {
			fVec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 32; l6 = l6 + 1) {
			fVec6[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 64; l7 = l7 + 1) {
			fVec7[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 128; l8 = l8 + 1) {
			fVec8[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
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
	virtual Fy_limit2* clone() {
		return new Fy_limit2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider2, FAUSTFLOAT(0.08f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.00059f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "dB");
		ui_interface->addHorizontalSlider("Input", &fHslider1, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.024f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Ceiling", &fHslider0, FAUSTFLOAT(-1.0f), FAUSTFLOAT(-12.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.012f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::pow(1e+01f, 0.05f * float(fHslider0));
		float fSlow1 = std::pow(1e+01f, 0.05f * float(fHslider1));
		float fSlow2 = float(fHslider2);
		int iSlow3 = std::fabs(fSlow2) < 1.1920929e-07f;
		float fSlow4 = ((iSlow3) ? 0.0f : std::exp(-(fConst2 / ((iSlow3) ? 1.0f : fSlow2))));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow1 * float(input0[i0]);
			fVec0[IOTA0 & 255] = fTemp0;
			float fTemp1 = fSlow1 * float(input1[i0]);
			fVec1[IOTA0 & 255] = fTemp1;
			float fTemp2 = std::max<float>(std::fabs(fTemp0), std::fabs(fTemp1));
			fVec2[0] = fTemp2;
			float fTemp3 = std::max<float>(fTemp2, fVec2[1]);
			fVec3[0] = fTemp3;
			float fTemp4 = std::max<float>(fTemp3, fVec3[2]);
			fVec4[0] = fTemp4;
			float fTemp5 = std::max<float>(fTemp4, fVec4[4]);
			fVec5[0] = fTemp5;
			float fTemp6 = std::max<float>(fTemp5, fVec5[8]);
			fVec6[IOTA0 & 31] = fTemp6;
			float fTemp7 = std::max<float>(fTemp6, fVec6[(IOTA0 - 16) & 31]);
			fVec7[IOTA0 & 63] = fTemp7;
			float fTemp8 = std::max<float>(fTemp7, fVec7[(IOTA0 - 32) & 63]);
			fVec8[IOTA0 & 127] = fTemp8;
			float fTemp9 = std::max<float>(fSlow0, std::max<float>(-3.4028235e+38f, std::max<float>(fTemp8, fVec8[(IOTA0 - 64) & 127])));
			float fTemp10 = (((fSlow0 / fTemp9) > fRec0[1]) ? fSlow4 : fConst1);
			fRec0[0] = fSlow0 * ((1.0f - fTemp10) / fTemp9) + fRec0[1] * fTemp10;
			output0[i0] = FAUSTFLOAT(std::max<float>(-fSlow0, std::min<float>(fSlow0, fRec0[0] * fVec0[(IOTA0 - 128) & 255])));
			output1[i0] = FAUSTFLOAT(std::max<float>(-fSlow0, std::min<float>(fSlow0, fRec0[0] * fVec1[(IOTA0 - 128) & 255])));
			IOTA0 = IOTA0 + 1;
			fVec2[1] = fVec2[0];
			fVec3[2] = fVec3[1];
			fVec3[1] = fVec3[0];
			for (int j0 = 4; j0 > 0; j0 = j0 - 1) {
				fVec4[j0] = fVec4[j0 - 1];
			}
			for (int j1 = 8; j1 > 0; j1 = j1 - 1) {
				fVec5[j1] = fVec5[j1 - 1];
			}
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFy_limit2()    { return new Fy_limit2(); }

class Fe_pultec : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider2;
	float fConst3;
	FAUSTFLOAT fHslider3;
	float fRec7[2];
	FAUSTFLOAT fHslider4;
	float fRec9[2];
	float fConst4;
	float fRec5[2];
	FAUSTFLOAT fHslider5;
	float fRec11[2];
	float fRec2[2];
	float fRec3[2];
	float fConst6;
	float fConst7;
	float fConst8;
	float fRec0[2];
	FAUSTFLOAT fHslider6;
	float fRec13[2];
	float fRec22[2];
	float fRec24[2];
	float fRec20[2];
	float fRec26[2];
	float fRec17[2];
	float fRec18[2];
	float fRec15[2];
	float fRec28[2];
 public:
	Fe_pultec() {}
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
		fConst4 = 7.5398226f / fConst0;
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(37699.113f / fConst0, 1.5676547f)));
		fConst6 = std::min<float>(3.4028235e+38f, 1.0f / (fConst5 + 1.0f));
		fConst7 = fConst5 * fConst6;
		fConst8 = 2.0f * fConst7;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.0f);
		fHslider1 = FAUSTFLOAT(8e+03f);
		fHslider2 = FAUSTFLOAT(5e+03f);
		fHslider3 = FAUSTFLOAT(6e+01f);
		fHslider4 = FAUSTFLOAT(5.0f);
		fHslider5 = FAUSTFLOAT(3.0f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec7[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec9[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec5[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec11[l3] = 0.0f;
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
			fRec13[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec22[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec24[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec20[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec26[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec17[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec18[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec15[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec28[l15] = 0.0f;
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
	virtual Fe_pultec* clone() {
		return new Fe_pultec();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Low boost", &fHslider4, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.014f));
		ui_interface->declare(&fHslider5, "2", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Low cut", &fHslider5, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.014f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("High boost", &fHslider0, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.014f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("High at", &fHslider1, FAUSTFLOAT(8e+03f), FAUSTFLOAT(2.5e+03f), FAUSTFLOAT(1.6e+04f), FAUSTFLOAT(13.5f));
		ui_interface->declare(&fHslider2, "5", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Width", &fHslider2, FAUSTFLOAT(5e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.0f));
		ui_interface->declare(&fHslider6, "6", "");
		ui_interface->declare(&fHslider6, "unit", "dB");
		ui_interface->addHorizontalSlider("Top cut", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.014f));
		ui_interface->declare(&fHslider3, "7", "");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Low at", &fHslider3, FAUSTFLOAT(6e+01f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(0.13f));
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
		float fSlow4 = float(fHslider2);
		float fSlow5 = fConst2 * (fSlow4 * std::pow(1e+01f, 0.05f * std::fabs(fSlow0)) / fSlow3);
		float fSlow6 = fConst2 * (fSlow4 / fSlow3);
		float fSlow7 = ((iSlow1) ? fSlow6 : fSlow5);
		float fSlow8 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow2, 1.5676547f)));
		float fSlow9 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow8 * (fSlow8 + fSlow7) + 1.0f));
		float fSlow10 = std::max<float>(std::fabs(fSlow7), 1.0f);
		float fSlow11 = float(fHslider3);
		float fSlow12 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow11, 1.5676547f)));
		float fSlow13 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow12 + 1.0f));
		float fSlow14 = fSlow12 * fSlow13;
		float fSlow15 = 2.0f * fSlow14;
		float fSlow16 = std::pow(1e+01f, 0.05f * float(fHslider4));
		float fSlow17 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * fSlow11, 1.5676547f)));
		float fSlow18 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow17 + 1.0f));
		float fSlow19 = fSlow17 * fSlow18;
		float fSlow20 = 2.0f * fSlow19;
		float fSlow21 = std::pow(1e+01f, -(0.05f * float(fHslider5)));
		float fSlow22 = ((iSlow1) ? fSlow5 : fSlow6);
		float fSlow23 = std::pow(1e+01f, -0.05f * float(fHslider6));
		float fSlow24 = fSlow10 * fSlow9;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			float fTemp1 = fTemp0 - fRec7[1];
			fRec7[0] = fRec7[1] + fSlow15 * fTemp1;
			float fRec8 = fRec7[1] + fSlow14 * fTemp1;
			float fTemp2 = fTemp0 - fRec9[1];
			fRec9[0] = fRec9[1] + fSlow15 * fTemp2;
			float fRec10 = fSlow13 * fTemp2;
			float fTemp3 = fRec10 + fSlow16 * fRec8;
			float fTemp4 = fTemp3 - fRec5[1];
			fRec5[0] = fRec5[1] + fSlow20 * fTemp4;
			float fRec6 = fRec5[1] + fSlow19 * fTemp4;
			float fTemp5 = fTemp3 - fRec11[1];
			fRec11[0] = fRec11[1] + fSlow20 * fTemp5;
			float fRec12 = fSlow18 * fTemp5;
			float fTemp6 = fRec12 + fSlow21 * fRec6 - (fSlow7 * fRec2[1] + (fSlow8 * fSlow10 * fRec2[1] + fRec3[1]) / fSlow10) / fSlow10;
			float fTemp7 = fRec2[1] + fSlow8 * fSlow10 * fTemp6 * fSlow9;
			fRec2[0] = 2.0f * fTemp7 - fRec2[1];
			float fTemp8 = fRec3[1] + fSlow8 * fSlow10 * fTemp7;
			fRec3[0] = 2.0f * fTemp8 - fRec3[1];
			float fRec4 = fTemp6 * fSlow9 + (fTemp7 * fSlow22 + fTemp8 / fSlow10) / fSlow10;
			float fTemp9 = fRec4 - fRec0[1];
			fRec0[0] = fRec0[1] + fConst8 * fTemp9;
			float fRec1 = fConst6 * fTemp9;
			float fTemp10 = fRec4 - fRec13[1];
			fRec13[0] = fRec13[1] + fConst8 * fTemp10;
			float fRec14 = fRec13[1] + fConst7 * fTemp10;
			output0[i0] = FAUSTFLOAT(fRec14 + fSlow23 * fRec1);
			float fTemp11 = float(input1[i0]);
			float fTemp12 = fTemp11 - fRec22[1];
			fRec22[0] = fRec22[1] + fSlow15 * fTemp12;
			float fRec23 = fRec22[1] + fSlow14 * fTemp12;
			float fTemp13 = fTemp11 - fRec24[1];
			fRec24[0] = fRec24[1] + fSlow15 * fTemp13;
			float fRec25 = fSlow13 * fTemp13;
			float fTemp14 = fRec25 + fSlow16 * fRec23;
			float fTemp15 = fTemp14 - fRec20[1];
			fRec20[0] = fRec20[1] + fSlow20 * fTemp15;
			float fRec21 = fRec20[1] + fSlow19 * fTemp15;
			float fTemp16 = fTemp14 - fRec26[1];
			fRec26[0] = fRec26[1] + fSlow20 * fTemp16;
			float fRec27 = fSlow18 * fTemp16;
			float fTemp17 = fRec27 + fSlow21 * fRec21 - (fSlow7 * fRec17[1] + (fSlow8 * fSlow10 * fRec17[1] + fRec18[1]) / fSlow10) / fSlow10;
			float fTemp18 = fRec17[1] + fSlow8 * fSlow24 * fTemp17;
			fRec17[0] = 2.0f * fTemp18 - fRec17[1];
			float fTemp19 = fRec18[1] + fSlow8 * fSlow10 * fTemp18;
			fRec18[0] = 2.0f * fTemp19 - fRec18[1];
			float fRec19 = fSlow9 * fTemp17 + (fSlow22 * fTemp18 + fTemp19 / fSlow10) / fSlow10;
			float fTemp20 = fRec19 - fRec15[1];
			fRec15[0] = fRec15[1] + fConst8 * fTemp20;
			float fRec16 = fConst6 * fTemp20;
			float fTemp21 = fRec19 - fRec28[1];
			fRec28[0] = fRec28[1] + fConst8 * fTemp21;
			float fRec29 = fRec28[1] + fConst7 * fTemp21;
			output1[i0] = FAUSTFLOAT(fRec29 + fSlow23 * fRec16);
			fRec7[1] = fRec7[0];
			fRec9[1] = fRec9[0];
			fRec5[1] = fRec5[0];
			fRec11[1] = fRec11[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec0[1] = fRec0[0];
			fRec13[1] = fRec13[0];
			fRec22[1] = fRec22[0];
			fRec24[1] = fRec24[0];
			fRec20[1] = fRec20[0];
			fRec26[1] = fRec26[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec15[1] = fRec15[0];
			fRec28[1] = fRec28[0];
		}
	}
};
dsp* makeFe_pultec()    { return new Fe_pultec(); }
