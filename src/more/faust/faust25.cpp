// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

/* link with : "" */
static float Fy_frame_faustpower2_f(float value) {
	return value * value;
}
class Fy_frame : public dsp {
 private:
	int iRec0[2];
	float fRec1[2];
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	float fConst4;
	float fRec3[2];
	float fVec1[2];
	float fConst5;
	float fRec2[2];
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
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
 public:
	Fy_frame() {}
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
		fConst4 = std::exp(-(377.3585f / fConst0));
		fConst5 = 3.15e+03f / fConst0;
		fConst6 = 3675.0f / fConst0;
		fConst7 = 4.41e+03f / fConst0;
		fConst8 = 5512.5f / fConst0;
		fConst9 = 7.35e+03f / fConst0;
		fConst10 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec1[l1] = 0.0f;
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
			fRec2[l5] = 0.0f;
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
	virtual Fy_frame* clone() {
		return new Fy_frame();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.1f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0039f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Buzz", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 2.0f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = tanhf(fConst3 / (0.2857143f * fSlow2 * float(fSlow1 < fConst1) + 0.0001f));
		float fSlow4 = Fy_frame_faustpower2_f(fSlow3);
		float fSlow5 = fSlow4 + (1.0f - fSlow4) * Fy_frame_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow1)));
		float fSlow6 = std::min<float>(fSlow3 / fSlow5, 3.4028235e+38f) + 1.0f;
		float fSlow7 = float(fButton0);
		float fSlow8 = Fy_frame_faustpower2_f(fSlow3 + 1.0f);
		float fSlow9 = std::min<float>(fConst5 * (fSlow8 / fSlow5), 3.4028235e+38f);
		float fSlow10 = std::min<float>(4.0f * (fSlow5 / fSlow8), 3.4028235e+38f);
		float fSlow11 = 1.62f * fSlow0;
		float fSlow12 = tanhf(fConst3 / (0.33333334f * fSlow2 * float(fSlow11 < fConst1) + 0.0001f));
		float fSlow13 = Fy_frame_faustpower2_f(fSlow12);
		float fSlow14 = fSlow13 + (1.0f - fSlow13) * Fy_frame_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow11)));
		float fSlow15 = std::min<float>(fSlow12 / fSlow14, 3.4028235e+38f) + 1.0f;
		float fSlow16 = Fy_frame_faustpower2_f(fSlow12 + 1.0f);
		float fSlow17 = std::min<float>(fConst6 * (fSlow16 / fSlow14), 3.4028235e+38f);
		float fSlow18 = std::min<float>(4.0f * (fSlow14 / fSlow16), 3.4028235e+38f);
		float fSlow19 = 1.33f * fSlow0;
		float fSlow20 = tanhf(fConst3 / (0.4f * fSlow2 * float(fSlow19 < fConst1) + 0.0001f));
		float fSlow21 = Fy_frame_faustpower2_f(fSlow20);
		float fSlow22 = fSlow21 + (1.0f - fSlow21) * Fy_frame_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow19)));
		float fSlow23 = std::min<float>(fSlow20 / fSlow22, 3.4028235e+38f) + 1.0f;
		float fSlow24 = Fy_frame_faustpower2_f(fSlow20 + 1.0f);
		float fSlow25 = std::min<float>(fConst7 * (fSlow24 / fSlow22), 3.4028235e+38f);
		float fSlow26 = std::min<float>(4.0f * (fSlow22 / fSlow24), 3.4028235e+38f);
		float fSlow27 = 1.07f * fSlow0;
		float fSlow28 = tanhf(fConst3 / (0.5f * fSlow2 * float(fSlow27 < fConst1) + 0.0001f));
		float fSlow29 = Fy_frame_faustpower2_f(fSlow28);
		float fSlow30 = fSlow29 + (1.0f - fSlow29) * Fy_frame_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow27)));
		float fSlow31 = std::min<float>(fSlow28 / fSlow30, 3.4028235e+38f) + 1.0f;
		float fSlow32 = Fy_frame_faustpower2_f(fSlow28 + 1.0f);
		float fSlow33 = std::min<float>(fConst8 * (fSlow32 / fSlow30), 3.4028235e+38f);
		float fSlow34 = std::min<float>(4.0f * (fSlow30 / fSlow32), 3.4028235e+38f);
		float fSlow35 = 0.79f * fSlow0;
		float fSlow36 = tanhf(fConst3 / (0.6666667f * fSlow2 * float(fSlow35 < fConst1) + 0.0001f));
		float fSlow37 = Fy_frame_faustpower2_f(fSlow36);
		float fSlow38 = fSlow37 + (1.0f - fSlow37) * Fy_frame_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow35)));
		float fSlow39 = std::min<float>(fSlow36 / fSlow38, 3.4028235e+38f) + 1.0f;
		float fSlow40 = Fy_frame_faustpower2_f(fSlow36 + 1.0f);
		float fSlow41 = std::min<float>(fConst9 * (fSlow40 / fSlow38), 3.4028235e+38f);
		float fSlow42 = std::min<float>(4.0f * (fSlow38 / fSlow40), 3.4028235e+38f);
		float fSlow43 = 0.5f * fSlow0;
		float fSlow44 = tanhf(fConst3 / (fSlow2 * float(fSlow43 < fConst1) + 0.0001f));
		float fSlow45 = Fy_frame_faustpower2_f(fSlow44);
		float fSlow46 = fSlow45 + (1.0f - fSlow45) * Fy_frame_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow43)));
		float fSlow47 = std::min<float>(fSlow44 / fSlow46, 3.4028235e+38f) + 1.0f;
		float fSlow48 = Fy_frame_faustpower2_f(fSlow44 + 1.0f);
		float fSlow49 = std::min<float>(fConst10 * (fSlow48 / fSlow46), 3.4028235e+38f);
		float fSlow50 = std::min<float>(4.0f * (fSlow46 / fSlow48), 3.4028235e+38f);
		float fSlow51 = 4.656613e-10f * float(fHslider2);
		float fSlow52 = 1.1f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iRec0[0] = 1103515245 * iRec0[1] + 12345;
			float fTemp0 = float(iRec0[0]);
			fRec1[0] = fRec1[1] + fRec2[1];
			fVec0[0] = fSlow7;
			float fTemp1 = fSlow7 - fVec0[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec3[1]) ? 0.0f : fConst4);
			fRec3[0] = fTemp2 * (1.0f - fTemp3) + fRec3[1] * fTemp3;
			float fTemp4 = fRec3[0] * (2.7939678e-10f * fTemp0 + 1.0f);
			fVec1[0] = fTemp4;
			float fTemp5 = fTemp4 + fVec1[1];
			fRec2[0] = fRec2[1] + fSlow10 * (fSlow9 * fTemp5 - (fRec1[1] + fSlow6 * fRec2[1]));
			fRec4[0] = fRec4[1] + fRec5[1];
			fRec5[0] = fRec5[1] + fSlow18 * (fSlow17 * fTemp5 - (fRec4[1] + fSlow15 * fRec5[1]));
			fRec6[0] = fRec6[1] + fRec7[1];
			fRec7[0] = fRec7[1] + fSlow26 * (fSlow25 * fTemp5 - (fRec6[1] + fSlow23 * fRec7[1]));
			fRec8[0] = fRec8[1] + fRec9[1];
			fRec9[0] = fRec9[1] + fSlow34 * (fSlow33 * fTemp5 - (fRec8[1] + fSlow31 * fRec9[1]));
			fRec10[0] = fRec10[1] + fRec11[1];
			fRec11[0] = fRec11[1] + fSlow42 * (fSlow41 * fTemp5 - (fRec10[1] + fSlow39 * fRec11[1]));
			fRec12[0] = fRec12[1] + fRec13[1];
			fRec13[0] = fRec13[1] + fSlow50 * (fSlow49 * fTemp5 - (fRec12[1] + fSlow47 * fRec13[1]));
			float fTemp6 = fRec13[0] + fRec11[0] + fRec9[0] + fRec7[0] + fRec5[0] + fRec2[0];
			output0[i0] = FAUSTFLOAT(fSlow52 * (fTemp6 + fSlow51 * std::fabs(fTemp6) * fTemp0));
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fVec0[1] = fVec0[0];
			fRec3[1] = fRec3[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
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
		}
	}
};
dsp* makeFy_frame()    { return new Fy_frame(); }

/* link with : "" */
static float Fy_wash_faustpower2_f(float value) {
	return value * value;
}
class Fy_wash : public dsp {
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
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
 public:
	Fy_wash() {}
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
		fConst4 = std::exp(-(1428.5714f / fConst0));
		fConst5 = 3675.0f / fConst0;
		fConst6 = 4240.385f / fConst0;
		fConst7 = 5011.364f / fConst0;
		fConst8 = 6125.0f / fConst0;
		fConst9 = 7875.0f / fConst0;
		fConst10 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.35f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(1.0f);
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
	virtual Fy_wash* clone() {
		return new Fy_wash();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.03f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00197f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Rust", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 0.0822f * fSlow0;
		float fSlow2 = 8.3f * fSlow0 * (0.13f * (fSlow1 - std::floor(fSlow1)) + 1.0f);
		float fSlow3 = 0.217f * fSlow0;
		float fSlow4 = float(fHslider1);
		float fSlow5 = tanhf(fConst3 / (fSlow4 * (fSlow3 + (0.4f - std::floor(fSlow3))) * float(fSlow2 < fConst1) + 0.0001f));
		float fSlow6 = Fy_wash_faustpower2_f(fSlow5);
		float fSlow7 = fSlow6 + (1.0f - fSlow6) * Fy_wash_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow2)));
		float fSlow8 = std::min<float>(fSlow5 / fSlow7, 3.4028235e+38f) + 1.0f;
		float fSlow9 = float(fButton0);
		float fSlow10 = Fy_wash_faustpower2_f(fSlow5 + 1.0f);
		float fSlow11 = std::min<float>(fConst5 * (fSlow10 / fSlow7), 3.4028235e+38f);
		float fSlow12 = std::min<float>(4.0f * (fSlow7 / fSlow10), 3.4028235e+38f);
		float fSlow13 = 0.0685f * fSlow0;
		float fSlow14 = 5.9f * fSlow0 * (0.13f * (fSlow13 - std::floor(fSlow13)) + 1.0f);
		float fSlow15 = 0.186f * fSlow0;
		float fSlow16 = tanhf(fConst3 / (fSlow4 * (fSlow15 + (0.4f - std::floor(fSlow15))) * float(fSlow14 < fConst1) + 0.0001f));
		float fSlow17 = Fy_wash_faustpower2_f(fSlow16);
		float fSlow18 = fSlow17 + (1.0f - fSlow17) * Fy_wash_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow14)));
		float fSlow19 = std::min<float>(fSlow16 / fSlow18, 3.4028235e+38f) + 1.0f;
		float fSlow20 = Fy_wash_faustpower2_f(fSlow16 + 1.0f);
		float fSlow21 = std::min<float>(fConst6 * (fSlow20 / fSlow18), 3.4028235e+38f);
		float fSlow22 = std::min<float>(4.0f * (fSlow18 / fSlow20), 3.4028235e+38f);
		float fSlow23 = 0.0548f * fSlow0;
		float fSlow24 = 4.12f * fSlow0 * (0.13f * (fSlow23 - std::floor(fSlow23)) + 1.0f);
		float fSlow25 = 0.155f * fSlow0;
		float fSlow26 = tanhf(fConst3 / (fSlow4 * (fSlow25 + (0.4f - std::floor(fSlow25))) * float(fSlow24 < fConst1) + 0.0001f));
		float fSlow27 = Fy_wash_faustpower2_f(fSlow26);
		float fSlow28 = fSlow27 + (1.0f - fSlow27) * Fy_wash_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow24)));
		float fSlow29 = std::min<float>(fSlow26 / fSlow28, 3.4028235e+38f) + 1.0f;
		float fSlow30 = Fy_wash_faustpower2_f(fSlow26 + 1.0f);
		float fSlow31 = std::min<float>(fConst7 * (fSlow30 / fSlow28), 3.4028235e+38f);
		float fSlow32 = std::min<float>(4.0f * (fSlow28 / fSlow30), 3.4028235e+38f);
		float fSlow33 = 0.0411f * fSlow0;
		float fSlow34 = 2.71f * fSlow0 * (0.13f * (fSlow33 - std::floor(fSlow33)) + 1.0f);
		float fSlow35 = 0.124f * fSlow0;
		float fSlow36 = tanhf(fConst3 / (fSlow4 * (fSlow35 + (0.4f - std::floor(fSlow35))) * float(fSlow34 < fConst1) + 0.0001f));
		float fSlow37 = Fy_wash_faustpower2_f(fSlow36);
		float fSlow38 = fSlow37 + (1.0f - fSlow37) * Fy_wash_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow34)));
		float fSlow39 = std::min<float>(fSlow36 / fSlow38, 3.4028235e+38f) + 1.0f;
		float fSlow40 = Fy_wash_faustpower2_f(fSlow36 + 1.0f);
		float fSlow41 = std::min<float>(fConst8 * (fSlow40 / fSlow38), 3.4028235e+38f);
		float fSlow42 = std::min<float>(4.0f * (fSlow38 / fSlow40), 3.4028235e+38f);
		float fSlow43 = 0.0274f * fSlow0;
		float fSlow44 = 1.83f * fSlow0 * (0.13f * (fSlow43 - std::floor(fSlow43)) + 1.0f);
		float fSlow45 = 0.093f * fSlow0;
		float fSlow46 = tanhf(fConst3 / (fSlow4 * (fSlow45 + (0.4f - std::floor(fSlow45))) * float(fSlow44 < fConst1) + 0.0001f));
		float fSlow47 = Fy_wash_faustpower2_f(fSlow46);
		float fSlow48 = fSlow47 + (1.0f - fSlow47) * Fy_wash_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow44)));
		float fSlow49 = std::min<float>(fSlow46 / fSlow48, 3.4028235e+38f) + 1.0f;
		float fSlow50 = Fy_wash_faustpower2_f(fSlow46 + 1.0f);
		float fSlow51 = std::min<float>(fConst9 * (fSlow50 / fSlow48), 3.4028235e+38f);
		float fSlow52 = std::min<float>(4.0f * (fSlow48 / fSlow50), 3.4028235e+38f);
		float fSlow53 = 0.0137f * fSlow0;
		float fSlow54 = fSlow0 * (0.13f * (fSlow53 - std::floor(fSlow53)) + 1.0f);
		float fSlow55 = 0.062f * fSlow0;
		float fSlow56 = tanhf(fConst3 / (fSlow4 * (fSlow55 + (0.4f - std::floor(fSlow55))) * float(fSlow54 < fConst1) + 0.0001f));
		float fSlow57 = Fy_wash_faustpower2_f(fSlow56);
		float fSlow58 = fSlow57 + (1.0f - fSlow57) * Fy_wash_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow54)));
		float fSlow59 = std::min<float>(fSlow56 / fSlow58, 3.4028235e+38f) + 1.0f;
		float fSlow60 = Fy_wash_faustpower2_f(fSlow56 + 1.0f);
		float fSlow61 = std::min<float>(fConst10 * (fSlow60 / fSlow58), 3.4028235e+38f);
		float fSlow62 = std::min<float>(4.0f * (fSlow58 / fSlow60), 3.4028235e+38f);
		float fSlow63 = float(fHslider2) + 1.0f;
		float fSlow64 = float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = fRec0[1] + fRec1[1];
			iRec2[0] = 1103515245 * iRec2[1] + 12345;
			fVec0[0] = fSlow9;
			float fTemp0 = fSlow9 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec3[1]) ? 0.0f : fConst4);
			fRec3[0] = fTemp1 * (1.0f - fTemp2) + fRec3[1] * fTemp2;
			float fTemp3 = fRec3[0] * (2.7939678e-10f * float(iRec2[0]) + 1.0f);
			fVec1[0] = fTemp3;
			float fTemp4 = fTemp3 + fVec1[1];
			fRec1[0] = fRec1[1] + fSlow12 * (fSlow11 * fTemp4 - (fRec0[1] + fSlow8 * fRec1[1]));
			fRec4[0] = fRec4[1] + fRec5[1];
			fRec5[0] = fRec5[1] + fSlow22 * (fSlow21 * fTemp4 - (fRec4[1] + fSlow19 * fRec5[1]));
			fRec6[0] = fRec6[1] + fRec7[1];
			fRec7[0] = fRec7[1] + fSlow32 * (fSlow31 * fTemp4 - (fRec6[1] + fSlow29 * fRec7[1]));
			fRec8[0] = fRec8[1] + fRec9[1];
			fRec9[0] = fRec9[1] + fSlow42 * (fSlow41 * fTemp4 - (fRec8[1] + fSlow39 * fRec9[1]));
			fRec10[0] = fRec10[1] + fRec11[1];
			fRec11[0] = fRec11[1] + fSlow52 * (fSlow51 * fTemp4 - (fRec10[1] + fSlow49 * fRec11[1]));
			fRec12[0] = fRec12[1] + fRec13[1];
			fRec13[0] = fRec13[1] + fSlow62 * (fSlow61 * fTemp4 - (fRec12[1] + fSlow59 * fRec13[1]));
			output0[i0] = FAUSTFLOAT(fSlow64 * tanhf(fSlow63 * (fRec13[0] + fRec11[0] + fRec9[0] + fRec7[0] + fRec5[0] + fRec1[0])));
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
		}
	}
};
dsp* makeFy_wash()    { return new Fy_wash(); }

/* link with : "" */
class Fy_caxixi : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec3[2];
	float fConst2;
	float fRec4[2];
	float fConst3;
	FAUSTFLOAT fHslider2;
	float fConst4;
	int iRec5[2];
	int iRec6[2];
	FAUSTFLOAT fHslider3;
	int iConst8;
	int iConst9;
	int iRec8[2];
	int iRec9[2];
	float fVec2[2];
	float fVec3[2];
	int iRec10[2];
	float fRec7[2];
	int iRec11[2];
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider4;
 public:
	Fy_caxixi() {}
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
		fConst2 = 1.0f / std::max<float>(1.0f, 0.05f * fConst0);
		fConst3 = 1.0f / std::max<float>(1.0f, 0.01f * fConst0);
		fConst4 = 1.0f / fConst0;
		float fConst5 = 2.6e+03f / fConst0;
		float fConst6 = 1.0737418e+09f * (fConst5 - std::rint(fConst5));
		float fConst7 = std::floor(fConst6);
		iConst8 = int(16777216.0f * (fConst6 - fConst7));
		iConst9 = int(fConst7);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(2.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(6.0f);
		fHslider3 = FAUSTFLOAT(4.0f);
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
			iRec3[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec4[l3] = 0.0f;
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
			fVec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fVec3[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec10[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec7[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec11[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec0[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec1[l14] = 0.0f;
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
	virtual Fy_caxixi* clone() {
		return new Fy_caxixi();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider2, FAUSTFLOAT(6.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(16.0f), FAUSTFLOAT(0.015f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Swing", &fHslider3, FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.011f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Basket", &fHslider1, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.7f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0073f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::max<float>(1.8e+03f, std::min<float>(1.1e+04f, 2e+01f * float(fHslider0))), 1.5676547f)));
		float fSlow1 = 1.0f / float(fHslider1);
		float fSlow2 = std::max<float>(std::fabs(fSlow1), 1.0f);
		float fSlow3 = fSlow2 * fSlow0;
		float fSlow4 = 1.0f / fSlow2;
		float fSlow5 = float(fButton0);
		int iSlow6 = fSlow5 == 0.0f;
		float fSlow7 = float(fSlow5 > 0.0f);
		float fSlow8 = fConst4 * float(fHslider2);
		float fSlow9 = 1.0737418e+09f * (fSlow8 - std::rint(fSlow8));
		float fSlow10 = std::floor(fSlow9);
		int iSlow11 = int(16777216.0f * (fSlow9 - fSlow10));
		int iSlow12 = int(fSlow10);
		float fSlow13 = float(fHslider3);
		float fSlow14 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * (fSlow1 + fSlow0) + 1.0f));
		float fSlow15 = 6.0f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow5;
			iRec3[0] = iSlow6 * (iRec3[1] + 1);
			fRec4[0] = fSlow7 + fRec4[1] * float(fVec1[1] >= fSlow5);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow11 + iRec6[1];
			iRec5[0] = ((iTemp0) ? 0 : (iSlow12 + iRec5[1] + (iTemp1 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = iConst8 + iRec9[1];
			iRec8[0] = ((iTemp0) ? 0 : (iConst9 + iRec8[1] + (iTemp2 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp0) ? 0 : iTemp2 & 16777215);
			float fTemp3 = float(iRec8[0] >> 6);
			fVec2[0] = fTemp3;
			float fTemp4 = fTemp3 - fVec2[1];
			fVec3[0] = fTemp4;
			iRec10[0] = 1103515245 * iRec10[1] + 12345;
			fRec7[0] = ((((5.9604645e-08f * fVec3[1]) <= 0.0f) & ((5.9604645e-08f * fTemp4) > 0.0f)) ? 4.656613e-10f * float(iRec10[0]) : fRec7[1]);
			float fTemp5 = 0.5f * (fRec7[0] + 1.0f);
			int iTemp6 = 1103515245 * (iRec11[1] + 12345);
			iRec11[0] = 1103515245 * (iTemp6 + 12345);
			int iRec12 = iTemp6;
			float fTemp7 = fRec0[1] + fSlow14 * (4.656613e-10f * float(iRec12) * float(((5.9604645e-08f * fTemp3) >= fTemp5) * ((5.9604645e-08f * fVec2[1]) < fTemp5)) * (std::pow(1.0f - 5.9604645e-08f * float(iRec5[0] >> 6), fSlow13) + 0.2f) * std::max<float>(0.0f, std::min<float>(fConst3 * fRec4[0], 1.0f) - fConst2 * float(iRec3[0])) - fSlow4 * (fSlow1 * fRec0[1] + fSlow4 * (fSlow3 * fRec0[1] + fRec1[1])));
			fRec0[0] = 2.0f * fTemp7 - fRec0[1];
			fRec1[0] = 2.0f * (fRec1[1] + fSlow3 * fTemp7) - fRec1[1];
			float fRec2 = fSlow4 * fTemp7;
			output0[i0] = FAUSTFLOAT(tanhf(fSlow15 * fRec2));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec3[1] = iRec3[0];
			fRec4[1] = fRec4[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fVec2[1] = fVec2[0];
			fVec3[1] = fVec3[0];
			iRec10[1] = iRec10[0];
			fRec7[1] = fRec7[0];
			iRec11[1] = iRec11[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}
};
dsp* makeFy_caxixi()    { return new Fy_caxixi(); }

/* link with : "" */
static float Fy_handpan_faustpower2_f(float value) {
	return value * value;
}
class Fy_handpan : public dsp {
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
	FAUSTFLOAT fHslider3;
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
	float fRec11[2];
	FAUSTFLOAT fHslider4;
 public:
	Fy_handpan() {}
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
		fConst5 = 11025.0f / fConst0;
		fConst6 = 1323.0f / fConst0;
		fConst7 = 3858.75f / fConst0;
		fConst8 = 6615.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(2.2f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.15f);
		fHslider3 = FAUSTFLOAT(0.25f);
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
	virtual Fy_handpan* clone() {
		return new Fy_handpan();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Touch", &fHslider2, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Hum", &fHslider3, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(2.2f), FAUSTFLOAT(0.2f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0078f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 0.51f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = tanhf(fConst3 / (0.3846154f * fSlow2 * float(fSlow1 < fConst1) + 0.0001f));
		float fSlow4 = Fy_handpan_faustpower2_f(fSlow3);
		float fSlow5 = fSlow4 + (1.0f - fSlow4) * Fy_handpan_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow1)));
		float fSlow6 = std::min<float>(fSlow3 / fSlow5, 3.4028235e+38f) + 1.0f;
		float fSlow7 = float(fButton0);
		float fSlow8 = 0.003f * (1.0f - float(fHslider2)) + 0.0004f;
		int iSlow9 = std::fabs(fSlow8) < 1.1920929e-07f;
		float fSlow10 = ((iSlow9) ? 0.0f : std::exp(-(fConst4 / ((iSlow9) ? 1.0f : fSlow8))));
		float fSlow11 = Fy_handpan_faustpower2_f(fSlow3 + 1.0f);
		float fSlow12 = std::min<float>(fConst5 * (float(fHslider3) * fSlow11 / fSlow5), 3.4028235e+38f);
		float fSlow13 = std::min<float>(4.0f * (fSlow5 / fSlow11), 3.4028235e+38f);
		float fSlow14 = 4.06f * fSlow0;
		float fSlow15 = tanhf(fConst3 / (0.45454547f * fSlow2 * float(fSlow14 < fConst1) + 0.0001f));
		float fSlow16 = Fy_handpan_faustpower2_f(fSlow15);
		float fSlow17 = fSlow16 + (1.0f - fSlow16) * Fy_handpan_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow14)));
		float fSlow18 = std::min<float>(fSlow15 / fSlow17, 3.4028235e+38f) + 1.0f;
		float fSlow19 = Fy_handpan_faustpower2_f(fSlow15 + 1.0f);
		float fSlow20 = std::min<float>(fConst6 * (fSlow19 / fSlow17), 3.4028235e+38f);
		float fSlow21 = std::min<float>(4.0f * (fSlow17 / fSlow19), 3.4028235e+38f);
		float fSlow22 = 3.0f * fSlow0;
		float fSlow23 = tanhf(fConst3 / (0.5555556f * fSlow2 * float(fSlow22 < fConst1) + 0.0001f));
		float fSlow24 = Fy_handpan_faustpower2_f(fSlow23);
		float fSlow25 = fSlow24 + (1.0f - fSlow24) * Fy_handpan_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow22)));
		float fSlow26 = std::min<float>(fSlow23 / fSlow25, 3.4028235e+38f) + 1.0f;
		float fSlow27 = Fy_handpan_faustpower2_f(fSlow23 + 1.0f);
		float fSlow28 = std::min<float>(fConst7 * (fSlow27 / fSlow25), 3.4028235e+38f);
		float fSlow29 = std::min<float>(4.0f * (fSlow25 / fSlow27), 3.4028235e+38f);
		float fSlow30 = 2.0f * fSlow0;
		float fSlow31 = tanhf(fConst3 / (0.71428573f * fSlow2 * float(fSlow30 < fConst1) + 0.0001f));
		float fSlow32 = Fy_handpan_faustpower2_f(fSlow31);
		float fSlow33 = fSlow32 + (1.0f - fSlow32) * Fy_handpan_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow30)));
		float fSlow34 = std::min<float>(fSlow31 / fSlow33, 3.4028235e+38f) + 1.0f;
		float fSlow35 = Fy_handpan_faustpower2_f(fSlow31 + 1.0f);
		float fSlow36 = std::min<float>(fConst8 * (fSlow35 / fSlow33), 3.4028235e+38f);
		float fSlow37 = std::min<float>(4.0f * (fSlow33 / fSlow35), 3.4028235e+38f);
		float fSlow38 = tanhf(fConst3 / (fSlow2 * float(fSlow0 < fConst1) + 0.0001f));
		float fSlow39 = Fy_handpan_faustpower2_f(fSlow38);
		float fSlow40 = fSlow39 + (1.0f - fSlow39) * Fy_handpan_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow0)));
		float fSlow41 = std::min<float>(fSlow38 / fSlow40, 3.4028235e+38f) + 1.0f;
		float fSlow42 = Fy_handpan_faustpower2_f(fSlow38 + 1.0f);
		float fSlow43 = std::min<float>(fConst5 * (fSlow42 / fSlow40), 3.4028235e+38f);
		float fSlow44 = std::min<float>(4.0f * (fSlow40 / fSlow42), 3.4028235e+38f);
		float fSlow45 = 1.3f * float(fHslider4);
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
			fRec11[0] = fRec11[1] + fSlow44 * (fSlow43 * fTemp4 - (fRec10[1] + fSlow41 * fRec11[1]));
			output0[i0] = FAUSTFLOAT(fSlow45 * (fRec11[0] + fRec9[0] + fRec7[0] + fRec5[0] + fRec1[0]));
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
		}
	}
};
dsp* makeFy_handpan()    { return new Fy_handpan(); }

/* link with : "" */
class Fy_logdrum : public dsp {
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
	float fConst3;
	float fRec5[2];
	FAUSTFLOAT fHslider3;
	float fConst4;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider4;
	float fRec6[2];
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
 public:
	Fy_logdrum() {}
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
		fConst2 = std::exp(-(16.666666f / fConst0));
		fConst3 = std::exp(-(33.333332f / fConst0));
		fConst4 = 0.5f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(0.8f);
		fHslider4 = FAUSTFLOAT(0.45f);
		fHslider5 = FAUSTFLOAT(1.5f);
		fHslider6 = FAUSTFLOAT(0.8f);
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
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec3[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec4[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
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
	virtual Fy_logdrum* clone() {
		return new Fy_logdrum();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Drop", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Wood", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0035f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Knock", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "s");
		ui_interface->addHorizontalSlider("Length", &fHslider4, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.05f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00195f));
		ui_interface->declare(&fHslider5, "5", "");
		ui_interface->addHorizontalSlider("Dirt", &fHslider5, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider6, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow8 = float(fHslider3);
		float fSlow9 = fConst4 * fSlow0;
		float fSlow10 = float(fHslider4);
		int iSlow11 = std::fabs(fSlow10) < 1.1920929e-07f;
		float fSlow12 = ((iSlow11) ? 0.0f : std::exp(-(fConst1 / ((iSlow11) ? 1.0f : fSlow10))));
		float fSlow13 = float(fHslider5) + 1.0f;
		float fSlow14 = 0.8f * float(fHslider6);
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
			float fTemp6 = ((fTemp4 > fRec5[1]) ? 0.0f : fConst3);
			fRec5[0] = fTemp4 * (1.0f - fTemp6) + fRec5[1] * fTemp6;
			float fTemp7 = fSlow9 * (fSlow8 * fRec5[0] + 1.0f);
			float fTemp8 = 1.0737418e+09f * (fTemp7 - std::rint(fTemp7));
			float fTemp9 = std::floor(fTemp8);
			int iTemp10 = iRec4[1] + int(16777216.0f * (fTemp8 - fTemp9));
			iRec3[0] = ((iTemp0) ? 0 : (iRec3[1] + int(fTemp9) + (iTemp10 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp10 & 16777215);
			float fTemp11 = 5.9604645e-08f * float(iRec3[0] >> 6) + fSlow7 * fRec2[0] * std::sin(6.2831855f * (fTemp2 - std::floor(fTemp2)));
			float fTemp12 = ((fTemp4 > fRec6[1]) ? 0.0f : fSlow12);
			fRec6[0] = fTemp4 * (1.0f - fTemp12) + fRec6[1] * fTemp12;
			output0[i0] = FAUSTFLOAT(fSlow14 * tanhf(fSlow13 * fRec6[0] * std::sin(6.2831855f * (fTemp11 - std::floor(fTemp11)))));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			fRec5[1] = fRec5[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fRec6[1] = fRec6[0];
		}
	}
};
dsp* makeFy_logdrum()    { return new Fy_logdrum(); }

/* link with : "" */
class Fy_waterphoneSIG0 {
  private:
	int iVec2[2];
	int iRec5[2];
  public:
	int getNumInputsFy_waterphoneSIG0() {
		return 0;
	}
	int getNumOutputsFy_waterphoneSIG0() {
		return 1;
	}
	void instanceInitFy_waterphoneSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec5[l5] = 0;
		}
	}
	void fillFy_waterphoneSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec5[0] = (iVec2[1] + iRec5[1]) % 65536;
			table[i1] = std::cos(9.58738e-05f * float(iRec5[0]));
			iVec2[1] = iVec2[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fy_waterphoneSIG0* newFy_waterphoneSIG0() { return (Fy_waterphoneSIG0*)new Fy_waterphoneSIG0(); }
static void deleteFy_waterphoneSIG0(Fy_waterphoneSIG0* dsp) { delete dsp; }
class Fy_waterphoneSIG1 {
  private:
	int iVec3[2];
	int iRec8[2];
  public:
	int getNumInputsFy_waterphoneSIG1() {
		return 0;
	}
	int getNumOutputsFy_waterphoneSIG1() {
		return 1;
	}
	void instanceInitFy_waterphoneSIG1(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec3[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec8[l9] = 0;
		}
	}
	void fillFy_waterphoneSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec3[0] = 1;
			iRec8[0] = (iVec3[1] + iRec8[1]) % 65536;
			table[i2] = std::sin(9.58738e-05f * float(iRec8[0]));
			iVec3[1] = iVec3[0];
			iRec8[1] = iRec8[0];
		}
	}
};
static Fy_waterphoneSIG1* newFy_waterphoneSIG1() { return (Fy_waterphoneSIG1*)new Fy_waterphoneSIG1(); }
static void deleteFy_waterphoneSIG1(Fy_waterphoneSIG1* dsp) { delete dsp; }
static float ftbl0Fy_waterphoneSIG0[65536];
static float ftbl1Fy_waterphoneSIG1[65536];
class Fy_waterphone : public dsp {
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
	int iConst4;
	int iConst5;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst6;
	FAUSTFLOAT fHslider4;
	int iRec9[2];
	float fRec2[2];
	float fRec3[2];
	int iConst10;
	int iConst11;
	int iRec14[2];
	int iRec15[2];
	float fRec11[2];
	float fRec12[2];
	int iConst15;
	int iConst16;
	int iRec19[2];
	int iRec20[2];
	float fRec16[2];
	float fRec17[2];
	int iConst20;
	int iConst21;
	int iRec24[2];
	int iRec25[2];
	float fRec21[2];
	float fRec22[2];
	int iConst25;
	int iConst26;
	int iRec29[2];
	int iRec30[2];
	float fRec26[2];
	float fRec27[2];
	FAUSTFLOAT fHslider5;
	float fRec31[2];
	float fRec32[2];
	float fRec34[2];
	float fRec35[2];
	float fRec37[2];
	float fRec38[2];
	float fRec40[2];
	float fRec41[2];
	float fRec43[2];
	float fRec44[2];
 public:
	Fy_waterphone() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fy_waterphoneSIG0* sig0 = newFy_waterphoneSIG0();
		sig0->instanceInitFy_waterphoneSIG0(sample_rate);
		sig0->fillFy_waterphoneSIG0(65536, ftbl0Fy_waterphoneSIG0);
		Fy_waterphoneSIG1* sig1 = newFy_waterphoneSIG1();
		sig1->instanceInitFy_waterphoneSIG1(sample_rate);
		sig1->fillFy_waterphoneSIG1(65536, ftbl1Fy_waterphoneSIG1);
		deleteFy_waterphoneSIG0(sig0);
		deleteFy_waterphoneSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = 1.62f / fConst0;
		float fConst2 = 1.0737418e+09f * (fConst1 - std::rint(fConst1));
		float fConst3 = std::floor(fConst2);
		iConst4 = int(16777216.0f * (fConst2 - fConst3));
		iConst5 = int(fConst3);
		fConst6 = 3.1415927f / fConst0;
		float fConst7 = 1.39f / fConst0;
		float fConst8 = 1.0737418e+09f * (fConst7 - std::rint(fConst7));
		float fConst9 = std::floor(fConst8);
		iConst10 = int(16777216.0f * (fConst8 - fConst9));
		iConst11 = int(fConst9);
		float fConst12 = 1.16f / fConst0;
		float fConst13 = 1.0737418e+09f * (fConst12 - std::rint(fConst12));
		float fConst14 = std::floor(fConst13);
		iConst15 = int(16777216.0f * (fConst13 - fConst14));
		iConst16 = int(fConst14);
		float fConst17 = 0.93f / fConst0;
		float fConst18 = 1.0737418e+09f * (fConst17 - std::rint(fConst17));
		float fConst19 = std::floor(fConst18);
		iConst20 = int(16777216.0f * (fConst18 - fConst19));
		iConst21 = int(fConst19);
		float fConst22 = 0.7f / fConst0;
		float fConst23 = 1.0737418e+09f * (fConst22 - std::rint(fConst22));
		float fConst24 = std::floor(fConst23);
		iConst25 = int(16777216.0f * (fConst23 - fConst24));
		iConst26 = int(fConst24);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.4f);
		fHslider1 = FAUSTFLOAT(0.25f);
		fHslider2 = FAUSTFLOAT(0.02f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(1.6e+02f);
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
			iRec6[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec7[l7] = 0;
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
			iRec14[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec15[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec11[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec12[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec19[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec20[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec16[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec17[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec24[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iRec25[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec21[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec22[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec29[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec30[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec26[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec27[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec31[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec32[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec34[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec35[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec37[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec38[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec40[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec41[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec43[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec44[l38] = 0.0f;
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
	virtual Fy_waterphone* clone() {
		return new Fy_waterphone();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Water", &fHslider2, FAUSTFLOAT(0.02f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0001f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->addHorizontalSlider("Ring", &fHslider4, FAUSTFLOAT(1.6e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(0.68f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.005f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.002995f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(1.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(7.0f), FAUSTFLOAT(0.00695f));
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
		float fSlow5 = float(fHslider2);
		float fSlow6 = float(fHslider3);
		float fSlow7 = 6.08f * fSlow6;
		float fSlow8 = 1.0f / float(fHslider4);
		float fSlow9 = std::max<float>(std::fabs(fSlow8), 1.0f);
		float fSlow10 = 1.0f / fSlow9;
		float fSlow11 = 0.3846154f / fSlow9;
		float fSlow12 = 4.48f * fSlow6;
		float fSlow13 = 0.45454547f / fSlow9;
		float fSlow14 = 3.1f * fSlow6;
		float fSlow15 = 0.5555556f / fSlow9;
		float fSlow16 = 1.94f * fSlow6;
		float fSlow17 = 0.71428573f / fSlow9;
		float fSlow18 = 6.0f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0])));
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iConst4 + iRec7[1];
			iRec6[0] = ((iTemp1) ? 0 : (iConst5 + iRec6[1] + (iTemp2 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			int iTemp3 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535));
			float fTemp4 = ftbl0Fy_waterphoneSIG0[iTemp3];
			float fTemp5 = ftbl1Fy_waterphoneSIG1[iTemp3];
			float fTemp6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * std::min<float>(1.5e+04f, fSlow7 * (1.0f - fSlow5 * (0.6536436f * fTemp5 + 0.7568025f * fTemp4))), 1.5676547f)));
			int iTemp7 = 1103515245 * (iRec9[1] + 12345);
			iRec9[0] = 1103515245 * (iTemp7 + 12345);
			int iRec10 = iTemp7;
			float fTemp8 = 4.656613e-10f * float(iRec9[0]);
			float fTemp9 = fRec2[1] + fSlow9 * fTemp6 * (fTemp8 - fSlow10 * (fSlow8 * fRec2[1] + fSlow10 * (fSlow9 * fTemp6 * fRec2[1] + fRec3[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp6 * (fSlow8 + fTemp6) + 1.0f));
			fRec2[0] = 2.0f * fTemp9 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fSlow9 * fTemp6 * fTemp9) - fRec3[1];
			float fRec4 = fSlow11 * fTemp9;
			int iTemp10 = iConst10 + iRec15[1];
			iRec14[0] = ((iTemp1) ? 0 : (iConst11 + iRec14[1] + (iTemp10 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp1) ? 0 : iTemp10 & 16777215);
			int iTemp11 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec14[0] >> 6)), 65535));
			float fTemp12 = ftbl1Fy_waterphoneSIG1[iTemp11];
			float fTemp13 = ftbl0Fy_waterphoneSIG0[iTemp11];
			float fTemp14 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * std::min<float>(1.5e+04f, fSlow12 * (fSlow5 * (0.14112f * fTemp13 - 0.9899925f * fTemp12) + 1.0f)), 1.5676547f)));
			float fTemp15 = fRec11[1] + fSlow9 * fTemp14 * (fTemp8 - fSlow10 * (fSlow8 * fRec11[1] + fSlow10 * (fSlow9 * fTemp14 * fRec11[1] + fRec12[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp14 * (fSlow8 + fTemp14) + 1.0f));
			fRec11[0] = 2.0f * fTemp15 - fRec11[1];
			fRec12[0] = 2.0f * (fRec12[1] + fSlow9 * fTemp14 * fTemp15) - fRec12[1];
			float fRec13 = fSlow13 * fTemp15;
			int iTemp16 = iConst15 + iRec20[1];
			iRec19[0] = ((iTemp1) ? 0 : (iConst16 + iRec19[1] + (iTemp16 >> 24)) & 1073741823);
			iRec20[0] = ((iTemp1) ? 0 : iTemp16 & 16777215);
			int iTemp17 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec19[0] >> 6)), 65535));
			float fTemp18 = ftbl1Fy_waterphoneSIG1[iTemp17];
			float fTemp19 = ftbl0Fy_waterphoneSIG0[iTemp17];
			float fTemp20 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * std::min<float>(1.5e+04f, fSlow14 * (fSlow5 * (0.9092974f * fTemp19 - 0.41614684f * fTemp18) + 1.0f)), 1.5676547f)));
			float fTemp21 = fRec16[1] + fSlow9 * fTemp20 * (fTemp8 - fSlow10 * (fSlow8 * fRec16[1] + fSlow10 * (fSlow9 * fTemp20 * fRec16[1] + fRec17[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp20 * (fSlow8 + fTemp20) + 1.0f));
			fRec16[0] = 2.0f * fTemp21 - fRec16[1];
			fRec17[0] = 2.0f * (fRec17[1] + fSlow9 * fTemp20 * fTemp21) - fRec17[1];
			float fRec18 = fSlow15 * fTemp21;
			int iTemp22 = iConst20 + iRec25[1];
			iRec24[0] = ((iTemp1) ? 0 : (iConst21 + iRec24[1] + (iTemp22 >> 24)) & 1073741823);
			iRec25[0] = ((iTemp1) ? 0 : iTemp22 & 16777215);
			int iTemp23 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec24[0] >> 6)), 65535));
			float fTemp24 = ftbl0Fy_waterphoneSIG0[iTemp23];
			float fTemp25 = ftbl1Fy_waterphoneSIG1[iTemp23];
			float fTemp26 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * std::min<float>(1.5e+04f, fSlow16 * (fSlow5 * (0.5403023f * fTemp25 + 0.84147096f * fTemp24) + 1.0f)), 1.5676547f)));
			float fTemp27 = fRec21[1] + fSlow9 * fTemp26 * (fTemp8 - fSlow10 * (fSlow8 * fRec21[1] + fSlow10 * (fSlow9 * fTemp26 * fRec21[1] + fRec22[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp26 * (fSlow8 + fTemp26) + 1.0f));
			fRec21[0] = 2.0f * fTemp27 - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] + fSlow9 * fTemp26 * fTemp27) - fRec22[1];
			float fRec23 = fSlow17 * fTemp27;
			int iTemp28 = iConst25 + iRec30[1];
			iRec29[0] = ((iTemp1) ? 0 : (iConst26 + iRec29[1] + (iTemp28 >> 24)) & 1073741823);
			iRec30[0] = ((iTemp1) ? 0 : iTemp28 & 16777215);
			int iTemp29 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec29[0] >> 6)), 65535));
			float fTemp30 = ftbl1Fy_waterphoneSIG1[iTemp29];
			float fTemp31 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * std::min<float>(1.5e+04f, fSlow6 * (fSlow5 * fTemp30 + 1.0f)), 1.5676547f)));
			float fTemp32 = fRec26[1] + fSlow9 * fTemp31 * (fTemp8 - fSlow10 * (fSlow8 * fRec26[1] + fSlow10 * (fSlow9 * fTemp31 * fRec26[1] + fRec27[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp31 * (fSlow8 + fTemp31) + 1.0f));
			fRec26[0] = 2.0f * fTemp32 - fRec26[1];
			fRec27[0] = 2.0f * (fRec27[1] + fSlow9 * fTemp31 * fTemp32) - fRec27[1];
			float fRec28 = fSlow10 * fTemp32;
			output0[i0] = FAUSTFLOAT(tanhf(fSlow18 * (fRec28 + fRec23 + fRec18 + fRec13 + fRec4) * fTemp0));
			float fTemp33 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * std::min<float>(1.5e+04f, fSlow7 * (fSlow5 * (0.2836622f * fTemp5 - 0.9589243f * fTemp4) + 1.0f)), 1.5676547f)));
			float fTemp34 = 4.656613e-10f * float(iRec10);
			float fTemp35 = fRec31[1] + fSlow9 * fTemp33 * (fTemp34 - fSlow10 * (fSlow8 * fRec31[1] + fSlow10 * (fSlow9 * fTemp33 * fRec31[1] + fRec32[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp33 * (fSlow8 + fTemp33) + 1.0f));
			fRec31[0] = 2.0f * fTemp35 - fRec31[1];
			fRec32[0] = 2.0f * (fRec32[1] + fSlow9 * fTemp33 * fTemp35) - fRec32[1];
			float fRec33 = fSlow11 * fTemp35;
			float fTemp36 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * std::min<float>(1.5e+04f, fSlow12 * (1.0f - fSlow5 * (0.6536436f * fTemp12 + 0.7568025f * fTemp13))), 1.5676547f)));
			float fTemp37 = fRec34[1] + fSlow9 * fTemp36 * (fTemp34 - fSlow10 * (fSlow8 * fRec34[1] + fSlow10 * (fSlow9 * fTemp36 * fRec34[1] + fRec35[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp36 * (fSlow8 + fTemp36) + 1.0f));
			fRec34[0] = 2.0f * fTemp37 - fRec34[1];
			fRec35[0] = 2.0f * (fRec35[1] + fSlow9 * fTemp36 * fTemp37) - fRec35[1];
			float fRec36 = fSlow13 * fTemp37;
			float fTemp38 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * std::min<float>(1.5e+04f, fSlow14 * (fSlow5 * (0.14112f * fTemp19 - 0.9899925f * fTemp18) + 1.0f)), 1.5676547f)));
			float fTemp39 = fRec37[1] + fSlow9 * fTemp38 * (fTemp34 - fSlow10 * (fSlow8 * fRec37[1] + fSlow10 * (fSlow9 * fTemp38 * fRec37[1] + fRec38[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp38 * (fSlow8 + fTemp38) + 1.0f));
			fRec37[0] = 2.0f * fTemp39 - fRec37[1];
			fRec38[0] = 2.0f * (fRec38[1] + fSlow9 * fTemp38 * fTemp39) - fRec38[1];
			float fRec39 = fSlow15 * fTemp39;
			float fTemp40 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * std::min<float>(1.5e+04f, fSlow16 * (fSlow5 * (0.9092974f * fTemp24 - 0.41614684f * fTemp25) + 1.0f)), 1.5676547f)));
			float fTemp41 = fRec40[1] + fSlow9 * fTemp40 * (fTemp34 - fSlow10 * (fSlow8 * fRec40[1] + fSlow10 * (fSlow9 * fTemp40 * fRec40[1] + fRec41[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp40 * (fSlow8 + fTemp40) + 1.0f));
			fRec40[0] = 2.0f * fTemp41 - fRec40[1];
			fRec41[0] = 2.0f * (fRec41[1] + fSlow9 * fTemp40 * fTemp41) - fRec41[1];
			float fRec42 = fSlow17 * fTemp41;
			float fTemp42 = std::tan(std::max<float>(0.0f, std::min<float>(fConst6 * std::min<float>(1.5e+04f, fSlow6 * (fSlow5 * (0.5403023f * fTemp30 + 0.84147096f * ftbl0Fy_waterphoneSIG0[iTemp29]) + 1.0f)), 1.5676547f)));
			float fTemp43 = fRec43[1] + fSlow9 * fTemp42 * (fTemp34 - fSlow10 * (fSlow8 * fRec43[1] + fSlow10 * (fSlow9 * fTemp42 * fRec43[1] + fRec44[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp42 * (fSlow8 + fTemp42) + 1.0f));
			fRec43[0] = 2.0f * fTemp43 - fRec43[1];
			fRec44[0] = 2.0f * (fRec44[1] + fSlow9 * fTemp42 * fTemp43) - fRec44[1];
			float fRec45 = fSlow10 * fTemp43;
			output1[i0] = FAUSTFLOAT(tanhf(fSlow18 * (fRec45 + fRec42 + fRec39 + fRec36 + fRec33) * fTemp0));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec9[1] = iRec9[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			iRec19[1] = iRec19[0];
			iRec20[1] = iRec20[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			iRec24[1] = iRec24[0];
			iRec25[1] = iRec25[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			iRec29[1] = iRec29[0];
			iRec30[1] = iRec30[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec40[1] = fRec40[0];
			fRec41[1] = fRec41[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
		}
	}
};
dsp* makeFy_waterphone()    { return new Fy_waterphone(); }

class Fi_elec : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec1[2];
	float fConst1;
	int iRec6[2];
	float fConst2;
	float fRec7[2];
	int IOTA0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fVec1[2];
	FAUSTFLOAT fHslider3;
	float fRec5[16384];
	int iConst4;
	float fConst5;
	FAUSTFLOAT fHslider4;
	float fConst6;
	float fConst7;
	float fConst8;
	float fConst9;
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider5;
 public:
	Fi_elec() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.0003f * fConst0);
		fConst2 = std::exp(-(1111.1111f / fConst0));
		float fConst3 = 0.5f * fConst0;
		iConst4 = int(fConst3) + 1;
		fConst5 = float(iConst4);
		fConst6 = fConst3 + -2.0f;
		fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(13194.689f / fConst0, 1.5676547f)));
		fConst8 = -0.5555556f - fConst7;
		fConst9 = fConst7 * std::min<float>(3.4028235e+38f, 1.0f / (fConst7 * (fConst7 + 0.5555556f) + 1.0f));
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.1f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.8f);
		fHslider3 = FAUSTFLOAT(3.5f);
		fHslider4 = FAUSTFLOAT(0.0009f);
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
			fRec7[l4] = 0.0f;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 16384; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec3[l8] = 0.0f;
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
	virtual Fi_elec* clone() {
		return new Fi_elec();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(3.5f), FAUSTFLOAT(0.3f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0117f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Bright", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "s");
		ui_interface->addHorizontalSlider("Pickup", &fHslider4, FAUSTFLOAT(0.0009f), FAUSTFLOAT(0.0001f), FAUSTFLOAT(0.004f), FAUSTFLOAT(3.9e-06f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Damp", &fHslider0, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.02f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00148f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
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
		float fSlow4 = float(fHslider1);
		float fSlow5 = float(fHslider2);
		float fSlow6 = std::max<float>(3.0f, fSlow5 + fConst0 / fSlow4 + -3.5f);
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
		float fSlow27 = 1.0f - fSlow5;
		float fSlow28 = fSlow5 + 1.0f;
		float fSlow29 = 0.5f * std::pow(0.001f, 1.0f / (fSlow4 * float(fHslider3)));
		float fSlow30 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider4), fConst6));
		int iSlow31 = int(std::min<float>(fConst5, fSlow30));
		int iSlow32 = std::min<int>(iConst4, std::max<int>(0, iSlow31 + 1));
		float fSlow33 = std::floor(fSlow30);
		float fSlow34 = fSlow30 - fSlow33;
		int iSlow35 = std::min<int>(iConst4, std::max<int>(0, iSlow31));
		float fSlow36 = fSlow33 + (1.0f - fSlow30);
		float fSlow37 = 1.3f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec6[0] = 1103515245 * iRec6[1] + 12345;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec7[1]) ? 0.0f : fConst2);
			fRec7[0] = fTemp1 * (1.0f - fTemp2) + fRec7[1] * fTemp2;
			float fTemp3 = fSlow26 * (fSlow11 * (fSlow12 * (fSlow25 * fRec5[(IOTA0 - iSlow24) & 16383] - fSlow23 * fRec5[(IOTA0 - iSlow22) & 16383]) + fSlow21 * fRec5[(IOTA0 - iSlow20) & 16383]) - fSlow19 * fRec5[(IOTA0 - iSlow18) & 16383]) + fSlow17 * fRec5[(IOTA0 - iSlow9) & 16383];
			fVec1[0] = fTemp3;
			fRec5[IOTA0 & 16383] = fSlow29 * (fSlow28 * fTemp3 + fSlow27 * fVec1[1]) + 9.313226e-10f * fRec7[0] * float(iRec6[0]);
			float fTemp4 = fRec2[1] + fConst9 * (fRec5[IOTA0 & 16383] + fConst8 * fRec2[1] - (fSlow36 * fRec5[(IOTA0 - iSlow35) & 16383] + fSlow34 * fRec5[(IOTA0 - iSlow32) & 16383] + fRec3[1]));
			fRec2[0] = 2.0f * fTemp4 - fRec2[1];
			float fTemp5 = fRec3[1] + fConst7 * fTemp4;
			fRec3[0] = 2.0f * fTemp5 - fRec3[1];
			float fRec4 = fTemp5;
			output0[i0] = FAUSTFLOAT(fSlow37 * fRec4 * std::max<float>(0.0f, std::min<float>(fConst1 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			fRec7[1] = fRec7[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFi_elec()    { return new Fi_elec(); }

/* link with : "" */
class Fi_mute : public dsp {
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
	FAUSTFLOAT fHslider0;
	float fConst6;
	float fConst7;
	int iRec9[2];
	float fConst8;
	float fRec10[2];
	int IOTA0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fVec1[2];
	FAUSTFLOAT fHslider3;
	float fRec8[16384];
	float fRec5[2];
	float fRec6[2];
	FAUSTFLOAT fHslider4;
	float fConst9;
	float fConst10;
	float fRec2[2];
	float fConst11;
	float fRec3[2];
	FAUSTFLOAT fHslider5;
 public:
	Fi_mute() {}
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
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0003f * fConst0);
		fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(14137.167f / fConst0, 1.5676547f)));
		fConst4 = fConst3 + 1.4142135f;
		float fConst5 = std::max<float>(0.001f, std::min<float>(1.4e+02f, 0.499f * fConst0)) / fConst0;
		fConst6 = 691.1504f / (fConst0 * std::sin(6.2831855f * fConst5));
		fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		fConst8 = std::exp(-(833.3333f / fConst0));
		fConst9 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 * fConst4 + 1.0f));
		fConst10 = 2.0f * fConst9;
		fConst11 = 2.0f * fConst3;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(7.0f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.35f);
		fHslider3 = FAUSTFLOAT(0.25f);
		fHslider4 = FAUSTFLOAT(1.5f);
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
			iRec9[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec10[l4] = 0.0f;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 16384; l6 = l6 + 1) {
			fRec8[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec6[l8] = 0.0f;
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
	virtual Fi_mute* clone() {
		return new Fi_mute();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.2f), FAUSTFLOAT(0.00115f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Bright", &fHslider2, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Thump", &fHslider0, FAUSTFLOAT(7.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.015f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->addHorizontalSlider("Dirt", &fHslider4, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.02f));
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
		float fSlow3 = float(fHslider0);
		int iSlow4 = fSlow3 > 0.0f;
		float fSlow5 = fConst6 * std::pow(1e+01f, 0.05f * std::fabs(fSlow3));
		float fSlow6 = ((iSlow4) ? fConst6 : fSlow5);
		float fSlow7 = std::min<float>(3.4028235e+38f, 1.0f / (fConst7 * (fConst7 + fSlow6) + 1.0f));
		float fSlow8 = std::max<float>(std::fabs(fSlow6), 1.0f);
		float fSlow9 = float(fHslider1);
		float fSlow10 = float(fHslider2);
		float fSlow11 = std::max<float>(3.0f, fSlow10 + fConst0 / fSlow9 + -3.5f);
		float fSlow12 = fSlow11 + -1.499995f;
		int iSlow13 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow12)));
		int iSlow14 = std::min<int>(8196, std::max<int>(0, iSlow13 + 4)) + 1;
		float fSlow15 = std::floor(fSlow12);
		float fSlow16 = fSlow11 + (-3.0f - fSlow15);
		float fSlow17 = fSlow11 + (-2.0f - fSlow15);
		float fSlow18 = fSlow11 + (-1.0f - fSlow15);
		float fSlow19 = fSlow11 - fSlow15;
		float fSlow20 = fSlow19 * fSlow18;
		float fSlow21 = fSlow20 * fSlow17;
		float fSlow22 = 0.041666668f * fSlow21 * fSlow16;
		int iSlow23 = std::min<int>(8196, std::max<int>(0, iSlow13 + 3)) + 1;
		float fSlow24 = 0.16666667f * fSlow21;
		int iSlow25 = std::min<int>(8196, std::max<int>(0, iSlow13 + 2)) + 1;
		float fSlow26 = 0.25f * fSlow20;
		int iSlow27 = std::min<int>(8196, std::max<int>(0, iSlow13 + 1)) + 1;
		float fSlow28 = 0.16666667f * fSlow19;
		int iSlow29 = std::min<int>(8196, std::max<int>(0, iSlow13)) + 1;
		float fSlow30 = 0.041666668f * fSlow18;
		float fSlow31 = fSlow11 + (-4.0f - fSlow15);
		float fSlow32 = 1.0f - fSlow10;
		float fSlow33 = fSlow10 + 1.0f;
		float fSlow34 = 0.5f * std::pow(0.001f, 1.0f / (fSlow9 * float(fHslider3)));
		float fSlow35 = ((iSlow4) ? fSlow5 : fConst6);
		float fSlow36 = float(fHslider4) + 1.0f;
		float fSlow37 = float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec9[0] = 1103515245 * iRec9[1] + 12345;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec10[1]) ? 0.0f : fConst8);
			fRec10[0] = fTemp1 * (1.0f - fTemp2) + fRec10[1] * fTemp2;
			float fTemp3 = fSlow31 * (fSlow16 * (fSlow17 * (fSlow30 * fRec8[(IOTA0 - iSlow29) & 16383] - fSlow28 * fRec8[(IOTA0 - iSlow27) & 16383]) + fSlow26 * fRec8[(IOTA0 - iSlow25) & 16383]) - fSlow24 * fRec8[(IOTA0 - iSlow23) & 16383]) + fSlow22 * fRec8[(IOTA0 - iSlow14) & 16383];
			fVec1[0] = fTemp3;
			fRec8[IOTA0 & 16383] = fSlow34 * (fSlow33 * fTemp3 + fSlow32 * fVec1[1]) + 1.1175871e-09f * fRec10[0] * float(iRec9[0]);
			float fTemp4 = fRec8[IOTA0 & 16383] - (fSlow6 * fRec5[1] + (fConst7 * fSlow8 * fRec5[1] + fRec6[1]) / fSlow8) / fSlow8;
			float fTemp5 = fRec5[1] + fConst7 * fSlow8 * fTemp4 * fSlow7;
			fRec5[0] = 2.0f * fTemp5 - fRec5[1];
			float fTemp6 = fRec6[1] + fConst7 * fSlow8 * fTemp5;
			fRec6[0] = 2.0f * fTemp6 - fRec6[1];
			float fRec7 = fTemp4 * fSlow7 + (fTemp5 * fSlow35 + fTemp6 / fSlow8) / fSlow8;
			float fTemp7 = tanhf(fSlow36 * fRec7);
			float fTemp8 = fTemp7 - (fConst4 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fConst10 * fTemp8;
			float fTemp9 = fRec2[1] + fConst9 * fTemp8;
			fRec3[0] = fRec3[1] + fConst11 * fTemp9;
			float fRec4 = fRec3[1] + fConst3 * fTemp9;
			output0[i0] = FAUSTFLOAT(fSlow37 * fRec4 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec9[1] = iRec9[0];
			fRec10[1] = fRec10[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFi_mute()    { return new Fi_mute(); }

class Fi_twelve : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec1[2];
	float fConst2;
	int iRec5[2];
	float fConst3;
	float fRec6[2];
	int IOTA0;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fVec1[2];
	FAUSTFLOAT fHslider2;
	float fRec4[16384];
	float fConst4;
	float fRec8[2];
	float fConst5;
	float fVec2[2];
	float fRec7[8192];
	FAUSTFLOAT fHslider3;
	float fConst6;
	float fRec10[2];
	float fVec3[2];
	float fRec9[16384];
	float fConst8;
	float fConst9;
	float fRec2[2];
	FAUSTFLOAT fHslider4;
 public:
	Fi_twelve() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.25f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0003f * fConst0);
		fConst3 = std::exp(-(1.25e+03f / fConst0));
		fConst4 = std::exp(-(1666.6666f / fConst0));
		fConst5 = 0.499002f * fConst0;
		fConst6 = std::exp(-(1111.1111f / fConst0));
		float fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst8 = std::min<float>(3.4028235e+38f, 1.0f / (fConst7 + 1.0f));
		fConst9 = 2.0f * fConst7 * fConst8;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.0025f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(4.0f);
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
			iRec5[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 16384; l6 = l6 + 1) {
			fRec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec8[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 8192; l9 = l9 + 1) {
			fRec7[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec10[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec3[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 16384; l12 = l12 + 1) {
			fRec9[l12] = 0.0f;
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
	virtual Fi_twelve* clone() {
		return new Fi_twelve();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0117f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Octave string", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Spread", &fHslider0, FAUSTFLOAT(0.0025f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.01f), FAUSTFLOAT(1e-05f));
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
		float fSlow5 = std::max<float>(3.0f, fConst0 / (fSlow4 * fSlow3) + -2.62f);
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
		float fSlow28 = std::max<float>(3.0f, fConst5 / fSlow4 + -2.55f);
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
		float fSlow49 = std::pow(0.001f, 0.6237525f / fSlow26);
		float fSlow50 = float(fHslider3);
		float fSlow51 = std::max<float>(3.0f, fConst0 / fSlow4 + -2.6f);
		float fSlow52 = fSlow51 + -1.499995f;
		int iSlow53 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow52)));
		int iSlow54 = std::min<int>(8196, std::max<int>(0, iSlow53 + 4)) + 1;
		float fSlow55 = std::floor(fSlow52);
		float fSlow56 = fSlow51 + (-3.0f - fSlow55);
		float fSlow57 = fSlow51 + (-2.0f - fSlow55);
		float fSlow58 = fSlow51 + (-1.0f - fSlow55);
		float fSlow59 = fSlow51 - fSlow55;
		float fSlow60 = fSlow59 * fSlow58;
		float fSlow61 = fSlow60 * fSlow57;
		float fSlow62 = 0.041666668f * fSlow61 * fSlow56;
		int iSlow63 = std::min<int>(8196, std::max<int>(0, iSlow53 + 3)) + 1;
		float fSlow64 = 0.16666667f * fSlow61;
		int iSlow65 = std::min<int>(8196, std::max<int>(0, iSlow53 + 2)) + 1;
		float fSlow66 = 0.25f * fSlow60;
		int iSlow67 = std::min<int>(8196, std::max<int>(0, iSlow53 + 1)) + 1;
		float fSlow68 = 0.16666667f * fSlow59;
		int iSlow69 = std::min<int>(8196, std::max<int>(0, iSlow53)) + 1;
		float fSlow70 = 0.041666668f * fSlow58;
		float fSlow71 = fSlow51 + (-4.0f - fSlow55);
		float fSlow72 = std::pow(0.001f, 1.0f / fSlow26);
		float fSlow73 = 0.9f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp0 = float(iRec5[0]);
			float fTemp1 = fSlow0 - fVec0[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec6[1]) ? 0.0f : fConst3);
			fRec6[0] = fTemp2 * (1.0f - fTemp3) + fRec6[1] * fTemp3;
			float fTemp4 = fSlow25 * (fSlow10 * (fSlow11 * (fSlow24 * fRec4[(IOTA0 - iSlow23) & 16383] - fSlow22 * fRec4[(IOTA0 - iSlow21) & 16383]) + fSlow20 * fRec4[(IOTA0 - iSlow19) & 16383]) - fSlow18 * fRec4[(IOTA0 - iSlow17) & 16383]) + fSlow16 * fRec4[(IOTA0 - iSlow8) & 16383];
			fVec1[0] = fTemp4;
			fRec4[IOTA0 & 16383] = fSlow27 * (0.94f * fTemp4 + 0.06f * fVec1[1]) + 4.656613e-10f * fRec6[0] * fTemp0;
			float fTemp5 = ((fTemp2 > fRec8[1]) ? 0.0f : fConst4);
			fRec8[0] = fTemp2 * (1.0f - fTemp5) + fRec8[1] * fTemp5;
			float fTemp6 = fSlow48 * (fSlow33 * (fSlow34 * (fSlow47 * fRec7[(IOTA0 - iSlow46) & 8191] - fSlow45 * fRec7[(IOTA0 - iSlow44) & 8191]) + fSlow43 * fRec7[(IOTA0 - iSlow42) & 8191]) - fSlow41 * fRec7[(IOTA0 - iSlow40) & 8191]) + fSlow39 * fRec7[(IOTA0 - iSlow31) & 8191];
			fVec2[0] = fTemp6;
			fRec7[IOTA0 & 8191] = fSlow49 * (0.975f * fTemp6 + 0.025f * fVec2[1]) + 7.4505807e-10f * fRec8[0] * fTemp0;
			float fTemp7 = ((fTemp2 > fRec10[1]) ? 0.0f : fConst6);
			fRec10[0] = fTemp2 * (1.0f - fTemp7) + fRec10[1] * fTemp7;
			float fTemp8 = fSlow71 * (fSlow56 * (fSlow57 * (fSlow70 * fRec9[(IOTA0 - iSlow69) & 16383] - fSlow68 * fRec9[(IOTA0 - iSlow67) & 16383]) + fSlow66 * fRec9[(IOTA0 - iSlow65) & 16383]) - fSlow64 * fRec9[(IOTA0 - iSlow63) & 16383]) + fSlow62 * fRec9[(IOTA0 - iSlow54) & 16383];
			fVec3[0] = fTemp8;
			fRec9[IOTA0 & 16383] = fSlow72 * (0.95f * fTemp8 + 0.05f * fVec3[1]) + 7.4505807e-10f * fRec10[0] * fTemp0;
			float fTemp9 = fRec9[IOTA0 & 16383] + fSlow50 * fRec7[IOTA0 & 8191] + 0.6f * fRec4[IOTA0 & 16383] - fRec2[1];
			fRec2[0] = fRec2[1] + fConst9 * fTemp9;
			float fRec3 = fConst8 * fTemp9;
			output0[i0] = FAUSTFLOAT(fSlow73 * fRec3 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			fRec6[1] = fRec6[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec8[1] = fRec8[0];
			fVec2[1] = fVec2[0];
			fRec10[1] = fRec10[0];
			fVec3[1] = fVec3[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFi_twelve()    { return new Fi_twelve(); }

class Fi_steelstr : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec1[2];
	float fConst2;
	int iRec5[2];
	float fConst3;
	float fRec6[2];
	int IOTA0;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fVec1[2];
	FAUSTFLOAT fHslider2;
	float fRec4[16384];
	float fConst5;
	float fConst6;
	float fRec2[2];
	FAUSTFLOAT fHslider3;
	float fConst7;
	float fConst8;
	float fConst9;
	float fRec7[2];
	float fRec8[2];
	float fConst10;
	float fConst11;
	float fConst12;
	float fRec10[2];
	float fRec11[2];
	float fConst13;
	float fConst14;
	float fConst15;
	float fRec13[2];
	float fRec14[2];
	float fConst16;
	float fConst17;
	float fConst18;
	float fRec16[2];
	float fRec17[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
 public:
	Fi_steelstr() {}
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
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0003f * fConst0);
		fConst3 = std::exp(-(909.0909f / fConst0));
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(12566.371f / fConst0, 1.5676547f)));
		fConst5 = std::min<float>(3.4028235e+38f, 1.0f / (fConst4 + 1.0f));
		fConst6 = 2.0f * fConst4 * fConst5;
		fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(1633.6282f / fConst0, 1.5676547f)));
		fConst8 = -0.14285715f - fConst7;
		fConst9 = fConst7 * std::min<float>(3.4028235e+38f, 1.0f / (fConst7 * (fConst7 + 0.14285715f) + 1.0f));
		fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(1162.3893f / fConst0, 1.5676547f)));
		fConst11 = -0.14285715f - fConst10;
		fConst12 = fConst10 * std::min<float>(3.4028235e+38f, 1.0f / (fConst10 * (fConst10 + 0.14285715f) + 1.0f));
		fConst13 = std::tan(std::max<float>(0.0f, std::min<float>(615.75214f / fConst0, 1.5676547f)));
		fConst14 = -0.14285715f - fConst13;
		fConst15 = fConst13 * std::min<float>(3.4028235e+38f, 1.0f / (fConst13 * (fConst13 + 0.14285715f) + 1.0f));
		fConst16 = std::tan(std::max<float>(0.0f, std::min<float>(307.87607f / fConst0, 1.5676547f)));
		fConst17 = -0.14285715f - fConst16;
		fConst18 = fConst16 * std::min<float>(3.4028235e+38f, 1.0f / (fConst16 * (fConst16 + 0.14285715f) + 1.0f));
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.75f);
		fHslider2 = FAUSTFLOAT(3.0f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(1.0f);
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
			iRec5[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 16384; l6 = l6 + 1) {
			fRec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec7[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec8[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec10[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec11[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec13[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec14[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec16[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec17[l15] = 0.0f;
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
	virtual Fi_steelstr* clone() {
		return new Fi_steelstr();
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
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Bright", &fHslider1, FAUSTFLOAT(0.75f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Box", &fHslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Air", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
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
		float fSlow30 = float(fHslider4);
		float fSlow31 = 1.1f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec6[1]) ? 0.0f : fConst3);
			fRec6[0] = fTemp1 * (1.0f - fTemp2) + fRec6[1] * fTemp2;
			float fTemp3 = fSlow25 * (fSlow10 * (fSlow11 * (fSlow24 * fRec4[(IOTA0 - iSlow23) & 16383] - fSlow22 * fRec4[(IOTA0 - iSlow21) & 16383]) + fSlow20 * fRec4[(IOTA0 - iSlow19) & 16383]) - fSlow18 * fRec4[(IOTA0 - iSlow17) & 16383]) + fSlow16 * fRec4[(IOTA0 - iSlow8) & 16383];
			fVec1[0] = fTemp3;
			fRec4[IOTA0 & 16383] = fSlow28 * (fSlow27 * fTemp3 + fSlow26 * fVec1[1]) + 8.381903e-10f * fRec6[0] * float(iRec5[0]);
			float fTemp4 = fRec4[IOTA0 & 16383];
			float fTemp5 = fTemp4 - fRec2[1];
			fRec2[0] = fRec2[1] + fConst6 * fTemp5;
			float fRec3 = fConst5 * fTemp5;
			float fTemp6 = fRec7[1] + fConst9 * (fTemp4 + fConst8 * fRec7[1] - fRec8[1]);
			fRec7[0] = 2.0f * fTemp6 - fRec7[1];
			fRec8[0] = 2.0f * (fRec8[1] + fConst7 * fTemp6) - fRec8[1];
			float fRec9 = 0.15f * fTemp6;
			float fTemp7 = fRec10[1] + fConst12 * (fTemp4 + fConst11 * fRec10[1] - fRec11[1]);
			fRec10[0] = 2.0f * fTemp7 - fRec10[1];
			fRec11[0] = 2.0f * (fRec11[1] + fConst10 * fTemp7) - fRec11[1];
			float fRec12 = 0.2f * fTemp7;
			float fTemp8 = fRec13[1] + fConst15 * (fTemp4 + fConst14 * fRec13[1] - fRec14[1]);
			fRec13[0] = 2.0f * fTemp8 - fRec13[1];
			fRec14[0] = 2.0f * (fRec14[1] + fConst13 * fTemp8) - fRec14[1];
			float fRec15 = 0.4f * fTemp8;
			float fTemp9 = fRec16[1] + fConst18 * (fTemp4 + fConst17 * fRec16[1] - fRec17[1]);
			fRec16[0] = 2.0f * fTemp9 - fRec16[1];
			fRec17[0] = 2.0f * (fRec17[1] + fConst16 * fTemp9) - fRec17[1];
			float fRec18 = 0.5f * fTemp9;
			output0[i0] = FAUSTFLOAT(fSlow31 * (fTemp4 + fSlow30 * (fRec18 + fRec15 + fRec12 + fRec9) + fSlow29 * fRec3) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			fRec6[1] = fRec6[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
		}
	}
};
dsp* makeFi_steelstr()    { return new Fi_steelstr(); }

/* link with : "" */
class Fi_slideSIG0 {
  private:
	int iVec2[2];
	int iRec5[2];
  public:
	int getNumInputsFi_slideSIG0() {
		return 0;
	}
	int getNumOutputsFi_slideSIG0() {
		return 1;
	}
	void instanceInitFi_slideSIG0(int sample_rate) {
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iVec2[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec5[l7] = 0;
		}
	}
	void fillFi_slideSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec5[0] = (iVec2[1] + iRec5[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec2[1] = iVec2[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fi_slideSIG0* newFi_slideSIG0() { return (Fi_slideSIG0*)new Fi_slideSIG0(); }
static void deleteFi_slideSIG0(Fi_slideSIG0* dsp) { delete dsp; }
static float ftbl0Fi_slideSIG0[65536];
class Fi_slide : public dsp {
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
	int iRec3[2];
	float fConst3;
	float fRec4[2];
	float fConst4;
	float fConst5;
	int iConst9;
	int iConst10;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fVec3[2];
	FAUSTFLOAT fHslider2;
	float fConst11;
	float fRec8[2];
	FAUSTFLOAT fHslider3;
	int IOTA0;
	float fVec4[2];
	float fRec2[16384];
	int iConst16;
	float fConst18;
	int iConst19;
	float fConst20;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
 public:
	Fi_slide() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fi_slideSIG0* sig0 = newFi_slideSIG0();
		sig0->instanceInitFi_slideSIG0(sample_rate);
		sig0->fillFi_slideSIG0(65536, ftbl0Fi_slideSIG0);
		deleteFi_slideSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
		fConst3 = std::exp(-(5e+02f / fConst0));
		fConst4 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst5 = 1.0f / std::max<float>(1.0f, 0.4f * fConst0);
		float fConst6 = 5.8f / fConst0;
		float fConst7 = 1.0737418e+09f * (fConst6 - std::rint(fConst6));
		float fConst8 = std::floor(fConst7);
		iConst9 = int(16777216.0f * (fConst7 - fConst8));
		iConst10 = int(fConst8);
		fConst11 = 1.0f / fConst0;
		float fConst12 = 0.5f * fConst0;
		int iConst13 = int(fConst12) + 1;
		float fConst14 = std::max<float>(0.0f, std::min<float>(0.0011f * fConst0, fConst12 + -2.0f));
		int iConst15 = int(std::min<float>(float(iConst13), fConst14));
		iConst16 = std::min<int>(iConst13, std::max<int>(0, iConst15 + 1));
		float fConst17 = std::floor(fConst14);
		fConst18 = fConst14 - fConst17;
		iConst19 = std::min<int>(iConst13, std::max<int>(0, iConst15));
		fConst20 = fConst17 + (1.0f - fConst14);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.007f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.07f);
		fHslider3 = FAUSTFLOAT(5.0f);
		fHslider4 = FAUSTFLOAT(2.0f);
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
			fRec4[l5] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec6[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec7[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec8[l11] = 0.0f;
		}
		IOTA0 = 0;
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec4[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 16384; l13 = l13 + 1) {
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
	virtual Fi_slide* clone() {
		return new Fi_slide();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Glide", &fHslider2, FAUSTFLOAT(0.07f), FAUSTFLOAT(0.002f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.000598f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Shake", &fHslider0, FAUSTFLOAT(0.007f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.03f), FAUSTFLOAT(3e-05f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.4f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0116f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->addHorizontalSlider("Dirt", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(25.0f), FAUSTFLOAT(0.025f));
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
		float fSlow3 = float(fHslider0);
		float fSlow4 = float(fHslider1);
		float fSlow5 = float(fHslider2);
		int iSlow6 = std::fabs(fSlow5) < 1.1920929e-07f;
		float fSlow7 = ((iSlow6) ? 0.0f : std::exp(-(fConst11 / ((iSlow6) ? 1.0f : fSlow5))));
		float fSlow8 = 1.0f / float(fHslider3);
		float fSlow9 = float(fHslider4) + 1.0f;
		float fSlow10 = 0.9f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = float(iRec0[0]);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			iRec3[0] = 1103515245 * iRec3[1] + 12345;
			float fTemp1 = fSlow0 - fVec1[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec4[1]) ? 0.0f : fConst3);
			fRec4[0] = fTemp2 * (1.0f - fTemp3) + fRec4[1] * fTemp3;
			int iTemp4 = 1 - iVec0[1];
			int iTemp5 = iConst9 + iRec7[1];
			iRec6[0] = ((iTemp4) ? 0 : (iConst10 + iRec6[1] + (iTemp5 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp4) ? 0 : iTemp5 & 16777215);
			fVec3[0] = fSlow4;
			fRec8[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec3[1] - fSlow4) + fRec8[1]);
			float fTemp6 = (fSlow4 + fRec8[0]) * (fSlow3 * ftbl0Fi_slideSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))] * std::max<float>(0.0f, std::min<float>(fConst5 * fRec1[0], 1.0f) - fConst4 * fTemp0) + 1.0f);
			float fTemp7 = std::max<float>(3.0f, fConst0 / fTemp6 + -2.75f);
			float fTemp8 = fTemp7 + -1.499995f;
			int iTemp9 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fTemp8)));
			float fTemp10 = std::floor(fTemp8);
			float fTemp11 = fTemp7 + (-3.0f - fTemp10);
			float fTemp12 = fTemp7 + (-2.0f - fTemp10);
			float fTemp13 = fTemp7 + (-1.0f - fTemp10);
			float fTemp14 = fTemp7 - fTemp10;
			float fTemp15 = fTemp14 * fTemp13;
			float fTemp16 = fTemp15 * fTemp12;
			float fTemp17 = (fTemp7 + (-4.0f - fTemp10)) * (fTemp11 * (fTemp12 * (0.041666668f * fRec2[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp9)) + 1)) & 16383] * fTemp13 - 0.16666667f * fTemp14 * fRec2[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp9 + 1)) + 1)) & 16383]) + 0.25f * fTemp15 * fRec2[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp9 + 2)) + 1)) & 16383]) - 0.16666667f * fTemp16 * fRec2[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp9 + 3)) + 1)) & 16383]) + 0.041666668f * fTemp16 * fTemp11 * fRec2[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp9 + 4)) + 1)) & 16383];
			fVec4[0] = fTemp17;
			fRec2[IOTA0 & 16383] = (0.875f * fTemp17 + 0.125f * fVec4[1]) * std::pow(0.001f, fSlow8 / fTemp6) + 6.9849193e-10f * fRec4[0] * float(iRec3[0]);
			output0[i0] = FAUSTFLOAT(fSlow10 * tanhf(fSlow9 * (fRec2[IOTA0 & 16383] - (fConst20 * fRec2[(IOTA0 - iConst19) & 16383] + fConst18 * fRec2[(IOTA0 - iConst16) & 16383]))) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * fTemp0)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			fRec4[1] = fRec4[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fVec3[1] = fVec3[0];
			fRec8[1] = fRec8[0];
			IOTA0 = IOTA0 + 1;
			fVec4[1] = fVec4[0];
		}
	}
};
dsp* makeFi_slide()    { return new Fi_slide(); }

/* link with : "" */
class Fi_ebowSIG0 {
  private:
	int iVec2[2];
	int iRec4[2];
  public:
	int getNumInputsFi_ebowSIG0() {
		return 0;
	}
	int getNumOutputsFi_ebowSIG0() {
		return 1;
	}
	void instanceInitFi_ebowSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec4[l5] = 0;
		}
	}
	void fillFi_ebowSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec4[0] = (iVec2[1] + iRec4[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec4[0]));
			iVec2[1] = iVec2[0];
			iRec4[1] = iRec4[0];
		}
	}
};
static Fi_ebowSIG0* newFi_ebowSIG0() { return (Fi_ebowSIG0*)new Fi_ebowSIG0(); }
static void deleteFi_ebowSIG0(Fi_ebowSIG0* dsp) { delete dsp; }
static float ftbl0Fi_ebowSIG0[65536];
class Fi_ebow : public dsp {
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
	FAUSTFLOAT fHslider2;
	float fConst3;
	int iRec5[2];
	int iRec6[2];
	FAUSTFLOAT fHslider3;
	int iRec7[2];
	int IOTA0;
	float fConst5;
	float fConst6;
	float fRec8[2];
	float fRec3[16384];
	float fConst7;
	float fRec2[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
 public:
	Fi_ebow() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fi_ebowSIG0* sig0 = newFi_ebowSIG0();
		sig0->instanceInitFi_ebowSIG0(sample_rate);
		sig0->fillFi_ebowSIG0(65536, ftbl0Fi_ebowSIG0);
		deleteFi_ebowSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.02f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.3f * fConst0);
		fConst3 = 1.0f / fConst0;
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(18849.557f / fConst0, 1.5676547f)));
		fConst5 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 + 1.0f));
		fConst6 = 2.0f * fConst5;
		fConst7 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(1.0f);
		fHslider4 = FAUSTFLOAT(2.0f);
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
			iRec5[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec6[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec7[l8] = 0;
		}
		IOTA0 = 0;
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec8[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 16384; l10 = l10 + 1) {
			fRec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec2[l11] = 0.0f;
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
	virtual Fi_ebow* clone() {
		return new Fi_ebow();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Drive", &fHslider3, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0038f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Swell", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.03f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00397f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Dirt", &fHslider4, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.02f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.05f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00495f));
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
		float fSlow6 = fConst3 * fSlow5;
		float fSlow7 = 1.0737418e+09f * (fSlow6 - std::rint(fSlow6));
		float fSlow8 = std::floor(fSlow7);
		int iSlow9 = int(16777216.0f * (fSlow7 - fSlow8));
		int iSlow10 = int(fSlow8);
		float fSlow11 = 0.02f * float(fHslider3);
		float fSlow12 = fConst0 / fSlow5;
		float fSlow13 = fSlow12 + -2.999995f;
		int iSlow14 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow13)));
		int iSlow15 = std::min<int>(8196, std::max<int>(0, iSlow14 + 4)) + 1;
		float fSlow16 = std::floor(fSlow13);
		float fSlow17 = fSlow12 + (-4.5f - fSlow16);
		float fSlow18 = fSlow12 + (-3.5f - fSlow16);
		float fSlow19 = fSlow12 + (-2.5f - fSlow16);
		float fSlow20 = fSlow12 + (-1.5f - fSlow16);
		float fSlow21 = fSlow20 * fSlow19;
		float fSlow22 = fSlow21 * fSlow18;
		float fSlow23 = 0.041666668f * fSlow22 * fSlow17;
		int iSlow24 = std::min<int>(8196, std::max<int>(0, iSlow14 + 3)) + 1;
		float fSlow25 = 0.16666667f * fSlow22;
		int iSlow26 = std::min<int>(8196, std::max<int>(0, iSlow14 + 2)) + 1;
		float fSlow27 = 0.25f * fSlow21;
		int iSlow28 = std::min<int>(8196, std::max<int>(0, iSlow14 + 1)) + 1;
		float fSlow29 = 0.16666667f * fSlow20;
		int iSlow30 = std::min<int>(8196, std::max<int>(0, iSlow14)) + 1;
		float fSlow31 = 0.041666668f * fSlow19;
		float fSlow32 = fSlow12 + (-5.5f - fSlow16);
		float fSlow33 = float(fHslider4) + 1.0f;
		float fSlow34 = 0.8f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = float(iRec0[0]);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow9 + iRec6[1];
			iRec5[0] = ((iTemp1) ? 0 : (iSlow10 + iRec5[1] + (iTemp2 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			iRec7[0] = 1103515245 * iRec7[1] + 12345;
			float fTemp3 = fSlow32 * (fSlow17 * (fSlow18 * (fSlow31 * fRec3[(IOTA0 - iSlow30) & 16383] - fSlow29 * fRec3[(IOTA0 - iSlow28) & 16383]) + fSlow27 * fRec3[(IOTA0 - iSlow26) & 16383]) - fSlow25 * fRec3[(IOTA0 - iSlow24) & 16383]) + fSlow23 * fRec3[(IOTA0 - iSlow15) & 16383] - fRec8[1];
			fRec8[0] = fRec8[1] + fConst6 * fTemp3;
			float fRec9 = fRec8[1] + fConst5 * fTemp3;
			fRec3[IOTA0 & 16383] = 0.985f * tanhf(fRec9) + (1.8626452e-12f * float(iRec7[0]) + fSlow11 * ftbl0Fi_ebowSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec5[0] >> 6)), 65535))]) * std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], 1.0f) - fConst2 * fTemp0);
			fRec2[0] = fRec3[IOTA0 & 16383] + fConst7 * fRec2[1] - fRec3[(IOTA0 - 1) & 16383];
			output0[i0] = FAUSTFLOAT(fSlow34 * tanhf(fSlow33 * fRec2[0]) * std::max<float>(0.0f, std::min<float>(fConst1 * fRec1[0], 1.0f) * (1.0f - fSlow2 * fTemp0)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			IOTA0 = IOTA0 + 1;
			fRec8[1] = fRec8[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFi_ebow()    { return new Fi_ebow(); }

/* link with : "" */
class Fi_fback : public dsp {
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
	int iRec7[2];
	float fConst5;
	float fRec8[2];
	float fConst6;
	float fConst7;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst8;
	int IOTA0;
	float fConst9;
	float fConst10;
	float fRec12[2];
	FAUSTFLOAT fHslider2;
	float fRec9[2];
	float fRec10[2];
	FAUSTFLOAT fHslider3;
	float fRec6[16384];
	float fConst11;
	float fRec5[2];
	float fConst12;
	float fConst13;
	float fRec2[2];
	float fConst14;
	float fRec3[2];
	FAUSTFLOAT fHslider4;
 public:
	Fi_fback() {}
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
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
		fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(15707.963f / fConst0, 1.5676547f)));
		fConst4 = fConst3 + 1.4142135f;
		fConst5 = std::exp(-(1e+03f / fConst0));
		fConst6 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst7 = 1.0f / std::max<float>(1.0f, 0.8f * fConst0);
		fConst8 = 3.1415927f / fConst0;
		fConst9 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 + 1.0f));
		fConst10 = 2.0f * fConst9;
		fConst11 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst12 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 * fConst4 + 1.0f));
		fConst13 = 2.0f * fConst12;
		fConst14 = 2.0f * fConst3;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(3.0f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(5.0f);
		fHslider3 = FAUSTFLOAT(0.06f);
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
			iRec7[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec8[l4] = 0.0f;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec12[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec9[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec10[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 16384; l8 = l8 + 1) {
			fRec6[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec5[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec2[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec3[l11] = 0.0f;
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
	virtual Fi_fback* clone() {
		return new Fi_fback();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Harmonic", &fHslider0, FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Howl", &fHslider3, FAUSTFLOAT(0.06f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0002f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(5.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0115f));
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
		float fSlow3 = float(fHslider1);
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst8 * std::min<float>(9e+03f, fSlow3 * float(fHslider0)), 1.5676547f)));
		float fSlow5 = -0.033333335f - fSlow4;
		float fSlow6 = fConst0 / fSlow3;
		float fSlow7 = fSlow6 + -3.499995f;
		int iSlow8 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow7)));
		int iSlow9 = std::min<int>(8196, std::max<int>(0, iSlow8 + 4)) + 1;
		float fSlow10 = std::floor(fSlow7);
		float fSlow11 = fSlow6 + (-5.0f - fSlow10);
		float fSlow12 = fSlow6 + (-4.0f - fSlow10);
		float fSlow13 = fSlow6 + (-3.0f - fSlow10);
		float fSlow14 = fSlow6 + (-2.0f - fSlow10);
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
		float fSlow26 = fSlow6 + (-6.0f - fSlow10);
		float fSlow27 = std::pow(0.001f, 1.0f / (fSlow3 * float(fHslider2)));
		float fSlow28 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 * (fSlow4 + 0.033333335f) + 1.0f));
		float fSlow29 = float(fHslider3);
		float fSlow30 = 0.7f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = float(iRec0[0]);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec7[0] = 1103515245 * iRec7[1] + 12345;
			float fTemp1 = fSlow0 - fVec0[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec8[1]) ? 0.0f : fConst5);
			fRec8[0] = fTemp2 * (1.0f - fTemp3) + fRec8[1] * fTemp3;
			float fTemp4 = fSlow26 * (fSlow11 * (fSlow12 * (fSlow25 * fRec6[(IOTA0 - iSlow24) & 16383] - fSlow23 * fRec6[(IOTA0 - iSlow22) & 16383]) + fSlow21 * fRec6[(IOTA0 - iSlow20) & 16383]) - fSlow19 * fRec6[(IOTA0 - iSlow18) & 16383]) + fSlow17 * fRec6[(IOTA0 - iSlow9) & 16383] - fRec12[1];
			fRec12[0] = fRec12[1] + fConst10 * fTemp4;
			float fRec13 = fRec12[1] + fConst9 * fTemp4;
			float fTemp5 = tanhf(fSlow27 * fRec13);
			float fTemp6 = fRec9[1] + fSlow28 * (tanhf(6.0f * fTemp5) + fSlow5 * fRec9[1] - fRec10[1]);
			fRec9[0] = 2.0f * fTemp6 - fRec9[1];
			fRec10[0] = 2.0f * (fRec10[1] + fSlow4 * fTemp6) - fRec10[1];
			float fRec11 = fTemp6;
			fRec6[IOTA0 & 16383] = fTemp5 + fSlow29 * fRec11 * std::max<float>(0.0f, std::min<float>(fConst7 * fRec1[0], 1.0f) - fConst6 * fTemp0) + 6.9849193e-10f * fRec8[0] * float(iRec7[0]);
			fRec5[0] = fRec6[IOTA0 & 16383] + fConst11 * fRec5[1] - fRec6[(IOTA0 - 1) & 16383];
			float fTemp7 = tanhf(5.0f * fRec5[0]);
			float fTemp8 = fTemp7 - (fConst4 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fConst13 * fTemp8;
			float fTemp9 = fRec2[1] + fConst12 * fTemp8;
			fRec3[0] = fRec3[1] + fConst14 * fTemp9;
			float fRec4 = fRec3[1] + fConst3 * fTemp9;
			output0[i0] = FAUSTFLOAT(fSlow30 * fRec4 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * fTemp0)));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec7[1] = iRec7[0];
			fRec8[1] = fRec8[0];
			IOTA0 = IOTA0 + 1;
			fRec12[1] = fRec12[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFi_fback()    { return new Fi_fback(); }

class Fi_reso : public dsp {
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
	float fVec1[2];
	FAUSTFLOAT fHslider1;
	float fRec7[16384];
	float fConst6;
	float fRec4[2];
	float fRec5[2];
	float fConst7;
	float fConst8;
	float fConst9;
	float fRec10[2];
	float fRec11[2];
	float fConst10;
	float fConst11;
	float fConst12;
	float fRec13[2];
	float fRec14[2];
	float fConst13;
	float fConst14;
	float fConst15;
	float fRec16[2];
	float fRec17[2];
	FAUSTFLOAT fHslider2;
	float fConst17;
	float fConst18;
	float fRec2[2];
	FAUSTFLOAT fHslider3;
 public:
	Fi_reso() {}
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
		fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(9110.619f / fConst0, 1.5676547f)));
		fConst4 = -0.11111111f - fConst3;
		fConst5 = std::exp(-(1.25e+03f / fConst0));
		fConst6 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 * (fConst3 + 0.11111111f) + 1.0f));
		fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(5183.628f / fConst0, 1.5676547f)));
		fConst8 = -0.11111111f - fConst7;
		fConst9 = fConst7 * std::min<float>(3.4028235e+38f, 1.0f / (fConst7 * (fConst7 + 0.11111111f) + 1.0f));
		fConst10 = std::tan(std::max<float>(0.0f, std::min<float>(2576.106f / fConst0, 1.5676547f)));
		fConst11 = -0.11111111f - fConst10;
		fConst12 = fConst10 * std::min<float>(3.4028235e+38f, 1.0f / (fConst10 * (fConst10 + 0.11111111f) + 1.0f));
		fConst13 = std::tan(std::max<float>(0.0f, std::min<float>(1068.1415f / fConst0, 1.5676547f)));
		fConst14 = -0.11111111f - fConst13;
		fConst15 = fConst13 * std::min<float>(3.4028235e+38f, 1.0f / (fConst13 * (fConst13 + 0.11111111f) + 1.0f));
		float fConst16 = std::tan(std::max<float>(0.0f, std::min<float>(408.40704f / fConst0, 1.5676547f)));
		fConst17 = std::min<float>(3.4028235e+38f, 1.0f / (fConst16 + 1.0f));
		fConst18 = 2.0f * fConst16 * fConst17;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(1.8f);
		fHslider2 = FAUSTFLOAT(1.2f);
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
			fRec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec5[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec10[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec11[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec13[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec14[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec16[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec17[l14] = 0.0f;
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
	virtual Fi_reso* clone() {
		return new Fi_reso();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(1.8f), FAUSTFLOAT(0.2f), FAUSTFLOAT(7.0f), FAUSTFLOAT(0.0068f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Cone", &fHslider2, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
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
		float fSlow4 = std::max<float>(3.0f, fConst0 / fSlow3 + -2.58f);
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
		float fSlow27 = 1.3f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec8[0] = 1103515245 * iRec8[1] + 12345;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec9[1]) ? 0.0f : fConst5);
			fRec9[0] = fTemp1 * (1.0f - fTemp2) + fRec9[1] * fTemp2;
			float fTemp3 = fSlow24 * (fSlow9 * (fSlow10 * (fSlow23 * fRec7[(IOTA0 - iSlow22) & 16383] - fSlow21 * fRec7[(IOTA0 - iSlow20) & 16383]) + fSlow19 * fRec7[(IOTA0 - iSlow18) & 16383]) - fSlow17 * fRec7[(IOTA0 - iSlow16) & 16383]) + fSlow15 * fRec7[(IOTA0 - iSlow7) & 16383];
			fVec1[0] = fTemp3;
			fRec7[IOTA0 & 16383] = fSlow25 * (0.96f * fTemp3 + 0.04f * fVec1[1]) + 9.313226e-10f * fRec9[0] * float(iRec8[0]);
			float fTemp4 = fRec7[IOTA0 & 16383];
			float fTemp5 = fRec4[1] + fConst6 * (fTemp4 + fConst4 * fRec4[1] - fRec5[1]);
			fRec4[0] = 2.0f * fTemp5 - fRec4[1];
			fRec5[0] = 2.0f * (fRec5[1] + fConst3 * fTemp5) - fRec5[1];
			float fRec6 = 0.5f * fTemp5;
			float fTemp6 = fRec10[1] + fConst9 * (fTemp4 + fConst8 * fRec10[1] - fRec11[1]);
			fRec10[0] = 2.0f * fTemp6 - fRec10[1];
			fRec11[0] = 2.0f * (fRec11[1] + fConst7 * fTemp6) - fRec11[1];
			float fRec12 = 0.5f * fTemp6;
			float fTemp7 = fRec13[1] + fConst12 * (fTemp4 + fConst11 * fRec13[1] - fRec14[1]);
			fRec13[0] = 2.0f * fTemp7 - fRec13[1];
			fRec14[0] = 2.0f * (fRec14[1] + fConst10 * fTemp7) - fRec14[1];
			float fRec15 = 0.5f * fTemp7;
			float fTemp8 = fRec16[1] + fConst15 * (fTemp4 + fConst14 * fRec16[1] - fRec17[1]);
			fRec16[0] = 2.0f * fTemp8 - fRec16[1];
			fRec17[0] = 2.0f * (fRec17[1] + fConst13 * fTemp8) - fRec17[1];
			float fRec18 = 0.5f * fTemp8;
			float fTemp9 = 0.5f * fTemp4 + fSlow26 * (fRec18 + fRec15 + fRec12 + fRec6) - fRec2[1];
			fRec2[0] = fRec2[1] + fConst18 * fTemp9;
			float fRec3 = fConst17 * fTemp9;
			output0[i0] = FAUSTFLOAT(fSlow27 * fRec3 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec8[1] = iRec8[0];
			fRec9[1] = fRec9[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFi_reso()    { return new Fi_reso(); }

/* link with : "" */
class Fi_lapsteelSIG0 {
  private:
	int iVec2[2];
	int iRec10[2];
  public:
	int getNumInputsFi_lapsteelSIG0() {
		return 0;
	}
	int getNumOutputsFi_lapsteelSIG0() {
		return 1;
	}
	void instanceInitFi_lapsteelSIG0(int sample_rate) {
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iVec2[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec10[l8] = 0;
		}
	}
	void fillFi_lapsteelSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec10[0] = (iVec2[1] + iRec10[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec10[0]));
			iVec2[1] = iVec2[0];
			iRec10[1] = iRec10[0];
		}
	}
};
static Fi_lapsteelSIG0* newFi_lapsteelSIG0() { return (Fi_lapsteelSIG0*)new Fi_lapsteelSIG0(); }
static void deleteFi_lapsteelSIG0(Fi_lapsteelSIG0* dsp) { delete dsp; }
static float ftbl0Fi_lapsteelSIG0[65536];
class Fi_lapsteel : public dsp {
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
	float fConst4;
	int iRec8[2];
	float fRec7[4];
	float fConst5;
	float fRec9[2];
	int iConst9;
	int iConst10;
	int iRec11[2];
	int iRec12[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fVec3[2];
	FAUSTFLOAT fHslider3;
	float fConst11;
	float fRec13[2];
	FAUSTFLOAT fHslider4;
	int IOTA0;
	float fVec4[2];
	float fRec6[16384];
	float fRec3[2];
	float fRec4[2];
	float fVec5[2];
	float fConst12;
	float fRec2[2];
	FAUSTFLOAT fHslider5;
 public:
	Fi_lapsteel() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fi_lapsteelSIG0* sig0 = newFi_lapsteelSIG0();
		sig0->instanceInitFi_lapsteelSIG0(sample_rate);
		sig0->fillFi_lapsteelSIG0(65536, ftbl0Fi_lapsteelSIG0);
		deleteFi_lapsteelSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.3f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.004f * fConst0);
		fConst3 = tanhf(0.2f);
		fConst4 = 3.1415927f / fConst0;
		fConst5 = std::exp(-(333.33334f / fConst0));
		float fConst6 = 4.9f / fConst0;
		float fConst7 = 1.0737418e+09f * (fConst6 - std::rint(fConst6));
		float fConst8 = std::floor(fConst7);
		iConst9 = int(16777216.0f * (fConst7 - fConst8));
		iConst10 = int(fConst8);
		fConst11 = 1.0f / fConst0;
		fConst12 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(3e+03f);
		fHslider1 = FAUSTFLOAT(0.005f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.14f);
		fHslider4 = FAUSTFLOAT(6.0f);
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
			iRec8[l4] = 0;
		}
		for (int l5 = 0; l5 < 4; l5 = l5 + 1) {
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec9[l6] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec11[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec12[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec3[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec13[l12] = 0.0f;
		}
		IOTA0 = 0;
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fVec4[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 16384; l14 = l14 + 1) {
			fRec6[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec3[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec4[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fVec5[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec2[l18] = 0.0f;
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
	virtual Fi_lapsteel* clone() {
		return new Fi_lapsteel();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Slide", &fHslider3, FAUSTFLOAT(0.14f), FAUSTFLOAT(0.002f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.000998f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Vibrato", &fHslider1, FAUSTFLOAT(0.005f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.03f), FAUSTFLOAT(3e-05f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider4, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0135f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(3e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(7.3f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * float(fHslider0), 1.5676547f)));
		float fSlow4 = fSlow3 + 1.4142135f;
		float fSlow5 = float(fHslider1);
		float fSlow6 = float(fHslider2);
		float fSlow7 = float(fHslider3);
		int iSlow8 = std::fabs(fSlow7) < 1.1920929e-07f;
		float fSlow9 = ((iSlow8) ? 0.0f : std::exp(-(fConst11 / ((iSlow8) ? 1.0f : fSlow7))));
		float fSlow10 = 1.0f / float(fHslider4);
		float fSlow11 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 * fSlow4 + 1.0f));
		float fSlow12 = 2.0f * fSlow11;
		float fSlow13 = 2.0f * fSlow3;
		float fSlow14 = 1.2f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			iRec8[0] = 1103515245 * iRec8[1] + 12345;
			fRec7[0] = 0.5221894f * fRec7[3] + 4.656613e-10f * float(iRec8[0]) + 2.494956f * fRec7[1] - 2.0172658f * fRec7[2];
			float fTemp0 = fSlow0 - fVec1[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec9[1]) ? 0.0f : fConst5);
			fRec9[0] = fTemp1 * (1.0f - fTemp2) + fRec9[1] * fTemp2;
			int iTemp3 = 1 - iVec0[1];
			int iTemp4 = iConst9 + iRec12[1];
			iRec11[0] = ((iTemp3) ? 0 : (iConst10 + iRec11[1] + (iTemp4 >> 24)) & 1073741823);
			iRec12[0] = ((iTemp3) ? 0 : iTemp4 & 16777215);
			fVec3[0] = fSlow6;
			fRec13[0] = fSlow9 * (std::min<float>(3.4028235e+38f, fVec3[1] - fSlow6) + fRec13[1]);
			float fTemp5 = (fSlow6 + fRec13[0]) * (fSlow5 * ftbl0Fi_lapsteelSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec11[0] >> 6)), 65535))] + 1.0f);
			float fTemp6 = std::max<float>(3.0f, fConst0 / fTemp5 + -2.9f);
			float fTemp7 = fTemp6 + -1.499995f;
			int iTemp8 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fTemp7)));
			float fTemp9 = std::floor(fTemp7);
			float fTemp10 = fTemp6 + (-3.0f - fTemp9);
			float fTemp11 = fTemp6 + (-2.0f - fTemp9);
			float fTemp12 = fTemp6 + (-1.0f - fTemp9);
			float fTemp13 = fTemp6 - fTemp9;
			float fTemp14 = fTemp13 * fTemp12;
			float fTemp15 = fTemp14 * fTemp11;
			float fTemp16 = (fTemp6 + (-4.0f - fTemp9)) * (fTemp10 * (fTemp11 * (0.041666668f * fRec6[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp8)) + 1)) & 16383] * fTemp12 - 0.16666667f * fTemp13 * fRec6[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp8 + 1)) + 1)) & 16383]) + 0.25f * fTemp14 * fRec6[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp8 + 2)) + 1)) & 16383]) - 0.16666667f * fTemp15 * fRec6[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp8 + 3)) + 1)) & 16383]) + 0.041666668f * fTemp15 * fTemp10 * fRec6[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp8 + 4)) + 1)) & 16383];
			fVec4[0] = fTemp16;
			fRec6[IOTA0 & 16383] = (0.8f * fTemp16 + 0.2f * fVec4[1]) * std::pow(0.001f, fSlow10 / fTemp5) + 2.5f * fRec9[0] * (0.049922034f * fRec7[0] + 0.0506127f * fRec7[2] - (0.095993534f * fRec7[1] + 0.004408786f * fRec7[3]));
			float fTemp17 = fRec6[IOTA0 & 16383];
			float fTemp18 = fTemp17 - (fSlow4 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow12 * fTemp18;
			float fTemp19 = fRec3[1] + fSlow11 * fTemp18;
			fRec4[0] = fRec4[1] + fSlow13 * fTemp19;
			float fRec5 = fRec4[1] + fSlow3 * fTemp19;
			float fTemp20 = tanhf(fRec5 + 0.2f);
			fVec5[0] = fTemp20 - fConst3;
			fRec2[0] = fConst12 * fRec2[1] + fTemp20 - fVec5[1] - fConst3;
			output0[i0] = FAUSTFLOAT(fSlow14 * fRec2[0] * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec8[1] = iRec8[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec7[j0] = fRec7[j0 - 1];
			}
			fRec9[1] = fRec9[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			fVec3[1] = fVec3[0];
			fRec13[1] = fRec13[0];
			IOTA0 = IOTA0 + 1;
			fVec4[1] = fVec4[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fVec5[1] = fVec5[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFi_lapsteel()    { return new Fi_lapsteel(); }

class Fi_harmonics : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	float fRec1[2];
	float fConst3;
	int iRec5[2];
	float fConst4;
	float fRec6[2];
	int IOTA0;
	float fVec1[8192];
	int iConst5;
	float fConst6;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst7;
	float fVec2[2];
	FAUSTFLOAT fHslider2;
	float fRec4[8192];
	float fConst8;
	float fRec2[2];
	FAUSTFLOAT fHslider3;
 public:
	Fi_harmonics() {}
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
		fConst1 = 0.5f * fConst0;
		fConst2 = 1.0f / std::max<float>(1.0f, fConst1);
		fConst3 = 1.0f / std::max<float>(1.0f, 0.0003f * fConst0);
		fConst4 = std::exp(-(1.25e+03f / fConst0));
		iConst5 = int(fConst1) + 1;
		fConst6 = float(iConst5);
		fConst7 = fConst1 + -2.0f;
		fConst8 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(2.0f);
		fHslider2 = FAUSTFLOAT(4.0f);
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
		IOTA0 = 0;
		for (int l5 = 0; l5 < 8192; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 8192; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec2[l8] = 0.0f;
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
	virtual Fi_harmonics* clone() {
		return new Fi_harmonics();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0117f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Touch", &fHslider1, FAUSTFLOAT(2.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(5.0f), FAUSTFLOAT(1.0f));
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
		float fSlow4 = std::max<float>(0.0f, std::min<float>(fConst0 / (float(fHslider1) * fSlow3), fConst7));
		int iSlow5 = int(std::min<float>(fConst6, fSlow4));
		int iSlow6 = std::min<int>(iConst5, std::max<int>(0, iSlow5 + 1));
		float fSlow7 = std::floor(fSlow4);
		float fSlow8 = fSlow4 - fSlow7;
		int iSlow9 = std::min<int>(iConst5, std::max<int>(0, iSlow5));
		float fSlow10 = fSlow7 + (1.0f - fSlow4);
		float fSlow11 = std::max<float>(3.0f, fConst1 / fSlow3 + -2.6f);
		float fSlow12 = fSlow11 + -1.499995f;
		int iSlow13 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow12)));
		int iSlow14 = std::min<int>(8196, std::max<int>(0, iSlow13 + 4)) + 1;
		float fSlow15 = std::floor(fSlow12);
		float fSlow16 = fSlow11 + (-3.0f - fSlow15);
		float fSlow17 = fSlow11 + (-2.0f - fSlow15);
		float fSlow18 = fSlow11 + (-1.0f - fSlow15);
		float fSlow19 = fSlow11 - fSlow15;
		float fSlow20 = fSlow19 * fSlow18;
		float fSlow21 = fSlow20 * fSlow17;
		float fSlow22 = 0.041666668f * fSlow21 * fSlow16;
		int iSlow23 = std::min<int>(8196, std::max<int>(0, iSlow13 + 3)) + 1;
		float fSlow24 = 0.16666667f * fSlow21;
		int iSlow25 = std::min<int>(8196, std::max<int>(0, iSlow13 + 2)) + 1;
		float fSlow26 = 0.25f * fSlow20;
		int iSlow27 = std::min<int>(8196, std::max<int>(0, iSlow13 + 1)) + 1;
		float fSlow28 = 0.16666667f * fSlow19;
		int iSlow29 = std::min<int>(8196, std::max<int>(0, iSlow13)) + 1;
		float fSlow30 = 0.041666668f * fSlow18;
		float fSlow31 = fSlow11 + (-4.0f - fSlow15);
		float fSlow32 = std::pow(0.001f, 0.5f / (fSlow3 * float(fHslider2)));
		float fSlow33 = std::tan(std::max<float>(0.0f, std::min<float>(fConst8 * fSlow3, 1.5676547f)));
		float fSlow34 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow33 + 1.0f));
		float fSlow35 = 2.0f * fSlow33 * fSlow34;
		float fSlow36 = 1.5f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec6[1]) ? 0.0f : fConst4);
			fRec6[0] = fTemp1 * (1.0f - fTemp2) + fRec6[1] * fTemp2;
			float fTemp3 = fRec6[0] * float(iRec5[0]);
			fVec1[IOTA0 & 8191] = fTemp3;
			float fTemp4 = fSlow31 * (fSlow16 * (fSlow17 * (fSlow30 * fRec4[(IOTA0 - iSlow29) & 8191] - fSlow28 * fRec4[(IOTA0 - iSlow27) & 8191]) + fSlow26 * fRec4[(IOTA0 - iSlow25) & 8191]) - fSlow24 * fRec4[(IOTA0 - iSlow23) & 8191]) + fSlow22 * fRec4[(IOTA0 - iSlow14) & 8191];
			fVec2[0] = fTemp4;
			fRec4[IOTA0 & 8191] = fSlow32 * (0.95f * fTemp4 + 0.05f * fVec2[1]) + 4.656613e-10f * (fTemp3 + fSlow10 * fVec1[(IOTA0 - iSlow9) & 8191] + fSlow8 * fVec1[(IOTA0 - iSlow6) & 8191]);
			float fTemp5 = fRec4[IOTA0 & 8191] - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow35 * fTemp5;
			float fRec3 = fSlow34 * fTemp5;
			output0[i0] = FAUSTFLOAT(fSlow36 * fRec3 * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], 1.0f) * (1.0f - fConst2 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			fRec6[1] = fRec6[0];
			IOTA0 = IOTA0 + 1;
			fVec2[1] = fVec2[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFi_harmonics()    { return new Fi_harmonics(); }

class Fi_tremolopick : public dsp {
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
	float fConst4;
	float fConst5;
	float fRec4[2];
	float fRec5[2];
	int iRec6[2];
	float fRec3[2];
	FAUSTFLOAT fHslider0;
	float fConst6;
	int iRec8[2];
	int iRec9[2];
	float fVec2[2];
	float fConst7;
	float fRec7[2];
	int IOTA0;
	FAUSTFLOAT fHslider1;
	float fVec3[2];
	FAUSTFLOAT fHslider2;
	float fRec2[16384];
	int iConst12;
	float fConst14;
	int iConst15;
	float fConst16;
	FAUSTFLOAT fHslider3;
 public:
	Fi_tremolopick() {}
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
		fConst2 = 1.0f / std::max<float>(1.0f, 0.001f * fConst0);
		float fConst3 = 56.548668f / fConst0;
		fConst4 = std::cos(fConst3);
		fConst5 = std::sin(fConst3);
		fConst6 = 1.0f / fConst0;
		fConst7 = std::exp(-(1e+03f / fConst0));
		float fConst8 = 0.5f * fConst0;
		int iConst9 = int(fConst8) + 1;
		float fConst10 = std::max<float>(0.0f, std::min<float>(0.0008f * fConst0, fConst8 + -2.0f));
		int iConst11 = int(std::min<float>(float(iConst9), fConst10));
		iConst12 = std::min<int>(iConst9, std::max<int>(0, iConst11 + 1));
		float fConst13 = std::floor(fConst10);
		fConst14 = fConst10 - fConst13;
		iConst15 = std::min<int>(iConst9, std::max<int>(0, iConst11));
		fConst16 = fConst13 + (1.0f - fConst10);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(11.0f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(1.4f);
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
			fRec4[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec6[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec8[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec9[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec2[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec7[l11] = 0.0f;
		}
		IOTA0 = 0;
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec3[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 16384; l13 = l13 + 1) {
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
	virtual Fi_tremolopick* clone() {
		return new Fi_tremolopick();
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
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Picks", &fHslider0, FAUSTFLOAT(11.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.021f));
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
		float fSlow3 = fConst6 * float(fHslider0);
		float fSlow4 = 1.0737418e+09f * (fSlow3 - std::rint(fSlow3));
		float fSlow5 = std::floor(fSlow4);
		int iSlow6 = int(16777216.0f * (fSlow4 - fSlow5));
		int iSlow7 = int(fSlow5);
		float fSlow8 = float(fHslider1);
		float fSlow9 = std::max<float>(3.0f, fConst0 / fSlow8 + -2.65f);
		float fSlow10 = fSlow9 + -1.499995f;
		int iSlow11 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow10)));
		int iSlow12 = std::min<int>(8196, std::max<int>(0, iSlow11 + 4)) + 1;
		float fSlow13 = std::floor(fSlow10);
		float fSlow14 = fSlow9 + (-3.0f - fSlow13);
		float fSlow15 = fSlow9 + (-2.0f - fSlow13);
		float fSlow16 = fSlow9 + (-1.0f - fSlow13);
		float fSlow17 = fSlow9 - fSlow13;
		float fSlow18 = fSlow17 * fSlow16;
		float fSlow19 = fSlow18 * fSlow15;
		float fSlow20 = 0.041666668f * fSlow19 * fSlow14;
		int iSlow21 = std::min<int>(8196, std::max<int>(0, iSlow11 + 3)) + 1;
		float fSlow22 = 0.16666667f * fSlow19;
		int iSlow23 = std::min<int>(8196, std::max<int>(0, iSlow11 + 2)) + 1;
		float fSlow24 = 0.25f * fSlow18;
		int iSlow25 = std::min<int>(8196, std::max<int>(0, iSlow11 + 1)) + 1;
		float fSlow26 = 0.16666667f * fSlow17;
		int iSlow27 = std::min<int>(8196, std::max<int>(0, iSlow11)) + 1;
		float fSlow28 = 0.041666668f * fSlow16;
		float fSlow29 = fSlow9 + (-4.0f - fSlow13);
		float fSlow30 = std::pow(0.001f, 1.0f / (fSlow8 * float(fHslider2)));
		float fSlow31 = 1.1f * float(fHslider3);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			fRec4[0] = fConst5 * fRec5[1] + fConst4 * fRec4[1];
			int iTemp0 = 1 - iVec0[1];
			fRec5[0] = float(iTemp0) + fConst4 * fRec5[1] - fConst5 * fRec4[1];
			iRec6[0] = 1103515245 * iRec6[1] + 12345;
			float fTemp1 = float(iRec6[0]);
			fRec3[0] = (((fRec4[1] <= 0.0f) & (fRec4[0] > 0.0f)) ? 4.656613e-10f * fTemp1 : fRec3[1]);
			float fTemp2 = fSlow0 - fVec1[1];
			int iTemp3 = iSlow6 + iRec9[1];
			iRec8[0] = ((iTemp0) ? 0 : (iSlow7 + iRec8[1] + (iTemp3 >> 24)) & 1073741823);
			iRec9[0] = ((iTemp0) ? 0 : iTemp3 & 16777215);
			float fTemp4 = float(iRec8[0] >> 6);
			fVec2[0] = fTemp4;
			float fTemp5 = std::min<float>(1.0f, fSlow0 * float((5.9604645e-08f * (fTemp4 - fVec2[1])) < 0.0f) + fTemp2 * float(fTemp2 > 0.0f));
			float fTemp6 = ((fTemp5 > fRec7[1]) ? 0.0f : fConst7);
			fRec7[0] = fTemp5 * (1.0f - fTemp6) + fRec7[1] * fTemp6;
			float fTemp7 = fSlow29 * (fSlow14 * (fSlow15 * (fSlow28 * fRec2[(IOTA0 - iSlow27) & 16383] - fSlow26 * fRec2[(IOTA0 - iSlow25) & 16383]) + fSlow24 * fRec2[(IOTA0 - iSlow23) & 16383]) - fSlow22 * fRec2[(IOTA0 - iSlow21) & 16383]) + fSlow20 * fRec2[(IOTA0 - iSlow12) & 16383];
			fVec3[0] = fTemp7;
			fRec2[IOTA0 & 16383] = fSlow30 * (0.925f * fTemp7 + 0.075f * fVec3[1]) + 7.4505807e-10f * fRec7[0] * fTemp1 * (0.2f * fRec3[0] + 0.8f);
			output0[i0] = FAUSTFLOAT(fSlow31 * (fRec2[IOTA0 & 16383] - (fConst16 * fRec2[(IOTA0 - iConst15) & 16383] + fConst14 * fRec2[(IOTA0 - iConst12) & 16383])) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			iRec6[1] = iRec6[0];
			fRec3[1] = fRec3[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fVec2[1] = fVec2[0];
			fRec7[1] = fRec7[0];
			IOTA0 = IOTA0 + 1;
			fVec3[1] = fVec3[0];
		}
	}
};
dsp* makeFi_tremolopick()    { return new Fi_tremolopick(); }

class Fi_nashville : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	float fConst2;
	int iRec7[2];
	float fConst3;
	float fRec8[2];
	int IOTA0;
	FAUSTFLOAT fHslider0;
	float fConst4;
	float fVec1[2];
	FAUSTFLOAT fHslider1;
	float fRec6[8192];
	float fConst6;
	float fConst7;
	float fRec4[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst8;
	float fRec2[2];
	FAUSTFLOAT fHslider4;
 public:
	Fi_nashville() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0003f * fConst0);
		fConst3 = std::exp(-(1666.6666f / fConst0));
		fConst4 = 0.5f * fConst0;
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(10995.574f / fConst0, 1.5676547f)));
		fConst6 = std::min<float>(3.4028235e+38f, 1.0f / (fConst5 + 1.0f));
		fConst7 = 2.0f * fConst5 * fConst6;
		fConst8 = 3.1415927f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(2.4f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fHslider3 = FAUSTFLOAT(2.6e+02f);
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
			iRec7[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec8[l4] = 0.0f;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 8192; l6 = l6 + 1) {
			fRec6[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec2[l8] = 0.0f;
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
	virtual Fi_nashville* clone() {
		return new Fi_nashville();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(2.4f), FAUSTFLOAT(0.2f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0078f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Glitter", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Thin", &fHslider3, FAUSTFLOAT(2.6e+02f), FAUSTFLOAT(8e+01f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.12f));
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
		float fSlow4 = std::max<float>(3.0f, fConst4 / fSlow3 + -2.55f);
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
		float fSlow25 = std::pow(0.001f, 0.5f / (fSlow3 * float(fHslider1)));
		float fSlow26 = float(fHslider2);
		float fSlow27 = std::tan(std::max<float>(0.0f, std::min<float>(fConst8 * float(fHslider3), 1.5676547f)));
		float fSlow28 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow27 + 1.0f));
		float fSlow29 = 2.0f * fSlow27 * fSlow28;
		float fSlow30 = 1.2f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec7[0] = 1103515245 * iRec7[1] + 12345;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec8[1]) ? 0.0f : fConst3);
			fRec8[0] = fTemp1 * (1.0f - fTemp2) + fRec8[1] * fTemp2;
			float fTemp3 = fSlow24 * (fSlow9 * (fSlow10 * (fSlow23 * fRec6[(IOTA0 - iSlow22) & 8191] - fSlow21 * fRec6[(IOTA0 - iSlow20) & 8191]) + fSlow19 * fRec6[(IOTA0 - iSlow18) & 8191]) - fSlow17 * fRec6[(IOTA0 - iSlow16) & 8191]) + fSlow15 * fRec6[(IOTA0 - iSlow7) & 8191];
			fVec1[0] = fTemp3;
			fRec6[IOTA0 & 8191] = fSlow25 * (0.975f * fTemp3 + 0.025f * fVec1[1]) + 9.313226e-10f * fRec8[0] * float(iRec7[0]);
			float fTemp4 = fRec6[IOTA0 & 8191];
			float fTemp5 = fTemp4 - fRec4[1];
			fRec4[0] = fRec4[1] + fConst7 * fTemp5;
			float fRec5 = fConst6 * fTemp5;
			float fTemp6 = fTemp4 + fSlow26 * fRec5 - fRec2[1];
			fRec2[0] = fRec2[1] + fSlow29 * fTemp6;
			float fRec3 = fSlow28 * fTemp6;
			output0[i0] = FAUSTFLOAT(fSlow30 * fRec3 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec7[1] = iRec7[0];
			fRec8[1] = fRec8[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFi_nashville()    { return new Fi_nashville(); }

class Fj_finger : public dsp {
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
	float fConst3;
	int iRec7[2];
	float fRec6[4];
	float fConst4;
	float fRec8[2];
	int IOTA0;
	FAUSTFLOAT fHslider1;
	float fConst5;
	FAUSTFLOAT fHslider2;
	float fVec1[2];
	FAUSTFLOAT fHslider3;
	float fRec5[16384];
	int iConst7;
	float fConst8;
	FAUSTFLOAT fHslider4;
	float fConst9;
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider5;
 public:
	Fj_finger() {}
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
		fConst3 = 3.1415927f / fConst0;
		fConst4 = std::exp(-(333.33334f / fConst0));
		fConst5 = 2.0f * fConst0;
		float fConst6 = 0.5f * fConst0;
		iConst7 = int(fConst6) + 1;
		fConst8 = float(iConst7);
		fConst9 = fConst6 + -2.0f;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.6e+03f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.45f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(0.0024f);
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
			iRec7[l3] = 0;
		}
		for (int l4 = 0; l4 < 4; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec8[l5] = 0.0f;
		}
		IOTA0 = 0;
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 16384; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec3[l9] = 0.0f;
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
	virtual Fj_finger* clone() {
		return new Fj_finger();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0097f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Bright", &fHslider2, FAUSTFLOAT(0.45f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "s");
		ui_interface->addHorizontalSlider("Pickup", &fHslider4, FAUSTFLOAT(0.0024f), FAUSTFLOAT(0.0003f), FAUSTFLOAT(0.006f), FAUSTFLOAT(5.7e-06f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(2.6e+03f), FAUSTFLOAT(4e+02f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(7.6f));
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
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * float(fHslider0), 1.5676547f)));
		float fSlow4 = fSlow3 + 1.4142135f;
		float fSlow5 = float(fHslider1);
		float fSlow6 = float(fHslider2);
		float fSlow7 = std::max<float>(3.0f, fSlow6 + fConst5 / fSlow5 + -3.5f);
		float fSlow8 = fSlow7 + -1.499995f;
		int iSlow9 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow8)));
		int iSlow10 = std::min<int>(8196, std::max<int>(0, iSlow9 + 4)) + 1;
		float fSlow11 = std::floor(fSlow8);
		float fSlow12 = fSlow7 + (-3.0f - fSlow11);
		float fSlow13 = fSlow7 + (-2.0f - fSlow11);
		float fSlow14 = fSlow7 + (-1.0f - fSlow11);
		float fSlow15 = fSlow7 - fSlow11;
		float fSlow16 = fSlow15 * fSlow14;
		float fSlow17 = fSlow16 * fSlow13;
		float fSlow18 = 0.041666668f * fSlow17 * fSlow12;
		int iSlow19 = std::min<int>(8196, std::max<int>(0, iSlow9 + 3)) + 1;
		float fSlow20 = 0.16666667f * fSlow17;
		int iSlow21 = std::min<int>(8196, std::max<int>(0, iSlow9 + 2)) + 1;
		float fSlow22 = 0.25f * fSlow16;
		int iSlow23 = std::min<int>(8196, std::max<int>(0, iSlow9 + 1)) + 1;
		float fSlow24 = 0.16666667f * fSlow15;
		int iSlow25 = std::min<int>(8196, std::max<int>(0, iSlow9)) + 1;
		float fSlow26 = 0.041666668f * fSlow14;
		float fSlow27 = fSlow7 + (-4.0f - fSlow11);
		float fSlow28 = 1.0f - fSlow6;
		float fSlow29 = fSlow6 + 1.0f;
		float fSlow30 = 0.5f * std::pow(0.001f, 2.0f / (fSlow5 * float(fHslider3)));
		float fSlow31 = std::max<float>(0.0f, std::min<float>(fConst0 * float(fHslider4), fConst9));
		int iSlow32 = int(std::min<float>(fConst8, fSlow31));
		int iSlow33 = std::min<int>(iConst7, std::max<int>(0, iSlow32 + 1));
		float fSlow34 = std::floor(fSlow31);
		float fSlow35 = fSlow31 - fSlow34;
		int iSlow36 = std::min<int>(iConst7, std::max<int>(0, iSlow32));
		float fSlow37 = fSlow34 + (1.0f - fSlow31);
		float fSlow38 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 * fSlow4 + 1.0f));
		float fSlow39 = 2.0f * fSlow38;
		float fSlow40 = 2.0f * fSlow3;
		float fSlow41 = 1.5f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec7[0] = 1103515245 * iRec7[1] + 12345;
			fRec6[0] = 0.5221894f * fRec6[3] + 4.656613e-10f * float(iRec7[0]) + 2.494956f * fRec6[1] - 2.0172658f * fRec6[2];
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec8[1]) ? 0.0f : fConst4);
			fRec8[0] = fTemp1 * (1.0f - fTemp2) + fRec8[1] * fTemp2;
			float fTemp3 = fSlow27 * (fSlow12 * (fSlow13 * (fSlow26 * fRec5[(IOTA0 - iSlow25) & 16383] - fSlow24 * fRec5[(IOTA0 - iSlow23) & 16383]) + fSlow22 * fRec5[(IOTA0 - iSlow21) & 16383]) - fSlow20 * fRec5[(IOTA0 - iSlow19) & 16383]) + fSlow18 * fRec5[(IOTA0 - iSlow10) & 16383];
			fVec1[0] = fTemp3;
			fRec5[IOTA0 & 16383] = fSlow30 * (fSlow29 * fTemp3 + fSlow28 * fVec1[1]) + 3.0f * fRec8[0] * (0.049922034f * fRec6[0] + 0.0506127f * fRec6[2] - (0.095993534f * fRec6[1] + 0.004408786f * fRec6[3]));
			float fTemp4 = 0.6f * (fSlow37 * fRec5[(IOTA0 - iSlow36) & 16383] + fSlow35 * fRec5[(IOTA0 - iSlow33) & 16383]);
			float fTemp5 = fRec5[IOTA0 & 16383];
			float fTemp6 = fTemp5 - (fTemp4 + fSlow4 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fSlow39 * fTemp6;
			float fTemp7 = fRec2[1] + fSlow38 * fTemp6;
			fRec3[0] = fRec3[1] + fSlow40 * fTemp7;
			float fRec4 = fRec3[1] + fSlow3 * fTemp7;
			output0[i0] = FAUSTFLOAT(fSlow41 * fRec4 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec7[1] = iRec7[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec6[j0] = fRec6[j0 - 1];
			}
			fRec8[1] = fRec8[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFj_finger()    { return new Fj_finger(); }

/* link with : "" */
class Fj_pick : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	float fConst2;
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider0;
	float fConst6;
	float fConst7;
	int iRec9[2];
	float fConst8;
	float fRec10[2];
	int IOTA0;
	FAUSTFLOAT fHslider1;
	float fConst9;
	float fVec1[2];
	FAUSTFLOAT fHslider2;
	float fRec8[16384];
	int iConst14;
	float fConst16;
	int iConst17;
	float fConst18;
	FAUSTFLOAT fHslider3;
	float fRec5[2];
	float fRec6[2];
	float fConst19;
	float fConst20;
	float fRec2[2];
	float fConst21;
	float fRec3[2];
	FAUSTFLOAT fHslider4;
 public:
	Fj_pick() {}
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
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0003f * fConst0);
		fConst3 = std::tan(std::max<float>(0.0f, std::min<float>(18849.557f / fConst0, 1.5676547f)));
		fConst4 = fConst3 + 1.4142135f;
		float fConst5 = std::max<float>(0.001f, std::min<float>(2.2e+03f, 0.499f * fConst0)) / fConst0;
		fConst6 = 8796.459f / (fConst0 * std::sin(6.2831855f * fConst5));
		fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		fConst8 = std::exp(-(1111.1111f / fConst0));
		fConst9 = 2.0f * fConst0;
		float fConst10 = 0.5f * fConst0;
		int iConst11 = int(fConst10) + 1;
		float fConst12 = std::max<float>(0.0f, std::min<float>(0.0015f * fConst0, fConst10 + -2.0f));
		int iConst13 = int(std::min<float>(float(iConst11), fConst12));
		iConst14 = std::min<int>(iConst11, std::max<int>(0, iConst13 + 1));
		float fConst15 = std::floor(fConst12);
		fConst16 = fConst12 - fConst15;
		iConst17 = std::min<int>(iConst11, std::max<int>(0, iConst13));
		fConst18 = fConst15 + (1.0f - fConst12);
		fConst19 = fConst3 * std::min<float>(3.4028235e+38f, 1.0f / (fConst3 * fConst4 + 1.0f));
		fConst20 = 2.0f * fConst19;
		fConst21 = 2.0f * fConst3;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(6.0f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(3.5f);
		fHslider3 = FAUSTFLOAT(2.0f);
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
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec10[l4] = 0.0f;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 16384; l6 = l6 + 1) {
			fRec8[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec6[l8] = 0.0f;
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
	virtual Fj_pick* clone() {
		return new Fj_pick();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider2, FAUSTFLOAT(3.5f), FAUSTFLOAT(0.3f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0097f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Growl", &fHslider3, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.02f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "unit", "dB");
		ui_interface->addHorizontalSlider("Clank", &fHslider0, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.015f));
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
		int iSlow4 = fSlow3 > 0.0f;
		float fSlow5 = fConst6 * std::pow(1e+01f, 0.05f * std::fabs(fSlow3));
		float fSlow6 = ((iSlow4) ? fConst6 : fSlow5);
		float fSlow7 = std::min<float>(3.4028235e+38f, 1.0f / (fConst7 * (fConst7 + fSlow6) + 1.0f));
		float fSlow8 = std::max<float>(std::fabs(fSlow6), 1.0f);
		float fSlow9 = float(fHslider1);
		float fSlow10 = std::max<float>(3.0f, fConst9 / fSlow9 + -2.58f);
		float fSlow11 = fSlow10 + -1.499995f;
		int iSlow12 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow11)));
		int iSlow13 = std::min<int>(8196, std::max<int>(0, iSlow12 + 4)) + 1;
		float fSlow14 = std::floor(fSlow11);
		float fSlow15 = fSlow10 + (-3.0f - fSlow14);
		float fSlow16 = fSlow10 + (-2.0f - fSlow14);
		float fSlow17 = fSlow10 + (-1.0f - fSlow14);
		float fSlow18 = fSlow10 - fSlow14;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = fSlow19 * fSlow16;
		float fSlow21 = 0.041666668f * fSlow20 * fSlow15;
		int iSlow22 = std::min<int>(8196, std::max<int>(0, iSlow12 + 3)) + 1;
		float fSlow23 = 0.16666667f * fSlow20;
		int iSlow24 = std::min<int>(8196, std::max<int>(0, iSlow12 + 2)) + 1;
		float fSlow25 = 0.25f * fSlow19;
		int iSlow26 = std::min<int>(8196, std::max<int>(0, iSlow12 + 1)) + 1;
		float fSlow27 = 0.16666667f * fSlow18;
		int iSlow28 = std::min<int>(8196, std::max<int>(0, iSlow12)) + 1;
		float fSlow29 = 0.041666668f * fSlow17;
		float fSlow30 = fSlow10 + (-4.0f - fSlow14);
		float fSlow31 = std::pow(0.001f, 2.0f / (fSlow9 * float(fHslider2)));
		float fSlow32 = float(fHslider3) + 1.0f;
		float fSlow33 = ((iSlow4) ? fSlow5 : fConst6);
		float fSlow34 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec9[0] = 1103515245 * iRec9[1] + 12345;
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec10[1]) ? 0.0f : fConst8);
			fRec10[0] = fTemp1 * (1.0f - fTemp2) + fRec10[1] * fTemp2;
			float fTemp3 = fSlow30 * (fSlow15 * (fSlow16 * (fSlow29 * fRec8[(IOTA0 - iSlow28) & 16383] - fSlow27 * fRec8[(IOTA0 - iSlow26) & 16383]) + fSlow25 * fRec8[(IOTA0 - iSlow24) & 16383]) - fSlow23 * fRec8[(IOTA0 - iSlow22) & 16383]) + fSlow21 * fRec8[(IOTA0 - iSlow13) & 16383];
			fVec1[0] = fTemp3;
			fRec8[IOTA0 & 16383] = fSlow31 * (0.96f * fTemp3 + 0.04f * fVec1[1]) + 9.313226e-10f * fRec10[0] * float(iRec9[0]);
			float fTemp4 = tanhf(fSlow32 * (fRec8[IOTA0 & 16383] - (fConst18 * fRec8[(IOTA0 - iConst17) & 16383] + fConst16 * fRec8[(IOTA0 - iConst14) & 16383]))) - (fSlow6 * fRec5[1] + (fConst7 * fSlow8 * fRec5[1] + fRec6[1]) / fSlow8) / fSlow8;
			float fTemp5 = fRec5[1] + fConst7 * fSlow8 * fTemp4 * fSlow7;
			fRec5[0] = 2.0f * fTemp5 - fRec5[1];
			float fTemp6 = fRec6[1] + fConst7 * fSlow8 * fTemp5;
			fRec6[0] = 2.0f * fTemp6 - fRec6[1];
			float fRec7 = fTemp4 * fSlow7 + (fTemp5 * fSlow33 + fTemp6 / fSlow8) / fSlow8;
			float fTemp7 = fRec7 - (fConst4 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fConst20 * fTemp7;
			float fTemp8 = fRec2[1] + fConst19 * fTemp7;
			fRec3[0] = fRec3[1] + fConst21 * fTemp8;
			float fRec4 = fRec3[1] + fConst3 * fTemp8;
			output0[i0] = FAUSTFLOAT(fSlow34 * fRec4 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec9[1] = iRec9[0];
			fRec10[1] = fRec10[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFj_pick()    { return new Fj_pick(); }

class Fj_slap : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	float fConst2;
	float fConst6;
	float fConst9;
	float fConst10;
	float fConst13;
	float fConst16;
	float fConst17;
	int iRec11[2];
	float fConst18;
	float fRec12[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int IOTA0;
	FAUSTFLOAT fHslider2;
	float fConst19;
	float fVec1[2];
	FAUSTFLOAT fHslider3;
	float fRec10[16384];
	FAUSTFLOAT fHslider4;
	float fConst20;
	float fConst21;
	float fRec7[2];
	float fRec8[2];
	float fConst22;
	float fConst23;
	float fConst24;
	float fRec4[2];
	float fRec5[2];
	float fConst25;
	float fConst27;
	float fConst28;
	float fConst29;
	float fRec2[2];
	FAUSTFLOAT fHslider5;
	float fRec13[2];
 public:
	Fj_slap() {}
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
		fConst1 = 1.0f / std::max<float>(1.0f, 0.05f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0003f * fConst0);
		float fConst3 = 0.499f * fConst0;
		float fConst4 = std::max<float>(0.001f, std::min<float>(9e+01f, fConst3)) / fConst0;
		float fConst5 = fConst0 * std::sin(6.2831855f * fConst4);
		fConst6 = 439.82297f / fConst5;
		float fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst4, 1.5676547f)));
		float fConst8 = std::max<float>(std::fabs(fConst6), 1.0f);
		fConst9 = fConst8 * fConst7;
		fConst10 = 1.0f / fConst8;
		float fConst11 = std::max<float>(0.001f, std::min<float>(6e+02f, fConst3)) / fConst0;
		float fConst12 = fConst0 * std::sin(6.2831855f * fConst11);
		fConst13 = 6268.3013f / fConst12;
		float fConst14 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst11, 1.5676547f)));
		float fConst15 = std::max<float>(std::fabs(fConst13), 1.0f);
		fConst16 = fConst15 * fConst14;
		fConst17 = 1.0f / fConst15;
		fConst18 = std::exp(-(1666.6666f / fConst0));
		fConst19 = 2.0f * fConst0;
		fConst20 = std::min<float>(3.4028235e+38f, 1.0f / (fConst14 * (fConst13 + fConst14) + 1.0f));
		fConst21 = fConst16 * fConst20;
		fConst22 = 3141.5928f / fConst12;
		fConst23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst7 * (fConst6 + fConst7) + 1.0f));
		fConst24 = fConst9 * fConst23;
		fConst25 = 877.5622f / fConst5;
		float fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(9424.778f / fConst0, 1.5676547f)));
		fConst27 = std::min<float>(3.4028235e+38f, 1.0f / (fConst26 + 1.0f));
		fConst28 = fConst26 * fConst27;
		fConst29 = 2.0f * fConst28;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.8f);
		fHslider1 = FAUSTFLOAT(1.5f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(2.4f);
		fHslider4 = FAUSTFLOAT(1.5f);
		fHslider5 = FAUSTFLOAT(6.0f);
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
			iRec11[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec12[l4] = 0.0f;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 16384; l6 = l6 + 1) {
			fRec10[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec7[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec8[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec2[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec13[l12] = 0.0f;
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
	virtual Fj_slap* clone() {
		return new Fj_slap();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(2.4f), FAUSTFLOAT(0.2f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0078f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Slap", &fHslider1, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.004f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Frets", &fHslider4, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.005f));
		ui_interface->declare(&fHslider5, "4", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Zing", &fHslider5, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.015f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = float(fHslider0);
		float fSlow4 = 4.656613e-10f * (float(fHslider1) * fSlow3 + 1.0f);
		float fSlow5 = float(fHslider2);
		float fSlow6 = std::max<float>(3.0f, fConst19 / fSlow5 + -2.54f);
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
		float fSlow27 = std::pow(0.001f, 2.0f / (fSlow5 * float(fHslider3)));
		float fSlow28 = 4.656613e-10f * float(fHslider4);
		float fSlow29 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow30 = 0.9f * fSlow3;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec11[0] = 1103515245 * iRec11[1] + 12345;
			float fTemp0 = float(iRec11[0]);
			float fTemp1 = fSlow0 - fVec0[1];
			float fTemp2 = fTemp1 * float(fTemp1 > 0.0f);
			float fTemp3 = ((fTemp2 > fRec12[1]) ? 0.0f : fConst18);
			fRec12[0] = fTemp2 * (1.0f - fTemp3) + fRec12[1] * fTemp3;
			float fTemp4 = fSlow26 * (fSlow11 * (fSlow12 * (fSlow25 * fRec10[(IOTA0 - iSlow24) & 16383] - fSlow23 * fRec10[(IOTA0 - iSlow22) & 16383]) + fSlow21 * fRec10[(IOTA0 - iSlow20) & 16383]) - fSlow19 * fRec10[(IOTA0 - iSlow18) & 16383]) + fSlow17 * fRec10[(IOTA0 - iSlow9) & 16383];
			fVec1[0] = fTemp4;
			fRec10[IOTA0 & 16383] = fSlow27 * (0.98f * fTemp4 + 0.02f * fVec1[1]) + fSlow4 * fRec12[0] * fTemp0;
			float fTemp5 = fRec10[IOTA0 & 16383];
			float fTemp6 = fTemp5 + fSlow28 * fTemp0 * std::max<float>(0.0f, std::fabs(fTemp5) + -0.35f) - fConst17 * (fConst17 * (fConst16 * fRec7[1] + fRec8[1]) + fConst13 * fRec7[1]);
			float fTemp7 = fRec7[1] + fConst21 * fTemp6;
			fRec7[0] = 2.0f * fTemp7 - fRec7[1];
			float fTemp8 = fRec8[1] + fConst16 * fTemp7;
			fRec8[0] = 2.0f * fTemp8 - fRec8[1];
			float fRec9 = fConst20 * fTemp6 + fConst17 * (fConst17 * fTemp8 + fConst22 * fTemp7);
			float fTemp9 = fRec9 - fConst10 * (fConst10 * (fConst9 * fRec4[1] + fRec5[1]) + fConst6 * fRec4[1]);
			float fTemp10 = fRec4[1] + fConst24 * fTemp9;
			fRec4[0] = 2.0f * fTemp10 - fRec4[1];
			float fTemp11 = fRec5[1] + fConst9 * fTemp10;
			fRec5[0] = 2.0f * fTemp11 - fRec5[1];
			float fRec6 = fConst23 * fTemp9 + fConst10 * (fConst10 * fTemp11 + fConst25 * fTemp10);
			float fTemp12 = fRec6 - fRec2[1];
			fRec2[0] = fRec2[1] + fConst29 * fTemp12;
			float fRec3 = fConst27 * fTemp12;
			float fTemp13 = fRec6 - fRec13[1];
			fRec13[0] = fRec13[1] + fConst29 * fTemp13;
			float fRec14 = fRec13[1] + fConst28 * fTemp13;
			output0[i0] = FAUSTFLOAT(fSlow30 * (fRec14 + fSlow29 * fRec3) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec11[1] = iRec11[0];
			fRec12[1] = fRec12[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fRec13[1] = fRec13[0];
		}
	}
};
dsp* makeFj_slap()    { return new Fj_slap(); }

class Fj_fretlessSIG0 {
  private:
	int iVec2[2];
	int iRec10[2];
  public:
	int getNumInputsFj_fretlessSIG0() {
		return 0;
	}
	int getNumOutputsFj_fretlessSIG0() {
		return 1;
	}
	void instanceInitFj_fretlessSIG0(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec2[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec10[l9] = 0;
		}
	}
	void fillFj_fretlessSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec10[0] = (iVec2[1] + iRec10[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec10[0]));
			iVec2[1] = iVec2[0];
			iRec10[1] = iRec10[0];
		}
	}
};
static Fj_fretlessSIG0* newFj_fretlessSIG0() { return (Fj_fretlessSIG0*)new Fj_fretlessSIG0(); }
static void deleteFj_fretlessSIG0(Fj_fretlessSIG0* dsp) { delete dsp; }
static float ftbl0Fj_fretlessSIG0[65536];
class Fj_fretless : public dsp {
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
	int iRec5[2];
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider0;
	float fConst5;
	int iRec8[2];
	float fRec7[4];
	float fConst6;
	float fRec9[2];
	float fConst7;
	int iConst11;
	int iConst12;
	int iRec11[2];
	int iRec12[2];
	FAUSTFLOAT fHslider1;
	float fVec3[2];
	FAUSTFLOAT fHslider2;
	float fConst13;
	float fRec13[2];
	FAUSTFLOAT fHslider3;
	int IOTA0;
	float fVec4[2];
	float fRec6[16384];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
 public:
	Fj_fretless() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fj_fretlessSIG0* sig0 = newFj_fretlessSIG0();
		sig0->instanceInitFj_fretlessSIG0(sample_rate);
		sig0->fillFj_fretlessSIG0(65536, ftbl0Fj_fretlessSIG0);
		deleteFj_fretlessSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.004f * fConst0);
		fConst3 = std::max<float>(1.0f, 0.05f * fConst0);
		fConst4 = 1.0f / fConst3;
		fConst5 = 3.1415927f / fConst0;
		fConst6 = std::exp(-(2.5e+02f / fConst0));
		fConst7 = 1.0f / std::max<float>(1.0f, 0.5f * fConst0);
		float fConst8 = 5.0f / fConst0;
		float fConst9 = 1.0737418e+09f * (fConst8 - std::rint(fConst8));
		float fConst10 = std::floor(fConst9);
		iConst11 = int(16777216.0f * (fConst9 - fConst10));
		iConst12 = int(fConst10);
		fConst13 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.05f);
		fHslider3 = FAUSTFLOAT(4.0f);
		fHslider4 = FAUSTFLOAT(0.8f);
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
			iRec5[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec8[l5] = 0;
		}
		for (int l6 = 0; l6 < 4; l6 = l6 + 1) {
			fRec7[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec9[l7] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec11[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec12[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec3[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec13[l13] = 0.0f;
		}
		IOTA0 = 0;
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fVec4[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 16384; l15 = l15 + 1) {
			fRec6[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec2[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec3[l17] = 0.0f;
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
	virtual Fj_fretless* clone() {
		return new Fj_fretless();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Slide", &fHslider2, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.002f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.000498f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.4f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0116f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Mwah time", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.00195f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->addHorizontalSlider("Mwah", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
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
		float fSlow5 = float(fHslider2);
		int iSlow6 = std::fabs(fSlow5) < 1.1920929e-07f;
		float fSlow7 = ((iSlow6) ? 0.0f : std::exp(-(fConst13 / ((iSlow6) ? 1.0f : fSlow5))));
		float fSlow8 = 0.5f * fSlow4;
		float fSlow9 = 1.0f / float(fHslider3);
		float fSlow10 = float(fHslider4);
		float fSlow11 = 1.3f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = fConst1 * float(iRec0[0]);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			iRec5[0] = (fSlow0 > fVec1[1]) + (fSlow0 <= fVec1[1]) * (iRec5[1] + (iRec5[1] > 0));
			float fTemp1 = float(iRec5[0]);
			float fTemp2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * (9e+02f * std::max<float>(0.0f, std::min<float>(fConst4 * fTemp1, fSlow3 * (fConst3 - fTemp1) + 1.0f)) + 5e+02f), 1.5676547f)));
			iRec8[0] = 1103515245 * iRec8[1] + 12345;
			fRec7[0] = 0.5221894f * fRec7[3] + 4.656613e-10f * float(iRec8[0]) + 2.494956f * fRec7[1] - 2.0172658f * fRec7[2];
			float fTemp3 = fSlow0 - fVec1[1];
			float fTemp4 = fTemp3 * float(fTemp3 > 0.0f);
			float fTemp5 = ((fTemp4 > fRec9[1]) ? 0.0f : fConst6);
			fRec9[0] = fTemp4 * (1.0f - fTemp5) + fRec9[1] * fTemp5;
			int iTemp6 = 1 - iVec0[1];
			int iTemp7 = iConst11 + iRec12[1];
			iRec11[0] = ((iTemp6) ? 0 : (iConst12 + iRec11[1] + (iTemp7 >> 24)) & 1073741823);
			iRec12[0] = ((iTemp6) ? 0 : iTemp7 & 16777215);
			fVec3[0] = fSlow4;
			fRec13[0] = fSlow7 * (std::min<float>(3.4028235e+38f, -(0.5f * (fSlow4 - fVec3[1]))) + fRec13[1]);
			float fTemp8 = (fSlow8 + fRec13[0]) * (0.004f * ftbl0Fj_fretlessSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec11[0] >> 6)), 65535))] * std::max<float>(0.0f, std::min<float>(fConst7 * fRec1[0], 1.0f) - fTemp0) + 1.0f);
			float fTemp9 = std::max<float>(3.0f, fConst0 / fTemp8 + -3.0f);
			float fTemp10 = fTemp9 + -1.499995f;
			int iTemp11 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fTemp10)));
			float fTemp12 = std::floor(fTemp10);
			float fTemp13 = fTemp9 + (-3.0f - fTemp12);
			float fTemp14 = fTemp9 + (-2.0f - fTemp12);
			float fTemp15 = fTemp9 + (-1.0f - fTemp12);
			float fTemp16 = fTemp9 - fTemp12;
			float fTemp17 = fTemp16 * fTemp15;
			float fTemp18 = fTemp17 * fTemp14;
			float fTemp19 = (fTemp9 + (-4.0f - fTemp12)) * (fTemp13 * (fTemp14 * (0.041666668f * fRec6[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp11)) + 1)) & 16383] * fTemp15 - 0.16666667f * fTemp16 * fRec6[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp11 + 1)) + 1)) & 16383]) + 0.25f * fTemp17 * fRec6[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp11 + 2)) + 1)) & 16383]) - 0.16666667f * fTemp18 * fRec6[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp11 + 3)) + 1)) & 16383]) + 0.041666668f * fTemp18 * fTemp13 * fRec6[(IOTA0 - (std::min<int>(8196, std::max<int>(0, iTemp11 + 4)) + 1)) & 16383];
			fVec4[0] = fTemp19;
			fRec6[IOTA0 & 16383] = (0.75f * fTemp19 + 0.25f * fVec4[1]) * std::pow(0.001f, fSlow9 / fTemp8) + 3.0f * fRec9[0] * (0.049922034f * fRec7[0] + 0.0506127f * fRec7[2] - (0.095993534f * fRec7[1] + 0.004408786f * fRec7[3]));
			float fTemp20 = fRec6[IOTA0 & 16383];
			float fTemp21 = fRec2[1] + fTemp2 * (fTemp20 + fRec2[1] * (-0.25f - fTemp2) - fRec3[1]) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp2 * (fTemp2 + 0.25f) + 1.0f));
			fRec2[0] = 2.0f * fTemp21 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fTemp2 * fTemp21) - fRec3[1];
			float fRec4 = fSlow10 * fTemp21;
			output0[i0] = FAUSTFLOAT(fSlow11 * (fTemp20 + fRec4) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fTemp0)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			iRec8[1] = iRec8[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec7[j0] = fRec7[j0 - 1];
			}
			fRec9[1] = fRec9[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			fVec3[1] = fVec3[0];
			fRec13[1] = fRec13[0];
			IOTA0 = IOTA0 + 1;
			fVec4[1] = fVec4[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFj_fretless()    { return new Fj_fretless(); }

/* link with : "" */
class Fj_mutebass : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	float fConst2;
	FAUSTFLOAT fHslider0;
	int iRec7[2];
	float fRec6[4];
	float fConst3;
	float fRec8[2];
	int IOTA0;
	FAUSTFLOAT fHslider1;
	float fConst4;
	FAUSTFLOAT fHslider2;
	float fVec1[2];
	FAUSTFLOAT fHslider3;
	float fRec5[16384];
	FAUSTFLOAT fHslider4;
	float fConst5;
	float fRec3[2];
	float fVec2[2];
	float fConst6;
	float fRec2[2];
	FAUSTFLOAT fHslider5;
 public:
	Fj_mutebass() {}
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
		fConst2 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
		fConst3 = std::exp(-(2.5e+02f / fConst0));
		fConst4 = 2.0f * fConst0;
		fConst5 = 3.1415927f / fConst0;
		fConst6 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.2f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.25f);
		fHslider3 = FAUSTFLOAT(0.35f);
		fHslider4 = FAUSTFLOAT(1.8e+03f);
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
			iRec7[l3] = 0;
		}
		for (int l4 = 0; l4 < 4; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec8[l5] = 0.0f;
		}
		IOTA0 = 0;
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 16384; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fVec2[l9] = 0.0f;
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
	virtual Fj_mutebass* clone() {
		return new Fj_mutebass();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.06f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.00144f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("Bright", &fHslider2, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider4, FAUSTFLOAT(1.8e+03f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(6e+03f), FAUSTFLOAT(5.7f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Valve", &fHslider0, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0008f));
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
		float fSlow3 = float(fHslider0);
		float fSlow4 = tanhf(fSlow3);
		float fSlow5 = float(fHslider1);
		float fSlow6 = float(fHslider2);
		float fSlow7 = std::max<float>(3.0f, fSlow6 + fConst4 / fSlow5 + -3.5f);
		float fSlow8 = fSlow7 + -1.499995f;
		int iSlow9 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow8)));
		int iSlow10 = std::min<int>(8196, std::max<int>(0, iSlow9 + 4)) + 1;
		float fSlow11 = std::floor(fSlow8);
		float fSlow12 = fSlow7 + (-3.0f - fSlow11);
		float fSlow13 = fSlow7 + (-2.0f - fSlow11);
		float fSlow14 = fSlow7 + (-1.0f - fSlow11);
		float fSlow15 = fSlow7 - fSlow11;
		float fSlow16 = fSlow15 * fSlow14;
		float fSlow17 = fSlow16 * fSlow13;
		float fSlow18 = 0.041666668f * fSlow17 * fSlow12;
		int iSlow19 = std::min<int>(8196, std::max<int>(0, iSlow9 + 3)) + 1;
		float fSlow20 = 0.16666667f * fSlow17;
		int iSlow21 = std::min<int>(8196, std::max<int>(0, iSlow9 + 2)) + 1;
		float fSlow22 = 0.25f * fSlow16;
		int iSlow23 = std::min<int>(8196, std::max<int>(0, iSlow9 + 1)) + 1;
		float fSlow24 = 0.16666667f * fSlow15;
		int iSlow25 = std::min<int>(8196, std::max<int>(0, iSlow9)) + 1;
		float fSlow26 = 0.041666668f * fSlow14;
		float fSlow27 = fSlow7 + (-4.0f - fSlow11);
		float fSlow28 = 1.0f - fSlow6;
		float fSlow29 = fSlow6 + 1.0f;
		float fSlow30 = 0.5f * std::pow(0.001f, 2.0f / (fSlow5 * float(fHslider3)));
		float fSlow31 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider4), 1.5676547f)));
		float fSlow32 = fSlow31 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow31 + 1.0f));
		float fSlow33 = 2.0f * fSlow32;
		float fSlow34 = 2.0f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec0[1] >= fSlow0);
			iRec7[0] = 1103515245 * iRec7[1] + 12345;
			fRec6[0] = 0.5221894f * fRec6[3] + 4.656613e-10f * float(iRec7[0]) + 2.494956f * fRec6[1] - 2.0172658f * fRec6[2];
			float fTemp0 = fSlow0 - fVec0[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec8[1]) ? 0.0f : fConst3);
			fRec8[0] = fTemp1 * (1.0f - fTemp2) + fRec8[1] * fTemp2;
			float fTemp3 = fSlow27 * (fSlow12 * (fSlow13 * (fSlow26 * fRec5[(IOTA0 - iSlow25) & 16383] - fSlow24 * fRec5[(IOTA0 - iSlow23) & 16383]) + fSlow22 * fRec5[(IOTA0 - iSlow21) & 16383]) - fSlow20 * fRec5[(IOTA0 - iSlow19) & 16383]) + fSlow18 * fRec5[(IOTA0 - iSlow10) & 16383];
			fVec1[0] = fTemp3;
			fRec5[IOTA0 & 16383] = fSlow30 * (fSlow29 * fTemp3 + fSlow28 * fVec1[1]) + 3.5f * fRec8[0] * (0.049922034f * fRec6[0] + 0.0506127f * fRec6[2] - (0.095993534f * fRec6[1] + 0.004408786f * fRec6[3]));
			float fTemp4 = fRec5[IOTA0 & 16383] - fRec3[1];
			fRec3[0] = fRec3[1] + fSlow33 * fTemp4;
			float fRec4 = fRec3[1] + fSlow32 * fTemp4;
			float fTemp5 = tanhf(fSlow3 + fRec4);
			fVec2[0] = fTemp5 - fSlow4;
			fRec2[0] = fConst6 * fRec2[1] + fTemp5 - fVec2[1] - fSlow4;
			output0[i0] = FAUSTFLOAT(fSlow34 * fRec2[0] * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec7[1] = iRec7[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec6[j0] = fRec6[j0 - 1];
			}
			fRec8[1] = fRec8[0];
			IOTA0 = IOTA0 + 1;
			fVec1[1] = fVec1[0];
			fRec3[1] = fRec3[0];
			fVec2[1] = fVec2[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFj_mutebass()    { return new Fj_mutebass(); }

static float Fj_synthbass_faustpower2_f(float value) {
	return value * value;
}
class Fj_synthbass : public dsp {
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
	float fConst3;
	FAUSTFLOAT fHslider1;
	float fConst4;
	FAUSTFLOAT fHslider2;
	float fConst5;
	int iRec5[2];
	int iRec6[2];
	float fVec2[2];
	float fConst6;
	int IOTA0;
	float fVec3[4096];
	float fConst7;
	FAUSTFLOAT fHslider3;
	int iRec7[2];
	int iRec8[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider4;
 public:
	Fj_synthbass() {}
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
		fConst1 = std::max<float>(1.0f, 0.015f * fConst0);
		fConst2 = 1.0f / fConst1;
		fConst3 = 0.05f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst4 = 3.1415927f / fConst0;
		fConst5 = 1.0f / fConst0;
		fConst6 = 0.25f * fConst0;
		fConst7 = 0.5f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(5e+02f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.7f);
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
			fVec2[l6] = 0.0f;
		}
		IOTA0 = 0;
		for (int l7 = 0; l7 < 4096; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec7[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec8[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec2[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec3[l11] = 0.0f;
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
	virtual Fj_synthbass* clone() {
		return new Fj_synthbass();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Under", &fHslider3, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider1, FAUSTFLOAT(5e+02f), FAUSTFLOAT(8e+01f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(3.92f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.03f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00397f));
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
		float fSlow4 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * float(fHslider1), 1.5676547f)));
		float fSlow5 = -0.6666667f - fSlow4;
		float fSlow6 = float(fHslider2);
		float fSlow7 = std::fabs(0.5f * fSlow6);
		float fSlow8 = fConst5 * fSlow7;
		float fSlow9 = std::max<float>(0.25f * fSlow6, 23.44895f);
		float fSlow10 = std::max<float>(2e+01f, std::fabs(fSlow9));
		float fSlow11 = fConst5 * fSlow10;
		float fSlow12 = 1.0737418e+09f * (fSlow11 - std::rint(fSlow11));
		float fSlow13 = std::floor(fSlow12);
		int iSlow14 = int(16777216.0f * (fSlow12 - fSlow13));
		int iSlow15 = int(fSlow13);
		float fSlow16 = fConst6 / fSlow10;
		float fSlow17 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst7 / fSlow9));
		int iSlow18 = int(fSlow17);
		int iSlow19 = iSlow18 + 1;
		float fSlow20 = std::floor(fSlow17);
		float fSlow21 = fSlow17 - fSlow20;
		float fSlow22 = fSlow20 + (1.0f - fSlow17);
		float fSlow23 = float(fHslider3);
		float fSlow24 = 1.0737418e+09f * (fSlow8 - std::floor(fSlow8));
		float fSlow25 = std::floor(fSlow24);
		int iSlow26 = int(16777216.0f * (fSlow24 - fSlow25));
		int iSlow27 = int(fSlow25);
		float fSlow28 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow7));
		float fSlow29 = fSlow4 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 * (fSlow4 + 0.6666667f) + 1.0f));
		float fSlow30 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow14 + iRec6[1];
			iRec5[0] = ((iTemp0) ? 0 : (iSlow15 + iRec5[1] + (iTemp1 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = Fj_synthbass_faustpower2_f(1.1920929e-07f * float(iRec5[0] >> 6) + -1.0f);
			fVec2[0] = fTemp2;
			float fTemp3 = fSlow16 * float(iVec0[1]) * (fTemp2 - fVec2[1]);
			fVec3[IOTA0 & 4095] = fTemp3;
			int iTemp4 = iSlow26 + iRec8[1];
			int iTemp5 = iSlow27 + iRec7[1] + (iTemp4 >> 24);
			iRec7[0] = iTemp5 & 1073741823;
			iRec8[0] = iTemp4 & 16777215;
			int iRec9 = iTemp5;
			float fTemp6 = float(iRec9 & 1073741823);
			float fTemp7 = fRec2[1] + fSlow29 * (0.5f * (2.0f * ((iRec9 > 1073741823) ? fSlow28 * fTemp6 + 1.0f : 9.313226e-10f * fTemp6) + fSlow23 * (fTemp3 - (fSlow22 * fVec3[(IOTA0 - iSlow18) & 4095] + fSlow21 * fVec3[(IOTA0 - iSlow19) & 4095])) + -1.0f - fSlow8) + fSlow5 * fRec2[1] - fRec3[1]);
			fRec2[0] = 2.0f * fTemp7 - fRec2[1];
			float fTemp8 = fRec3[1] + fSlow4 * fTemp7;
			fRec3[0] = 2.0f * fTemp8 - fRec3[1];
			float fRec4 = fTemp8;
			output0[i0] = FAUSTFLOAT(fSlow30 * fRec4 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], std::max<float>(fConst3 * (fConst1 - fRec1[0]) + 1.0f, 0.95f)) * (1.0f - fSlow2 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			fVec2[1] = fVec2[0];
			IOTA0 = IOTA0 + 1;
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFj_synthbass()    { return new Fj_synthbass(); }
