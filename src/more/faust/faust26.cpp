// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

class Fe_mandolin : public dsp {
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
	float fConst4;
	int iRec8[2];
	float fConst5;
	float fRec9[2];
	int IOTA0;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fVec1[2];
	FAUSTFLOAT fHslider2;
	float fRec7[16384];
	float fConst6;
	float fRec11[2];
	float fVec2[2];
	float fRec10[16384];
	float fConst7;
	float fRec4[2];
	float fRec5[2];
	FAUSTFLOAT fHslider3;
	float fConst9;
	float fConst10;
	float fRec2[2];
	FAUSTFLOAT fHslider4;
 public:
	Fe_mandolin() {}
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
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0003f * fConst0);
		fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(1288.053f / fConst0, 1.5676547f)));
		fConst4 = -0.2f - fConst3;
		fConst5 = std::exp(-(1.25e+03f / fConst0));
		fConst6 = std::exp(-(1428.5714f / fConst0));
		fConst7 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 * (fConst3 + 0.2f) + 1.0f));
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(596.9026f / fConst0, 1.5676547f)));
		fConst9 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 + 1.0f));
		fConst10 = 2.0f * fConst8 * fConst9;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.003f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fHslider3 = FAUSTFLOAT(0.6f);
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
			iRec8[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec9[l4] = 0.0f;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 16384; l6 = l6 + 1) {
			fRec7[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec11[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 16384; l9 = l9 + 1) {
			fRec10[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec4[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec2[l12] = 0.0f;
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
	virtual Fe_mandolin* clone() {
		return new Fe_mandolin();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.1f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0039f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Pair", &fHslider0, FAUSTFLOAT(0.003f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.012f), FAUSTFLOAT(1.2e-05f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Box", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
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
		float fSlow3 = float(fHslider0) + 1.0f;
		float fSlow4 = float(fHslider1);
		float fSlow5 = std::max<float>(3.0f, fConst0 / (fSlow4 * fSlow3) + -2.56f);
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
		float fSlow26 = fSlow4 * float(fHslider2);
		float fSlow27 = std::pow(0.001f, 1.0f / (fSlow26 * fSlow3));
		float fSlow28 = std::max<float>(3.0f, fConst0 / fSlow4 + -2.55f);
		float fSlow29 = fSlow28 + -1.499995f;
		int iSlow30 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow29)));
		int iSlow31 = std::min<int>(8196, std::max<int>(0, iSlow30 + 4)) + 1;
		float fSlow32 = std::floor(fSlow29);
		float fSlow33 = fSlow28 + (-3.0f - fSlow32);
		float fSlow34 = fSlow28 + (-2.0f - fSlow32);
		float fSlow35 = fSlow28 + (-1.0f - fSlow32);
		float fSlow36 = fSlow28 - fSlow32;
		float fSlow37 = fSlow36 * fSlow35;
		float fSlow38 = fSlow37 * fSlow34;
		float fSlow39 = 0.041666668f * fSlow38 * fSlow33;
		int iSlow40 = std::min<int>(8196, std::max<int>(0, iSlow30 + 3)) + 1;
		float fSlow41 = 0.16666667f * fSlow38;
		int iSlow42 = std::min<int>(8196, std::max<int>(0, iSlow30 + 2)) + 1;
		float fSlow43 = 0.25f * fSlow37;
		int iSlow44 = std::min<int>(8196, std::max<int>(0, iSlow30 + 1)) + 1;
		float fSlow45 = 0.16666667f * fSlow36;
		int iSlow46 = std::min<int>(8196, std::max<int>(0, iSlow30)) + 1;
		float fSlow47 = 0.041666668f * fSlow35;
		float fSlow48 = fSlow28 + (-4.0f - fSlow32);
		float fSlow49 = std::pow(0.001f, 1.0f / fSlow26);
		float fSlow50 = float(fHslider3);
		float fSlow51 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec8[0] = 1103515245 * iRec8[1] + 12345;
			float fTemp0 = float(iRec8[0]);
			float fTemp1 = fSlow0 - fVec0[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec9[1]) ? 0.0f : fConst5);
			fRec9[0] = fTemp2 * (1.0f - fTemp3) + fRec9[1] * fTemp3;
			float fTemp4 = fSlow25 * (fSlow10 * (fSlow11 * (fSlow24 * fRec7[(IOTA0 - iSlow23) & 16383] - fSlow22 * fRec7[(IOTA0 - iSlow21) & 16383]) + fSlow20 * fRec7[(IOTA0 - iSlow19) & 16383]) - fSlow18 * fRec7[(IOTA0 - iSlow17) & 16383]) + fSlow16 * fRec7[(IOTA0 - iSlow8) & 16383];
			fVec1[0] = fTemp4;
			fRec7[IOTA0 & 16383] = fSlow27 * (0.97f * fTemp4 + 0.03f * fVec1[1]) + 6.0535965e-10f * fRec9[0] * fTemp0;
			float fTemp5 = ((fTemp2 > fRec11[1]) ? 0.0f : fConst6);
			fRec11[0] = fTemp2 * (1.0f - fTemp5) + fRec11[1] * fTemp5;
			float fTemp6 = fSlow48 * (fSlow33 * (fSlow34 * (fSlow47 * fRec10[(IOTA0 - iSlow46) & 16383] - fSlow45 * fRec10[(IOTA0 - iSlow44) & 16383]) + fSlow43 * fRec10[(IOTA0 - iSlow42) & 16383]) - fSlow41 * fRec10[(IOTA0 - iSlow40) & 16383]) + fSlow39 * fRec10[(IOTA0 - iSlow31) & 16383];
			fVec2[0] = fTemp6;
			fRec10[IOTA0 & 16383] = fSlow49 * (0.975f * fTemp6 + 0.025f * fVec2[1]) + 6.519258e-10f * fRec11[0] * fTemp0;
			float fTemp7 = fRec10[IOTA0 & 16383] + fRec7[IOTA0 & 16383];
			float fTemp8 = fRec4[1] + fConst7 * (fTemp7 + fConst4 * fRec4[1] - fRec5[1]);
			fRec4[0] = 2.0f * fTemp8 - fRec4[1];
			fRec5[0] = 2.0f * (fRec5[1] + fConst3 * fTemp8) - fRec5[1];
			float fRec6 = fSlow50 * fTemp8;
			float fTemp9 = fTemp7 + fRec6 - fRec2[1];
			fRec2[0] = fRec2[1] + fConst10 * fTemp9;
			float fRec3 = fConst9 * fTemp9;
			output0[i0] = FAUSTFLOAT(fSlow51 * fRec3 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec8[1] = iRec8[0];
			fRec9[1] = fRec9[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec11[1] = fRec11[0];
			fVec2[1] = fVec2[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFe_mandolin()    { return new Fe_mandolin(); }

class Fe_uke : public dsp {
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
	float fConst4;
	int iRec9[2];
	float fRec8[4];
	float fConst5;
	float fRec10[2];
	int IOTA0;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fVec1[2];
	FAUSTFLOAT fHslider2;
	float fRec7[16384];
	float fConst6;
	float fRec4[2];
	float fRec5[2];
	float fConst7;
	float fConst8;
	float fConst9;
	float fRec11[2];
	float fRec12[2];
	FAUSTFLOAT fHslider3;
	float fConst11;
	float fConst12;
	float fRec2[2];
	FAUSTFLOAT fHslider4;
 public:
	Fe_uke() {}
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
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0003f * fConst0);
		fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(2167.699f / fConst0, 1.5676547f)));
		fConst4 = -0.16666667f - fConst3;
		fConst5 = std::exp(-(5e+02f / fConst0));
		fConst6 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 * (fConst3 + 0.16666667f) + 1.0f));
		fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(1005.30963f / fConst0, 1.5676547f)));
		fConst8 = -0.2f - fConst7;
		fConst9 = fConst7 * std::min<float>(3.4028235e+38f, 1.0f / (fConst7 * (fConst7 + 0.2f) + 1.0f));
		float fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(534.07074f / fConst0, 1.5676547f)));
		fConst11 = std::min<float>(3.4028235e+38f, 1.0f / (fConst10 + 1.0f));
		fConst12 = 2.0f * fConst10 * fConst11;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.7f);
		fHslider3 = FAUSTFLOAT(0.7f);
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
			iRec9[l3] = 0;
		}
		for (int l4 = 0; l4 < 4; l4 = l4 + 1) {
			fRec8[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec10[l5] = 0.0f;
		}
		IOTA0 = 0;
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 16384; l7 = l7 + 1) {
			fRec7[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec4[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec5[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec11[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec12[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec2[l12] = 0.0f;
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
	virtual Fe_uke* clone() {
		return new Fe_uke();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.08f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00292f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Bright", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Box", &fHslider3, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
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
			iRec9[0] = 1103515245 * iRec9[1] + 12345;
			fRec8[0] = 0.5221894f * fRec8[3] + 4.656613e-10f * float(iRec9[0]) + 2.494956f * fRec8[1] - 2.0172658f * fRec8[2];
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec10[1]) ? 0.0f : fConst5);
			fRec10[0] = fTemp1 * (1.0f - fTemp2) + fRec10[1] * fTemp2;
			float fTemp3 = fSlow25 * (fSlow10 * (fSlow11 * (fSlow24 * fRec7[(IOTA0 - iSlow23) & 16383] - fSlow22 * fRec7[(IOTA0 - iSlow21) & 16383]) + fSlow20 * fRec7[(IOTA0 - iSlow19) & 16383]) - fSlow18 * fRec7[(IOTA0 - iSlow17) & 16383]) + fSlow16 * fRec7[(IOTA0 - iSlow8) & 16383];
			fVec1[0] = fTemp3;
			fRec7[IOTA0 & 16383] = fSlow28 * (fSlow27 * fTemp3 + fSlow26 * fVec1[1]) + 2.5f * fRec10[0] * (0.049922034f * fRec8[0] + 0.0506127f * fRec8[2] - (0.095993534f * fRec8[1] + 0.004408786f * fRec8[3]));
			float fTemp4 = fRec7[IOTA0 & 16383];
			float fTemp5 = fRec4[1] + fConst6 * (fTemp4 + fConst4 * fRec4[1] - fRec5[1]);
			fRec4[0] = 2.0f * fTemp5 - fRec4[1];
			fRec5[0] = 2.0f * (fRec5[1] + fConst3 * fTemp5) - fRec5[1];
			float fRec6 = 0.3f * fTemp5;
			float fTemp6 = fRec11[1] + fConst9 * (fTemp4 + fConst8 * fRec11[1] - fRec12[1]);
			fRec11[0] = 2.0f * fTemp6 - fRec11[1];
			fRec12[0] = 2.0f * (fRec12[1] + fConst7 * fTemp6) - fRec12[1];
			float fRec13 = fSlow29 * fTemp6;
			float fTemp7 = fTemp4 + fRec13 + fRec6 - fRec2[1];
			fRec2[0] = fRec2[1] + fConst12 * fTemp7;
			float fRec3 = fConst11 * fTemp7;
			output0[i0] = FAUSTFLOAT(fSlow30 * fRec3 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec9[1] = iRec9[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec8[j0] = fRec8[j0 - 1];
			}
			fRec10[1] = fRec10[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFe_uke()    { return new Fe_uke(); }

class Fe_oud : public dsp {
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
	float fConst4;
	int iRec6[2];
	float fConst5;
	float fRec7[2];
	FAUSTFLOAT fHslider0;
	float fVec1[2];
	FAUSTFLOAT fHslider1;
	float fConst6;
	float fRec8[2];
	FAUSTFLOAT fHslider2;
	int IOTA0;
	float fVec2[2];
	float fRec5[16384];
	float fConst7;
	float fRec2[2];
	float fRec3[2];
	float fConst8;
	float fConst9;
	float fConst10;
	float fRec9[2];
	float fRec10[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
 public:
	Fe_oud() {}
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
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0003f * fConst0);
		fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(1507.9645f / fConst0, 1.5676547f)));
		fConst4 = -0.16666667f - fConst3;
		fConst5 = std::exp(-(555.55554f / fConst0));
		fConst6 = 1.0f / fConst0;
		fConst7 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 * (fConst3 + 0.16666667f) + 1.0f));
		fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(502.65482f / fConst0, 1.5676547f)));
		fConst9 = -0.2f - fConst8;
		fConst10 = fConst8 * std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst8 + 0.2f) + 1.0f));
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.02f);
		fHslider2 = FAUSTFLOAT(0.9f);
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
			iRec6[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec7[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec8[l6] = 0.0f;
		}
		IOTA0 = 0;
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 16384; l8 = l8 + 1) {
			fRec5[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec2[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec9[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec10[l12] = 0.0f;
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
	virtual Fe_oud* clone() {
		return new Fe_oud();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Slide", &fHslider1, FAUSTFLOAT(0.02f), FAUSTFLOAT(0.001f), FAUSTFLOAT(0.4f), FAUSTFLOAT(0.000399f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.1f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0039f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Bowl", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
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
		int iSlow5 = std::fabs(fSlow4) < 1.1920929e-07f;
		float fSlow6 = ((iSlow5) ? 0.0f : std::exp(-(fConst6 / ((iSlow5) ? 1.0f : fSlow4))));
		float fSlow7 = 1.0f / float(fHslider2);
		float fSlow8 = float(fHslider3);
		float fSlow9 = 1.5f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec6[0] = 1103515245 * iRec6[1] + 12345;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec7[1]) ? 0.0f : fConst5);
			fRec7[0] = fTemp1 * (1.0f - fTemp2) + fRec7[1] * fTemp2;
			fVec1[0] = fSlow3;
			fRec8[0] = fSlow6 * (std::min<float>(3.4028235e+38f, fVec1[1] - fSlow3) + fRec8[1]);
			float fTemp3 = fSlow3 + fRec8[0];
			float fTemp4 = std::max<float>(3.0f, fConst0 / fTemp3 + -2.9f);
			float fTemp5 = fTemp4 + -1.499995f;
			int iTemp6 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fTemp5)));
			float fTemp7 = std::floor(fTemp5);
			float fTemp8 = fTemp4 + (-3.0f - fTemp7);
			float fTemp9 = fTemp4 + (-2.0f - fTemp7);
			float fTemp10 = fTemp4 + (-1.0f - fTemp7);
			float fTemp11 = fTemp4 - fTemp7;
			float fTemp12 = fTemp11 * fTemp10;
			float fTemp13 = fTemp12 * fTemp9;
			float fTemp14 = (fTemp4 + (-4.0f - fTemp7)) * (fTemp8 * (fTemp9 * (0.041666668f * fRec5[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp6)) + 1)) & 16383] * fTemp10 - 0.16666667f * fTemp11 * fRec5[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp6 + 1)) + 1)) & 16383]) + 0.25f * fTemp12 * fRec5[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp6 + 2)) + 1)) & 16383]) - 0.16666667f * fTemp13 * fRec5[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp6 + 3)) + 1)) & 16383]) + 0.041666668f * fTemp13 * fTemp8 * fRec5[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp6 + 4)) + 1)) & 16383];
			fVec2[0] = fTemp14;
			fRec5[IOTA0 & 16383] = (0.8f * fTemp14 + 0.2f * fVec2[1]) * std::pow(0.001f, fSlow7 / fTemp3) + 8.381903e-10f * fRec7[0] * float(iRec6[0]);
			float fTemp15 = fRec5[IOTA0 & 16383];
			float fTemp16 = fRec2[1] + fConst7 * (fTemp15 + fConst4 * fRec2[1] - fRec3[1]);
			fRec2[0] = 2.0f * fTemp16 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fConst3 * fTemp16) - fRec3[1];
			float fRec4 = 0.4f * fTemp16;
			float fTemp17 = fRec9[1] + fConst10 * (fTemp15 + fConst9 * fRec9[1] - fRec10[1]);
			fRec9[0] = 2.0f * fTemp17 - fRec9[1];
			fRec10[0] = 2.0f * (fRec10[1] + fConst8 * fTemp17) - fRec10[1];
			float fRec11 = fSlow8 * fTemp17;
			output0[i0] = FAUSTFLOAT(fSlow9 * (fTemp15 + fRec11 + fRec4) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			fRec7[1] = fRec7[0];
			fVec1[1] = fVec1[0];
			fRec8[1] = fRec8[0];
			IOTA0 = IOTA0 + 1;
			fVec2[1] = fVec2[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
		}
	}
};
dsp* makeFe_oud()    { return new Fe_oud(); }

class Fe_pipa : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec1[2];
	float fConst2;
	FAUSTFLOAT fHslider0;
	float fConst4;
	float fConst5;
	int iRec8[2];
	int IOTA0;
	float fVec1[131072];
	FAUSTFLOAT fHslider1;
	float fConst6;
	float fConst7;
	float fConst8;
	float fConst9;
	float fRec9[2];
	FAUSTFLOAT fHslider2;
	float fVec2[2];
	FAUSTFLOAT fHslider3;
	float fRec7[16384];
	float fConst11;
	float fConst12;
	float fRec5[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider4;
 public:
	Fe_pipa() {}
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
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0003f * fConst0);
		float fConst3 = std::max<float>(0.001f, std::min<float>(6.2e+02f, 0.499f * fConst0)) / fConst0;
		fConst4 = 2513.2742f / (fConst0 * std::sin(6.2831855f * fConst3));
		fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst3, 1.5676547f)));
		fConst6 = 4.0f * fConst0;
		fConst7 = 3.0f * fConst0;
		fConst8 = 2.0f * fConst0;
		fConst9 = std::exp(-(1.25e+03f / fConst0));
		float fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(534.07074f / fConst0, 1.5676547f)));
		fConst11 = std::min<float>(3.4028235e+38f, 1.0f / (fConst10 + 1.0f));
		fConst12 = 2.0f * fConst10 * fConst11;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(5.0f);
		fHslider1 = FAUSTFLOAT(0.028f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.9f);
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
			iRec8[l3] = 0;
		}
		IOTA0 = 0;
		for (int l4 = 0; l4 < 131072; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec9[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 16384; l7 = l7 + 1) {
			fRec7[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec5[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec2[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec3[l10] = 0.0f;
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
	virtual Fe_pipa* clone() {
		return new Fe_pipa();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.1f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0039f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Roll", &fHslider1, FAUSTFLOAT(0.028f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.09f), FAUSTFLOAT(9e-05f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Wood", &fHslider0, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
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
		int iSlow4 = fSlow3 > 0.0f;
		float fSlow5 = fConst4 * std::pow(1e+01f, 0.05f * std::fabs(fSlow3));
		float fSlow6 = ((iSlow4) ? fConst4 : fSlow5);
		float fSlow7 = std::min<float>(3.4028235e+38f, 1.0f / (fConst5 * (fConst5 + fSlow6) + 1.0f));
		float fSlow8 = std::max<float>(std::fabs(fSlow6), 1.0f);
		float fSlow9 = float(fHslider1);
		int iSlow10 = int(fConst6 * fSlow9);
		int iSlow11 = int(fConst7 * fSlow9);
		int iSlow12 = int(fConst8 * fSlow9);
		int iSlow13 = int(fConst0 * fSlow9);
		float fSlow14 = float(fHslider2);
		float fSlow15 = std::max<float>(3.0f, fConst0 / fSlow14 + -2.57f);
		float fSlow16 = fSlow15 + -1.499995f;
		int iSlow17 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow16)));
		int iSlow18 = std::min<int>(8196, std::max<int>(0, iSlow17 + 4)) + 1;
		float fSlow19 = std::floor(fSlow16);
		float fSlow20 = fSlow15 + (-3.0f - fSlow19);
		float fSlow21 = fSlow15 + (-2.0f - fSlow19);
		float fSlow22 = fSlow15 + (-1.0f - fSlow19);
		float fSlow23 = fSlow15 - fSlow19;
		float fSlow24 = fSlow23 * fSlow22;
		float fSlow25 = fSlow24 * fSlow21;
		float fSlow26 = 0.041666668f * fSlow25 * fSlow20;
		int iSlow27 = std::min<int>(8196, std::max<int>(0, iSlow17 + 3)) + 1;
		float fSlow28 = 0.16666667f * fSlow25;
		int iSlow29 = std::min<int>(8196, std::max<int>(0, iSlow17 + 2)) + 1;
		float fSlow30 = 0.25f * fSlow24;
		int iSlow31 = std::min<int>(8196, std::max<int>(0, iSlow17 + 1)) + 1;
		float fSlow32 = 0.16666667f * fSlow23;
		int iSlow33 = std::min<int>(8196, std::max<int>(0, iSlow17)) + 1;
		float fSlow34 = 0.041666668f * fSlow22;
		float fSlow35 = fSlow15 + (-4.0f - fSlow19);
		float fSlow36 = std::pow(0.001f, 1.0f / (fSlow14 * float(fHslider3)));
		float fSlow37 = ((iSlow4) ? fSlow5 : fConst4);
		float fSlow38 = 1.2f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec8[0] = 1103515245 * iRec8[1] + 12345;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			fVec1[IOTA0 & 131071] = fTemp1;
			float fTemp2 = 0.6f * fTemp1 + 0.7f * fVec1[(IOTA0 - iSlow13) & 131071] + 0.8f * fVec1[(IOTA0 - iSlow12) & 131071] + 0.9f * fVec1[(IOTA0 - iSlow11) & 131071] + fVec1[(IOTA0 - iSlow10) & 131071];
			float fTemp3 = ((fTemp2 > fRec9[1]) ? 0.0f : fConst9);
			fRec9[0] = fTemp2 * (1.0f - fTemp3) + fRec9[1] * fTemp3;
			float fTemp4 = fSlow35 * (fSlow20 * (fSlow21 * (fSlow34 * fRec7[(IOTA0 - iSlow33) & 16383] - fSlow32 * fRec7[(IOTA0 - iSlow31) & 16383]) + fSlow30 * fRec7[(IOTA0 - iSlow29) & 16383]) - fSlow28 * fRec7[(IOTA0 - iSlow27) & 16383]) + fSlow26 * fRec7[(IOTA0 - iSlow18) & 16383];
			fVec2[0] = fTemp4;
			fRec7[IOTA0 & 16383] = fSlow36 * (0.965f * fTemp4 + 0.035f * fVec2[1]) + 6.9849193e-10f * fRec9[0] * float(iRec8[0]);
			float fTemp5 = fRec7[IOTA0 & 16383] - fRec5[1];
			fRec5[0] = fRec5[1] + fConst12 * fTemp5;
			float fRec6 = fConst11 * fTemp5;
			float fTemp6 = fRec6 - (fSlow6 * fRec2[1] + (fConst5 * fSlow8 * fRec2[1] + fRec3[1]) / fSlow8) / fSlow8;
			float fTemp7 = fRec2[1] + fConst5 * fSlow8 * fTemp6 * fSlow7;
			fRec2[0] = 2.0f * fTemp7 - fRec2[1];
			float fTemp8 = fRec3[1] + fConst5 * fSlow8 * fTemp7;
			fRec3[0] = 2.0f * fTemp8 - fRec3[1];
			float fRec4 = fTemp6 * fSlow7 + (fTemp7 * fSlow37 + fTemp8 / fSlow8) / fSlow8;
			output0[i0] = FAUSTFLOAT(fSlow38 * fRec4 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec8[1] = iRec8[0];
			IOTA0 = IOTA0 + 1;
			fRec9[1] = fRec9[0];
			fVec2[1] = fVec2[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFe_pipa()    { return new Fe_pipa(); }

class Fe_violinSIG0 {
  private:
	int iVec3[2];
	int iRec7[2];
  public:
	int getNumInputsFe_violinSIG0() {
		return 0;
	}
	int getNumOutputsFe_violinSIG0() {
		return 1;
	}
	void instanceInitFe_violinSIG0(int sample_rate) {
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iVec3[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec7[l7] = 0;
		}
	}
	void fillFe_violinSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec3[0] = 1;
			iRec7[0] = (iVec3[1] + iRec7[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec7[0]));
			iVec3[1] = iVec3[0];
			iRec7[1] = iRec7[0];
		}
	}
};
static Fe_violinSIG0* newFe_violinSIG0() { return (Fe_violinSIG0*)new Fe_violinSIG0(); }
static void deleteFe_violinSIG0(Fe_violinSIG0* dsp) { delete dsp; }
static float ftbl0Fe_violinSIG0[65536];
class Fe_violin : public dsp {
 private:
	int iVec0[2];
	int iRec2[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec3[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec4[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	int IOTA0;
	float fVec2[16384];
	float fConst1;
	float fConst2;
	int iConst6;
	int iConst7;
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fConst9;
	float fConst10;
	float fRec5[2];
	float fRec1[2];
	float fConst11;
	float fRec0[2];
	float fConst12;
	float fConst13;
	float fConst14;
	float fRec10[2];
	float fRec11[2];
	float fConst15;
	float fConst16;
	float fConst17;
	float fRec13[2];
	float fRec14[2];
	float fConst18;
	float fConst19;
	float fConst20;
	float fRec16[2];
	float fRec17[2];
	float fConst21;
	float fConst22;
	float fConst23;
	float fRec19[2];
	float fRec20[2];
 public:
	Fe_violin() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fe_violinSIG0* sig0 = newFe_violinSIG0();
		sig0->instanceInitFe_violinSIG0(sample_rate);
		sig0->fillFe_violinSIG0(65536, ftbl0Fe_violinSIG0);
		deleteFe_violinSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.35f * fConst0);
		float fConst3 = 5.9f / fConst0;
		float fConst4 = 1.0737418e+09f * (fConst3 - std::rint(fConst3));
		float fConst5 = std::floor(fConst4);
		iConst6 = int(16777216.0f * (fConst4 - fConst5));
		iConst7 = int(fConst5);
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(17278.76f / fConst0, 1.5676547f)));
		fConst9 = fConst8 * std::min<float>(3.4028235e+38f, 1.0f / (fConst8 + 1.0f));
		fConst10 = 2.0f * fConst9;
		fConst11 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst12 = std::tan(std::max<float>(0.0f, std::min<float>(895.3539f / fConst0, 1.5676547f)));
		fConst13 = -0.16666667f - fConst12;
		fConst14 = fConst12 * std::min<float>(3.4028235e+38f, 1.0f / (fConst12 * (fConst12 + 0.16666667f) + 1.0f));
		fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(1445.1326f / fConst0, 1.5676547f)));
		fConst16 = -0.16666667f - fConst15;
		fConst17 = fConst15 * std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst15 + 0.16666667f) + 1.0f));
		fConst18 = std::tan(std::max<float>(0.0f, std::min<float>(2199.1147f / fConst0, 1.5676547f)));
		fConst19 = -0.16666667f - fConst18;
		fConst20 = fConst18 * std::min<float>(3.4028235e+38f, 1.0f / (fConst18 * (fConst18 + 0.16666667f) + 1.0f));
		fConst21 = std::tan(std::max<float>(0.0f, std::min<float>(8168.141f / fConst0, 1.5676547f)));
		fConst22 = -0.16666667f - fConst21;
		fConst23 = fConst21 * std::min<float>(3.4028235e+38f, 1.0f / (fConst21 * (fConst21 + 0.16666667f) + 1.0f));
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.15f);
		fHslider1 = FAUSTFLOAT(0.08f);
		fHslider2 = FAUSTFLOAT(0.8f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(0.006f);
		fHslider5 = FAUSTFLOAT(2.2e+02f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec2[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec3[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec4[l4] = 0.0f;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 16384; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec8[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec9[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec1[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec0[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec10[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec11[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec13[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec14[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec16[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec17[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec19[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec20[l20] = 0.0f;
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
	virtual Fe_violin* clone() {
		return new Fe_violin();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Vibrato", &fHslider4, FAUSTFLOAT(0.006f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.02f), FAUSTFLOAT(2e-05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Pressure", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0009f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.08f), FAUSTFLOAT(0.01f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00149f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.03f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00197f));
		ui_interface->addHorizontalSlider("freq", &fHslider5, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow6 = 0.25f * fSlow5;
		float fSlow7 = 5.0f - 4.0f * float(fHslider3);
		float fSlow8 = float(fHslider4);
		float fSlow9 = fConst0 / float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			iRec2[0] = 1103515245 * iRec2[1] + 12345;
			fVec1[0] = fSlow0;
			iRec3[0] = iSlow1 * (iRec3[1] + 1);
			float fTemp0 = float(iRec3[0]);
			fRec4[0] = fSlow3 + fRec4[1] * float(fVec1[1] >= fSlow0);
			float fTemp1 = std::max<float>(0.0f, std::min<float>(fSlow4 * fRec4[0], 1.0f) * (1.0f - fSlow2 * fTemp0));
			float fTemp2 = fSlow6 * fTemp1 - fRec1[1];
			float fTemp3 = fRec1[1] + fTemp2 * std::min<float>(1.0f, std::pow(std::fabs(fSlow7 * fTemp2) + 0.75f, -4.0f));
			fVec2[IOTA0 & 16383] = fTemp3;
			int iTemp4 = 1 - iVec0[1];
			int iTemp5 = iConst6 + iRec9[1];
			iRec8[0] = ((iTemp4) ? 0 : (iConst7 + iRec8[1] + (iTemp5 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp4) ? 0 : iTemp5 & 16777215);
			float fTemp6 = fSlow9 / (fSlow8 * ftbl0Fe_violinSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec8[0] >> 6)), 65535))] * std::max<float>(0.0f, std::min<float>(fConst2 * fRec4[0], 1.0f) - fConst1 * fTemp0) + 1.0f);
			float fTemp7 = fTemp6 + -4.499995f;
			int iTemp8 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fTemp7)));
			float fTemp9 = std::floor(fTemp7);
			float fTemp10 = fTemp6 + (-6.0f - fTemp9);
			float fTemp11 = fTemp6 + (-5.0f - fTemp9);
			float fTemp12 = fTemp6 + (-4.0f - fTemp9);
			float fTemp13 = fTemp6 + (-3.0f - fTemp9);
			float fTemp14 = fTemp13 * fTemp12;
			float fTemp15 = fTemp14 * fTemp11;
			float fTemp16 = (fTemp6 + (-7.0f - fTemp9)) * (fTemp10 * (fTemp11 * (0.041666668f * fVec2[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp8))) & 16383] * fTemp12 - 0.16666667f * fTemp13 * fVec2[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp8 + 1))) & 16383]) + 0.25f * fTemp14 * fVec2[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp8 + 2))) & 16383]) - 0.16666667f * fTemp15 * fVec2[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp8 + 3))) & 16383]) + 0.041666668f * fTemp15 * fTemp10 * fVec2[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp8 + 4))) & 16383] - fRec5[1];
			fRec5[0] = fRec5[1] + fConst10 * fTemp16;
			float fRec6 = fRec5[1] + fConst9 * fTemp16;
			fRec1[0] = 0.985f * fRec6 + fSlow5 * fTemp1 * (9.3132255e-12f * float(iRec2[0]) + 0.25f);
			fRec0[0] = fRec1[0] + fConst11 * fRec0[1] - fRec1[1];
			float fTemp17 = 1.8f * fRec0[0];
			float fTemp18 = fRec10[1] + fConst14 * (fTemp17 + fConst13 * fRec10[1] - fRec11[1]);
			fRec10[0] = 2.0f * fTemp18 - fRec10[1];
			fRec11[0] = 2.0f * (fRec11[1] + fConst12 * fTemp18) - fRec11[1];
			float fRec12 = 0.4f * fTemp18;
			float fTemp19 = fRec13[1] + fConst17 * (fTemp17 + fConst16 * fRec13[1] - fRec14[1]);
			fRec13[0] = 2.0f * fTemp19 - fRec13[1];
			fRec14[0] = 2.0f * (fRec14[1] + fConst15 * fTemp19) - fRec14[1];
			float fRec15 = 0.4f * fTemp19;
			float fTemp20 = fRec16[1] + fConst20 * (fTemp17 + fConst19 * fRec16[1] - fRec17[1]);
			fRec16[0] = 2.0f * fTemp20 - fRec16[1];
			fRec17[0] = 2.0f * (fRec17[1] + fConst18 * fTemp20) - fRec17[1];
			float fRec18 = 0.4f * fTemp20;
			float fTemp21 = fRec19[1] + fConst23 * (fTemp17 + fConst22 * fRec19[1] - fRec20[1]);
			fRec19[0] = 2.0f * fTemp21 - fRec19[1];
			fRec20[0] = 2.0f * (fRec20[1] + fConst21 * fTemp21) - fRec20[1];
			float fRec21 = 0.4f * fTemp21;
			output0[i0] = FAUSTFLOAT(1.4f * (fRec21 + fRec18 + fRec15 + fRec12 + 0.72f * fRec0[0]));
			iVec0[1] = iVec0[0];
			iRec2[1] = iRec2[0];
			fVec1[1] = fVec1[0];
			iRec3[1] = iRec3[0];
			fRec4[1] = fRec4[0];
			IOTA0 = IOTA0 + 1;
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fRec5[1] = fRec5[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
		}
	}
};
dsp* makeFe_violin()    { return new Fe_violin(); }

class Fe_celloSIG0 {
  private:
	int iVec3[2];
	int iRec7[2];
  public:
	int getNumInputsFe_celloSIG0() {
		return 0;
	}
	int getNumOutputsFe_celloSIG0() {
		return 1;
	}
	void instanceInitFe_celloSIG0(int sample_rate) {
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iVec3[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec7[l7] = 0;
		}
	}
	void fillFe_celloSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec3[0] = 1;
			iRec7[0] = (iVec3[1] + iRec7[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec7[0]));
			iVec3[1] = iVec3[0];
			iRec7[1] = iRec7[0];
		}
	}
};
static Fe_celloSIG0* newFe_celloSIG0() { return (Fe_celloSIG0*)new Fe_celloSIG0(); }
static void deleteFe_celloSIG0(Fe_celloSIG0* dsp) { delete dsp; }
static float ftbl0Fe_celloSIG0[65536];
class Fe_cello : public dsp {
 private:
	int iVec0[2];
	int iRec2[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec3[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec4[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	int IOTA0;
	float fVec2[16384];
	float fConst1;
	float fConst2;
	int iConst6;
	int iConst7;
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fConst8;
	float fConst10;
	float fConst11;
	float fRec5[2];
	float fRec1[2];
	float fConst12;
	float fRec0[2];
	float fConst13;
	float fConst14;
	float fConst15;
	float fRec10[2];
	float fRec11[2];
	float fConst16;
	float fConst17;
	float fConst18;
	float fRec13[2];
	float fRec14[2];
	float fConst19;
	float fConst20;
	float fConst21;
	float fRec16[2];
	float fRec17[2];
	float fConst22;
	float fConst23;
	float fConst24;
	float fRec19[2];
	float fRec20[2];
 public:
	Fe_cello() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fe_celloSIG0* sig0 = newFe_celloSIG0();
		sig0->instanceInitFe_celloSIG0(sample_rate);
		sig0->fillFe_celloSIG0(65536, ftbl0Fe_celloSIG0);
		deleteFe_celloSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.4f * fConst0);
		float fConst3 = 5.1f / fConst0;
		float fConst4 = 1.0737418e+09f * (fConst3 - std::rint(fConst3));
		float fConst5 = std::floor(fConst4);
		iConst6 = int(16777216.0f * (fConst4 - fConst5));
		iConst7 = int(fConst5);
		fConst8 = 2.0f * fConst0;
		float fConst9 = std::tan(std::max<float>(0.0f, std::min<float>(17278.76f / fConst0, 1.5676547f)));
		fConst10 = fConst9 * std::min<float>(3.4028235e+38f, 1.0f / (fConst9 + 1.0f));
		fConst11 = 2.0f * fConst10;
		fConst12 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst13 = std::tan(std::max<float>(0.0f, std::min<float>(307.87607f / fConst0, 1.5676547f)));
		fConst14 = -0.2f - fConst13;
		fConst15 = fConst13 * std::min<float>(3.4028235e+38f, 1.0f / (fConst13 * (fConst13 + 0.2f) + 1.0f));
		fConst16 = std::tan(std::max<float>(0.0f, std::min<float>(596.9026f / fConst0, 1.5676547f)));
		fConst17 = -0.2f - fConst16;
		fConst18 = fConst16 * std::min<float>(3.4028235e+38f, 1.0f / (fConst16 * (fConst16 + 0.2f) + 1.0f));
		fConst19 = std::tan(std::max<float>(0.0f, std::min<float>(1099.5574f / fConst0, 1.5676547f)));
		fConst20 = -0.2f - fConst19;
		fConst21 = fConst19 * std::min<float>(3.4028235e+38f, 1.0f / (fConst19 * (fConst19 + 0.2f) + 1.0f));
		fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(4712.389f / fConst0, 1.5676547f)));
		fConst23 = -0.2f - fConst22;
		fConst24 = fConst22 * std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst22 + 0.2f) + 1.0f));
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(0.13f);
		fHslider2 = FAUSTFLOAT(0.8f);
		fHslider3 = FAUSTFLOAT(0.55f);
		fHslider4 = FAUSTFLOAT(0.005f);
		fHslider5 = FAUSTFLOAT(2.2e+02f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iRec2[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec3[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec4[l4] = 0.0f;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 16384; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec8[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec9[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec1[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec0[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec10[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec11[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec13[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec14[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec16[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec17[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec19[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec20[l20] = 0.0f;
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
	virtual Fe_cello* clone() {
		return new Fe_cello();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Vibrato", &fHslider4, FAUSTFLOAT(0.005f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.02f), FAUSTFLOAT(2e-05f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Pressure", &fHslider3, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0009f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.13f), FAUSTFLOAT(0.01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00199f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.03f), FAUSTFLOAT(2.5f), FAUSTFLOAT(0.00247f));
		ui_interface->addHorizontalSlider("freq", &fHslider5, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow6 = 0.25f * fSlow5;
		float fSlow7 = 5.0f - 4.0f * float(fHslider3);
		float fSlow8 = float(fHslider4);
		float fSlow9 = fConst8 / float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			iRec2[0] = 1103515245 * iRec2[1] + 12345;
			fVec1[0] = fSlow0;
			iRec3[0] = iSlow1 * (iRec3[1] + 1);
			float fTemp0 = float(iRec3[0]);
			fRec4[0] = fSlow3 + fRec4[1] * float(fVec1[1] >= fSlow0);
			float fTemp1 = std::max<float>(0.0f, std::min<float>(fSlow4 * fRec4[0], 1.0f) * (1.0f - fSlow2 * fTemp0));
			float fTemp2 = fSlow6 * fTemp1 - fRec1[1];
			float fTemp3 = fRec1[1] + fTemp2 * std::min<float>(1.0f, std::pow(std::fabs(fSlow7 * fTemp2) + 0.75f, -4.0f));
			fVec2[IOTA0 & 16383] = fTemp3;
			int iTemp4 = 1 - iVec0[1];
			int iTemp5 = iConst6 + iRec9[1];
			iRec8[0] = ((iTemp4) ? 0 : (iConst7 + iRec8[1] + (iTemp5 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp4) ? 0 : iTemp5 & 16777215);
			float fTemp6 = fSlow9 / (fSlow8 * ftbl0Fe_celloSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec8[0] >> 6)), 65535))] * std::max<float>(0.0f, std::min<float>(fConst2 * fRec4[0], 1.0f) - fConst1 * fTemp0) + 1.0f);
			float fTemp7 = fTemp6 + -4.499995f;
			int iTemp8 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fTemp7)));
			float fTemp9 = std::floor(fTemp7);
			float fTemp10 = fTemp6 + (-6.0f - fTemp9);
			float fTemp11 = fTemp6 + (-5.0f - fTemp9);
			float fTemp12 = fTemp6 + (-4.0f - fTemp9);
			float fTemp13 = fTemp6 + (-3.0f - fTemp9);
			float fTemp14 = fTemp13 * fTemp12;
			float fTemp15 = fTemp14 * fTemp11;
			float fTemp16 = (fTemp6 + (-7.0f - fTemp9)) * (fTemp10 * (fTemp11 * (0.041666668f * fVec2[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp8))) & 16383] * fTemp12 - 0.16666667f * fTemp13 * fVec2[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp8 + 1))) & 16383]) + 0.25f * fTemp14 * fVec2[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp8 + 2))) & 16383]) - 0.16666667f * fTemp15 * fVec2[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp8 + 3))) & 16383]) + 0.041666668f * fTemp15 * fTemp10 * fVec2[(IOTA0 - std::min<int>(8196, std::max<int>(0, iTemp8 + 4))) & 16383] - fRec5[1];
			fRec5[0] = fRec5[1] + fConst11 * fTemp16;
			float fRec6 = fRec5[1] + fConst10 * fTemp16;
			fRec1[0] = 0.985f * fRec6 + fSlow5 * fTemp1 * (9.3132255e-12f * float(iRec2[0]) + 0.25f);
			fRec0[0] = fRec1[0] + fConst12 * fRec0[1] - fRec1[1];
			float fTemp17 = 1.8f * fRec0[0];
			float fTemp18 = fRec10[1] + fConst15 * (fTemp17 + fConst14 * fRec10[1] - fRec11[1]);
			fRec10[0] = 2.0f * fTemp18 - fRec10[1];
			fRec11[0] = 2.0f * (fRec11[1] + fConst13 * fTemp18) - fRec11[1];
			float fRec12 = 0.45f * fTemp18;
			float fTemp19 = fRec13[1] + fConst18 * (fTemp17 + fConst17 * fRec13[1] - fRec14[1]);
			fRec13[0] = 2.0f * fTemp19 - fRec13[1];
			fRec14[0] = 2.0f * (fRec14[1] + fConst16 * fTemp19) - fRec14[1];
			float fRec15 = 0.45f * fTemp19;
			float fTemp20 = fRec16[1] + fConst21 * (fTemp17 + fConst20 * fRec16[1] - fRec17[1]);
			fRec16[0] = 2.0f * fTemp20 - fRec16[1];
			fRec17[0] = 2.0f * (fRec17[1] + fConst19 * fTemp20) - fRec17[1];
			float fRec18 = 0.45f * fTemp20;
			float fTemp21 = fRec19[1] + fConst24 * (fTemp17 + fConst23 * fRec19[1] - fRec20[1]);
			fRec19[0] = 2.0f * fTemp21 - fRec19[1];
			fRec20[0] = 2.0f * (fRec20[1] + fConst22 * fTemp21) - fRec20[1];
			float fRec21 = 0.45f * fTemp21;
			output0[i0] = FAUSTFLOAT(1.4f * (fRec21 + fRec18 + fRec15 + fRec12 + 0.9f * fRec0[0]));
			iVec0[1] = iVec0[0];
			iRec2[1] = iRec2[0];
			fVec1[1] = fVec1[0];
			iRec3[1] = iRec3[0];
			fRec4[1] = fRec4[0];
			IOTA0 = IOTA0 + 1;
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fRec5[1] = fRec5[0];
			fRec1[1] = fRec1[0];
			fRec0[1] = fRec0[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
		}
	}
};
dsp* makeFe_cello()    { return new Fe_cello(); }

class Fe_hurdy : public dsp {
 private:
	int iVec0[2];
	int fSampleRate;
	float fConst0;
	float fConst3;
	float fConst6;
	float fConst7;
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec3[2];
	float fConst8;
	float fRec4[2];
	float fConst9;
	float fConst10;
	float fConst11;
	FAUSTFLOAT fHslider0;
	float fConst12;
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider1;
	int iRec10[2];
	int iRec11[2];
	int iRec12[2];
	float fConst13;
	float fRec5[2];
	float fRec6[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	int IOTA0;
	float fVec2[16384];
	float fConst14;
	float fConst16;
	float fConst17;
	float fRec15[2];
	float fRec14[2];
	float fConst18;
	float fRec13[2];
	FAUSTFLOAT fHslider4;
	float fVec3[16384];
	float fRec19[2];
	float fRec18[2];
	float fRec17[2];
	float fConst19;
	float fConst20;
	float fRec0[2];
	float fRec1[2];
	float fConst21;
 public:
	Fe_hurdy() {}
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
		float fConst1 = std::max<float>(0.001f, std::min<float>(9e+02f, 0.499f * fConst0)) / fConst0;
		float fConst2 = fConst0 * std::sin(6.2831855f * fConst1);
		fConst3 = 3141.5928f / fConst2;
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst1, 1.5676547f)));
		float fConst5 = std::max<float>(std::fabs(fConst3), 1.0f);
		fConst6 = fConst5 * fConst4;
		fConst7 = 1.0f / fConst5;
		fConst8 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst9 = 1.0f / std::max<float>(1.0f, 0.05f * fConst0);
		fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(7539.8223f / fConst0, 1.5676547f)));
		fConst11 = -0.5f - fConst10;
		fConst12 = 1.0f / fConst0;
		fConst13 = fConst10 * std::min<float>(3.4028235e+38f, 1.0f / (fConst10 * (fConst10 + 0.5f) + 1.0f));
		fConst14 = 2.0f * fConst0;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(17278.76f / fConst0, 1.5676547f)));
		fConst16 = fConst15 * std::min<float>(3.4028235e+38f, 1.0f / (fConst15 + 1.0f));
		fConst17 = 2.0f * fConst16;
		fConst18 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst19 = std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * (fConst3 + fConst4) + 1.0f));
		fConst20 = fConst6 * fConst19;
		fConst21 = 5586.6294f / fConst2;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(3.0f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(0.8f);
		fHslider4 = FAUSTFLOAT(0.4f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec3[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec4[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec8[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec9[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec10[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec11[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec12[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec5[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec6[l10] = 0.0f;
		}
		IOTA0 = 0;
		for (int l11 = 0; l11 < 16384; l11 = l11 + 1) {
			fVec2[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec15[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec14[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec13[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 16384; l15 = l15 + 1) {
			fVec3[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec19[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec18[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec17[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec0[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec1[l20] = 0.0f;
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
	virtual Fe_hurdy* clone() {
		return new Fe_hurdy();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Drone", &fHslider4, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Crank", &fHslider0, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0085f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Buzz", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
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
		float fSlow3 = fConst12 * float(fHslider0);
		float fSlow4 = 1.0737418e+09f * (fSlow3 - std::rint(fSlow3));
		float fSlow5 = std::floor(fSlow4);
		int iSlow6 = int(16777216.0f * (fSlow4 - fSlow5));
		int iSlow7 = int(fSlow5);
		float fSlow8 = float(fHslider1);
		float fSlow9 = fConst12 * fSlow8;
		float fSlow10 = 1.0737418e+09f * (fSlow9 - std::rint(fSlow9));
		float fSlow11 = std::floor(fSlow10);
		int iSlow12 = int(16777216.0f * (fSlow10 - fSlow11));
		int iSlow13 = int(fSlow11);
		float fSlow14 = float(fHslider3);
		float fSlow15 = fSlow14 * float(fHslider2);
		float fSlow16 = 0.25f * fSlow14;
		float fSlow17 = fConst14 / fSlow8;
		float fSlow18 = fSlow17 + -4.499995f;
		int iSlow19 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow18)));
		int iSlow20 = std::min<int>(8196, std::max<int>(0, iSlow19 + 4));
		float fSlow21 = std::floor(fSlow18);
		float fSlow22 = fSlow17 + (-6.0f - fSlow21);
		float fSlow23 = fSlow17 + (-5.0f - fSlow21);
		float fSlow24 = fSlow17 + (-4.0f - fSlow21);
		float fSlow25 = fSlow17 + (-3.0f - fSlow21);
		float fSlow26 = fSlow25 * fSlow24;
		float fSlow27 = fSlow26 * fSlow23;
		float fSlow28 = 0.041666668f * fSlow27 * fSlow22;
		int iSlow29 = std::min<int>(8196, std::max<int>(0, iSlow19 + 3));
		float fSlow30 = 0.16666667f * fSlow27;
		int iSlow31 = std::min<int>(8196, std::max<int>(0, iSlow19 + 2));
		float fSlow32 = 0.25f * fSlow26;
		int iSlow33 = std::min<int>(8196, std::max<int>(0, iSlow19 + 1));
		float fSlow34 = 0.16666667f * fSlow25;
		int iSlow35 = std::min<int>(8196, std::max<int>(0, iSlow19));
		float fSlow36 = 0.041666668f * fSlow24;
		float fSlow37 = fSlow17 + (-7.0f - fSlow21);
		float fSlow38 = float(fHslider4);
		float fSlow39 = fConst0 / fSlow8;
		float fSlow40 = fSlow39 + -4.499995f;
		int iSlow41 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow40)));
		int iSlow42 = std::min<int>(8196, std::max<int>(0, iSlow41 + 4));
		float fSlow43 = std::floor(fSlow40);
		float fSlow44 = fSlow39 + (-6.0f - fSlow43);
		float fSlow45 = fSlow39 + (-5.0f - fSlow43);
		float fSlow46 = fSlow39 + (-4.0f - fSlow43);
		float fSlow47 = fSlow39 + (-3.0f - fSlow43);
		float fSlow48 = fSlow47 * fSlow46;
		float fSlow49 = fSlow48 * fSlow45;
		float fSlow50 = 0.041666668f * fSlow49 * fSlow44;
		int iSlow51 = std::min<int>(8196, std::max<int>(0, iSlow41 + 3));
		float fSlow52 = 0.16666667f * fSlow49;
		int iSlow53 = std::min<int>(8196, std::max<int>(0, iSlow41 + 2));
		float fSlow54 = 0.25f * fSlow48;
		int iSlow55 = std::min<int>(8196, std::max<int>(0, iSlow41 + 1));
		float fSlow56 = 0.16666667f * fSlow47;
		int iSlow57 = std::min<int>(8196, std::max<int>(0, iSlow41));
		float fSlow58 = 0.041666668f * fSlow46;
		float fSlow59 = fSlow39 + (-7.0f - fSlow43);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec3[0] = iSlow1 * (iRec3[1] + 1);
			fRec4[0] = fSlow2 + fRec4[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fConst9 * fRec4[0], 1.0f) - fConst8 * float(iRec3[0]));
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow6 + iRec9[1];
			iRec8[0] = ((iTemp1) ? 0 : (iSlow7 + iRec8[1] + (iTemp2 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			int iTemp3 = iSlow12 + iRec11[1];
			iRec10[0] = ((iTemp1) ? 0 : (iSlow13 + iRec10[1] + (iTemp3 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp1) ? 0 : iTemp3 & 16777215);
			iRec12[0] = 1103515245 * iRec12[1] + 12345;
			float fTemp4 = float(iRec12[0]);
			float fTemp5 = fRec5[1] + fConst13 * (4.656613e-10f * fTemp4 * float((5.9604645e-08f * float(iRec10[0] >> 6)) < 0.06f) * float((5.9604645e-08f * float(iRec8[0] >> 6)) < 0.3f) + fConst11 * fRec5[1] - fRec6[1]);
			fRec5[0] = 2.0f * fTemp5 - fRec5[1];
			fRec6[0] = 2.0f * (fRec6[1] + fConst10 * fTemp5) - fRec6[1];
			float fRec7 = fTemp5;
			float fTemp6 = fSlow16 * fTemp0;
			float fTemp7 = fTemp6 - fRec14[1];
			float fTemp8 = fRec14[1] + fTemp7 * std::min<float>(1.0f, std::pow(std::fabs(2.2f * fTemp7) + 0.75f, -4.0f));
			fVec2[IOTA0 & 16383] = fTemp8;
			float fTemp9 = fSlow37 * (fSlow22 * (fSlow23 * (fSlow36 * fVec2[(IOTA0 - iSlow35) & 16383] - fSlow34 * fVec2[(IOTA0 - iSlow33) & 16383]) + fSlow32 * fVec2[(IOTA0 - iSlow31) & 16383]) - fSlow30 * fVec2[(IOTA0 - iSlow29) & 16383]) + fSlow28 * fVec2[(IOTA0 - iSlow20) & 16383] - fRec15[1];
			fRec15[0] = fRec15[1] + fConst17 * fTemp9;
			float fRec16 = fRec15[1] + fConst16 * fTemp9;
			float fTemp10 = fSlow14 * fTemp0 * (9.3132255e-12f * fTemp4 + 0.25f);
			fRec14[0] = fTemp10 + 0.985f * fRec16;
			fRec13[0] = fRec14[0] + fConst18 * fRec13[1] - fRec14[1];
			float fTemp11 = fTemp6 - fRec18[1];
			float fTemp12 = fRec18[1] + fTemp11 * std::min<float>(1.0f, std::pow(std::fabs(2.2f * fTemp11) + 0.75f, -4.0f));
			fVec3[IOTA0 & 16383] = fTemp12;
			float fTemp13 = fSlow59 * (fSlow44 * (fSlow45 * (fSlow58 * fVec3[(IOTA0 - iSlow57) & 16383] - fSlow56 * fVec3[(IOTA0 - iSlow55) & 16383]) + fSlow54 * fVec3[(IOTA0 - iSlow53) & 16383]) - fSlow52 * fVec3[(IOTA0 - iSlow51) & 16383]) + fSlow50 * fVec3[(IOTA0 - iSlow42) & 16383] - fRec19[1];
			fRec19[0] = fRec19[1] + fConst17 * fTemp13;
			float fRec20 = fRec19[1] + fConst16 * fTemp13;
			fRec18[0] = 0.985f * fRec20 + fTemp10;
			fRec17[0] = fRec18[0] + fConst18 * fRec17[1] - fRec18[1];
			float fTemp14 = 1.8f * (fRec17[0] + fSlow38 * fRec13[0]) + fSlow15 * fRec7 * fTemp0 - fConst7 * (fConst7 * (fConst6 * fRec0[1] + fRec1[1]) + fConst3 * fRec0[1]);
			float fTemp15 = fRec0[1] + fConst20 * fTemp14;
			fRec0[0] = 2.0f * fTemp15 - fRec0[1];
			float fTemp16 = fRec1[1] + fConst6 * fTemp15;
			fRec1[0] = 2.0f * fTemp16 - fRec1[1];
			float fRec2 = fConst19 * fTemp14 + fConst7 * (fConst7 * fTemp16 + fConst21 * fTemp15);
			output0[i0] = FAUSTFLOAT(fRec2);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec3[1] = iRec3[0];
			fRec4[1] = fRec4[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			IOTA0 = IOTA0 + 1;
			fRec15[1] = fRec15[0];
			fRec14[1] = fRec14[0];
			fRec13[1] = fRec13[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			fRec17[1] = fRec17[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFe_hurdy()    { return new Fe_hurdy(); }

class Fh_fluteSIG0 {
  private:
	int iVec2[2];
	int iRec9[2];
  public:
	int getNumInputsFh_fluteSIG0() {
		return 0;
	}
	int getNumOutputsFh_fluteSIG0() {
		return 1;
	}
	void instanceInitFh_fluteSIG0(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec2[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec9[l9] = 0;
		}
	}
	void fillFh_fluteSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec9[0] = (iVec2[1] + iRec9[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec9[0]));
			iVec2[1] = iVec2[0];
			iRec9[1] = iRec9[0];
		}
	}
};
static Fh_fluteSIG0* newFh_fluteSIG0() { return (Fh_fluteSIG0*)new Fh_fluteSIG0(); }
static void deleteFh_fluteSIG0(Fh_fluteSIG0* dsp) { delete dsp; }
static float ftbl0Fh_fluteSIG0[65536];
class Fh_flute : public dsp {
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
	float fRec2[2];
	FAUSTFLOAT fHslider0;
	float fConst4;
	int iRec6[2];
	float fRec3[2];
	float fRec4[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst5;
	float fConst6;
	int iConst10;
	int iConst11;
	int iRec10[2];
	int iRec11[2];
	FAUSTFLOAT fHslider3;
	float fConst12;
	int iRec7[2];
	int iRec8[2];
	float fConst13;
	int iRec12[2];
	int iRec13[2];
	FAUSTFLOAT fHslider4;
	float fConst14;
	int iRec14[2];
	int iRec15[2];
 public:
	Fh_flute() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fh_fluteSIG0* sig0 = newFh_fluteSIG0();
		sig0->instanceInitFh_fluteSIG0(sample_rate);
		sig0->fillFh_fluteSIG0(65536, ftbl0Fh_fluteSIG0);
		deleteFh_fluteSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.08f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.02f * fConst0);
		fConst3 = std::exp(-(2e+01f / fConst0));
		fConst4 = 6.2831855f / fConst0;
		fConst5 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst6 = 1.0f / std::max<float>(1.0f, 0.5f * fConst0);
		float fConst7 = 5.0f / fConst0;
		float fConst8 = 1.0737418e+09f * (fConst7 - std::rint(fConst7));
		float fConst9 = std::floor(fConst8);
		iConst10 = int(16777216.0f * (fConst8 - fConst9));
		iConst11 = int(fConst9);
		fConst12 = 3.0f / fConst0;
		fConst13 = 2.0f / fConst0;
		fConst14 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(0.06f);
		fHslider3 = FAUSTFLOAT(0.004f);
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
			fRec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec6[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec10[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec11[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec7[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec8[l13] = 0;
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
	virtual Fh_flute* clone() {
		return new Fh_flute();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider2, FAUSTFLOAT(0.06f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.00059f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Breath", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Vibrato", &fHslider3, FAUSTFLOAT(0.004f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.02f), FAUSTFLOAT(2e-05f));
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
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * fSlow3, 1.5676547f)));
		float fSlow5 = -0.33333334f - fSlow4;
		float fSlow6 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 * (fSlow4 + 0.33333334f) + 1.0f));
		float fSlow7 = float(fHslider1);
		float fSlow8 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider2));
		float fSlow9 = float(fHslider3);
		float fSlow10 = fConst12 * fSlow3;
		float fSlow11 = fConst13 * fSlow3;
		float fSlow12 = float(fHslider4);
		float fSlow13 = 0.25f * fSlow12;
		float fSlow14 = fConst14 * fSlow3;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = float(iRec0[0]);
			float fTemp1 = fConst1 * fTemp0;
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp2 = fSlow0 - fVec1[1];
			float fTemp3 = fTemp2 * float(fTemp2 > 0.0f);
			float fTemp4 = ((fTemp3 > fRec2[1]) ? 0.0f : fConst3);
			fRec2[0] = fTemp3 * (1.0f - fTemp4) + fRec2[1] * fTemp4;
			iRec6[0] = 1103515245 * iRec6[1] + 12345;
			float fTemp5 = fRec3[1] + fSlow6 * (4.656613e-10f * float(iRec6[0]) + fSlow5 * fRec3[1] - fRec4[1]);
			fRec3[0] = 2.0f * fTemp5 - fRec3[1];
			fRec4[0] = 2.0f * (fRec4[1] + fSlow4 * fTemp5) - fRec4[1];
			float fRec5 = fTemp5;
			int iTemp6 = 1 - iVec0[1];
			int iTemp7 = iConst10 + iRec11[1];
			iRec10[0] = ((iTemp6) ? 0 : (iConst11 + iRec10[1] + (iTemp7 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp6) ? 0 : iTemp7 & 16777215);
			float fTemp8 = fSlow9 * ftbl0Fh_fluteSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec10[0] >> 6)), 65535))] * std::max<float>(0.0f, std::min<float>(fConst6 * fRec1[0], 1.0f) - fConst5 * fTemp0) + 1.0f;
			float fTemp9 = fSlow10 * fTemp8;
			float fTemp10 = 1.0737418e+09f * (fTemp9 - std::rint(fTemp9));
			float fTemp11 = std::floor(fTemp10);
			int iTemp12 = iRec8[1] + int(16777216.0f * (fTemp10 - fTemp11));
			iRec7[0] = ((iTemp6) ? 0 : (iRec7[1] + int(fTemp11) + (iTemp12 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp6) ? 0 : iTemp12 & 16777215);
			float fTemp13 = 5.9604645e-08f * float(iRec7[0] >> 6);
			float fTemp14 = fSlow11 * fTemp8;
			float fTemp15 = 1.0737418e+09f * (fTemp14 - std::rint(fTemp14));
			float fTemp16 = std::floor(fTemp15);
			int iTemp17 = iRec13[1] + int(16777216.0f * (fTemp15 - fTemp16));
			iRec12[0] = ((iTemp6) ? 0 : (iRec12[1] + int(fTemp16) + (iTemp17 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp6) ? 0 : iTemp17 & 16777215);
			float fTemp18 = 5.9604645e-08f * float(iRec12[0] >> 6);
			float fTemp19 = fSlow14 * fTemp8;
			float fTemp20 = 1.0737418e+09f * (fTemp19 - std::rint(fTemp19));
			float fTemp21 = std::floor(fTemp20);
			int iTemp22 = iRec15[1] + int(16777216.0f * (fTemp20 - fTemp21));
			iRec14[0] = ((iTemp6) ? 0 : (iRec14[1] + int(fTemp21) + (iTemp22 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp6) ? 0 : iTemp22 & 16777215);
			float fTemp23 = 5.9604645e-08f * float(iRec14[0] >> 6);
			output0[i0] = FAUSTFLOAT(fSlow12 * ((std::sin(6.2831855f * (fTemp23 - std::floor(fTemp23))) + fSlow13 * std::sin(6.2831855f * (fTemp18 - std::floor(fTemp18))) + 0.08f * std::sin(6.2831855f * (fTemp13 - std::floor(fTemp13)))) * std::max<float>(0.0f, std::min<float>(fSlow8 * fRec1[0], 1.0f) - fTemp1) + fSlow7 * fRec5 * (fRec2[0] + 0.25f) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) - fTemp1)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			iRec6[1] = iRec6[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
		}
	}
};
dsp* makeFh_flute()    { return new Fh_flute(); }

/* link with : "" */
class Fh_saxSIG0 {
  private:
	int iVec2[2];
	int iRec12[2];
  public:
	int getNumInputsFh_saxSIG0() {
		return 0;
	}
	int getNumOutputsFh_saxSIG0() {
		return 1;
	}
	void instanceInitFh_saxSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec12[l5] = 0;
		}
	}
	void fillFh_saxSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec12[0] = (iVec2[1] + iRec12[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec12[0]));
			iVec2[1] = iVec2[0];
			iRec12[1] = iRec12[0];
		}
	}
};
static Fh_saxSIG0* newFh_saxSIG0() { return (Fh_saxSIG0*)new Fh_saxSIG0(); }
static void deleteFh_saxSIG0(Fh_saxSIG0* dsp) { delete dsp; }
static float ftbl0Fh_saxSIG0[65536];
static float Fh_sax_faustpower2_f(float value) {
	return value * value;
}
class Fh_sax : public dsp {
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
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst5;
	float fConst9;
	float fConst12;
	float fConst13;
	float fConst16;
	float fConst19;
	float fConst20;
	int iConst24;
	int iConst25;
	int iRec13[2];
	int iRec14[2];
	FAUSTFLOAT fHslider3;
	float fConst26;
	float fRec15[2];
	float fConst27;
	float fConst28;
	int iConst32;
	int iConst33;
	int iRec16[2];
	int iRec17[2];
	FAUSTFLOAT fHslider4;
	float fConst34;
	int iRec18[2];
	int iRec19[2];
	float fVec3[2];
	float fConst35;
	int IOTA0;
	float fVec4[8192];
	float fConst36;
	int iRec20[2];
	int iRec21[2];
	float fConst37;
	float fConst38;
	float fRec9[2];
	float fRec10[2];
	float fConst39;
	float fConst40;
	float fConst41;
	float fRec6[2];
	float fRec7[2];
	float fConst42;
	float fRec3[2];
	float fRec4[2];
	float fVec5[2];
	float fConst43;
	float fRec2[2];
 public:
	Fh_sax() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fh_saxSIG0* sig0 = newFh_saxSIG0();
		sig0->instanceInitFh_saxSIG0(sample_rate);
		sig0->fillFh_saxSIG0(65536, ftbl0Fh_saxSIG0);
		deleteFh_saxSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.08f * fConst0);
		float fConst2 = std::max<float>(1.0f, 0.1f * fConst0);
		fConst3 = 0.1f / fConst2;
		fConst4 = tanhf(0.2f);
		fConst5 = 3.1415927f / fConst0;
		float fConst6 = 0.499f * fConst0;
		float fConst7 = std::max<float>(0.001f, std::min<float>(1.45e+03f, fConst6)) / fConst0;
		float fConst8 = fConst0 * std::sin(6.2831855f * fConst7);
		fConst9 = 3141.5928f / fConst8;
		float fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst7, 1.5676547f)));
		float fConst11 = std::max<float>(std::fabs(fConst9), 1.0f);
		fConst12 = fConst11 * fConst10;
		fConst13 = 1.0f / fConst11;
		float fConst14 = std::max<float>(0.001f, std::min<float>(6.2e+02f, fConst6)) / fConst0;
		float fConst15 = fConst0 * std::sin(6.2831855f * fConst14);
		fConst16 = 1884.9556f / fConst15;
		float fConst17 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst14, 1.5676547f)));
		float fConst18 = std::max<float>(std::fabs(fConst16), 1.0f);
		fConst19 = fConst18 * fConst17;
		fConst20 = 1.0f / fConst18;
		float fConst21 = 31.0f / fConst0;
		float fConst22 = 1.0737418e+09f * (fConst21 - std::rint(fConst21));
		float fConst23 = std::floor(fConst22);
		iConst24 = int(16777216.0f * (fConst22 - fConst23));
		iConst25 = int(fConst23);
		fConst26 = std::exp(-(25.0f / fConst0));
		fConst27 = 1.0f / fConst2;
		fConst28 = 1.0f / std::max<float>(1.0f, 0.4f * fConst0);
		float fConst29 = 5.3f / fConst0;
		float fConst30 = 1.0737418e+09f * (fConst29 - std::rint(fConst29));
		float fConst31 = std::floor(fConst30);
		iConst32 = int(16777216.0f * (fConst30 - fConst31));
		iConst33 = int(fConst31);
		fConst34 = 1.0f / fConst0;
		fConst35 = 0.25f * fConst0;
		fConst36 = 0.7f * fConst0;
		fConst37 = std::min<float>(3.4028235e+38f, 1.0f / (fConst17 * (fConst16 + fConst17) + 1.0f));
		fConst38 = fConst19 * fConst37;
		fConst39 = 4734.7944f / fConst15;
		fConst40 = std::min<float>(3.4028235e+38f, 1.0f / (fConst10 * (fConst9 + fConst10) + 1.0f));
		fConst41 = fConst12 * fConst40;
		fConst42 = 7033.15f / fConst8;
		fConst43 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.04f);
		fHslider1 = FAUSTFLOAT(3.5e+03f);
		fHslider2 = FAUSTFLOAT(0.8f);
		fHslider3 = FAUSTFLOAT(0.25f);
		fHslider4 = FAUSTFLOAT(2.2e+02f);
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
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec15[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec16[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec17[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec18[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec19[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fVec3[l13] = 0.0f;
		}
		IOTA0 = 0;
		for (int l14 = 0; l14 < 8192; l14 = l14 + 1) {
			fVec4[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec20[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec21[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec9[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec10[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec6[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec7[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec3[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec4[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fVec5[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec2[l24] = 0.0f;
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
	virtual Fh_sax* clone() {
		return new Fh_sax();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Growl", &fHslider3, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Reed", &fHslider1, FAUSTFLOAT(3.5e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.5f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider0, FAUSTFLOAT(0.04f), FAUSTFLOAT(0.005f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.000495f));
		ui_interface->addHorizontalSlider("freq", &fHslider4, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = 1.0f / fSlow3;
		float fSlow5 = float(fHslider2);
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * (fSlow5 * float(fHslider1) + 9e+02f), 1.5676547f)));
		float fSlow7 = fSlow6 + 1.4142135f;
		float fSlow8 = float(fHslider3);
		float fSlow9 = float(fHslider4);
		float fSlow10 = std::max<float>(fSlow9, 23.44895f);
		float fSlow11 = std::max<float>(2e+01f, std::fabs(fSlow10));
		float fSlow12 = fConst34 * fSlow11;
		float fSlow13 = 1.0737418e+09f * (fSlow12 - std::rint(fSlow12));
		float fSlow14 = std::floor(fSlow13);
		int iSlow15 = int(16777216.0f * (fSlow13 - fSlow14));
		int iSlow16 = int(fSlow14);
		float fSlow17 = fConst35 / fSlow11;
		float fSlow18 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst36 / fSlow10));
		int iSlow19 = int(fSlow18);
		int iSlow20 = iSlow19 + 1;
		float fSlow21 = std::floor(fSlow18);
		float fSlow22 = fSlow18 - fSlow21;
		float fSlow23 = fSlow21 + (1.0f - fSlow18);
		float fSlow24 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 * fSlow7 + 1.0f));
		float fSlow25 = 2.0f * fSlow24;
		float fSlow26 = 2.0f * fSlow6;
		float fSlow27 = 0.6f * fSlow5;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = float(iRec0[0]);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iConst24 + iRec14[1];
			iRec13[0] = ((iTemp1) ? 0 : (iConst25 + iRec13[1] + (iTemp2 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = fSlow0 - fVec1[1];
			float fTemp4 = fTemp3 * float(fTemp3 > 0.0f);
			float fTemp5 = ((fTemp4 > fRec15[1]) ? 0.0f : fConst26);
			fRec15[0] = fTemp4 * (1.0f - fTemp5) + fRec15[1] * fTemp5;
			int iTemp6 = iConst32 + iRec17[1];
			iRec16[0] = ((iTemp1) ? 0 : (iConst33 + iRec16[1] + (iTemp6 >> 24)) & 1073741823);
			iRec17[0] = ((iTemp1) ? 0 : iTemp6 & 16777215);
			float fTemp7 = std::fabs(fSlow9 * (0.005f * ftbl0Fh_saxSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec16[0] >> 6)), 65535))] * std::max<float>(0.0f, std::min<float>(fConst28 * fRec1[0], 1.0f) - fConst27 * fTemp0) + (1.0f - 0.02f * fRec15[0])));
			float fTemp8 = fConst34 * fTemp7;
			int iTemp9 = iSlow15 + iRec19[1];
			iRec18[0] = ((iTemp1) ? 0 : (iSlow16 + iRec18[1] + (iTemp9 >> 24)) & 1073741823);
			iRec19[0] = ((iTemp1) ? 0 : iTemp9 & 16777215);
			float fTemp10 = Fh_sax_faustpower2_f(1.1920929e-07f * float(iRec18[0] >> 6) + -1.0f);
			fVec3[0] = fTemp10;
			float fTemp11 = fSlow17 * float(iVec0[1]) * (fTemp10 - fVec3[1]);
			fVec4[IOTA0 & 8191] = fTemp11;
			float fTemp12 = 1.0737418e+09f * (fTemp8 - std::floor(fTemp8));
			float fTemp13 = std::floor(fTemp12);
			int iTemp14 = iRec21[1] + int(16777216.0f * (fTemp12 - fTemp13));
			int iTemp15 = iRec20[1] + int(fTemp13) + (iTemp14 >> 24);
			iRec20[0] = iTemp15 & 1073741823;
			iRec21[0] = iTemp14 & 16777215;
			int iRec22 = iTemp15;
			float fTemp16 = float(iRec22 & 1073741823);
			float fTemp17 = (2.0f * ((iRec22 > 1073741823) ? 9.313226e-10f * fTemp16 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp7)) + 1.0f : 9.313226e-10f * fTemp16) + 0.3f * (fTemp11 - (fSlow23 * fVec4[(IOTA0 - iSlow19) & 8191] + fSlow22 * fVec4[(IOTA0 - iSlow20) & 8191])) + (-1.0f - fTemp8)) * (fSlow8 * ftbl0Fh_saxSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec13[0] >> 6)), 65535))] + 1.0f) - fConst20 * (fConst20 * (fConst19 * fRec9[1] + fRec10[1]) + fConst16 * fRec9[1]);
			float fTemp18 = fRec9[1] + fConst38 * fTemp17;
			fRec9[0] = 2.0f * fTemp18 - fRec9[1];
			float fTemp19 = fRec10[1] + fConst19 * fTemp18;
			fRec10[0] = 2.0f * fTemp19 - fRec10[1];
			float fRec11 = fConst37 * fTemp17 + fConst20 * (fConst20 * fTemp19 + fConst39 * fTemp18);
			float fTemp20 = fRec11 - fConst13 * (fConst13 * (fConst12 * fRec6[1] + fRec7[1]) + fConst9 * fRec6[1]);
			float fTemp21 = fRec6[1] + fConst41 * fTemp20;
			fRec6[0] = 2.0f * fTemp21 - fRec6[1];
			float fTemp22 = fRec7[1] + fConst12 * fTemp21;
			fRec7[0] = 2.0f * fTemp22 - fRec7[1];
			float fRec8 = fConst40 * fTemp20 + fConst13 * (fConst13 * fTemp22 + fConst42 * fTemp21);
			float fTemp23 = fRec8 - (fSlow7 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow25 * fTemp23;
			float fTemp24 = fRec3[1] + fSlow24 * fTemp23;
			fRec4[0] = fRec4[1] + fSlow26 * fTemp24;
			float fRec5 = fRec4[1] + fSlow6 * fTemp24;
			float fTemp25 = tanhf(fRec5 + 0.2f);
			fVec5[0] = fTemp25 - fConst4;
			fRec2[0] = fConst43 * fRec2[1] + fTemp25 - fVec5[1] - fConst4;
			output0[i0] = FAUSTFLOAT(fSlow27 * fRec2[0] * std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], std::max<float>(fConst3 * (fSlow3 - fRec1[0]) + 1.0f, 0.9f)) * (1.0f - fConst1 * fTemp0)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			fRec15[1] = fRec15[0];
			iRec16[1] = iRec16[0];
			iRec17[1] = iRec17[0];
			iRec18[1] = iRec18[0];
			iRec19[1] = iRec19[0];
			fVec3[1] = fVec3[0];
			IOTA0 = IOTA0 + 1;
			iRec20[1] = iRec20[0];
			iRec21[1] = iRec21[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fVec5[1] = fVec5[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFh_sax()    { return new Fh_sax(); }

class Fh_clar : public dsp {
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
	int iRec5[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider2;
	float fConst3;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider3;
	float fConst4;
	int iRec8[2];
	int iRec9[2];
	float fConst5;
	int iRec10[2];
	int iRec11[2];
	float fConst6;
	int iRec12[2];
	int iRec13[2];
	float fConst7;
	int iRec14[2];
	int iRec15[2];
	float fConst8;
	int iRec16[2];
	int iRec17[2];
	FAUSTFLOAT fHslider4;
 public:
	Fh_clar() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.07f * fConst0);
		fConst2 = 9.424778f / fConst0;
		fConst3 = 11.0f / fConst0;
		fConst4 = 9.0f / fConst0;
		fConst5 = 7.0f / fConst0;
		fConst6 = 5.0f / fConst0;
		fConst7 = 3.0f / fConst0;
		fConst8 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.05f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.1f);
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
			iRec17[l18] = 0;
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
	virtual Fh_clar* clone() {
		return new Fh_clar();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Mellow", &fHslider3, FAUSTFLOAT(1.3f), FAUSTFLOAT(0.6f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0024f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Air", &fHslider2, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider0, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.00059f));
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
		float fSlow3 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = float(fHslider1);
		float fSlow5 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * fSlow4, 1.5676547f)));
		float fSlow6 = -0.25f - fSlow5;
		float fSlow7 = fSlow5 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow5 * (fSlow5 + 0.25f) + 1.0f));
		float fSlow8 = float(fHslider2);
		float fSlow9 = fConst3 * fSlow4;
		float fSlow10 = 1.0737418e+09f * (fSlow9 - std::rint(fSlow9));
		float fSlow11 = std::floor(fSlow10);
		int iSlow12 = int(16777216.0f * (fSlow10 - fSlow11));
		int iSlow13 = int(fSlow11);
		float fSlow14 = float(fHslider3);
		float fSlow15 = 1.0f / std::pow(11.0f, fSlow14);
		float fSlow16 = fConst4 * fSlow4;
		float fSlow17 = 1.0737418e+09f * (fSlow16 - std::rint(fSlow16));
		float fSlow18 = std::floor(fSlow17);
		int iSlow19 = int(16777216.0f * (fSlow17 - fSlow18));
		int iSlow20 = int(fSlow18);
		float fSlow21 = 1.0f / std::pow(9.0f, fSlow14);
		float fSlow22 = fConst5 * fSlow4;
		float fSlow23 = 1.0737418e+09f * (fSlow22 - std::rint(fSlow22));
		float fSlow24 = std::floor(fSlow23);
		int iSlow25 = int(16777216.0f * (fSlow23 - fSlow24));
		int iSlow26 = int(fSlow24);
		float fSlow27 = 1.0f / std::pow(7.0f, fSlow14);
		float fSlow28 = fConst6 * fSlow4;
		float fSlow29 = 1.0737418e+09f * (fSlow28 - std::rint(fSlow28));
		float fSlow30 = std::floor(fSlow29);
		int iSlow31 = int(16777216.0f * (fSlow29 - fSlow30));
		int iSlow32 = int(fSlow30);
		float fSlow33 = 1.0f / std::pow(5.0f, fSlow14);
		float fSlow34 = fConst7 * fSlow4;
		float fSlow35 = 1.0737418e+09f * (fSlow34 - std::rint(fSlow34));
		float fSlow36 = std::floor(fSlow35);
		int iSlow37 = int(16777216.0f * (fSlow35 - fSlow36));
		int iSlow38 = int(fSlow36);
		float fSlow39 = 1.0f / std::pow(3.0f, fSlow14);
		float fSlow40 = fConst8 * fSlow4;
		float fSlow41 = 1.0737418e+09f * (fSlow40 - std::rint(fSlow40));
		float fSlow42 = std::floor(fSlow41);
		int iSlow43 = int(16777216.0f * (fSlow41 - fSlow42));
		int iSlow44 = int(fSlow42);
		float fSlow45 = 1.0f / std::pow(1.0f, fSlow14);
		float fSlow46 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp0 = fRec2[1] + fSlow7 * (4.656613e-10f * float(iRec5[0]) + fSlow6 * fRec2[1] - fRec3[1]);
			fRec2[0] = 2.0f * fTemp0 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fSlow5 * fTemp0) - fRec3[1];
			float fRec4 = fTemp0;
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow12 + iRec7[1];
			iRec6[0] = ((iTemp1) ? 0 : (iSlow13 + iRec6[1] + (iTemp2 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = 5.9604645e-08f * float(iRec6[0] >> 6);
			int iTemp4 = iSlow19 + iRec9[1];
			iRec8[0] = ((iTemp1) ? 0 : (iSlow20 + iRec8[1] + (iTemp4 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp1) ? 0 : iTemp4 & 16777215);
			float fTemp5 = 5.9604645e-08f * float(iRec8[0] >> 6);
			int iTemp6 = iSlow25 + iRec11[1];
			iRec10[0] = ((iTemp1) ? 0 : (iSlow26 + iRec10[1] + (iTemp6 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp1) ? 0 : iTemp6 & 16777215);
			float fTemp7 = 5.9604645e-08f * float(iRec10[0] >> 6);
			int iTemp8 = iSlow31 + iRec13[1];
			iRec12[0] = ((iTemp1) ? 0 : (iSlow32 + iRec12[1] + (iTemp8 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp1) ? 0 : iTemp8 & 16777215);
			float fTemp9 = 5.9604645e-08f * float(iRec12[0] >> 6);
			int iTemp10 = iSlow37 + iRec15[1];
			iRec14[0] = ((iTemp1) ? 0 : (iSlow38 + iRec14[1] + (iTemp10 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp1) ? 0 : iTemp10 & 16777215);
			float fTemp11 = 5.9604645e-08f * float(iRec14[0] >> 6);
			int iTemp12 = iSlow43 + iRec17[1];
			iRec16[0] = ((iTemp1) ? 0 : (iSlow44 + iRec16[1] + (iTemp12 >> 24)) & 1073741823);
			iRec17[0] = ((iTemp1) ? 0 : iTemp12 & 16777215);
			float fTemp13 = 5.9604645e-08f * float(iRec16[0] >> 6);
			output0[i0] = FAUSTFLOAT(fSlow46 * (0.7f * (fSlow45 * std::sin(6.2831855f * (fTemp13 - std::floor(fTemp13))) + fSlow39 * std::sin(6.2831855f * (fTemp11 - std::floor(fTemp11))) + fSlow33 * std::sin(6.2831855f * (fTemp9 - std::floor(fTemp9))) + fSlow27 * std::sin(6.2831855f * (fTemp7 - std::floor(fTemp7))) + fSlow21 * std::sin(6.2831855f * (fTemp5 - std::floor(fTemp5))) + fSlow15 * std::sin(6.2831855f * (fTemp3 - std::floor(fTemp3)))) + fSlow8 * fRec4) * std::max<float>(0.0f, std::min<float>(fSlow3 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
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
dsp* makeFh_clar()    { return new Fh_clar(); }

/* link with : "" */
class Fh_harmonicaSIG0 {
  private:
	int iVec2[2];
	int iRec6[2];
  public:
	int getNumInputsFh_harmonicaSIG0() {
		return 0;
	}
	int getNumOutputsFh_harmonicaSIG0() {
		return 1;
	}
	void instanceInitFh_harmonicaSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec6[l5] = 0;
		}
	}
	void fillFh_harmonicaSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec6[0] = (iVec2[1] + iRec6[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec6[0]));
			iVec2[1] = iVec2[0];
			iRec6[1] = iRec6[0];
		}
	}
};
static Fh_harmonicaSIG0* newFh_harmonicaSIG0() { return (Fh_harmonicaSIG0*)new Fh_harmonicaSIG0(); }
static void deleteFh_harmonicaSIG0(Fh_harmonicaSIG0* dsp) { delete dsp; }
static float ftbl0Fh_harmonicaSIG0[65536];
static float Fh_harmonica_faustpower2_f(float value) {
	return value * value;
}
class Fh_harmonica : public dsp {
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
	FAUSTFLOAT fHslider0;
	float fConst4;
	int iRec7[2];
	int iRec8[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	FAUSTFLOAT fHslider2;
	int iRec10[2];
	int iRec11[2];
	float fVec3[2];
	float fConst6;
	int IOTA0;
	float fVec4[8192];
	float fConst7;
	float fConst8;
	float fRec12[2];
	FAUSTFLOAT fHslider3;
	int iRec13[2];
	int iRec14[2];
	float fVec5[2];
	float fVec6[8192];
	float fConst9;
	float fVec7[2];
	float fConst10;
	float fRec9[2];
	float fRec3[2];
	float fRec4[2];
	float fVec8[2];
	float fRec2[2];
	FAUSTFLOAT fHslider4;
 public:
	Fh_harmonica() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fh_harmonicaSIG0* sig0 = newFh_harmonicaSIG0();
		sig0->instanceInitFh_harmonicaSIG0(sample_rate);
		sig0->fillFh_harmonicaSIG0(65536, ftbl0Fh_harmonicaSIG0);
		deleteFh_harmonicaSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.07f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.03f * fConst0);
		fConst3 = tanhf(0.2f);
		fConst4 = 1.0f / fConst0;
		fConst5 = 3.1415927f / fConst0;
		fConst6 = 0.25f * fConst0;
		fConst7 = 0.7f * fConst0;
		fConst8 = std::exp(-(11.111111f / fConst0));
		fConst9 = 0.75f * fConst0;
		fConst10 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(5.0f);
		fHslider1 = FAUSTFLOAT(0.7f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.03f);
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
			fVec3[l10] = 0.0f;
		}
		IOTA0 = 0;
		for (int l11 = 0; l11 < 8192; l11 = l11 + 1) {
			fVec4[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec12[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec13[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec14[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fVec5[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 8192; l16 = l16 + 1) {
			fVec6[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fVec7[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec9[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec3[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec4[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fVec8[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec2[l22] = 0.0f;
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
	virtual Fh_harmonica* clone() {
		return new Fh_harmonica();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Bend", &fHslider3, FAUSTFLOAT(0.03f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.12f), FAUSTFLOAT(0.00012f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Hands", &fHslider0, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0085f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Cup", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = fConst4 * float(fHslider0);
		float fSlow4 = 1.0737418e+09f * (fSlow3 - std::rint(fSlow3));
		float fSlow5 = std::floor(fSlow4);
		int iSlow6 = int(16777216.0f * (fSlow4 - fSlow5));
		int iSlow7 = int(fSlow5);
		float fSlow8 = 4.5e+02f * float(fHslider1);
		float fSlow9 = float(fHslider2);
		float fSlow10 = std::max<float>(1.004f * fSlow9, 23.44895f);
		float fSlow11 = std::max<float>(2e+01f, std::fabs(fSlow10));
		float fSlow12 = fConst4 * fSlow11;
		float fSlow13 = 1.0737418e+09f * (fSlow12 - std::rint(fSlow12));
		float fSlow14 = std::floor(fSlow13);
		int iSlow15 = int(16777216.0f * (fSlow13 - fSlow14));
		int iSlow16 = int(fSlow14);
		float fSlow17 = fConst6 / fSlow11;
		float fSlow18 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst7 / fSlow10));
		int iSlow19 = int(fSlow18);
		int iSlow20 = iSlow19 + 1;
		float fSlow21 = std::floor(fSlow18);
		float fSlow22 = fSlow18 - fSlow21;
		float fSlow23 = fSlow21 + (1.0f - fSlow18);
		float fSlow24 = float(fHslider3);
		float fSlow25 = 0.8f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow6 + iRec8[1];
			iRec7[0] = ((iTemp0) ? 0 : (iSlow7 + iRec7[1] + (iTemp1 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * (fSlow8 * (ftbl0Fh_harmonicaSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec7[0] >> 6)), 65535))] + 1.0f) + 9e+02f), 1.5676547f)));
			int iTemp3 = iSlow15 + iRec11[1];
			iRec10[0] = ((iTemp0) ? 0 : (iSlow16 + iRec10[1] + (iTemp3 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp0) ? 0 : iTemp3 & 16777215);
			float fTemp4 = Fh_harmonica_faustpower2_f(1.1920929e-07f * float(iRec10[0] >> 6) + -1.0f);
			fVec3[0] = fTemp4;
			float fTemp5 = float(iVec0[1]);
			float fTemp6 = fSlow17 * fTemp5 * (fTemp4 - fVec3[1]);
			fVec4[IOTA0 & 8191] = fTemp6;
			float fTemp7 = 0.6f * (fTemp6 - (fSlow23 * fVec4[(IOTA0 - iSlow19) & 8191] + fSlow22 * fVec4[(IOTA0 - iSlow20) & 8191]));
			float fTemp8 = fSlow0 - fVec1[1];
			float fTemp9 = fTemp8 * float(fTemp8 > 0.0f);
			float fTemp10 = ((fTemp9 > fRec12[1]) ? 0.0f : fConst8);
			fRec12[0] = fTemp9 * (1.0f - fTemp10) + fRec12[1] * fTemp10;
			float fTemp11 = std::max<float>(fSlow9 * (1.0f - fSlow24 * fRec12[0]), 23.44895f);
			float fTemp12 = std::max<float>(2e+01f, std::fabs(fTemp11));
			float fTemp13 = fConst4 * fTemp12;
			float fTemp14 = 1.0737418e+09f * (fTemp13 - std::rint(fTemp13));
			float fTemp15 = std::floor(fTemp14);
			int iTemp16 = iRec14[1] + int(16777216.0f * (fTemp14 - fTemp15));
			iRec13[0] = ((iTemp0) ? 0 : (iRec13[1] + int(fTemp15) + (iTemp16 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp0) ? 0 : iTemp16 & 16777215);
			float fTemp17 = Fh_harmonica_faustpower2_f(1.1920929e-07f * float(iRec13[0] >> 6) + -1.0f);
			fVec5[0] = fTemp17;
			float fTemp18 = fTemp5 * (fTemp17 - fVec5[1]) / fTemp12;
			fVec6[IOTA0 & 8191] = fTemp18;
			float fTemp19 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst9 / fTemp11));
			int iTemp20 = int(fTemp19);
			float fTemp21 = std::floor(fTemp19);
			float fTemp22 = fConst6 * (fTemp18 - fVec6[(IOTA0 - iTemp20) & 8191] * (fTemp21 + (1.0f - fTemp19)) - (fTemp19 - fTemp21) * fVec6[(IOTA0 - (iTemp20 + 1)) & 8191]);
			fVec7[0] = fTemp22 + fTemp7;
			fRec9[0] = fTemp7 + fConst10 * fRec9[1] + fTemp22 - fVec7[1];
			float fTemp23 = fRec3[1] + fTemp2 * (fRec9[0] + fRec3[1] * (-0.71428573f - fTemp2) - fRec4[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp2 * (fTemp2 + 0.71428573f) + 1.0f));
			fRec3[0] = 2.0f * fTemp23 - fRec3[1];
			fRec4[0] = 2.0f * (fRec4[1] + fTemp2 * fTemp23) - fRec4[1];
			float fRec5 = fTemp23;
			float fTemp24 = tanhf(1.6f * fRec5 + 0.2f);
			fVec8[0] = fTemp24 - fConst3;
			fRec2[0] = fConst10 * fRec2[1] + fTemp24 - fVec8[1] - fConst3;
			output0[i0] = FAUSTFLOAT(fSlow25 * fRec2[0] * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			fVec3[1] = fVec3[0];
			IOTA0 = IOTA0 + 1;
			fRec12[1] = fRec12[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			fVec5[1] = fVec5[0];
			fVec7[1] = fVec7[0];
			fRec9[1] = fRec9[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fVec8[1] = fVec8[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFh_harmonica()    { return new Fh_harmonica(); }

class Fh_horn : public dsp {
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
	float fConst3;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst4;
	float fConst5;
	float fConst6;
	float fConst7;
	int iRec5[2];
	int iRec6[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fConst8;
	float fRec9[2];
	int iRec7[2];
	int iRec8[2];
	float fRec2[2];
	float fRec3[2];
 public:
	Fh_horn() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.18f * fConst0);
		float fConst2 = std::max<float>(1.0f, 0.2f * fConst0);
		fConst3 = 0.1f / fConst2;
		fConst4 = 3.1415927f / fConst0;
		fConst5 = 1.0f / std::max<float>(1.0f, 0.15f * fConst0);
		fConst6 = 0.3f / fConst2;
		fConst7 = 1.0f / fConst0;
		fConst8 = std::exp(-(2e+01f / fConst0));
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.09f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(9e+02f);
		fHslider3 = FAUSTFLOAT(0.5f);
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
			fRec9[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec7[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec8[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec2[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec3[l10] = 0.0f;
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
	virtual Fh_horn* clone() {
		return new Fh_horn();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Brass", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider0, FAUSTFLOAT(0.09f), FAUSTFLOAT(0.01f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00099f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Open", &fHslider2, FAUSTFLOAT(9e+02f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(6e+03f), FAUSTFLOAT(5.9f));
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
		float fSlow3 = std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = 1.0f / fSlow3;
		float fSlow5 = float(fHslider1);
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * (float(fHslider2) + 3.0f * fSlow5), 1.5676547f)));
		float fSlow7 = fSlow6 + 1.4142135f;
		float fSlow8 = fConst7 * fSlow5;
		float fSlow9 = 1.0737418e+09f * (fSlow8 - std::rint(fSlow8));
		float fSlow10 = std::floor(fSlow9);
		int iSlow11 = int(16777216.0f * (fSlow9 - fSlow10));
		int iSlow12 = int(fSlow10);
		float fSlow13 = float(fHslider4);
		float fSlow14 = fSlow13 * float(fHslider3);
		float fSlow15 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 * fSlow7 + 1.0f));
		float fSlow16 = 2.0f * fSlow15;
		float fSlow17 = 2.0f * fSlow6;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = float(iRec0[0]);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp1 = fSlow4 * fRec1[0];
			float fTemp2 = fSlow3 - fRec1[0];
			int iTemp3 = 1 - iVec0[1];
			int iTemp4 = iSlow11 + iRec6[1];
			iRec5[0] = ((iTemp3) ? 0 : (iSlow12 + iRec5[1] + (iTemp4 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp3) ? 0 : iTemp4 & 16777215);
			float fTemp5 = 5.9604645e-08f * float(iRec5[0] >> 6);
			float fTemp6 = fSlow0 - fVec1[1];
			float fTemp7 = fTemp6 * float(fTemp6 > 0.0f);
			float fTemp8 = ((fTemp7 > fRec9[1]) ? 0.0f : fConst8);
			fRec9[0] = fTemp7 * (1.0f - fTemp8) + fRec9[1] * fTemp8;
			float fTemp9 = fSlow8 * (1.0f - 0.02f * fRec9[0]);
			float fTemp10 = 1.0737418e+09f * (fTemp9 - std::rint(fTemp9));
			float fTemp11 = std::floor(fTemp10);
			int iTemp12 = iRec8[1] + int(16777216.0f * (fTemp10 - fTemp11));
			iRec7[0] = ((iTemp3) ? 0 : (iRec7[1] + int(fTemp11) + (iTemp12 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp3) ? 0 : iTemp12 & 16777215);
			float fTemp13 = 5.9604645e-08f * float(iRec7[0] >> 6) + fSlow14 * std::sin(6.2831855f * (fTemp5 - std::floor(fTemp5))) * std::max<float>(0.0f, std::min<float>(fTemp1, std::max<float>(fConst6 * fTemp2 + 1.0f, 0.7f)) * (1.0f - fConst5 * fTemp0));
			float fTemp14 = std::sin(6.2831855f * (fTemp13 - std::floor(fTemp13)));
			float fTemp15 = fTemp14 - (fSlow7 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fSlow16 * fTemp15;
			float fTemp16 = fRec2[1] + fSlow15 * fTemp15;
			fRec3[0] = fRec3[1] + fSlow17 * fTemp16;
			float fRec4 = fRec3[1] + fSlow6 * fTemp16;
			output0[i0] = FAUSTFLOAT(fSlow13 * fRec4 * std::max<float>(0.0f, std::min<float>(fTemp1, std::max<float>(fConst3 * fTemp2 + 1.0f, 0.9f)) * (1.0f - fConst1 * fTemp0)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			fRec9[1] = fRec9[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFh_horn()    { return new Fh_horn(); }

class Fh_pan : public dsp {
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
	int iRec2[2];
	int iRec3[2];
	float fConst4;
	float fConst5;
	float fRec4[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst6;
	FAUSTFLOAT fHslider3;
	int iRec8[2];
	float fRec5[2];
	float fRec6[2];
	FAUSTFLOAT fHslider4;
 public:
	Fh_pan() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.09f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.05f * fConst0);
		fConst3 = 1.0f / fConst0;
		fConst4 = 1.0f / std::max<float>(1.0f, 0.01f * fConst0);
		fConst5 = std::exp(-(25.0f / fConst0));
		fConst6 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(0.8f);
		fHslider3 = FAUSTFLOAT(14.0f);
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
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec8[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec5[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec6[l9] = 0.0f;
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
	virtual Fh_pan* clone() {
		return new Fh_pan();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Tube", &fHslider3, FAUSTFLOAT(14.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.047f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Breath", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Chiff", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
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
		float fSlow4 = fConst3 * fSlow3;
		float fSlow5 = 1.0737418e+09f * (fSlow4 - std::rint(fSlow4));
		float fSlow6 = std::floor(fSlow5);
		int iSlow7 = int(16777216.0f * (fSlow5 - fSlow6));
		int iSlow8 = int(fSlow6);
		float fSlow9 = 2.0f * float(fHslider1);
		float fSlow10 = float(fHslider2);
		float fSlow11 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * fSlow3, 1.5676547f)));
		float fSlow12 = 1.0f / float(fHslider3);
		float fSlow13 = std::max<float>(std::fabs(fSlow12), 1.0f);
		float fSlow14 = fSlow13 * fSlow11;
		float fSlow15 = 1.0f / fSlow13;
		float fSlow16 = fSlow14 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow11 * (fSlow12 + fSlow11) + 1.0f));
		float fSlow17 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = fConst1 * float(iRec0[0]);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow7 + iRec3[1];
			iRec2[0] = ((iTemp1) ? 0 : (iSlow8 + iRec2[1] + (iTemp2 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = 5.9604645e-08f * float(iRec2[0] >> 6);
			float fTemp4 = fSlow0 - fVec1[1];
			float fTemp5 = fTemp4 * float(fTemp4 > 0.0f);
			float fTemp6 = ((fTemp5 > fRec4[1]) ? 0.0f : fConst5);
			fRec4[0] = fTemp5 * (1.0f - fTemp6) + fRec4[1] * fTemp6;
			iRec8[0] = 1103515245 * iRec8[1] + 12345;
			float fTemp7 = fRec5[1] + fSlow16 * (4.656613e-10f * float(iRec8[0]) - fSlow15 * (fSlow12 * fRec5[1] + fSlow15 * (fSlow14 * fRec5[1] + fRec6[1])));
			fRec5[0] = 2.0f * fTemp7 - fRec5[1];
			fRec6[0] = 2.0f * (fRec6[1] + fSlow14 * fTemp7) - fRec6[1];
			float fRec7 = fSlow15 * fTemp7;
			output0[i0] = FAUSTFLOAT(fSlow17 * (fRec7 * (fSlow10 + fSlow9 * fRec4[0]) * std::max<float>(0.0f, std::min<float>(fConst4 * fRec1[0], 1.0f) - fTemp0) + 0.8f * std::sin(6.2831855f * (fTemp3 - std::floor(fTemp3))) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) - fTemp0)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			fRec4[1] = fRec4[0];
			iRec8[1] = iRec8[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFh_pan()    { return new Fh_pan(); }

static float Fh_bagpipe_faustpower2_f(float value) {
	return value * value;
}
class Fh_bagpipe : public dsp {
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
	float fConst4;
	float fConst5;
	float fConst6;
	float fConst9;
	float fConst12;
	float fConst13;
	FAUSTFLOAT fHslider1;
	float fConst14;
	int iRec11[2];
	int iRec12[2];
	float fVec2[2];
	float fConst15;
	int IOTA0;
	float fVec3[8192];
	float fConst16;
	int iRec13[2];
	int iRec14[2];
	float fVec4[2];
	float fVec5[8192];
	float fConst17;
	int iRec15[2];
	int iRec16[2];
	float fVec6[2];
	float fVec7[8192];
	int iRec17[2];
	int iRec18[2];
	float fVec8[2];
	float fVec9[8192];
	FAUSTFLOAT fHslider2;
	float fVec10[2];
	float fConst18;
	float fRec10[2];
	float fConst19;
	float fConst20;
	float fRec7[2];
	float fRec8[2];
	float fConst21;
	float fRec4[2];
	float fRec5[2];
	float fConst22;
	float fConst24;
	float fConst25;
	float fRec2[2];
 public:
	Fh_bagpipe() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.06f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.04f * fConst0);
		fConst3 = 0.499f * fConst0;
		fConst4 = 6.2831855f / fConst0;
		fConst5 = 5654.8667f / fConst0;
		fConst6 = 3.1415927f / fConst0;
		float fConst7 = std::max<float>(0.001f, std::min<float>(1.1e+03f, fConst3)) / fConst0;
		float fConst8 = fConst0 * std::sin(6.2831855f * fConst7);
		fConst9 = 4398.2295f / fConst8;
		float fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst7, 1.5676547f)));
		float fConst11 = std::max<float>(std::fabs(fConst9), 1.0f);
		fConst12 = fConst11 * fConst10;
		fConst13 = 1.0f / fConst11;
		fConst14 = 1.0f / fConst0;
		fConst15 = 0.25f * fConst0;
		fConst16 = 0.88f * fConst0;
		fConst17 = 0.8f * fConst0;
		fConst18 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst19 = std::min<float>(3.4028235e+38f, 1.0f / (fConst10 * (fConst9 + fConst10) + 1.0f));
		fConst20 = fConst12 * fConst19;
		fConst21 = 11047.854f / fConst8;
		fConst22 = 11282.942f / fConst0;
		float fConst23 = std::tan(std::max<float>(0.0f, std::min<float>(439.82297f / fConst0, 1.5676547f)));
		fConst24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst23 + 1.0f));
		fConst25 = 2.0f * fConst23 * fConst24;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.7e+03f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.35f);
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
			iRec11[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec12[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec2[l6] = 0.0f;
		}
		IOTA0 = 0;
		for (int l7 = 0; l7 < 8192; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec13[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec14[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec4[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 8192; l11 = l11 + 1) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec15[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec16[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fVec6[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 8192; l15 = l15 + 1) {
			fVec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec17[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec18[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fVec8[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 8192; l19 = l19 + 1) {
			fVec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fVec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec10[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec7[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec8[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec4[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec5[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec2[l26] = 0.0f;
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
	virtual Fh_bagpipe* clone() {
		return new Fh_bagpipe();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Drones", &fHslider2, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Nose", &fHslider0, FAUSTFLOAT(2.7e+03f), FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(5e+03f), FAUSTFLOAT(3.5f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = std::max<float>(0.001f, std::min<float>(float(fHslider0), fConst3));
		float fSlow4 = std::sin(fConst4 * fSlow3);
		float fSlow5 = fConst5 / fSlow4;
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * fSlow3, 1.5676547f)));
		float fSlow7 = std::max<float>(std::fabs(fSlow5), 1.0f);
		float fSlow8 = fSlow7 * fSlow6;
		float fSlow9 = 1.0f / fSlow7;
		float fSlow10 = float(fHslider1);
		float fSlow11 = std::max<float>(fSlow10, 23.44895f);
		float fSlow12 = std::max<float>(2e+01f, std::fabs(fSlow11));
		float fSlow13 = fConst14 * fSlow12;
		float fSlow14 = 1.0737418e+09f * (fSlow13 - std::rint(fSlow13));
		float fSlow15 = std::floor(fSlow14);
		int iSlow16 = int(16777216.0f * (fSlow14 - fSlow15));
		int iSlow17 = int(fSlow15);
		float fSlow18 = fConst15 / fSlow12;
		float fSlow19 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst16 / fSlow11));
		int iSlow20 = int(fSlow19);
		int iSlow21 = iSlow20 + 1;
		float fSlow22 = std::floor(fSlow19);
		float fSlow23 = fSlow19 - fSlow22;
		float fSlow24 = fSlow22 + (1.0f - fSlow19);
		float fSlow25 = std::max<float>(0.25f * fSlow10, 23.44895f);
		float fSlow26 = std::max<float>(2e+01f, std::fabs(fSlow25));
		float fSlow27 = fConst14 * fSlow26;
		float fSlow28 = 1.0737418e+09f * (fSlow27 - std::rint(fSlow27));
		float fSlow29 = std::floor(fSlow28);
		int iSlow30 = int(16777216.0f * (fSlow28 - fSlow29));
		int iSlow31 = int(fSlow29);
		float fSlow32 = fConst15 / fSlow26;
		float fSlow33 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst17 / fSlow25));
		int iSlow34 = int(fSlow33);
		float fSlow35 = std::floor(fSlow33);
		float fSlow36 = fSlow35 + (1.0f - fSlow33);
		float fSlow37 = std::max<float>(0.501f * fSlow10, 23.44895f);
		float fSlow38 = std::max<float>(2e+01f, std::fabs(fSlow37));
		float fSlow39 = fConst14 * fSlow38;
		float fSlow40 = 1.0737418e+09f * (fSlow39 - std::rint(fSlow39));
		float fSlow41 = std::floor(fSlow40);
		int iSlow42 = int(16777216.0f * (fSlow40 - fSlow41));
		int iSlow43 = int(fSlow41);
		float fSlow44 = fConst15 / fSlow38;
		float fSlow45 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst17 / fSlow37));
		int iSlow46 = int(fSlow45);
		float fSlow47 = std::floor(fSlow45);
		float fSlow48 = fSlow47 + (1.0f - fSlow45);
		float fSlow49 = std::max<float>(0.5f * fSlow10, 23.44895f);
		float fSlow50 = std::max<float>(2e+01f, std::fabs(fSlow49));
		float fSlow51 = fConst14 * fSlow50;
		float fSlow52 = 1.0737418e+09f * (fSlow51 - std::rint(fSlow51));
		float fSlow53 = std::floor(fSlow52);
		int iSlow54 = int(16777216.0f * (fSlow52 - fSlow53));
		int iSlow55 = int(fSlow53);
		float fSlow56 = fConst15 / fSlow50;
		float fSlow57 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst17 / fSlow49));
		int iSlow58 = int(fSlow57);
		int iSlow59 = iSlow58 + 1;
		float fSlow60 = std::floor(fSlow57);
		float fSlow61 = fSlow57 - fSlow60;
		float fSlow62 = fSlow60 + (1.0f - fSlow57);
		int iSlow63 = iSlow46 + 1;
		float fSlow64 = fSlow45 - fSlow47;
		int iSlow65 = iSlow34 + 1;
		float fSlow66 = fSlow33 - fSlow35;
		float fSlow67 = 1.0f / fSlow26;
		float fSlow68 = 1.0f / fSlow38;
		float fSlow69 = 1.0f / fSlow50;
		float fSlow70 = float(fHslider2);
		float fSlow71 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 * (fSlow5 + fSlow6) + 1.0f));
		float fSlow72 = fSlow8 * fSlow71;
		float fSlow73 = fConst22 / fSlow4;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow16 + iRec12[1];
			iRec11[0] = ((iTemp0) ? 0 : (iSlow17 + iRec11[1] + (iTemp1 >> 24)) & 1073741823);
			iRec12[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = Fh_bagpipe_faustpower2_f(1.1920929e-07f * float(iRec11[0] >> 6) + -1.0f);
			fVec2[0] = fTemp2;
			float fTemp3 = float(iVec0[1]);
			float fTemp4 = fSlow18 * fTemp3 * (fTemp2 - fVec2[1]);
			fVec3[IOTA0 & 8191] = fTemp4;
			float fTemp5 = fSlow24 * fVec3[(IOTA0 - iSlow20) & 8191] + fSlow23 * fVec3[(IOTA0 - iSlow21) & 8191];
			int iTemp6 = iSlow30 + iRec14[1];
			iRec13[0] = ((iTemp0) ? 0 : (iSlow31 + iRec13[1] + (iTemp6 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp0) ? 0 : iTemp6 & 16777215);
			float fTemp7 = Fh_bagpipe_faustpower2_f(1.1920929e-07f * float(iRec13[0] >> 6) + -1.0f);
			fVec4[0] = fTemp7;
			float fTemp8 = fTemp7 - fVec4[1];
			float fTemp9 = fSlow32 * fTemp3 * fTemp8;
			fVec5[IOTA0 & 8191] = fTemp9;
			int iTemp10 = iSlow42 + iRec16[1];
			iRec15[0] = ((iTemp0) ? 0 : (iSlow43 + iRec15[1] + (iTemp10 >> 24)) & 1073741823);
			iRec16[0] = ((iTemp0) ? 0 : iTemp10 & 16777215);
			float fTemp11 = Fh_bagpipe_faustpower2_f(1.1920929e-07f * float(iRec15[0] >> 6) + -1.0f);
			fVec6[0] = fTemp11;
			float fTemp12 = fTemp11 - fVec6[1];
			float fTemp13 = fSlow44 * fTemp3 * fTemp12;
			fVec7[IOTA0 & 8191] = fTemp13;
			int iTemp14 = iSlow54 + iRec18[1];
			iRec17[0] = ((iTemp0) ? 0 : (iSlow55 + iRec17[1] + (iTemp14 >> 24)) & 1073741823);
			iRec18[0] = ((iTemp0) ? 0 : iTemp14 & 16777215);
			float fTemp15 = Fh_bagpipe_faustpower2_f(1.1920929e-07f * float(iRec17[0] >> 6) + -1.0f);
			fVec8[0] = fTemp15;
			float fTemp16 = fTemp15 - fVec8[1];
			float fTemp17 = fSlow56 * fTemp3 * fTemp16;
			fVec9[IOTA0 & 8191] = fTemp17;
			float fTemp18 = fSlow70 * (fConst15 * fTemp3 * (fSlow69 * fTemp16 + fSlow68 * fTemp12 + fSlow67 * fTemp8) - (fSlow66 * fVec5[(IOTA0 - iSlow65) & 8191] + fSlow64 * fVec7[(IOTA0 - iSlow63) & 8191] + fSlow62 * fVec9[(IOTA0 - iSlow58) & 8191] + fSlow61 * fVec9[(IOTA0 - iSlow59) & 8191] + fSlow48 * fVec7[(IOTA0 - iSlow46) & 8191] + fSlow36 * fVec5[(IOTA0 - iSlow34) & 8191]));
			fVec10[0] = fTemp4 + fTemp18 - fTemp5;
			fRec10[0] = fTemp18 + fConst18 * fRec10[1] + fTemp4 - (fTemp5 + fVec10[1]);
			float fTemp19 = fRec10[0] - fConst13 * (fConst13 * (fConst12 * fRec7[1] + fRec8[1]) + fConst9 * fRec7[1]);
			float fTemp20 = fRec7[1] + fConst20 * fTemp19;
			fRec7[0] = 2.0f * fTemp20 - fRec7[1];
			float fTemp21 = fRec8[1] + fConst12 * fTemp20;
			fRec8[0] = 2.0f * fTemp21 - fRec8[1];
			float fRec9 = fConst19 * fTemp19 + fConst13 * (fConst13 * fTemp21 + fConst21 * fTemp20);
			float fTemp22 = fRec9 - fSlow9 * (fSlow9 * (fSlow8 * fRec4[1] + fRec5[1]) + fSlow5 * fRec4[1]);
			float fTemp23 = fRec4[1] + fSlow72 * fTemp22;
			fRec4[0] = 2.0f * fTemp23 - fRec4[1];
			float fTemp24 = fRec5[1] + fSlow8 * fTemp23;
			fRec5[0] = 2.0f * fTemp24 - fRec5[1];
			float fRec6 = fSlow71 * fTemp22 + fSlow9 * (fSlow9 * fTemp24 + fSlow73 * fTemp23);
			float fTemp25 = fRec6 - fRec2[1];
			fRec2[0] = fRec2[1] + fConst25 * fTemp25;
			float fRec3 = fConst24 * fTemp25;
			output0[i0] = FAUSTFLOAT(0.3f * fRec3 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) - fConst1 * float(iRec0[0])));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			fVec2[1] = fVec2[0];
			IOTA0 = IOTA0 + 1;
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			fVec4[1] = fVec4[0];
			iRec15[1] = iRec15[0];
			iRec16[1] = iRec16[0];
			fVec6[1] = fVec6[0];
			iRec17[1] = iRec17[0];
			iRec18[1] = iRec18[0];
			fVec8[1] = fVec8[0];
			fVec10[1] = fVec10[0];
			fRec10[1] = fRec10[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFh_bagpipe()    { return new Fh_bagpipe(); }

class Fh_didgeSIG0 {
  private:
	int iVec5[2];
	int iRec13[2];
  public:
	int getNumInputsFh_didgeSIG0() {
		return 0;
	}
	int getNumOutputsFh_didgeSIG0() {
		return 1;
	}
	void instanceInitFh_didgeSIG0(int sample_rate) {
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iVec5[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec13[l15] = 0;
		}
	}
	void fillFh_didgeSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec5[0] = 1;
			iRec13[0] = (iVec5[1] + iRec13[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec13[0]));
			iVec5[1] = iVec5[0];
			iRec13[1] = iRec13[0];
		}
	}
};
static Fh_didgeSIG0* newFh_didgeSIG0() { return (Fh_didgeSIG0*)new Fh_didgeSIG0(); }
static void deleteFh_didgeSIG0(Fh_didgeSIG0* dsp) { delete dsp; }
static float Fh_didge_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Fh_didgeSIG0[65536];
class Fh_didge : public dsp {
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
	int iRec2[2];
	int iRec3[2];
	FAUSTFLOAT fHslider1;
	float fConst4;
	float fConst5;
	float fConst6;
	int iRec8[2];
	int iRec9[2];
	float fVec2[2];
	float fConst7;
	int IOTA0;
	float fVec3[8192];
	float fConst8;
	float fVec4[2];
	float fConst9;
	float fRec7[2];
	float fConst10;
	float fConst11;
	float fRec4[2];
	float fConst12;
	float fRec5[2];
	FAUSTFLOAT fHslider2;
	int iRec14[2];
	int iRec15[2];
	FAUSTFLOAT fHslider3;
	float fConst13;
	float fRec10[2];
	float fRec11[2];
	float fRec16[2];
	float fRec17[2];
	FAUSTFLOAT fHslider4;
 public:
	Fh_didge() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fh_didgeSIG0* sig0 = newFh_didgeSIG0();
		sig0->instanceInitFh_didgeSIG0(sample_rate);
		sig0->fillFh_didgeSIG0(65536, ftbl0Fh_didgeSIG0);
		deleteFh_didgeSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.08f * fConst0);
		fConst3 = 0.75f / fConst0;
		fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(691.1504f / fConst0, 1.5676547f)));
		fConst5 = fConst4 + 1.4142135f;
		fConst6 = 1.0f / fConst0;
		fConst7 = 0.25f * fConst0;
		fConst8 = 0.85f * fConst0;
		fConst9 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst10 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * fConst5 + 1.0f));
		fConst11 = 2.0f * fConst10;
		fConst12 = 2.0f * fConst4;
		fConst13 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.2f);
		fHslider2 = FAUSTFLOAT(2.2f);
		fHslider3 = FAUSTFLOAT(0.8f);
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
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec8[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec9[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec2[l8] = 0.0f;
		}
		IOTA0 = 0;
		for (int l9 = 0; l9 < 8192; l9 = l9 + 1) {
			fVec3[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec4[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec7[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec4[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec5[l13] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec14[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec15[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec10[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec11[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec16[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec17[l21] = 0.0f;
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
	virtual Fh_didge* clone() {
		return new Fh_didge();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Voice", &fHslider1, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Mouth", &fHslider2, FAUSTFLOAT(2.2f), FAUSTFLOAT(0.1f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0089f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Vowels", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow4 = fConst3 * fSlow3;
		float fSlow5 = 1.0737418e+09f * (fSlow4 - std::rint(fSlow4));
		float fSlow6 = std::floor(fSlow5);
		int iSlow7 = int(16777216.0f * (fSlow5 - fSlow6));
		int iSlow8 = int(fSlow6);
		float fSlow9 = float(fHslider1);
		float fSlow10 = std::max<float>(0.25f * fSlow3, 23.44895f);
		float fSlow11 = std::max<float>(2e+01f, std::fabs(fSlow10));
		float fSlow12 = fConst6 * fSlow11;
		float fSlow13 = 1.0737418e+09f * (fSlow12 - std::rint(fSlow12));
		float fSlow14 = std::floor(fSlow13);
		int iSlow15 = int(16777216.0f * (fSlow13 - fSlow14));
		int iSlow16 = int(fSlow14);
		float fSlow17 = fConst7 / fSlow11;
		float fSlow18 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst8 / fSlow10));
		int iSlow19 = int(fSlow18);
		int iSlow20 = iSlow19 + 1;
		float fSlow21 = std::floor(fSlow18);
		float fSlow22 = fSlow18 - fSlow21;
		float fSlow23 = fSlow21 + (1.0f - fSlow18);
		float fSlow24 = fConst6 * float(fHslider2);
		float fSlow25 = 1.0737418e+09f * (fSlow24 - std::rint(fSlow24));
		float fSlow26 = std::floor(fSlow25);
		int iSlow27 = int(16777216.0f * (fSlow25 - fSlow26));
		int iSlow28 = int(fSlow26);
		float fSlow29 = float(fHslider3);
		float fSlow30 = 2e+02f * fSlow29;
		float fSlow31 = 325.0f * fSlow29;
		float fSlow32 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow7 + iRec3[1];
			iRec2[0] = ((iTemp0) ? 0 : (iSlow8 + iRec2[1] + (iTemp1 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec2[0] >> 6);
			int iTemp3 = iSlow15 + iRec9[1];
			iRec8[0] = ((iTemp0) ? 0 : (iSlow16 + iRec8[1] + (iTemp3 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp0) ? 0 : iTemp3 & 16777215);
			float fTemp4 = Fh_didge_faustpower2_f(1.1920929e-07f * float(iRec8[0] >> 6) + -1.0f);
			fVec2[0] = fTemp4;
			float fTemp5 = fSlow17 * float(iVec0[1]) * (fTemp4 - fVec2[1]);
			fVec3[IOTA0 & 8191] = fTemp5;
			float fTemp6 = fSlow23 * fVec3[(IOTA0 - iSlow19) & 8191] + fSlow22 * fVec3[(IOTA0 - iSlow20) & 8191];
			fVec4[0] = fTemp5 - fTemp6;
			fRec7[0] = fConst9 * fRec7[1] + fTemp5 - (fTemp6 + fVec4[1]);
			float fTemp7 = fRec7[0] - (fConst5 * fRec4[1] + fRec5[1]);
			fRec4[0] = fRec4[1] + fConst11 * fTemp7;
			float fTemp8 = fRec4[1] + fConst10 * fTemp7;
			fRec5[0] = fRec5[1] + fConst12 * fTemp8;
			float fRec6 = fRec5[1] + fConst4 * fTemp8;
			int iTemp9 = iSlow27 + iRec15[1];
			iRec14[0] = ((iTemp0) ? 0 : (iSlow28 + iRec14[1] + (iTemp9 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp0) ? 0 : iTemp9 & 16777215);
			float fTemp10 = ftbl0Fh_didgeSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec14[0] >> 6)), 65535))] + 1.0f;
			float fTemp11 = std::tan(std::max<float>(0.0f, std::min<float>(fConst13 * (1.3e+03f - fSlow30 * fTemp10), 1.5676547f)));
			float fTemp12 = fRec10[1] + fTemp11 * (fRec7[0] + fRec10[1] * (-0.125f - fTemp11) - fRec11[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp11 * (fTemp11 + 0.125f) + 1.0f));
			fRec10[0] = 2.0f * fTemp12 - fRec10[1];
			fRec11[0] = 2.0f * (fRec11[1] + fTemp11 * fTemp12) - fRec11[1];
			float fRec12 = 0.6f * fTemp12;
			float fTemp13 = std::tan(std::max<float>(0.0f, std::min<float>(fConst13 * (fSlow31 * fTemp10 + 3.5e+02f), 1.5676547f)));
			float fTemp14 = fRec16[1] + fTemp13 * (fRec7[0] + fRec16[1] * (-0.16666667f - fTemp13) - fRec17[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp13 * (fTemp13 + 0.16666667f) + 1.0f));
			fRec16[0] = 2.0f * fTemp14 - fRec16[1];
			fRec17[0] = 2.0f * (fRec17[1] + fTemp13 * fTemp14) - fRec17[1];
			float fRec18 = fTemp14;
			output0[i0] = FAUSTFLOAT(fSlow32 * (fRec18 + fRec12 + 1.2f * fRec6 + fSlow9 * std::sin(6.2831855f * (fTemp2 - std::floor(fTemp2)))) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fVec2[1] = fVec2[0];
			IOTA0 = IOTA0 + 1;
			fVec4[1] = fVec4[0];
			fRec7[1] = fRec7[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
		}
	}
};
dsp* makeFh_didge()    { return new Fh_didge(); }

class Ft_bbd : public dsp {
 private:
	int IOTA0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	float fConst1;
	float fRec3[2];
	float fConst3;
	float fConst4;
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	float fConst6;
	float fConst7;
	float fRec5[2];
	float fRec0[131072];
	FAUSTFLOAT fHslider3;
 public:
	Ft_bbd() {}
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
		float fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst3 = std::min<float>(3.4028235e+38f, 1.0f / (fConst2 + 1.0f));
		fConst4 = 2.0f * fConst2 * fConst3;
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(11938.052f / fConst0, 1.5676547f)));
		fConst6 = fConst5 * std::min<float>(3.4028235e+38f, 1.0f / (fConst5 + 1.0f));
		fConst7 = 2.0f * fConst6;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.32f);
		fHslider1 = FAUSTFLOAT(2.6e+03f);
		fHslider2 = FAUSTFLOAT(0.45f);
		fHslider3 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec3[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec5[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
			fRec0[l3] = 0.0f;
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
	virtual Ft_bbd* clone() {
		return new Ft_bbd();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider0, FAUSTFLOAT(0.32f), FAUSTFLOAT(0.03f), FAUSTFLOAT(0.7f), FAUSTFLOAT(0.00067f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider2, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.05f), FAUSTFLOAT(0.00105f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(2.6e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(7e+03f), FAUSTFLOAT(6.3f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider0), 1.31e+05f));
		int iSlow1 = int(std::min<float>(131073.0f, fSlow0));
		int iSlow2 = std::min<int>(131073, std::max<int>(0, iSlow1 + 1));
		int iSlow3 = iSlow2 + 1;
		float fSlow4 = std::floor(fSlow0);
		float fSlow5 = fSlow0 - fSlow4;
		int iSlow6 = std::min<int>(131073, std::max<int>(0, iSlow1));
		int iSlow7 = iSlow6 + 1;
		float fSlow8 = fSlow4 + (1.0f - fSlow0);
		float fSlow9 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider1), 1.5676547f)));
		float fSlow10 = fSlow9 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow9 + 1.0f));
		float fSlow11 = 2.0f * fSlow10;
		float fSlow12 = 1.452773f * float(fHslider2);
		float fSlow13 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow8 * fRec0[(IOTA0 - iSlow7) & 131071] + fSlow5 * fRec0[(IOTA0 - iSlow3) & 131071] - fRec3[1];
			fRec3[0] = fRec3[1] + fSlow11 * fTemp0;
			float fRec4 = fRec3[1] + fSlow10 * fTemp0;
			float fTemp1 = fRec4 - fRec1[1];
			fRec1[0] = fRec1[1] + fConst4 * fTemp1;
			float fRec2 = fConst3 * fTemp1;
			float fTemp2 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			float fTemp3 = fTemp2 - fRec5[1];
			fRec5[0] = fRec5[1] + fConst7 * fTemp3;
			float fRec6 = fRec5[1] + fConst6 * fTemp3;
			fRec0[IOTA0 & 131071] = fRec6 + fSlow12 * float((fRec2 > 0.0f) - (fRec2 < 0.0f)) * (1.0f - std::exp(-(0.8f * std::fabs(fRec2))));
			float fTemp4 = fTemp2 + fSlow13 * (fSlow8 * fRec0[(IOTA0 - iSlow6) & 131071] + fSlow5 * fRec0[(IOTA0 - iSlow2) & 131071]);
			output0[i0] = FAUSTFLOAT(fTemp4);
			output1[i0] = FAUSTFLOAT(fTemp4);
			IOTA0 = IOTA0 + 1;
			fRec3[1] = fRec3[0];
			fRec1[1] = fRec1[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFt_bbd()    { return new Ft_bbd(); }

/* link with : "" */
class Ft_tapeSIG0 {
  private:
	int iVec1[2];
	int iRec11[2];
  public:
	int getNumInputsFt_tapeSIG0() {
		return 0;
	}
	int getNumOutputsFt_tapeSIG0() {
		return 1;
	}
	void instanceInitFt_tapeSIG0(int sample_rate) {
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iVec1[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec11[l8] = 0;
		}
	}
	void fillFt_tapeSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec11[0] = (iVec1[1] + iRec11[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec11[0]));
			iVec1[1] = iVec1[0];
			iRec11[1] = iRec11[0];
		}
	}
};
static Ft_tapeSIG0* newFt_tapeSIG0() { return (Ft_tapeSIG0*)new Ft_tapeSIG0(); }
static void deleteFt_tapeSIG0(Ft_tapeSIG0* dsp) { delete dsp; }
static float Ft_tape_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Ft_tapeSIG0[65536];
class Ft_tape : public dsp {
 private:
	float fConst0;
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	float fConst5;
	int IOTA0;
	float fConst6;
	float fConst7;
	float fConst9;
	float fConst10;
	float fRec8[2];
	float fRec9[2];
	int iRec10[2];
	float fRec7[2];
	float fConst11;
	float fConst12;
	float fRec4[2];
	float fConst13;
	float fRec5[2];
	int iConst17;
	int iConst18;
	int iRec12[2];
	int iRec13[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst19;
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider3;
	float fRec0[131072];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
 public:
	Ft_tape() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ft_tapeSIG0* sig0 = newFt_tapeSIG0();
		sig0->instanceInitFt_tapeSIG0(sample_rate);
		sig0->fillFt_tapeSIG0(65536, ftbl0Ft_tapeSIG0);
		deleteFt_tapeSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = tanhf(0.1f);
		fConst1 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst2 = 3.1415927f / fConst1;
		fConst3 = 2.0f * fConst1;
		fConst4 = 2.0f * fConst1 * std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst1, 1.5676547f)));
		fConst5 = 0.5f / fConst1;
		fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(18.849556f / fConst1, 1.5676547f)));
		fConst7 = fConst6 + 1.4142135f;
		float fConst8 = 37.699112f / fConst1;
		fConst9 = std::cos(fConst8);
		fConst10 = std::sin(fConst8);
		fConst11 = fConst6 * std::min<float>(3.4028235e+38f, 1.0f / (fConst6 * fConst7 + 1.0f));
		fConst12 = 2.0f * fConst11;
		fConst13 = 2.0f * fConst6;
		float fConst14 = 0.9f / fConst1;
		float fConst15 = 1.0737418e+09f * (fConst14 - std::rint(fConst14));
		float fConst16 = std::floor(fConst15);
		iConst17 = int(16777216.0f * (fConst15 - fConst16));
		iConst18 = int(fConst16);
		fConst19 = 1.0f / fConst1;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(3.4e+03f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(0.36f);
		fHslider3 = FAUSTFLOAT(0.45f);
		fHslider4 = FAUSTFLOAT(0.3f);
		fHslider5 = FAUSTFLOAT(0.3f);
		fHslider6 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec8[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec9[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec10[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec7[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec12[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec13[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec1[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec2[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 131072; l13 = l13 + 1) {
			fRec0[l13] = 0.0f;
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
	virtual Ft_tape* clone() {
		return new Ft_tape();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider2, FAUSTFLOAT(0.36f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(3.4e+03f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(7.1f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider3, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.05f), FAUSTFLOAT(0.00105f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->addHorizontalSlider("Head one", &fHslider4, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "5", "");
		ui_interface->addHorizontalSlider("Head two", &fHslider5, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider6, "6", "");
		ui_interface->addHorizontalSlider("Head three", &fHslider6, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "7", "");
		ui_interface->addHorizontalSlider("Wear", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fConst3 * fSlow0;
		float fSlow2 = std::sqrt(fConst3 * fSlow0 * std::min<float>(fSlow1, fConst4));
		float fSlow3 = Ft_tape_faustpower2_f(fSlow2);
		float fSlow4 = std::max<float>(std::max<float>(0.0f, fSlow1 - fSlow3 / std::max<float>(fSlow1, 1.1754944e-38f)), 0.0005f * fSlow2);
		float fSlow5 = fSlow4 + fConst5 * fSlow3;
		float fSlow6 = 0.0012f * float(fHslider1);
		float fSlow7 = float(fHslider2);
		float fSlow8 = std::max<float>(1.1754944e-38f, std::max<float>(fSlow2, fSlow4));
		float fSlow9 = 1.0f / fSlow8;
		float fSlow10 = fConst5 * fSlow5 + 1.0f;
		float fSlow11 = fSlow8 / fSlow10;
		float fSlow12 = fConst19 * fSlow11;
		float fSlow13 = fConst5 * fSlow11;
		float fSlow14 = fSlow3 / fSlow8;
		float fSlow15 = fConst19 * fSlow14;
		float fSlow16 = float(fHslider3);
		float fSlow17 = 0.333f * fSlow7;
		float fSlow18 = float(fHslider4);
		float fSlow19 = 0.667f * fSlow7;
		float fSlow20 = float(fHslider5);
		float fSlow21 = float(fHslider6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fRec8[0] = fConst10 * fRec9[1] + fConst9 * fRec8[1];
			int iTemp0 = 1 - iVec0[1];
			fRec9[0] = float(iTemp0) + fConst9 * fRec9[1] - fConst10 * fRec8[1];
			iRec10[0] = 1103515245 * iRec10[1] + 12345;
			fRec7[0] = (((fRec8[1] <= 0.0f) & (fRec8[0] > 0.0f)) ? 4.656613e-10f * float(iRec10[0]) : fRec7[1]);
			float fTemp1 = fRec7[0] - (fConst7 * fRec4[1] + fRec5[1]);
			fRec4[0] = fRec4[1] + fConst12 * fTemp1;
			float fTemp2 = fRec4[1] + fConst11 * fTemp1;
			fRec5[0] = fRec5[1] + fConst13 * fTemp2;
			float fRec6 = fRec5[1] + fConst6 * fTemp2;
			int iTemp3 = iConst17 + iRec13[1];
			iRec12[0] = ((iTemp0) ? 0 : (iConst18 + iRec12[1] + (iTemp3 >> 24)) & 1073741823);
			iRec13[0] = ((iTemp0) ? 0 : iTemp3 & 16777215);
			float fTemp4 = fSlow6 * (ftbl0Ft_tapeSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec12[0] >> 6)), 65535))] + 0.5f * fRec6);
			float fTemp5 = std::max<float>(0.0f, std::min<float>(fConst1 * (fSlow7 + fTemp4), 1.31e+05f));
			int iTemp6 = int(std::min<float>(131073.0f, fTemp5));
			int iTemp7 = std::min<int>(131073, std::max<int>(0, iTemp6 + 1));
			float fTemp8 = std::floor(fTemp5);
			float fTemp9 = fTemp5 - fTemp8;
			float fTemp10 = fTemp8 + (1.0f - fTemp5);
			int iTemp11 = std::min<int>(131073, std::max<int>(0, iTemp6));
			float fTemp12 = fSlow9 * (fSlow4 * (fRec0[(IOTA0 - (iTemp11 + 1)) & 131071] * fTemp10 + fTemp9 * fRec0[(IOTA0 - (iTemp7 + 1)) & 131071]) - fSlow5 * fRec1[1]) - fRec2[1];
			fRec1[0] = fRec1[1] + fSlow12 * fTemp12;
			float fTemp13 = fRec1[1] + fSlow13 * fTemp12;
			fRec2[0] = fRec2[1] + fSlow15 * fTemp13;
			float fRec3 = fTemp13;
			float fTemp14 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			fRec0[IOTA0 & 131071] = fTemp14 + fSlow16 * (tanhf(fRec3 + 0.1f) - fConst0);
			float fTemp15 = std::max<float>(0.0f, std::min<float>(fConst1 * (fSlow17 + fTemp4), 1.31e+05f));
			int iTemp16 = int(std::min<float>(131073.0f, fTemp15));
			float fTemp17 = std::floor(fTemp15);
			float fTemp18 = std::max<float>(0.0f, std::min<float>(fConst1 * (fSlow19 + fTemp4), 1.31e+05f));
			int iTemp19 = int(std::min<float>(131073.0f, fTemp18));
			float fTemp20 = std::floor(fTemp18);
			float fTemp21 = fSlow21 * (fTemp10 * fRec0[(IOTA0 - iTemp11) & 131071] + fTemp9 * fRec0[(IOTA0 - iTemp7) & 131071]) + fSlow20 * (fRec0[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp19))) & 131071] * (fTemp20 + (1.0f - fTemp18)) + (fTemp18 - fTemp20) * fRec0[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp19 + 1))) & 131071]) + fTemp14 + fSlow18 * (fRec0[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp16))) & 131071] * (fTemp17 + (1.0f - fTemp15)) + (fTemp15 - fTemp17) * fRec0[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp16 + 1))) & 131071]);
			output0[i0] = FAUSTFLOAT(fTemp21);
			output1[i0] = FAUSTFLOAT(fTemp21);
			iVec0[1] = iVec0[0];
			IOTA0 = IOTA0 + 1;
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			iRec10[1] = iRec10[0];
			fRec7[1] = fRec7[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFt_tape()    { return new Ft_tape(); }

/* link with : "" */
class Ft_oilSIG0 {
  private:
	int iVec1[2];
	int iRec7[2];
  public:
	int getNumInputsFt_oilSIG0() {
		return 0;
	}
	int getNumOutputsFt_oilSIG0() {
		return 1;
	}
	void instanceInitFt_oilSIG0(int sample_rate) {
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec7[l2] = 0;
		}
	}
	void fillFt_oilSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec7[0] = (iVec1[1] + iRec7[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec7[0]));
			iVec1[1] = iVec1[0];
			iRec7[1] = iRec7[0];
		}
	}
};
static Ft_oilSIG0* newFt_oilSIG0() { return (Ft_oilSIG0*)new Ft_oilSIG0(); }
static void deleteFt_oilSIG0(Ft_oilSIG0* dsp) { delete dsp; }
static float Ft_oil_faustpower2_f(float value) {
	return value * value;
}
static float Ft_oil_faustpower4_f(float value) {
	return value * value * value * value;
}
static float ftbl0Ft_oilSIG0[65536];
class Ft_oil : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	float fConst3;
	int iVec0[2];
	float fConst4;
	int IOTA0;
	int iConst8;
	int iConst9;
	int iRec8[2];
	int iRec9[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst10;
	float fRec4[2];
	float fRec5[2];
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider3;
	float fRec0[131072];
	FAUSTFLOAT fHslider4;
 public:
	Ft_oil() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ft_oilSIG0* sig0 = newFt_oilSIG0();
		sig0->instanceInitFt_oilSIG0(sample_rate);
		sig0->fillFt_oilSIG0(65536, ftbl0Ft_oilSIG0);
		deleteFt_oilSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 3.1415927f / fConst0;
		fConst2 = 2.0f * fConst0;
		fConst3 = 2.0f * fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst4 = 0.5f / fConst0;
		float fConst5 = 1.4f / fConst0;
		float fConst6 = 1.0737418e+09f * (fConst5 - std::rint(fConst5));
		float fConst7 = std::floor(fConst6);
		iConst8 = int(16777216.0f * (fConst6 - fConst7));
		iConst9 = int(fConst7);
		fConst10 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.5e+03f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(0.21f);
		fHslider3 = FAUSTFLOAT(0.55f);
		fHslider4 = FAUSTFLOAT(0.7f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		IOTA0 = 0;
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
			fRec1[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 131072; l9 = l9 + 1) {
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
	virtual Ft_oil* clone() {
		return new Ft_oil();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider2, FAUSTFLOAT(0.21f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.00045f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Swim", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider3, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.98f), FAUSTFLOAT(0.00098f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(1.5e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(3.5f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Level", &fHslider4, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = fConst2 * fSlow0;
		float fSlow2 = std::sqrt(fConst2 * fSlow0 * std::min<float>(fSlow1, fConst3));
		float fSlow3 = std::max<float>(std::max<float>(0.0f, fSlow1 - Ft_oil_faustpower2_f(fSlow2) / std::max<float>(fSlow1, 1.1754944e-38f)), 0.0005f * fSlow2);
		float fSlow4 = std::max<float>(1.1754944e-38f, std::max<float>(fSlow3, fSlow2));
		float fSlow5 = std::min<float>(1.0f, fSlow3 / fSlow4);
		float fSlow6 = Ft_oil_faustpower2_f(fSlow5);
		float fSlow7 = 2.220446e-16f * fSlow6 + 4.0f * Ft_oil_faustpower2_f(std::min<float>(1.0f, fSlow2 / fSlow4));
		int iSlow8 = -fSlow7 < 0.0f;
		float fSlow9 = std::max<float>(1.1754944e-38f, std::sqrt(0.5f * (std::sqrt(Ft_oil_faustpower2_f(fSlow7) + Ft_oil_faustpower4_f(fSlow5)) + std::fabs(-fSlow7))));
		float fSlow10 = ((iSlow8) ? 0.5f * (std::fabs(-fSlow6) / fSlow9) : fSlow9);
		float fSlow11 = ((iSlow8) ? ((-fSlow6 < 0.0f) ? -fSlow9 : fSlow9) : -(0.5f * (fSlow6 / fSlow9)));
		float fSlow12 = float((((fSlow5 * (0.70710677f * fSlow11 - 0.70710677f * fSlow10)) < 0.0f) ? -1 : 1));
		float fSlow13 = std::max<float>(1.1754944e-38f, fSlow4 * std::max<float>(1.1754944e-38f, std::sqrt(0.25f * (Ft_oil_faustpower2_f(fSlow10 * fSlow12 - 0.70710677f * fSlow5) + Ft_oil_faustpower2_f(0.70710677f * fSlow5 + fSlow11 * fSlow12)))));
		float fSlow14 = Ft_oil_faustpower2_f(std::min<float>(1.0f, fSlow2 / fSlow13));
		float fSlow15 = fSlow13 * fSlow14;
		float fSlow16 = std::min<float>(3.4028235e+38f, fSlow3 / fSlow13);
		float fSlow17 = 1.4142135f * (fSlow16 / (fSlow14 + 1.0f));
		float fSlow18 = fSlow17 + fConst4 * fSlow15;
		float fSlow19 = fConst4 * fSlow15 * fSlow18 + 1.0f;
		float fSlow20 = fConst4 * fSlow13 + fSlow17;
		float fSlow21 = fConst4 * fSlow13 * fSlow20 + 1.0f;
		float fSlow22 = 0.02f * float(fHslider1);
		float fSlow23 = fConst0 * float(fHslider2);
		float fSlow24 = float(fHslider3);
		float fSlow25 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iConst8 + iRec9[1];
			iRec8[0] = ((iTemp0) ? 0 : (iConst9 + iRec8[1] + (iTemp1 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = std::max<float>(0.0f, std::min<float>(fSlow23 * (fSlow22 * ftbl0Ft_oilSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec8[0] >> 6)), 65535))] + 1.0f), 1.31e+05f));
			int iTemp3 = int(std::min<float>(131073.0f, fTemp2));
			int iTemp4 = std::min<int>(131073, std::max<int>(0, iTemp3 + 1));
			float fTemp5 = std::floor(fTemp2);
			float fTemp6 = fTemp2 - fTemp5;
			float fTemp7 = fTemp5 + (1.0f - fTemp2);
			int iTemp8 = std::min<int>(131073, std::max<int>(0, iTemp3));
			float fTemp9 = (fRec0[(IOTA0 - (iTemp8 + 1)) & 131071] * fTemp7 + fTemp6 * fRec0[(IOTA0 - (iTemp4 + 1)) & 131071]) * fSlow16 - (fSlow20 * fRec4[1] + fRec5[1]);
			float fTemp10 = fSlow13 * fTemp9 / fSlow21;
			fRec4[0] = fRec4[1] + fConst10 * fTemp10;
			float fTemp11 = fRec4[1] + fConst4 * fTemp10;
			float fTemp12 = fSlow13 * fTemp11;
			fRec5[0] = fRec5[1] + fConst10 * fTemp12;
			float fRec6 = fRec5[1] + fConst4 * fTemp12;
			float fTemp13 = fRec6 * fSlow16 - (fSlow18 * fRec1[1] + fRec2[1]);
			float fTemp14 = fSlow15 * fTemp13 / fSlow19;
			fRec1[0] = fRec1[1] + fConst10 * fTemp14;
			float fTemp15 = fRec1[1] + fConst4 * fTemp14;
			float fTemp16 = fSlow15 * fTemp15;
			fRec2[0] = fRec2[1] + fConst10 * fTemp16;
			float fRec3 = fTemp13 / fSlow19;
			float fTemp17 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			fRec0[IOTA0 & 131071] = fTemp17 + fSlow24 * tanhf(1.5f * fRec3);
			float fTemp18 = fTemp17 + fSlow25 * (fTemp7 * fRec0[(IOTA0 - iTemp8) & 131071] + fTemp6 * fRec0[(IOTA0 - iTemp4) & 131071]);
			output0[i0] = FAUSTFLOAT(fTemp18);
			output1[i0] = FAUSTFLOAT(fTemp18);
			iVec0[1] = iVec0[0];
			IOTA0 = IOTA0 + 1;
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFt_oil()    { return new Ft_oil(); }

class Ft_digi : public dsp {
 private:
	int IOTA0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fHslider1;
	float fRec0[131072];
	FAUSTFLOAT fHslider2;
	float fRec1[131072];
 public:
	Ft_digi() {}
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
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.375f);
		fHslider1 = FAUSTFLOAT(0.35f);
		fHslider2 = FAUSTFLOAT(0.45f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 131072; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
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
	virtual Ft_digi* clone() {
		return new Ft_digi();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider0, FAUSTFLOAT(0.375f), FAUSTFLOAT(0.02f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00198f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider1, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.98f), FAUSTFLOAT(0.00098f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Level", &fHslider2, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider0), 1.31e+05f));
		int iSlow1 = int(std::min<float>(131073.0f, fSlow0));
		int iSlow2 = std::min<int>(131073, std::max<int>(0, iSlow1 + 1));
		int iSlow3 = iSlow2 + 1;
		float fSlow4 = std::floor(fSlow0);
		float fSlow5 = fSlow0 - fSlow4;
		int iSlow6 = std::min<int>(131073, std::max<int>(0, iSlow1));
		int iSlow7 = iSlow6 + 1;
		float fSlow8 = fSlow4 + (1.0f - fSlow0);
		float fSlow9 = float(fHslider1);
		float fSlow10 = float(fHslider2);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input0[i0]);
			fRec0[IOTA0 & 131071] = fTemp0 + fSlow9 * (fSlow8 * fRec0[(IOTA0 - iSlow7) & 131071] + fSlow5 * fRec0[(IOTA0 - iSlow3) & 131071]);
			output0[i0] = FAUSTFLOAT(fTemp0 + fSlow10 * (fSlow8 * fRec0[(IOTA0 - iSlow6) & 131071] + fSlow5 * fRec0[(IOTA0 - iSlow2) & 131071]));
			float fTemp1 = float(input1[i0]);
			fRec1[IOTA0 & 131071] = fTemp1 + fSlow9 * (fSlow8 * fRec1[(IOTA0 - iSlow7) & 131071] + fSlow5 * fRec1[(IOTA0 - iSlow3) & 131071]);
			output1[i0] = FAUSTFLOAT(fTemp1 + fSlow10 * (fSlow8 * fRec1[(IOTA0 - iSlow6) & 131071] + fSlow5 * fRec1[(IOTA0 - iSlow2) & 131071]));
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFt_digi()    { return new Ft_digi(); }

class Ft_pingp : public dsp {
 private:
	int IOTA0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	float fRec0[131072];
	FAUSTFLOAT fHslider3;
 public:
	Ft_pingp() {}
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
		fConst1 = 2.0f * fConst0;
		fConst2 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.3f);
		fHslider1 = FAUSTFLOAT(6e+03f);
		fHslider2 = FAUSTFLOAT(0.55f);
		fHslider3 = FAUSTFLOAT(0.6f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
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
	virtual Ft_pingp* clone() {
		return new Ft_pingp();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider0, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.04f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.00096f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider2, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.97f), FAUSTFLOAT(0.00097f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(6e+03f), FAUSTFLOAT(8e+02f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(13.2f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::max<float>(0.0f, std::min<float>(fConst1 * fSlow0, 1.31e+05f));
		int iSlow2 = int(std::min<float>(131073.0f, fSlow1));
		int iSlow3 = std::min<int>(131073, std::max<int>(0, iSlow2 + 1));
		int iSlow4 = iSlow3 + 1;
		float fSlow5 = std::floor(fSlow1);
		float fSlow6 = fSlow1 - fSlow5;
		int iSlow7 = std::min<int>(131073, std::max<int>(0, iSlow2));
		int iSlow8 = iSlow7 + 1;
		float fSlow9 = fSlow5 + (1.0f - fSlow1);
		float fSlow10 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider1), 1.5676547f)));
		float fSlow11 = fSlow10 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow10 + 1.0f));
		float fSlow12 = 2.0f * fSlow11;
		float fSlow13 = float(fHslider2);
		float fSlow14 = std::max<float>(0.0f, std::min<float>(fConst0 * fSlow0, 1.31e+05f));
		int iSlow15 = int(std::min<float>(131073.0f, fSlow14));
		int iSlow16 = std::min<int>(131073, std::max<int>(0, iSlow15 + 1));
		float fSlow17 = std::floor(fSlow14);
		float fSlow18 = fSlow14 - fSlow17;
		int iSlow19 = std::min<int>(131073, std::max<int>(0, iSlow15));
		float fSlow20 = fSlow17 + (1.0f - fSlow14);
		float fSlow21 = float(fHslider3);
		float fSlow22 = fSlow13 * fSlow21;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = float(input1[i0]);
			float fTemp1 = float(input0[i0]);
			float fTemp2 = fSlow9 * fRec0[(IOTA0 - iSlow8) & 131071] + fSlow6 * fRec0[(IOTA0 - iSlow4) & 131071] - fRec1[1];
			fRec1[0] = fRec1[1] + fSlow12 * fTemp2;
			float fRec2 = fRec1[1] + fSlow11 * fTemp2;
			fRec0[IOTA0 & 131071] = fSlow13 * fRec2 + 0.5f * (fTemp1 + fTemp0);
			output0[i0] = FAUSTFLOAT(fTemp1 + fSlow21 * (fSlow20 * fRec0[(IOTA0 - iSlow19) & 131071] + fSlow18 * fRec0[(IOTA0 - iSlow16) & 131071]));
			output1[i0] = FAUSTFLOAT(fTemp0 + fSlow22 * (fSlow9 * fRec0[(IOTA0 - iSlow7) & 131071] + fSlow6 * fRec0[(IOTA0 - iSlow3) & 131071]));
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFt_pingp()    { return new Ft_pingp(); }

class Ft_dotted : public dsp {
 private:
	int IOTA0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fRec1[2];
	FAUSTFLOAT fHslider2;
	float fRec0[131072];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fRec4[2];
	float fRec3[131072];
 public:
	Ft_dotted() {}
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
		fConst1 = 1.5f * fConst0;
		fConst2 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(4.5e+03f);
		fHslider2 = FAUSTFLOAT(0.35f);
		fHslider3 = FAUSTFLOAT(0.55f);
		fHslider4 = FAUSTFLOAT(2.0f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 131072; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec4[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 131072; l3 = l3 + 1) {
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
	virtual Ft_dotted* clone() {
		return new Ft_dotted();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Second", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0035f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Beat", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.08f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.00052f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider2, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00095f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(4.5e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.3f));
		ui_interface->declare(&fHslider3, "5", "");
		ui_interface->addHorizontalSlider("Level", &fHslider3, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = std::max<float>(0.0f, std::min<float>(fConst1 * fSlow0, 1.31e+05f));
		int iSlow2 = int(std::min<float>(131073.0f, fSlow1));
		int iSlow3 = std::min<int>(131073, std::max<int>(0, iSlow2 + 1));
		int iSlow4 = iSlow3 + 1;
		float fSlow5 = std::floor(fSlow1);
		float fSlow6 = fSlow1 - fSlow5;
		int iSlow7 = std::min<int>(131073, std::max<int>(0, iSlow2));
		int iSlow8 = iSlow7 + 1;
		float fSlow9 = fSlow5 + (1.0f - fSlow1);
		float fSlow10 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * float(fHslider1), 1.5676547f)));
		float fSlow11 = fSlow10 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow10 + 1.0f));
		float fSlow12 = 2.0f * fSlow11;
		float fSlow13 = float(fHslider2);
		float fSlow14 = float(fHslider3);
		float fSlow15 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider4) * fSlow0, 1.31e+05f));
		int iSlow16 = int(std::min<float>(131073.0f, fSlow15));
		int iSlow17 = std::min<int>(131073, std::max<int>(0, iSlow16 + 1));
		int iSlow18 = iSlow17 + 1;
		float fSlow19 = std::floor(fSlow15);
		float fSlow20 = fSlow15 - fSlow19;
		int iSlow21 = std::min<int>(131073, std::max<int>(0, iSlow16));
		int iSlow22 = iSlow21 + 1;
		float fSlow23 = fSlow19 + (1.0f - fSlow15);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fSlow9 * fRec0[(IOTA0 - iSlow8) & 131071] + fSlow6 * fRec0[(IOTA0 - iSlow4) & 131071] - fRec1[1];
			fRec1[0] = fRec1[1] + fSlow12 * fTemp0;
			float fRec2 = fRec1[1] + fSlow11 * fTemp0;
			float fTemp1 = float(input0[i0]);
			fRec0[IOTA0 & 131071] = fTemp1 + fSlow13 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp1 + fSlow14 * (fSlow9 * fRec0[(IOTA0 - iSlow7) & 131071] + fSlow6 * fRec0[(IOTA0 - iSlow3) & 131071]));
			float fTemp2 = fSlow23 * fRec3[(IOTA0 - iSlow22) & 131071] + fSlow20 * fRec3[(IOTA0 - iSlow18) & 131071] - fRec4[1];
			fRec4[0] = fRec4[1] + fSlow12 * fTemp2;
			float fRec5 = fRec4[1] + fSlow11 * fTemp2;
			float fTemp3 = float(input1[i0]);
			fRec3[IOTA0 & 131071] = fTemp3 + fSlow13 * fRec5;
			output1[i0] = FAUSTFLOAT(fTemp3 + fSlow14 * (fSlow23 * fRec3[(IOTA0 - iSlow21) & 131071] + fSlow20 * fRec3[(IOTA0 - iSlow17) & 131071]));
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
			fRec4[1] = fRec4[0];
		}
	}
};
dsp* makeFt_dotted()    { return new Ft_dotted(); }

class Ft_reverse : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	int iRec0[2];
	int iRec1[2];
	int IOTA0;
	float fConst3;
	float fConst4;
	float fRec3[2];
	FAUSTFLOAT fHslider1;
	float fRec2[131072];
	float fConst5;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
 public:
	Ft_reverse() {}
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
		float fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(15707.963f / fConst0, 1.5676547f)));
		fConst3 = fConst2 * std::min<float>(3.4028235e+38f, 1.0f / (fConst2 + 1.0f));
		fConst4 = 2.0f * fConst3;
		fConst5 = 2.0f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.3f);
		fHslider2 = FAUSTFLOAT(0.8f);
		fHslider3 = FAUSTFLOAT(0.7f);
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
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 131072; l4 = l4 + 1) {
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
	virtual Ft_reverse* clone() {
		return new Ft_reverse();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Dry", &fHslider3, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider1, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0009f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Level", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Phrase", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.3f), FAUSTFLOAT(0.0012f));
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
		float fSlow7 = fConst5 * fSlow0;
		float fSlow8 = float(fHslider2);
		float fSlow9 = 0.5f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow5 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec0[0] >> 6);
			float fTemp3 = fTemp2 + (0.5f - std::floor(fTemp2 + 0.5f));
			float fTemp4 = fRec2[(IOTA0 - 1) & 131071] - fRec3[1];
			fRec3[0] = fRec3[1] + fConst4 * fTemp4;
			float fRec4 = fRec3[1] + fConst3 * fTemp4;
			float fTemp5 = float(input0[i0]) + float(input1[i0]);
			fRec2[IOTA0 & 131071] = 0.5f * fTemp5 + fSlow6 * fRec4;
			float fTemp6 = std::max<float>(0.0f, std::min<float>(fSlow7 * fTemp3, 1.31e+05f));
			int iTemp7 = int(std::min<float>(131073.0f, fTemp6));
			float fTemp8 = std::floor(fTemp6);
			float fTemp9 = fTemp2 - std::floor(fTemp2);
			float fTemp10 = std::max<float>(0.0f, std::min<float>(fSlow7 * fTemp9, 1.31e+05f));
			int iTemp11 = int(std::min<float>(131073.0f, fTemp10));
			float fTemp12 = std::floor(fTemp10);
			float fTemp13 = fSlow9 * fTemp5 + fSlow8 * ((fRec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp11))) & 131071] * (fTemp12 + (1.0f - fTemp10)) + (fTemp10 - fTemp12) * fRec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp11 + 1))) & 131071]) * std::pow(std::sin(3.1415927f * fTemp9), 0.6f) + (fRec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp7))) & 131071] * (fTemp8 + (1.0f - fTemp6)) + (fTemp6 - fTemp8) * fRec2[(IOTA0 - std::min<int>(131073, std::max<int>(0, iTemp7 + 1))) & 131071]) * std::pow(std::sin(3.1415927f * fTemp3), 0.6f));
			output0[i0] = FAUSTFLOAT(fTemp13);
			output1[i0] = FAUSTFLOAT(fTemp13);
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			IOTA0 = IOTA0 + 1;
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFt_reverse()    { return new Ft_reverse(); }

class Ft_modSIG0 {
  private:
	int iVec1[2];
	int iRec3[2];
  public:
	int getNumInputsFt_modSIG0() {
		return 0;
	}
	int getNumOutputsFt_modSIG0() {
		return 1;
	}
	void instanceInitFt_modSIG0(int sample_rate) {
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec3[l2] = 0;
		}
	}
	void fillFt_modSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec3[0] = (iVec1[1] + iRec3[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec3[0]));
			iVec1[1] = iVec1[0];
			iRec3[1] = iRec3[0];
		}
	}
};
static Ft_modSIG0* newFt_modSIG0() { return (Ft_modSIG0*)new Ft_modSIG0(); }
static void deleteFt_modSIG0(Ft_modSIG0* dsp) { delete dsp; }
static float ftbl0Ft_modSIG0[65536];
class Ft_mod : public dsp {
 private:
	int iVec0[2];
	int IOTA0;
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec4[2];
	int iRec5[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst3;
	float fConst4;
	float fRec1[2];
	FAUSTFLOAT fHslider3;
	float fRec0[131072];
	FAUSTFLOAT fHslider4;
	float fRec7[2];
	float fRec6[131072];
 public:
	Ft_mod() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ft_modSIG0* sig0 = newFt_modSIG0();
		sig0->instanceInitFt_modSIG0(sample_rate);
		sig0->fillFt_modSIG0(65536, ftbl0Ft_modSIG0);
		deleteFt_modSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		float fConst2 = std::tan(std::max<float>(0.0f, std::min<float>(16336.282f / fConst0, 1.5676547f)));
		fConst3 = fConst2 * std::min<float>(3.4028235e+38f, 1.0f / (fConst2 + 1.0f));
		fConst4 = 2.0f * fConst3;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.42f);
		fHslider3 = FAUSTFLOAT(0.45f);
		fHslider4 = FAUSTFLOAT(0.55f);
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
		for (int l6 = 0; l6 < 131072; l6 = l6 + 1) {
			fRec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec7[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 131072; l8 = l8 + 1) {
			fRec6[l8] = 0.0f;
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
	virtual Ft_mod* clone() {
		return new Ft_mod();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Level", &fHslider4, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider2, FAUSTFLOAT(0.42f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.4f), FAUSTFLOAT(0.00135f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Ripple", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.05f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00595f));
		ui_interface->declare(&fHslider3, "5", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider3, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.97f), FAUSTFLOAT(0.00097f));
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
		float fSlow5 = 0.003f * float(fHslider1);
		float fSlow6 = float(fHslider2);
		float fSlow7 = float(fHslider3);
		float fSlow8 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec5[1];
			iRec4[0] = ((iTemp0) ? 0 : (iSlow4 + iRec4[1] + (iTemp1 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = fSlow5 * ftbl0Ft_modSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec4[0] >> 6)), 65535))];
			float fTemp3 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 + fTemp2), 1.31e+05f));
			int iTemp4 = int(std::min<float>(131073.0f, fTemp3));
			int iTemp5 = std::min<int>(131073, std::max<int>(0, iTemp4 + 1));
			float fTemp6 = std::floor(fTemp3);
			float fTemp7 = fTemp3 - fTemp6;
			float fTemp8 = fTemp6 + (1.0f - fTemp3);
			int iTemp9 = std::min<int>(131073, std::max<int>(0, iTemp4));
			float fTemp10 = fRec0[(IOTA0 - (iTemp9 + 1)) & 131071] * fTemp8 + fTemp7 * fRec0[(IOTA0 - (iTemp5 + 1)) & 131071] - fRec1[1];
			fRec1[0] = fRec1[1] + fConst4 * fTemp10;
			float fRec2 = fRec1[1] + fConst3 * fTemp10;
			float fTemp11 = float(input0[i0]);
			fRec0[IOTA0 & 131071] = fTemp11 + fSlow7 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp11 + fSlow8 * (fTemp8 * fRec0[(IOTA0 - iTemp9) & 131071] + fTemp7 * fRec0[(IOTA0 - iTemp5) & 131071]));
			float fTemp12 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 - fTemp2), 1.31e+05f));
			int iTemp13 = int(std::min<float>(131073.0f, fTemp12));
			int iTemp14 = std::min<int>(131073, std::max<int>(0, iTemp13 + 1));
			float fTemp15 = std::floor(fTemp12);
			float fTemp16 = fTemp12 - fTemp15;
			float fTemp17 = fTemp15 + (1.0f - fTemp12);
			int iTemp18 = std::min<int>(131073, std::max<int>(0, iTemp13));
			float fTemp19 = fRec6[(IOTA0 - (iTemp18 + 1)) & 131071] * fTemp17 + fTemp16 * fRec6[(IOTA0 - (iTemp14 + 1)) & 131071] - fRec7[1];
			fRec7[0] = fRec7[1] + fConst4 * fTemp19;
			float fRec8 = fRec7[1] + fConst3 * fTemp19;
			float fTemp20 = float(input1[i0]);
			fRec6[IOTA0 & 131071] = fTemp20 + fSlow7 * fRec8;
			output1[i0] = FAUSTFLOAT(fTemp20 + fSlow8 * (fTemp17 * fRec6[(IOTA0 - iTemp18) & 131071] + fTemp16 * fRec6[(IOTA0 - iTemp14) & 131071]));
			iVec0[1] = iVec0[0];
			IOTA0 = IOTA0 + 1;
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
			fRec1[1] = fRec1[0];
			fRec7[1] = fRec7[0];
		}
	}
};
dsp* makeFt_mod()    { return new Ft_mod(); }

static float Ft_filterdly_faustpower2_f(float value) {
	return value * value;
}
class Ft_filterdly : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	int IOTA0;
	FAUSTFLOAT fHslider2;
	float fRec1[2];
	float fRec2[2];
	FAUSTFLOAT fHslider3;
	float fRec0[131072];
	FAUSTFLOAT fHslider4;
 public:
	Ft_filterdly() {}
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
		fHslider0 = FAUSTFLOAT(1.4e+03f);
		fHslider1 = FAUSTFLOAT(2.0f);
		fHslider2 = FAUSTFLOAT(0.35f);
		fHslider3 = FAUSTFLOAT(0.7f);
		fHslider4 = FAUSTFLOAT(0.7f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec1[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec2[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 131072; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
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
	virtual Ft_filterdly* clone() {
		return new Ft_filterdly();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider2, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.04f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.00116f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Repeats", &fHslider3, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.97f), FAUSTFLOAT(0.00097f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Corner", &fHslider0, FAUSTFLOAT(1.4e+03f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(8.8f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider1, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0073f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Level", &fHslider4, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider0), 1.5676547f)));
		float fSlow1 = 1.0f / float(fHslider1);
		float fSlow2 = std::max<float>(std::fabs(fSlow1), 1.0f);
		float fSlow3 = fSlow2 * fSlow0;
		float fSlow4 = 1.0f / fSlow2;
		float fSlow5 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider2), 1.31e+05f));
		int iSlow6 = int(std::min<float>(131073.0f, fSlow5));
		int iSlow7 = std::min<int>(131073, std::max<int>(0, iSlow6 + 1));
		int iSlow8 = iSlow7 + 1;
		float fSlow9 = std::floor(fSlow5);
		float fSlow10 = fSlow5 - fSlow9;
		int iSlow11 = std::min<int>(131073, std::max<int>(0, iSlow6));
		int iSlow12 = iSlow11 + 1;
		float fSlow13 = fSlow9 + (1.0f - fSlow5);
		float fSlow14 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * (fSlow1 + fSlow0) + 1.0f));
		float fSlow15 = 1.0f / Ft_filterdly_faustpower2_f(fSlow2);
		float fSlow16 = 1.5248965f * float(fHslider3);
		float fSlow17 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fRec1[1] + fSlow14 * (fSlow13 * fRec0[(IOTA0 - iSlow12) & 131071] + fSlow10 * fRec0[(IOTA0 - iSlow8) & 131071] - fSlow4 * (fSlow1 * fRec1[1] + fSlow4 * (fSlow3 * fRec1[1] + fRec2[1])));
			fRec1[0] = 2.0f * fTemp0 - fRec1[1];
			float fTemp1 = fRec2[1] + fSlow3 * fTemp0;
			fRec2[0] = 2.0f * fTemp1 - fRec2[1];
			float fRec3 = fSlow15 * fTemp1;
			float fTemp2 = 0.5f * (float(input0[i0]) + float(input1[i0]));
			fRec0[IOTA0 & 131071] = fTemp2 + fSlow16 * float((fRec3 > 0.0f) - (fRec3 < 0.0f)) * (1.0f - std::exp(-(0.5f * std::fabs(fRec3))));
			float fTemp3 = fTemp2 + fSlow17 * (fSlow13 * fRec0[(IOTA0 - iSlow11) & 131071] + fSlow10 * fRec0[(IOTA0 - iSlow7) & 131071]);
			output0[i0] = FAUSTFLOAT(fTemp3);
			output1[i0] = FAUSTFLOAT(fTemp3);
			IOTA0 = IOTA0 + 1;
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFt_filterdly()    { return new Ft_filterdly(); }
