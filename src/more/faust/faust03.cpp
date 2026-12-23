// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

static float Ffi_elec_faustpower2_f(float value) {
	return value * value;
}
class Ffi_elec : public dsp {
 private:
	int IOTA0;
	int fSampleRate;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	float fRec25[3];
	float fRec29[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec30[2];
	float fConst4;
	float fConst5;
	int iRec34[2];
	float fRec31[2];
	float fRec32[2];
	FAUSTFLOAT fHslider2;
	float fRec35[4];
	float fRec36[2048];
	float fVec1[2];
	float fVec2[4];
	float fRec37[2];
	float fVec3[2048];
	float fRec21[2];
	float fRec17[2];
	float fRec13[2048];
	float fRec15[2];
	float fRec11[4];
	float fRec6[2];
	float fRec2[2048];
	float fRec0[2];
 public:
	Ffi_elec() {}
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
		fConst1 = 0.00882353f * fConst0 + 4.0f;
		fConst2 = 5815.7896f / fConst0;
		fConst3 = 0.0014705883f * fConst0;
		fConst4 = 0.002f * fConst0;
		fConst5 = 15.707963f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.8f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 3; l0 = l0 + 1) {
			fRec25[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec29[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec30[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec34[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec31[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec32[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 4; l7 = l7 + 1) {
			fRec35[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2048; l8 = l8 + 1) {
			fRec36[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fVec1[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 4; l10 = l10 + 1) {
			fVec2[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec37[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2048; l12 = l12 + 1) {
			fVec3[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec21[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec17[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2048; l15 = l15 + 1) {
			fRec13[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec15[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 4; l17 = l17 + 1) {
			fRec11[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec6[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2048; l19 = l19 + 1) {
			fRec2[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec0[l20] = 0.0f;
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
	virtual Ffi_elec* clone() {
		return new Ffi_elec();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Pick at", &fHslider0, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.0009f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = 3.4e+02f / fSlow1 - fConst2;
		float fSlow3 = fConst3 * fSlow2 * (1.0f - fSlow0);
		float fSlow4 = fSlow3 + -1.499995f;
		int iSlow5 = int(std::min<float>(fConst1, std::max<float>(-4.0f, fSlow4)));
		int iSlow6 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 4))));
		int iSlow7 = iSlow6 + 1;
		float fSlow8 = std::floor(fSlow4);
		float fSlow9 = fSlow3 + (-3.0f - fSlow8);
		float fSlow10 = fSlow3 + (-2.0f - fSlow8);
		float fSlow11 = fSlow3 + (-1.0f - fSlow8);
		float fSlow12 = fSlow3 - fSlow8;
		float fSlow13 = fSlow12 * fSlow11;
		float fSlow14 = fSlow13 * fSlow10;
		float fSlow15 = 0.041666668f * fSlow14 * fSlow9;
		int iSlow16 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 3))));
		int iSlow17 = iSlow16 + 1;
		float fSlow18 = 0.16666667f * fSlow14;
		int iSlow19 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 2))));
		int iSlow20 = iSlow19 + 1;
		float fSlow21 = 0.25f * fSlow13;
		int iSlow22 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 1))));
		int iSlow23 = iSlow22 + 1;
		float fSlow24 = 0.16666667f * fSlow12;
		int iSlow25 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5))));
		int iSlow26 = iSlow25 + 1;
		float fSlow27 = 0.041666668f * fSlow11;
		float fSlow28 = fSlow3 + (-4.0f - fSlow8);
		float fSlow29 = float(fButton0);
		float fSlow30 = 1.0f / std::max<float>(1.0f, fConst4 * Ffi_elec_faustpower2_f(1.0f - 0.0005f * fSlow1));
		float fSlow31 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * fSlow1, 1.5676547f)));
		float fSlow32 = fSlow31 + 1.4142135f;
		float fSlow33 = fSlow31 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow31 * fSlow32 + 1.0f));
		float fSlow34 = 2.0f * fSlow33;
		float fSlow35 = 2.0f * fSlow31;
		float fSlow36 = float(fHslider2);
		float fSlow37 = fConst3 * fSlow0 * fSlow2;
		float fSlow38 = fSlow37 + -1.499995f;
		int iSlow39 = int(std::min<float>(fConst1, std::max<float>(-4.0f, fSlow38)));
		int iSlow40 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 4))));
		int iSlow41 = iSlow40 + 2;
		float fSlow42 = std::floor(fSlow38);
		float fSlow43 = fSlow37 + (-3.0f - fSlow42);
		float fSlow44 = fSlow37 + (-2.0f - fSlow42);
		float fSlow45 = fSlow37 + (-1.0f - fSlow42);
		float fSlow46 = fSlow37 - fSlow42;
		float fSlow47 = fSlow46 * fSlow45;
		float fSlow48 = fSlow47 * fSlow44;
		float fSlow49 = 0.041666668f * fSlow48 * fSlow43;
		int iSlow50 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 3))));
		int iSlow51 = iSlow50 + 2;
		float fSlow52 = 0.16666667f * fSlow48;
		int iSlow53 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 2))));
		int iSlow54 = iSlow53 + 2;
		float fSlow55 = 0.25f * fSlow47;
		int iSlow56 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 1))));
		int iSlow57 = iSlow56 + 2;
		float fSlow58 = 0.16666667f * fSlow46;
		int iSlow59 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39))));
		int iSlow60 = iSlow59 + 2;
		float fSlow61 = 0.041666668f * fSlow45;
		float fSlow62 = fSlow37 + (-4.0f - fSlow42);
		int iSlow63 = iSlow40 + 1;
		int iSlow64 = iSlow50 + 1;
		int iSlow65 = iSlow53 + 1;
		int iSlow66 = iSlow56 + 1;
		int iSlow67 = iSlow59 + 1;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fRec10 = -(0.9973053f * (0.9f * fRec11[2] + 0.05f * (fRec11[1] + fRec11[3])));
			fRec25[0] = fSlow28 * (fSlow9 * (fSlow10 * (fSlow27 * fRec2[(IOTA0 - iSlow26) & 2047] - fSlow24 * fRec2[(IOTA0 - iSlow23) & 2047]) + fSlow21 * fRec2[(IOTA0 - iSlow20) & 2047]) - fSlow18 * fRec2[(IOTA0 - iSlow17) & 2047]) + fSlow15 * fRec2[(IOTA0 - iSlow7) & 2047];
			fRec29[0] = 0.05f * (fRec29[1] + std::min<float>(3.4028235e+38f, fRec25[2] - fRec25[1]));
			float fRec26 = fRec29[0] + fRec25[1];
			fVec0[0] = fSlow29;
			iRec30[0] = (iRec30[1] + (iRec30[1] > 0)) * (fSlow29 <= fVec0[1]) + (fSlow29 > fVec0[1]);
			float fTemp0 = fSlow30 * float(iRec30[0]);
			iRec34[0] = 1103515245 * iRec34[1] + 12345;
			float fTemp1 = 4.656613e-10f * float(iRec34[0]);
			float fTemp2 = fTemp1 - (fSlow32 * fRec31[1] + fRec32[1]);
			fRec31[0] = fRec31[1] + fSlow34 * fTemp2;
			float fTemp3 = fRec31[1] + fSlow33 * fTemp2;
			fRec32[0] = fRec32[1] + fSlow35 * fTemp3;
			float fRec33 = fRec32[1] + fSlow31 * fTemp3;
			float fTemp4 = fSlow36 * fRec33 * std::max<float>(0.0f, std::min<float>(fTemp0, 2.0f - fTemp0));
			fRec35[0] = fRec0[1];
			fRec36[IOTA0 & 2047] = -(0.9973053f * (0.9f * fRec35[2] + 0.05f * (fRec35[1] + fRec35[3])));
			fVec1[0] = fSlow62 * (fSlow43 * (fSlow44 * (fSlow61 * fRec36[(IOTA0 - iSlow60) & 2047] - fSlow58 * fRec36[(IOTA0 - iSlow57) & 2047]) + fSlow55 * fRec36[(IOTA0 - iSlow54) & 2047]) - fSlow52 * fRec36[(IOTA0 - iSlow51) & 2047]) + fSlow49 * fRec36[(IOTA0 - iSlow41) & 2047];
			float fTemp5 = fVec1[1] + fTemp4;
			fVec2[0] = fTemp5;
			fRec37[0] = 0.05f * (fRec37[1] + std::min<float>(3.4028235e+38f, fVec2[3] - fVec2[2]));
			float fTemp6 = fRec37[0] + fVec2[2];
			fVec3[IOTA0 & 2047] = fTemp6;
			float fRec27 = fSlow28 * (fSlow9 * (fSlow10 * (fSlow27 * fVec3[(IOTA0 - iSlow25) & 2047] - fSlow24 * fVec3[(IOTA0 - iSlow22) & 2047]) + fSlow21 * fVec3[(IOTA0 - iSlow19) & 2047]) - fSlow18 * fVec3[(IOTA0 - iSlow16) & 2047]) + fSlow15 * fVec3[(IOTA0 - iSlow6) & 2047];
			float fRec28 = fVec2[1] + fRec21[1];
			fRec21[0] = fRec26;
			float fRec22 = fRec21[1];
			float fRec23 = fRec27;
			float fRec24 = fRec28;
			fRec17[0] = fRec22;
			float fRec18 = fTemp4 + fRec17[1];
			float fRec19 = fRec23;
			float fRec20 = fRec24;
			fRec13[IOTA0 & 2047] = fRec18;
			float fRec14 = fSlow62 * (fSlow43 * (fSlow44 * (fSlow61 * fRec13[(IOTA0 - iSlow67) & 2047] - fSlow58 * fRec13[(IOTA0 - iSlow66) & 2047]) + fSlow55 * fRec13[(IOTA0 - iSlow65) & 2047]) - fSlow52 * fRec13[(IOTA0 - iSlow64) & 2047]) + fSlow49 * fRec13[(IOTA0 - iSlow63) & 2047];
			fRec15[0] = fRec19;
			float fRec16 = fRec20;
			fRec11[0] = fRec15[1];
			float fRec12 = fRec16;
			fRec6[0] = fRec10;
			float fRec7 = fRec6[1];
			float fRec8 = fRec11[0];
			float fRec9 = fRec12;
			fRec2[IOTA0 & 2047] = fRec7;
			float fRec3 = fRec14;
			float fRec4 = fRec8;
			float fRec5 = fRec9;
			fRec0[0] = fRec3;
			float fRec1 = fRec5;
			output0[i0] = FAUSTFLOAT(1.2f * fRec1);
			IOTA0 = IOTA0 + 1;
			fRec25[2] = fRec25[1];
			fRec25[1] = fRec25[0];
			fRec29[1] = fRec29[0];
			fVec0[1] = fVec0[0];
			iRec30[1] = iRec30[0];
			iRec34[1] = iRec34[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec35[j0] = fRec35[j0 - 1];
			}
			fVec1[1] = fVec1[0];
			for (int j1 = 3; j1 > 0; j1 = j1 - 1) {
				fVec2[j1] = fVec2[j1 - 1];
			}
			fRec37[1] = fRec37[0];
			fRec21[1] = fRec21[0];
			fRec17[1] = fRec17[0];
			fRec15[1] = fRec15[0];
			for (int j2 = 3; j2 > 0; j2 = j2 - 1) {
				fRec11[j2] = fRec11[j2 - 1];
			}
			fRec6[1] = fRec6[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFfi_elec()    { return new Ffi_elec(); }

static float Ffi_steel_faustpower2_f(float value) {
	return value * value;
}
class Ffi_steel : public dsp {
 private:
	int iRec10[2];
	int IOTA0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst3;
	float fRec22[3];
	float fRec25[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec26[2];
	float fConst4;
	float fConst5;
	int iRec30[2];
	float fRec27[2];
	float fRec28[2];
	FAUSTFLOAT fHslider2;
	float fRec31[4];
	float fRec32[2048];
	float fVec1[2];
	float fVec2[3];
	float fRec33[2];
	float fVec3[2048];
	float fRec19[2];
	float fRec16[2048];
	float fRec18[2];
	float fRec15[4];
	int iRec6[2];
	float fRec2[2048];
	float fRec0[2];
 public:
	Ffi_steel() {}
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
		fConst1 = 0.00882353f * fConst0 + 4.0f;
		fConst2 = 4795.7896f / fConst0;
		fConst3 = 0.0014705883f * fConst0;
		fConst4 = 0.002f * fConst0;
		fConst5 = 15.707963f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec10[l0] = 0;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 3; l1 = l1 + 1) {
			fRec22[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec25[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec26[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec30[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec27[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec28[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 4; l8 = l8 + 1) {
			fRec31[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2048; l9 = l9 + 1) {
			fRec32[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec1[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 3; l11 = l11 + 1) {
			fVec2[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec33[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2048; l13 = l13 + 1) {
			fVec3[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec19[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2048; l15 = l15 + 1) {
			fRec16[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec18[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 4; l17 = l17 + 1) {
			fRec15[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec6[l18] = 0;
		}
		for (int l19 = 0; l19 < 2048; l19 = l19 + 1) {
			fRec2[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec0[l20] = 0.0f;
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
	virtual Ffi_steel* clone() {
		return new Ffi_steel();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Pick at", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.0009f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 3.4e+02f / fSlow0 - fConst2;
		float fSlow2 = float(fHslider1);
		float fSlow3 = fConst3 * (1.0f - fSlow2) * fSlow1;
		float fSlow4 = fSlow3 + -1.499995f;
		int iSlow5 = int(std::min<float>(fConst1, std::max<float>(-4.0f, fSlow4)));
		int iSlow6 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 4))));
		int iSlow7 = iSlow6 + 1;
		float fSlow8 = std::floor(fSlow4);
		float fSlow9 = fSlow3 + (-3.0f - fSlow8);
		float fSlow10 = fSlow3 + (-2.0f - fSlow8);
		float fSlow11 = fSlow3 + (-1.0f - fSlow8);
		float fSlow12 = fSlow3 - fSlow8;
		float fSlow13 = fSlow12 * fSlow11;
		float fSlow14 = fSlow13 * fSlow10;
		float fSlow15 = 0.041666668f * fSlow14 * fSlow9;
		int iSlow16 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 3))));
		int iSlow17 = iSlow16 + 1;
		float fSlow18 = 0.16666667f * fSlow14;
		int iSlow19 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 2))));
		int iSlow20 = iSlow19 + 1;
		float fSlow21 = 0.25f * fSlow13;
		int iSlow22 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 1))));
		int iSlow23 = iSlow22 + 1;
		float fSlow24 = 0.16666667f * fSlow12;
		int iSlow25 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5))));
		int iSlow26 = iSlow25 + 1;
		float fSlow27 = 0.041666668f * fSlow11;
		float fSlow28 = fSlow3 + (-4.0f - fSlow8);
		float fSlow29 = float(fButton0);
		float fSlow30 = 1.0f / std::max<float>(1.0f, fConst4 * Ffi_steel_faustpower2_f(1.0f - 0.00033333333f * fSlow0));
		float fSlow31 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * fSlow0, 1.5676547f)));
		float fSlow32 = fSlow31 + 1.4142135f;
		float fSlow33 = fSlow31 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow31 * fSlow32 + 1.0f));
		float fSlow34 = 2.0f * fSlow33;
		float fSlow35 = 2.0f * fSlow31;
		float fSlow36 = float(fHslider2);
		float fSlow37 = fConst3 * fSlow2 * fSlow1;
		float fSlow38 = fSlow37 + -1.499995f;
		int iSlow39 = int(std::min<float>(fConst1, std::max<float>(-4.0f, fSlow38)));
		int iSlow40 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 4))));
		int iSlow41 = iSlow40 + 2;
		float fSlow42 = std::floor(fSlow38);
		float fSlow43 = fSlow37 + (-3.0f - fSlow42);
		float fSlow44 = fSlow37 + (-2.0f - fSlow42);
		float fSlow45 = fSlow37 + (-1.0f - fSlow42);
		float fSlow46 = fSlow37 - fSlow42;
		float fSlow47 = fSlow46 * fSlow45;
		float fSlow48 = fSlow47 * fSlow44;
		float fSlow49 = 0.041666668f * fSlow48 * fSlow43;
		int iSlow50 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 3))));
		int iSlow51 = iSlow50 + 2;
		float fSlow52 = 0.16666667f * fSlow48;
		int iSlow53 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 2))));
		int iSlow54 = iSlow53 + 2;
		float fSlow55 = 0.25f * fSlow47;
		int iSlow56 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 1))));
		int iSlow57 = iSlow56 + 2;
		float fSlow58 = 0.16666667f * fSlow46;
		int iSlow59 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39))));
		int iSlow60 = iSlow59 + 2;
		float fSlow61 = 0.041666668f * fSlow45;
		float fSlow62 = fSlow37 + (-4.0f - fSlow42);
		int iSlow63 = iSlow40 + 1;
		int iSlow64 = iSlow50 + 1;
		int iSlow65 = iSlow53 + 1;
		int iSlow66 = iSlow56 + 1;
		int iSlow67 = iSlow59 + 1;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iRec10[0] = 0;
			int iRec11 = iRec10[1];
			float fRec14 = float(iRec6[1]) - 0.9978437f * (0.7f * fRec15[2] + 0.15f * (fRec15[1] + fRec15[3]));
			fRec22[0] = fSlow28 * (fSlow9 * (fSlow10 * (fSlow27 * fRec2[(IOTA0 - iSlow26) & 2047] - fSlow24 * fRec2[(IOTA0 - iSlow23) & 2047]) + fSlow21 * fRec2[(IOTA0 - iSlow20) & 2047]) - fSlow18 * fRec2[(IOTA0 - iSlow17) & 2047]) + fSlow15 * fRec2[(IOTA0 - iSlow7) & 2047];
			fRec25[0] = 0.05f * (fRec25[1] + std::min<float>(3.4028235e+38f, fRec22[2] - fRec22[1]));
			float fRec23 = fRec25[0] + fRec22[1];
			fVec0[0] = fSlow29;
			iRec26[0] = (iRec26[1] + (iRec26[1] > 0)) * (fSlow29 <= fVec0[1]) + (fSlow29 > fVec0[1]);
			float fTemp0 = fSlow30 * float(iRec26[0]);
			iRec30[0] = 1103515245 * iRec30[1] + 12345;
			float fTemp1 = 4.656613e-10f * float(iRec30[0]);
			float fTemp2 = fTemp1 - (fSlow32 * fRec27[1] + fRec28[1]);
			fRec27[0] = fRec27[1] + fSlow34 * fTemp2;
			float fTemp3 = fRec27[1] + fSlow33 * fTemp2;
			fRec28[0] = fRec28[1] + fSlow35 * fTemp3;
			float fRec29 = fRec28[1] + fSlow31 * fTemp3;
			float fTemp4 = fSlow36 * fRec29 * std::max<float>(0.0f, std::min<float>(fTemp0, 2.0f - fTemp0));
			fRec31[0] = fRec0[1];
			fRec32[IOTA0 & 2047] = -(0.9978437f * (0.7f * fRec31[2] + 0.15f * (fRec31[1] + fRec31[3])));
			fVec1[0] = fSlow62 * (fSlow43 * (fSlow44 * (fSlow61 * fRec32[(IOTA0 - iSlow60) & 2047] - fSlow58 * fRec32[(IOTA0 - iSlow57) & 2047]) + fSlow55 * fRec32[(IOTA0 - iSlow54) & 2047]) - fSlow52 * fRec32[(IOTA0 - iSlow51) & 2047]) + fSlow49 * fRec32[(IOTA0 - iSlow41) & 2047];
			float fTemp5 = fVec1[1] + fTemp4;
			fVec2[0] = fTemp5;
			fRec33[0] = 0.05f * (fRec33[1] + std::min<float>(3.4028235e+38f, fVec2[2] - fVec2[1]));
			float fTemp6 = fRec33[0] + fVec2[1];
			fVec3[IOTA0 & 2047] = fTemp6;
			float fRec24 = fSlow28 * (fSlow9 * (fSlow10 * (fSlow27 * fVec3[(IOTA0 - iSlow25) & 2047] - fSlow24 * fVec3[(IOTA0 - iSlow22) & 2047]) + fSlow21 * fVec3[(IOTA0 - iSlow19) & 2047]) - fSlow18 * fVec3[(IOTA0 - iSlow16) & 2047]) + fSlow15 * fVec3[(IOTA0 - iSlow6) & 2047];
			fRec19[0] = fRec23;
			float fRec20 = fTemp4 + fRec19[1];
			float fRec21 = fRec24;
			fRec16[IOTA0 & 2047] = fRec20;
			float fRec17 = fSlow62 * (fSlow43 * (fSlow44 * (fSlow61 * fRec16[(IOTA0 - iSlow67) & 2047] - fSlow58 * fRec16[(IOTA0 - iSlow66) & 2047]) + fSlow55 * fRec16[(IOTA0 - iSlow65) & 2047]) - fSlow52 * fRec16[(IOTA0 - iSlow64) & 2047]) + fSlow49 * fRec16[(IOTA0 - iSlow63) & 2047];
			fRec18[0] = fRec21;
			fRec15[0] = fRec18[1];
			float fRec12 = fRec15[1];
			float fRec13 = fRec15[1];
			iRec6[0] = iRec11;
			float fRec7 = fRec14;
			float fRec8 = fRec12;
			float fRec9 = fRec13;
			fRec2[IOTA0 & 2047] = fRec7;
			float fRec3 = fRec17;
			float fRec4 = fRec8;
			float fRec5 = fRec9;
			fRec0[0] = fRec3;
			float fRec1 = fRec5;
			output0[i0] = FAUSTFLOAT(1.5f * fRec1);
			iRec10[1] = iRec10[0];
			IOTA0 = IOTA0 + 1;
			fRec22[2] = fRec22[1];
			fRec22[1] = fRec22[0];
			fRec25[1] = fRec25[0];
			fVec0[1] = fVec0[0];
			iRec26[1] = iRec26[0];
			iRec30[1] = iRec30[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec31[j0] = fRec31[j0 - 1];
			}
			fVec1[1] = fVec1[0];
			fVec2[2] = fVec2[1];
			fVec2[1] = fVec2[0];
			fRec33[1] = fRec33[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			for (int j1 = 3; j1 > 0; j1 = j1 - 1) {
				fRec15[j1] = fRec15[j1 - 1];
			}
			iRec6[1] = iRec6[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFfi_steel()    { return new Ffi_steel(); }

static float Ffi_nylon_faustpower2_f(float value) {
	return value * value;
}
class Ffi_nylon : public dsp {
 private:
	int iRec10[2];
	int IOTA0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst3;
	float fRec22[3];
	float fRec25[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec26[2];
	float fConst4;
	float fConst5;
	int iRec30[2];
	float fRec27[2];
	float fRec28[2];
	FAUSTFLOAT fHslider2;
	float fRec31[4];
	float fRec32[2048];
	float fVec1[2];
	float fVec2[3];
	float fRec33[2];
	float fVec3[2048];
	float fRec19[2];
	float fRec16[2048];
	float fRec18[2];
	float fRec15[4];
	int iRec6[2];
	float fRec2[2048];
	float fRec0[2];
 public:
	Ffi_nylon() {}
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
		fConst1 = 0.00882353f * fConst0 + 4.0f;
		fConst2 = 5213.3335f / fConst0;
		fConst3 = 0.0014705883f * fConst0;
		fConst4 = 0.002f * fConst0;
		fConst5 = 15.707963f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec10[l0] = 0;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 3; l1 = l1 + 1) {
			fRec22[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec25[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec0[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec26[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec30[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec27[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec28[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 4; l8 = l8 + 1) {
			fRec31[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2048; l9 = l9 + 1) {
			fRec32[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec1[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 3; l11 = l11 + 1) {
			fVec2[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec33[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2048; l13 = l13 + 1) {
			fVec3[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec19[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2048; l15 = l15 + 1) {
			fRec16[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec18[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 4; l17 = l17 + 1) {
			fRec15[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec6[l18] = 0;
		}
		for (int l19 = 0; l19 < 2048; l19 = l19 + 1) {
			fRec2[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec0[l20] = 0.0f;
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
	virtual Ffi_nylon* clone() {
		return new Ffi_nylon();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Pick at", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.0009f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 3.4e+02f / fSlow0 - fConst2;
		float fSlow2 = float(fHslider1);
		float fSlow3 = fConst3 * (1.0f - fSlow2) * fSlow1;
		float fSlow4 = fSlow3 + -1.499995f;
		int iSlow5 = int(std::min<float>(fConst1, std::max<float>(-4.0f, fSlow4)));
		int iSlow6 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 4))));
		int iSlow7 = iSlow6 + 1;
		float fSlow8 = std::floor(fSlow4);
		float fSlow9 = fSlow3 + (-3.0f - fSlow8);
		float fSlow10 = fSlow3 + (-2.0f - fSlow8);
		float fSlow11 = fSlow3 + (-1.0f - fSlow8);
		float fSlow12 = fSlow3 - fSlow8;
		float fSlow13 = fSlow12 * fSlow11;
		float fSlow14 = fSlow13 * fSlow10;
		float fSlow15 = 0.041666668f * fSlow14 * fSlow9;
		int iSlow16 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 3))));
		int iSlow17 = iSlow16 + 1;
		float fSlow18 = 0.16666667f * fSlow14;
		int iSlow19 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 2))));
		int iSlow20 = iSlow19 + 1;
		float fSlow21 = 0.25f * fSlow13;
		int iSlow22 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5 + 1))));
		int iSlow23 = iSlow22 + 1;
		float fSlow24 = 0.16666667f * fSlow12;
		int iSlow25 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow5))));
		int iSlow26 = iSlow25 + 1;
		float fSlow27 = 0.041666668f * fSlow11;
		float fSlow28 = fSlow3 + (-4.0f - fSlow8);
		float fSlow29 = float(fButton0);
		float fSlow30 = 1.0f / std::max<float>(1.0f, fConst4 * Ffi_nylon_faustpower2_f(1.0f - 0.00033333333f * fSlow0));
		float fSlow31 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * fSlow0, 1.5676547f)));
		float fSlow32 = fSlow31 + 1.4142135f;
		float fSlow33 = fSlow31 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow31 * fSlow32 + 1.0f));
		float fSlow34 = 2.0f * fSlow33;
		float fSlow35 = 2.0f * fSlow31;
		float fSlow36 = float(fHslider2);
		float fSlow37 = fConst3 * fSlow2 * fSlow1;
		float fSlow38 = fSlow37 + -1.499995f;
		int iSlow39 = int(std::min<float>(fConst1, std::max<float>(-4.0f, fSlow38)));
		int iSlow40 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 4))));
		int iSlow41 = iSlow40 + 2;
		float fSlow42 = std::floor(fSlow38);
		float fSlow43 = fSlow37 + (-3.0f - fSlow42);
		float fSlow44 = fSlow37 + (-2.0f - fSlow42);
		float fSlow45 = fSlow37 + (-1.0f - fSlow42);
		float fSlow46 = fSlow37 - fSlow42;
		float fSlow47 = fSlow46 * fSlow45;
		float fSlow48 = fSlow47 * fSlow44;
		float fSlow49 = 0.041666668f * fSlow48 * fSlow43;
		int iSlow50 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 3))));
		int iSlow51 = iSlow50 + 2;
		float fSlow52 = 0.16666667f * fSlow48;
		int iSlow53 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 2))));
		int iSlow54 = iSlow53 + 2;
		float fSlow55 = 0.25f * fSlow47;
		int iSlow56 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39 + 1))));
		int iSlow57 = iSlow56 + 2;
		float fSlow58 = 0.16666667f * fSlow46;
		int iSlow59 = int(std::min<float>(fConst1, float(std::max<int>(0, iSlow39))));
		int iSlow60 = iSlow59 + 2;
		float fSlow61 = 0.041666668f * fSlow45;
		float fSlow62 = fSlow37 + (-4.0f - fSlow42);
		int iSlow63 = iSlow40 + 1;
		int iSlow64 = iSlow50 + 1;
		int iSlow65 = iSlow53 + 1;
		int iSlow66 = iSlow56 + 1;
		int iSlow67 = iSlow59 + 1;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iRec10[0] = 0;
			int iRec11 = iRec10[1];
			float fRec14 = float(iRec6[1]) - 0.9978437f * (0.7f * fRec15[2] + 0.15f * (fRec15[1] + fRec15[3]));
			fRec22[0] = fSlow28 * (fSlow9 * (fSlow10 * (fSlow27 * fRec2[(IOTA0 - iSlow26) & 2047] - fSlow24 * fRec2[(IOTA0 - iSlow23) & 2047]) + fSlow21 * fRec2[(IOTA0 - iSlow20) & 2047]) - fSlow18 * fRec2[(IOTA0 - iSlow17) & 2047]) + fSlow15 * fRec2[(IOTA0 - iSlow7) & 2047];
			fRec25[0] = 0.4f * (fRec25[1] + std::min<float>(3.4028235e+38f, fRec22[2] - fRec22[1]));
			float fRec23 = fRec25[0] + fRec22[1];
			fVec0[0] = fSlow29;
			iRec26[0] = (iRec26[1] + (iRec26[1] > 0)) * (fSlow29 <= fVec0[1]) + (fSlow29 > fVec0[1]);
			float fTemp0 = fSlow30 * float(iRec26[0]);
			iRec30[0] = 1103515245 * iRec30[1] + 12345;
			float fTemp1 = 4.656613e-10f * float(iRec30[0]);
			float fTemp2 = fTemp1 - (fSlow32 * fRec27[1] + fRec28[1]);
			fRec27[0] = fRec27[1] + fSlow34 * fTemp2;
			float fTemp3 = fRec27[1] + fSlow33 * fTemp2;
			fRec28[0] = fRec28[1] + fSlow35 * fTemp3;
			float fRec29 = fRec28[1] + fSlow31 * fTemp3;
			float fTemp4 = fSlow36 * fRec29 * std::max<float>(0.0f, std::min<float>(fTemp0, 2.0f - fTemp0));
			fRec31[0] = fRec0[1];
			fRec32[IOTA0 & 2047] = -(0.9978437f * (0.7f * fRec31[2] + 0.15f * (fRec31[1] + fRec31[3])));
			fVec1[0] = fSlow62 * (fSlow43 * (fSlow44 * (fSlow61 * fRec32[(IOTA0 - iSlow60) & 2047] - fSlow58 * fRec32[(IOTA0 - iSlow57) & 2047]) + fSlow55 * fRec32[(IOTA0 - iSlow54) & 2047]) - fSlow52 * fRec32[(IOTA0 - iSlow51) & 2047]) + fSlow49 * fRec32[(IOTA0 - iSlow41) & 2047];
			float fTemp5 = fVec1[1] + fTemp4;
			fVec2[0] = fTemp5;
			fRec33[0] = 0.4f * (fRec33[1] + std::min<float>(3.4028235e+38f, fVec2[2] - fVec2[1]));
			float fTemp6 = fRec33[0] + fVec2[1];
			fVec3[IOTA0 & 2047] = fTemp6;
			float fRec24 = fSlow28 * (fSlow9 * (fSlow10 * (fSlow27 * fVec3[(IOTA0 - iSlow25) & 2047] - fSlow24 * fVec3[(IOTA0 - iSlow22) & 2047]) + fSlow21 * fVec3[(IOTA0 - iSlow19) & 2047]) - fSlow18 * fVec3[(IOTA0 - iSlow16) & 2047]) + fSlow15 * fVec3[(IOTA0 - iSlow6) & 2047];
			fRec19[0] = fRec23;
			float fRec20 = fTemp4 + fRec19[1];
			float fRec21 = fRec24;
			fRec16[IOTA0 & 2047] = fRec20;
			float fRec17 = fSlow62 * (fSlow43 * (fSlow44 * (fSlow61 * fRec16[(IOTA0 - iSlow67) & 2047] - fSlow58 * fRec16[(IOTA0 - iSlow66) & 2047]) + fSlow55 * fRec16[(IOTA0 - iSlow65) & 2047]) - fSlow52 * fRec16[(IOTA0 - iSlow64) & 2047]) + fSlow49 * fRec16[(IOTA0 - iSlow63) & 2047];
			fRec18[0] = fRec21;
			fRec15[0] = fRec18[1];
			float fRec12 = fRec15[1];
			float fRec13 = fRec15[1];
			iRec6[0] = iRec11;
			float fRec7 = fRec14;
			float fRec8 = fRec12;
			float fRec9 = fRec13;
			fRec2[IOTA0 & 2047] = fRec7;
			float fRec3 = fRec17;
			float fRec4 = fRec8;
			float fRec5 = fRec9;
			fRec0[0] = fRec3;
			float fRec1 = fRec5;
			output0[i0] = FAUSTFLOAT(1.5f * fRec1);
			iRec10[1] = iRec10[0];
			IOTA0 = IOTA0 + 1;
			fRec22[2] = fRec22[1];
			fRec22[1] = fRec22[0];
			fRec25[1] = fRec25[0];
			fVec0[1] = fVec0[0];
			iRec26[1] = iRec26[0];
			iRec30[1] = iRec30[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec31[j0] = fRec31[j0 - 1];
			}
			fVec1[1] = fVec1[0];
			fVec2[2] = fVec2[1];
			fVec2[1] = fVec2[0];
			fRec33[1] = fRec33[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			for (int j1 = 3; j1 > 0; j1 = j1 - 1) {
				fRec15[j1] = fRec15[j1 - 1];
			}
			iRec6[1] = iRec6[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFfi_nylon()    { return new Ffi_nylon(); }

/* link with : "" */
static float Ffi_morph_faustpower2_f(float value) {
	return value * value;
}
class Ffi_morph : public dsp {
 private:
	int iRec14[2];
	float fRec18[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	int IOTA0;
	float fConst4;
	float fConst5;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst6;
	float fRec28[3];
	float fRec31[2];
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec32[2];
	float fConst7;
	float fConst8;
	int iRec36[2];
	float fRec33[2];
	float fRec34[2];
	FAUSTFLOAT fHslider4;
	float fRec37[4];
	float fRec38[2048];
	float fVec1[2];
	float fVec2[3];
	float fRec39[2];
	float fVec3[2048];
	float fRec25[2];
	float fRec22[2048];
	float fRec24[2];
	float fRec21[4];
	float fRec19[2];
	float fRec40[2];
	float fRec41[2];
	float fRec42[2];
	float fRec43[2];
	float fRec44[2];
	float fRec45[2];
	float fRec46[2];
	float fRec47[2];
	float fRec48[2];
	float fRec49[2];
	float fRec50[2];
	float fRec51[2];
	float fRec52[2];
	float fRec53[2];
	float fRec54[2];
	float fRec55[2];
	float fRec56[2];
	float fRec57[2];
	float fRec58[2];
	float fRec59[2];
	float fRec60[2];
	float fRec61[2];
	float fRec62[2];
	float fRec63[2];
	float fRec64[2];
	float fRec65[2];
	float fRec66[2];
	float fRec67[2];
	float fRec68[2];
	float fRec69[2];
	float fRec70[2];
	float fRec71[2];
	float fRec72[2];
	float fRec73[2];
	float fRec74[2];
	float fRec75[2];
	float fRec76[2];
	float fRec77[2];
	float fRec78[2];
	float fRec79[2];
	float fRec80[2];
	float fRec81[2];
	float fRec82[2];
	float fRec83[2];
	float fRec84[2];
	float fRec85[2];
	float fRec86[2];
	float fRec87[2];
	float fRec88[2];
	float fRec89[2];
	float fRec90[2];
	float fRec91[2];
	float fRec92[2];
	float fRec93[2];
	float fRec94[2];
	float fRec95[2];
	float fRec96[2];
	float fRec97[2];
	float fRec98[2];
	float fRec99[2];
	float fRec100[2];
	float fRec101[2];
	float fRec102[2];
	float fRec103[2];
	float fRec104[2];
	float fRec105[2];
	float fRec106[2];
	float fRec107[2];
	float fRec108[2];
	float fRec109[2];
	float fRec110[2];
	float fRec111[2];
	float fRec112[2];
	float fRec113[2];
	float fRec114[2];
	float fRec115[2];
	float fRec116[2];
	float fRec117[2];
	int iRec10[2];
	int iRec6[2];
	float fRec2[2048];
	float fRec0[2];
 public:
	Ffi_morph() {}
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
		fConst2 = 3.4538777f / fConst0;
		fConst3 = 11025.0f / fConst0;
		fConst4 = 0.00882353f * fConst0 + 4.0f;
		fConst5 = 4795.7896f / fConst0;
		fConst6 = 0.0014705883f * fConst0;
		fConst7 = 0.002f * fConst0;
		fConst8 = 15.707963f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.8f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider4 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec14[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec18[l1] = 0.0f;
		}
		IOTA0 = 0;
		for (int l2 = 0; l2 < 3; l2 = l2 + 1) {
			fRec28[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec31[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec0[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec32[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec36[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec33[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec34[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 4; l9 = l9 + 1) {
			fRec37[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2048; l10 = l10 + 1) {
			fRec38[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec1[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 3; l12 = l12 + 1) {
			fVec2[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec39[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2048; l14 = l14 + 1) {
			fVec3[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec25[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2048; l16 = l16 + 1) {
			fRec22[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec24[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 4; l18 = l18 + 1) {
			fRec21[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec19[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec40[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec41[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec42[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec43[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec44[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec45[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec46[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec47[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec48[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec49[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec50[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec51[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec52[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec53[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec54[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec55[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec56[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec57[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec58[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec59[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec60[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec61[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec62[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec63[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec64[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec65[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec66[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec67[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec68[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec69[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec70[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec71[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec72[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec73[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec74[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec75[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec76[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec77[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec78[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec79[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec80[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec81[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec82[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec83[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec84[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec85[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec86[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec87[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec88[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec89[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec90[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec91[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec92[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fRec93[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec94[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec95[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec96[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec97[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec98[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec99[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec100[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec101[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec102[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec103[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec104[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fRec105[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec106[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec107[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec108[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec109[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec110[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec111[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec112[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec113[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec114[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fRec115[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			fRec116[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			fRec117[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			iRec10[l98] = 0;
		}
		for (int l99 = 0; l99 < 2; l99 = l99 + 1) {
			iRec6[l99] = 0;
		}
		for (int l100 = 0; l100 < 2048; l100 = l100 + 1) {
			fRec2[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = l101 + 1) {
			fRec0[l101] = 0.0f;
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
	virtual Ffi_morph* clone() {
		return new Ffi_morph();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Pick at", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.0009f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Shape", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Size", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.4f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0016f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		int iSlow1 = fSlow0 < 1.0f;
		float fSlow2 = float(fHslider1);
		int iSlow3 = fSlow2 < 1.0f;
		float fSlow4 = fSlow2 + -1.0f;
		float fSlow5 = ((iSlow3) ? 4419.605f * fSlow2 + 12248.346f : 1323.6641f * fSlow4 + 16667.951f);
		float fSlow6 = ((iSlow1) ? ((iSlow3) ? 8.278914f * fSlow2 + 17405.17f : 2729.8528f * fSlow4 + 17413.45f) : fSlow5);
		float fSlow7 = ((iSlow1) ? fSlow0 : fSlow0 + -1.0f);
		float fSlow8 = ((iSlow3) ? 0.007985f * fSlow2 + 0.010195f : 0.01818f - 0.005756f * fSlow4);
		float fSlow9 = ((iSlow1) ? ((iSlow3) ? 0.08567f - 0.006242f * fSlow2 : 0.079428f - 0.060617f * fSlow4) : fSlow8);
		float fSlow10 = tanhf(fConst2 / (fSlow9 + fSlow7 * (((iSlow1) ? fSlow8 : ((iSlow3) ? 0.059445f * fSlow2 + 0.026385f : 0.08583f - 0.069366f * fSlow4)) - fSlow9)));
		float fSlow11 = Ffi_morph_faustpower2_f(fSlow10);
		float fSlow12 = fSlow11 + (1.0f - fSlow11) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow6 + fSlow7 * (((iSlow1) ? fSlow5 : ((iSlow3) ? 10003.348f * fSlow2 + 7407.672f : 17411.02f - 3731.7869f * fSlow4)) - fSlow6))));
		float fSlow13 = std::min<float>(fSlow10 / fSlow12, 3.4028235e+38f) + 1.0f;
		float fSlow14 = ((iSlow3) ? 0.005451f * fSlow2 + 0.017018f : 0.022469f - 0.014975f * fSlow4);
		float fSlow15 = ((iSlow1) ? ((iSlow3) ? 0.124151f - 0.057298f * fSlow2 : 0.066853f - 0.035466f * fSlow4) : fSlow14);
		float fSlow16 = Ffi_morph_faustpower2_f(fSlow10 + 1.0f);
		float fSlow17 = std::min<float>(fConst3 * (fSlow16 * (fSlow15 + fSlow7 * (((iSlow1) ? fSlow14 : ((iSlow3) ? 0.033065f - 0.015784f * fSlow2 : 0.017281f - 0.005406f * fSlow4)) - fSlow15)) / fSlow12), 3.4028235e+38f);
		float fSlow18 = float(fHslider2);
		float fSlow19 = 3.4e+02f / fSlow18 - fConst5;
		float fSlow20 = float(fHslider3);
		float fSlow21 = fConst6 * (1.0f - fSlow20) * fSlow19;
		float fSlow22 = fSlow21 + -1.499995f;
		int iSlow23 = int(std::min<float>(fConst4, std::max<float>(-4.0f, fSlow22)));
		int iSlow24 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow23 + 4))));
		int iSlow25 = iSlow24 + 1;
		float fSlow26 = std::floor(fSlow22);
		float fSlow27 = fSlow21 + (-3.0f - fSlow26);
		float fSlow28 = fSlow21 + (-2.0f - fSlow26);
		float fSlow29 = fSlow21 + (-1.0f - fSlow26);
		float fSlow30 = fSlow21 - fSlow26;
		float fSlow31 = fSlow30 * fSlow29;
		float fSlow32 = fSlow31 * fSlow28;
		float fSlow33 = 0.041666668f * fSlow32 * fSlow27;
		int iSlow34 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow23 + 3))));
		int iSlow35 = iSlow34 + 1;
		float fSlow36 = 0.16666667f * fSlow32;
		int iSlow37 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow23 + 2))));
		int iSlow38 = iSlow37 + 1;
		float fSlow39 = 0.25f * fSlow31;
		int iSlow40 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow23 + 1))));
		int iSlow41 = iSlow40 + 1;
		float fSlow42 = 0.16666667f * fSlow30;
		int iSlow43 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow23))));
		int iSlow44 = iSlow43 + 1;
		float fSlow45 = 0.041666668f * fSlow29;
		float fSlow46 = fSlow21 + (-4.0f - fSlow26);
		float fSlow47 = float(fButton0);
		float fSlow48 = 1.0f / std::max<float>(1.0f, fConst7 * Ffi_morph_faustpower2_f(1.0f - 0.0005f * fSlow18));
		float fSlow49 = std::tan(std::max<float>(0.0f, std::min<float>(fConst8 * fSlow18, 1.5676547f)));
		float fSlow50 = fSlow49 + 1.4142135f;
		float fSlow51 = fSlow49 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow49 * fSlow50 + 1.0f));
		float fSlow52 = 2.0f * fSlow51;
		float fSlow53 = 2.0f * fSlow49;
		float fSlow54 = float(fHslider4);
		float fSlow55 = fConst6 * fSlow20 * fSlow19;
		float fSlow56 = fSlow55 + -1.499995f;
		int iSlow57 = int(std::min<float>(fConst4, std::max<float>(-4.0f, fSlow56)));
		int iSlow58 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow57 + 4))));
		int iSlow59 = iSlow58 + 2;
		float fSlow60 = std::floor(fSlow56);
		float fSlow61 = fSlow55 + (-3.0f - fSlow60);
		float fSlow62 = fSlow55 + (-2.0f - fSlow60);
		float fSlow63 = fSlow55 + (-1.0f - fSlow60);
		float fSlow64 = fSlow55 - fSlow60;
		float fSlow65 = fSlow64 * fSlow63;
		float fSlow66 = fSlow65 * fSlow62;
		float fSlow67 = 0.041666668f * fSlow66 * fSlow61;
		int iSlow68 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow57 + 3))));
		int iSlow69 = iSlow68 + 2;
		float fSlow70 = 0.16666667f * fSlow66;
		int iSlow71 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow57 + 2))));
		int iSlow72 = iSlow71 + 2;
		float fSlow73 = 0.25f * fSlow65;
		int iSlow74 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow57 + 1))));
		int iSlow75 = iSlow74 + 2;
		float fSlow76 = 0.16666667f * fSlow64;
		int iSlow77 = int(std::min<float>(fConst4, float(std::max<int>(0, iSlow57))));
		int iSlow78 = iSlow77 + 2;
		float fSlow79 = 0.041666668f * fSlow63;
		float fSlow80 = fSlow55 + (-4.0f - fSlow60);
		int iSlow81 = iSlow58 + 1;
		int iSlow82 = iSlow68 + 1;
		int iSlow83 = iSlow71 + 1;
		int iSlow84 = iSlow74 + 1;
		int iSlow85 = iSlow77 + 1;
		float fSlow86 = std::min<float>(4.0f * (fSlow12 / fSlow16), 3.4028235e+38f);
		float fSlow87 = ((iSlow3) ? 7757.0737f * fSlow2 + 7926.8364f : 979.35645f * fSlow4 + 15683.91f);
		float fSlow88 = ((iSlow1) ? ((iSlow3) ? 2259.3767f * fSlow2 + 12075.018f : 842.35205f * fSlow4 + 14334.395f) : fSlow87);
		float fSlow89 = ((iSlow3) ? 0.001741f * fSlow2 + 0.0166f : 0.018341f - 0.00687f * fSlow4);
		float fSlow90 = ((iSlow1) ? ((iSlow3) ? 0.006793f * fSlow2 + 0.013192f : 0.019985f - 0.001641f * fSlow4) : fSlow89);
		float fSlow91 = tanhf(fConst2 / (fSlow90 + fSlow7 * (((iSlow1) ? fSlow89 : ((iSlow3) ? 0.024877f - 0.008373f * fSlow2 : 0.016504f - 0.000844f * fSlow4)) - fSlow90)));
		float fSlow92 = Ffi_morph_faustpower2_f(fSlow91);
		float fSlow93 = fSlow92 + (1.0f - fSlow92) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow88 + fSlow7 * (((iSlow1) ? fSlow87 : ((iSlow3) ? 3054.3596f * fSlow2 + 7283.264f : 3084.6147f * fSlow4 + 10337.624f)) - fSlow88))));
		float fSlow94 = std::min<float>(fSlow91 / fSlow93, 3.4028235e+38f) + 1.0f;
		float fSlow95 = ((iSlow3) ? 0.009836f * fSlow2 + 0.017965f : 0.027801f - 0.018468f * fSlow4);
		float fSlow96 = ((iSlow1) ? ((iSlow3) ? 0.002557f * fSlow2 + 0.038256f : 0.040813f - 0.012804f * fSlow4) : fSlow95);
		float fSlow97 = Ffi_morph_faustpower2_f(fSlow91 + 1.0f);
		float fSlow98 = std::min<float>(fConst3 * (fSlow97 * (fSlow96 + fSlow7 * (((iSlow1) ? fSlow95 : ((iSlow3) ? 0.017971f - 0.004625f * fSlow2 : 0.013346f - 0.00186f * fSlow4)) - fSlow96)) / fSlow93), 3.4028235e+38f);
		float fSlow99 = std::min<float>(4.0f * (fSlow93 / fSlow97), 3.4028235e+38f);
		float fSlow100 = ((iSlow3) ? 6849.644f * fSlow2 + 7602.7393f : 1965.7897f * fSlow4 + 14452.383f);
		float fSlow101 = ((iSlow1) ? ((iSlow3) ? 3296.872f * fSlow2 + 10641.862f : 1133.5573f * fSlow4 + 13938.734f) : fSlow100);
		float fSlow102 = ((iSlow3) ? 0.001105f * fSlow2 + 0.017036f : 0.018141f - 0.009867f * fSlow4);
		float fSlow103 = ((iSlow1) ? ((iSlow3) ? 0.018114f - 0.005789f * fSlow2 : 0.006508f * fSlow4 + 0.012325f) : fSlow102);
		float fSlow104 = tanhf(fConst2 / (fSlow103 + fSlow7 * (((iSlow1) ? fSlow102 : ((iSlow3) ? 0.025768f - 0.01192f * fSlow2 : 0.003889f * fSlow4 + 0.013848f)) - fSlow103)));
		float fSlow105 = Ffi_morph_faustpower2_f(fSlow104);
		float fSlow106 = fSlow105 + (1.0f - fSlow105) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow101 + fSlow7 * (((iSlow1) ? fSlow100 : ((iSlow3) ? 480.25064f * fSlow2 + 7220.775f : 3731.6943f * fSlow4 + 7701.0254f)) - fSlow101))));
		float fSlow107 = std::min<float>(fSlow104 / fSlow106, 3.4028235e+38f) + 1.0f;
		float fSlow108 = ((iSlow3) ? 0.025059f * fSlow2 + 0.026076f : 0.051135f - 0.042578f * fSlow4);
		float fSlow109 = ((iSlow1) ? ((iSlow3) ? 0.025718f * fSlow2 + 0.046118f : 0.071836f - 0.044988f * fSlow4) : fSlow108);
		float fSlow110 = Ffi_morph_faustpower2_f(fSlow104 + 1.0f);
		float fSlow111 = std::min<float>(fConst3 * (fSlow110 * (fSlow109 + fSlow7 * (((iSlow1) ? fSlow108 : ((iSlow3) ? 0.011797f * fSlow2 + 0.016988f : 0.028785f - 0.007491f * fSlow4)) - fSlow109)) / fSlow106), 3.4028235e+38f);
		float fSlow112 = std::min<float>(4.0f * (fSlow106 / fSlow110), 3.4028235e+38f);
		float fSlow113 = ((iSlow3) ? 6513.554f * fSlow2 + 7337.883f : 2438.7017f * fSlow4 + 13851.4375f);
		float fSlow114 = ((iSlow1) ? ((iSlow3) ? 2918.5364f * fSlow2 + 10529.85f : 42.802094f * fSlow4 + 13448.386f) : fSlow113);
		float fSlow115 = ((iSlow3) ? 0.024757f - 0.01215f * fSlow2 : 0.012607f - 0.003931f * fSlow4);
		float fSlow116 = ((iSlow1) ? ((iSlow3) ? 0.000864f * fSlow2 + 0.0123f : 0.009863f * fSlow4 + 0.013164f) : fSlow115);
		float fSlow117 = tanhf(fConst2 / (fSlow116 + fSlow7 * (((iSlow1) ? fSlow115 : ((iSlow3) ? 0.028473f - 0.008159f * fSlow2 : 0.020314f - 0.001599f * fSlow4)) - fSlow116)));
		float fSlow118 = Ffi_morph_faustpower2_f(fSlow117);
		float fSlow119 = fSlow118 + (1.0f - fSlow118) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow114 + fSlow7 * (((iSlow1) ? fSlow113 : ((iSlow3) ? 245.20944f * fSlow2 + 6882.2544f : 4168.638f * fSlow4 + 7127.464f)) - fSlow114))));
		float fSlow120 = std::min<float>(fSlow117 / fSlow119, 3.4028235e+38f) + 1.0f;
		float fSlow121 = ((iSlow3) ? 0.019418f * fSlow2 + 0.019083f : 0.038501f - 0.028373f * fSlow4);
		float fSlow122 = ((iSlow1) ? ((iSlow3) ? 0.061262f - 0.005615f * fSlow2 : 0.102409f * fSlow4 + 0.055647f) : fSlow121);
		float fSlow123 = Ffi_morph_faustpower2_f(fSlow117 + 1.0f);
		float fSlow124 = std::min<float>(fConst3 * (fSlow123 * (fSlow122 + fSlow7 * (((iSlow1) ? fSlow121 : ((iSlow3) ? 0.021039f - 0.00826f * fSlow2 : 0.002832f * fSlow4 + 0.012779f)) - fSlow122)) / fSlow119), 3.4028235e+38f);
		float fSlow125 = std::min<float>(4.0f * (fSlow119 / fSlow123), 3.4028235e+38f);
		float fSlow126 = ((iSlow3) ? 6052.0605f * fSlow2 + 7030.8296f : 2504.9626f * fSlow4 + 13082.891f);
		float fSlow127 = ((iSlow1) ? ((iSlow3) ? 2630.8225f * fSlow2 + 8787.4795f : 1047.1732f * fSlow4 + 11418.302f) : fSlow126);
		float fSlow128 = ((iSlow3) ? 0.016358f - 0.004463f * fSlow2 : 0.011895f - 0.0043f * fSlow4);
		float fSlow129 = ((iSlow1) ? ((iSlow3) ? 0.014337f * fSlow2 + 0.013151f : 0.027488f - 0.006159f * fSlow4) : fSlow128);
		float fSlow130 = tanhf(fConst2 / (fSlow129 + fSlow7 * (((iSlow1) ? fSlow128 : ((iSlow3) ? 0.032297f - 0.020558f * fSlow2 : 0.006142f * fSlow4 + 0.011739f)) - fSlow129)));
		float fSlow131 = Ffi_morph_faustpower2_f(fSlow130);
		float fSlow132 = fSlow131 + (1.0f - fSlow131) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow127 + fSlow7 * (((iSlow1) ? fSlow126 : ((iSlow3) ? 42.88843f * fSlow2 + 6835.844f : 3540.2559f * fSlow4 + 6878.7324f)) - fSlow127))));
		float fSlow133 = std::min<float>(fSlow130 / fSlow132, 3.4028235e+38f) + 1.0f;
		float fSlow134 = ((iSlow3) ? 0.003523f * fSlow2 + 0.021449f : 0.024972f - 0.015778f * fSlow4);
		float fSlow135 = ((iSlow1) ? ((iSlow3) ? 0.058147f - 0.0068f * fSlow2 : 0.051347f - 0.026867f * fSlow4) : fSlow134);
		float fSlow136 = Ffi_morph_faustpower2_f(fSlow130 + 1.0f);
		float fSlow137 = std::min<float>(fConst3 * (fSlow136 * (fSlow135 + fSlow7 * (((iSlow1) ? fSlow134 : ((iSlow3) ? 0.019575f * fSlow2 + 0.021428f : 0.041003f - 0.027278f * fSlow4)) - fSlow135)) / fSlow132), 3.4028235e+38f);
		float fSlow138 = std::min<float>(4.0f * (fSlow132 / fSlow136), 3.4028235e+38f);
		float fSlow139 = ((iSlow3) ? 5969.3506f * fSlow2 + 6907.055f : 2625.0496f * fSlow4 + 12876.405f);
		float fSlow140 = ((iSlow1) ? ((iSlow3) ? 3386.9426f * fSlow2 + 7884.5083f : 1056.441f * fSlow4 + 11271.451f) : fSlow139);
		float fSlow141 = ((iSlow3) ? 0.009264f * fSlow2 + 0.019672f : 0.028936f - 0.01901f * fSlow4);
		float fSlow142 = ((iSlow1) ? ((iSlow3) ? 0.0228f - 0.00589f * fSlow2 : 0.00353f * fSlow4 + 0.01691f) : fSlow141);
		float fSlow143 = tanhf(fConst2 / (fSlow142 + fSlow7 * (((iSlow1) ? fSlow141 : ((iSlow3) ? 0.063833f - 0.051896f * fSlow2 : 0.005796f * fSlow4 + 0.011937f)) - fSlow142)));
		float fSlow144 = Ffi_morph_faustpower2_f(fSlow143);
		float fSlow145 = fSlow144 + (1.0f - fSlow144) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow140 + fSlow7 * (((iSlow1) ? fSlow139 : ((iSlow3) ? 62.635735f * fSlow2 + 6718.2476f : 3138.0225f * fSlow4 + 6780.8833f)) - fSlow140))));
		float fSlow146 = std::min<float>(fSlow143 / fSlow145, 3.4028235e+38f) + 1.0f;
		float fSlow147 = ((iSlow3) ? 0.046171f * fSlow2 + 0.029917f : 0.076088f - 0.067097f * fSlow4);
		float fSlow148 = ((iSlow1) ? ((iSlow3) ? 0.001491f * fSlow2 + 0.041956f : 0.043447f - 0.020709f * fSlow4) : fSlow147);
		float fSlow149 = Ffi_morph_faustpower2_f(fSlow143 + 1.0f);
		float fSlow150 = std::min<float>(fConst3 * (fSlow149 * (fSlow148 + fSlow7 * (((iSlow1) ? fSlow147 : ((iSlow3) ? 0.007659f * fSlow2 + 0.019228f : 0.026887f - 0.000685f * fSlow4)) - fSlow148)) / fSlow145), 3.4028235e+38f);
		float fSlow151 = std::min<float>(4.0f * (fSlow145 / fSlow149), 3.4028235e+38f);
		float fSlow152 = ((iSlow3) ? 5840.2876f * fSlow2 + 6820.9175f : 1566.0082f * fSlow4 + 12661.205f);
		float fSlow153 = ((iSlow1) ? ((iSlow3) ? 3674.2112f * fSlow2 + 7256.1167f : 10930.327f - 540.46265f * fSlow4) : fSlow152);
		float fSlow154 = ((iSlow3) ? 0.020207f - 0.01099f * fSlow2 : 0.00138f * fSlow4 + 0.009217f);
		float fSlow155 = ((iSlow1) ? ((iSlow3) ? 0.005449f * fSlow2 + 0.015762f : 0.021211f - 0.002209f * fSlow4) : fSlow154);
		float fSlow156 = tanhf(fConst2 / (fSlow155 + fSlow7 * (((iSlow1) ? fSlow154 : ((iSlow3) ? 0.024938f - 0.003999f * fSlow2 : 0.003481f * fSlow4 + 0.020939f)) - fSlow155)));
		float fSlow157 = Ffi_morph_faustpower2_f(fSlow156);
		float fSlow158 = fSlow157 + (1.0f - fSlow157) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow153 + fSlow7 * (((iSlow1) ? fSlow152 : ((iSlow3) ? 6602.6147f - 101.949646f * fSlow2 : 1304.4735f * fSlow4 + 6500.665f)) - fSlow153))));
		float fSlow159 = std::min<float>(fSlow156 / fSlow158, 3.4028235e+38f) + 1.0f;
		float fSlow160 = ((iSlow3) ? 0.007958f * fSlow2 + 0.017954f : 0.025912f - 0.018329f * fSlow4);
		float fSlow161 = ((iSlow1) ? ((iSlow3) ? 0.05262f - 0.007173f * fSlow2 : 0.045447f - 0.010608f * fSlow4) : fSlow160);
		float fSlow162 = Ffi_morph_faustpower2_f(fSlow156 + 1.0f);
		float fSlow163 = std::min<float>(fConst3 * (fSlow162 * (fSlow161 + fSlow7 * (((iSlow1) ? fSlow160 : ((iSlow3) ? 0.001495f * fSlow2 + 0.016861f : 0.018356f - 0.001088f * fSlow4)) - fSlow161)) / fSlow158), 3.4028235e+38f);
		float fSlow164 = std::min<float>(4.0f * (fSlow158 / fSlow162), 3.4028235e+38f);
		float fSlow165 = ((iSlow3) ? 5459.7646f * fSlow2 + 6596.4033f : 12056.168f - 91.30844f * fSlow4);
		float fSlow166 = ((iSlow1) ? ((iSlow3) ? 2010.212f * fSlow2 + 6990.1045f : 1251.6843f * fSlow4 + 9000.316f) : fSlow165);
		float fSlow167 = ((iSlow3) ? 0.023057f - 0.007666f * fSlow2 : 0.011381f * fSlow4 + 0.015391f);
		float fSlow168 = ((iSlow1) ? ((iSlow3) ? 0.006368f * fSlow2 + 0.018699f : 0.025067f - 0.007854f * fSlow4) : fSlow167);
		float fSlow169 = tanhf(fConst2 / (fSlow168 + fSlow7 * (((iSlow1) ? fSlow167 : ((iSlow3) ? 0.033709f - 0.011269f * fSlow2 : 0.002274f * fSlow4 + 0.02244f)) - fSlow168)));
		float fSlow170 = Ffi_morph_faustpower2_f(fSlow169);
		float fSlow171 = fSlow170 + (1.0f - fSlow170) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow166 + fSlow7 * (((iSlow1) ? fSlow165 : ((iSlow3) ? 6184.548f - 144.48827f * fSlow2 : 1637.843f * fSlow4 + 6040.0596f)) - fSlow166))));
		float fSlow172 = std::min<float>(fSlow169 / fSlow171, 3.4028235e+38f) + 1.0f;
		float fSlow173 = ((iSlow3) ? 0.048339f * fSlow2 + 0.022163f : 0.070502f - 0.050636f * fSlow4);
		float fSlow174 = ((iSlow1) ? ((iSlow3) ? 0.053013f - 0.014072f * fSlow2 : 0.007138f * fSlow4 + 0.038941f) : fSlow173);
		float fSlow175 = Ffi_morph_faustpower2_f(fSlow169 + 1.0f);
		float fSlow176 = std::min<float>(fConst3 * (fSlow175 * (fSlow174 + fSlow7 * (((iSlow1) ? fSlow173 : ((iSlow3) ? 0.050862f - 0.018458f * fSlow2 : 0.032404f - 0.01487f * fSlow4)) - fSlow174)) / fSlow171), 3.4028235e+38f);
		float fSlow177 = std::min<float>(4.0f * (fSlow171 / fSlow175), 3.4028235e+38f);
		float fSlow178 = ((iSlow3) ? 5183.083f * fSlow2 + 6432.6055f : 11615.688f - 1094.3375f * fSlow4);
		float fSlow179 = ((iSlow1) ? ((iSlow3) ? 1664.9877f * fSlow2 + 6785.4614f : 1629.9733f * fSlow4 + 8450.449f) : fSlow178);
		float fSlow180 = ((iSlow3) ? 0.010896f * fSlow2 + 0.021277f : 0.032173f - 0.015868f * fSlow4);
		float fSlow181 = ((iSlow1) ? ((iSlow3) ? 0.010195f * fSlow2 + 0.017534f : 0.027729f - 0.009158f * fSlow4) : fSlow180);
		float fSlow182 = tanhf(fConst2 / (fSlow181 + fSlow7 * (((iSlow1) ? fSlow180 : ((iSlow3) ? 0.032344f - 0.014102f * fSlow2 : 0.005427f * fSlow4 + 0.018242f)) - fSlow181)));
		float fSlow183 = Ffi_morph_faustpower2_f(fSlow182);
		float fSlow184 = fSlow183 + (1.0f - fSlow183) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow179 + fSlow7 * (((iSlow1) ? fSlow178 : ((iSlow3) ? 6104.0137f - 352.2939f * fSlow2 : 1768.3114f * fSlow4 + 5751.7197f)) - fSlow179))));
		float fSlow185 = std::min<float>(fSlow182 / fSlow184, 3.4028235e+38f) + 1.0f;
		float fSlow186 = ((iSlow3) ? 0.053006f * fSlow2 + 0.015924f : 0.06893f - 0.061325f * fSlow4);
		float fSlow187 = ((iSlow1) ? ((iSlow3) ? 0.226011f - 0.164829f * fSlow2 : 0.061182f - 0.023026f * fSlow4) : fSlow186);
		float fSlow188 = Ffi_morph_faustpower2_f(fSlow182 + 1.0f);
		float fSlow189 = std::min<float>(fConst3 * (fSlow188 * (fSlow187 + fSlow7 * (((iSlow1) ? fSlow186 : ((iSlow3) ? 0.032146f - 0.004716f * fSlow2 : 0.02743f - 0.003876f * fSlow4)) - fSlow187)) / fSlow184), 3.4028235e+38f);
		float fSlow190 = std::min<float>(4.0f * (fSlow184 / fSlow188), 3.4028235e+38f);
		float fSlow191 = ((iSlow3) ? 4469.24f * fSlow2 + 6095.2915f : 10564.532f - 489.28247f * fSlow4);
		float fSlow192 = ((iSlow1) ? ((iSlow3) ? 795.9216f * fSlow2 + 6552.423f : 2510.545f * fSlow4 + 7348.3447f) : fSlow191);
		float fSlow193 = ((iSlow3) ? 0.023381f - 0.005661f * fSlow2 : 0.01772f - 0.002046f * fSlow4);
		float fSlow194 = ((iSlow1) ? ((iSlow3) ? 0.014375f * fSlow2 + 0.018609f : 0.032984f - 0.013157f * fSlow4) : fSlow193);
		float fSlow195 = tanhf(fConst2 / (fSlow194 + fSlow7 * (((iSlow1) ? fSlow193 : ((iSlow3) ? 0.028632f - 0.009831f * fSlow2 : 0.005776f * fSlow4 + 0.018801f)) - fSlow194)));
		float fSlow196 = Ffi_morph_faustpower2_f(fSlow195);
		float fSlow197 = fSlow196 + (1.0f - fSlow196) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow192 + fSlow7 * (((iSlow1) ? fSlow191 : ((iSlow3) ? 5983.629f - 535.28973f * fSlow2 : 1784.7614f * fSlow4 + 5448.3394f)) - fSlow192))));
		float fSlow198 = std::min<float>(fSlow195 / fSlow197, 3.4028235e+38f) + 1.0f;
		float fSlow199 = ((iSlow3) ? 0.010701f * fSlow2 + 0.023764f : 0.034465f - 0.024619f * fSlow4);
		float fSlow200 = ((iSlow1) ? ((iSlow3) ? 0.236877f * fSlow2 + 0.039422f : 0.276299f - 0.193388f * fSlow4) : fSlow199);
		float fSlow201 = Ffi_morph_faustpower2_f(fSlow195 + 1.0f);
		float fSlow202 = std::min<float>(fConst3 * (fSlow201 * (fSlow200 + fSlow7 * (((iSlow1) ? fSlow199 : ((iSlow3) ? 0.032215f - 0.001087f * fSlow2 : 0.00081f * fSlow4 + 0.031128f)) - fSlow200)) / fSlow197), 3.4028235e+38f);
		float fSlow203 = std::min<float>(4.0f * (fSlow197 / fSlow201), 3.4028235e+38f);
		float fSlow204 = ((iSlow3) ? 4417.85f * fSlow2 + 5880.9546f : 10298.805f - 1319.409f * fSlow4);
		float fSlow205 = ((iSlow1) ? ((iSlow3) ? 812.9163f * fSlow2 + 6415.072f : 2478.4631f * fSlow4 + 7227.9883f) : fSlow204);
		float fSlow206 = ((iSlow3) ? 0.023151f - 0.00018f * fSlow2 : 0.022971f - 0.007002f * fSlow4);
		float fSlow207 = ((iSlow1) ? ((iSlow3) ? 0.018356f - 0.003695f * fSlow2 : 0.004683f * fSlow4 + 0.014661f) : fSlow206);
		float fSlow208 = tanhf(fConst2 / (fSlow207 + fSlow7 * (((iSlow1) ? fSlow206 : ((iSlow3) ? 0.006271f * fSlow2 + 0.019875f : 0.026146f - 0.00559f * fSlow4)) - fSlow207)));
		float fSlow209 = Ffi_morph_faustpower2_f(fSlow208);
		float fSlow210 = fSlow209 + (1.0f - fSlow209) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow205 + fSlow7 * (((iSlow1) ? fSlow204 : ((iSlow3) ? 5636.818f - 436.53488f * fSlow2 : 1476.7694f * fSlow4 + 5200.283f)) - fSlow205))));
		float fSlow211 = std::min<float>(fSlow208 / fSlow210, 3.4028235e+38f) + 1.0f;
		float fSlow212 = ((iSlow3) ? 0.068367f - 0.021685f * fSlow2 : 0.046682f - 0.014143f * fSlow4);
		float fSlow213 = ((iSlow1) ? ((iSlow3) ? 0.008579f * fSlow2 + 0.081127f : 0.089706f - 0.036847f * fSlow4) : fSlow212);
		float fSlow214 = Ffi_morph_faustpower2_f(fSlow208 + 1.0f);
		float fSlow215 = std::min<float>(fConst3 * (fSlow214 * (fSlow213 + fSlow7 * (((iSlow1) ? fSlow212 : ((iSlow3) ? 0.015744f * fSlow2 + 0.030925f : 0.046669f - 0.013934f * fSlow4)) - fSlow213)) / fSlow210), 3.4028235e+38f);
		float fSlow216 = std::min<float>(4.0f * (fSlow210 / fSlow214), 3.4028235e+38f);
		float fSlow217 = ((iSlow3) ? 2063.4382f * fSlow2 + 5780.5938f : 230.63016f * fSlow4 + 7844.032f);
		float fSlow218 = ((iSlow1) ? ((iSlow3) ? 1352.488f * fSlow2 + 5702.2065f : 2437.558f * fSlow4 + 7054.6943f) : fSlow217);
		float fSlow219 = ((iSlow3) ? 0.026894f - 0.012888f * fSlow2 : 0.014006f - 0.002658f * fSlow4);
		float fSlow220 = ((iSlow1) ? ((iSlow3) ? 0.028383f - 0.009481f * fSlow2 : 0.014088f * fSlow4 + 0.018902f) : fSlow219);
		float fSlow221 = tanhf(fConst2 / (fSlow220 + fSlow7 * (((iSlow1) ? fSlow219 : ((iSlow3) ? 0.030986f - 0.005002f * fSlow2 : 0.001339f * fSlow4 + 0.025984f)) - fSlow220)));
		float fSlow222 = Ffi_morph_faustpower2_f(fSlow221);
		float fSlow223 = fSlow222 + (1.0f - fSlow222) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow218 + fSlow7 * (((iSlow1) ? fSlow217 : ((iSlow3) ? 5328.292f - 237.75923f * fSlow2 : 1153.9897f * fSlow4 + 5090.5327f)) - fSlow218))));
		float fSlow224 = std::min<float>(fSlow221 / fSlow223, 3.4028235e+38f) + 1.0f;
		float fSlow225 = ((iSlow3) ? 0.077301f - 0.053032f * fSlow2 : 0.024269f - 0.015743f * fSlow4);
		float fSlow226 = ((iSlow1) ? ((iSlow3) ? 0.027094f * fSlow2 + 0.051538f : 0.078632f - 0.053305f * fSlow4) : fSlow225);
		float fSlow227 = Ffi_morph_faustpower2_f(fSlow221 + 1.0f);
		float fSlow228 = std::min<float>(fConst3 * (fSlow227 * (fSlow226 + fSlow7 * (((iSlow1) ? fSlow225 : ((iSlow3) ? 0.007841f * fSlow2 + 0.015097f : 0.027594f * fSlow4 + 0.022938f)) - fSlow226)) / fSlow223), 3.4028235e+38f);
		float fSlow229 = std::min<float>(4.0f * (fSlow223 / fSlow227), 3.4028235e+38f);
		float fSlow230 = ((iSlow3) ? 2319.7634f * fSlow2 + 5387.0117f : 194.8563f * fSlow4 + 7706.775f);
		float fSlow231 = ((iSlow1) ? ((iSlow3) ? 1351.0963f * fSlow2 + 5553.905f : 2114.247f * fSlow4 + 6905.0015f) : fSlow230);
		float fSlow232 = ((iSlow3) ? 0.0378f - 0.01992f * fSlow2 : 0.00171f * fSlow4 + 0.01788f);
		float fSlow233 = ((iSlow1) ? ((iSlow3) ? 0.025234f - 0.010403f * fSlow2 : 0.005745f * fSlow4 + 0.014831f) : fSlow232);
		float fSlow234 = tanhf(fConst2 / (fSlow233 + fSlow7 * (((iSlow1) ? fSlow232 : ((iSlow3) ? 0.027374f - 0.00598f * fSlow2 : 0.001744f * fSlow4 + 0.021394f)) - fSlow233)));
		float fSlow235 = Ffi_morph_faustpower2_f(fSlow234);
		float fSlow236 = fSlow235 + (1.0f - fSlow235) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow231 + fSlow7 * (((iSlow1) ? fSlow230 : ((iSlow3) ? 5182.392f - 315.49823f * fSlow2 : 1255.0675f * fSlow4 + 4866.894f)) - fSlow231))));
		float fSlow237 = std::min<float>(fSlow234 / fSlow236, 3.4028235e+38f) + 1.0f;
		float fSlow238 = ((iSlow3) ? 0.02641f * fSlow2 + 0.017643f : 0.044053f - 0.036429f * fSlow4);
		float fSlow239 = ((iSlow1) ? ((iSlow3) ? 0.055144f * fSlow2 + 0.034998f : 0.090142f - 0.064184f * fSlow4) : fSlow238);
		float fSlow240 = Ffi_morph_faustpower2_f(fSlow234 + 1.0f);
		float fSlow241 = std::min<float>(fConst3 * (fSlow240 * (fSlow239 + fSlow7 * (((iSlow1) ? fSlow238 : ((iSlow3) ? 0.049062f - 0.032898f * fSlow2 : 0.068543f * fSlow4 + 0.016164f)) - fSlow239)) / fSlow236), 3.4028235e+38f);
		float fSlow242 = std::min<float>(4.0f * (fSlow236 / fSlow240), 3.4028235e+38f);
		float fSlow243 = ((iSlow3) ? 1959.2333f * fSlow2 + 5248.6606f : 7207.894f - 27.030878f * fSlow4);
		float fSlow244 = ((iSlow1) ? ((iSlow3) ? 2057.0933f * fSlow2 + 4731.1416f : 410.68195f * fSlow4 + 6788.235f) : fSlow243);
		float fSlow245 = ((iSlow3) ? 0.040867f - 0.014874f * fSlow2 : 0.025993f - 0.006506f * fSlow4);
		float fSlow246 = ((iSlow1) ? ((iSlow3) ? 0.032704f - 0.014749f * fSlow2 : 0.014199f * fSlow4 + 0.017955f) : fSlow245);
		float fSlow247 = tanhf(fConst2 / (fSlow246 + fSlow7 * (((iSlow1) ? fSlow245 : ((iSlow3) ? 0.040527f - 0.023193f * fSlow2 : 0.005372f * fSlow4 + 0.017334f)) - fSlow246)));
		float fSlow248 = Ffi_morph_faustpower2_f(fSlow247);
		float fSlow249 = fSlow248 + (1.0f - fSlow248) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow244 + fSlow7 * (((iSlow1) ? fSlow243 : ((iSlow3) ? 5079.828f - 335.6917f * fSlow2 : 1126.1216f * fSlow4 + 4744.136f)) - fSlow244))));
		float fSlow250 = std::min<float>(fSlow247 / fSlow249, 3.4028235e+38f) + 1.0f;
		float fSlow251 = ((iSlow3) ? 0.121921f * fSlow2 + 0.019697f : 0.141618f - 0.110509f * fSlow4);
		float fSlow252 = ((iSlow1) ? ((iSlow3) ? 0.162255f * fSlow2 + 0.051225f : 0.21348f - 0.187472f * fSlow4) : fSlow251);
		float fSlow253 = Ffi_morph_faustpower2_f(fSlow247 + 1.0f);
		float fSlow254 = std::min<float>(fConst3 * (fSlow253 * (fSlow252 + fSlow7 * (((iSlow1) ? fSlow251 : ((iSlow3) ? 0.029063f - 0.002755f * fSlow2 : 0.020846f * fSlow4 + 0.026308f)) - fSlow252)) / fSlow249), 3.4028235e+38f);
		float fSlow255 = std::min<float>(4.0f * (fSlow249 / fSlow253), 3.4028235e+38f);
		float fSlow256 = ((iSlow3) ? 2164.314f * fSlow2 + 4865.212f : 7029.526f - 78.29944f * fSlow4);
		float fSlow257 = ((iSlow1) ? ((iSlow3) ? 1617.6189f * fSlow2 + 4686.894f : 705.2356f * fSlow4 + 6304.5127f) : fSlow256);
		float fSlow258 = ((iSlow3) ? 0.034229f - 0.017751f * fSlow2 : 0.004276f * fSlow4 + 0.016478f);
		float fSlow259 = ((iSlow1) ? ((iSlow3) ? 0.036565f - 0.001246f * fSlow2 : 0.035319f - 0.008892f * fSlow4) : fSlow258);
		float fSlow260 = tanhf(fConst2 / (fSlow259 + fSlow7 * (((iSlow1) ? fSlow258 : ((iSlow3) ? 0.005822f * fSlow2 + 0.020942f : 0.026764f - 0.002142f * fSlow4)) - fSlow259)));
		float fSlow261 = Ffi_morph_faustpower2_f(fSlow260);
		float fSlow262 = fSlow261 + (1.0f - fSlow261) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow257 + fSlow7 * (((iSlow1) ? fSlow256 : ((iSlow3) ? 4855.4053f - 280.5867f * fSlow2 : 1055.3258f * fSlow4 + 4574.8184f)) - fSlow257))));
		float fSlow263 = std::min<float>(fSlow260 / fSlow262, 3.4028235e+38f) + 1.0f;
		float fSlow264 = ((iSlow3) ? 0.126202f - 0.098759f * fSlow2 : 0.027443f - 0.012026f * fSlow4);
		float fSlow265 = ((iSlow1) ? ((iSlow3) ? 0.053318f - 0.006784f * fSlow2 : 0.046534f - 0.009175f * fSlow4) : fSlow264);
		float fSlow266 = Ffi_morph_faustpower2_f(fSlow260 + 1.0f);
		float fSlow267 = std::min<float>(fConst3 * (fSlow266 * (fSlow265 + fSlow7 * (((iSlow1) ? fSlow264 : ((iSlow3) ? 0.049426f - 0.012207f * fSlow2 : 0.037219f - 0.024339f * fSlow4)) - fSlow265)) / fSlow262), 3.4028235e+38f);
		float fSlow268 = std::min<float>(4.0f * (fSlow262 / fSlow266), 3.4028235e+38f);
		float fSlow269 = ((iSlow3) ? 2052.057f * fSlow2 + 4531.916f : 278.809f * fSlow4 + 6583.973f);
		float fSlow270 = ((iSlow1) ? ((iSlow3) ? 1681.2476f * fSlow2 + 4425.131f : 716.726f * fSlow4 + 6106.3784f) : fSlow269);
		float fSlow271 = ((iSlow3) ? 0.02516f * fSlow2 + 0.027684f : 0.052844f - 0.033375f * fSlow4);
		float fSlow272 = ((iSlow1) ? ((iSlow3) ? 0.002742f * fSlow2 + 0.019743f : 0.005058f * fSlow4 + 0.022485f) : fSlow271);
		float fSlow273 = tanhf(fConst2 / (fSlow272 + fSlow7 * (((iSlow1) ? fSlow271 : ((iSlow3) ? 0.008506f * fSlow2 + 0.025066f : 0.033572f - 0.012052f * fSlow4)) - fSlow272)));
		float fSlow274 = Ffi_morph_faustpower2_f(fSlow273);
		float fSlow275 = fSlow274 + (1.0f - fSlow274) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow270 + fSlow7 * (((iSlow1) ? fSlow269 : ((iSlow3) ? 4631.0537f - 245.40175f * fSlow2 : 1074.1556f * fSlow4 + 4385.652f)) - fSlow270))));
		float fSlow276 = std::min<float>(fSlow273 / fSlow275, 3.4028235e+38f) + 1.0f;
		float fSlow277 = ((iSlow3) ? 0.084915f - 0.061576f * fSlow2 : 0.023339f - 0.003209f * fSlow4);
		float fSlow278 = ((iSlow1) ? ((iSlow3) ? 0.004808f * fSlow2 + 0.04577f : 0.050578f - 0.023843f * fSlow4) : fSlow277);
		float fSlow279 = Ffi_morph_faustpower2_f(fSlow273 + 1.0f);
		float fSlow280 = std::min<float>(fConst3 * (fSlow279 * (fSlow278 + fSlow7 * (((iSlow1) ? fSlow277 : ((iSlow3) ? 0.004184f * fSlow2 + 0.023542f : 0.000323f * fSlow4 + 0.027726f)) - fSlow278)) / fSlow275), 3.4028235e+38f);
		float fSlow281 = std::min<float>(4.0f * (fSlow275 / fSlow279), 3.4028235e+38f);
		float fSlow282 = ((iSlow3) ? 1754.1818f * fSlow2 + 4408.4424f : 589.32556f * fSlow4 + 6162.624f);
		float fSlow283 = ((iSlow1) ? ((iSlow3) ? 1523.9053f * fSlow2 + 4247.8286f : 938.24567f * fSlow4 + 5771.734f) : fSlow282);
		float fSlow284 = ((iSlow3) ? 0.026516f - 0.011459f * fSlow2 : 0.001269f * fSlow4 + 0.015057f);
		float fSlow285 = ((iSlow1) ? ((iSlow3) ? 0.028872f - 0.004955f * fSlow2 : 0.008942f * fSlow4 + 0.023917f) : fSlow284);
		float fSlow286 = tanhf(fConst2 / (fSlow285 + fSlow7 * (((iSlow1) ? fSlow284 : ((iSlow3) ? 0.029452f - 0.006034f * fSlow2 : 0.023418f - 0.005489f * fSlow4)) - fSlow285)));
		float fSlow287 = Ffi_morph_faustpower2_f(fSlow286);
		float fSlow288 = fSlow287 + (1.0f - fSlow287) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow283 + fSlow7 * (((iSlow1) ? fSlow282 : ((iSlow3) ? 4519.2886f - 310.54602f * fSlow2 : 1138.9084f * fSlow4 + 4208.742f)) - fSlow283))));
		float fSlow289 = std::min<float>(fSlow286 / fSlow288, 3.4028235e+38f) + 1.0f;
		float fSlow290 = ((iSlow3) ? 0.077586f - 0.018147f * fSlow2 : 0.059439f - 0.040957f * fSlow4);
		float fSlow291 = ((iSlow1) ? ((iSlow3) ? 0.110522f - 0.025125f * fSlow2 : 0.085397f - 0.017031f * fSlow4) : fSlow290);
		float fSlow292 = Ffi_morph_faustpower2_f(fSlow286 + 1.0f);
		float fSlow293 = std::min<float>(fConst3 * (fSlow292 * (fSlow291 + fSlow7 * (((iSlow1) ? fSlow290 : ((iSlow3) ? 0.045f - 0.013179f * fSlow2 : 0.031821f - 0.001357f * fSlow4)) - fSlow291)) / fSlow288), 3.4028235e+38f);
		float fSlow294 = std::min<float>(4.0f * (fSlow288 / fSlow292), 3.4028235e+38f);
		float fSlow295 = ((iSlow3) ? 1745.3396f * fSlow2 + 4250.3105f : 537.497f * fSlow4 + 5995.65f);
		float fSlow296 = ((iSlow1) ? ((iSlow3) ? 1299.7565f * fSlow2 + 4128.2617f : 1086.4952f * fSlow4 + 5428.018f) : fSlow295);
		float fSlow297 = ((iSlow3) ? 0.045824f - 0.027161f * fSlow2 : 0.000554f * fSlow4 + 0.018663f);
		float fSlow298 = ((iSlow1) ? ((iSlow3) ? 0.025265f - 0.011437f * fSlow2 : 0.007061f * fSlow4 + 0.013828f) : fSlow297);
		float fSlow299 = tanhf(fConst2 / (fSlow298 + fSlow7 * (((iSlow1) ? fSlow297 : ((iSlow3) ? 0.046268f - 0.023402f * fSlow2 : 0.005866f * fSlow4 + 0.022866f)) - fSlow298)));
		float fSlow300 = Ffi_morph_faustpower2_f(fSlow299);
		float fSlow301 = fSlow300 + (1.0f - fSlow300) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow296 + fSlow7 * (((iSlow1) ? fSlow295 : ((iSlow3) ? 4292.9014f - 253.04352f * fSlow2 : 1160.5419f * fSlow4 + 4039.858f)) - fSlow296))));
		float fSlow302 = std::min<float>(fSlow299 / fSlow301, 3.4028235e+38f) + 1.0f;
		float fSlow303 = ((iSlow3) ? 0.124454f - 0.039199f * fSlow2 : 0.085255f - 0.07176f * fSlow4);
		float fSlow304 = ((iSlow1) ? ((iSlow3) ? 0.023926f * fSlow2 + 0.061452f : 0.085378f - 0.014037f * fSlow4) : fSlow303);
		float fSlow305 = Ffi_morph_faustpower2_f(fSlow299 + 1.0f);
		float fSlow306 = std::min<float>(fConst3 * (fSlow305 * (fSlow304 + fSlow7 * (((iSlow1) ? fSlow303 : ((iSlow3) ? 0.05261f - 0.017248f * fSlow2 : 0.02747f * fSlow4 + 0.035362f)) - fSlow304)) / fSlow301), 3.4028235e+38f);
		float fSlow307 = std::min<float>(4.0f * (fSlow301 / fSlow305), 3.4028235e+38f);
		float fSlow308 = ((iSlow3) ? 1488.036f * fSlow2 + 4123.0024f : 60.074154f * fSlow4 + 5611.0386f);
		float fSlow309 = ((iSlow1) ? ((iSlow3) ? 1244.5775f * fSlow2 + 3994.4922f : 1084.314f * fSlow4 + 5239.07f) : fSlow308);
		float fSlow310 = ((iSlow3) ? 0.072567f - 0.029425f * fSlow2 : 0.043142f - 0.021892f * fSlow4);
		float fSlow311 = ((iSlow1) ? ((iSlow3) ? 0.004015f * fSlow2 + 0.022773f : 0.026788f - 0.002932f * fSlow4) : fSlow310);
		float fSlow312 = tanhf(fConst2 / (fSlow311 + fSlow7 * (((iSlow1) ? fSlow310 : ((iSlow3) ? 0.049136f - 0.025653f * fSlow2 : 0.023483f - 0.006812f * fSlow4)) - fSlow311)));
		float fSlow313 = Ffi_morph_faustpower2_f(fSlow312);
		float fSlow314 = fSlow313 + (1.0f - fSlow313) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow309 + fSlow7 * (((iSlow1) ? fSlow308 : ((iSlow3) ? 4173.7793f - 345.87415f * fSlow2 : 1236.2983f * fSlow4 + 3827.905f)) - fSlow309))));
		float fSlow315 = std::min<float>(fSlow312 / fSlow314, 3.4028235e+38f) + 1.0f;
		float fSlow316 = ((iSlow3) ? 0.050669f * fSlow2 + 0.051959f : 0.102628f - 0.084082f * fSlow4);
		float fSlow317 = ((iSlow1) ? ((iSlow3) ? 0.064479f - 0.007058f * fSlow2 : 0.016273f * fSlow4 + 0.057421f) : fSlow316);
		float fSlow318 = Ffi_morph_faustpower2_f(fSlow312 + 1.0f);
		float fSlow319 = std::min<float>(fConst3 * (fSlow318 * (fSlow317 + fSlow7 * (((iSlow1) ? fSlow316 : ((iSlow3) ? 0.031887f - 0.010193f * fSlow2 : 0.020036f * fSlow4 + 0.021694f)) - fSlow317)) / fSlow314), 3.4028235e+38f);
		float fSlow320 = std::min<float>(4.0f * (fSlow314 / fSlow318), 3.4028235e+38f);
		float fSlow321 = ((iSlow3) ? 1579.9805f * fSlow2 + 3783.1436f : 241.56064f * fSlow4 + 5363.124f);
		float fSlow322 = ((iSlow1) ? ((iSlow3) ? 904.532f * fSlow2 + 3513.8765f : 1075.2198f * fSlow4 + 4418.408f) : fSlow321);
		float fSlow323 = ((iSlow3) ? 0.03799f - 0.015476f * fSlow2 : 0.002866f * fSlow4 + 0.022514f);
		float fSlow324 = ((iSlow1) ? ((iSlow3) ? 0.015573f * fSlow2 + 0.015516f : 0.009683f * fSlow4 + 0.031089f) : fSlow323);
		float fSlow325 = tanhf(fConst2 / (fSlow324 + fSlow7 * (((iSlow1) ? fSlow323 : ((iSlow3) ? 0.036096f - 0.01413f * fSlow2 : 0.021966f - 0.006151f * fSlow4)) - fSlow324)));
		float fSlow326 = Ffi_morph_faustpower2_f(fSlow325);
		float fSlow327 = fSlow326 + (1.0f - fSlow326) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow322 + fSlow7 * (((iSlow1) ? fSlow321 : ((iSlow3) ? 3910.0784f - 222.17107f * fSlow2 : 1282.6088f * fSlow4 + 3687.9072f)) - fSlow322))));
		float fSlow328 = std::min<float>(fSlow325 / fSlow327, 3.4028235e+38f) + 1.0f;
		float fSlow329 = ((iSlow3) ? 0.296838f - 0.272818f * fSlow2 : 0.02402f - 0.004247f * fSlow4);
		float fSlow330 = ((iSlow1) ? ((iSlow3) ? 0.030911f * fSlow2 + 0.034662f : 0.065573f - 0.010262f * fSlow4) : fSlow329);
		float fSlow331 = Ffi_morph_faustpower2_f(fSlow325 + 1.0f);
		float fSlow332 = std::min<float>(fConst3 * (fSlow331 * (fSlow330 + fSlow7 * (((iSlow1) ? fSlow329 : ((iSlow3) ? 0.010701f * fSlow2 + 0.020979f : 0.023338f * fSlow4 + 0.03168f)) - fSlow330)) / fSlow327), 3.4028235e+38f);
		float fSlow333 = std::min<float>(4.0f * (fSlow327 / fSlow331), 3.4028235e+38f);
		float fSlow334 = ((iSlow3) ? 1565.9493f * fSlow2 + 3590.85f : 5156.7993f - 132.25397f * fSlow4);
		float fSlow335 = ((iSlow1) ? ((iSlow3) ? 517.6717f * fSlow2 + 3416.6362f : 884.7044f * fSlow4 + 3934.3079f) : fSlow334);
		float fSlow336 = ((iSlow3) ? 0.031777f - 0.006262f * fSlow2 : 0.025515f - 0.006864f * fSlow4);
		float fSlow337 = ((iSlow1) ? ((iSlow3) ? 0.02343f - 0.000865f * fSlow2 : 0.007724f * fSlow4 + 0.022565f) : fSlow336);
		float fSlow338 = tanhf(fConst2 / (fSlow337 + fSlow7 * (((iSlow1) ? fSlow336 : ((iSlow3) ? 0.069147f - 0.039732f * fSlow2 : 0.029415f - 0.011375f * fSlow4)) - fSlow337)));
		float fSlow339 = Ffi_morph_faustpower2_f(fSlow338);
		float fSlow340 = fSlow339 + (1.0f - fSlow339) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow335 + fSlow7 * (((iSlow1) ? fSlow334 : ((iSlow3) ? 3806.8828f - 299.14618f * fSlow2 : 1346.6183f * fSlow4 + 3507.7368f)) - fSlow335))));
		float fSlow341 = std::min<float>(fSlow338 / fSlow340, 3.4028235e+38f) + 1.0f;
		float fSlow342 = ((iSlow3) ? 0.002757f * fSlow2 + 0.034128f : 0.008723f * fSlow4 + 0.036885f);
		float fSlow343 = ((iSlow1) ? ((iSlow3) ? 0.01941f * fSlow2 + 0.059259f : 0.078669f - 0.045615f * fSlow4) : fSlow342);
		float fSlow344 = Ffi_morph_faustpower2_f(fSlow338 + 1.0f);
		float fSlow345 = std::min<float>(fConst3 * (fSlow344 * (fSlow343 + fSlow7 * (((iSlow1) ? fSlow342 : ((iSlow3) ? 0.012554f * fSlow2 + 0.027646f : 0.003471f * fSlow4 + 0.0402f)) - fSlow343)) / fSlow340), 3.4028235e+38f);
		float fSlow346 = std::min<float>(4.0f * (fSlow340 / fSlow344), 3.4028235e+38f);
		float fSlow347 = ((iSlow3) ? 1508.3597f * fSlow2 + 3458.0383f : 4966.398f - 159.9807f * fSlow4);
		float fSlow348 = ((iSlow1) ? ((iSlow3) ? 373.81253f * fSlow2 + 3332.6953f : 923.1803f * fSlow4 + 3706.5078f) : fSlow347);
		float fSlow349 = ((iSlow3) ? 0.039268f - 0.013942f * fSlow2 : 0.025326f - 0.00674f * fSlow4);
		float fSlow350 = ((iSlow1) ? ((iSlow3) ? 0.02371f - 0.002963f * fSlow2 : 0.005859f * fSlow4 + 0.020747f) : fSlow349);
		float fSlow351 = tanhf(fConst2 / (fSlow350 + fSlow7 * (((iSlow1) ? fSlow349 : ((iSlow3) ? 0.013874f * fSlow2 + 0.03697f : 0.050844f - 0.024141f * fSlow4)) - fSlow350)));
		float fSlow352 = Ffi_morph_faustpower2_f(fSlow351);
		float fSlow353 = fSlow352 + (1.0f - fSlow352) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow348 + fSlow7 * (((iSlow1) ? fSlow347 : ((iSlow3) ? 3631.7053f - 253.03806f * fSlow2 : 1387.4843f * fSlow4 + 3378.6672f)) - fSlow348))));
		float fSlow354 = std::min<float>(fSlow351 / fSlow353, 3.4028235e+38f) + 1.0f;
		float fSlow355 = ((iSlow3) ? 0.041079f * fSlow2 + 0.079651f : 0.12073f - 0.089086f * fSlow4);
		float fSlow356 = ((iSlow1) ? ((iSlow3) ? 0.039487f * fSlow2 + 0.057484f : 0.096971f - 0.067498f * fSlow4) : fSlow355);
		float fSlow357 = Ffi_morph_faustpower2_f(fSlow351 + 1.0f);
		float fSlow358 = std::min<float>(fConst3 * (fSlow357 * (fSlow356 + fSlow7 * (((iSlow1) ? fSlow355 : ((iSlow3) ? 0.02922f - 0.001246f * fSlow2 : 0.013929f * fSlow4 + 0.027974f)) - fSlow356)) / fSlow353), 3.4028235e+38f);
		float fSlow359 = std::min<float>(4.0f * (fSlow353 / fSlow357), 3.4028235e+38f);
		float fSlow360 = ((iSlow3) ? 1282.0504f * fSlow2 + 3268.314f : 78.93853f * fSlow4 + 4550.3643f);
		float fSlow361 = ((iSlow1) ? ((iSlow3) ? 448.53052f * fSlow2 + 3047.5156f : 1030.8326f * fSlow4 + 3496.0461f) : fSlow360);
		float fSlow362 = ((iSlow3) ? 0.009183f * fSlow2 + 0.036162f : 0.045345f - 0.016992f * fSlow4);
		float fSlow363 = ((iSlow1) ? ((iSlow3) ? 0.008776f * fSlow2 + 0.032205f : 0.040981f - 0.01081f * fSlow4) : fSlow362);
		float fSlow364 = tanhf(fConst2 / (fSlow363 + fSlow7 * (((iSlow1) ? fSlow362 : ((iSlow3) ? 0.024345f * fSlow2 + 0.036927f : 0.061272f - 0.04028f * fSlow4)) - fSlow363)));
		float fSlow365 = Ffi_morph_faustpower2_f(fSlow364);
		float fSlow366 = fSlow365 + (1.0f - fSlow365) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow361 + fSlow7 * (((iSlow1) ? fSlow360 : ((iSlow3) ? 3479.7234f - 260.60715f * fSlow2 : 1333.6292f * fSlow4 + 3219.1162f)) - fSlow361))));
		float fSlow367 = std::min<float>(fSlow364 / fSlow366, 3.4028235e+38f) + 1.0f;
		float fSlow368 = ((iSlow3) ? 0.268207f - 0.133245f * fSlow2 : 0.134962f - 0.126273f * fSlow4);
		float fSlow369 = ((iSlow1) ? ((iSlow3) ? 0.083415f - 0.006999f * fSlow2 : 0.076416f - 0.007342f * fSlow4) : fSlow368);
		float fSlow370 = Ffi_morph_faustpower2_f(fSlow364 + 1.0f);
		float fSlow371 = std::min<float>(fConst3 * (fSlow370 * (fSlow369 + fSlow7 * (((iSlow1) ? fSlow368 : ((iSlow3) ? 0.093521f - 0.064745f * fSlow2 : 0.011072f * fSlow4 + 0.028776f)) - fSlow369)) / fSlow366), 3.4028235e+38f);
		float fSlow372 = std::min<float>(4.0f * (fSlow366 / fSlow370), 3.4028235e+38f);
		float fSlow373 = ((iSlow3) ? 1429.949f * fSlow2 + 2983.8503f : 41.05244f * fSlow4 + 4413.7993f);
		float fSlow374 = ((iSlow1) ? ((iSlow3) ? 378.118f * fSlow2 + 2970.4438f : 1076.7572f * fSlow4 + 3348.562f) : fSlow373);
		float fSlow375 = ((iSlow3) ? 0.009811f * fSlow2 + 0.036326f : 0.011357f * fSlow4 + 0.046137f);
		float fSlow376 = ((iSlow1) ? ((iSlow3) ? 0.011902f * fSlow2 + 0.036868f : 0.04877f - 0.020363f * fSlow4) : fSlow375);
		float fSlow377 = tanhf(fConst2 / (fSlow376 + fSlow7 * (((iSlow1) ? fSlow375 : ((iSlow3) ? 0.012975f * fSlow2 + 0.038435f : 0.05141f - 0.032322f * fSlow4)) - fSlow376)));
		float fSlow378 = Ffi_morph_faustpower2_f(fSlow377);
		float fSlow379 = fSlow378 + (1.0f - fSlow378) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow374 + fSlow7 * (((iSlow1) ? fSlow373 : ((iSlow3) ? 3342.1897f - 290.74252f * fSlow2 : 1338.395f * fSlow4 + 3051.447f)) - fSlow374))));
		float fSlow380 = std::min<float>(fSlow377 / fSlow379, 3.4028235e+38f) + 1.0f;
		float fSlow381 = ((iSlow3) ? 0.047457f * fSlow2 + 0.041711f : 0.089168f - 0.072352f * fSlow4);
		float fSlow382 = ((iSlow1) ? ((iSlow3) ? 0.159442f * fSlow2 + 0.097678f : 0.25712f - 0.192254f * fSlow4) : fSlow381);
		float fSlow383 = Ffi_morph_faustpower2_f(fSlow377 + 1.0f);
		float fSlow384 = std::min<float>(fConst3 * (fSlow383 * (fSlow382 + fSlow7 * (((iSlow1) ? fSlow381 : ((iSlow3) ? 0.104651f - 0.004098f * fSlow2 : 0.100553f - 0.056938f * fSlow4)) - fSlow382)) / fSlow379), 3.4028235e+38f);
		float fSlow385 = std::min<float>(4.0f * (fSlow379 / fSlow383), 3.4028235e+38f);
		float fSlow386 = ((iSlow3) ? 1288.6215f * fSlow2 + 2782.6428f : 269.63208f * fSlow4 + 4071.2642f);
		float fSlow387 = ((iSlow1) ? ((iSlow3) ? 442.8299f * fSlow2 + 2792.6528f : 1021.8258f * fSlow4 + 3235.4827f) : fSlow386);
		float fSlow388 = ((iSlow3) ? 0.05051f - 0.019562f * fSlow2 : 0.030948f - 0.00496f * fSlow4);
		float fSlow389 = ((iSlow1) ? ((iSlow3) ? 0.01288f * fSlow2 + 0.032984f : 0.045864f - 0.018589f * fSlow4) : fSlow388);
		float fSlow390 = tanhf(fConst2 / (fSlow389 + fSlow7 * (((iSlow1) ? fSlow388 : ((iSlow3) ? 0.057999f - 0.006388f * fSlow2 : 0.051611f - 0.019598f * fSlow4)) - fSlow389)));
		float fSlow391 = Ffi_morph_faustpower2_f(fSlow390);
		float fSlow392 = fSlow391 + (1.0f - fSlow391) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow387 + fSlow7 * (((iSlow1) ? fSlow386 : ((iSlow3) ? 2967.4363f - 90.72323f * fSlow2 : 1352.0889f * fSlow4 + 2876.7131f)) - fSlow387))));
		float fSlow393 = std::min<float>(fSlow390 / fSlow392, 3.4028235e+38f) + 1.0f;
		float fSlow394 = ((iSlow3) ? 0.062276f * fSlow2 + 0.116704f : 0.17898f - 0.171517f * fSlow4);
		float fSlow395 = ((iSlow1) ? ((iSlow3) ? 0.055669f * fSlow2 + 0.072482f : 0.128151f - 0.087646f * fSlow4) : fSlow394);
		float fSlow396 = Ffi_morph_faustpower2_f(fSlow390 + 1.0f);
		float fSlow397 = std::min<float>(fConst3 * (fSlow396 * (fSlow395 + fSlow7 * (((iSlow1) ? fSlow394 : ((iSlow3) ? 0.053139f - 0.028951f * fSlow2 : 0.024188f - 0.010492f * fSlow4)) - fSlow395)) / fSlow392), 3.4028235e+38f);
		float fSlow398 = std::min<float>(4.0f * (fSlow392 / fSlow396), 3.4028235e+38f);
		float fSlow399 = ((iSlow3) ? 1125.3442f * fSlow2 + 2672.9075f : 94.10081f * fSlow4 + 3798.2517f);
		float fSlow400 = ((iSlow1) ? ((iSlow3) ? 385.86276f * fSlow2 + 2587.1409f : 1178.4542f * fSlow4 + 2973.0034f) : fSlow399);
		float fSlow401 = ((iSlow3) ? 0.07178f - 0.033824f * fSlow2 : 0.005843f * fSlow4 + 0.037956f);
		float fSlow402 = ((iSlow1) ? ((iSlow3) ? 0.021831f * fSlow2 + 0.024086f : 0.045917f - 0.021197f * fSlow4) : fSlow401);
		float fSlow403 = tanhf(fConst2 / (fSlow402 + fSlow7 * (((iSlow1) ? fSlow401 : ((iSlow3) ? 0.008101f * fSlow2 + 0.037272f : 0.045373f - 0.012019f * fSlow4)) - fSlow402)));
		float fSlow404 = Ffi_morph_faustpower2_f(fSlow403);
		float fSlow405 = fSlow404 + (1.0f - fSlow404) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow400 + fSlow7 * (((iSlow1) ? fSlow399 : ((iSlow3) ? 2821.186f - 96.5234f * fSlow2 : 948.99445f * fSlow4 + 2724.6626f)) - fSlow400))));
		float fSlow406 = std::min<float>(fSlow403 / fSlow405, 3.4028235e+38f) + 1.0f;
		float fSlow407 = ((iSlow3) ? 0.090181f - 0.014581f * fSlow2 : 0.085248f * fSlow4 + 0.0756f);
		float fSlow408 = ((iSlow1) ? ((iSlow3) ? 0.153562f * fSlow2 + 0.071332f : 0.224894f - 0.197675f * fSlow4) : fSlow407);
		float fSlow409 = Ffi_morph_faustpower2_f(fSlow403 + 1.0f);
		float fSlow410 = std::min<float>(fConst3 * (fSlow409 * (fSlow408 + fSlow7 * (((iSlow1) ? fSlow407 : ((iSlow3) ? 0.383899f - 0.297532f * fSlow2 : 0.021604f * fSlow4 + 0.086367f)) - fSlow408)) / fSlow405), 3.4028235e+38f);
		float fSlow411 = std::min<float>(4.0f * (fSlow405 / fSlow409), 3.4028235e+38f);
		float fSlow412 = ((iSlow3) ? 1123.853f * fSlow2 + 2445.41f : 179.11232f * fSlow4 + 3569.263f);
		float fSlow413 = ((iSlow1) ? ((iSlow3) ? 475.9489f * fSlow2 + 2382.344f : 646.8076f * fSlow4 + 2858.293f) : fSlow412);
		float fSlow414 = ((iSlow3) ? 0.059744f - 0.02969f * fSlow2 : 0.011657f * fSlow4 + 0.030054f);
		float fSlow415 = ((iSlow1) ? ((iSlow3) ? 0.034464f * fSlow2 + 0.018537f : 0.053001f - 0.003553f * fSlow4) : fSlow414);
		float fSlow416 = tanhf(fConst2 / (fSlow415 + fSlow7 * (((iSlow1) ? fSlow414 : ((iSlow3) ? 0.064964f - 0.014029f * fSlow2 : 0.017958f * fSlow4 + 0.050935f)) - fSlow415)));
		float fSlow417 = Ffi_morph_faustpower2_f(fSlow416);
		float fSlow418 = fSlow417 + (1.0f - fSlow417) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow413 + fSlow7 * (((iSlow1) ? fSlow412 : ((iSlow3) ? 2672.4702f - 173.07303f * fSlow2 : 931.98846f * fSlow4 + 2499.3972f)) - fSlow413))));
		float fSlow419 = std::min<float>(fSlow416 / fSlow418, 3.4028235e+38f) + 1.0f;
		float fSlow420 = ((iSlow3) ? 0.021233f * fSlow2 + 0.134081f : 0.155314f - 0.09603f * fSlow4);
		float fSlow421 = ((iSlow1) ? ((iSlow3) ? 0.042067f * fSlow2 + 0.048839f : 0.090906f - 0.048702f * fSlow4) : fSlow420);
		float fSlow422 = Ffi_morph_faustpower2_f(fSlow416 + 1.0f);
		float fSlow423 = std::min<float>(fConst3 * (fSlow422 * (fSlow421 + fSlow7 * (((iSlow1) ? fSlow420 : ((iSlow3) ? 0.112585f - 0.035612f * fSlow2 : 0.076973f - 0.05387f * fSlow4)) - fSlow421)) / fSlow418), 3.4028235e+38f);
		float fSlow424 = std::min<float>(4.0f * (fSlow418 / fSlow422), 3.4028235e+38f);
		float fSlow425 = ((iSlow3) ? 1005.5914f * fSlow2 + 2190.8145f : 325.64194f * fSlow4 + 3196.406f);
		float fSlow426 = ((iSlow1) ? ((iSlow3) ? 562.2042f * fSlow2 + 2185.7988f : 640.5075f * fSlow4 + 2748.0032f) : fSlow425);
		float fSlow427 = ((iSlow3) ? 0.073765f - 0.034325f * fSlow2 : 0.029124f * fSlow4 + 0.03944f);
		float fSlow428 = ((iSlow1) ? ((iSlow3) ? 0.02995f - 0.010736f * fSlow2 : 0.02813f * fSlow4 + 0.019214f) : fSlow427);
		float fSlow429 = tanhf(fConst2 / (fSlow428 + fSlow7 * (((iSlow1) ? fSlow427 : ((iSlow3) ? 0.066401f - 0.013583f * fSlow2 : 0.021891f * fSlow4 + 0.052818f)) - fSlow428)));
		float fSlow430 = Ffi_morph_faustpower2_f(fSlow429);
		float fSlow431 = fSlow430 + (1.0f - fSlow430) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow426 + fSlow7 * (((iSlow1) ? fSlow425 : ((iSlow3) ? 2533.3542f - 139.34753f * fSlow2 : 935.54895f * fSlow4 + 2394.0068f)) - fSlow426))));
		float fSlow432 = std::min<float>(fSlow429 / fSlow431, 3.4028235e+38f) + 1.0f;
		float fSlow433 = ((iSlow3) ? 0.302569f - 0.17804f * fSlow2 : 0.124529f - 0.114762f * fSlow4);
		float fSlow434 = ((iSlow1) ? ((iSlow3) ? 0.161678f - 0.118752f * fSlow2 : 0.042926f - 0.000651f * fSlow4) : fSlow433);
		float fSlow435 = Ffi_morph_faustpower2_f(fSlow429 + 1.0f);
		float fSlow436 = std::min<float>(fConst3 * (fSlow435 * (fSlow434 + fSlow7 * (((iSlow1) ? fSlow433 : ((iSlow3) ? 0.062214f - 0.034815f * fSlow2 : 0.016601f * fSlow4 + 0.027399f)) - fSlow434)) / fSlow431), 3.4028235e+38f);
		float fSlow437 = std::min<float>(4.0f * (fSlow431 / fSlow435), 3.4028235e+38f);
		float fSlow438 = ((iSlow3) ? 795.44165f * fSlow2 + 1983.8325f : 167.48326f * fSlow4 + 2779.2742f);
		float fSlow439 = ((iSlow1) ? ((iSlow3) ? 562.14355f * fSlow2 + 2020.1691f : 695.454f * fSlow4 + 2582.3127f) : fSlow438);
		float fSlow440 = ((iSlow3) ? 0.079021f - 0.048154f * fSlow2 : 0.005273f * fSlow4 + 0.030867f);
		float fSlow441 = ((iSlow1) ? ((iSlow3) ? 0.059098f - 0.023858f * fSlow2 : 0.033823f * fSlow4 + 0.03524f) : fSlow440);
		float fSlow442 = tanhf(fConst2 / (fSlow441 + fSlow7 * (((iSlow1) ? fSlow440 : ((iSlow3) ? 0.12083f - 0.066636f * fSlow2 : 0.054194f - 0.040041f * fSlow4)) - fSlow441)));
		float fSlow443 = Ffi_morph_faustpower2_f(fSlow442);
		float fSlow444 = fSlow443 + (1.0f - fSlow443) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow439 + fSlow7 * (((iSlow1) ? fSlow438 : ((iSlow3) ? 105.553955f * fSlow2 + 2197.107f : 851.6212f * fSlow4 + 2302.661f)) - fSlow439))));
		float fSlow445 = std::min<float>(fSlow442 / fSlow444, 3.4028235e+38f) + 1.0f;
		float fSlow446 = ((iSlow3) ? 0.128493f - 0.104529f * fSlow2 : 0.023964f - 0.010776f * fSlow4);
		float fSlow447 = ((iSlow1) ? ((iSlow3) ? 0.116274f - 0.059842f * fSlow2 : 0.103847f * fSlow4 + 0.056432f) : fSlow446);
		float fSlow448 = Ffi_morph_faustpower2_f(fSlow442 + 1.0f);
		float fSlow449 = std::min<float>(fConst3 * (fSlow448 * (fSlow447 + fSlow7 * (((iSlow1) ? fSlow446 : ((iSlow3) ? 0.147543f - 0.076822f * fSlow2 : 0.070721f - 0.056885f * fSlow4)) - fSlow447)) / fSlow444), 3.4028235e+38f);
		float fSlow450 = std::min<float>(4.0f * (fSlow444 / fSlow448), 3.4028235e+38f);
		float fSlow451 = ((iSlow3) ? 613.06366f * fSlow2 + 1839.1631f : 329.2404f * fSlow4 + 2452.2268f);
		float fSlow452 = ((iSlow1) ? ((iSlow3) ? 500.15796f * fSlow2 + 1950.8091f : 249.07468f * fSlow4 + 2450.967f) : fSlow451);
		float fSlow453 = ((iSlow3) ? 0.007854f * fSlow2 + 0.05276f : 0.060614f - 0.017759f * fSlow4);
		float fSlow454 = ((iSlow1) ? ((iSlow3) ? 0.058375f - 0.019113f * fSlow2 : 0.011927f * fSlow4 + 0.039262f) : fSlow453);
		float fSlow455 = tanhf(fConst2 / (fSlow454 + fSlow7 * (((iSlow1) ? fSlow453 : ((iSlow3) ? 0.068871f - 0.00187f * fSlow2 : 0.067001f - 0.006764f * fSlow4)) - fSlow454)));
		float fSlow456 = Ffi_morph_faustpower2_f(fSlow455);
		float fSlow457 = fSlow456 + (1.0f - fSlow456) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow452 + fSlow7 * (((iSlow1) ? fSlow451 : ((iSlow3) ? 167.37387f * fSlow2 + 1994.9257f : 511.8359f * fSlow4 + 2162.2996f)) - fSlow452))));
		float fSlow458 = std::min<float>(fSlow455 / fSlow457, 3.4028235e+38f) + 1.0f;
		float fSlow459 = ((iSlow3) ? 0.060371f * fSlow2 + 0.037156f : 0.097527f - 0.090492f * fSlow4);
		float fSlow460 = ((iSlow1) ? ((iSlow3) ? 0.19215f * fSlow2 + 0.160114f : 0.352264f - 0.177852f * fSlow4) : fSlow459);
		float fSlow461 = Ffi_morph_faustpower2_f(fSlow455 + 1.0f);
		float fSlow462 = std::min<float>(fConst3 * (fSlow461 * (fSlow460 + fSlow7 * (((iSlow1) ? fSlow459 : ((iSlow3) ? 0.193343f - 0.128627f * fSlow2 : 0.094884f * fSlow4 + 0.064716f)) - fSlow460)) / fSlow457), 3.4028235e+38f);
		float fSlow463 = std::min<float>(4.0f * (fSlow457 / fSlow461), 3.4028235e+38f);
		float fSlow464 = ((iSlow3) ? 581.0075f * fSlow2 + 1704.7762f : 280.65182f * fSlow4 + 2285.7837f);
		float fSlow465 = ((iSlow1) ? ((iSlow3) ? 313.19724f * fSlow2 + 1860.7003f : 420.43997f * fSlow4 + 2173.8975f) : fSlow464);
		float fSlow466 = ((iSlow3) ? 0.005962f * fSlow2 + 0.05539f : 0.020597f * fSlow4 + 0.061352f);
		float fSlow467 = ((iSlow1) ? ((iSlow3) ? 0.047413f - 0.006742f * fSlow2 : 0.006819f * fSlow4 + 0.040671f) : fSlow466);
		float fSlow468 = tanhf(fConst2 / (fSlow467 + fSlow7 * (((iSlow1) ? fSlow466 : ((iSlow3) ? 0.079975f - 0.007979f * fSlow2 : 0.071996f - 0.037005f * fSlow4)) - fSlow467)));
		float fSlow469 = Ffi_morph_faustpower2_f(fSlow468);
		float fSlow470 = fSlow469 + (1.0f - fSlow469) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow465 + fSlow7 * (((iSlow1) ? fSlow464 : ((iSlow3) ? 211.27103f * fSlow2 + 1628.9448f : 161.59038f * fSlow4 + 1840.2158f)) - fSlow465))));
		float fSlow471 = std::min<float>(fSlow468 / fSlow470, 3.4028235e+38f) + 1.0f;
		float fSlow472 = ((iSlow3) ? 0.204924f * fSlow2 + 0.105021f : 0.309945f - 0.251771f * fSlow4);
		float fSlow473 = ((iSlow1) ? ((iSlow3) ? 0.259307f * fSlow2 + 0.244054f : 0.503361f - 0.311137f * fSlow4) : fSlow472);
		float fSlow474 = Ffi_morph_faustpower2_f(fSlow468 + 1.0f);
		float fSlow475 = std::min<float>(fConst3 * (fSlow474 * (fSlow473 + fSlow7 * (((iSlow1) ? fSlow472 : ((iSlow3) ? 0.244908f - 0.064444f * fSlow2 : 0.180464f - 0.163808f * fSlow4)) - fSlow473)) / fSlow470), 3.4028235e+38f);
		float fSlow476 = std::min<float>(4.0f * (fSlow470 / fSlow474), 3.4028235e+38f);
		float fSlow477 = ((iSlow3) ? 537.95026f * fSlow2 + 1545.9506f : 367.31976f * fSlow4 + 2083.901f);
		float fSlow478 = ((iSlow1) ? ((iSlow3) ? 210.86137f * fSlow2 + 1727.8253f : 401.51764f * fSlow4 + 1938.6868f) : fSlow477);
		float fSlow479 = ((iSlow3) ? 0.01543f * fSlow2 + 0.046195f : 0.020991f * fSlow4 + 0.061625f);
		float fSlow480 = ((iSlow1) ? ((iSlow3) ? 0.045315f - 0.020538f * fSlow2 : 0.033351f * fSlow4 + 0.024777f) : fSlow479);
		float fSlow481 = tanhf(fConst2 / (fSlow480 + fSlow7 * (((iSlow1) ? fSlow479 : ((iSlow3) ? 0.102785f - 0.035452f * fSlow2 : 0.021216f * fSlow4 + 0.067333f)) - fSlow480)));
		float fSlow482 = Ffi_morph_faustpower2_f(fSlow481);
		float fSlow483 = fSlow482 + (1.0f - fSlow482) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow478 + fSlow7 * (((iSlow1) ? fSlow477 : ((iSlow3) ? 26.946182f * fSlow2 + 1540.4204f : 210.45299f * fSlow4 + 1567.3666f)) - fSlow478))));
		float fSlow484 = std::min<float>(fSlow481 / fSlow483, 3.4028235e+38f) + 1.0f;
		float fSlow485 = ((iSlow3) ? 0.101797f * fSlow2 + 0.898203f : 1.0f - 0.97035f * fSlow4);
		float fSlow486 = ((iSlow1) ? ((iSlow3) ? 0.131491f - 0.071055f * fSlow2 : 0.024677f * fSlow4 + 0.060436f) : fSlow485);
		float fSlow487 = Ffi_morph_faustpower2_f(fSlow481 + 1.0f);
		float fSlow488 = std::min<float>(fConst3 * (fSlow487 * (fSlow486 + fSlow7 * (((iSlow1) ? fSlow485 : ((iSlow3) ? 0.006706f * fSlow2 + 0.168681f : 0.175387f - 0.081861f * fSlow4)) - fSlow486)) / fSlow483), 3.4028235e+38f);
		float fSlow489 = std::min<float>(4.0f * (fSlow483 / fSlow487), 3.4028235e+38f);
		float fSlow490 = ((iSlow3) ? 450.22385f * fSlow2 + 1226.9227f : 418.4399f * fSlow4 + 1677.1466f);
		float fSlow491 = ((iSlow1) ? ((iSlow3) ? 240.07812f * fSlow2 + 1577.1387f : 143.76831f * fSlow4 + 1817.2168f) : fSlow490);
		float fSlow492 = ((iSlow3) ? 0.005938f * fSlow2 + 0.054547f : 0.060485f - 0.000694f * fSlow4);
		float fSlow493 = ((iSlow1) ? ((iSlow3) ? 0.060621f - 0.033823f * fSlow2 : 0.014016f * fSlow4 + 0.026798f) : fSlow492);
		float fSlow494 = tanhf(fConst2 / (fSlow493 + fSlow7 * (((iSlow1) ? fSlow492 : ((iSlow3) ? 0.103862f - 0.045335f * fSlow2 : 0.022646f * fSlow4 + 0.058527f)) - fSlow493)));
		float fSlow495 = Ffi_morph_faustpower2_f(fSlow494);
		float fSlow496 = fSlow495 + (1.0f - fSlow495) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow491 + fSlow7 * (((iSlow1) ? fSlow490 : ((iSlow3) ? 74.39823f * fSlow2 + 1404.011f : 37.139362f * fSlow4 + 1478.4092f)) - fSlow491))));
		float fSlow497 = std::min<float>(fSlow494 / fSlow496, 3.4028235e+38f) + 1.0f;
		float fSlow498 = ((iSlow3) ? 0.083986f * fSlow2 + 0.078666f : 0.025338f * fSlow4 + 0.162652f);
		float fSlow499 = ((iSlow1) ? ((iSlow3) ? 0.206985f - 0.086221f * fSlow2 : 0.120764f - 0.097105f * fSlow4) : fSlow498);
		float fSlow500 = Ffi_morph_faustpower2_f(fSlow494 + 1.0f);
		float fSlow501 = std::min<float>(fConst3 * (fSlow500 * (fSlow499 + fSlow7 * (((iSlow1) ? fSlow498 : ((iSlow3) ? 0.266577f * fSlow2 + 0.043454f : 0.058155f * fSlow4 + 0.310031f)) - fSlow499)) / fSlow496), 3.4028235e+38f);
		float fSlow502 = std::min<float>(4.0f * (fSlow496 / fSlow500), 3.4028235e+38f);
		float fSlow503 = ((iSlow3) ? 425.69965f * fSlow2 + 1098.8634f : 240.07825f * fSlow4 + 1524.563f);
		float fSlow504 = ((iSlow1) ? ((iSlow3) ? 254.14207f * fSlow2 + 1394.79f : 176.92564f * fSlow4 + 1648.9321f) : fSlow503);
		float fSlow505 = ((iSlow3) ? 0.067029f - 0.012397f * fSlow2 : 0.019676f * fSlow4 + 0.054632f);
		float fSlow506 = ((iSlow1) ? ((iSlow3) ? 0.066531f - 0.016926f * fSlow2 : 0.049605f - 0.006356f * fSlow4) : fSlow505);
		float fSlow507 = tanhf(fConst2 / (fSlow506 + fSlow7 * (((iSlow1) ? fSlow505 : ((iSlow3) ? 0.039899f * fSlow2 + 0.119615f : 0.159514f - 0.027974f * fSlow4)) - fSlow506)));
		float fSlow508 = Ffi_morph_faustpower2_f(fSlow507);
		float fSlow509 = fSlow508 + (1.0f - fSlow508) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow504 + fSlow7 * (((iSlow1) ? fSlow503 : ((iSlow3) ? 36.208252f * fSlow2 + 1203.1028f : 1239.311f - 29.378649f * fSlow4)) - fSlow504))));
		float fSlow510 = std::min<float>(fSlow507 / fSlow509, 3.4028235e+38f) + 1.0f;
		float fSlow511 = ((iSlow3) ? 0.104616f * fSlow2 + 0.182057f : 0.286673f - 0.041432f * fSlow4);
		float fSlow512 = ((iSlow1) ? ((iSlow3) ? 0.463743f - 0.356058f * fSlow2 : 0.107685f - 0.083618f * fSlow4) : fSlow511);
		float fSlow513 = Ffi_morph_faustpower2_f(fSlow507 + 1.0f);
		float fSlow514 = std::min<float>(fConst3 * (fSlow513 * (fSlow512 + fSlow7 * (((iSlow1) ? fSlow511 : ((iSlow3) ? 0.232076f - 0.181421f * fSlow2 : 0.555112f * fSlow4 + 0.050655f)) - fSlow512)) / fSlow509), 3.4028235e+38f);
		float fSlow515 = std::min<float>(4.0f * (fSlow509 / fSlow513), 3.4028235e+38f);
		float fSlow516 = ((iSlow3) ? 287.86853f * fSlow2 + 992.20044f : 124.8791f * fSlow4 + 1280.069f);
		float fSlow517 = ((iSlow1) ? ((iSlow3) ? 33.614304f * fSlow2 + 1287.7014f : 283.16318f * fSlow4 + 1321.3157f) : fSlow516);
		float fSlow518 = ((iSlow3) ? 0.055543f - 0.029666f * fSlow2 : 0.037952f * fSlow4 + 0.025877f);
		float fSlow519 = ((iSlow1) ? ((iSlow3) ? 0.052897f - 0.019907f * fSlow2 : 0.03299f - 0.00608f * fSlow4) : fSlow518);
		float fSlow520 = tanhf(fConst2 / (fSlow519 + fSlow7 * (((iSlow1) ? fSlow518 : ((iSlow3) ? 0.130569f - 0.01681f * fSlow2 : 0.007035f * fSlow4 + 0.113759f)) - fSlow519)));
		float fSlow521 = Ffi_morph_faustpower2_f(fSlow520);
		float fSlow522 = fSlow521 + (1.0f - fSlow521) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow517 + fSlow7 * (((iSlow1) ? fSlow516 : ((iSlow3) ? 1096.7743f - 29.30147f * fSlow2 : 1067.4728f - 42.48749f * fSlow4)) - fSlow517))));
		float fSlow523 = std::min<float>(fSlow520 / fSlow522, 3.4028235e+38f) + 1.0f;
		float fSlow524 = ((iSlow3) ? 0.283249f - 0.203294f * fSlow2 : 0.079955f - 0.057555f * fSlow4);
		float fSlow525 = ((iSlow1) ? ((iSlow3) ? 0.025918f * fSlow2 + 0.157813f : 0.183731f - 0.025004f * fSlow4) : fSlow524);
		float fSlow526 = Ffi_morph_faustpower2_f(fSlow520 + 1.0f);
		float fSlow527 = std::min<float>(fConst3 * (fSlow526 * (fSlow525 + fSlow7 * (((iSlow1) ? fSlow524 : ((iSlow3) ? 0.077669f * fSlow2 + 0.141424f : 0.219093f - 0.192253f * fSlow4)) - fSlow525)) / fSlow522), 3.4028235e+38f);
		float fSlow528 = std::min<float>(4.0f * (fSlow522 / fSlow526), 3.4028235e+38f);
		float fSlow529 = ((iSlow3) ? 290.21884f * fSlow2 + 855.5764f : 85.55823f * fSlow4 + 1145.7952f);
		float fSlow530 = ((iSlow1) ? ((iSlow3) ? 1125.2039f - 36.80192f * fSlow2 : 320.4213f * fSlow4 + 1088.4019f) : fSlow529);
		float fSlow531 = ((iSlow3) ? 0.083836f - 0.006046f * fSlow2 : 0.07779f - 0.034703f * fSlow4);
		float fSlow532 = ((iSlow1) ? ((iSlow3) ? 0.050149f - 0.026176f * fSlow2 : 0.023973f - 0.003872f * fSlow4) : fSlow531);
		float fSlow533 = tanhf(fConst2 / (fSlow532 + fSlow7 * (((iSlow1) ? fSlow531 : ((iSlow3) ? 0.194764f - 0.067639f * fSlow2 : 0.127125f - 0.051953f * fSlow4)) - fSlow532)));
		float fSlow534 = Ffi_morph_faustpower2_f(fSlow533);
		float fSlow535 = fSlow534 + (1.0f - fSlow534) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow530 + fSlow7 * (((iSlow1) ? fSlow529 : ((iSlow3) ? 26.764854f * fSlow2 + 911.2614f : 938.0263f - 75.252686f * fSlow4)) - fSlow530))));
		float fSlow536 = std::min<float>(fSlow533 / fSlow535, 3.4028235e+38f) + 1.0f;
		float fSlow537 = ((iSlow3) ? 0.001538f * fSlow2 + 0.041223f : 0.042761f - 0.03192f * fSlow4);
		float fSlow538 = ((iSlow1) ? ((iSlow3) ? 0.114084f * fSlow2 + 0.115279f : 0.229363f - 0.115382f * fSlow4) : fSlow537);
		float fSlow539 = Ffi_morph_faustpower2_f(fSlow533 + 1.0f);
		float fSlow540 = std::min<float>(fConst3 * (fSlow539 * (fSlow538 + fSlow7 * (((iSlow1) ? fSlow537 : ((iSlow3) ? 0.21942f * fSlow2 + 0.127173f : 0.346593f - 0.320485f * fSlow4)) - fSlow538)) / fSlow535), 3.4028235e+38f);
		float fSlow541 = std::min<float>(4.0f * (fSlow535 / fSlow539), 3.4028235e+38f);
		float fSlow542 = ((iSlow3) ? 126.27457f * fSlow2 + 637.81366f : 364.6816f * fSlow4 + 764.0882f);
		float fSlow543 = ((iSlow1) ? ((iSlow3) ? 981.5843f - 3.304995f * fSlow2 : 267.1754f * fSlow4 + 978.2793f) : fSlow542);
		float fSlow544 = ((iSlow3) ? 0.165197f - 0.028395f * fSlow2 : 0.136802f - 0.117327f * fSlow4);
		float fSlow545 = ((iSlow1) ? ((iSlow3) ? 0.131998f - 0.097894f * fSlow2 : 0.034104f - 0.013969f * fSlow4) : fSlow544);
		float fSlow546 = tanhf(fConst2 / (fSlow545 + fSlow7 * (((iSlow1) ? fSlow544 : ((iSlow3) ? 0.001323f * fSlow2 + 0.131234f : 0.132557f - 0.074166f * fSlow4)) - fSlow545)));
		float fSlow547 = Ffi_morph_faustpower2_f(fSlow546);
		float fSlow548 = fSlow547 + (1.0f - fSlow547) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow543 + fSlow7 * (((iSlow1) ? fSlow542 : ((iSlow3) ? 41.18657f * fSlow2 + 772.21967f : 18.417112f * fSlow4 + 813.40625f)) - fSlow543))));
		float fSlow549 = std::min<float>(fSlow546 / fSlow548, 3.4028235e+38f) + 1.0f;
		float fSlow550 = ((iSlow3) ? 0.359595f - 0.079122f * fSlow2 : 0.280473f - 0.254615f * fSlow4);
		float fSlow551 = ((iSlow1) ? ((iSlow3) ? 0.549911f - 0.3711f * fSlow2 : 0.178811f - 0.000126f * fSlow4) : fSlow550);
		float fSlow552 = Ffi_morph_faustpower2_f(fSlow546 + 1.0f);
		float fSlow553 = std::min<float>(fConst3 * (fSlow552 * (fSlow551 + fSlow7 * (((iSlow1) ? fSlow550 : ((iSlow3) ? 0.663184f - 0.428013f * fSlow2 : 0.235171f - 0.209666f * fSlow4)) - fSlow551)) / fSlow548), 3.4028235e+38f);
		float fSlow554 = std::min<float>(4.0f * (fSlow548 / fSlow552), 3.4028235e+38f);
		float fSlow555 = ((iSlow3) ? 159.30103f * fSlow2 + 523.6266f : 250.92805f * fSlow4 + 682.9276f);
		float fSlow556 = ((iSlow1) ? ((iSlow3) ? 53.180077f * fSlow2 + 775.00256f : 149.49306f * fSlow4 + 828.1826f) : fSlow555);
		float fSlow557 = ((iSlow3) ? 0.01303f * fSlow2 + 0.08444f : 0.100047f * fSlow4 + 0.09747f);
		float fSlow558 = ((iSlow1) ? ((iSlow3) ? 0.023532f * fSlow2 + 0.026433f : 0.00089f * fSlow4 + 0.049965f) : fSlow557);
		float fSlow559 = tanhf(fConst2 / (fSlow558 + fSlow7 * (((iSlow1) ? fSlow557 : ((iSlow3) ? 0.004598f * fSlow2 + 0.103791f : 0.179034f * fSlow4 + 0.108389f)) - fSlow558)));
		float fSlow560 = Ffi_morph_faustpower2_f(fSlow559);
		float fSlow561 = fSlow560 + (1.0f - fSlow560) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow556 + fSlow7 * (((iSlow1) ? fSlow555 : ((iSlow3) ? 172.06265f * fSlow2 + 555.0411f : 727.1037f - 124.23113f * fSlow4)) - fSlow556))));
		float fSlow562 = std::min<float>(fSlow559 / fSlow561, 3.4028235e+38f) + 1.0f;
		float fSlow563 = ((iSlow3) ? 0.55471f - 0.35463f * fSlow2 : 0.20008f - 0.089482f * fSlow4);
		float fSlow564 = ((iSlow1) ? ((iSlow3) ? 0.199151f * fSlow2 + 0.515946f : 0.715097f - 0.352481f * fSlow4) : fSlow563);
		float fSlow565 = Ffi_morph_faustpower2_f(fSlow559 + 1.0f);
		float fSlow566 = std::min<float>(fConst3 * (fSlow565 * (fSlow564 + fSlow7 * (((iSlow1) ? fSlow563 : ((iSlow3) ? 0.130557f * fSlow2 + 0.167366f : 0.297923f - 0.075548f * fSlow4)) - fSlow564)) / fSlow561), 3.4028235e+38f);
		float fSlow567 = std::min<float>(4.0f * (fSlow561 / fSlow565), 3.4028235e+38f);
		float fSlow568 = ((iSlow3) ? 122.21689f * fSlow2 + 426.38156f : 67.26439f * fSlow4 + 548.59845f);
		float fSlow569 = ((iSlow1) ? ((iSlow3) ? 109.67344f * fSlow2 + 527.94556f : 223.27843f * fSlow4 + 637.619f) : fSlow568);
		float fSlow570 = ((iSlow3) ? 0.179001f - 0.116672f * fSlow2 : 0.013727f * fSlow4 + 0.062329f);
		float fSlow571 = ((iSlow1) ? ((iSlow3) ? 0.088069f - 0.017413f * fSlow2 : 0.070656f - 0.040457f * fSlow4) : fSlow570);
		float fSlow572 = tanhf(fConst2 / (fSlow571 + fSlow7 * (((iSlow1) ? fSlow570 : ((iSlow3) ? 0.021768f * fSlow2 + 0.24798f : 0.269748f - 0.193025f * fSlow4)) - fSlow571)));
		float fSlow573 = Ffi_morph_faustpower2_f(fSlow572);
		float fSlow574 = fSlow573 + (1.0f - fSlow573) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow569 + fSlow7 * (((iSlow1) ? fSlow568 : ((iSlow3) ? 209.3031f * fSlow2 + 336.3436f : 545.6467f - 69.26226f * fSlow4)) - fSlow569))));
		float fSlow575 = std::min<float>(fSlow572 / fSlow574, 3.4028235e+38f) + 1.0f;
		float fSlow576 = ((iSlow3) ? 0.505589f * fSlow2 + 0.292592f : 0.798181f - 0.360686f * fSlow4);
		float fSlow577 = ((iSlow1) ? ((iSlow3) ? 1.0f - 0.702803f * fSlow2 : 0.389373f * fSlow4 + 0.297197f) : fSlow576);
		float fSlow578 = Ffi_morph_faustpower2_f(fSlow572 + 1.0f);
		float fSlow579 = std::min<float>(fConst3 * (fSlow578 * (fSlow577 + fSlow7 * (((iSlow1) ? fSlow576 : ((iSlow3) ? 1.0f - 0.613935f * fSlow2 : 0.223646f * fSlow4 + 0.386065f)) - fSlow577)) / fSlow574), 3.4028235e+38f);
		float fSlow580 = std::min<float>(4.0f * (fSlow574 / fSlow578), 3.4028235e+38f);
		float fSlow581 = ((iSlow3) ? 10.26815f * fSlow2 + 306.24338f : 64.399124f * fSlow4 + 316.51154f);
		float fSlow582 = ((iSlow1) ? ((iSlow3) ? 65.570175f * fSlow2 + 375.0082f : 70.54113f * fSlow4 + 440.57837f) : fSlow581);
		float fSlow583 = ((iSlow3) ? 0.236061f - 0.025391f * fSlow2 : 0.21067f - 0.017016f * fSlow4);
		float fSlow584 = ((iSlow1) ? ((iSlow3) ? 0.034454f * fSlow2 + 0.102256f : 0.063331f * fSlow4 + 0.13671f) : fSlow583);
		float fSlow585 = tanhf(fConst2 / (fSlow584 + (((iSlow1) ? fSlow583 : ((iSlow3) ? 0.417113f - 0.222052f * fSlow2 : 0.088483f * fSlow4 + 0.195061f)) - fSlow584) * fSlow7));
		float fSlow586 = Ffi_morph_faustpower2_f(fSlow585);
		float fSlow587 = fSlow586 + (1.0f - fSlow586) * Ffi_morph_faustpower2_f(std::sin(fConst1 * (fSlow582 + fSlow7 * (((iSlow1) ? fSlow581 : ((iSlow3) ? 96.58119f * fSlow2 + 222.23163f : 318.81284f - 32.67842f * fSlow4)) - fSlow582))));
		float fSlow588 = std::min<float>(fSlow585 / fSlow587, 3.4028235e+38f) + 1.0f;
		float fSlow589 = ((iSlow3) ? 1.0f - 0.000359f * fSlow2 : 0.000359f * fSlow4 + 0.999641f);
		float fSlow590 = ((iSlow1) ? ((iSlow3) ? 0.00893f * fSlow2 + 0.99107f : 1.0f) : fSlow589);
		float fSlow591 = Ffi_morph_faustpower2_f(fSlow585 + 1.0f);
		float fSlow592 = std::min<float>(fConst3 * (fSlow591 * (fSlow590 + fSlow7 * (((iSlow1) ? fSlow589 : ((iSlow3) ? 0.418773f * fSlow2 + 0.581227f : 1.0f)) - fSlow590)) / fSlow587), 3.4028235e+38f);
		float fSlow593 = std::min<float>(4.0f * (fSlow587 / fSlow591), 3.4028235e+38f);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iRec14[0] = 0;
			int iRec15 = iRec14[1];
			fRec18[0] = fRec18[1] + fRec19[1];
			float fRec20 = float(iRec6[1]) - 0.9978437f * (0.7f * fRec21[2] + 0.15f * (fRec21[1] + fRec21[3]));
			fRec28[0] = fSlow46 * (fSlow27 * (fSlow28 * (fSlow45 * fRec2[(IOTA0 - iSlow44) & 2047] - fSlow42 * fRec2[(IOTA0 - iSlow41) & 2047]) + fSlow39 * fRec2[(IOTA0 - iSlow38) & 2047]) - fSlow36 * fRec2[(IOTA0 - iSlow35) & 2047]) + fSlow33 * fRec2[(IOTA0 - iSlow25) & 2047];
			fRec31[0] = 0.05f * (fRec31[1] + std::min<float>(3.4028235e+38f, fRec28[2] - fRec28[1]));
			float fRec29 = fRec31[0] + fRec28[1];
			fVec0[0] = fSlow47;
			iRec32[0] = (iRec32[1] + (iRec32[1] > 0)) * (fSlow47 <= fVec0[1]) + (fSlow47 > fVec0[1]);
			float fTemp0 = fSlow48 * float(iRec32[0]);
			iRec36[0] = 1103515245 * iRec36[1] + 12345;
			float fTemp1 = 4.656613e-10f * float(iRec36[0]);
			float fTemp2 = fTemp1 - (fSlow50 * fRec33[1] + fRec34[1]);
			fRec33[0] = fRec33[1] + fSlow52 * fTemp2;
			float fTemp3 = fRec33[1] + fSlow51 * fTemp2;
			fRec34[0] = fRec34[1] + fSlow53 * fTemp3;
			float fRec35 = fRec34[1] + fSlow49 * fTemp3;
			float fTemp4 = fSlow54 * fRec35 * std::max<float>(0.0f, std::min<float>(fTemp0, 2.0f - fTemp0));
			fRec37[0] = fRec0[1];
			fRec38[IOTA0 & 2047] = -(0.9978437f * (0.7f * fRec37[2] + 0.15f * (fRec37[1] + fRec37[3])));
			fVec1[0] = fSlow80 * (fSlow61 * (fSlow62 * (fSlow79 * fRec38[(IOTA0 - iSlow78) & 2047] - fSlow76 * fRec38[(IOTA0 - iSlow75) & 2047]) + fSlow73 * fRec38[(IOTA0 - iSlow72) & 2047]) - fSlow70 * fRec38[(IOTA0 - iSlow69) & 2047]) + fSlow67 * fRec38[(IOTA0 - iSlow59) & 2047];
			float fTemp5 = fVec1[1] + fTemp4;
			fVec2[0] = fTemp5;
			fRec39[0] = 0.05f * (fRec39[1] + std::min<float>(3.4028235e+38f, fVec2[2] - fVec2[1]));
			float fTemp6 = fRec39[0] + fVec2[1];
			fVec3[IOTA0 & 2047] = fTemp6;
			float fRec30 = fSlow46 * (fSlow27 * (fSlow28 * (fSlow45 * fVec3[(IOTA0 - iSlow43) & 2047] - fSlow42 * fVec3[(IOTA0 - iSlow40) & 2047]) + fSlow39 * fVec3[(IOTA0 - iSlow37) & 2047]) - fSlow36 * fVec3[(IOTA0 - iSlow34) & 2047]) + fSlow33 * fVec3[(IOTA0 - iSlow24) & 2047];
			fRec25[0] = fRec29;
			float fRec26 = fTemp4 + fRec25[1];
			float fRec27 = fRec30;
			fRec22[IOTA0 & 2047] = fRec26;
			float fRec23 = fSlow80 * (fSlow61 * (fSlow62 * (fSlow79 * fRec22[(IOTA0 - iSlow85) & 2047] - fSlow76 * fRec22[(IOTA0 - iSlow84) & 2047]) + fSlow73 * fRec22[(IOTA0 - iSlow83) & 2047]) - fSlow70 * fRec22[(IOTA0 - iSlow82) & 2047]) + fSlow67 * fRec22[(IOTA0 - iSlow81) & 2047];
			fRec24[0] = fRec27;
			fRec21[0] = fRec24[1];
			float fTemp7 = fRec21[2] + fRec21[3];
			fRec19[0] = fRec19[1] + fSlow86 * (fTemp7 * fSlow17 - (fRec18[1] + fRec19[1] * fSlow13));
			fRec40[0] = fRec40[1] + fRec41[1];
			fRec41[0] = fRec41[1] + fSlow99 * (fTemp7 * fSlow98 - (fRec40[1] + fRec41[1] * fSlow94));
			fRec42[0] = fRec42[1] + fRec43[1];
			fRec43[0] = fRec43[1] + fSlow112 * (fTemp7 * fSlow111 - (fRec42[1] + fRec43[1] * fSlow107));
			fRec44[0] = fRec44[1] + fRec45[1];
			fRec45[0] = fRec45[1] + fSlow125 * (fTemp7 * fSlow124 - (fRec44[1] + fRec45[1] * fSlow120));
			fRec46[0] = fRec46[1] + fRec47[1];
			fRec47[0] = fRec47[1] + fSlow138 * (fTemp7 * fSlow137 - (fRec46[1] + fRec47[1] * fSlow133));
			fRec48[0] = fRec48[1] + fRec49[1];
			fRec49[0] = fRec49[1] + fSlow151 * (fTemp7 * fSlow150 - (fRec48[1] + fRec49[1] * fSlow146));
			fRec50[0] = fRec50[1] + fRec51[1];
			fRec51[0] = fRec51[1] + fSlow164 * (fTemp7 * fSlow163 - (fRec50[1] + fRec51[1] * fSlow159));
			fRec52[0] = fRec52[1] + fRec53[1];
			fRec53[0] = fRec53[1] + fSlow177 * (fTemp7 * fSlow176 - (fRec52[1] + fRec53[1] * fSlow172));
			fRec54[0] = fRec54[1] + fRec55[1];
			fRec55[0] = fRec55[1] + fSlow190 * (fTemp7 * fSlow189 - (fRec54[1] + fRec55[1] * fSlow185));
			fRec56[0] = fRec56[1] + fRec57[1];
			fRec57[0] = fRec57[1] + fSlow203 * (fTemp7 * fSlow202 - (fRec56[1] + fRec57[1] * fSlow198));
			fRec58[0] = fRec58[1] + fRec59[1];
			fRec59[0] = fRec59[1] + fSlow216 * (fTemp7 * fSlow215 - (fRec58[1] + fRec59[1] * fSlow211));
			fRec60[0] = fRec60[1] + fRec61[1];
			fRec61[0] = fRec61[1] + fSlow229 * (fTemp7 * fSlow228 - (fRec60[1] + fRec61[1] * fSlow224));
			fRec62[0] = fRec62[1] + fRec63[1];
			fRec63[0] = fRec63[1] + fSlow242 * (fTemp7 * fSlow241 - (fRec62[1] + fRec63[1] * fSlow237));
			fRec64[0] = fRec64[1] + fRec65[1];
			fRec65[0] = fRec65[1] + fSlow255 * (fTemp7 * fSlow254 - (fRec64[1] + fRec65[1] * fSlow250));
			fRec66[0] = fRec66[1] + fRec67[1];
			fRec67[0] = fRec67[1] + fSlow268 * (fTemp7 * fSlow267 - (fRec66[1] + fRec67[1] * fSlow263));
			fRec68[0] = fRec68[1] + fRec69[1];
			fRec69[0] = fRec69[1] + fSlow281 * (fTemp7 * fSlow280 - (fRec68[1] + fRec69[1] * fSlow276));
			fRec70[0] = fRec70[1] + fRec71[1];
			fRec71[0] = fRec71[1] + fSlow294 * (fTemp7 * fSlow293 - (fRec70[1] + fRec71[1] * fSlow289));
			fRec72[0] = fRec72[1] + fRec73[1];
			fRec73[0] = fRec73[1] + fSlow307 * (fTemp7 * fSlow306 - (fRec72[1] + fRec73[1] * fSlow302));
			fRec74[0] = fRec74[1] + fRec75[1];
			fRec75[0] = fRec75[1] + fSlow320 * (fTemp7 * fSlow319 - (fRec74[1] + fRec75[1] * fSlow315));
			fRec76[0] = fRec76[1] + fRec77[1];
			fRec77[0] = fRec77[1] + fSlow333 * (fTemp7 * fSlow332 - (fRec76[1] + fRec77[1] * fSlow328));
			fRec78[0] = fRec78[1] + fRec79[1];
			fRec79[0] = fRec79[1] + fSlow346 * (fTemp7 * fSlow345 - (fRec78[1] + fRec79[1] * fSlow341));
			fRec80[0] = fRec80[1] + fRec81[1];
			fRec81[0] = fRec81[1] + fSlow359 * (fTemp7 * fSlow358 - (fRec80[1] + fRec81[1] * fSlow354));
			fRec82[0] = fRec82[1] + fRec83[1];
			fRec83[0] = fRec83[1] + fSlow372 * (fTemp7 * fSlow371 - (fRec82[1] + fRec83[1] * fSlow367));
			fRec84[0] = fRec84[1] + fRec85[1];
			fRec85[0] = fRec85[1] + fSlow385 * (fTemp7 * fSlow384 - (fRec84[1] + fRec85[1] * fSlow380));
			fRec86[0] = fRec86[1] + fRec87[1];
			fRec87[0] = fRec87[1] + fSlow398 * (fTemp7 * fSlow397 - (fRec86[1] + fRec87[1] * fSlow393));
			fRec88[0] = fRec88[1] + fRec89[1];
			fRec89[0] = fRec89[1] + fSlow411 * (fTemp7 * fSlow410 - (fRec88[1] + fRec89[1] * fSlow406));
			fRec90[0] = fRec90[1] + fRec91[1];
			fRec91[0] = fRec91[1] + fSlow424 * (fTemp7 * fSlow423 - (fRec90[1] + fRec91[1] * fSlow419));
			fRec92[0] = fRec92[1] + fRec93[1];
			fRec93[0] = fRec93[1] + fSlow437 * (fTemp7 * fSlow436 - (fRec92[1] + fRec93[1] * fSlow432));
			fRec94[0] = fRec94[1] + fRec95[1];
			fRec95[0] = fRec95[1] + fSlow450 * (fTemp7 * fSlow449 - (fRec94[1] + fRec95[1] * fSlow445));
			fRec96[0] = fRec96[1] + fRec97[1];
			fRec97[0] = fRec97[1] + fSlow463 * (fTemp7 * fSlow462 - (fRec96[1] + fRec97[1] * fSlow458));
			fRec98[0] = fRec98[1] + fRec99[1];
			fRec99[0] = fRec99[1] + fSlow476 * (fTemp7 * fSlow475 - (fRec98[1] + fRec99[1] * fSlow471));
			fRec100[0] = fRec100[1] + fRec101[1];
			fRec101[0] = fRec101[1] + fSlow489 * (fTemp7 * fSlow488 - (fRec100[1] + fRec101[1] * fSlow484));
			fRec102[0] = fRec102[1] + fRec103[1];
			fRec103[0] = fRec103[1] + fSlow502 * (fTemp7 * fSlow501 - (fRec102[1] + fRec103[1] * fSlow497));
			fRec104[0] = fRec104[1] + fRec105[1];
			fRec105[0] = fRec105[1] + fSlow515 * (fTemp7 * fSlow514 - (fRec104[1] + fRec105[1] * fSlow510));
			fRec106[0] = fRec106[1] + fRec107[1];
			fRec107[0] = fRec107[1] + fSlow528 * (fTemp7 * fSlow527 - (fRec106[1] + fRec107[1] * fSlow523));
			fRec108[0] = fRec108[1] + fRec109[1];
			fRec109[0] = fRec109[1] + fSlow541 * (fTemp7 * fSlow540 - (fRec108[1] + fRec109[1] * fSlow536));
			fRec110[0] = fRec110[1] + fRec111[1];
			fRec111[0] = fRec111[1] + fSlow554 * (fTemp7 * fSlow553 - (fRec110[1] + fRec111[1] * fSlow549));
			fRec112[0] = fRec112[1] + fRec113[1];
			fRec113[0] = fRec113[1] + fSlow567 * (fTemp7 * fSlow566 - (fRec112[1] + fRec113[1] * fSlow562));
			fRec114[0] = fRec114[1] + fRec115[1];
			fRec115[0] = fRec115[1] + fSlow580 * (fTemp7 * fSlow579 - (fRec114[1] + fRec115[1] * fSlow575));
			fRec116[0] = fRec116[1] + fRec117[1];
			fRec117[0] = fRec117[1] + fSlow593 * (fSlow592 * fTemp7 - (fRec116[1] + fRec117[1] * fSlow588));
			float fTemp8 = 0.025f * (fRec117[0] + fRec115[0] + fRec113[0] + fRec111[0] + fRec109[0] + fRec107[0] + fRec105[0] + fRec103[0] + fRec101[0] + fRec99[0] + fRec97[0] + fRec95[0] + fRec93[0] + fRec91[0] + fRec89[0] + fRec87[0] + fRec85[0] + fRec83[0] + fRec81[0] + fRec79[0] + fRec77[0] + fRec75[0] + fRec73[0] + fRec71[0] + fRec69[0] + fRec67[0] + fRec65[0] + fRec63[0] + fRec61[0] + fRec59[0] + fRec57[0] + fRec55[0] + fRec53[0] + fRec51[0] + fRec49[0] + fRec47[0] + fRec45[0] + fRec43[0] + fRec41[0] + fRec19[0]);
			float fRec16 = fTemp8;
			float fRec17 = fTemp8;
			iRec10[0] = iRec15;
			int iRec11 = iRec10[1];
			float fRec12 = fRec16;
			float fRec13 = fRec17;
			iRec6[0] = iRec11;
			float fRec7 = fRec20;
			float fRec8 = fRec12;
			float fRec9 = fRec13;
			fRec2[IOTA0 & 2047] = fRec7;
			float fRec3 = fRec23;
			float fRec4 = fRec8;
			float fRec5 = fRec9;
			fRec0[0] = fRec3;
			float fRec1 = fRec5;
			output0[i0] = FAUSTFLOAT(0.75f * fRec1);
			iRec14[1] = iRec14[0];
			fRec18[1] = fRec18[0];
			IOTA0 = IOTA0 + 1;
			fRec28[2] = fRec28[1];
			fRec28[1] = fRec28[0];
			fRec31[1] = fRec31[0];
			fVec0[1] = fVec0[0];
			iRec32[1] = iRec32[0];
			iRec36[1] = iRec36[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec37[j0] = fRec37[j0 - 1];
			}
			fVec1[1] = fVec1[0];
			fVec2[2] = fVec2[1];
			fVec2[1] = fVec2[0];
			fRec39[1] = fRec39[0];
			fRec25[1] = fRec25[0];
			fRec24[1] = fRec24[0];
			for (int j1 = 3; j1 > 0; j1 = j1 - 1) {
				fRec21[j1] = fRec21[j1 - 1];
			}
			fRec19[1] = fRec19[0];
			fRec40[1] = fRec40[0];
			fRec41[1] = fRec41[0];
			fRec42[1] = fRec42[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
			fRec46[1] = fRec46[0];
			fRec47[1] = fRec47[0];
			fRec48[1] = fRec48[0];
			fRec49[1] = fRec49[0];
			fRec50[1] = fRec50[0];
			fRec51[1] = fRec51[0];
			fRec52[1] = fRec52[0];
			fRec53[1] = fRec53[0];
			fRec54[1] = fRec54[0];
			fRec55[1] = fRec55[0];
			fRec56[1] = fRec56[0];
			fRec57[1] = fRec57[0];
			fRec58[1] = fRec58[0];
			fRec59[1] = fRec59[0];
			fRec60[1] = fRec60[0];
			fRec61[1] = fRec61[0];
			fRec62[1] = fRec62[0];
			fRec63[1] = fRec63[0];
			fRec64[1] = fRec64[0];
			fRec65[1] = fRec65[0];
			fRec66[1] = fRec66[0];
			fRec67[1] = fRec67[0];
			fRec68[1] = fRec68[0];
			fRec69[1] = fRec69[0];
			fRec70[1] = fRec70[0];
			fRec71[1] = fRec71[0];
			fRec72[1] = fRec72[0];
			fRec73[1] = fRec73[0];
			fRec74[1] = fRec74[0];
			fRec75[1] = fRec75[0];
			fRec76[1] = fRec76[0];
			fRec77[1] = fRec77[0];
			fRec78[1] = fRec78[0];
			fRec79[1] = fRec79[0];
			fRec80[1] = fRec80[0];
			fRec81[1] = fRec81[0];
			fRec82[1] = fRec82[0];
			fRec83[1] = fRec83[0];
			fRec84[1] = fRec84[0];
			fRec85[1] = fRec85[0];
			fRec86[1] = fRec86[0];
			fRec87[1] = fRec87[0];
			fRec88[1] = fRec88[0];
			fRec89[1] = fRec89[0];
			fRec90[1] = fRec90[0];
			fRec91[1] = fRec91[0];
			fRec92[1] = fRec92[0];
			fRec93[1] = fRec93[0];
			fRec94[1] = fRec94[0];
			fRec95[1] = fRec95[0];
			fRec96[1] = fRec96[0];
			fRec97[1] = fRec97[0];
			fRec98[1] = fRec98[0];
			fRec99[1] = fRec99[0];
			fRec100[1] = fRec100[0];
			fRec101[1] = fRec101[0];
			fRec102[1] = fRec102[0];
			fRec103[1] = fRec103[0];
			fRec104[1] = fRec104[0];
			fRec105[1] = fRec105[0];
			fRec106[1] = fRec106[0];
			fRec107[1] = fRec107[0];
			fRec108[1] = fRec108[0];
			fRec109[1] = fRec109[0];
			fRec110[1] = fRec110[0];
			fRec111[1] = fRec111[0];
			fRec112[1] = fRec112[0];
			fRec113[1] = fRec113[0];
			fRec114[1] = fRec114[0];
			fRec115[1] = fRec115[0];
			fRec116[1] = fRec116[0];
			fRec117[1] = fRec117[0];
			iRec10[1] = iRec10[0];
			iRec6[1] = iRec6[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFfi_morph()    { return new Ffi_morph(); }

class Ffi_violin : public dsp {
 private:
	int iRec10[2];
	int fSampleRate;
	float fConst1;
	float fConst2;
	int IOTA0;
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst5;
	float fRec22[2];
	float fRec25[4];
	float fRec26[2048];
	float fVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec27[2];
	float fConst6;
	float fRec28[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fVec2[2048];
	float fRec19[2048];
	float fRec21[2];
	float fRec18[4];
	float fConst7;
	float fRec14[2];
	float fRec15[2];
	int iRec6[2];
	float fRec2[2048];
	float fRec0[2];
 public:
	Ffi_violin() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(1570.7964f / fConst0, 1.5676547f)));
		fConst2 = -0.5f - fConst1;
		fConst3 = 0.00882353f * fConst0 + 4.0f;
		fConst4 = 4.08e+03f / fConst0;
		fConst5 = 0.0014705883f * fConst0;
		fConst6 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst7 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * (fConst1 + 0.5f) + 1.0f));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.7f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.8f);
		fHslider3 = FAUSTFLOAT(0.8f);
		fHslider4 = FAUSTFLOAT(0.5f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec10[l0] = 0;
		}
		IOTA0 = 0;
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec22[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 4; l2 = l2 + 1) {
			fRec25[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2048; l3 = l3 + 1) {
			fRec26[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec0[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec27[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec28[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2048; l8 = l8 + 1) {
			fVec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2048; l9 = l9 + 1) {
			fRec19[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec21[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 4; l11 = l11 + 1) {
			fRec18[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec14[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec15[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec6[l14] = 0;
		}
		for (int l15 = 0; l15 < 2048; l15 = l15 + 1) {
			fRec2[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec0[l16] = 0.0f;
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
	virtual Ffi_violin* clone() {
		return new Ffi_violin();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Pressure", &fHslider4, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Speed", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.2f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0008f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Bow at", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.1f), FAUSTFLOAT(0.95f), FAUSTFLOAT(0.00085f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = 3.4e+02f / float(fHslider0) - fConst4;
		float fSlow1 = float(fHslider1);
		float fSlow2 = fConst5 * (1.0f - fSlow1) * fSlow0;
		float fSlow3 = fSlow2 + -1.499995f;
		int iSlow4 = int(std::min<float>(fConst3, std::max<float>(-4.0f, fSlow3)));
		int iSlow5 = int(std::min<float>(fConst3, float(std::max<int>(0, iSlow4 + 4))));
		int iSlow6 = iSlow5 + 1;
		float fSlow7 = std::floor(fSlow3);
		float fSlow8 = fSlow2 + (-3.0f - fSlow7);
		float fSlow9 = fSlow2 + (-2.0f - fSlow7);
		float fSlow10 = fSlow2 + (-1.0f - fSlow7);
		float fSlow11 = fSlow2 - fSlow7;
		float fSlow12 = fSlow11 * fSlow10;
		float fSlow13 = fSlow12 * fSlow9;
		float fSlow14 = 0.041666668f * fSlow13 * fSlow8;
		int iSlow15 = int(std::min<float>(fConst3, float(std::max<int>(0, iSlow4 + 3))));
		int iSlow16 = iSlow15 + 1;
		float fSlow17 = 0.16666667f * fSlow13;
		int iSlow18 = int(std::min<float>(fConst3, float(std::max<int>(0, iSlow4 + 2))));
		int iSlow19 = iSlow18 + 1;
		float fSlow20 = 0.25f * fSlow12;
		int iSlow21 = int(std::min<float>(fConst3, float(std::max<int>(0, iSlow4 + 1))));
		int iSlow22 = iSlow21 + 1;
		float fSlow23 = 0.16666667f * fSlow11;
		int iSlow24 = int(std::min<float>(fConst3, float(std::max<int>(0, iSlow4))));
		int iSlow25 = iSlow24 + 1;
		float fSlow26 = 0.041666668f * fSlow10;
		float fSlow27 = fSlow2 + (-4.0f - fSlow7);
		float fSlow28 = fConst5 * fSlow1 * fSlow0;
		float fSlow29 = fSlow28 + -1.499995f;
		int iSlow30 = int(std::min<float>(fConst3, std::max<float>(-4.0f, fSlow29)));
		int iSlow31 = int(std::min<float>(fConst3, float(std::max<int>(0, iSlow30 + 4))));
		int iSlow32 = iSlow31 + 2;
		float fSlow33 = std::floor(fSlow29);
		float fSlow34 = fSlow28 + (-3.0f - fSlow33);
		float fSlow35 = fSlow28 + (-2.0f - fSlow33);
		float fSlow36 = fSlow28 + (-1.0f - fSlow33);
		float fSlow37 = fSlow28 - fSlow33;
		float fSlow38 = fSlow37 * fSlow36;
		float fSlow39 = fSlow38 * fSlow35;
		float fSlow40 = 0.041666668f * fSlow39 * fSlow34;
		int iSlow41 = int(std::min<float>(fConst3, float(std::max<int>(0, iSlow30 + 3))));
		int iSlow42 = iSlow41 + 2;
		float fSlow43 = 0.16666667f * fSlow39;
		int iSlow44 = int(std::min<float>(fConst3, float(std::max<int>(0, iSlow30 + 2))));
		int iSlow45 = iSlow44 + 2;
		float fSlow46 = 0.25f * fSlow38;
		int iSlow47 = int(std::min<float>(fConst3, float(std::max<int>(0, iSlow30 + 1))));
		int iSlow48 = iSlow47 + 2;
		float fSlow49 = 0.16666667f * fSlow37;
		int iSlow50 = int(std::min<float>(fConst3, float(std::max<int>(0, iSlow30))));
		int iSlow51 = iSlow50 + 2;
		float fSlow52 = 0.041666668f * fSlow36;
		float fSlow53 = fSlow28 + (-4.0f - fSlow33);
		float fSlow54 = float(fButton0);
		int iSlow55 = fSlow54 == 0.0f;
		float fSlow56 = float(fSlow54 > 0.0f);
		float fSlow57 = float(fHslider3) * float(fHslider2);
		float fSlow58 = 5.0f - 4.0f * float(fHslider4);
		int iSlow59 = iSlow31 + 1;
		int iSlow60 = iSlow41 + 1;
		int iSlow61 = iSlow44 + 1;
		int iSlow62 = iSlow47 + 1;
		int iSlow63 = iSlow50 + 1;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iRec10[0] = 0;
			int iRec11 = iRec10[1];
			float fRec17 = float(iRec6[1]) - 0.98926467f * (0.6f * fRec18[2] + 0.2f * (fRec18[1] + fRec18[3]));
			fRec22[0] = fSlow27 * (fSlow8 * (fSlow9 * (fSlow26 * fRec2[(IOTA0 - iSlow25) & 2047] - fSlow23 * fRec2[(IOTA0 - iSlow22) & 2047]) + fSlow20 * fRec2[(IOTA0 - iSlow19) & 2047]) - fSlow17 * fRec2[(IOTA0 - iSlow16) & 2047]) + fSlow14 * fRec2[(IOTA0 - iSlow6) & 2047];
			fRec25[0] = fRec0[1];
			fRec26[IOTA0 & 2047] = -(0.99880147f * (0.8f * fRec25[2] + 0.1f * (fRec25[1] + fRec25[3])));
			fVec0[0] = fSlow53 * (fSlow34 * (fSlow35 * (fSlow52 * fRec26[(IOTA0 - iSlow51) & 2047] - fSlow49 * fRec26[(IOTA0 - iSlow48) & 2047]) + fSlow46 * fRec26[(IOTA0 - iSlow45) & 2047]) - fSlow43 * fRec26[(IOTA0 - iSlow42) & 2047]) + fSlow40 * fRec26[(IOTA0 - iSlow32) & 2047];
			fVec1[0] = fSlow54;
			iRec27[0] = iSlow55 * (iRec27[1] + 1);
			fRec28[0] = fSlow56 + fRec28[1] * float(fVec1[1] >= fSlow54);
			float fTemp0 = fSlow57 * std::max<float>(0.0f, std::min<float>(fConst6 * fRec28[0], 1.0f) * (1.0f - fConst6 * float(iRec27[0]))) - (fRec22[1] + fVec0[1]);
			float fTemp1 = fTemp0 * std::min<float>(1.0f, std::pow(std::fabs(fSlow58 * fTemp0) + 0.75f, -4.0f));
			float fRec23 = fRec22[1] + fTemp1;
			float fTemp2 = fVec0[1] + fTemp1;
			fVec2[IOTA0 & 2047] = fTemp2;
			float fRec24 = fSlow27 * (fSlow8 * (fSlow9 * (fSlow26 * fVec2[(IOTA0 - iSlow24) & 2047] - fSlow23 * fVec2[(IOTA0 - iSlow21) & 2047]) + fSlow20 * fVec2[(IOTA0 - iSlow18) & 2047]) - fSlow17 * fVec2[(IOTA0 - iSlow15) & 2047]) + fSlow14 * fVec2[(IOTA0 - iSlow5) & 2047];
			fRec19[IOTA0 & 2047] = fRec23;
			float fRec20 = fSlow53 * (fSlow34 * (fSlow35 * (fSlow52 * fRec19[(IOTA0 - iSlow63) & 2047] - fSlow49 * fRec19[(IOTA0 - iSlow62) & 2047]) + fSlow46 * fRec19[(IOTA0 - iSlow61) & 2047]) - fSlow43 * fRec19[(IOTA0 - iSlow60) & 2047]) + fSlow40 * fRec19[(IOTA0 - iSlow59) & 2047];
			fRec21[0] = fRec24;
			fRec18[0] = fRec21[1];
			float fTemp3 = fRec14[1] + fConst7 * (fRec18[1] + fConst2 * fRec14[1] - fRec15[1]);
			fRec14[0] = 2.0f * fTemp3 - fRec14[1];
			fRec15[0] = 2.0f * (fRec15[1] + fConst1 * fTemp3) - fRec15[1];
			float fRec16 = fTemp3;
			float fRec12 = fRec16;
			float fRec13 = fRec16;
			iRec6[0] = iRec11;
			float fRec7 = fRec17;
			float fRec8 = fRec12;
			float fRec9 = fRec13;
			fRec2[IOTA0 & 2047] = fRec7;
			float fRec3 = fRec20;
			float fRec4 = fRec8;
			float fRec5 = fRec9;
			fRec0[0] = fRec3;
			float fRec1 = fRec5;
			output0[i0] = FAUSTFLOAT(0.8f * fRec1);
			iRec10[1] = iRec10[0];
			IOTA0 = IOTA0 + 1;
			fRec22[1] = fRec22[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec25[j0] = fRec25[j0 - 1];
			}
			fVec0[1] = fVec0[0];
			fVec1[1] = fVec1[0];
			iRec27[1] = iRec27[0];
			fRec28[1] = fRec28[0];
			fRec21[1] = fRec21[0];
			for (int j1 = 3; j1 > 0; j1 = j1 - 1) {
				fRec18[j1] = fRec18[j1 - 1];
			}
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			iRec6[1] = iRec6[0];
			fRec0[1] = fRec0[0];
		}
	}
};
dsp* makeFfi_violin()    { return new Ffi_violin(); }

class Ffi_nlfmSIG0 {
  private:
	int iVec5[2];
	int iRec5[2];
  public:
	int getNumInputsFfi_nlfmSIG0() {
		return 0;
	}
	int getNumOutputsFfi_nlfmSIG0() {
		return 1;
	}
	void instanceInitFfi_nlfmSIG0(int sample_rate) {
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iVec5[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec5[l10] = 0;
		}
	}
	void fillFfi_nlfmSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec5[0] = 1;
			iRec5[0] = (iVec5[1] + iRec5[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec5[1] = iVec5[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Ffi_nlfmSIG0* newFfi_nlfmSIG0() { return (Ffi_nlfmSIG0*)new Ffi_nlfmSIG0(); }
static void deleteFfi_nlfmSIG0(Ffi_nlfmSIG0* dsp) { delete dsp; }
static float ftbl0Ffi_nlfmSIG0[65536];
static float Ffi_nlfm_faustpower2_f(float value) {
	return value * value;
}
class Ffi_nlfm : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	int iVec1[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec0[2];
	int iRec2[2];
	FAUSTFLOAT fEntry0;
	float fConst2;
	FAUSTFLOAT fButton0;
	float fVec2[2];
	float fRec3[2];
	FAUSTFLOAT fEntry1;
	float fVec3[2];
	FAUSTFLOAT fHslider1;
	float fRec4[2];
	int IOTA0;
	float fVec4[8192];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fVec6[2];
	float fRec8[2];
	FAUSTFLOAT fEntry2;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider4;
	float fVec7[2];
	float fRec9[2];
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
	float fRec15[2];
	float fRec14[2];
	float fRec13[2];
	float fRec12[2];
	float fRec11[2];
	float fRec10[2];
	float fVec8[2];
	float fRec21[2];
	float fRec20[2];
	float fRec19[2];
	float fRec18[2];
	float fRec17[2];
	float fRec16[2];
	float fVec9[8192];
	float fRec1[8192];
	FAUSTFLOAT fHslider7;
	FAUSTFLOAT fHslider8;
	float fConst3;
	float fConst5;
	float fConst6;
	float fRec32[2];
	FAUSTFLOAT fHslider9;
	float fConst9;
	float fConst10;
	float fVec10[2];
	float fConst11;
	float fRec34[2];
	float fVec11[65536];
	int iConst13;
	float fVec12[8192];
	int iConst14;
	float fRec30[2];
	float fRec37[2];
	float fConst17;
	float fConst18;
	float fVec13[2];
	float fRec39[2];
	float fVec14[32768];
	int iConst20;
	float fVec15[4096];
	int iConst21;
	float fRec35[2];
	float fRec42[2];
	float fConst24;
	float fConst25;
	float fVec16[2];
	float fRec44[2];
	float fVec17[32768];
	int iConst27;
	float fVec18[8192];
	int iConst28;
	float fRec40[2];
	float fRec47[2];
	float fConst31;
	float fConst32;
	float fVec19[2];
	float fRec49[2];
	float fVec20[32768];
	int iConst34;
	float fVec21[4096];
	int iConst35;
	float fRec45[2];
	float fRec52[2];
	float fConst38;
	float fConst39;
	float fVec22[2];
	float fRec54[2];
	float fVec23[65536];
	int iConst41;
	float fVec24[8192];
	int iConst42;
	float fRec50[2];
	float fRec57[2];
	float fConst45;
	float fConst46;
	float fVec25[2];
	float fRec59[2];
	float fVec26[65536];
	int iConst48;
	float fVec27[8192];
	int iConst49;
	float fRec55[2];
	float fRec62[2];
	float fConst52;
	float fConst53;
	float fVec28[2];
	float fRec64[2];
	float fVec29[65536];
	int iConst55;
	float fVec30[8192];
	int iConst56;
	float fRec60[2];
	float fRec67[2];
	float fConst59;
	float fConst60;
	float fVec31[2];
	float fRec69[2];
	float fVec32[65536];
	int iConst62;
	float fVec33[4096];
	int iConst63;
	float fRec65[2];
	float fRec22[2];
	float fRec23[2];
	float fRec24[2];
	float fRec25[2];
	float fRec26[2];
	float fRec27[2];
	float fRec28[2];
	float fRec29[2];
 public:
	Ffi_nlfm() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffi_nlfmSIG0* sig0 = newFfi_nlfmSIG0();
		sig0->instanceInitFfi_nlfmSIG0(sample_rate);
		sig0->fillFfi_nlfmSIG0(65536, ftbl0Ffi_nlfmSIG0);
		deleteFfi_nlfmSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f - 44.1f / fConst0;
		fConst2 = 1.0f / fConst0;
		fConst3 = 0.5f * fConst0;
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst5 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 + 1.0f));
		fConst6 = 2.0f * fConst5;
		float fConst7 = std::floor(0.174713f * fConst0 + 0.5f);
		float fConst8 = fConst7 / fConst0;
		fConst9 = 3.4538777f * fConst8;
		fConst10 = 2.3025851f * fConst8;
		fConst11 = ((6e+03f > (0.49f * fConst0)) ? -1.0f : std::cos(37699.113f / fConst0));
		float fConst12 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst13 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst7 + (-1.0f - fConst12))));
		iConst14 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst12 + -1.0f)));
		float fConst15 = std::floor(0.153129f * fConst0 + 0.5f);
		float fConst16 = fConst15 / fConst0;
		fConst17 = 3.4538777f * fConst16;
		fConst18 = 2.3025851f * fConst16;
		float fConst19 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst20 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst15 + (-1.0f - fConst19))));
		iConst21 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst19 + -1.0f)));
		float fConst22 = std::floor(0.127837f * fConst0 + 0.5f);
		float fConst23 = fConst22 / fConst0;
		fConst24 = 3.4538777f * fConst23;
		fConst25 = 2.3025851f * fConst23;
		float fConst26 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst27 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst22 + (-1.0f - fConst26))));
		iConst28 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst26 + -1.0f)));
		float fConst29 = std::floor(0.125f * fConst0 + 0.5f);
		float fConst30 = fConst29 / fConst0;
		fConst31 = 3.4538777f * fConst30;
		fConst32 = 2.3025851f * fConst30;
		float fConst33 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst34 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst29 + (-1.0f - fConst33))));
		iConst35 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst33 + -1.0f)));
		float fConst36 = std::floor(0.210389f * fConst0 + 0.5f);
		float fConst37 = fConst36 / fConst0;
		fConst38 = 3.4538777f * fConst37;
		fConst39 = 2.3025851f * fConst37;
		float fConst40 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst41 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst36 + (-1.0f - fConst40))));
		iConst42 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst40 + -1.0f)));
		float fConst43 = std::floor(0.192303f * fConst0 + 0.5f);
		float fConst44 = fConst43 / fConst0;
		fConst45 = 3.4538777f * fConst44;
		fConst46 = 2.3025851f * fConst44;
		float fConst47 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst48 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst43 + (-1.0f - fConst47))));
		iConst49 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst47 + -1.0f)));
		float fConst50 = std::floor(0.256891f * fConst0 + 0.5f);
		float fConst51 = fConst50 / fConst0;
		fConst52 = 3.4538777f * fConst51;
		fConst53 = 2.3025851f * fConst51;
		float fConst54 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst55 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst50 + (-1.0f - fConst54))));
		iConst56 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst54 + -1.0f)));
		float fConst57 = std::floor(0.219991f * fConst0 + 0.5f);
		float fConst58 = fConst57 / fConst0;
		fConst59 = 3.4538777f * fConst58;
		fConst60 = 2.3025851f * fConst58;
		float fConst61 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst62 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst57 + (-1.0f - fConst61))));
		iConst63 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst61 + -1.0f)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.137f);
		fEntry0 = FAUSTFLOAT(4.4e+02f);
		fButton0 = FAUSTFLOAT(0.0f);
		fEntry1 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.13f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fEntry2 = FAUSTFLOAT(0.0f);
		fHslider4 = FAUSTFLOAT(0.0f);
		fHslider5 = FAUSTFLOAT(0.5f);
		fHslider6 = FAUSTFLOAT(4.0f);
		fHslider7 = FAUSTFLOAT(0.6f);
		fHslider8 = FAUSTFLOAT(0.5f);
		fHslider9 = FAUSTFLOAT(0.72f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec2[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
		}
		IOTA0 = 0;
		for (int l8 = 0; l8 < 8192; l8 = l8 + 1) {
			fVec4[l8] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec6[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec8[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec6[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec7[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fVec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec9[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec15[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec14[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec13[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec12[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec11[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec10[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fVec8[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec21[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec20[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec19[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec18[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec17[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec16[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 8192; l30 = l30 + 1) {
			fVec9[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 8192; l31 = l31 + 1) {
			fRec1[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec32[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fVec10[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec34[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 65536; l35 = l35 + 1) {
			fVec11[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 8192; l36 = l36 + 1) {
			fVec12[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec30[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec37[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fVec13[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec39[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 32768; l41 = l41 + 1) {
			fVec14[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 4096; l42 = l42 + 1) {
			fVec15[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec35[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec42[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fVec16[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec44[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 32768; l47 = l47 + 1) {
			fVec17[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 8192; l48 = l48 + 1) {
			fVec18[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec40[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec47[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fVec19[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec49[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 32768; l53 = l53 + 1) {
			fVec20[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 4096; l54 = l54 + 1) {
			fVec21[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec45[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec52[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fVec22[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec54[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 65536; l59 = l59 + 1) {
			fVec23[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 8192; l60 = l60 + 1) {
			fVec24[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec50[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec57[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fVec25[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec59[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 65536; l65 = l65 + 1) {
			fVec26[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 8192; l66 = l66 + 1) {
			fVec27[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec55[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec62[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fVec28[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec64[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 65536; l71 = l71 + 1) {
			fVec29[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 8192; l72 = l72 + 1) {
			fVec30[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fRec60[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec67[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fVec31[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec69[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 65536; l77 = l77 + 1) {
			fVec32[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 4096; l78 = l78 + 1) {
			fVec33[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec65[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec22[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec23[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec24[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec25[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec26[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fRec27[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec28[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec29[l87] = 0.0f;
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
	virtual Ffi_nlfm* clone() {
		return new Ffi_nlfm();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("NLFeks");
		ui_interface->openVerticalBox("Nonlinear Filter");
		ui_interface->addNumEntry("typeMod", &fEntry2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
		ui_interface->addHorizontalSlider("Nonlinearity", &fHslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->openVerticalBox("Reverb");
		ui_interface->addHorizontalSlider("reverbGain", &fHslider0, FAUSTFLOAT(0.137f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("roomSize", &fHslider9, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Spat");
		ui_interface->addHorizontalSlider("pan angle", &fHslider7, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("spatial width", &fHslider8, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->declare(&fHslider5, "midi", "ctrl 0x74");
		ui_interface->addHorizontalSlider("brightness", &fHslider5, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("decaytime_T60", &fHslider6, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("freq", &fEntry0, FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(7.04e+03f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("freqMod", &fHslider3, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.1f));
		ui_interface->addNumEntry("gain", &fEntry1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.01f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->addHorizontalSlider("pick_angle", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider2, "midi", "ctrl 0x81");
		ui_interface->addHorizontalSlider("pick_position", &fHslider2, FAUSTFLOAT(0.13f), FAUSTFLOAT(0.02f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fEntry0);
		float fSlow2 = fConst2 * fSlow1;
		float fSlow3 = float(fButton0);
		float fSlow4 = 4.656613e-10f * float(fEntry1);
		float fSlow5 = 0.9f * float(fHslider1);
		int iSlow6 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst0 * (float(fHslider2) / fSlow1))));
		float fSlow7 = float(fHslider3);
		float fSlow8 = float(fEntry2);
		float fSlow9 = float(fSlow8 != 4.0f);
		float fSlow10 = fSlow1 * float(fSlow8 == 4.0f);
		float fSlow11 = float(fHslider4);
		float fSlow12 = float(fHslider5);
		float fSlow13 = 0.25f * (1.0f - fSlow12);
		float fSlow14 = 0.5f * (fSlow12 + 1.0f);
		float fSlow15 = std::pow(0.001f, 1.0f / (fSlow1 * float(fHslider6)));
		float fSlow16 = float(fSlow8 >= 3.0f);
		float fSlow17 = 3.1415927f * Ffi_nlfm_faustpower2_f(fSlow15) * float(fSlow8 == 2.0f);
		float fSlow18 = 1.5707964f * float(fSlow8 == 1.0f);
		float fSlow19 = 3.1415927f * fSlow15 * float(fSlow8 == 0.0f);
		float fSlow20 = float(fSlow8 < 3.0f);
		float fSlow21 = fConst0 / fSlow1;
		float fSlow22 = fSlow21 + -3.499995f;
		int iSlow23 = int(std::min<float>(4.1e+03f, std::max<float>(-4.0f, fSlow22)));
		int iSlow24 = std::min<int>(4100, std::max<int>(0, iSlow23 + 4));
		float fSlow25 = std::floor(fSlow22);
		float fSlow26 = fSlow21 + (-5.0f - fSlow25);
		float fSlow27 = fSlow21 + (-4.0f - fSlow25);
		float fSlow28 = fSlow21 + (-3.0f - fSlow25);
		float fSlow29 = fSlow21 + (-2.0f - fSlow25);
		float fSlow30 = fSlow29 * fSlow28;
		float fSlow31 = fSlow30 * fSlow27;
		float fSlow32 = 0.041666668f * fSlow31 * fSlow26;
		int iSlow33 = std::min<int>(4100, std::max<int>(0, iSlow23 + 3));
		float fSlow34 = 0.16666667f * fSlow31;
		int iSlow35 = std::min<int>(4100, std::max<int>(0, iSlow23 + 2));
		float fSlow36 = 0.25f * fSlow30;
		int iSlow37 = std::min<int>(4100, std::max<int>(0, iSlow23 + 1));
		float fSlow38 = 0.16666667f * fSlow29;
		int iSlow39 = std::min<int>(4100, std::max<int>(0, iSlow23));
		float fSlow40 = 0.041666668f * fSlow28;
		float fSlow41 = fSlow21 + (-6.0f - fSlow25);
		float fSlow42 = float(fHslider7);
		float fSlow43 = 1.0f - fSlow42;
		int iSlow44 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst3 * (float(fHslider8) / fSlow1))));
		float fSlow45 = 0.3f * fSlow42;
		float fSlow46 = float(fHslider9);
		float fSlow47 = std::exp(-(fConst9 / fSlow46));
		float fSlow48 = std::exp(-(fConst10 / fSlow46)) / fSlow47 + -1.0f;
		float fSlow49 = Ffi_nlfm_faustpower2_f(fSlow47);
		float fSlow50 = 1.0f - fSlow49 * fConst11;
		float fSlow51 = 1.0f - fSlow49;
		float fSlow52 = 1.0f / fSlow51 * fSlow50 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_nlfm_faustpower2_f(fSlow51) * Ffi_nlfm_faustpower2_f(fSlow50) + -1.0f));
		float fSlow53 = 0.3f * fSlow43;
		float fSlow54 = std::exp(-(fConst17 / fSlow46));
		float fSlow55 = std::exp(-(fConst18 / fSlow46)) / fSlow54 + -1.0f;
		float fSlow56 = Ffi_nlfm_faustpower2_f(fSlow54);
		float fSlow57 = 1.0f - fSlow56 * fConst11;
		float fSlow58 = 1.0f - fSlow56;
		float fSlow59 = 1.0f / fSlow58 * fSlow57 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_nlfm_faustpower2_f(fSlow58) * Ffi_nlfm_faustpower2_f(fSlow57) + -1.0f));
		float fSlow60 = std::exp(-(fConst24 / fSlow46));
		float fSlow61 = std::exp(-(fConst25 / fSlow46)) / fSlow60 + -1.0f;
		float fSlow62 = Ffi_nlfm_faustpower2_f(fSlow60);
		float fSlow63 = 1.0f - fSlow62 * fConst11;
		float fSlow64 = 1.0f - fSlow62;
		float fSlow65 = 1.0f / fSlow64 * fSlow63 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_nlfm_faustpower2_f(fSlow64) * Ffi_nlfm_faustpower2_f(fSlow63) + -1.0f));
		float fSlow66 = std::exp(-(fConst31 / fSlow46));
		float fSlow67 = std::exp(-(fConst32 / fSlow46)) / fSlow66 + -1.0f;
		float fSlow68 = Ffi_nlfm_faustpower2_f(fSlow66);
		float fSlow69 = 1.0f - fSlow68 * fConst11;
		float fSlow70 = 1.0f - fSlow68;
		float fSlow71 = 1.0f / fSlow70 * fSlow69 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_nlfm_faustpower2_f(fSlow70) * Ffi_nlfm_faustpower2_f(fSlow69) + -1.0f));
		float fSlow72 = std::exp(-(fConst38 / fSlow46));
		float fSlow73 = std::exp(-(fConst39 / fSlow46)) / fSlow72 + -1.0f;
		float fSlow74 = Ffi_nlfm_faustpower2_f(fSlow72);
		float fSlow75 = 1.0f - fSlow74 * fConst11;
		float fSlow76 = 1.0f - fSlow74;
		float fSlow77 = 1.0f / fSlow76 * fSlow75 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_nlfm_faustpower2_f(fSlow76) * Ffi_nlfm_faustpower2_f(fSlow75) + -1.0f));
		float fSlow78 = std::exp(-(fConst45 / fSlow46));
		float fSlow79 = std::exp(-(fConst46 / fSlow46)) / fSlow78 + -1.0f;
		float fSlow80 = Ffi_nlfm_faustpower2_f(fSlow78);
		float fSlow81 = 1.0f - fSlow80 * fConst11;
		float fSlow82 = 1.0f - fSlow80;
		float fSlow83 = 1.0f / fSlow82 * fSlow81 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_nlfm_faustpower2_f(fSlow82) * Ffi_nlfm_faustpower2_f(fSlow81) + -1.0f));
		float fSlow84 = std::exp(-(fConst52 / fSlow46));
		float fSlow85 = std::exp(-(fConst53 / fSlow46)) / fSlow84 + -1.0f;
		float fSlow86 = Ffi_nlfm_faustpower2_f(fSlow84);
		float fSlow87 = 1.0f - fSlow86 * fConst11;
		float fSlow88 = 1.0f - fSlow86;
		float fSlow89 = 1.0f / fSlow88 * fSlow87 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_nlfm_faustpower2_f(fSlow88) * Ffi_nlfm_faustpower2_f(fSlow87) + -1.0f));
		float fSlow90 = std::exp(-(fConst59 / fSlow46));
		float fSlow91 = std::exp(-(fConst60 / fSlow46)) / fSlow90 + -1.0f;
		float fSlow92 = Ffi_nlfm_faustpower2_f(fSlow90);
		float fSlow93 = 1.0f - fSlow92 * fConst11;
		float fSlow94 = 1.0f - fSlow92;
		float fSlow95 = 1.0f / fSlow94 * fSlow93 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_nlfm_faustpower2_f(fSlow94) * Ffi_nlfm_faustpower2_f(fSlow93) + -1.0f));
		float fSlow96 = 0.525f / std::sqrt(2.0f * fSlow46);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iVec1[0] = 1;
			fRec0[0] = fConst1 * (fRec0[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0));
			float fTemp0 = 1.0f - fRec0[0] - fSlow0;
			iRec2[0] = 1103515245 * iRec2[1] + 12345;
			fVec2[0] = fSlow3;
			fRec3[0] = fRec3[1] + float((fSlow3 - fVec2[1]) > 0.0f) - fSlow2 * float(fRec3[1] > 0.0f);
			float fTemp1 = fSlow4 * float(fRec3[0] > 0.0f) * float(iRec2[0]);
			fVec3[0] = fTemp1;
			fRec4[0] = fSlow5 * (fRec4[1] + std::min<float>(3.4028235e+38f, fVec3[1] - fTemp1));
			fVec4[IOTA0 & 8191] = fRec4[0] + fTemp1;
			int iTemp2 = 1 - iVec1[1];
			fVec6[0] = fSlow7;
			fRec8[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec6[1] - fSlow7) + fRec8[1]);
			float fTemp3 = fConst2 * (fSlow10 + fSlow9 * (fSlow7 + fRec8[0]));
			float fTemp4 = 1.0737418e+09f * (fTemp3 - std::rint(fTemp3));
			float fTemp5 = std::floor(fTemp4);
			int iTemp6 = iRec7[1] + int(16777216.0f * (fTemp4 - fTemp5));
			iRec6[0] = ((iTemp2) ? 0 : (iRec6[1] + int(fTemp5) + (iTemp6 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp2) ? 0 : iTemp6 & 16777215);
			fVec7[0] = fSlow11;
			fRec9[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec7[1] - fSlow11) + fRec9[1]);
			float fTemp7 = fSlow11 + fRec9[0];
			float fTemp8 = 3.1415927f * fTemp7 * ftbl0Ffi_nlfmSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))];
			float fTemp9 = std::cos(fTemp8);
			float fTemp10 = std::sin(fTemp8);
			float fTemp11 = fSlow14 * fRec1[(IOTA0 - 2) & 8191] + fSlow13 * (fRec1[(IOTA0 - 1) & 8191] + fRec1[(IOTA0 - 3) & 8191]);
			float fTemp12 = fSlow15 * fTemp11 * fTemp9 - fTemp10 * fRec10[1];
			float fTemp13 = fTemp9 * fTemp12 - fTemp10 * fRec11[1];
			float fTemp14 = fTemp9 * fTemp13 - fTemp10 * fRec12[1];
			float fTemp15 = fTemp9 * fTemp14 - fTemp10 * fRec13[1];
			float fTemp16 = fTemp9 * fTemp15 - fTemp10 * fRec14[1];
			fRec15[0] = fTemp9 * fTemp16 - fTemp10 * fRec15[1];
			fRec14[0] = fTemp10 * fTemp16 + fTemp9 * fRec15[1];
			fRec13[0] = fTemp10 * fTemp15 + fTemp9 * fRec14[1];
			fRec12[0] = fTemp10 * fTemp14 + fTemp9 * fRec13[1];
			fRec11[0] = fTemp10 * fTemp13 + fTemp9 * fRec12[1];
			fRec10[0] = fTemp10 * fTemp12 + fTemp9 * fRec11[1];
			float fTemp17 = fSlow15 * fTemp11;
			fVec8[0] = fTemp17;
			float fTemp18 = fTemp7 * (fSlow19 * fTemp11 + fSlow18 * (fTemp17 + fVec8[1]) + fSlow17 * Ffi_nlfm_faustpower2_f(fTemp11));
			float fTemp19 = std::cos(fTemp18);
			float fTemp20 = std::sin(fTemp18);
			float fTemp21 = fSlow15 * fTemp11 * fTemp19 - fTemp20 * fRec16[1];
			float fTemp22 = fTemp19 * fTemp21 - fTemp20 * fRec17[1];
			float fTemp23 = fTemp19 * fTemp22 - fTemp20 * fRec18[1];
			float fTemp24 = fTemp19 * fTemp23 - fTemp20 * fRec19[1];
			float fTemp25 = fTemp19 * fTemp24 - fTemp20 * fRec20[1];
			fRec21[0] = fTemp19 * fTemp25 - fTemp20 * fRec21[1];
			fRec20[0] = fTemp20 * fTemp25 + fTemp19 * fRec21[1];
			fRec19[0] = fTemp20 * fTemp24 + fTemp19 * fRec20[1];
			fRec18[0] = fTemp20 * fTemp23 + fTemp19 * fRec19[1];
			fRec17[0] = fTemp20 * fTemp22 + fTemp19 * fRec18[1];
			fRec16[0] = fTemp20 * fTemp21 + fTemp19 * fRec17[1];
			float fTemp26 = fTemp1 + fSlow20 * (fTemp7 * (fSlow15 * fTemp11 * fTemp20 + fRec16[1] * fTemp19) + fSlow15 * fTemp11 * (1.0f - fRec9[0] - fSlow11)) + fRec4[0] + fSlow16 * (fSlow15 * fTemp11 * fTemp10 + fRec10[1] * fTemp9) - fVec4[(IOTA0 - iSlow6) & 8191];
			fVec9[IOTA0 & 8191] = fTemp26;
			fRec1[IOTA0 & 8191] = fSlow41 * (fSlow26 * (fSlow27 * (fSlow40 * fVec9[(IOTA0 - iSlow39) & 8191] - fSlow38 * fVec9[(IOTA0 - iSlow37) & 8191]) + fSlow36 * fVec9[(IOTA0 - iSlow35) & 8191]) - fSlow34 * fVec9[(IOTA0 - iSlow33) & 8191]) + fSlow32 * fVec9[(IOTA0 - iSlow24) & 8191];
			float fTemp27 = fRec1[IOTA0 & 8191];
			float fTemp28 = fRec1[(IOTA0 - iSlow44) & 8191];
			float fTemp29 = fSlow0 + fRec0[0];
			float fTemp30 = fSlow45 * fTemp29 * fTemp28;
			float fTemp31 = fRec26[1] - fRec32[1];
			fRec32[0] = fRec32[1] + fConst6 * fTemp31;
			float fRec33 = fRec32[1] + fConst5 * fTemp31;
			float fTemp32 = fSlow47 * (fRec26[1] + fSlow48 * fRec33);
			fVec10[0] = fTemp32;
			fRec34[0] = fSlow52 * (fRec34[1] + std::min<float>(3.4028235e+38f, fVec10[1] - fTemp32));
			fVec11[IOTA0 & 65535] = 0.35355338f * (fRec34[0] + fTemp32) + 1e-20f;
			float fTemp33 = fVec11[(IOTA0 - iConst13) & 65535] + fTemp30 - 0.6f * fRec30[1];
			fVec12[IOTA0 & 8191] = fTemp33;
			fRec30[0] = fVec12[(IOTA0 - iConst14) & 8191];
			float fRec31 = 0.6f * fTemp33;
			float fTemp34 = fSlow53 * fTemp27 * fTemp29;
			float fTemp35 = fRec22[1] - fRec37[1];
			fRec37[0] = fRec37[1] + fConst6 * fTemp35;
			float fRec38 = fRec37[1] + fConst5 * fTemp35;
			float fTemp36 = fSlow54 * (fRec22[1] + fSlow55 * fRec38);
			fVec13[0] = fTemp36;
			fRec39[0] = fSlow59 * (fRec39[1] + std::min<float>(3.4028235e+38f, fVec13[1] - fTemp36));
			fVec14[IOTA0 & 32767] = 0.35355338f * (fRec39[0] + fTemp36) + 1e-20f;
			float fTemp37 = fVec14[(IOTA0 - iConst20) & 32767] + fTemp34 - 0.6f * fRec35[1];
			fVec15[IOTA0 & 4095] = fTemp37;
			fRec35[0] = fVec15[(IOTA0 - iConst21) & 4095];
			float fRec36 = 0.6f * fTemp37;
			float fTemp38 = fRec36 + fRec31;
			float fTemp39 = fRec24[1] - fRec42[1];
			fRec42[0] = fRec42[1] + fConst6 * fTemp39;
			float fRec43 = fRec42[1] + fConst5 * fTemp39;
			float fTemp40 = fSlow60 * (fRec24[1] + fSlow61 * fRec43);
			fVec16[0] = fTemp40;
			fRec44[0] = fSlow65 * (fRec44[1] + std::min<float>(3.4028235e+38f, fVec16[1] - fTemp40));
			fVec17[IOTA0 & 32767] = 0.35355338f * (fRec44[0] + fTemp40) + 1e-20f;
			float fTemp41 = fVec17[(IOTA0 - iConst27) & 32767] - (fTemp34 + 0.6f * fRec40[1]);
			fVec18[IOTA0 & 8191] = fTemp41;
			fRec40[0] = fVec18[(IOTA0 - iConst28) & 8191];
			float fRec41 = 0.6f * fTemp41;
			float fTemp42 = fRec28[1] - fRec47[1];
			fRec47[0] = fRec47[1] + fConst6 * fTemp42;
			float fRec48 = fRec47[1] + fConst5 * fTemp42;
			float fTemp43 = fSlow66 * (fRec28[1] + fSlow67 * fRec48);
			fVec19[0] = fTemp43;
			fRec49[0] = fSlow71 * (fRec49[1] + std::min<float>(3.4028235e+38f, fVec19[1] - fTemp43));
			fVec20[IOTA0 & 32767] = 0.35355338f * (fRec49[0] + fTemp43) + 1e-20f;
			float fTemp44 = fVec20[(IOTA0 - iConst34) & 32767] - (fTemp30 + 0.6f * fRec45[1]);
			fVec21[IOTA0 & 4095] = fTemp44;
			fRec45[0] = fVec21[(IOTA0 - iConst35) & 4095];
			float fRec46 = 0.6f * fTemp44;
			float fTemp45 = fRec46 + fRec41 + fTemp38;
			float fTemp46 = fRec23[1] - fRec52[1];
			fRec52[0] = fRec52[1] + fConst6 * fTemp46;
			float fRec53 = fRec52[1] + fConst5 * fTemp46;
			float fTemp47 = fSlow72 * (fRec23[1] + fSlow73 * fRec53);
			fVec22[0] = fTemp47;
			fRec54[0] = fSlow77 * (fRec54[1] + std::min<float>(3.4028235e+38f, fVec22[1] - fTemp47));
			fVec23[IOTA0 & 65535] = 0.35355338f * (fRec54[0] + fTemp47) + 1e-20f;
			float fTemp48 = fVec23[(IOTA0 - iConst41) & 65535] + fTemp34 + 0.6f * fRec50[1];
			fVec24[IOTA0 & 8191] = fTemp48;
			fRec50[0] = fVec24[(IOTA0 - iConst42) & 8191];
			float fRec51 = -(0.6f * fTemp48);
			float fTemp49 = fRec27[1] - fRec57[1];
			fRec57[0] = fRec57[1] + fConst6 * fTemp49;
			float fRec58 = fRec57[1] + fConst5 * fTemp49;
			float fTemp50 = fSlow78 * (fRec27[1] + fSlow79 * fRec58);
			fVec25[0] = fTemp50;
			fRec59[0] = fSlow83 * (fRec59[1] + std::min<float>(3.4028235e+38f, fVec25[1] - fTemp50));
			fVec26[IOTA0 & 65535] = 0.35355338f * (fRec59[0] + fTemp50) + 1e-20f;
			float fTemp51 = fVec26[(IOTA0 - iConst48) & 65535] + fTemp30 + 0.6f * fRec55[1];
			fVec27[IOTA0 & 8191] = fTemp51;
			fRec55[0] = fVec27[(IOTA0 - iConst49) & 8191];
			float fRec56 = -(0.6f * fTemp51);
			float fTemp52 = fRec25[1] - fRec62[1];
			fRec62[0] = fRec62[1] + fConst6 * fTemp52;
			float fRec63 = fRec62[1] + fConst5 * fTemp52;
			float fTemp53 = fSlow84 * (fRec25[1] + fSlow85 * fRec63);
			fVec28[0] = fTemp53;
			fRec64[0] = fSlow89 * (fRec64[1] + std::min<float>(3.4028235e+38f, fVec28[1] - fTemp53));
			fVec29[IOTA0 & 65535] = 0.35355338f * (fRec64[0] + fTemp53) + 1e-20f;
			float fTemp54 = 0.6f * fRec60[1] + fVec29[(IOTA0 - iConst55) & 65535];
			fVec30[IOTA0 & 8191] = fTemp54 - fTemp34;
			fRec60[0] = fVec30[(IOTA0 - iConst56) & 8191];
			float fRec61 = 0.6f * (fTemp34 - fTemp54);
			float fTemp55 = fRec29[1] - fRec67[1];
			fRec67[0] = fRec67[1] + fConst6 * fTemp55;
			float fRec68 = fRec67[1] + fConst5 * fTemp55;
			float fTemp56 = fSlow90 * (fRec29[1] + fSlow91 * fRec68);
			fVec31[0] = fTemp56;
			fRec69[0] = fSlow95 * (fRec69[1] + std::min<float>(3.4028235e+38f, fVec31[1] - fTemp56));
			fVec32[IOTA0 & 65535] = 0.35355338f * (fRec69[0] + fTemp56) + 1e-20f;
			float fTemp57 = 0.6f * fRec65[1] + fVec32[(IOTA0 - iConst62) & 65535];
			fVec33[IOTA0 & 4095] = fTemp57 - fTemp30;
			fRec65[0] = fVec33[(IOTA0 - iConst63) & 4095];
			float fRec66 = 0.6f * (fTemp30 - fTemp57);
			fRec22[0] = fRec65[1] + fRec60[1] + fRec55[1] + fRec50[1] + fRec45[1] + fRec40[1] + fRec30[1] + fRec35[1] + fRec66 + fRec61 + fRec56 + fRec51 + fTemp45;
			fRec23[0] = fRec45[1] + fRec40[1] + fRec30[1] + fRec35[1] + fTemp45 - (fRec65[1] + fRec60[1] + fRec55[1] + fRec50[1] + fRec66 + fRec61 + fRec51 + fRec56);
			float fTemp58 = fRec41 + fRec46;
			fRec24[0] = fRec55[1] + fRec50[1] + fRec30[1] + fRec35[1] + fRec56 + fRec51 + fTemp38 - (fRec65[1] + fRec60[1] + fRec45[1] + fRec40[1] + fRec66 + fRec61 + fTemp58);
			fRec25[0] = fRec65[1] + fRec60[1] + fRec30[1] + fRec35[1] + fRec66 + fRec61 + fTemp38 - (fRec55[1] + fRec50[1] + fRec45[1] + fRec40[1] + fRec56 + fRec51 + fTemp58);
			float fTemp59 = fRec31 + fRec46;
			float fTemp60 = fRec36 + fRec41;
			fRec26[0] = fRec60[1] + fRec50[1] + fRec40[1] + fRec35[1] + fRec61 + fRec51 + fTemp60 - (fRec65[1] + fRec55[1] + fRec45[1] + fRec30[1] + fRec66 + fRec56 + fTemp59);
			fRec27[0] = fRec65[1] + fRec55[1] + fRec40[1] + fRec35[1] + fRec66 + fRec56 + fTemp60 - (fRec60[1] + fRec50[1] + fRec45[1] + fRec30[1] + fRec61 + fRec51 + fTemp59);
			float fTemp61 = fRec31 + fRec41;
			float fTemp62 = fRec36 + fRec46;
			fRec28[0] = fRec65[1] + fRec50[1] + fRec45[1] + fRec35[1] + fRec66 + fRec51 + fTemp62 - (fRec60[1] + fRec55[1] + fRec40[1] + fRec30[1] + fRec61 + fRec56 + fTemp61);
			fRec29[0] = fRec60[1] + fRec55[1] + fRec45[1] + fRec35[1] + fRec61 + fRec56 + fTemp62 - (fRec65[1] + fRec50[1] + fRec40[1] + fRec30[1] + fRec66 + fRec51 + fTemp61);
			output0[i0] = FAUSTFLOAT(fSlow96 * (fRec23[0] + fRec24[0]) + fSlow43 * fTemp27 * fTemp0);
			output1[i0] = FAUSTFLOAT(fSlow96 * (fRec23[0] - fRec24[0]) + fSlow42 * fTemp28 * fTemp0);
			fVec0[1] = fVec0[0];
			iVec1[1] = iVec1[0];
			fRec0[1] = fRec0[0];
			iRec2[1] = iRec2[0];
			fVec2[1] = fVec2[0];
			fRec3[1] = fRec3[0];
			fVec3[1] = fVec3[0];
			fRec4[1] = fRec4[0];
			IOTA0 = IOTA0 + 1;
			fVec6[1] = fVec6[0];
			fRec8[1] = fRec8[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fVec7[1] = fVec7[0];
			fRec9[1] = fRec9[0];
			fRec15[1] = fRec15[0];
			fRec14[1] = fRec14[0];
			fRec13[1] = fRec13[0];
			fRec12[1] = fRec12[0];
			fRec11[1] = fRec11[0];
			fRec10[1] = fRec10[0];
			fVec8[1] = fVec8[0];
			fRec21[1] = fRec21[0];
			fRec20[1] = fRec20[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			fRec17[1] = fRec17[0];
			fRec16[1] = fRec16[0];
			fRec32[1] = fRec32[0];
			fVec10[1] = fVec10[0];
			fRec34[1] = fRec34[0];
			fRec30[1] = fRec30[0];
			fRec37[1] = fRec37[0];
			fVec13[1] = fVec13[0];
			fRec39[1] = fRec39[0];
			fRec35[1] = fRec35[0];
			fRec42[1] = fRec42[0];
			fVec16[1] = fVec16[0];
			fRec44[1] = fRec44[0];
			fRec40[1] = fRec40[0];
			fRec47[1] = fRec47[0];
			fVec19[1] = fVec19[0];
			fRec49[1] = fRec49[0];
			fRec45[1] = fRec45[0];
			fRec52[1] = fRec52[0];
			fVec22[1] = fVec22[0];
			fRec54[1] = fRec54[0];
			fRec50[1] = fRec50[0];
			fRec57[1] = fRec57[0];
			fVec25[1] = fVec25[0];
			fRec59[1] = fRec59[0];
			fRec55[1] = fRec55[0];
			fRec62[1] = fRec62[0];
			fVec28[1] = fVec28[0];
			fRec64[1] = fRec64[0];
			fRec60[1] = fRec60[0];
			fRec67[1] = fRec67[0];
			fVec31[1] = fVec31[0];
			fRec69[1] = fRec69[0];
			fRec65[1] = fRec65[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
		}
	}
};
dsp* makeFfi_nlfm()    { return new Ffi_nlfm(); }
namespace inFfi_harpsi
{
using namespace stk_harpsichord;

/* link with : "" */
class Ffi_harpsiSIG0 {
  private:
	int iVec4[2];
	int iRec14[2];
  public:
	int getNumInputsFfi_harpsiSIG0() {
		return 0;
	}
	int getNumOutputsFfi_harpsiSIG0() {
		return 1;
	}
	void instanceInitFfi_harpsiSIG0(int sample_rate) {
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iVec4[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec14[l17] = 0;
		}
	}
	void fillFfi_harpsiSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec4[0] = 1;
			iRec14[0] = (iVec4[1] + iRec14[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec14[0]));
			iVec4[1] = iVec4[0];
			iRec14[1] = iRec14[0];
		}
	}
};
static Ffi_harpsiSIG0* newFfi_harpsiSIG0() { return (Ffi_harpsiSIG0*)new Ffi_harpsiSIG0(); }
static void deleteFfi_harpsiSIG0(Ffi_harpsiSIG0* dsp) { delete dsp; }
static float Ffi_harpsi_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Ffi_harpsiSIG0[65536];
class Ffi_harpsi : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	int iVec1[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec0[2];
	FAUSTFLOAT fEntry0;
	int iRec3[2];
	FAUSTFLOAT fButton0;
	float fRec5[2];
	FAUSTFLOAT fEntry1;
	float fConst2;
	float fRec4[2];
	float fVec2[2];
	float fRec6[2];
	FAUSTFLOAT fHslider1;
	float fVec3[2];
	float fRec7[2];
	int IOTA0;
	FAUSTFLOAT fEntry2;
	float fRec13[2];
	float fRec12[2];
	float fRec11[2];
	float fRec10[2];
	float fRec9[2];
	float fRec8[2];
	FAUSTFLOAT fHslider2;
	float fVec5[2];
	float fRec17[2];
	float fConst3;
	int iRec15[2];
	int iRec16[2];
	float fRec23[2];
	float fRec22[2];
	float fRec21[2];
	float fRec20[2];
	float fRec19[2];
	float fRec18[2];
	float fVec6[8192];
	float fRec2[3];
	float fRec1[8192];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fConst4;
	float fConst6;
	float fConst7;
	float fRec34[2];
	FAUSTFLOAT fHslider5;
	float fConst10;
	float fConst11;
	float fVec7[2];
	float fConst12;
	float fRec36[2];
	float fVec8[65536];
	int iConst14;
	float fVec9[8192];
	int iConst15;
	float fRec32[2];
	float fRec39[2];
	float fConst18;
	float fConst19;
	float fVec10[2];
	float fRec41[2];
	float fVec11[32768];
	int iConst21;
	float fVec12[4096];
	int iConst22;
	float fRec37[2];
	float fRec44[2];
	float fConst25;
	float fConst26;
	float fVec13[2];
	float fRec46[2];
	float fVec14[32768];
	int iConst28;
	float fVec15[8192];
	int iConst29;
	float fRec42[2];
	float fRec49[2];
	float fConst32;
	float fConst33;
	float fVec16[2];
	float fRec51[2];
	float fVec17[32768];
	int iConst35;
	float fVec18[4096];
	int iConst36;
	float fRec47[2];
	float fRec54[2];
	float fConst39;
	float fConst40;
	float fVec19[2];
	float fRec56[2];
	float fVec20[65536];
	int iConst42;
	float fVec21[8192];
	int iConst43;
	float fRec52[2];
	float fRec59[2];
	float fConst46;
	float fConst47;
	float fVec22[2];
	float fRec61[2];
	float fVec23[65536];
	int iConst49;
	float fVec24[8192];
	int iConst50;
	float fRec57[2];
	float fRec64[2];
	float fConst53;
	float fConst54;
	float fVec25[2];
	float fRec66[2];
	float fVec26[65536];
	int iConst56;
	float fVec27[8192];
	int iConst57;
	float fRec62[2];
	float fRec69[2];
	float fConst60;
	float fConst61;
	float fVec28[2];
	float fRec71[2];
	float fVec29[65536];
	int iConst63;
	float fVec30[4096];
	int iConst64;
	float fRec67[2];
	float fRec24[2];
	float fRec25[2];
	float fRec26[2];
	float fRec27[2];
	float fRec28[2];
	float fRec29[2];
	float fRec30[2];
	float fRec31[2];
 public:
	Ffi_harpsi() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffi_harpsiSIG0* sig0 = newFfi_harpsiSIG0();
		sig0->instanceInitFfi_harpsiSIG0(sample_rate);
		sig0->fillFfi_harpsiSIG0(65536, ftbl0Ffi_harpsiSIG0);
		deleteFfi_harpsiSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f - 44.1f / fConst0;
		fConst2 = 7.0f / fConst0;
		fConst3 = 1.0f / fConst0;
		fConst4 = 0.5f * fConst0;
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst6 = fConst5 * std::min<float>(3.4028235e+38f, 1.0f / (fConst5 + 1.0f));
		fConst7 = 2.0f * fConst6;
		float fConst8 = std::floor(0.174713f * fConst0 + 0.5f);
		float fConst9 = fConst8 / fConst0;
		fConst10 = 3.4538777f * fConst9;
		fConst11 = 2.3025851f * fConst9;
		fConst12 = ((6e+03f > (0.49f * fConst0)) ? -1.0f : std::cos(37699.113f / fConst0));
		float fConst13 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst14 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst8 + (-1.0f - fConst13))));
		iConst15 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst13 + -1.0f)));
		float fConst16 = std::floor(0.153129f * fConst0 + 0.5f);
		float fConst17 = fConst16 / fConst0;
		fConst18 = 3.4538777f * fConst17;
		fConst19 = 2.3025851f * fConst17;
		float fConst20 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst21 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst16 + (-1.0f - fConst20))));
		iConst22 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst20 + -1.0f)));
		float fConst23 = std::floor(0.127837f * fConst0 + 0.5f);
		float fConst24 = fConst23 / fConst0;
		fConst25 = 3.4538777f * fConst24;
		fConst26 = 2.3025851f * fConst24;
		float fConst27 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst28 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst23 + (-1.0f - fConst27))));
		iConst29 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst27 + -1.0f)));
		float fConst30 = std::floor(0.125f * fConst0 + 0.5f);
		float fConst31 = fConst30 / fConst0;
		fConst32 = 3.4538777f * fConst31;
		fConst33 = 2.3025851f * fConst31;
		float fConst34 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst35 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst30 + (-1.0f - fConst34))));
		iConst36 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst34 + -1.0f)));
		float fConst37 = std::floor(0.210389f * fConst0 + 0.5f);
		float fConst38 = fConst37 / fConst0;
		fConst39 = 3.4538777f * fConst38;
		fConst40 = 2.3025851f * fConst38;
		float fConst41 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst42 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst37 + (-1.0f - fConst41))));
		iConst43 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst41 + -1.0f)));
		float fConst44 = std::floor(0.192303f * fConst0 + 0.5f);
		float fConst45 = fConst44 / fConst0;
		fConst46 = 3.4538777f * fConst45;
		fConst47 = 2.3025851f * fConst45;
		float fConst48 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst49 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst44 + (-1.0f - fConst48))));
		iConst50 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst48 + -1.0f)));
		float fConst51 = std::floor(0.256891f * fConst0 + 0.5f);
		float fConst52 = fConst51 / fConst0;
		fConst53 = 3.4538777f * fConst52;
		fConst54 = 2.3025851f * fConst52;
		float fConst55 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst56 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst51 + (-1.0f - fConst55))));
		iConst57 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst55 + -1.0f)));
		float fConst58 = std::floor(0.219991f * fConst0 + 0.5f);
		float fConst59 = fConst58 / fConst0;
		fConst60 = 3.4538777f * fConst59;
		fConst61 = 2.3025851f * fConst59;
		float fConst62 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst63 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst58 + (-1.0f - fConst62))));
		iConst64 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst62 + -1.0f)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.137f);
		fEntry0 = FAUSTFLOAT(4.4e+02f);
		fButton0 = FAUSTFLOAT(0.0f);
		fEntry1 = FAUSTFLOAT(0.8f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fEntry2 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.6f);
		fHslider4 = FAUSTFLOAT(0.5f);
		fHslider5 = FAUSTFLOAT(0.72f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec3[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec6[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec7[l9] = 0.0f;
		}
		IOTA0 = 0;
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
			fRec8[l15] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fVec5[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec17[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec15[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec16[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec23[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec22[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec21[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec20[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec19[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec18[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 8192; l28 = l28 + 1) {
			fVec6[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 3; l29 = l29 + 1) {
			fRec2[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 8192; l30 = l30 + 1) {
			fRec1[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec34[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fVec7[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec36[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 65536; l34 = l34 + 1) {
			fVec8[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 8192; l35 = l35 + 1) {
			fVec9[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec32[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec39[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fVec10[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec41[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 32768; l40 = l40 + 1) {
			fVec11[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 4096; l41 = l41 + 1) {
			fVec12[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec37[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec44[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fVec13[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec46[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 32768; l46 = l46 + 1) {
			fVec14[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 8192; l47 = l47 + 1) {
			fVec15[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec42[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec49[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fVec16[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec51[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 32768; l52 = l52 + 1) {
			fVec17[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 4096; l53 = l53 + 1) {
			fVec18[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec47[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec54[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fVec19[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec56[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 65536; l58 = l58 + 1) {
			fVec20[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 8192; l59 = l59 + 1) {
			fVec21[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec52[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec59[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fVec22[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec61[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 65536; l64 = l64 + 1) {
			fVec23[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 8192; l65 = l65 + 1) {
			fVec24[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec57[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec64[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fVec25[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec66[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 65536; l70 = l70 + 1) {
			fVec26[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 8192; l71 = l71 + 1) {
			fVec27[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec62[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fRec69[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fVec28[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec71[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 65536; l76 = l76 + 1) {
			fVec29[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 4096; l77 = l77 + 1) {
			fVec30[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec67[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec24[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec25[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec26[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec27[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec28[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec29[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fRec30[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec31[l86] = 0.0f;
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
	virtual Ffi_harpsi* clone() {
		return new Ffi_harpsi();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("harpsi");
		ui_interface->openHorizontalBox("Basic_Parameters");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "tooltip", "Tone frequency");
		ui_interface->declare(&fEntry0, "unit", "Hz");
		ui_interface->addNumEntry("freq", &fEntry0, FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fEntry1, "1", "");
		ui_interface->declare(&fEntry1, "tooltip", "Gain (value between 0 and 1)");
		ui_interface->addNumEntry("gain", &fEntry1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fButton0, "1", "");
		ui_interface->declare(&fButton0, "tooltip", "noteOn = 1, noteOff = 0");
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Physical_and_Nonlinearity");
		ui_interface->openVerticalBox("Nonlinear_Filter_Parameters");
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "tooltip", "Frequency of the sine wave for the modulation of theta (works if Modulation Type=3)");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Modulation_Frequency", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fEntry2, "2", "");
		ui_interface->declare(&fEntry2, "tooltip", "0=theta is modulated by the incoming signal; 1=theta is modulated by the averaged incoming signal; 2=theta is modulated by the squared incoming signal; 3=theta is modulated by a sine wave of frequency freqMod; 4=theta is modulated by a sine wave of frequency freq;");
		ui_interface->addNumEntry("Modulation_Type", &fEntry2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "tooltip", "Nonlinearity factor (value between 0 and 1)");
		ui_interface->addHorizontalSlider("Nonlinearity", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Reverb");
		ui_interface->addHorizontalSlider("reverbGain", &fHslider0, FAUSTFLOAT(0.137f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("roomSize", &fHslider5, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Spat");
		ui_interface->addHorizontalSlider("pan angle", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("spatial width", &fHslider4, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fEntry0);
		float fSlow2 = float(int(17.31234f * (std::log(fSlow1) + -6.086775f) + 69.5f));
		float fSlow3 = getValueLoopFiltera2(fSlow2);
		float fSlow4 = getValueLoopFiltera1(fSlow2);
		float fSlow5 = float(fButton0);
		int iSlow6 = fSlow5 < 1.0f;
		float fSlow7 = std::exp(-(fConst2 / (float(fEntry1) * getValueDryTapAmpT60(fSlow2))));
		int iSlow8 = fSlow5 > 0.0f;
		float fSlow9 = 0.9996f * fSlow5 + 0.9f * float(iSlow6) * getValueReleaseLoopGain(fSlow2);
		float fSlow10 = float(fHslider1);
		float fSlow11 = float(fEntry2);
		float fSlow12 = 3.1415927f * float(fSlow11 == 2.0f);
		float fSlow13 = 1.5707964f * float(fSlow11 == 1.0f);
		float fSlow14 = 3.1415927f * float(fSlow11 == 0.0f);
		float fSlow15 = float(fSlow11 < 3.0f);
		float fSlow16 = float(fHslider2);
		float fSlow17 = float(fSlow11 != 4.0f);
		float fSlow18 = fSlow1 * float(fSlow11 == 4.0f);
		float fSlow19 = float(fSlow11 >= 3.0f);
		int iSlow20 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst0 / fSlow1)));
		float fSlow21 = getValueLoopFilterb2(fSlow2);
		float fSlow22 = getValueLoopFilterb1(fSlow2);
		float fSlow23 = getValueLoopFilterb0(fSlow2);
		float fSlow24 = float(fHslider3);
		float fSlow25 = 1.0f - fSlow24;
		int iSlow26 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst4 * (float(fHslider4) / fSlow1))));
		float fSlow27 = 0.3f * fSlow24;
		float fSlow28 = float(fHslider5);
		float fSlow29 = std::exp(-(fConst10 / fSlow28));
		float fSlow30 = std::exp(-(fConst11 / fSlow28)) / fSlow29 + -1.0f;
		float fSlow31 = Ffi_harpsi_faustpower2_f(fSlow29);
		float fSlow32 = 1.0f - fSlow31 * fConst12;
		float fSlow33 = 1.0f - fSlow31;
		float fSlow34 = 1.0f / fSlow33 * fSlow32 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_harpsi_faustpower2_f(fSlow33) * Ffi_harpsi_faustpower2_f(fSlow32) + -1.0f));
		float fSlow35 = 0.3f * fSlow25;
		float fSlow36 = std::exp(-(fConst18 / fSlow28));
		float fSlow37 = std::exp(-(fConst19 / fSlow28)) / fSlow36 + -1.0f;
		float fSlow38 = Ffi_harpsi_faustpower2_f(fSlow36);
		float fSlow39 = 1.0f - fSlow38 * fConst12;
		float fSlow40 = 1.0f - fSlow38;
		float fSlow41 = 1.0f / fSlow40 * fSlow39 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_harpsi_faustpower2_f(fSlow40) * Ffi_harpsi_faustpower2_f(fSlow39) + -1.0f));
		float fSlow42 = std::exp(-(fConst25 / fSlow28));
		float fSlow43 = std::exp(-(fConst26 / fSlow28)) / fSlow42 + -1.0f;
		float fSlow44 = Ffi_harpsi_faustpower2_f(fSlow42);
		float fSlow45 = 1.0f - fSlow44 * fConst12;
		float fSlow46 = 1.0f - fSlow44;
		float fSlow47 = 1.0f / fSlow46 * fSlow45 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_harpsi_faustpower2_f(fSlow46) * Ffi_harpsi_faustpower2_f(fSlow45) + -1.0f));
		float fSlow48 = std::exp(-(fConst32 / fSlow28));
		float fSlow49 = std::exp(-(fConst33 / fSlow28)) / fSlow48 + -1.0f;
		float fSlow50 = Ffi_harpsi_faustpower2_f(fSlow48);
		float fSlow51 = 1.0f - fSlow50 * fConst12;
		float fSlow52 = 1.0f - fSlow50;
		float fSlow53 = 1.0f / fSlow52 * fSlow51 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_harpsi_faustpower2_f(fSlow52) * Ffi_harpsi_faustpower2_f(fSlow51) + -1.0f));
		float fSlow54 = std::exp(-(fConst39 / fSlow28));
		float fSlow55 = std::exp(-(fConst40 / fSlow28)) / fSlow54 + -1.0f;
		float fSlow56 = Ffi_harpsi_faustpower2_f(fSlow54);
		float fSlow57 = 1.0f - fSlow56 * fConst12;
		float fSlow58 = 1.0f - fSlow56;
		float fSlow59 = 1.0f / fSlow58 * fSlow57 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_harpsi_faustpower2_f(fSlow58) * Ffi_harpsi_faustpower2_f(fSlow57) + -1.0f));
		float fSlow60 = std::exp(-(fConst46 / fSlow28));
		float fSlow61 = std::exp(-(fConst47 / fSlow28)) / fSlow60 + -1.0f;
		float fSlow62 = Ffi_harpsi_faustpower2_f(fSlow60);
		float fSlow63 = 1.0f - fSlow62 * fConst12;
		float fSlow64 = 1.0f - fSlow62;
		float fSlow65 = 1.0f / fSlow64 * fSlow63 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_harpsi_faustpower2_f(fSlow64) * Ffi_harpsi_faustpower2_f(fSlow63) + -1.0f));
		float fSlow66 = std::exp(-(fConst53 / fSlow28));
		float fSlow67 = std::exp(-(fConst54 / fSlow28)) / fSlow66 + -1.0f;
		float fSlow68 = Ffi_harpsi_faustpower2_f(fSlow66);
		float fSlow69 = 1.0f - fSlow68 * fConst12;
		float fSlow70 = 1.0f - fSlow68;
		float fSlow71 = 1.0f / fSlow70 * fSlow69 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_harpsi_faustpower2_f(fSlow70) * Ffi_harpsi_faustpower2_f(fSlow69) + -1.0f));
		float fSlow72 = std::exp(-(fConst60 / fSlow28));
		float fSlow73 = std::exp(-(fConst61 / fSlow28)) / fSlow72 + -1.0f;
		float fSlow74 = Ffi_harpsi_faustpower2_f(fSlow72);
		float fSlow75 = 1.0f - fSlow74 * fConst12;
		float fSlow76 = 1.0f - fSlow74;
		float fSlow77 = 1.0f / fSlow76 * fSlow75 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_harpsi_faustpower2_f(fSlow76) * Ffi_harpsi_faustpower2_f(fSlow75) + -1.0f));
		float fSlow78 = 0.525f / std::sqrt(2.0f * fSlow28);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iVec1[0] = 1;
			fRec0[0] = fConst1 * (fRec0[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0));
			float fTemp0 = 1.0f - fRec0[0] - fSlow0;
			iRec3[0] = 1103515245 * iRec3[1] + 12345;
			fRec5[0] = fSlow5 * fRec5[1] + 1.0f;
			float fTemp1 = fRec5[0] + -1.0f;
			float fTemp2 = float((fTemp1 < 2.0f) & iSlow8);
			float fTemp3 = 0.030197384f * fTemp2 + fSlow7 * float((fTemp1 >= 2.0f) | iSlow6);
			fRec4[0] = fRec4[1] * fTemp3 + 0.15f * fTemp2 * (1.0f - fTemp3);
			fVec2[0] = fSlow9;
			fRec6[0] = fConst1 * (fRec6[1] + std::min<float>(3.4028235e+38f, fVec2[1] - fSlow9));
			fVec3[0] = fSlow10;
			fRec7[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec3[1] - fSlow10) + fRec7[1]);
			float fTemp4 = fRec1[(IOTA0 - 1) & 8191];
			float fTemp5 = fSlow10 + fRec7[0];
			float fTemp6 = fTemp5 * (fSlow14 * fTemp4 + fSlow13 * (fTemp4 + fRec1[(IOTA0 - 2) & 8191]) + fSlow12 * Ffi_harpsi_faustpower2_f(fTemp4));
			float fTemp7 = std::cos(fTemp6);
			float fTemp8 = std::sin(fTemp6);
			float fTemp9 = fTemp4 * fTemp7 - fTemp8 * fRec8[1];
			float fTemp10 = fTemp7 * fTemp9 - fTemp8 * fRec9[1];
			float fTemp11 = fTemp7 * fTemp10 - fTemp8 * fRec10[1];
			float fTemp12 = fTemp7 * fTemp11 - fTemp8 * fRec11[1];
			float fTemp13 = fTemp7 * fTemp12 - fTemp8 * fRec12[1];
			fRec13[0] = fTemp7 * fTemp13 - fTemp8 * fRec13[1];
			fRec12[0] = fTemp8 * fTemp13 + fTemp7 * fRec13[1];
			fRec11[0] = fTemp8 * fTemp12 + fTemp7 * fRec12[1];
			fRec10[0] = fTemp8 * fTemp11 + fTemp7 * fRec11[1];
			fRec9[0] = fTemp8 * fTemp10 + fTemp7 * fRec10[1];
			fRec8[0] = fTemp8 * fTemp9 + fTemp7 * fRec9[1];
			int iTemp14 = 1 - iVec1[1];
			fVec5[0] = fSlow16;
			fRec17[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec5[1] - fSlow16) + fRec17[1]);
			float fTemp15 = fConst3 * (fSlow18 + fSlow17 * (fSlow16 + fRec17[0]));
			float fTemp16 = 1.0737418e+09f * (fTemp15 - std::rint(fTemp15));
			float fTemp17 = std::floor(fTemp16);
			int iTemp18 = iRec16[1] + int(16777216.0f * (fTemp16 - fTemp17));
			iRec15[0] = ((iTemp14) ? 0 : (iRec15[1] + int(fTemp17) + (iTemp18 >> 24)) & 1073741823);
			iRec16[0] = ((iTemp14) ? 0 : iTemp18 & 16777215);
			float fTemp19 = 3.1415927f * fTemp5 * ftbl0Ffi_harpsiSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec15[0] >> 6)), 65535))];
			float fTemp20 = std::cos(fTemp19);
			float fTemp21 = std::sin(fTemp19);
			float fTemp22 = fTemp4 * fTemp20 - fTemp21 * fRec18[1];
			float fTemp23 = fTemp20 * fTemp22 - fTemp21 * fRec19[1];
			float fTemp24 = fTemp20 * fTemp23 - fTemp21 * fRec20[1];
			float fTemp25 = fTemp20 * fTemp24 - fTemp21 * fRec21[1];
			float fTemp26 = fTemp20 * fTemp25 - fTemp21 * fRec22[1];
			fRec23[0] = fTemp20 * fTemp26 - fTemp21 * fRec23[1];
			fRec22[0] = fTemp21 * fTemp26 + fTemp20 * fRec23[1];
			fRec21[0] = fTemp21 * fTemp25 + fTemp20 * fRec22[1];
			fRec20[0] = fTemp21 * fTemp24 + fTemp20 * fRec21[1];
			fRec19[0] = fTemp21 * fTemp23 + fTemp20 * fRec20[1];
			fRec18[0] = fTemp21 * fTemp22 + fTemp20 * fRec19[1];
			fVec6[IOTA0 & 8191] = (fSlow19 * (fTemp4 * fTemp21 + fRec18[1] * fTemp20) + fSlow15 * (fTemp5 * (fTemp4 * fTemp8 + fRec8[1] * fTemp7) + fTemp4 * (1.0f - fRec7[0] - fSlow10))) * (fSlow9 + fRec6[0]) + 4.656613e-10f * fRec4[0] * float(iRec3[0]);
			fRec2[0] = fVec6[(IOTA0 - iSlow20) & 8191] - (fSlow4 * fRec2[1] + fSlow3 * fRec2[2]);
			fRec1[IOTA0 & 8191] = fSlow23 * fRec2[0] + fSlow22 * fRec2[1] + fSlow21 * fRec2[2];
			float fTemp27 = fRec1[IOTA0 & 8191];
			float fTemp28 = fRec1[(IOTA0 - iSlow26) & 8191];
			float fTemp29 = fSlow0 + fRec0[0];
			float fTemp30 = fSlow27 * fTemp29 * fTemp28;
			float fTemp31 = fRec28[1] - fRec34[1];
			fRec34[0] = fRec34[1] + fConst7 * fTemp31;
			float fRec35 = fRec34[1] + fConst6 * fTemp31;
			float fTemp32 = fSlow29 * (fRec28[1] + fSlow30 * fRec35);
			fVec7[0] = fTemp32;
			fRec36[0] = fSlow34 * (fRec36[1] + std::min<float>(3.4028235e+38f, fVec7[1] - fTemp32));
			fVec8[IOTA0 & 65535] = 0.35355338f * (fRec36[0] + fTemp32) + 1e-20f;
			float fTemp33 = fVec8[(IOTA0 - iConst14) & 65535] + fTemp30 - 0.6f * fRec32[1];
			fVec9[IOTA0 & 8191] = fTemp33;
			fRec32[0] = fVec9[(IOTA0 - iConst15) & 8191];
			float fRec33 = 0.6f * fTemp33;
			float fTemp34 = fSlow35 * fTemp27 * fTemp29;
			float fTemp35 = fRec24[1] - fRec39[1];
			fRec39[0] = fRec39[1] + fConst7 * fTemp35;
			float fRec40 = fRec39[1] + fConst6 * fTemp35;
			float fTemp36 = fSlow36 * (fRec24[1] + fSlow37 * fRec40);
			fVec10[0] = fTemp36;
			fRec41[0] = fSlow41 * (fRec41[1] + std::min<float>(3.4028235e+38f, fVec10[1] - fTemp36));
			fVec11[IOTA0 & 32767] = 0.35355338f * (fRec41[0] + fTemp36) + 1e-20f;
			float fTemp37 = fVec11[(IOTA0 - iConst21) & 32767] + fTemp34 - 0.6f * fRec37[1];
			fVec12[IOTA0 & 4095] = fTemp37;
			fRec37[0] = fVec12[(IOTA0 - iConst22) & 4095];
			float fRec38 = 0.6f * fTemp37;
			float fTemp38 = fRec38 + fRec33;
			float fTemp39 = fRec26[1] - fRec44[1];
			fRec44[0] = fRec44[1] + fConst7 * fTemp39;
			float fRec45 = fRec44[1] + fConst6 * fTemp39;
			float fTemp40 = fSlow42 * (fRec26[1] + fSlow43 * fRec45);
			fVec13[0] = fTemp40;
			fRec46[0] = fSlow47 * (fRec46[1] + std::min<float>(3.4028235e+38f, fVec13[1] - fTemp40));
			fVec14[IOTA0 & 32767] = 0.35355338f * (fRec46[0] + fTemp40) + 1e-20f;
			float fTemp41 = fVec14[(IOTA0 - iConst28) & 32767] - (fTemp34 + 0.6f * fRec42[1]);
			fVec15[IOTA0 & 8191] = fTemp41;
			fRec42[0] = fVec15[(IOTA0 - iConst29) & 8191];
			float fRec43 = 0.6f * fTemp41;
			float fTemp42 = fRec30[1] - fRec49[1];
			fRec49[0] = fRec49[1] + fConst7 * fTemp42;
			float fRec50 = fRec49[1] + fConst6 * fTemp42;
			float fTemp43 = fSlow48 * (fRec30[1] + fSlow49 * fRec50);
			fVec16[0] = fTemp43;
			fRec51[0] = fSlow53 * (fRec51[1] + std::min<float>(3.4028235e+38f, fVec16[1] - fTemp43));
			fVec17[IOTA0 & 32767] = 0.35355338f * (fRec51[0] + fTemp43) + 1e-20f;
			float fTemp44 = fVec17[(IOTA0 - iConst35) & 32767] - (fTemp30 + 0.6f * fRec47[1]);
			fVec18[IOTA0 & 4095] = fTemp44;
			fRec47[0] = fVec18[(IOTA0 - iConst36) & 4095];
			float fRec48 = 0.6f * fTemp44;
			float fTemp45 = fRec48 + fRec43 + fTemp38;
			float fTemp46 = fRec25[1] - fRec54[1];
			fRec54[0] = fRec54[1] + fConst7 * fTemp46;
			float fRec55 = fRec54[1] + fConst6 * fTemp46;
			float fTemp47 = fSlow54 * (fRec25[1] + fSlow55 * fRec55);
			fVec19[0] = fTemp47;
			fRec56[0] = fSlow59 * (fRec56[1] + std::min<float>(3.4028235e+38f, fVec19[1] - fTemp47));
			fVec20[IOTA0 & 65535] = 0.35355338f * (fRec56[0] + fTemp47) + 1e-20f;
			float fTemp48 = fVec20[(IOTA0 - iConst42) & 65535] + fTemp34 + 0.6f * fRec52[1];
			fVec21[IOTA0 & 8191] = fTemp48;
			fRec52[0] = fVec21[(IOTA0 - iConst43) & 8191];
			float fRec53 = -(0.6f * fTemp48);
			float fTemp49 = fRec29[1] - fRec59[1];
			fRec59[0] = fRec59[1] + fConst7 * fTemp49;
			float fRec60 = fRec59[1] + fConst6 * fTemp49;
			float fTemp50 = fSlow60 * (fRec29[1] + fSlow61 * fRec60);
			fVec22[0] = fTemp50;
			fRec61[0] = fSlow65 * (fRec61[1] + std::min<float>(3.4028235e+38f, fVec22[1] - fTemp50));
			fVec23[IOTA0 & 65535] = 0.35355338f * (fRec61[0] + fTemp50) + 1e-20f;
			float fTemp51 = fVec23[(IOTA0 - iConst49) & 65535] + fTemp30 + 0.6f * fRec57[1];
			fVec24[IOTA0 & 8191] = fTemp51;
			fRec57[0] = fVec24[(IOTA0 - iConst50) & 8191];
			float fRec58 = -(0.6f * fTemp51);
			float fTemp52 = fRec27[1] - fRec64[1];
			fRec64[0] = fRec64[1] + fConst7 * fTemp52;
			float fRec65 = fRec64[1] + fConst6 * fTemp52;
			float fTemp53 = fSlow66 * (fRec27[1] + fSlow67 * fRec65);
			fVec25[0] = fTemp53;
			fRec66[0] = fSlow71 * (fRec66[1] + std::min<float>(3.4028235e+38f, fVec25[1] - fTemp53));
			fVec26[IOTA0 & 65535] = 0.35355338f * (fRec66[0] + fTemp53) + 1e-20f;
			float fTemp54 = 0.6f * fRec62[1] + fVec26[(IOTA0 - iConst56) & 65535];
			fVec27[IOTA0 & 8191] = fTemp54 - fTemp34;
			fRec62[0] = fVec27[(IOTA0 - iConst57) & 8191];
			float fRec63 = 0.6f * (fTemp34 - fTemp54);
			float fTemp55 = fRec31[1] - fRec69[1];
			fRec69[0] = fRec69[1] + fConst7 * fTemp55;
			float fRec70 = fRec69[1] + fConst6 * fTemp55;
			float fTemp56 = fSlow72 * (fRec31[1] + fSlow73 * fRec70);
			fVec28[0] = fTemp56;
			fRec71[0] = fSlow77 * (fRec71[1] + std::min<float>(3.4028235e+38f, fVec28[1] - fTemp56));
			fVec29[IOTA0 & 65535] = 0.35355338f * (fRec71[0] + fTemp56) + 1e-20f;
			float fTemp57 = 0.6f * fRec67[1] + fVec29[(IOTA0 - iConst63) & 65535];
			fVec30[IOTA0 & 4095] = fTemp57 - fTemp30;
			fRec67[0] = fVec30[(IOTA0 - iConst64) & 4095];
			float fRec68 = 0.6f * (fTemp30 - fTemp57);
			fRec24[0] = fRec67[1] + fRec62[1] + fRec57[1] + fRec52[1] + fRec47[1] + fRec42[1] + fRec32[1] + fRec37[1] + fRec68 + fRec63 + fRec58 + fRec53 + fTemp45;
			fRec25[0] = fRec47[1] + fRec42[1] + fRec32[1] + fRec37[1] + fTemp45 - (fRec67[1] + fRec62[1] + fRec57[1] + fRec52[1] + fRec68 + fRec63 + fRec53 + fRec58);
			float fTemp58 = fRec43 + fRec48;
			fRec26[0] = fRec57[1] + fRec52[1] + fRec32[1] + fRec37[1] + fRec58 + fRec53 + fTemp38 - (fRec67[1] + fRec62[1] + fRec47[1] + fRec42[1] + fRec68 + fRec63 + fTemp58);
			fRec27[0] = fRec67[1] + fRec62[1] + fRec32[1] + fRec37[1] + fRec68 + fRec63 + fTemp38 - (fRec57[1] + fRec52[1] + fRec47[1] + fRec42[1] + fRec58 + fRec53 + fTemp58);
			float fTemp59 = fRec33 + fRec48;
			float fTemp60 = fRec38 + fRec43;
			fRec28[0] = fRec62[1] + fRec52[1] + fRec42[1] + fRec37[1] + fRec63 + fRec53 + fTemp60 - (fRec67[1] + fRec57[1] + fRec47[1] + fRec32[1] + fRec68 + fRec58 + fTemp59);
			fRec29[0] = fRec67[1] + fRec57[1] + fRec42[1] + fRec37[1] + fRec68 + fRec58 + fTemp60 - (fRec62[1] + fRec52[1] + fRec47[1] + fRec32[1] + fRec63 + fRec53 + fTemp59);
			float fTemp61 = fRec33 + fRec43;
			float fTemp62 = fRec38 + fRec48;
			fRec30[0] = fRec67[1] + fRec52[1] + fRec47[1] + fRec37[1] + fRec68 + fRec53 + fTemp62 - (fRec62[1] + fRec57[1] + fRec42[1] + fRec32[1] + fRec63 + fRec58 + fTemp61);
			fRec31[0] = fRec62[1] + fRec57[1] + fRec47[1] + fRec37[1] + fRec63 + fRec58 + fTemp62 - (fRec67[1] + fRec52[1] + fRec42[1] + fRec32[1] + fRec68 + fRec53 + fTemp61);
			output0[i0] = FAUSTFLOAT(fSlow78 * (fRec25[0] + fRec26[0]) + fSlow25 * fTemp27 * fTemp0);
			output1[i0] = FAUSTFLOAT(fSlow78 * (fRec25[0] - fRec26[0]) + fSlow24 * fTemp28 * fTemp0);
			fVec0[1] = fVec0[0];
			iVec1[1] = iVec1[0];
			fRec0[1] = fRec0[0];
			iRec3[1] = iRec3[0];
			fRec5[1] = fRec5[0];
			fRec4[1] = fRec4[0];
			fVec2[1] = fVec2[0];
			fRec6[1] = fRec6[0];
			fVec3[1] = fVec3[0];
			fRec7[1] = fRec7[0];
			IOTA0 = IOTA0 + 1;
			fRec13[1] = fRec13[0];
			fRec12[1] = fRec12[0];
			fRec11[1] = fRec11[0];
			fRec10[1] = fRec10[0];
			fRec9[1] = fRec9[0];
			fRec8[1] = fRec8[0];
			fVec5[1] = fVec5[0];
			fRec17[1] = fRec17[0];
			iRec15[1] = iRec15[0];
			iRec16[1] = iRec16[0];
			fRec23[1] = fRec23[0];
			fRec22[1] = fRec22[0];
			fRec21[1] = fRec21[0];
			fRec20[1] = fRec20[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec34[1] = fRec34[0];
			fVec7[1] = fVec7[0];
			fRec36[1] = fRec36[0];
			fRec32[1] = fRec32[0];
			fRec39[1] = fRec39[0];
			fVec10[1] = fVec10[0];
			fRec41[1] = fRec41[0];
			fRec37[1] = fRec37[0];
			fRec44[1] = fRec44[0];
			fVec13[1] = fVec13[0];
			fRec46[1] = fRec46[0];
			fRec42[1] = fRec42[0];
			fRec49[1] = fRec49[0];
			fVec16[1] = fVec16[0];
			fRec51[1] = fRec51[0];
			fRec47[1] = fRec47[0];
			fRec54[1] = fRec54[0];
			fVec19[1] = fVec19[0];
			fRec56[1] = fRec56[0];
			fRec52[1] = fRec52[0];
			fRec59[1] = fRec59[0];
			fVec22[1] = fVec22[0];
			fRec61[1] = fRec61[0];
			fRec57[1] = fRec57[0];
			fRec64[1] = fRec64[0];
			fVec25[1] = fVec25[0];
			fRec66[1] = fRec66[0];
			fRec62[1] = fRec62[0];
			fRec69[1] = fRec69[0];
			fVec28[1] = fVec28[0];
			fRec71[1] = fRec71[0];
			fRec67[1] = fRec67[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
		}
	}
};
}
dsp* makeFfi_harpsi()    { return new inFfi_harpsi::Ffi_harpsi(); }

static float Ffi_sitar_faustpower2_f(float value) {
	return value * value;
}
class Ffi_sitar : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec0[2];
	int IOTA0;
	int iRec2[2];
	float fVec1[2];
	float fRec3[2];
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fHslider1;
	float fVec2[2];
	FAUSTFLOAT fButton0;
	float fVec3[2];
	int iRec4[2];
	float fConst2;
	float fConst3;
	float fRec5[2];
	float fConst4;
	FAUSTFLOAT fEntry1;
	float fRec1[8192];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst6;
	float fConst7;
	float fRec16[2];
	FAUSTFLOAT fHslider4;
	float fConst10;
	float fConst11;
	float fVec4[2];
	float fConst12;
	float fRec18[2];
	float fVec5[65536];
	int iConst14;
	float fVec6[8192];
	int iConst15;
	float fRec14[2];
	float fRec21[2];
	float fConst18;
	float fConst19;
	float fVec7[2];
	float fRec23[2];
	float fVec8[32768];
	int iConst21;
	float fVec9[4096];
	int iConst22;
	float fRec19[2];
	float fRec26[2];
	float fConst25;
	float fConst26;
	float fVec10[2];
	float fRec28[2];
	float fVec11[32768];
	int iConst28;
	float fVec12[8192];
	int iConst29;
	float fRec24[2];
	float fRec31[2];
	float fConst32;
	float fConst33;
	float fVec13[2];
	float fRec33[2];
	float fVec14[32768];
	int iConst35;
	float fVec15[4096];
	int iConst36;
	float fRec29[2];
	float fRec36[2];
	float fConst39;
	float fConst40;
	float fVec16[2];
	float fRec38[2];
	float fVec17[65536];
	int iConst42;
	float fVec18[8192];
	int iConst43;
	float fRec34[2];
	float fRec41[2];
	float fConst46;
	float fConst47;
	float fVec19[2];
	float fRec43[2];
	float fVec20[65536];
	int iConst49;
	float fVec21[8192];
	int iConst50;
	float fRec39[2];
	float fRec46[2];
	float fConst53;
	float fConst54;
	float fVec22[2];
	float fRec48[2];
	float fVec23[65536];
	int iConst56;
	float fVec24[8192];
	int iConst57;
	float fRec44[2];
	float fRec51[2];
	float fConst60;
	float fConst61;
	float fVec25[2];
	float fRec53[2];
	float fVec26[65536];
	int iConst63;
	float fVec27[4096];
	int iConst64;
	float fRec49[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	float fRec11[2];
	float fRec12[2];
	float fRec13[2];
 public:
	Ffi_sitar() {}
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
		fConst1 = 1.0f - 44.1f / fConst0;
		fConst2 = 0.5f * fConst0;
		fConst3 = 1.0f / std::max<float>(1.0f, fConst2);
		fConst4 = 1.0f / std::max<float>(1.0f, 0.001f * fConst0);
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst6 = fConst5 * std::min<float>(3.4028235e+38f, 1.0f / (fConst5 + 1.0f));
		fConst7 = 2.0f * fConst6;
		float fConst8 = std::floor(0.174713f * fConst0 + 0.5f);
		float fConst9 = fConst8 / fConst0;
		fConst10 = 3.4538777f * fConst9;
		fConst11 = 2.3025851f * fConst9;
		fConst12 = ((6e+03f > (0.49f * fConst0)) ? -1.0f : std::cos(37699.113f / fConst0));
		float fConst13 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst14 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst8 + (-1.0f - fConst13))));
		iConst15 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst13 + -1.0f)));
		float fConst16 = std::floor(0.153129f * fConst0 + 0.5f);
		float fConst17 = fConst16 / fConst0;
		fConst18 = 3.4538777f * fConst17;
		fConst19 = 2.3025851f * fConst17;
		float fConst20 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst21 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst16 + (-1.0f - fConst20))));
		iConst22 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst20 + -1.0f)));
		float fConst23 = std::floor(0.127837f * fConst0 + 0.5f);
		float fConst24 = fConst23 / fConst0;
		fConst25 = 3.4538777f * fConst24;
		fConst26 = 2.3025851f * fConst24;
		float fConst27 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst28 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst23 + (-1.0f - fConst27))));
		iConst29 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst27 + -1.0f)));
		float fConst30 = std::floor(0.125f * fConst0 + 0.5f);
		float fConst31 = fConst30 / fConst0;
		fConst32 = 3.4538777f * fConst31;
		fConst33 = 2.3025851f * fConst31;
		float fConst34 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst35 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst30 + (-1.0f - fConst34))));
		iConst36 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst34 + -1.0f)));
		float fConst37 = std::floor(0.210389f * fConst0 + 0.5f);
		float fConst38 = fConst37 / fConst0;
		fConst39 = 3.4538777f * fConst38;
		fConst40 = 2.3025851f * fConst38;
		float fConst41 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst42 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst37 + (-1.0f - fConst41))));
		iConst43 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst41 + -1.0f)));
		float fConst44 = std::floor(0.192303f * fConst0 + 0.5f);
		float fConst45 = fConst44 / fConst0;
		fConst46 = 3.4538777f * fConst45;
		fConst47 = 2.3025851f * fConst45;
		float fConst48 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst49 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst44 + (-1.0f - fConst48))));
		iConst50 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst48 + -1.0f)));
		float fConst51 = std::floor(0.256891f * fConst0 + 0.5f);
		float fConst52 = fConst51 / fConst0;
		fConst53 = 3.4538777f * fConst52;
		fConst54 = 2.3025851f * fConst52;
		float fConst55 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst56 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst51 + (-1.0f - fConst55))));
		iConst57 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst55 + -1.0f)));
		float fConst58 = std::floor(0.219991f * fConst0 + 0.5f);
		float fConst59 = fConst58 / fConst0;
		fConst60 = 3.4538777f * fConst59;
		fConst61 = 2.3025851f * fConst59;
		float fConst62 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst63 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst58 + (-1.0f - fConst62))));
		iConst64 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst62 + -1.0f)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.137f);
		fEntry0 = FAUSTFLOAT(4.4e+02f);
		fHslider1 = FAUSTFLOAT(0.7f);
		fButton0 = FAUSTFLOAT(0.0f);
		fEntry1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(0.72f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		IOTA0 = 0;
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec4[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec5[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 8192; l9 = l9 + 1) {
			fRec1[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec16[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fVec4[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec18[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 65536; l13 = l13 + 1) {
			fVec5[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 8192; l14 = l14 + 1) {
			fVec6[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec14[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec21[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fVec7[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec23[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 32768; l19 = l19 + 1) {
			fVec8[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 4096; l20 = l20 + 1) {
			fVec9[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec19[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec26[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fVec10[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec28[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 32768; l25 = l25 + 1) {
			fVec11[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 8192; l26 = l26 + 1) {
			fVec12[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec24[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec31[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fVec13[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec33[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 32768; l31 = l31 + 1) {
			fVec14[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 4096; l32 = l32 + 1) {
			fVec15[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec29[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec36[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fVec16[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec38[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 65536; l37 = l37 + 1) {
			fVec17[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 8192; l38 = l38 + 1) {
			fVec18[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec34[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec41[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fVec19[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec43[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 65536; l43 = l43 + 1) {
			fVec20[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 8192; l44 = l44 + 1) {
			fVec21[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec39[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec46[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fVec22[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec48[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 65536; l49 = l49 + 1) {
			fVec23[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 8192; l50 = l50 + 1) {
			fVec24[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec44[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec51[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fVec25[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec53[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 65536; l55 = l55 + 1) {
			fVec26[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 4096; l56 = l56 + 1) {
			fVec27[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec49[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec6[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec7[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec8[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec9[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec10[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec11[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec12[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec13[l65] = 0.0f;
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
	virtual Ffi_sitar* clone() {
		return new Ffi_sitar();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("Sitar");
		ui_interface->openHorizontalBox("Basic_Parameters");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "tooltip", "Tone frequency");
		ui_interface->declare(&fEntry0, "unit", "Hz");
		ui_interface->addNumEntry("freq", &fEntry0, FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fEntry1, "1", "");
		ui_interface->declare(&fEntry1, "tooltip", "Gain (value between 0 and 1)");
		ui_interface->addNumEntry("gain", &fEntry1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fButton0, "1", "");
		ui_interface->declare(&fButton0, "tooltip", "noteOn = 1, noteOff = 0");
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Physical_Parameters");
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Resonance", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Reverb");
		ui_interface->addHorizontalSlider("reverbGain", &fHslider0, FAUSTFLOAT(0.137f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("roomSize", &fHslider4, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Spat");
		ui_interface->addHorizontalSlider("pan angle", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("spatial width", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fEntry0);
		float fSlow2 = fConst0 / fSlow1;
		float fSlow3 = 0.1f * float(fHslider1) + 5e-07f * fSlow1 + 0.895f;
		float fSlow4 = float(fButton0);
		int iSlow5 = fSlow4 == 0.0f;
		float fSlow6 = float(fSlow4 > 0.0f);
		float fSlow7 = 4.656613e-11f * float(fEntry1);
		float fSlow8 = 0.990099f * fSlow3;
		float fSlow9 = float(fHslider2);
		float fSlow10 = 1.0f - fSlow9;
		float fSlow11 = 8.0f * fSlow10;
		int iSlow12 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst2 * (float(fHslider3) / fSlow1))));
		float fSlow13 = 2.4f * fSlow9;
		float fSlow14 = float(fHslider4);
		float fSlow15 = std::exp(-(fConst10 / fSlow14));
		float fSlow16 = std::exp(-(fConst11 / fSlow14)) / fSlow15 + -1.0f;
		float fSlow17 = Ffi_sitar_faustpower2_f(fSlow15);
		float fSlow18 = 1.0f - fSlow17 * fConst12;
		float fSlow19 = 1.0f - fSlow17;
		float fSlow20 = 1.0f / fSlow19 * fSlow18 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_sitar_faustpower2_f(fSlow19) * Ffi_sitar_faustpower2_f(fSlow18) + -1.0f));
		float fSlow21 = 2.4f * fSlow10;
		float fSlow22 = std::exp(-(fConst18 / fSlow14));
		float fSlow23 = std::exp(-(fConst19 / fSlow14)) / fSlow22 + -1.0f;
		float fSlow24 = Ffi_sitar_faustpower2_f(fSlow22);
		float fSlow25 = 1.0f - fSlow24 * fConst12;
		float fSlow26 = 1.0f - fSlow24;
		float fSlow27 = 1.0f / fSlow26 * fSlow25 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_sitar_faustpower2_f(fSlow26) * Ffi_sitar_faustpower2_f(fSlow25) + -1.0f));
		float fSlow28 = std::exp(-(fConst25 / fSlow14));
		float fSlow29 = std::exp(-(fConst26 / fSlow14)) / fSlow28 + -1.0f;
		float fSlow30 = Ffi_sitar_faustpower2_f(fSlow28);
		float fSlow31 = 1.0f - fSlow30 * fConst12;
		float fSlow32 = 1.0f - fSlow30;
		float fSlow33 = 1.0f / fSlow32 * fSlow31 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_sitar_faustpower2_f(fSlow32) * Ffi_sitar_faustpower2_f(fSlow31) + -1.0f));
		float fSlow34 = std::exp(-(fConst32 / fSlow14));
		float fSlow35 = std::exp(-(fConst33 / fSlow14)) / fSlow34 + -1.0f;
		float fSlow36 = Ffi_sitar_faustpower2_f(fSlow34);
		float fSlow37 = 1.0f - fSlow36 * fConst12;
		float fSlow38 = 1.0f - fSlow36;
		float fSlow39 = 1.0f / fSlow38 * fSlow37 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_sitar_faustpower2_f(fSlow38) * Ffi_sitar_faustpower2_f(fSlow37) + -1.0f));
		float fSlow40 = std::exp(-(fConst39 / fSlow14));
		float fSlow41 = std::exp(-(fConst40 / fSlow14)) / fSlow40 + -1.0f;
		float fSlow42 = Ffi_sitar_faustpower2_f(fSlow40);
		float fSlow43 = 1.0f - fSlow42 * fConst12;
		float fSlow44 = 1.0f - fSlow42;
		float fSlow45 = 1.0f / fSlow44 * fSlow43 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_sitar_faustpower2_f(fSlow44) * Ffi_sitar_faustpower2_f(fSlow43) + -1.0f));
		float fSlow46 = std::exp(-(fConst46 / fSlow14));
		float fSlow47 = std::exp(-(fConst47 / fSlow14)) / fSlow46 + -1.0f;
		float fSlow48 = Ffi_sitar_faustpower2_f(fSlow46);
		float fSlow49 = 1.0f - fSlow48 * fConst12;
		float fSlow50 = 1.0f - fSlow48;
		float fSlow51 = 1.0f / fSlow50 * fSlow49 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_sitar_faustpower2_f(fSlow50) * Ffi_sitar_faustpower2_f(fSlow49) + -1.0f));
		float fSlow52 = std::exp(-(fConst53 / fSlow14));
		float fSlow53 = std::exp(-(fConst54 / fSlow14)) / fSlow52 + -1.0f;
		float fSlow54 = Ffi_sitar_faustpower2_f(fSlow52);
		float fSlow55 = 1.0f - fSlow54 * fConst12;
		float fSlow56 = 1.0f - fSlow54;
		float fSlow57 = 1.0f / fSlow56 * fSlow55 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_sitar_faustpower2_f(fSlow56) * Ffi_sitar_faustpower2_f(fSlow55) + -1.0f));
		float fSlow58 = std::exp(-(fConst60 / fSlow14));
		float fSlow59 = std::exp(-(fConst61 / fSlow14)) / fSlow58 + -1.0f;
		float fSlow60 = Ffi_sitar_faustpower2_f(fSlow58);
		float fSlow61 = 1.0f - fSlow60 * fConst12;
		float fSlow62 = 1.0f - fSlow60;
		float fSlow63 = 1.0f / fSlow62 * fSlow61 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_sitar_faustpower2_f(fSlow62) * Ffi_sitar_faustpower2_f(fSlow61) + -1.0f));
		float fSlow64 = 0.525f / std::sqrt(2.0f * fSlow14);
		float fSlow65 = 8.0f * fSlow9;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			fRec0[0] = fConst1 * (fRec0[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0));
			float fTemp0 = 1.0f - fRec0[0] - fSlow0;
			iRec2[0] = 1103515245 * iRec2[1] + 12345;
			float fTemp1 = float(iRec2[0]);
			float fTemp2 = 2.3283064e-10f * fTemp1;
			fVec1[0] = fTemp2 + 1.0f;
			fRec3[0] = 0.9992f * (fRec3[1] + std::min<float>(3.4028235e+38f, fVec1[1] + (-1.0f - fTemp2)));
			float fTemp3 = fRec1[(IOTA0 - (int(std::min<float>(4096.0f, std::max<float>(0.0f, fSlow2 * (fRec3[0] + fTemp2 + 1.0f)))) + 1)) & 8191];
			fVec2[0] = fSlow3 * fTemp3;
			fVec3[0] = fSlow4;
			iRec4[0] = iSlow5 * (iRec4[1] + 1);
			fRec5[0] = fSlow6 + fRec5[1] * float(fVec3[1] >= fSlow4);
			fRec1[IOTA0 & 8191] = fSlow8 * fTemp3 + fSlow7 * fTemp1 * std::max<float>(0.0f, std::min<float>(fConst4 * fRec5[0], 1.0f) * (1.0f - fConst3 * float(iRec4[0]))) - 0.00990099f * fVec2[1];
			float fTemp4 = fRec1[IOTA0 & 8191];
			float fTemp5 = fRec1[(IOTA0 - iSlow12) & 8191];
			float fTemp6 = fSlow0 + fRec0[0];
			float fTemp7 = fSlow13 * fTemp6 * fTemp5;
			float fTemp8 = fRec10[1] - fRec16[1];
			fRec16[0] = fRec16[1] + fConst7 * fTemp8;
			float fRec17 = fRec16[1] + fConst6 * fTemp8;
			float fTemp9 = fSlow15 * (fRec10[1] + fSlow16 * fRec17);
			fVec4[0] = fTemp9;
			fRec18[0] = fSlow20 * (fRec18[1] + std::min<float>(3.4028235e+38f, fVec4[1] - fTemp9));
			fVec5[IOTA0 & 65535] = 0.35355338f * (fRec18[0] + fTemp9) + 1e-20f;
			float fTemp10 = fVec5[(IOTA0 - iConst14) & 65535] + fTemp7 - 0.6f * fRec14[1];
			fVec6[IOTA0 & 8191] = fTemp10;
			fRec14[0] = fVec6[(IOTA0 - iConst15) & 8191];
			float fRec15 = 0.6f * fTemp10;
			float fTemp11 = fSlow21 * fTemp4 * fTemp6;
			float fTemp12 = fRec6[1] - fRec21[1];
			fRec21[0] = fRec21[1] + fConst7 * fTemp12;
			float fRec22 = fRec21[1] + fConst6 * fTemp12;
			float fTemp13 = fSlow22 * (fRec6[1] + fSlow23 * fRec22);
			fVec7[0] = fTemp13;
			fRec23[0] = fSlow27 * (fRec23[1] + std::min<float>(3.4028235e+38f, fVec7[1] - fTemp13));
			fVec8[IOTA0 & 32767] = 0.35355338f * (fRec23[0] + fTemp13) + 1e-20f;
			float fTemp14 = fVec8[(IOTA0 - iConst21) & 32767] + fTemp11 - 0.6f * fRec19[1];
			fVec9[IOTA0 & 4095] = fTemp14;
			fRec19[0] = fVec9[(IOTA0 - iConst22) & 4095];
			float fRec20 = 0.6f * fTemp14;
			float fTemp15 = fRec20 + fRec15;
			float fTemp16 = fRec8[1] - fRec26[1];
			fRec26[0] = fRec26[1] + fConst7 * fTemp16;
			float fRec27 = fRec26[1] + fConst6 * fTemp16;
			float fTemp17 = fSlow28 * (fRec8[1] + fSlow29 * fRec27);
			fVec10[0] = fTemp17;
			fRec28[0] = fSlow33 * (fRec28[1] + std::min<float>(3.4028235e+38f, fVec10[1] - fTemp17));
			fVec11[IOTA0 & 32767] = 0.35355338f * (fRec28[0] + fTemp17) + 1e-20f;
			float fTemp18 = fVec11[(IOTA0 - iConst28) & 32767] - (fTemp11 + 0.6f * fRec24[1]);
			fVec12[IOTA0 & 8191] = fTemp18;
			fRec24[0] = fVec12[(IOTA0 - iConst29) & 8191];
			float fRec25 = 0.6f * fTemp18;
			float fTemp19 = fRec12[1] - fRec31[1];
			fRec31[0] = fRec31[1] + fConst7 * fTemp19;
			float fRec32 = fRec31[1] + fConst6 * fTemp19;
			float fTemp20 = fSlow34 * (fRec12[1] + fSlow35 * fRec32);
			fVec13[0] = fTemp20;
			fRec33[0] = fSlow39 * (fRec33[1] + std::min<float>(3.4028235e+38f, fVec13[1] - fTemp20));
			fVec14[IOTA0 & 32767] = 0.35355338f * (fRec33[0] + fTemp20) + 1e-20f;
			float fTemp21 = fVec14[(IOTA0 - iConst35) & 32767] - (fTemp7 + 0.6f * fRec29[1]);
			fVec15[IOTA0 & 4095] = fTemp21;
			fRec29[0] = fVec15[(IOTA0 - iConst36) & 4095];
			float fRec30 = 0.6f * fTemp21;
			float fTemp22 = fRec30 + fRec25 + fTemp15;
			float fTemp23 = fRec7[1] - fRec36[1];
			fRec36[0] = fRec36[1] + fConst7 * fTemp23;
			float fRec37 = fRec36[1] + fConst6 * fTemp23;
			float fTemp24 = fSlow40 * (fRec7[1] + fSlow41 * fRec37);
			fVec16[0] = fTemp24;
			fRec38[0] = fSlow45 * (fRec38[1] + std::min<float>(3.4028235e+38f, fVec16[1] - fTemp24));
			fVec17[IOTA0 & 65535] = 0.35355338f * (fRec38[0] + fTemp24) + 1e-20f;
			float fTemp25 = fVec17[(IOTA0 - iConst42) & 65535] + fTemp11 + 0.6f * fRec34[1];
			fVec18[IOTA0 & 8191] = fTemp25;
			fRec34[0] = fVec18[(IOTA0 - iConst43) & 8191];
			float fRec35 = -(0.6f * fTemp25);
			float fTemp26 = fRec11[1] - fRec41[1];
			fRec41[0] = fRec41[1] + fConst7 * fTemp26;
			float fRec42 = fRec41[1] + fConst6 * fTemp26;
			float fTemp27 = fSlow46 * (fRec11[1] + fSlow47 * fRec42);
			fVec19[0] = fTemp27;
			fRec43[0] = fSlow51 * (fRec43[1] + std::min<float>(3.4028235e+38f, fVec19[1] - fTemp27));
			fVec20[IOTA0 & 65535] = 0.35355338f * (fRec43[0] + fTemp27) + 1e-20f;
			float fTemp28 = fVec20[(IOTA0 - iConst49) & 65535] + fTemp7 + 0.6f * fRec39[1];
			fVec21[IOTA0 & 8191] = fTemp28;
			fRec39[0] = fVec21[(IOTA0 - iConst50) & 8191];
			float fRec40 = -(0.6f * fTemp28);
			float fTemp29 = fRec9[1] - fRec46[1];
			fRec46[0] = fRec46[1] + fConst7 * fTemp29;
			float fRec47 = fRec46[1] + fConst6 * fTemp29;
			float fTemp30 = fSlow52 * (fRec9[1] + fSlow53 * fRec47);
			fVec22[0] = fTemp30;
			fRec48[0] = fSlow57 * (fRec48[1] + std::min<float>(3.4028235e+38f, fVec22[1] - fTemp30));
			fVec23[IOTA0 & 65535] = 0.35355338f * (fRec48[0] + fTemp30) + 1e-20f;
			float fTemp31 = 0.6f * fRec44[1] + fVec23[(IOTA0 - iConst56) & 65535];
			fVec24[IOTA0 & 8191] = fTemp31 - fTemp11;
			fRec44[0] = fVec24[(IOTA0 - iConst57) & 8191];
			float fRec45 = 0.6f * (fTemp11 - fTemp31);
			float fTemp32 = fRec13[1] - fRec51[1];
			fRec51[0] = fRec51[1] + fConst7 * fTemp32;
			float fRec52 = fRec51[1] + fConst6 * fTemp32;
			float fTemp33 = fSlow58 * (fRec13[1] + fSlow59 * fRec52);
			fVec25[0] = fTemp33;
			fRec53[0] = fSlow63 * (fRec53[1] + std::min<float>(3.4028235e+38f, fVec25[1] - fTemp33));
			fVec26[IOTA0 & 65535] = 0.35355338f * (fRec53[0] + fTemp33) + 1e-20f;
			float fTemp34 = 0.6f * fRec49[1] + fVec26[(IOTA0 - iConst63) & 65535];
			fVec27[IOTA0 & 4095] = fTemp34 - fTemp7;
			fRec49[0] = fVec27[(IOTA0 - iConst64) & 4095];
			float fRec50 = 0.6f * (fTemp7 - fTemp34);
			fRec6[0] = fRec49[1] + fRec44[1] + fRec39[1] + fRec34[1] + fRec29[1] + fRec24[1] + fRec14[1] + fRec19[1] + fRec50 + fRec45 + fRec40 + fRec35 + fTemp22;
			fRec7[0] = fRec29[1] + fRec24[1] + fRec14[1] + fRec19[1] + fTemp22 - (fRec49[1] + fRec44[1] + fRec39[1] + fRec34[1] + fRec50 + fRec45 + fRec35 + fRec40);
			float fTemp35 = fRec25 + fRec30;
			fRec8[0] = fRec39[1] + fRec34[1] + fRec14[1] + fRec19[1] + fRec40 + fRec35 + fTemp15 - (fRec49[1] + fRec44[1] + fRec29[1] + fRec24[1] + fRec50 + fRec45 + fTemp35);
			fRec9[0] = fRec49[1] + fRec44[1] + fRec14[1] + fRec19[1] + fRec50 + fRec45 + fTemp15 - (fRec39[1] + fRec34[1] + fRec29[1] + fRec24[1] + fRec40 + fRec35 + fTemp35);
			float fTemp36 = fRec15 + fRec30;
			float fTemp37 = fRec20 + fRec25;
			fRec10[0] = fRec44[1] + fRec34[1] + fRec24[1] + fRec19[1] + fRec45 + fRec35 + fTemp37 - (fRec49[1] + fRec39[1] + fRec29[1] + fRec14[1] + fRec50 + fRec40 + fTemp36);
			fRec11[0] = fRec49[1] + fRec39[1] + fRec24[1] + fRec19[1] + fRec50 + fRec40 + fTemp37 - (fRec44[1] + fRec34[1] + fRec29[1] + fRec14[1] + fRec45 + fRec35 + fTemp36);
			float fTemp38 = fRec15 + fRec25;
			float fTemp39 = fRec20 + fRec30;
			fRec12[0] = fRec49[1] + fRec34[1] + fRec29[1] + fRec19[1] + fRec50 + fRec35 + fTemp39 - (fRec44[1] + fRec39[1] + fRec24[1] + fRec14[1] + fRec45 + fRec40 + fTemp38);
			fRec13[0] = fRec44[1] + fRec39[1] + fRec29[1] + fRec19[1] + fRec45 + fRec40 + fTemp39 - (fRec49[1] + fRec34[1] + fRec24[1] + fRec14[1] + fRec50 + fRec35 + fTemp38);
			output0[i0] = FAUSTFLOAT(fSlow64 * (fRec7[0] + fRec8[0]) + fSlow11 * fTemp4 * fTemp0);
			output1[i0] = FAUSTFLOAT(fSlow64 * (fRec7[0] - fRec8[0]) + fSlow65 * fTemp5 * fTemp0);
			fVec0[1] = fVec0[0];
			fRec0[1] = fRec0[0];
			IOTA0 = IOTA0 + 1;
			iRec2[1] = iRec2[0];
			fVec1[1] = fVec1[0];
			fRec3[1] = fRec3[0];
			fVec2[1] = fVec2[0];
			fVec3[1] = fVec3[0];
			iRec4[1] = iRec4[0];
			fRec5[1] = fRec5[0];
			fRec16[1] = fRec16[0];
			fVec4[1] = fVec4[0];
			fRec18[1] = fRec18[0];
			fRec14[1] = fRec14[0];
			fRec21[1] = fRec21[0];
			fVec7[1] = fVec7[0];
			fRec23[1] = fRec23[0];
			fRec19[1] = fRec19[0];
			fRec26[1] = fRec26[0];
			fVec10[1] = fVec10[0];
			fRec28[1] = fRec28[0];
			fRec24[1] = fRec24[0];
			fRec31[1] = fRec31[0];
			fVec13[1] = fVec13[0];
			fRec33[1] = fRec33[0];
			fRec29[1] = fRec29[0];
			fRec36[1] = fRec36[0];
			fVec16[1] = fVec16[0];
			fRec38[1] = fRec38[0];
			fRec34[1] = fRec34[0];
			fRec41[1] = fRec41[0];
			fVec19[1] = fVec19[0];
			fRec43[1] = fRec43[0];
			fRec39[1] = fRec39[0];
			fRec46[1] = fRec46[0];
			fVec22[1] = fVec22[0];
			fRec48[1] = fRec48[0];
			fRec44[1] = fRec44[0];
			fRec51[1] = fRec51[0];
			fVec25[1] = fVec25[0];
			fRec53[1] = fRec53[0];
			fRec49[1] = fRec49[0];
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
dsp* makeFfi_sitar()    { return new Ffi_sitar(); }
namespace inFfi_bass
{
using namespace stk_bass;

/* link with : "" */
class Ffi_bassSIG0 {
  private:
	int iVec4[2];
	int iRec14[2];
  public:
	int getNumInputsFfi_bassSIG0() {
		return 0;
	}
	int getNumOutputsFfi_bassSIG0() {
		return 1;
	}
	void instanceInitFfi_bassSIG0(int sample_rate) {
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iVec4[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec14[l17] = 0;
		}
	}
	void fillFfi_bassSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec4[0] = 1;
			iRec14[0] = (iVec4[1] + iRec14[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec14[0]));
			iVec4[1] = iVec4[0];
			iRec14[1] = iRec14[0];
		}
	}
};
static Ffi_bassSIG0* newFfi_bassSIG0() { return (Ffi_bassSIG0*)new Ffi_bassSIG0(); }
static void deleteFfi_bassSIG0(Ffi_bassSIG0* dsp) { delete dsp; }
static float Ffi_bass_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Ffi_bassSIG0[65536];
class Ffi_bass : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	int iVec1[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec0[2];
	FAUSTFLOAT fButton0;
	int iRec3[2];
	float fConst2;
	float fRec2[2];
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fHslider1;
	float fVec2[2];
	float fRec5[2];
	int IOTA0;
	float fRec7[2];
	float fConst3;
	float fRec6[2];
	float fVec3[2];
	FAUSTFLOAT fEntry1;
	float fRec13[2];
	float fRec12[2];
	float fRec11[2];
	float fRec10[2];
	float fRec9[2];
	float fRec8[2];
	FAUSTFLOAT fHslider2;
	float fVec5[2];
	float fRec17[2];
	float fConst4;
	int iRec15[2];
	int iRec16[2];
	float fRec23[2];
	float fRec22[2];
	float fRec21[2];
	float fRec20[2];
	float fRec19[2];
	float fRec18[2];
	float fVec6[2];
	float fRec4[2];
	int iRec26[2];
	FAUSTFLOAT fHslider3;
	float fConst5;
	FAUSTFLOAT fEntry2;
	float fRec27[2];
	float fVec7[2];
	float fConst6;
	float fRec28[2];
	float fRec25[2];
	float fRec24[2];
	float fRec1[8192];
	int iConst10;
	int iVec8[2];
	float fConst14;
	float fConst16;
	float fConst17;
	float fVec9[2];
	float fConst18;
	float fConst19;
	float fConst20;
	float fConst21;
	float fRec29[2];
	float fRec30[2];
	float fConst22;
	float fVec10[8192];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fConst23;
	float fConst25;
	float fConst26;
	float fRec42[2];
	FAUSTFLOAT fHslider6;
	float fConst29;
	float fConst30;
	float fVec11[2];
	float fConst31;
	float fRec44[2];
	float fVec12[65536];
	int iConst33;
	float fVec13[8192];
	int iConst34;
	float fRec40[2];
	float fRec47[2];
	float fConst37;
	float fConst38;
	float fVec14[2];
	float fRec49[2];
	float fVec15[32768];
	int iConst40;
	float fVec16[4096];
	int iConst41;
	float fRec45[2];
	float fRec52[2];
	float fConst44;
	float fConst45;
	float fVec17[2];
	float fRec54[2];
	float fVec18[32768];
	int iConst47;
	float fVec19[8192];
	int iConst48;
	float fRec50[2];
	float fRec57[2];
	float fConst51;
	float fConst52;
	float fVec20[2];
	float fRec59[2];
	float fVec21[32768];
	int iConst54;
	float fVec22[4096];
	int iConst55;
	float fRec55[2];
	float fRec62[2];
	float fConst58;
	float fConst59;
	float fVec23[2];
	float fRec64[2];
	float fVec24[65536];
	int iConst61;
	float fVec25[8192];
	int iConst62;
	float fRec60[2];
	float fRec67[2];
	float fConst65;
	float fConst66;
	float fVec26[2];
	float fRec69[2];
	float fVec27[65536];
	int iConst68;
	float fVec28[8192];
	int iConst69;
	float fRec65[2];
	float fRec72[2];
	float fConst72;
	float fConst73;
	float fVec29[2];
	float fRec74[2];
	float fVec30[65536];
	int iConst75;
	float fVec31[8192];
	int iConst76;
	float fRec70[2];
	float fRec77[2];
	float fConst79;
	float fConst80;
	float fVec32[2];
	float fRec79[2];
	float fVec33[65536];
	int iConst82;
	float fVec34[4096];
	int iConst83;
	float fRec75[2];
	float fRec32[2];
	float fRec33[2];
	float fRec34[2];
	float fRec35[2];
	float fRec36[2];
	float fRec37[2];
	float fRec38[2];
	float fRec39[2];
 public:
	Ffi_bass() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffi_bassSIG0* sig0 = newFfi_bassSIG0();
		sig0->instanceInitFfi_bassSIG0(sample_rate);
		sig0->fillFfi_bassSIG0(65536, ftbl0Ffi_bassSIG0);
		deleteFfi_bassSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f - 44.1f / fConst0;
		fConst2 = std::exp(-(1.4e+02f / fConst0));
		fConst3 = std::exp(-(7e+02f / fConst0));
		fConst4 = 1.0f / fConst0;
		fConst5 = 3.5f / fConst0;
		fConst6 = std::exp(-(3.5e+02f / fConst0));
		float fConst7 = 339.292f / fConst0;
		float fConst8 = 3.988f * Ffi_bass_faustpower2_f(std::cos(fConst7)) + 9e-06f;
		float fConst9 = 3.988f * Ffi_bass_faustpower2_f(std::sin(fConst7)) + 9e-06f;
		iConst10 = fConst9 > fConst8;
		float fConst11 = std::max<float>(((iConst10) ? fConst8 : fConst9), 1.4210855e-14f);
		float fConst12 = std::max<float>(((iConst10) ? fConst9 : fConst8), 1.4210855e-14f);
		float fConst13 = std::min<float>(3.4028235e+38f, 1.0f / fConst12);
		fConst14 = std::sqrt(fConst13 * fConst11);
		float fConst15 = fConst13 * std::min<float>(3.4028235e+38f, 1.0f / fConst14);
		fConst16 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(0.011982f * fConst15), 0.0f));
		fConst17 = std::min<float>(3.4028235e+38f, 1.0f / fConst16);
		fConst18 = fConst14 * fConst16;
		fConst19 = fConst15 * (fConst11 + 0.011982f);
		fConst20 = fConst12 * fConst14;
		fConst21 = float(1 - 2 * iConst10);
		fConst22 = fConst15 * fConst17;
		fConst23 = 0.5f * fConst0;
		float fConst24 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst25 = fConst24 * std::min<float>(3.4028235e+38f, 1.0f / (fConst24 + 1.0f));
		fConst26 = 2.0f * fConst25;
		float fConst27 = std::floor(0.174713f * fConst0 + 0.5f);
		float fConst28 = fConst27 / fConst0;
		fConst29 = 3.4538777f * fConst28;
		fConst30 = 2.3025851f * fConst28;
		fConst31 = ((6e+03f > (0.49f * fConst0)) ? -1.0f : std::cos(37699.113f / fConst0));
		float fConst32 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst33 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst27 + (-1.0f - fConst32))));
		iConst34 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst32 + -1.0f)));
		float fConst35 = std::floor(0.153129f * fConst0 + 0.5f);
		float fConst36 = fConst35 / fConst0;
		fConst37 = 3.4538777f * fConst36;
		fConst38 = 2.3025851f * fConst36;
		float fConst39 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst40 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst35 + (-1.0f - fConst39))));
		iConst41 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst39 + -1.0f)));
		float fConst42 = std::floor(0.127837f * fConst0 + 0.5f);
		float fConst43 = fConst42 / fConst0;
		fConst44 = 3.4538777f * fConst43;
		fConst45 = 2.3025851f * fConst43;
		float fConst46 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst47 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst42 + (-1.0f - fConst46))));
		iConst48 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst46 + -1.0f)));
		float fConst49 = std::floor(0.125f * fConst0 + 0.5f);
		float fConst50 = fConst49 / fConst0;
		fConst51 = 3.4538777f * fConst50;
		fConst52 = 2.3025851f * fConst50;
		float fConst53 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst54 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst49 + (-1.0f - fConst53))));
		iConst55 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst53 + -1.0f)));
		float fConst56 = std::floor(0.210389f * fConst0 + 0.5f);
		float fConst57 = fConst56 / fConst0;
		fConst58 = 3.4538777f * fConst57;
		fConst59 = 2.3025851f * fConst57;
		float fConst60 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst61 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst56 + (-1.0f - fConst60))));
		iConst62 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst60 + -1.0f)));
		float fConst63 = std::floor(0.192303f * fConst0 + 0.5f);
		float fConst64 = fConst63 / fConst0;
		fConst65 = 3.4538777f * fConst64;
		fConst66 = 2.3025851f * fConst64;
		float fConst67 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst68 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst63 + (-1.0f - fConst67))));
		iConst69 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst67 + -1.0f)));
		float fConst70 = std::floor(0.256891f * fConst0 + 0.5f);
		float fConst71 = fConst70 / fConst0;
		fConst72 = 3.4538777f * fConst71;
		fConst73 = 2.3025851f * fConst71;
		float fConst74 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst75 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst70 + (-1.0f - fConst74))));
		iConst76 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst74 + -1.0f)));
		float fConst77 = std::floor(0.219991f * fConst0 + 0.5f);
		float fConst78 = fConst77 / fConst0;
		fConst79 = 3.4538777f * fConst78;
		fConst80 = 2.3025851f * fConst78;
		float fConst81 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst82 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst77 + (-1.0f - fConst81))));
		iConst83 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst81 + -1.0f)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.137f);
		fButton0 = FAUSTFLOAT(0.0f);
		fEntry0 = FAUSTFLOAT(1.2e+02f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fEntry1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.15f);
		fEntry2 = FAUSTFLOAT(1.0f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(0.5f);
		fHslider6 = FAUSTFLOAT(0.72f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec3[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec5[l6] = 0.0f;
		}
		IOTA0 = 0;
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec7[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec6[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fVec3[l9] = 0.0f;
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
			fRec8[l15] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fVec5[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec17[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec15[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec16[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec23[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec22[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec21[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec20[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec19[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec18[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fVec6[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec4[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			iRec26[l30] = 0;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec27[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fVec7[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec28[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec25[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec24[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 8192; l36 = l36 + 1) {
			fRec1[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			iVec8[l37] = 0;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fVec9[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec29[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec30[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 8192; l41 = l41 + 1) {
			fVec10[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec42[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fVec11[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec44[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 65536; l45 = l45 + 1) {
			fVec12[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 8192; l46 = l46 + 1) {
			fVec13[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec40[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec47[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fVec14[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec49[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 32768; l51 = l51 + 1) {
			fVec15[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 4096; l52 = l52 + 1) {
			fVec16[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec45[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec52[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fVec17[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec54[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 32768; l57 = l57 + 1) {
			fVec18[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 8192; l58 = l58 + 1) {
			fVec19[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec50[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec57[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fVec20[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec59[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 32768; l63 = l63 + 1) {
			fVec21[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 4096; l64 = l64 + 1) {
			fVec22[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec55[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec62[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fVec23[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec64[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 65536; l69 = l69 + 1) {
			fVec24[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 8192; l70 = l70 + 1) {
			fVec25[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec60[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec67[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fVec26[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec69[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 65536; l75 = l75 + 1) {
			fVec27[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 8192; l76 = l76 + 1) {
			fVec28[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec65[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec72[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fVec29[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec74[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 65536; l81 = l81 + 1) {
			fVec30[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 8192; l82 = l82 + 1) {
			fVec31[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec70[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec77[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fVec32[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec79[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 65536; l87 = l87 + 1) {
			fVec33[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 4096; l88 = l88 + 1) {
			fVec34[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec75[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec32[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec33[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec34[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec35[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec36[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fRec37[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			fRec38[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			fRec39[l97] = 0.0f;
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
	virtual Ffi_bass* clone() {
		return new Ffi_bass();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("Bass");
		ui_interface->openHorizontalBox("Basic_Parameters");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "tooltip", "Tone frequency");
		ui_interface->declare(&fEntry0, "unit", "Hz");
		ui_interface->addNumEntry("freq", &fEntry0, FAUSTFLOAT(1.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fEntry2, "1", "");
		ui_interface->declare(&fEntry2, "tooltip", "Gain (value between 0 and 1)");
		ui_interface->addNumEntry("gain", &fEntry2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fButton0, "1", "");
		ui_interface->declare(&fButton0, "tooltip", "noteOn = 1, noteOff = 0");
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Nonlinear_Filter_Parameters");
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "tooltip", "Frequency of the sine wave for the modulation of theta (works if Modulation Type=3)");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Modulation_Frequency", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fEntry1, "3", "");
		ui_interface->declare(&fEntry1, "tooltip", "0=theta is modulated by the incoming signal; 1=theta is modulated by the averaged incoming signal; 2=theta is modulated by the squared incoming signal; 3=theta is modulated by a sine wave of frequency freqMod; 4=theta is modulated by a sine wave of frequency freq;");
		ui_interface->addNumEntry("Modulation_Type", &fEntry1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "tooltip", "Nonlinearity factor (value between 0 and 1)");
		ui_interface->addHorizontalSlider("Nonlinearity", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Physical_Parameters");
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Touch_Length", &fHslider3, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Reverb");
		ui_interface->addHorizontalSlider("reverbGain", &fHslider0, FAUSTFLOAT(0.137f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("roomSize", &fHslider6, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Spat");
		ui_interface->addHorizontalSlider("pan angle", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("spatial width", &fHslider5, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fButton0);
		int iSlow2 = fSlow1 < 1.0f;
		int iSlow3 = iSlow2 > 0;
		int iSlow4 = iSlow2 < 1;
		float fSlow5 = float(iSlow2);
		float fSlow6 = float(fEntry0);
		float fSlow7 = float(int(17.31234f * (std::log(fSlow6) + -6.086775f) + 69.5f));
		float fSlow8 = getValueBassLoopFiltera1(fSlow7);
		float fSlow9 = float(fHslider1);
		int iSlow10 = fSlow1 > 0.0f;
		float fSlow11 = fConst0 / fSlow6;
		float fSlow12 = float(fEntry1);
		float fSlow13 = 3.1415927f * float(fSlow12 == 2.0f);
		float fSlow14 = 1.5707964f * float(fSlow12 == 1.0f);
		float fSlow15 = 3.1415927f * float(fSlow12 == 0.0f);
		float fSlow16 = float(fSlow12 < 3.0f);
		float fSlow17 = float(fHslider2);
		float fSlow18 = float(fSlow12 != 4.0f);
		float fSlow19 = fSlow6 * float(fSlow12 == 4.0f);
		float fSlow20 = float(fSlow12 >= 3.0f);
		float fSlow21 = getValueBassLoopFilterb1(fSlow7);
		float fSlow22 = getValueBassLoopFilterb0(fSlow7);
		float fSlow23 = std::exp(-(fConst5 / float(fHslider3)));
		float fSlow24 = float(fEntry2);
		float fSlow25 = float(fHslider4);
		float fSlow26 = 1.0f - fSlow25;
		float fSlow27 = 4.0f * fSlow26;
		int iSlow28 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst23 * (float(fHslider5) / fSlow6))));
		float fSlow29 = 1.2f * fSlow25;
		float fSlow30 = float(fHslider6);
		float fSlow31 = std::exp(-(fConst29 / fSlow30));
		float fSlow32 = std::exp(-(fConst30 / fSlow30)) / fSlow31 + -1.0f;
		float fSlow33 = Ffi_bass_faustpower2_f(fSlow31);
		float fSlow34 = 1.0f - fSlow33 * fConst31;
		float fSlow35 = 1.0f - fSlow33;
		float fSlow36 = 1.0f / fSlow35 * fSlow34 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_bass_faustpower2_f(fSlow35) * Ffi_bass_faustpower2_f(fSlow34) + -1.0f));
		float fSlow37 = 1.2f * fSlow26;
		float fSlow38 = std::exp(-(fConst37 / fSlow30));
		float fSlow39 = std::exp(-(fConst38 / fSlow30)) / fSlow38 + -1.0f;
		float fSlow40 = Ffi_bass_faustpower2_f(fSlow38);
		float fSlow41 = 1.0f - fSlow40 * fConst31;
		float fSlow42 = 1.0f - fSlow40;
		float fSlow43 = 1.0f / fSlow42 * fSlow41 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_bass_faustpower2_f(fSlow42) * Ffi_bass_faustpower2_f(fSlow41) + -1.0f));
		float fSlow44 = std::exp(-(fConst44 / fSlow30));
		float fSlow45 = std::exp(-(fConst45 / fSlow30)) / fSlow44 + -1.0f;
		float fSlow46 = Ffi_bass_faustpower2_f(fSlow44);
		float fSlow47 = 1.0f - fSlow46 * fConst31;
		float fSlow48 = 1.0f - fSlow46;
		float fSlow49 = 1.0f / fSlow48 * fSlow47 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_bass_faustpower2_f(fSlow48) * Ffi_bass_faustpower2_f(fSlow47) + -1.0f));
		float fSlow50 = std::exp(-(fConst51 / fSlow30));
		float fSlow51 = std::exp(-(fConst52 / fSlow30)) / fSlow50 + -1.0f;
		float fSlow52 = Ffi_bass_faustpower2_f(fSlow50);
		float fSlow53 = 1.0f - fSlow52 * fConst31;
		float fSlow54 = 1.0f - fSlow52;
		float fSlow55 = 1.0f / fSlow54 * fSlow53 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_bass_faustpower2_f(fSlow54) * Ffi_bass_faustpower2_f(fSlow53) + -1.0f));
		float fSlow56 = std::exp(-(fConst58 / fSlow30));
		float fSlow57 = std::exp(-(fConst59 / fSlow30)) / fSlow56 + -1.0f;
		float fSlow58 = Ffi_bass_faustpower2_f(fSlow56);
		float fSlow59 = 1.0f - fSlow58 * fConst31;
		float fSlow60 = 1.0f - fSlow58;
		float fSlow61 = 1.0f / fSlow60 * fSlow59 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_bass_faustpower2_f(fSlow60) * Ffi_bass_faustpower2_f(fSlow59) + -1.0f));
		float fSlow62 = std::exp(-(fConst65 / fSlow30));
		float fSlow63 = std::exp(-(fConst66 / fSlow30)) / fSlow62 + -1.0f;
		float fSlow64 = Ffi_bass_faustpower2_f(fSlow62);
		float fSlow65 = 1.0f - fSlow64 * fConst31;
		float fSlow66 = 1.0f - fSlow64;
		float fSlow67 = 1.0f / fSlow66 * fSlow65 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_bass_faustpower2_f(fSlow66) * Ffi_bass_faustpower2_f(fSlow65) + -1.0f));
		float fSlow68 = std::exp(-(fConst72 / fSlow30));
		float fSlow69 = std::exp(-(fConst73 / fSlow30)) / fSlow68 + -1.0f;
		float fSlow70 = Ffi_bass_faustpower2_f(fSlow68);
		float fSlow71 = 1.0f - fSlow70 * fConst31;
		float fSlow72 = 1.0f - fSlow70;
		float fSlow73 = 1.0f / fSlow72 * fSlow71 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_bass_faustpower2_f(fSlow72) * Ffi_bass_faustpower2_f(fSlow71) + -1.0f));
		float fSlow74 = std::exp(-(fConst79 / fSlow30));
		float fSlow75 = std::exp(-(fConst80 / fSlow30)) / fSlow74 + -1.0f;
		float fSlow76 = Ffi_bass_faustpower2_f(fSlow74);
		float fSlow77 = 1.0f - fSlow76 * fConst31;
		float fSlow78 = 1.0f - fSlow76;
		float fSlow79 = 1.0f / fSlow78 * fSlow77 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_bass_faustpower2_f(fSlow78) * Ffi_bass_faustpower2_f(fSlow77) + -1.0f));
		float fSlow80 = 0.525f / std::sqrt(2.0f * fSlow30);
		float fSlow81 = 4.0f * fSlow25;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iVec1[0] = 1;
			fRec0[0] = fConst1 * (fRec0[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0));
			float fTemp0 = 1.0f - fRec0[0] - fSlow0;
			iRec3[0] = iSlow2 * iRec3[1] + 1;
			float fTemp1 = float(iRec3[0] + -1);
			int iTemp2 = (fTemp1 < 2.0f) & iSlow3;
			float fTemp3 = float(iTemp2);
			float fTemp4 = 0.030197384f * fTemp3 + fConst2 * float((fTemp1 >= 2.0f) | iSlow4);
			fRec2[0] = fRec2[1] * fTemp4 + (1.0f - fTemp4) * (fTemp3 + 0.9f * float(iTemp2 < 1));
			fVec2[0] = fSlow9;
			fRec5[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec2[1] - fSlow9) + fRec5[1]);
			fRec7[0] = fSlow1 * fRec7[1] + 1.0f;
			float fTemp5 = fRec7[0] + -1.0f;
			int iTemp6 = (fTemp5 < 2.0f) & iSlow10;
			float fTemp7 = float(iTemp6 < 1);
			float fTemp8 = float((fTemp5 >= 2.0f) | iSlow2);
			float fTemp9 = float(iTemp6);
			float fTemp10 = 0.030197384f * fTemp9;
			float fTemp11 = fTemp10 + fConst3 * fTemp8;
			fRec6[0] = fRec6[1] * fTemp11 + fSlow11 * (1.0f - fTemp11) * fTemp7;
			float fTemp12 = std::max<float>(0.0f, fRec6[0]);
			int iTemp13 = int(std::min<float>(4097.0f, fTemp12));
			float fTemp14 = std::floor(fTemp12);
			float fTemp15 = fRec1[(IOTA0 - (std::min<int>(4097, std::max<int>(0, iTemp13)) + 1)) & 8191] * (fTemp14 + (1.0f - fTemp12)) + (fTemp12 - fTemp14) * fRec1[(IOTA0 - (std::min<int>(4097, std::max<int>(0, iTemp13 + 1)) + 1)) & 8191];
			fVec3[0] = fTemp15;
			float fTemp16 = fSlow9 + fRec5[0];
			float fTemp17 = fTemp16 * (fSlow15 * fTemp15 + fSlow14 * (fTemp15 + fVec3[1]) + fSlow13 * Ffi_bass_faustpower2_f(fTemp15));
			float fTemp18 = std::cos(fTemp17);
			float fTemp19 = std::sin(fTemp17);
			float fTemp20 = fTemp15 * fTemp18 - fTemp19 * fRec8[1];
			float fTemp21 = fTemp18 * fTemp20 - fTemp19 * fRec9[1];
			float fTemp22 = fTemp18 * fTemp21 - fTemp19 * fRec10[1];
			float fTemp23 = fTemp18 * fTemp22 - fTemp19 * fRec11[1];
			float fTemp24 = fTemp18 * fTemp23 - fTemp19 * fRec12[1];
			fRec13[0] = fTemp18 * fTemp24 - fTemp19 * fRec13[1];
			fRec12[0] = fTemp19 * fTemp24 + fTemp18 * fRec13[1];
			fRec11[0] = fTemp19 * fTemp23 + fTemp18 * fRec12[1];
			fRec10[0] = fTemp19 * fTemp22 + fTemp18 * fRec11[1];
			fRec9[0] = fTemp19 * fTemp21 + fTemp18 * fRec10[1];
			fRec8[0] = fTemp19 * fTemp20 + fTemp18 * fRec9[1];
			int iTemp25 = 1 - iVec1[1];
			fVec5[0] = fSlow17;
			fRec17[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec5[1] - fSlow17) + fRec17[1]);
			float fTemp26 = fConst4 * (fSlow19 + fSlow18 * (fSlow17 + fRec17[0]));
			float fTemp27 = 1.0737418e+09f * (fTemp26 - std::rint(fTemp26));
			float fTemp28 = std::floor(fTemp27);
			int iTemp29 = iRec16[1] + int(16777216.0f * (fTemp27 - fTemp28));
			iRec15[0] = ((iTemp25) ? 0 : (iRec15[1] + int(fTemp28) + (iTemp29 >> 24)) & 1073741823);
			iRec16[0] = ((iTemp25) ? 0 : iTemp29 & 16777215);
			float fTemp30 = 3.1415927f * fTemp16 * ftbl0Ffi_bassSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec15[0] >> 6)), 65535))];
			float fTemp31 = std::cos(fTemp30);
			float fTemp32 = std::sin(fTemp30);
			float fTemp33 = fTemp15 * fTemp31 - fTemp32 * fRec18[1];
			float fTemp34 = fTemp31 * fTemp33 - fTemp32 * fRec19[1];
			float fTemp35 = fTemp31 * fTemp34 - fTemp32 * fRec20[1];
			float fTemp36 = fTemp31 * fTemp35 - fTemp32 * fRec21[1];
			float fTemp37 = fTemp31 * fTemp36 - fTemp32 * fRec22[1];
			fRec23[0] = fTemp31 * fTemp37 - fTemp32 * fRec23[1];
			fRec22[0] = fTemp32 * fTemp37 + fTemp31 * fRec23[1];
			fRec21[0] = fTemp32 * fTemp36 + fTemp31 * fRec22[1];
			fRec20[0] = fTemp32 * fTemp35 + fTemp31 * fRec21[1];
			fRec19[0] = fTemp32 * fTemp34 + fTemp31 * fRec20[1];
			fRec18[0] = fTemp32 * fTemp33 + fTemp31 * fRec19[1];
			float fTemp38 = fSlow20 * (fTemp15 * fTemp32 + fRec18[1] * fTemp31) + fSlow16 * (fTemp16 * (fTemp15 * fTemp19 + fRec8[1] * fTemp18) + fTemp15 * (1.0f - fRec5[0] - fSlow9));
			fVec6[0] = fTemp38;
			fRec4[0] = fSlow22 * fTemp38 + fSlow21 * fVec6[1] - fSlow8 * fRec4[1];
			iRec26[0] = 1103515245 * iRec26[1] + 12345;
			float fTemp39 = fTemp10 + fSlow23 * fTemp8;
			fRec27[0] = fRec27[1] * fTemp39 + fSlow24 * fTemp9 * (1.0f - fTemp39);
			float fTemp40 = fRec27[0] * float(iRec26[0]);
			fVec7[0] = fTemp40;
			float fTemp41 = fTemp10 + fConst6 * fTemp8;
			fRec28[0] = fRec28[1] * fTemp41 - (1.0f - fTemp41) * (0.5f * fTemp9 + 0.985f * fTemp7);
			fRec25[0] = 1.6298145e-11f * (fTemp40 * (fRec28[0] + 1.0f) - fRec28[0] * fVec7[1]) + 0.965f * fRec25[1];
			fRec24[0] = 0.035f * fRec25[0] + 0.965f * fRec24[1];
			fRec1[IOTA0 & 8191] = fRec24[0] + fRec4[0] * (fSlow1 + fSlow5 * fRec2[0]);
			float fTemp42 = fRec1[IOTA0 & 8191];
			iVec8[0] = iConst10;
			int iTemp43 = iConst10 != iVec8[1];
			fVec9[0] = fConst17;
			float fTemp44 = ((iTemp43) ? -(fConst18 * fRec29[1] * fVec9[1]) : fRec30[1]);
			float fTemp45 = ((iTemp43) ? -(fConst18 * fVec9[1] * fRec30[1]) : fRec29[1]);
			float fTemp46 = fConst20 * (fTemp42 * fConst16 - (fConst19 * fTemp45 + fTemp44));
			fRec29[0] = fConst21 * (fTemp45 + 0.5f * fTemp46);
			float fTemp47 = fTemp45 + 0.25f * fTemp46;
			fRec30[0] = fConst21 * (fTemp44 + 2.0f * fConst14 * fTemp47);
			float fRec31 = 0.011982f * fConst22 * fTemp47;
			float fTemp48 = 1.5f * fRec31 + 0.5f * fTemp42;
			fVec10[IOTA0 & 8191] = fTemp48;
			float fTemp49 = fVec10[(IOTA0 - iSlow28) & 8191];
			float fTemp50 = fSlow0 + fRec0[0];
			float fTemp51 = fSlow29 * fTemp50 * fTemp49;
			float fTemp52 = fRec36[1] - fRec42[1];
			fRec42[0] = fRec42[1] + fConst26 * fTemp52;
			float fRec43 = fRec42[1] + fConst25 * fTemp52;
			float fTemp53 = fSlow31 * (fRec36[1] + fSlow32 * fRec43);
			fVec11[0] = fTemp53;
			fRec44[0] = fSlow36 * (fRec44[1] + std::min<float>(3.4028235e+38f, fVec11[1] - fTemp53));
			fVec12[IOTA0 & 65535] = 0.35355338f * (fRec44[0] + fTemp53) + 1e-20f;
			float fTemp54 = fVec12[(IOTA0 - iConst33) & 65535] + fTemp51 - 0.6f * fRec40[1];
			fVec13[IOTA0 & 8191] = fTemp54;
			fRec40[0] = fVec13[(IOTA0 - iConst34) & 8191];
			float fRec41 = 0.6f * fTemp54;
			float fTemp55 = fSlow37 * fTemp50 * fTemp48;
			float fTemp56 = fRec32[1] - fRec47[1];
			fRec47[0] = fRec47[1] + fConst26 * fTemp56;
			float fRec48 = fRec47[1] + fConst25 * fTemp56;
			float fTemp57 = fSlow38 * (fRec32[1] + fSlow39 * fRec48);
			fVec14[0] = fTemp57;
			fRec49[0] = fSlow43 * (fRec49[1] + std::min<float>(3.4028235e+38f, fVec14[1] - fTemp57));
			fVec15[IOTA0 & 32767] = 0.35355338f * (fRec49[0] + fTemp57) + 1e-20f;
			float fTemp58 = fVec15[(IOTA0 - iConst40) & 32767] + fTemp55 - 0.6f * fRec45[1];
			fVec16[IOTA0 & 4095] = fTemp58;
			fRec45[0] = fVec16[(IOTA0 - iConst41) & 4095];
			float fRec46 = 0.6f * fTemp58;
			float fTemp59 = fRec46 + fRec41;
			float fTemp60 = fRec34[1] - fRec52[1];
			fRec52[0] = fRec52[1] + fConst26 * fTemp60;
			float fRec53 = fRec52[1] + fConst25 * fTemp60;
			float fTemp61 = fSlow44 * (fRec34[1] + fSlow45 * fRec53);
			fVec17[0] = fTemp61;
			fRec54[0] = fSlow49 * (fRec54[1] + std::min<float>(3.4028235e+38f, fVec17[1] - fTemp61));
			fVec18[IOTA0 & 32767] = 0.35355338f * (fRec54[0] + fTemp61) + 1e-20f;
			float fTemp62 = fVec18[(IOTA0 - iConst47) & 32767] - (fTemp55 + 0.6f * fRec50[1]);
			fVec19[IOTA0 & 8191] = fTemp62;
			fRec50[0] = fVec19[(IOTA0 - iConst48) & 8191];
			float fRec51 = 0.6f * fTemp62;
			float fTemp63 = fRec38[1] - fRec57[1];
			fRec57[0] = fRec57[1] + fConst26 * fTemp63;
			float fRec58 = fRec57[1] + fConst25 * fTemp63;
			float fTemp64 = fSlow50 * (fRec38[1] + fSlow51 * fRec58);
			fVec20[0] = fTemp64;
			fRec59[0] = fSlow55 * (fRec59[1] + std::min<float>(3.4028235e+38f, fVec20[1] - fTemp64));
			fVec21[IOTA0 & 32767] = 0.35355338f * (fRec59[0] + fTemp64) + 1e-20f;
			float fTemp65 = fVec21[(IOTA0 - iConst54) & 32767] - (fTemp51 + 0.6f * fRec55[1]);
			fVec22[IOTA0 & 4095] = fTemp65;
			fRec55[0] = fVec22[(IOTA0 - iConst55) & 4095];
			float fRec56 = 0.6f * fTemp65;
			float fTemp66 = fRec56 + fRec51 + fTemp59;
			float fTemp67 = fRec33[1] - fRec62[1];
			fRec62[0] = fRec62[1] + fConst26 * fTemp67;
			float fRec63 = fRec62[1] + fConst25 * fTemp67;
			float fTemp68 = fSlow56 * (fRec33[1] + fSlow57 * fRec63);
			fVec23[0] = fTemp68;
			fRec64[0] = fSlow61 * (fRec64[1] + std::min<float>(3.4028235e+38f, fVec23[1] - fTemp68));
			fVec24[IOTA0 & 65535] = 0.35355338f * (fRec64[0] + fTemp68) + 1e-20f;
			float fTemp69 = fVec24[(IOTA0 - iConst61) & 65535] + fTemp55 + 0.6f * fRec60[1];
			fVec25[IOTA0 & 8191] = fTemp69;
			fRec60[0] = fVec25[(IOTA0 - iConst62) & 8191];
			float fRec61 = -(0.6f * fTemp69);
			float fTemp70 = fRec37[1] - fRec67[1];
			fRec67[0] = fRec67[1] + fConst26 * fTemp70;
			float fRec68 = fRec67[1] + fConst25 * fTemp70;
			float fTemp71 = fSlow62 * (fRec37[1] + fSlow63 * fRec68);
			fVec26[0] = fTemp71;
			fRec69[0] = fSlow67 * (fRec69[1] + std::min<float>(3.4028235e+38f, fVec26[1] - fTemp71));
			fVec27[IOTA0 & 65535] = 0.35355338f * (fRec69[0] + fTemp71) + 1e-20f;
			float fTemp72 = fVec27[(IOTA0 - iConst68) & 65535] + fTemp51 + 0.6f * fRec65[1];
			fVec28[IOTA0 & 8191] = fTemp72;
			fRec65[0] = fVec28[(IOTA0 - iConst69) & 8191];
			float fRec66 = -(0.6f * fTemp72);
			float fTemp73 = fRec35[1] - fRec72[1];
			fRec72[0] = fRec72[1] + fConst26 * fTemp73;
			float fRec73 = fRec72[1] + fConst25 * fTemp73;
			float fTemp74 = fSlow68 * (fRec35[1] + fSlow69 * fRec73);
			fVec29[0] = fTemp74;
			fRec74[0] = fSlow73 * (fRec74[1] + std::min<float>(3.4028235e+38f, fVec29[1] - fTemp74));
			fVec30[IOTA0 & 65535] = 0.35355338f * (fRec74[0] + fTemp74) + 1e-20f;
			float fTemp75 = 0.6f * fRec70[1] + fVec30[(IOTA0 - iConst75) & 65535];
			fVec31[IOTA0 & 8191] = fTemp75 - fTemp55;
			fRec70[0] = fVec31[(IOTA0 - iConst76) & 8191];
			float fRec71 = 0.6f * (fTemp55 - fTemp75);
			float fTemp76 = fRec39[1] - fRec77[1];
			fRec77[0] = fRec77[1] + fConst26 * fTemp76;
			float fRec78 = fRec77[1] + fConst25 * fTemp76;
			float fTemp77 = fSlow74 * (fRec39[1] + fSlow75 * fRec78);
			fVec32[0] = fTemp77;
			fRec79[0] = fSlow79 * (fRec79[1] + std::min<float>(3.4028235e+38f, fVec32[1] - fTemp77));
			fVec33[IOTA0 & 65535] = 0.35355338f * (fRec79[0] + fTemp77) + 1e-20f;
			float fTemp78 = 0.6f * fRec75[1] + fVec33[(IOTA0 - iConst82) & 65535];
			fVec34[IOTA0 & 4095] = fTemp78 - fTemp51;
			fRec75[0] = fVec34[(IOTA0 - iConst83) & 4095];
			float fRec76 = 0.6f * (fTemp51 - fTemp78);
			fRec32[0] = fRec75[1] + fRec70[1] + fRec65[1] + fRec60[1] + fRec55[1] + fRec50[1] + fRec40[1] + fRec45[1] + fRec76 + fRec71 + fRec66 + fRec61 + fTemp66;
			fRec33[0] = fRec55[1] + fRec50[1] + fRec40[1] + fRec45[1] + fTemp66 - (fRec75[1] + fRec70[1] + fRec65[1] + fRec60[1] + fRec76 + fRec71 + fRec61 + fRec66);
			float fTemp79 = fRec51 + fRec56;
			fRec34[0] = fRec65[1] + fRec60[1] + fRec40[1] + fRec45[1] + fRec66 + fRec61 + fTemp59 - (fRec75[1] + fRec70[1] + fRec55[1] + fRec50[1] + fRec76 + fRec71 + fTemp79);
			fRec35[0] = fRec75[1] + fRec70[1] + fRec40[1] + fRec45[1] + fRec76 + fRec71 + fTemp59 - (fRec65[1] + fRec60[1] + fRec55[1] + fRec50[1] + fRec66 + fRec61 + fTemp79);
			float fTemp80 = fRec41 + fRec56;
			float fTemp81 = fRec46 + fRec51;
			fRec36[0] = fRec70[1] + fRec60[1] + fRec50[1] + fRec45[1] + fRec71 + fRec61 + fTemp81 - (fRec75[1] + fRec65[1] + fRec55[1] + fRec40[1] + fRec76 + fRec66 + fTemp80);
			fRec37[0] = fRec75[1] + fRec65[1] + fRec50[1] + fRec45[1] + fRec76 + fRec66 + fTemp81 - (fRec70[1] + fRec60[1] + fRec55[1] + fRec40[1] + fRec71 + fRec61 + fTemp80);
			float fTemp82 = fRec41 + fRec51;
			float fTemp83 = fRec46 + fRec56;
			fRec38[0] = fRec75[1] + fRec60[1] + fRec55[1] + fRec45[1] + fRec76 + fRec61 + fTemp83 - (fRec70[1] + fRec65[1] + fRec50[1] + fRec40[1] + fRec71 + fRec66 + fTemp82);
			fRec39[0] = fRec70[1] + fRec65[1] + fRec55[1] + fRec45[1] + fRec71 + fRec66 + fTemp83 - (fRec75[1] + fRec60[1] + fRec50[1] + fRec40[1] + fRec76 + fRec61 + fTemp82);
			output0[i0] = FAUSTFLOAT(fSlow80 * (fRec33[0] + fRec34[0]) + fSlow27 * fTemp48 * fTemp0);
			output1[i0] = FAUSTFLOAT(fSlow80 * (fRec33[0] - fRec34[0]) + fSlow81 * fTemp49 * fTemp0);
			fVec0[1] = fVec0[0];
			iVec1[1] = iVec1[0];
			fRec0[1] = fRec0[0];
			iRec3[1] = iRec3[0];
			fRec2[1] = fRec2[0];
			fVec2[1] = fVec2[0];
			fRec5[1] = fRec5[0];
			IOTA0 = IOTA0 + 1;
			fRec7[1] = fRec7[0];
			fRec6[1] = fRec6[0];
			fVec3[1] = fVec3[0];
			fRec13[1] = fRec13[0];
			fRec12[1] = fRec12[0];
			fRec11[1] = fRec11[0];
			fRec10[1] = fRec10[0];
			fRec9[1] = fRec9[0];
			fRec8[1] = fRec8[0];
			fVec5[1] = fVec5[0];
			fRec17[1] = fRec17[0];
			iRec15[1] = iRec15[0];
			iRec16[1] = iRec16[0];
			fRec23[1] = fRec23[0];
			fRec22[1] = fRec22[0];
			fRec21[1] = fRec21[0];
			fRec20[1] = fRec20[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			fVec6[1] = fVec6[0];
			fRec4[1] = fRec4[0];
			iRec26[1] = iRec26[0];
			fRec27[1] = fRec27[0];
			fVec7[1] = fVec7[0];
			fRec28[1] = fRec28[0];
			fRec25[1] = fRec25[0];
			fRec24[1] = fRec24[0];
			iVec8[1] = iVec8[0];
			fVec9[1] = fVec9[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec42[1] = fRec42[0];
			fVec11[1] = fVec11[0];
			fRec44[1] = fRec44[0];
			fRec40[1] = fRec40[0];
			fRec47[1] = fRec47[0];
			fVec14[1] = fVec14[0];
			fRec49[1] = fRec49[0];
			fRec45[1] = fRec45[0];
			fRec52[1] = fRec52[0];
			fVec17[1] = fVec17[0];
			fRec54[1] = fRec54[0];
			fRec50[1] = fRec50[0];
			fRec57[1] = fRec57[0];
			fVec20[1] = fVec20[0];
			fRec59[1] = fRec59[0];
			fRec55[1] = fRec55[0];
			fRec62[1] = fRec62[0];
			fVec23[1] = fVec23[0];
			fRec64[1] = fRec64[0];
			fRec60[1] = fRec60[0];
			fRec67[1] = fRec67[0];
			fVec26[1] = fVec26[0];
			fRec69[1] = fRec69[0];
			fRec65[1] = fRec65[0];
			fRec72[1] = fRec72[0];
			fVec29[1] = fVec29[0];
			fRec74[1] = fRec74[0];
			fRec70[1] = fRec70[0];
			fRec77[1] = fRec77[0];
			fVec32[1] = fVec32[0];
			fRec79[1] = fRec79[0];
			fRec75[1] = fRec75[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec39[1] = fRec39[0];
		}
	}
};
}
dsp* makeFfi_bass()    { return new inFfi_bass::Ffi_bass(); }
namespace inFfi_piano
{
using namespace stk_piano;

/* link with : "" */
static float Ffi_piano_faustpower2_f(float value) {
	return value * value;
}
class Ffi_piano : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	FAUSTFLOAT fEntry0;
	float fConst2;
	float fConst3;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fButton0;
	FAUSTFLOAT fHslider2;
	float fConst4;
	float fRec12[2];
	float fConst5;
	float fConst6;
	float fConst7;
	float fRec11[2];
	FAUSTFLOAT fEntry1;
	float fConst8;
	float fRec13[2];
	int iRec14[2];
	float fVec1[2];
	float fVec2[2];
	float fRec10[2];
	float fRec9[2];
	float fRec8[2];
	float fRec7[2];
	float fRec6[2];
	float fRec5[3];
	float fRec4[3];
	float fRec3[3];
	float fRec2[3];
	float fRec1[2];
	int IOTA0;
	float fRec25[2];
	float fRec24[2];
	float fRec23[2];
	float fRec22[2];
	float fRec21[2];
	float fVec3[2];
	float fRec26[2];
	float fVec4[2];
	FAUSTFLOAT fHslider3;
	float fRec20[2];
	float fRec19[2];
	float fRec18[8192];
	FAUSTFLOAT fHslider4;
	float fConst9;
	float fVec5[2];
	float fRec30[2];
	float fRec29[2];
	float fRec28[8192];
	float fVec6[2];
	float fRec27[2];
	float fRec15[2];
	float fRec16[2];
	float fConst10;
	float fRec31[3];
	float fConst11;
	float fVec7[8192];
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
	float fConst12;
	float fConst14;
	float fConst15;
	float fRec42[2];
	FAUSTFLOAT fHslider7;
	float fConst18;
	float fConst19;
	float fVec8[2];
	float fConst20;
	float fRec44[2];
	float fVec9[65536];
	int iConst22;
	float fVec10[8192];
	int iConst23;
	float fRec40[2];
	float fRec47[2];
	float fConst26;
	float fConst27;
	float fVec11[2];
	float fRec49[2];
	float fVec12[32768];
	int iConst29;
	float fVec13[4096];
	int iConst30;
	float fRec45[2];
	float fRec52[2];
	float fConst33;
	float fConst34;
	float fVec14[2];
	float fRec54[2];
	float fVec15[32768];
	int iConst36;
	float fVec16[8192];
	int iConst37;
	float fRec50[2];
	float fRec57[2];
	float fConst40;
	float fConst41;
	float fVec17[2];
	float fRec59[2];
	float fVec18[32768];
	int iConst43;
	float fVec19[4096];
	int iConst44;
	float fRec55[2];
	float fRec62[2];
	float fConst47;
	float fConst48;
	float fVec20[2];
	float fRec64[2];
	float fVec21[65536];
	int iConst50;
	float fVec22[8192];
	int iConst51;
	float fRec60[2];
	float fRec67[2];
	float fConst54;
	float fConst55;
	float fVec23[2];
	float fRec69[2];
	float fVec24[65536];
	int iConst57;
	float fVec25[8192];
	int iConst58;
	float fRec65[2];
	float fRec72[2];
	float fConst61;
	float fConst62;
	float fVec26[2];
	float fRec74[2];
	float fVec27[65536];
	int iConst64;
	float fVec28[8192];
	int iConst65;
	float fRec70[2];
	float fRec77[2];
	float fConst68;
	float fConst69;
	float fVec29[2];
	float fRec79[2];
	float fVec30[65536];
	int iConst71;
	float fVec31[4096];
	int iConst72;
	float fRec75[2];
	float fRec32[2];
	float fRec33[2];
	float fRec34[2];
	float fRec35[2];
	float fRec36[2];
	float fRec37[2];
	float fRec38[2];
	float fRec39[2];
 public:
	Ffi_piano() {}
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
		fConst1 = 1.0f - 44.1f / fConst0;
		fConst2 = 6.2831855f / fConst0;
		fConst3 = 0.05f / fConst0;
		fConst4 = 0.1f * fConst0;
		fConst5 = std::exp(-(0.5f / fConst0));
		fConst6 = 1e+01f / fConst0;
		fConst7 = std::exp(-(5.0f / fConst0));
		fConst8 = 7.0f / fConst0;
		fConst9 = 0.15915494f * fConst0;
		fConst10 = 1.0f / fConst0;
		fConst11 = 1.0f / Ffi_piano_faustpower2_f(fConst0);
		fConst12 = 0.5f * fConst0;
		float fConst13 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst14 = fConst13 * std::min<float>(3.4028235e+38f, 1.0f / (fConst13 + 1.0f));
		fConst15 = 2.0f * fConst14;
		float fConst16 = std::floor(0.174713f * fConst0 + 0.5f);
		float fConst17 = fConst16 / fConst0;
		fConst18 = 3.4538777f * fConst17;
		fConst19 = 2.3025851f * fConst17;
		fConst20 = ((6e+03f > (0.49f * fConst0)) ? -1.0f : std::cos(37699.113f / fConst0));
		float fConst21 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst22 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst16 + (-1.0f - fConst21))));
		iConst23 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst21 + -1.0f)));
		float fConst24 = std::floor(0.153129f * fConst0 + 0.5f);
		float fConst25 = fConst24 / fConst0;
		fConst26 = 3.4538777f * fConst25;
		fConst27 = 2.3025851f * fConst25;
		float fConst28 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst29 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst24 + (-1.0f - fConst28))));
		iConst30 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst28 + -1.0f)));
		float fConst31 = std::floor(0.127837f * fConst0 + 0.5f);
		float fConst32 = fConst31 / fConst0;
		fConst33 = 3.4538777f * fConst32;
		fConst34 = 2.3025851f * fConst32;
		float fConst35 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst36 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst31 + (-1.0f - fConst35))));
		iConst37 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst35 + -1.0f)));
		float fConst38 = std::floor(0.125f * fConst0 + 0.5f);
		float fConst39 = fConst38 / fConst0;
		fConst40 = 3.4538777f * fConst39;
		fConst41 = 2.3025851f * fConst39;
		float fConst42 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst43 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst38 + (-1.0f - fConst42))));
		iConst44 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst42 + -1.0f)));
		float fConst45 = std::floor(0.210389f * fConst0 + 0.5f);
		float fConst46 = fConst45 / fConst0;
		fConst47 = 3.4538777f * fConst46;
		fConst48 = 2.3025851f * fConst46;
		float fConst49 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst50 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst45 + (-1.0f - fConst49))));
		iConst51 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst49 + -1.0f)));
		float fConst52 = std::floor(0.192303f * fConst0 + 0.5f);
		float fConst53 = fConst52 / fConst0;
		fConst54 = 3.4538777f * fConst53;
		fConst55 = 2.3025851f * fConst53;
		float fConst56 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst57 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst52 + (-1.0f - fConst56))));
		iConst58 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst56 + -1.0f)));
		float fConst59 = std::floor(0.256891f * fConst0 + 0.5f);
		float fConst60 = fConst59 / fConst0;
		fConst61 = 3.4538777f * fConst60;
		fConst62 = 2.3025851f * fConst60;
		float fConst63 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst64 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst59 + (-1.0f - fConst63))));
		iConst65 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst63 + -1.0f)));
		float fConst66 = std::floor(0.219991f * fConst0 + 0.5f);
		float fConst67 = fConst66 / fConst0;
		fConst68 = 3.4538777f * fConst67;
		fConst69 = 2.3025851f * fConst67;
		float fConst70 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst71 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst66 + (-1.0f - fConst70))));
		iConst72 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst70 + -1.0f)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.137f);
		fEntry0 = FAUSTFLOAT(4.4e+02f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.1f);
		fEntry1 = FAUSTFLOAT(1.0f);
		fHslider3 = FAUSTFLOAT(0.28f);
		fHslider4 = FAUSTFLOAT(0.1f);
		fHslider5 = FAUSTFLOAT(0.6f);
		fHslider6 = FAUSTFLOAT(0.5f);
		fHslider7 = FAUSTFLOAT(0.72f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec12[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec11[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec13[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec14[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec10[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec9[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec8[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec7[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 3; l13 = l13 + 1) {
			fRec5[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 3; l14 = l14 + 1) {
			fRec4[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 3; l15 = l15 + 1) {
			fRec3[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 3; l16 = l16 + 1) {
			fRec2[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec1[l17] = 0.0f;
		}
		IOTA0 = 0;
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec25[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec24[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec23[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec22[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec21[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fVec3[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec26[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fVec4[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec20[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec19[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 8192; l28 = l28 + 1) {
			fRec18[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fVec5[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec30[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec29[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 8192; l32 = l32 + 1) {
			fRec28[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fVec6[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec27[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec15[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec16[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 3; l37 = l37 + 1) {
			fRec31[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 8192; l38 = l38 + 1) {
			fVec7[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec42[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fVec8[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec44[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 65536; l42 = l42 + 1) {
			fVec9[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 8192; l43 = l43 + 1) {
			fVec10[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec40[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec47[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fVec11[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec49[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 32768; l48 = l48 + 1) {
			fVec12[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 4096; l49 = l49 + 1) {
			fVec13[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec45[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec52[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fVec14[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec54[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 32768; l54 = l54 + 1) {
			fVec15[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 8192; l55 = l55 + 1) {
			fVec16[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec50[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec57[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fVec17[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec59[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 32768; l60 = l60 + 1) {
			fVec18[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 4096; l61 = l61 + 1) {
			fVec19[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec55[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec62[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fVec20[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec64[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 65536; l66 = l66 + 1) {
			fVec21[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 8192; l67 = l67 + 1) {
			fVec22[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec60[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec67[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fVec23[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec69[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 65536; l72 = l72 + 1) {
			fVec24[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 8192; l73 = l73 + 1) {
			fVec25[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec65[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec72[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fVec26[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec74[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 65536; l78 = l78 + 1) {
			fVec27[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 8192; l79 = l79 + 1) {
			fVec28[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec70[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec77[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fVec29[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec79[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 65536; l84 = l84 + 1) {
			fVec30[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 4096; l85 = l85 + 1) {
			fVec31[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec75[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec32[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec33[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec34[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec35[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec36[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec37[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec38[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec39[l94] = 0.0f;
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
	virtual Ffi_piano* clone() {
		return new Ffi_piano();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("piano");
		ui_interface->openHorizontalBox("Basic_Parameters");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "tooltip", "Tone frequency");
		ui_interface->declare(&fEntry0, "unit", "Hz");
		ui_interface->addNumEntry("freq", &fEntry0, FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fEntry1, "1", "");
		ui_interface->declare(&fEntry1, "tooltip", "Gain (value between 0 and 1)");
		ui_interface->addNumEntry("gain", &fEntry1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fButton0, "1", "");
		ui_interface->declare(&fButton0, "tooltip", "noteOn = 1, noteOff = 0");
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Physical_Parameters");
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Brightness_Factor", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->declare(&fHslider4, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Detuning_Factor", &fHslider4, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Hammer_Hardness", &fHslider2, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Stiffness_Factor", &fHslider3, FAUSTFLOAT(0.28f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Reverb");
		ui_interface->addHorizontalSlider("reverbGain", &fHslider0, FAUSTFLOAT(0.137f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("roomSize", &fHslider7, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Spat");
		ui_interface->addHorizontalSlider("pan angle", &fHslider5, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("spatial width", &fHslider6, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fEntry0);
		int iSlow2 = int(17.31234f * (std::log(fSlow1) + -6.086775f) + 69.5f);
		float fSlow3 = float(iSlow2);
		float fSlow4 = getValueDCBa1(fSlow3);
		float fSlow5 = std::cos(fConst2 * fSlow1);
		float fSlow6 = 2.0f * fSlow5;
		float fSlow7 = std::pow(1e+01f, fConst3 * getValuer1_2db(fSlow3));
		float fSlow8 = std::pow(1e+01f, fConst3 * getValuer1_1db(fSlow3));
		float fSlow9 = 2.0f * std::cos(fConst2 * fSlow1 * getValueSecondPartialFactor(fSlow3));
		float fSlow10 = std::pow(1e+01f, fConst3 * getValuer2db(fSlow3));
		float fSlow11 = 2.0f * std::cos(fConst2 * fSlow1 * getValueThirdPartialFactor(fSlow3));
		float fSlow12 = std::pow(1e+01f, fConst3 * getValuer3db(fSlow3));
		float fSlow13 = 0.25f * float(fHslider1);
		float fSlow14 = getValueLoudPole(fSlow3);
		float fSlow15 = fSlow14 + (0.02f - fSlow13);
		float fSlow16 = float(fButton0);
		int iSlow17 = fSlow16 > 0.0f;
		float fSlow18 = float(fHslider2);
		float fSlow19 = fConst4 * fSlow18;
		float fSlow20 = std::exp(-(fConst6 / fSlow18));
		float fSlow21 = fSlow16 + -1.0f;
		float fSlow22 = fConst7 * fSlow21;
		float fSlow23 = 0.2f * getValueSustainPedalLevel(fSlow3);
		int iSlow24 = fSlow16 < 1.0f;
		float fSlow25 = std::exp(-(fConst8 / (float(fEntry1) * getValueDryTapAmpT60(fSlow3))));
		float fSlow26 = float(iSlow2 >= 88);
		float fSlow27 = 1.1641532e-10f * fSlow26;
		float fSlow28 = 2.3283064e-10f * fSlow26;
		float fSlow29 = fSlow4 - 1.0f;
		float fSlow30 = 1.0f - fSlow4;
		float fSlow31 = (fSlow13 + (0.98f - fSlow14)) * getValueLoudGain(fSlow3);
		float fSlow32 = getValueBq4_gEarBalled(fSlow3);
		float fSlow33 = 2.0f * fSlow32;
		float fSlow34 = std::pow(1e+01f, 0.05f * getValueSecondStageAmpRatio(fSlow3));
		float fSlow35 = 1.0f - fSlow34;
		float fSlow36 = 2.0f * fSlow5 * (fSlow8 * fSlow34 + fSlow35 * fSlow7);
		float fSlow37 = Ffi_piano_faustpower2_f(fSlow8) * fSlow34 + fSlow35 * Ffi_piano_faustpower2_f(fSlow7);
		float fSlow38 = 1.3969839e-09f * fSlow31 * float(iSlow2 < 88);
		float fSlow39 = 0.9f * fSlow21 * getValueReleaseLoopGain(fSlow3);
		float fSlow40 = 0.9996f * fSlow16;
		float fSlow41 = fSlow40 - fSlow39;
		float fSlow42 = getValueStiffnessCoefficient(fSlow3);
		float fSlow43 = float(fHslider3);
		float fSlow44 = fSlow43 * fSlow42;
		float fSlow45 = 3.7f * fSlow44;
		float fSlow46 = 5.0f * float(fHslider4) * getValueDetuningHz(fSlow3);
		float fSlow47 = fSlow1 + fSlow46;
		float fSlow48 = getValueSingleStringPole(fSlow3);
		float fSlow49 = std::pow(1e+01f, 0.05f * (getValueSingleStringDecayRate(fSlow3) / fSlow1)) * (1.0f - fSlow48);
		float fSlow50 = getValueSingleStringZero(fSlow3);
		float fSlow51 = 1.0f - fSlow50;
		float fSlow52 = 3.0f * fSlow51 - fSlow49;
		float fSlow53 = fConst2 * fSlow47;
		float fSlow54 = std::cos(fSlow53);
		float fSlow55 = fSlow48 * fSlow51;
		float fSlow56 = 3.0f * fSlow55;
		float fSlow57 = fSlow49 * fSlow50;
		float fSlow58 = fSlow55 - fSlow57;
		float fSlow59 = 4.0f * fSlow58;
		float fSlow60 = fSlow57 + fSlow59 - fSlow56;
		float fSlow61 = fSlow49 + fSlow50 + -1.0f;
		float fSlow62 = 4.0f * fSlow61;
		float fSlow63 = (fSlow62 + fSlow60 * fSlow54) / fSlow52 + 1.0f;
		float fSlow64 = fSlow57 - fSlow56;
		float fSlow65 = fSlow64 * fSlow54 / fSlow52 + 1.0f;
		float fSlow66 = std::sin(fSlow53);
		float fSlow67 = Ffi_piano_faustpower2_f(fSlow52);
		float fSlow68 = Ffi_piano_faustpower2_f(fSlow66);
		float fSlow69 = 13.69f * Ffi_piano_faustpower2_f(fSlow43) * Ffi_piano_faustpower2_f(fSlow42);
		float fSlow70 = fSlow69 + -1.0f;
		float fSlow71 = fSlow69 + 1.0f;
		float fSlow72 = 7.4f * fSlow44;
		float fSlow73 = 3.0f * std::atan2(fSlow70 * fSlow66, fSlow72 + fSlow71 * fSlow54);
		int iSlow74 = int(std::min<float>(4097.0f, std::max<float>(0.0f, fConst9 * ((fSlow73 + std::atan2(-(fSlow66 * (fSlow60 * fSlow65 - fSlow64 * fSlow63) / fSlow52), fSlow65 * fSlow63 + fSlow64 * fSlow60 * fSlow68 / fSlow67) + 6.2831855f) / fSlow47))));
		int iSlow75 = std::min<int>(4097, std::max<int>(0, iSlow74));
		float fSlow76 = fSlow64 + fSlow59;
		float fSlow77 = (fSlow62 + fSlow76 * fSlow54) / fSlow52 + 1.0f;
		float fSlow78 = std::max<float>(0.0f, fConst9 * ((fSlow73 + std::atan2(-(fSlow66 * (fSlow76 * fSlow65 - fSlow64 * fSlow77) / fSlow52), fSlow65 * fSlow77 + fSlow64 * fSlow76 * fSlow68 / fSlow67) + 6.2831855f) / fSlow47));
		float fSlow79 = std::floor(fSlow78);
		float fSlow80 = fSlow79 + (1.0f - fSlow78);
		float fSlow81 = fSlow1 - fSlow46;
		float fSlow82 = fConst2 * fSlow81;
		float fSlow83 = std::cos(fSlow82);
		float fSlow84 = (fSlow62 + fSlow83 * fSlow60) / fSlow52 + 1.0f;
		float fSlow85 = fSlow83 * fSlow64 / fSlow52 + 1.0f;
		float fSlow86 = std::sin(fSlow82);
		float fSlow87 = Ffi_piano_faustpower2_f(fSlow86) * fSlow64;
		float fSlow88 = 3.0f * std::atan2(fSlow70 * fSlow86, fSlow72 + fSlow71 * fSlow83);
		int iSlow89 = int(std::min<float>(4097.0f, std::max<float>(0.0f, fConst9 * ((fSlow88 + std::atan2(-(fSlow86 * (fSlow85 * fSlow60 - fSlow64 * fSlow84) / fSlow52), fSlow85 * fSlow84 + fSlow87 * fSlow60 / fSlow67) + 6.2831855f) / fSlow81))));
		int iSlow90 = std::min<int>(4097, std::max<int>(0, iSlow89 + 1));
		float fSlow91 = (fSlow83 * fSlow76 + fSlow62) / fSlow52 + 1.0f;
		float fSlow92 = std::max<float>(0.0f, fConst9 * ((fSlow88 + std::atan2(-(fSlow86 * (fSlow76 * fSlow85 - fSlow64 * fSlow91) / fSlow52), fSlow85 * fSlow91 + fSlow87 * fSlow76 / fSlow67) + 6.2831855f) / fSlow81));
		float fSlow93 = std::floor(fSlow92);
		float fSlow94 = fSlow92 - fSlow93;
		int iSlow95 = std::min<int>(4097, std::max<int>(0, iSlow89));
		float fSlow96 = fSlow93 + (1.0f - fSlow92);
		int iSlow97 = std::min<int>(4097, std::max<int>(0, iSlow74 + 1));
		float fSlow98 = fSlow78 - fSlow79;
		float fSlow99 = 1.0f / fSlow52;
		float fSlow100 = 2.0f * std::cos(fConst2 * (fSlow1 / getValueStrikePosition(fSlow3)));
		float fSlow101 = getValueEQBandWidthFactor(fSlow3);
		float fSlow102 = fConst10 * fSlow1 * fSlow101;
		float fSlow103 = getValueEQGain(fSlow3);
		float fSlow104 = 0.5f * (1.0f - fConst11 * Ffi_piano_faustpower2_f(fSlow1) * Ffi_piano_faustpower2_f(fSlow101));
		float fSlow105 = float(fHslider5);
		float fSlow106 = 1.0f - fSlow105;
		float fSlow107 = 12.0f * fSlow106;
		int iSlow108 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst12 * (float(fHslider6) / fSlow1))));
		float fSlow109 = 3.6f * fSlow105;
		float fSlow110 = float(fHslider7);
		float fSlow111 = std::exp(-(fConst18 / fSlow110));
		float fSlow112 = std::exp(-(fConst19 / fSlow110)) / fSlow111 + -1.0f;
		float fSlow113 = Ffi_piano_faustpower2_f(fSlow111);
		float fSlow114 = 1.0f - fSlow113 * fConst20;
		float fSlow115 = 1.0f - fSlow113;
		float fSlow116 = 1.0f / fSlow115 * fSlow114 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_piano_faustpower2_f(fSlow115) * Ffi_piano_faustpower2_f(fSlow114) + -1.0f));
		float fSlow117 = 3.6f * fSlow106;
		float fSlow118 = std::exp(-(fConst26 / fSlow110));
		float fSlow119 = std::exp(-(fConst27 / fSlow110)) / fSlow118 + -1.0f;
		float fSlow120 = Ffi_piano_faustpower2_f(fSlow118);
		float fSlow121 = 1.0f - fSlow120 * fConst20;
		float fSlow122 = 1.0f - fSlow120;
		float fSlow123 = 1.0f / fSlow122 * fSlow121 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_piano_faustpower2_f(fSlow122) * Ffi_piano_faustpower2_f(fSlow121) + -1.0f));
		float fSlow124 = std::exp(-(fConst33 / fSlow110));
		float fSlow125 = std::exp(-(fConst34 / fSlow110)) / fSlow124 + -1.0f;
		float fSlow126 = Ffi_piano_faustpower2_f(fSlow124);
		float fSlow127 = 1.0f - fSlow126 * fConst20;
		float fSlow128 = 1.0f - fSlow126;
		float fSlow129 = 1.0f / fSlow128 * fSlow127 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_piano_faustpower2_f(fSlow128) * Ffi_piano_faustpower2_f(fSlow127) + -1.0f));
		float fSlow130 = std::exp(-(fConst40 / fSlow110));
		float fSlow131 = std::exp(-(fConst41 / fSlow110)) / fSlow130 + -1.0f;
		float fSlow132 = Ffi_piano_faustpower2_f(fSlow130);
		float fSlow133 = 1.0f - fSlow132 * fConst20;
		float fSlow134 = 1.0f - fSlow132;
		float fSlow135 = 1.0f / fSlow134 * fSlow133 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_piano_faustpower2_f(fSlow134) * Ffi_piano_faustpower2_f(fSlow133) + -1.0f));
		float fSlow136 = std::exp(-(fConst47 / fSlow110));
		float fSlow137 = std::exp(-(fConst48 / fSlow110)) / fSlow136 + -1.0f;
		float fSlow138 = Ffi_piano_faustpower2_f(fSlow136);
		float fSlow139 = 1.0f - fSlow138 * fConst20;
		float fSlow140 = 1.0f - fSlow138;
		float fSlow141 = 1.0f / fSlow140 * fSlow139 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_piano_faustpower2_f(fSlow140) * Ffi_piano_faustpower2_f(fSlow139) + -1.0f));
		float fSlow142 = std::exp(-(fConst54 / fSlow110));
		float fSlow143 = std::exp(-(fConst55 / fSlow110)) / fSlow142 + -1.0f;
		float fSlow144 = Ffi_piano_faustpower2_f(fSlow142);
		float fSlow145 = 1.0f - fSlow144 * fConst20;
		float fSlow146 = 1.0f - fSlow144;
		float fSlow147 = 1.0f / fSlow146 * fSlow145 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_piano_faustpower2_f(fSlow146) * Ffi_piano_faustpower2_f(fSlow145) + -1.0f));
		float fSlow148 = std::exp(-(fConst61 / fSlow110));
		float fSlow149 = std::exp(-(fConst62 / fSlow110)) / fSlow148 + -1.0f;
		float fSlow150 = Ffi_piano_faustpower2_f(fSlow148);
		float fSlow151 = 1.0f - fSlow150 * fConst20;
		float fSlow152 = 1.0f - fSlow150;
		float fSlow153 = 1.0f / fSlow152 * fSlow151 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_piano_faustpower2_f(fSlow152) * Ffi_piano_faustpower2_f(fSlow151) + -1.0f));
		float fSlow154 = std::exp(-(fConst68 / fSlow110));
		float fSlow155 = std::exp(-(fConst69 / fSlow110)) / fSlow154 + -1.0f;
		float fSlow156 = Ffi_piano_faustpower2_f(fSlow154);
		float fSlow157 = 1.0f - fSlow156 * fConst20;
		float fSlow158 = 1.0f - fSlow156;
		float fSlow159 = 1.0f / fSlow158 * fSlow157 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_piano_faustpower2_f(fSlow158) * Ffi_piano_faustpower2_f(fSlow157) + -1.0f));
		float fSlow160 = 0.525f / std::sqrt(2.0f * fSlow110);
		float fSlow161 = 12.0f * fSlow105;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			fRec0[0] = fConst1 * (fRec0[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0));
			float fTemp0 = 1.0f - fRec0[0] - fSlow0;
			fRec12[0] = fSlow16 * fRec12[1] + 1.0f;
			float fTemp1 = fRec12[0] + -1.0f;
			int iTemp2 = fTemp1 < fSlow19;
			float fTemp3 = fSlow16 * (fSlow20 * float(iTemp2) + fConst5 * float(fTemp1 >= fSlow19));
			fRec11[0] = fRec11[1] * (fTemp3 - fSlow22) + fSlow23 * (fSlow22 + (1.0f - fTemp3)) * float(iTemp2 & iSlow17);
			float fTemp4 = float((fTemp1 < 2.0f) & iSlow17);
			float fTemp5 = 0.030197384f * fTemp4 + fSlow25 * float((fTemp1 >= 2.0f) | iSlow24);
			fRec13[0] = fRec13[1] * fTemp5 + 0.15f * fTemp4 * (1.0f - fTemp5);
			iRec14[0] = 1103515245 * iRec14[1] + 12345;
			float fTemp6 = float(iRec14[0]) * (fRec13[0] + fRec11[0]);
			fVec1[0] = fSlow28 * fTemp6;
			float fTemp7 = 0.5f * fVec1[1] + fSlow27 * fTemp6;
			fVec2[0] = fTemp7;
			fRec10[0] = -(0.5f * (fSlow30 * fTemp7 + fSlow29 * fVec2[1]) + fSlow4 * fRec10[1]);
			fRec9[0] = fSlow31 * fRec10[0] + fSlow15 * fRec9[1];
			fRec8[0] = fSlow31 * fRec9[0] + fSlow15 * fRec8[1];
			fRec7[0] = fSlow31 * fRec8[0] + fSlow15 * fRec7[1];
			fRec6[0] = fSlow31 * fRec7[0] + fSlow15 * fRec6[1];
			fRec5[0] = fSlow32 * (fRec6[0] - fRec6[1]) - fSlow12 * (fSlow12 * fRec5[2] - fSlow11 * fRec5[1]);
			fRec4[0] = fSlow33 * fRec5[0] - fSlow10 * (fSlow10 * fRec4[2] - fSlow9 * fRec4[1]);
			fRec3[0] = fRec4[0] - fSlow8 * (fSlow8 * fRec3[2] - fSlow6 * fRec3[1]);
			fRec2[0] = fRec3[0] + fSlow37 * fRec3[2] - (fSlow36 * fRec3[1] + fSlow7 * (fSlow7 * fRec2[2] - fSlow6 * fRec2[1]));
			fRec1[0] = fSlow30 * fRec2[0] - fSlow4 * fRec1[1];
			fRec25[0] = fSlow38 * fTemp6 + fSlow15 * fRec25[1];
			fRec24[0] = fSlow31 * fRec25[0] + fSlow15 * fRec24[1];
			fRec23[0] = fSlow31 * fRec24[0] + fSlow15 * fRec23[1];
			fRec22[0] = fSlow31 * fRec23[0] + fSlow15 * fRec22[1];
			fRec21[0] = 0.5f * (fSlow30 * fRec22[0] + fSlow29 * fRec22[1]) - fSlow4 * fRec21[1];
			fVec3[0] = fSlow41;
			fRec26[0] = fConst1 * (fRec26[1] + std::min<float>(3.4028235e+38f, fSlow39 + (fVec3[1] - fSlow40)));
			float fTemp8 = fSlow40 + (fRec26[0] - fSlow39);
			float fTemp9 = fTemp8 * (fRec21[0] + fRec15[1]);
			fVec4[0] = fTemp9;
			fRec20[0] = fVec4[1] + fSlow45 * (fTemp9 - fRec20[1]);
			fRec19[0] = fRec20[1] + fSlow45 * (fRec20[0] - fRec19[1]);
			fRec18[IOTA0 & 8191] = fRec19[1] + fSlow45 * (fRec19[0] - fRec18[(IOTA0 - 1) & 8191]);
			float fTemp10 = fSlow80 * fRec18[(IOTA0 - iSlow75) & 8191];
			float fTemp11 = fRec21[0] + fRec16[1] * fTemp8;
			fVec5[0] = fTemp11;
			fRec30[0] = fVec5[1] + fSlow45 * (fTemp11 - fRec30[1]);
			fRec29[0] = fRec30[1] + fSlow45 * (fRec30[0] - fRec29[1]);
			fRec28[IOTA0 & 8191] = fRec29[1] + fSlow45 * (fRec29[0] - fRec28[(IOTA0 - 1) & 8191]);
			float fTemp12 = fSlow94 * fRec28[(IOTA0 - iSlow90) & 8191];
			float fTemp13 = fSlow96 * fRec28[(IOTA0 - iSlow95) & 8191];
			float fTemp14 = fSlow98 * fRec18[(IOTA0 - iSlow97) & 8191];
			float fTemp15 = fTemp14 + fTemp13 + fTemp12 + fTemp10;
			fVec6[0] = fTemp15;
			fRec27[0] = fSlow99 * (2.0f * (fSlow61 * fTemp15 + fSlow58 * fVec6[1]) - fSlow64 * fRec27[1]);
			fRec15[0] = fTemp14 + fRec27[0] + fTemp10;
			fRec16[0] = fTemp12 + fRec27[0] + fTemp13;
			float fRec17 = fTemp15;
			fRec31[0] = fSlow103 * fRec17 - fSlow102 * (fSlow102 * fRec31[2] - fSlow100 * fRec31[1]);
			float fTemp16 = fSlow104 * (fRec31[0] - fRec31[2]) + fRec17 + fRec1[0];
			fVec7[IOTA0 & 8191] = fTemp16;
			float fTemp17 = fVec7[(IOTA0 - iSlow108) & 8191];
			float fTemp18 = fSlow0 + fRec0[0];
			float fTemp19 = fSlow109 * fTemp18 * fTemp17;
			float fTemp20 = fRec36[1] - fRec42[1];
			fRec42[0] = fRec42[1] + fConst15 * fTemp20;
			float fRec43 = fRec42[1] + fConst14 * fTemp20;
			float fTemp21 = fSlow111 * (fRec36[1] + fSlow112 * fRec43);
			fVec8[0] = fTemp21;
			fRec44[0] = fSlow116 * (fRec44[1] + std::min<float>(3.4028235e+38f, fVec8[1] - fTemp21));
			fVec9[IOTA0 & 65535] = 0.35355338f * (fRec44[0] + fTemp21) + 1e-20f;
			float fTemp22 = fVec9[(IOTA0 - iConst22) & 65535] + fTemp19 - 0.6f * fRec40[1];
			fVec10[IOTA0 & 8191] = fTemp22;
			fRec40[0] = fVec10[(IOTA0 - iConst23) & 8191];
			float fRec41 = 0.6f * fTemp22;
			float fTemp23 = fSlow117 * fTemp18 * fTemp16;
			float fTemp24 = fRec32[1] - fRec47[1];
			fRec47[0] = fRec47[1] + fConst15 * fTemp24;
			float fRec48 = fRec47[1] + fConst14 * fTemp24;
			float fTemp25 = fSlow118 * (fRec32[1] + fSlow119 * fRec48);
			fVec11[0] = fTemp25;
			fRec49[0] = fSlow123 * (fRec49[1] + std::min<float>(3.4028235e+38f, fVec11[1] - fTemp25));
			fVec12[IOTA0 & 32767] = 0.35355338f * (fRec49[0] + fTemp25) + 1e-20f;
			float fTemp26 = fVec12[(IOTA0 - iConst29) & 32767] + fTemp23 - 0.6f * fRec45[1];
			fVec13[IOTA0 & 4095] = fTemp26;
			fRec45[0] = fVec13[(IOTA0 - iConst30) & 4095];
			float fRec46 = 0.6f * fTemp26;
			float fTemp27 = fRec46 + fRec41;
			float fTemp28 = fRec34[1] - fRec52[1];
			fRec52[0] = fRec52[1] + fConst15 * fTemp28;
			float fRec53 = fRec52[1] + fConst14 * fTemp28;
			float fTemp29 = fSlow124 * (fRec34[1] + fSlow125 * fRec53);
			fVec14[0] = fTemp29;
			fRec54[0] = fSlow129 * (fRec54[1] + std::min<float>(3.4028235e+38f, fVec14[1] - fTemp29));
			fVec15[IOTA0 & 32767] = 0.35355338f * (fRec54[0] + fTemp29) + 1e-20f;
			float fTemp30 = fVec15[(IOTA0 - iConst36) & 32767] - (fTemp23 + 0.6f * fRec50[1]);
			fVec16[IOTA0 & 8191] = fTemp30;
			fRec50[0] = fVec16[(IOTA0 - iConst37) & 8191];
			float fRec51 = 0.6f * fTemp30;
			float fTemp31 = fRec38[1] - fRec57[1];
			fRec57[0] = fRec57[1] + fConst15 * fTemp31;
			float fRec58 = fRec57[1] + fConst14 * fTemp31;
			float fTemp32 = fSlow130 * (fRec38[1] + fSlow131 * fRec58);
			fVec17[0] = fTemp32;
			fRec59[0] = fSlow135 * (fRec59[1] + std::min<float>(3.4028235e+38f, fVec17[1] - fTemp32));
			fVec18[IOTA0 & 32767] = 0.35355338f * (fRec59[0] + fTemp32) + 1e-20f;
			float fTemp33 = fVec18[(IOTA0 - iConst43) & 32767] - (fTemp19 + 0.6f * fRec55[1]);
			fVec19[IOTA0 & 4095] = fTemp33;
			fRec55[0] = fVec19[(IOTA0 - iConst44) & 4095];
			float fRec56 = 0.6f * fTemp33;
			float fTemp34 = fRec56 + fRec51 + fTemp27;
			float fTemp35 = fRec33[1] - fRec62[1];
			fRec62[0] = fRec62[1] + fConst15 * fTemp35;
			float fRec63 = fRec62[1] + fConst14 * fTemp35;
			float fTemp36 = fSlow136 * (fRec33[1] + fSlow137 * fRec63);
			fVec20[0] = fTemp36;
			fRec64[0] = fSlow141 * (fRec64[1] + std::min<float>(3.4028235e+38f, fVec20[1] - fTemp36));
			fVec21[IOTA0 & 65535] = 0.35355338f * (fRec64[0] + fTemp36) + 1e-20f;
			float fTemp37 = fVec21[(IOTA0 - iConst50) & 65535] + fTemp23 + 0.6f * fRec60[1];
			fVec22[IOTA0 & 8191] = fTemp37;
			fRec60[0] = fVec22[(IOTA0 - iConst51) & 8191];
			float fRec61 = -(0.6f * fTemp37);
			float fTemp38 = fRec37[1] - fRec67[1];
			fRec67[0] = fRec67[1] + fConst15 * fTemp38;
			float fRec68 = fRec67[1] + fConst14 * fTemp38;
			float fTemp39 = fSlow142 * (fRec37[1] + fSlow143 * fRec68);
			fVec23[0] = fTemp39;
			fRec69[0] = fSlow147 * (fRec69[1] + std::min<float>(3.4028235e+38f, fVec23[1] - fTemp39));
			fVec24[IOTA0 & 65535] = 0.35355338f * (fRec69[0] + fTemp39) + 1e-20f;
			float fTemp40 = fVec24[(IOTA0 - iConst57) & 65535] + fTemp19 + 0.6f * fRec65[1];
			fVec25[IOTA0 & 8191] = fTemp40;
			fRec65[0] = fVec25[(IOTA0 - iConst58) & 8191];
			float fRec66 = -(0.6f * fTemp40);
			float fTemp41 = fRec35[1] - fRec72[1];
			fRec72[0] = fRec72[1] + fConst15 * fTemp41;
			float fRec73 = fRec72[1] + fConst14 * fTemp41;
			float fTemp42 = fSlow148 * (fRec35[1] + fSlow149 * fRec73);
			fVec26[0] = fTemp42;
			fRec74[0] = fSlow153 * (fRec74[1] + std::min<float>(3.4028235e+38f, fVec26[1] - fTemp42));
			fVec27[IOTA0 & 65535] = 0.35355338f * (fRec74[0] + fTemp42) + 1e-20f;
			float fTemp43 = 0.6f * fRec70[1] + fVec27[(IOTA0 - iConst64) & 65535];
			fVec28[IOTA0 & 8191] = fTemp43 - fTemp23;
			fRec70[0] = fVec28[(IOTA0 - iConst65) & 8191];
			float fRec71 = 0.6f * (fTemp23 - fTemp43);
			float fTemp44 = fRec39[1] - fRec77[1];
			fRec77[0] = fRec77[1] + fConst15 * fTemp44;
			float fRec78 = fRec77[1] + fConst14 * fTemp44;
			float fTemp45 = fSlow154 * (fRec39[1] + fSlow155 * fRec78);
			fVec29[0] = fTemp45;
			fRec79[0] = fSlow159 * (fRec79[1] + std::min<float>(3.4028235e+38f, fVec29[1] - fTemp45));
			fVec30[IOTA0 & 65535] = 0.35355338f * (fRec79[0] + fTemp45) + 1e-20f;
			float fTemp46 = 0.6f * fRec75[1] + fVec30[(IOTA0 - iConst71) & 65535];
			fVec31[IOTA0 & 4095] = fTemp46 - fTemp19;
			fRec75[0] = fVec31[(IOTA0 - iConst72) & 4095];
			float fRec76 = 0.6f * (fTemp19 - fTemp46);
			fRec32[0] = fRec75[1] + fRec70[1] + fRec65[1] + fRec60[1] + fRec55[1] + fRec50[1] + fRec40[1] + fRec45[1] + fRec76 + fRec71 + fRec66 + fRec61 + fTemp34;
			fRec33[0] = fRec55[1] + fRec50[1] + fRec40[1] + fRec45[1] + fTemp34 - (fRec75[1] + fRec70[1] + fRec65[1] + fRec60[1] + fRec76 + fRec71 + fRec61 + fRec66);
			float fTemp47 = fRec51 + fRec56;
			fRec34[0] = fRec65[1] + fRec60[1] + fRec40[1] + fRec45[1] + fRec66 + fRec61 + fTemp27 - (fRec75[1] + fRec70[1] + fRec55[1] + fRec50[1] + fRec76 + fRec71 + fTemp47);
			fRec35[0] = fRec75[1] + fRec70[1] + fRec40[1] + fRec45[1] + fRec76 + fRec71 + fTemp27 - (fRec65[1] + fRec60[1] + fRec55[1] + fRec50[1] + fRec66 + fRec61 + fTemp47);
			float fTemp48 = fRec41 + fRec56;
			float fTemp49 = fRec46 + fRec51;
			fRec36[0] = fRec70[1] + fRec60[1] + fRec50[1] + fRec45[1] + fRec71 + fRec61 + fTemp49 - (fRec75[1] + fRec65[1] + fRec55[1] + fRec40[1] + fRec76 + fRec66 + fTemp48);
			fRec37[0] = fRec75[1] + fRec65[1] + fRec50[1] + fRec45[1] + fRec76 + fRec66 + fTemp49 - (fRec70[1] + fRec60[1] + fRec55[1] + fRec40[1] + fRec71 + fRec61 + fTemp48);
			float fTemp50 = fRec41 + fRec51;
			float fTemp51 = fRec46 + fRec56;
			fRec38[0] = fRec75[1] + fRec60[1] + fRec55[1] + fRec45[1] + fRec76 + fRec61 + fTemp51 - (fRec70[1] + fRec65[1] + fRec50[1] + fRec40[1] + fRec71 + fRec66 + fTemp50);
			fRec39[0] = fRec70[1] + fRec65[1] + fRec55[1] + fRec45[1] + fRec71 + fRec66 + fTemp51 - (fRec75[1] + fRec60[1] + fRec50[1] + fRec40[1] + fRec76 + fRec61 + fTemp50);
			output0[i0] = FAUSTFLOAT(fSlow160 * (fRec33[0] + fRec34[0]) + fSlow107 * fTemp16 * fTemp0);
			output1[i0] = FAUSTFLOAT(fSlow160 * (fRec33[0] - fRec34[0]) + fSlow161 * fTemp17 * fTemp0);
			fVec0[1] = fVec0[0];
			fRec0[1] = fRec0[0];
			fRec12[1] = fRec12[0];
			fRec11[1] = fRec11[0];
			fRec13[1] = fRec13[0];
			iRec14[1] = iRec14[0];
			fVec1[1] = fVec1[0];
			fVec2[1] = fVec2[0];
			fRec10[1] = fRec10[0];
			fRec9[1] = fRec9[0];
			fRec8[1] = fRec8[0];
			fRec7[1] = fRec7[0];
			fRec6[1] = fRec6[0];
			fRec5[2] = fRec5[1];
			fRec5[1] = fRec5[0];
			fRec4[2] = fRec4[1];
			fRec4[1] = fRec4[0];
			fRec3[2] = fRec3[1];
			fRec3[1] = fRec3[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec1[1] = fRec1[0];
			IOTA0 = IOTA0 + 1;
			fRec25[1] = fRec25[0];
			fRec24[1] = fRec24[0];
			fRec23[1] = fRec23[0];
			fRec22[1] = fRec22[0];
			fRec21[1] = fRec21[0];
			fVec3[1] = fVec3[0];
			fRec26[1] = fRec26[0];
			fVec4[1] = fVec4[0];
			fRec20[1] = fRec20[0];
			fRec19[1] = fRec19[0];
			fVec5[1] = fVec5[0];
			fRec30[1] = fRec30[0];
			fRec29[1] = fRec29[0];
			fVec6[1] = fVec6[0];
			fRec27[1] = fRec27[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec31[2] = fRec31[1];
			fRec31[1] = fRec31[0];
			fRec42[1] = fRec42[0];
			fVec8[1] = fVec8[0];
			fRec44[1] = fRec44[0];
			fRec40[1] = fRec40[0];
			fRec47[1] = fRec47[0];
			fVec11[1] = fVec11[0];
			fRec49[1] = fRec49[0];
			fRec45[1] = fRec45[0];
			fRec52[1] = fRec52[0];
			fVec14[1] = fVec14[0];
			fRec54[1] = fRec54[0];
			fRec50[1] = fRec50[0];
			fRec57[1] = fRec57[0];
			fVec17[1] = fVec17[0];
			fRec59[1] = fRec59[0];
			fRec55[1] = fRec55[0];
			fRec62[1] = fRec62[0];
			fVec20[1] = fVec20[0];
			fRec64[1] = fRec64[0];
			fRec60[1] = fRec60[0];
			fRec67[1] = fRec67[0];
			fVec23[1] = fVec23[0];
			fRec69[1] = fRec69[0];
			fRec65[1] = fRec65[0];
			fRec72[1] = fRec72[0];
			fVec26[1] = fVec26[0];
			fRec74[1] = fRec74[0];
			fRec70[1] = fRec70[0];
			fRec77[1] = fRec77[0];
			fVec29[1] = fVec29[0];
			fRec79[1] = fRec79[0];
			fRec75[1] = fRec75[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec39[1] = fRec39[0];
		}
	}
};
}
dsp* makeFfi_piano()    { return new inFfi_piano::Ffi_piano(); }

class Ffi_fluteSIG0 {
  private:
	int iVec5[2];
	int iRec13[2];
  public:
	int getNumInputsFfi_fluteSIG0() {
		return 0;
	}
	int getNumOutputsFfi_fluteSIG0() {
		return 1;
	}
	void instanceInitFfi_fluteSIG0(int sample_rate) {
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iVec5[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec13[l16] = 0;
		}
	}
	void fillFfi_fluteSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec5[0] = 1;
			iRec13[0] = (iVec5[1] + iRec13[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec13[0]));
			iVec5[1] = iVec5[0];
			iRec13[1] = iRec13[0];
		}
	}
};
static Ffi_fluteSIG0* newFfi_fluteSIG0() { return (Ffi_fluteSIG0*)new Ffi_fluteSIG0(); }
static void deleteFfi_fluteSIG0(Ffi_fluteSIG0* dsp) { delete dsp; }
static float Ffi_flute_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Ffi_fluteSIG0[65536];
class Ffi_flute : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	int iVec1[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	float fVec2[2];
	float fRec4[2];
	int IOTA0;
	FAUSTFLOAT fEntry0;
	float fConst2;
	float fVec3[2];
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT fButton0;
	float fVec4[2];
	int iRec5[2];
	FAUSTFLOAT fHslider2;
	float fRec6[2];
	FAUSTFLOAT fHslider3;
	float fRec12[2];
	float fRec11[2];
	float fRec10[2];
	float fRec9[2];
	float fRec8[2];
	float fRec7[2];
	FAUSTFLOAT fHslider4;
	float fVec6[2];
	float fRec16[2];
	float fConst3;
	int iRec14[2];
	int iRec15[2];
	float fRec22[2];
	float fRec21[2];
	float fRec20[2];
	float fRec19[2];
	float fRec18[2];
	float fRec17[2];
	float fConst5;
	float fConst6;
	float fRec3[2];
	float fConst7;
	float fRec2[2];
	FAUSTFLOAT fHslider5;
	int iRec23[2];
	int iRec24[2];
	int iRec25[2];
	int iRec26[2];
	FAUSTFLOAT fHslider6;
	FAUSTFLOAT fHslider7;
	FAUSTFLOAT fHslider8;
	float fRec27[2];
	FAUSTFLOAT fHslider9;
	int iRec28[2];
	FAUSTFLOAT fHslider10;
	FAUSTFLOAT fHslider11;
	FAUSTFLOAT fHslider12;
	FAUSTFLOAT fHslider13;
	float fVec7[8192];
	FAUSTFLOAT fHslider14;
	float fRec1[8192];
	FAUSTFLOAT fHslider15;
	FAUSTFLOAT fEntry2;
	float fVec8[8192];
	FAUSTFLOAT fHslider16;
	float fConst9;
	float fConst10;
	float fRec39[2];
	FAUSTFLOAT fHslider17;
	float fConst13;
	float fConst14;
	float fVec9[2];
	float fConst15;
	float fRec41[2];
	float fVec10[65536];
	int iConst17;
	float fVec11[8192];
	int iConst18;
	float fRec37[2];
	float fRec44[2];
	float fConst21;
	float fConst22;
	float fVec12[2];
	float fRec46[2];
	float fVec13[32768];
	int iConst24;
	float fVec14[4096];
	int iConst25;
	float fRec42[2];
	float fRec49[2];
	float fConst28;
	float fConst29;
	float fVec15[2];
	float fRec51[2];
	float fVec16[32768];
	int iConst31;
	float fVec17[8192];
	int iConst32;
	float fRec47[2];
	float fRec54[2];
	float fConst35;
	float fConst36;
	float fVec18[2];
	float fRec56[2];
	float fVec19[32768];
	int iConst38;
	float fVec20[4096];
	int iConst39;
	float fRec52[2];
	float fRec59[2];
	float fConst42;
	float fConst43;
	float fVec21[2];
	float fRec61[2];
	float fVec22[65536];
	int iConst45;
	float fVec23[8192];
	int iConst46;
	float fRec57[2];
	float fRec64[2];
	float fConst49;
	float fConst50;
	float fVec24[2];
	float fRec66[2];
	float fVec25[65536];
	int iConst52;
	float fVec26[8192];
	int iConst53;
	float fRec62[2];
	float fRec69[2];
	float fConst56;
	float fConst57;
	float fVec27[2];
	float fRec71[2];
	float fVec28[65536];
	int iConst59;
	float fVec29[8192];
	int iConst60;
	float fRec67[2];
	float fRec74[2];
	float fConst63;
	float fConst64;
	float fVec30[2];
	float fRec76[2];
	float fVec31[65536];
	int iConst66;
	float fVec32[4096];
	int iConst67;
	float fRec72[2];
	float fRec29[2];
	float fRec30[2];
	float fRec31[2];
	float fRec32[2];
	float fRec33[2];
	float fRec34[2];
	float fRec35[2];
	float fRec36[2];
 public:
	Ffi_flute() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffi_fluteSIG0* sig0 = newFfi_fluteSIG0();
		sig0->instanceInitFfi_fluteSIG0(sample_rate);
		sig0->fillFfi_fluteSIG0(65536, ftbl0Ffi_fluteSIG0);
		deleteFfi_fluteSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f - 44.1f / fConst0;
		fConst2 = 0.5f * fConst0;
		fConst3 = 1.0f / fConst0;
		float fConst4 = 2205.0f / fConst0;
		fConst5 = fConst4 + 0.3f;
		fConst6 = 0.7f - fConst4;
		fConst7 = std::pow(0.995f, 4.41e+04f / fConst0);
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst9 = fConst8 * std::min<float>(3.4028235e+38f, 1.0f / (fConst8 + 1.0f));
		fConst10 = 2.0f * fConst9;
		float fConst11 = std::floor(0.174713f * fConst0 + 0.5f);
		float fConst12 = fConst11 / fConst0;
		fConst13 = 3.4538777f * fConst12;
		fConst14 = 2.3025851f * fConst12;
		fConst15 = ((6e+03f > (0.49f * fConst0)) ? -1.0f : std::cos(37699.113f / fConst0));
		float fConst16 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst17 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst11 + (-1.0f - fConst16))));
		iConst18 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst16 + -1.0f)));
		float fConst19 = std::floor(0.153129f * fConst0 + 0.5f);
		float fConst20 = fConst19 / fConst0;
		fConst21 = 3.4538777f * fConst20;
		fConst22 = 2.3025851f * fConst20;
		float fConst23 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst24 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst19 + (-1.0f - fConst23))));
		iConst25 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst23 + -1.0f)));
		float fConst26 = std::floor(0.127837f * fConst0 + 0.5f);
		float fConst27 = fConst26 / fConst0;
		fConst28 = 3.4538777f * fConst27;
		fConst29 = 2.3025851f * fConst27;
		float fConst30 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst31 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst26 + (-1.0f - fConst30))));
		iConst32 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst30 + -1.0f)));
		float fConst33 = std::floor(0.125f * fConst0 + 0.5f);
		float fConst34 = fConst33 / fConst0;
		fConst35 = 3.4538777f * fConst34;
		fConst36 = 2.3025851f * fConst34;
		float fConst37 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst38 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst33 + (-1.0f - fConst37))));
		iConst39 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst37 + -1.0f)));
		float fConst40 = std::floor(0.210389f * fConst0 + 0.5f);
		float fConst41 = fConst40 / fConst0;
		fConst42 = 3.4538777f * fConst41;
		fConst43 = 2.3025851f * fConst41;
		float fConst44 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst45 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst40 + (-1.0f - fConst44))));
		iConst46 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst44 + -1.0f)));
		float fConst47 = std::floor(0.192303f * fConst0 + 0.5f);
		float fConst48 = fConst47 / fConst0;
		fConst49 = 3.4538777f * fConst48;
		fConst50 = 2.3025851f * fConst48;
		float fConst51 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst52 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst47 + (-1.0f - fConst51))));
		iConst53 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst51 + -1.0f)));
		float fConst54 = std::floor(0.256891f * fConst0 + 0.5f);
		float fConst55 = fConst54 / fConst0;
		fConst56 = 3.4538777f * fConst55;
		fConst57 = 2.3025851f * fConst55;
		float fConst58 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst59 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst54 + (-1.0f - fConst58))));
		iConst60 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst58 + -1.0f)));
		float fConst61 = std::floor(0.219991f * fConst0 + 0.5f);
		float fConst62 = fConst61 / fConst0;
		fConst63 = 3.4538777f * fConst62;
		fConst64 = 2.3025851f * fConst62;
		float fConst65 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst66 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst61 + (-1.0f - fConst65))));
		iConst67 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst65 + -1.0f)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.137f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fEntry0 = FAUSTFLOAT(4.4e+02f);
		fEntry1 = FAUSTFLOAT(0.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.3f);
		fHslider3 = FAUSTFLOAT(0.1f);
		fHslider4 = FAUSTFLOAT(2.2e+02f);
		fHslider5 = FAUSTFLOAT(6.0f);
		fHslider6 = FAUSTFLOAT(0.1f);
		fHslider7 = FAUSTFLOAT(0.05f);
		fHslider8 = FAUSTFLOAT(0.5f);
		fHslider9 = FAUSTFLOAT(0.05f);
		fHslider10 = FAUSTFLOAT(0.03f);
		fHslider11 = FAUSTFLOAT(1.0f);
		fHslider12 = FAUSTFLOAT(0.03f);
		fHslider13 = FAUSTFLOAT(0.01f);
		fHslider14 = FAUSTFLOAT(0.5f);
		fHslider15 = FAUSTFLOAT(0.6f);
		fEntry2 = FAUSTFLOAT(1.0f);
		fHslider16 = FAUSTFLOAT(0.5f);
		fHslider17 = FAUSTFLOAT(0.72f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec4[l4] = 0.0f;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec5[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec6[l8] = 0.0f;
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
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fVec6[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec16[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec14[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec15[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec22[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec21[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec20[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec19[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec18[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec17[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec3[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec2[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			iRec23[l29] = 0;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			iRec24[l30] = 0;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			iRec25[l31] = 0;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			iRec26[l32] = 0;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec27[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			iRec28[l34] = 0;
		}
		for (int l35 = 0; l35 < 8192; l35 = l35 + 1) {
			fVec7[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 8192; l36 = l36 + 1) {
			fRec1[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 8192; l37 = l37 + 1) {
			fVec8[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec39[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fVec9[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec41[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 65536; l41 = l41 + 1) {
			fVec10[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 8192; l42 = l42 + 1) {
			fVec11[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec37[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec44[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fVec12[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec46[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 32768; l47 = l47 + 1) {
			fVec13[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 4096; l48 = l48 + 1) {
			fVec14[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec42[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec49[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fVec15[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec51[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 32768; l53 = l53 + 1) {
			fVec16[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 8192; l54 = l54 + 1) {
			fVec17[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec47[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec54[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fVec18[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec56[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 32768; l59 = l59 + 1) {
			fVec19[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 4096; l60 = l60 + 1) {
			fVec20[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec52[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec59[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fVec21[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec61[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 65536; l65 = l65 + 1) {
			fVec22[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 8192; l66 = l66 + 1) {
			fVec23[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec57[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec64[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fVec24[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec66[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 65536; l71 = l71 + 1) {
			fVec25[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 8192; l72 = l72 + 1) {
			fVec26[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fRec62[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec69[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fVec27[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec71[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 65536; l77 = l77 + 1) {
			fVec28[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 8192; l78 = l78 + 1) {
			fVec29[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec67[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec74[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fVec30[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec76[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 65536; l83 = l83 + 1) {
			fVec31[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 4096; l84 = l84 + 1) {
			fVec32[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fRec72[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec29[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec30[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec31[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec32[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec33[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec34[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec35[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec36[l93] = 0.0f;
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
	virtual Ffi_flute* clone() {
		return new Ffi_flute();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("fluteStk");
		ui_interface->openHorizontalBox("Basic_Parameters");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "tooltip", "Tone frequency");
		ui_interface->declare(&fEntry0, "unit", "Hz");
		ui_interface->addNumEntry("freq", &fEntry0, FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fEntry2, "1", "");
		ui_interface->declare(&fEntry2, "tooltip", "Gain (value between 0 and 1)");
		ui_interface->addNumEntry("gain", &fEntry2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fButton0, "1", "");
		ui_interface->declare(&fButton0, "tooltip", "noteOn = 1, noteOff = 0");
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Envelopes_and_Vibrato");
		ui_interface->openVerticalBox("Envelope_Parameters");
		ui_interface->declare(&fHslider12, "5", "");
		ui_interface->declare(&fHslider12, "tooltip", "Envelope attack duration");
		ui_interface->declare(&fHslider12, "unit", "s");
		ui_interface->addHorizontalSlider("Envelope_Attack", &fHslider12, FAUSTFLOAT(0.03f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider13, "5", "");
		ui_interface->declare(&fHslider13, "tooltip", "Envelope decay duration");
		ui_interface->declare(&fHslider13, "unit", "s");
		ui_interface->addHorizontalSlider("Envelope_Decay", &fHslider13, FAUSTFLOAT(0.01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider2, "5", "");
		ui_interface->declare(&fHslider2, "tooltip", "Envelope release duration");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Envelope_Release", &fHslider2, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Vibrato_Parameters");
		ui_interface->declare(&fHslider8, "4", "");
		ui_interface->declare(&fHslider8, "tooltip", "Vibrato attack duration");
		ui_interface->declare(&fHslider8, "unit", "s");
		ui_interface->addHorizontalSlider("Vibrato_Attack", &fHslider8, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider7, "4", "");
		ui_interface->declare(&fHslider7, "tooltip", "Vibrato silence duration before attack");
		ui_interface->declare(&fHslider7, "unit", "s");
		ui_interface->addHorizontalSlider("Vibrato_Begin", &fHslider7, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider5, "4", "");
		ui_interface->declare(&fHslider5, "unit", "Hz");
		ui_interface->addHorizontalSlider("Vibrato_Freq", &fHslider5, FAUSTFLOAT(6.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider9, "4", "");
		ui_interface->declare(&fHslider9, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Vibrato_Gain", &fHslider9, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider6, "4", "");
		ui_interface->declare(&fHslider6, "tooltip", "Vibrato release duration");
		ui_interface->declare(&fHslider6, "unit", "s");
		ui_interface->addHorizontalSlider("Vibrato_Release", &fHslider6, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Physical_and_Nonlinearity");
		ui_interface->openVerticalBox("Nonlinear_Filter_Parameters");
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "tooltip", "Frequency of the sine wave for the modulation of theta (works if Modulation Type=3)");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Modulation_Frequency", &fHslider4, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fEntry1, "3", "");
		ui_interface->declare(&fEntry1, "tooltip", "0=theta is modulated by the incoming signal; 1=theta is modulated by the averaged incoming signal; 2=theta is modulated by the squared incoming signal; 3=theta is modulated by a sine wave of frequency freqMod; 4=theta is modulated by a sine wave of frequency freq;");
		ui_interface->addNumEntry("Modulation_Type", &fEntry1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "tooltip", "Nonlinearity factor (value between 0 and 1)");
		ui_interface->addHorizontalSlider("Nonlinearity", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "Attack duration of the nonlinearity", "");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Nonlinearity_Attack", &fHslider3, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Physical_Parameters");
		ui_interface->declare(&fHslider14, "2", "");
		ui_interface->declare(&fHslider14, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Embouchure_Ajust", &fHslider14, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider10, "2", "");
		ui_interface->declare(&fHslider10, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Noise_Gain", &fHslider10, FAUSTFLOAT(0.03f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider11, "2", "");
		ui_interface->declare(&fHslider11, "tooltip", "Breath pressure (value between 0 and 1)");
		ui_interface->addHorizontalSlider("Pressure", &fHslider11, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Reverb");
		ui_interface->addHorizontalSlider("reverbGain", &fHslider0, FAUSTFLOAT(0.137f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("roomSize", &fHslider17, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Spat");
		ui_interface->addHorizontalSlider("pan angle", &fHslider15, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("spatial width", &fHslider16, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = float(fEntry0);
		float fSlow3 = fConst2 / fSlow2 + -2.0f;
		float fSlow4 = std::max<float>(0.0f, fSlow3);
		int iSlow5 = int(std::min<float>(4097.0f, fSlow4));
		int iSlow6 = std::min<int>(4097, std::max<int>(0, iSlow5 + 1)) + 1;
		float fSlow7 = std::floor(fSlow4);
		float fSlow8 = fSlow4 - fSlow7;
		int iSlow9 = std::min<int>(4097, std::max<int>(0, iSlow5)) + 1;
		float fSlow10 = fSlow7 + (1.0f - fSlow4);
		float fSlow11 = float(fEntry1);
		float fSlow12 = 3.1415927f * float(fSlow11 == 2.0f);
		float fSlow13 = 1.5707964f * float(fSlow11 == 1.0f);
		float fSlow14 = 3.1415927f * float(fSlow11 == 0.0f);
		float fSlow15 = float(fButton0);
		int iSlow16 = fSlow15 == 0.0f;
		float fSlow17 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider2));
		int iSlow18 = fSlow15 > 0.0f;
		float fSlow19 = float(iSlow18);
		float fSlow20 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider3));
		float fSlow21 = float(fSlow11 < 3.0f);
		float fSlow22 = float(fHslider4);
		float fSlow23 = float(fSlow11 != 4.0f);
		float fSlow24 = fSlow2 * float(fSlow11 == 4.0f);
		float fSlow25 = float(fSlow11 >= 3.0f);
		float fSlow26 = fConst3 * float(fHslider5);
		float fSlow27 = 1.0737418e+09f * (fSlow26 - std::rint(fSlow26));
		float fSlow28 = std::floor(fSlow27);
		int iSlow29 = int(16777216.0f * (fSlow27 - fSlow28));
		int iSlow30 = int(fSlow28);
		int iSlow31 = fSlow15 <= 0.0f;
		float fSlow32 = 1.0f - 1.0f / std::pow(1e+05f, 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider6)));
		float fSlow33 = fConst0 * float(fHslider7);
		float fSlow34 = std::max<float>(1.0f, fSlow33);
		float fSlow35 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider8));
		float fSlow36 = float(fHslider9);
		float fSlow37 = 4.656613e-10f * float(fHslider10);
		float fSlow38 = float(fHslider11);
		float fSlow39 = std::max<float>(1.0f, fConst0 * float(fHslider12) * fSlow38);
		float fSlow40 = 1.0f / fSlow39;
		float fSlow41 = 0.2f / std::max<float>(1.0f, fConst0 * float(fHslider13));
		float fSlow42 = std::max<float>(0.0f, (1.5f - float(fHslider14)) * fSlow3);
		int iSlow43 = int(std::min<float>(4097.0f, fSlow42));
		int iSlow44 = std::min<int>(4097, std::max<int>(0, iSlow43 + 1));
		float fSlow45 = std::floor(fSlow42);
		float fSlow46 = fSlow42 - fSlow45;
		int iSlow47 = std::min<int>(4097, std::max<int>(0, iSlow43));
		float fSlow48 = fSlow45 + (1.0f - fSlow42);
		float fSlow49 = float(fHslider15);
		float fSlow50 = float(fEntry2);
		float fSlow51 = fSlow50 * (1.0f - fSlow49);
		float fSlow52 = 0.3f * fSlow51;
		float fSlow53 = 0.3f * fSlow50;
		int iSlow54 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst2 * (float(fHslider16) / fSlow2))));
		float fSlow55 = 0.3f * fSlow49;
		float fSlow56 = float(fHslider17);
		float fSlow57 = std::exp(-(fConst13 / fSlow56));
		float fSlow58 = std::exp(-(fConst14 / fSlow56)) / fSlow57 + -1.0f;
		float fSlow59 = Ffi_flute_faustpower2_f(fSlow57);
		float fSlow60 = 1.0f - fSlow59 * fConst15;
		float fSlow61 = 1.0f - fSlow59;
		float fSlow62 = 1.0f / fSlow61 * fSlow60 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_flute_faustpower2_f(fSlow61) * Ffi_flute_faustpower2_f(fSlow60) + -1.0f));
		float fSlow63 = 0.09f * fSlow51;
		float fSlow64 = std::exp(-(fConst21 / fSlow56));
		float fSlow65 = std::exp(-(fConst22 / fSlow56)) / fSlow64 + -1.0f;
		float fSlow66 = Ffi_flute_faustpower2_f(fSlow64);
		float fSlow67 = 1.0f - fSlow66 * fConst15;
		float fSlow68 = 1.0f - fSlow66;
		float fSlow69 = 1.0f / fSlow68 * fSlow67 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_flute_faustpower2_f(fSlow68) * Ffi_flute_faustpower2_f(fSlow67) + -1.0f));
		float fSlow70 = std::exp(-(fConst28 / fSlow56));
		float fSlow71 = std::exp(-(fConst29 / fSlow56)) / fSlow70 + -1.0f;
		float fSlow72 = Ffi_flute_faustpower2_f(fSlow70);
		float fSlow73 = 1.0f - fSlow72 * fConst15;
		float fSlow74 = 1.0f - fSlow72;
		float fSlow75 = 1.0f / fSlow74 * fSlow73 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_flute_faustpower2_f(fSlow74) * Ffi_flute_faustpower2_f(fSlow73) + -1.0f));
		float fSlow76 = std::exp(-(fConst35 / fSlow56));
		float fSlow77 = std::exp(-(fConst36 / fSlow56)) / fSlow76 + -1.0f;
		float fSlow78 = Ffi_flute_faustpower2_f(fSlow76);
		float fSlow79 = 1.0f - fSlow78 * fConst15;
		float fSlow80 = 1.0f - fSlow78;
		float fSlow81 = 1.0f / fSlow80 * fSlow79 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_flute_faustpower2_f(fSlow80) * Ffi_flute_faustpower2_f(fSlow79) + -1.0f));
		float fSlow82 = std::exp(-(fConst42 / fSlow56));
		float fSlow83 = std::exp(-(fConst43 / fSlow56)) / fSlow82 + -1.0f;
		float fSlow84 = Ffi_flute_faustpower2_f(fSlow82);
		float fSlow85 = 1.0f - fSlow84 * fConst15;
		float fSlow86 = 1.0f - fSlow84;
		float fSlow87 = 1.0f / fSlow86 * fSlow85 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_flute_faustpower2_f(fSlow86) * Ffi_flute_faustpower2_f(fSlow85) + -1.0f));
		float fSlow88 = std::exp(-(fConst49 / fSlow56));
		float fSlow89 = std::exp(-(fConst50 / fSlow56)) / fSlow88 + -1.0f;
		float fSlow90 = Ffi_flute_faustpower2_f(fSlow88);
		float fSlow91 = 1.0f - fSlow90 * fConst15;
		float fSlow92 = 1.0f - fSlow90;
		float fSlow93 = 1.0f / fSlow92 * fSlow91 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_flute_faustpower2_f(fSlow92) * Ffi_flute_faustpower2_f(fSlow91) + -1.0f));
		float fSlow94 = std::exp(-(fConst56 / fSlow56));
		float fSlow95 = std::exp(-(fConst57 / fSlow56)) / fSlow94 + -1.0f;
		float fSlow96 = Ffi_flute_faustpower2_f(fSlow94);
		float fSlow97 = 1.0f - fSlow96 * fConst15;
		float fSlow98 = 1.0f - fSlow96;
		float fSlow99 = 1.0f / fSlow98 * fSlow97 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_flute_faustpower2_f(fSlow98) * Ffi_flute_faustpower2_f(fSlow97) + -1.0f));
		float fSlow100 = std::exp(-(fConst63 / fSlow56));
		float fSlow101 = std::exp(-(fConst64 / fSlow56)) / fSlow100 + -1.0f;
		float fSlow102 = Ffi_flute_faustpower2_f(fSlow100);
		float fSlow103 = 1.0f - fSlow102 * fConst15;
		float fSlow104 = 1.0f - fSlow102;
		float fSlow105 = 1.0f / fSlow104 * fSlow103 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_flute_faustpower2_f(fSlow104) * Ffi_flute_faustpower2_f(fSlow103) + -1.0f));
		float fSlow106 = 0.525f / std::sqrt(2.0f * fSlow56);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iVec1[0] = 1;
			fRec0[0] = fConst1 * (fRec0[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0));
			float fTemp0 = 1.0f - fRec0[0] - fSlow0;
			fVec2[0] = fSlow1;
			fRec4[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec2[1] - fSlow1) + fRec4[1]);
			float fTemp1 = fSlow10 * fRec1[(IOTA0 - iSlow9) & 8191] + fSlow8 * fRec1[(IOTA0 - iSlow6) & 8191];
			fVec3[0] = fTemp1;
			fVec4[0] = fSlow15;
			iRec5[0] = iSlow16 * (iRec5[1] + 1);
			float fTemp2 = fSlow17 * float(iRec5[0]);
			fRec6[0] = fSlow19 + fRec6[1] * float(fVec4[1] >= fSlow15);
			float fTemp3 = std::max<float>(0.0f, std::min<float>(fSlow20 * fRec6[0], 1.0f) - fTemp2);
			float fTemp4 = fSlow1 + fRec4[0];
			float fTemp5 = fTemp4 * fTemp3 * (fSlow14 * fTemp1 + fSlow13 * (fTemp1 + fVec3[1]) + fSlow12 * Ffi_flute_faustpower2_f(fTemp1));
			float fTemp6 = std::cos(fTemp5);
			float fTemp7 = std::sin(fTemp5);
			float fTemp8 = fTemp1 * fTemp6 - fTemp7 * fRec7[1];
			float fTemp9 = fTemp6 * fTemp8 - fTemp7 * fRec8[1];
			float fTemp10 = fTemp6 * fTemp9 - fTemp7 * fRec9[1];
			float fTemp11 = fTemp6 * fTemp10 - fTemp7 * fRec10[1];
			float fTemp12 = fTemp6 * fTemp11 - fTemp7 * fRec11[1];
			fRec12[0] = fTemp6 * fTemp12 - fTemp7 * fRec12[1];
			fRec11[0] = fTemp7 * fTemp12 + fTemp6 * fRec12[1];
			fRec10[0] = fTemp7 * fTemp11 + fTemp6 * fRec11[1];
			fRec9[0] = fTemp7 * fTemp10 + fTemp6 * fRec10[1];
			fRec8[0] = fTemp7 * fTemp9 + fTemp6 * fRec9[1];
			fRec7[0] = fTemp7 * fTemp8 + fTemp6 * fRec8[1];
			int iTemp13 = 1 - iVec1[1];
			fVec6[0] = fSlow22;
			fRec16[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec6[1] - fSlow22) + fRec16[1]);
			float fTemp14 = fConst3 * (fSlow24 + fSlow23 * (fSlow22 + fRec16[0]));
			float fTemp15 = 1.0737418e+09f * (fTemp14 - std::rint(fTemp14));
			float fTemp16 = std::floor(fTemp15);
			int iTemp17 = iRec15[1] + int(16777216.0f * (fTemp15 - fTemp16));
			iRec14[0] = ((iTemp13) ? 0 : (iRec14[1] + int(fTemp16) + (iTemp17 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp13) ? 0 : iTemp17 & 16777215);
			float fTemp18 = 3.1415927f * fTemp4 * ftbl0Ffi_fluteSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec14[0] >> 6)), 65535))] * fTemp3;
			float fTemp19 = std::cos(fTemp18);
			float fTemp20 = std::sin(fTemp18);
			float fTemp21 = fTemp1 * fTemp19 - fTemp20 * fRec17[1];
			float fTemp22 = fTemp19 * fTemp21 - fTemp20 * fRec18[1];
			float fTemp23 = fTemp19 * fTemp22 - fTemp20 * fRec19[1];
			float fTemp24 = fTemp19 * fTemp23 - fTemp20 * fRec20[1];
			float fTemp25 = fTemp19 * fTemp24 - fTemp20 * fRec21[1];
			fRec22[0] = fTemp19 * fTemp25 - fTemp20 * fRec22[1];
			fRec21[0] = fTemp20 * fTemp25 + fTemp19 * fRec22[1];
			fRec20[0] = fTemp20 * fTemp24 + fTemp19 * fRec21[1];
			fRec19[0] = fTemp20 * fTemp23 + fTemp19 * fRec20[1];
			fRec18[0] = fTemp20 * fTemp22 + fTemp19 * fRec19[1];
			fRec17[0] = fTemp20 * fTemp21 + fTemp19 * fRec18[1];
			fRec3[0] = fConst6 * fRec3[1] - fConst5 * (fSlow25 * (fTemp1 * fTemp20 + fRec17[1] * fTemp19) + fSlow21 * (fTemp4 * (fTemp1 * fTemp7 + fRec7[1] * fTemp6) + fTemp1 * (1.0f - fRec4[0] - fSlow1)));
			fRec2[0] = fRec3[0] + fConst7 * fRec2[1] - fRec3[1];
			float fTemp26 = 0.5f * fRec2[0];
			int iTemp27 = iSlow29 + iRec24[1];
			iRec23[0] = ((iTemp13) ? 0 : (iSlow30 + iRec23[1] + (iTemp27 >> 24)) & 1073741823);
			iRec24[0] = ((iTemp13) ? 0 : iTemp27 & 16777215);
			iRec25[0] = iSlow18 & (iRec25[1] | (fRec27[1] >= 1.0f));
			iRec26[0] = iSlow18 * (iRec26[1] + 1);
			int iTemp28 = iSlow31 & (fRec27[1] > 0.0f);
			float fTemp29 = float(iRec26[1]);
			fRec27[0] = (fSlow35 * float(((((iRec25[1] == 0) & iSlow18) & (fRec27[1] < 1.0f)) & (fTemp29 > fSlow33)) * (1 - (fTemp29 < fSlow34))) + fRec27[1] * (1.0f - fSlow32 * float(iTemp28))) * float((iTemp28 == 0) | (fRec27[1] >= 1e-06f));
			iRec28[0] = 1103515245 * iRec28[1] + 12345;
			float fTemp30 = fSlow38 * std::max<float>(0.0f, std::min<float>(fSlow40 * fRec6[0], std::max<float>(fSlow41 * (fSlow39 - fRec6[0]) + 1.0f, 0.8f)) * (1.0f - fTemp2)) * (fSlow37 * float(iRec28[0]) + fSlow36 * fRec27[0] * ftbl0Ffi_fluteSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec23[0] >> 6)), 65535))] + 1.0f) + (1e-15f - fTemp26);
			fVec7[IOTA0 & 8191] = fTemp30;
			float fTemp31 = fSlow48 * fVec7[(IOTA0 - iSlow47) & 8191] + fSlow46 * fVec7[(IOTA0 - iSlow44) & 8191];
			float fTemp32 = fTemp31 * (Ffi_flute_faustpower2_f(fTemp31) + -1.0f);
			float fTemp33 = float(fTemp32 > 1.0f) + fTemp32 * float(fTemp32 <= 1.0f);
			fRec1[IOTA0 & 8191] = fTemp33 * float(fTemp33 >= -1.0f) + fTemp26 + float(-(fTemp33 < -1.0f));
			float fTemp34 = fRec1[IOTA0 & 8191];
			fVec8[IOTA0 & 8191] = fSlow53 * fTemp34;
			float fTemp35 = fVec8[(IOTA0 - iSlow54) & 8191];
			float fTemp36 = fSlow0 + fRec0[0];
			float fTemp37 = fSlow55 * fTemp36 * fTemp35;
			float fTemp38 = fRec33[1] - fRec39[1];
			fRec39[0] = fRec39[1] + fConst10 * fTemp38;
			float fRec40 = fRec39[1] + fConst9 * fTemp38;
			float fTemp39 = fSlow57 * (fRec33[1] + fSlow58 * fRec40);
			fVec9[0] = fTemp39;
			fRec41[0] = fSlow62 * (fRec41[1] + std::min<float>(3.4028235e+38f, fVec9[1] - fTemp39));
			fVec10[IOTA0 & 65535] = 0.35355338f * (fRec41[0] + fTemp39) + 1e-20f;
			float fTemp40 = fVec10[(IOTA0 - iConst17) & 65535] + fTemp37 - 0.6f * fRec37[1];
			fVec11[IOTA0 & 8191] = fTemp40;
			fRec37[0] = fVec11[(IOTA0 - iConst18) & 8191];
			float fRec38 = 0.6f * fTemp40;
			float fTemp41 = fSlow63 * fTemp34 * fTemp36;
			float fTemp42 = fRec29[1] - fRec44[1];
			fRec44[0] = fRec44[1] + fConst10 * fTemp42;
			float fRec45 = fRec44[1] + fConst9 * fTemp42;
			float fTemp43 = fSlow64 * (fRec29[1] + fSlow65 * fRec45);
			fVec12[0] = fTemp43;
			fRec46[0] = fSlow69 * (fRec46[1] + std::min<float>(3.4028235e+38f, fVec12[1] - fTemp43));
			fVec13[IOTA0 & 32767] = 0.35355338f * (fRec46[0] + fTemp43) + 1e-20f;
			float fTemp44 = fVec13[(IOTA0 - iConst24) & 32767] + fTemp41 - 0.6f * fRec42[1];
			fVec14[IOTA0 & 4095] = fTemp44;
			fRec42[0] = fVec14[(IOTA0 - iConst25) & 4095];
			float fRec43 = 0.6f * fTemp44;
			float fTemp45 = fRec43 + fRec38;
			float fTemp46 = fRec31[1] - fRec49[1];
			fRec49[0] = fRec49[1] + fConst10 * fTemp46;
			float fRec50 = fRec49[1] + fConst9 * fTemp46;
			float fTemp47 = fSlow70 * (fRec31[1] + fSlow71 * fRec50);
			fVec15[0] = fTemp47;
			fRec51[0] = fSlow75 * (fRec51[1] + std::min<float>(3.4028235e+38f, fVec15[1] - fTemp47));
			fVec16[IOTA0 & 32767] = 0.35355338f * (fRec51[0] + fTemp47) + 1e-20f;
			float fTemp48 = fVec16[(IOTA0 - iConst31) & 32767] - (fTemp41 + 0.6f * fRec47[1]);
			fVec17[IOTA0 & 8191] = fTemp48;
			fRec47[0] = fVec17[(IOTA0 - iConst32) & 8191];
			float fRec48 = 0.6f * fTemp48;
			float fTemp49 = fRec35[1] - fRec54[1];
			fRec54[0] = fRec54[1] + fConst10 * fTemp49;
			float fRec55 = fRec54[1] + fConst9 * fTemp49;
			float fTemp50 = fSlow76 * (fRec35[1] + fSlow77 * fRec55);
			fVec18[0] = fTemp50;
			fRec56[0] = fSlow81 * (fRec56[1] + std::min<float>(3.4028235e+38f, fVec18[1] - fTemp50));
			fVec19[IOTA0 & 32767] = 0.35355338f * (fRec56[0] + fTemp50) + 1e-20f;
			float fTemp51 = fVec19[(IOTA0 - iConst38) & 32767] - (fTemp37 + 0.6f * fRec52[1]);
			fVec20[IOTA0 & 4095] = fTemp51;
			fRec52[0] = fVec20[(IOTA0 - iConst39) & 4095];
			float fRec53 = 0.6f * fTemp51;
			float fTemp52 = fRec53 + fRec48 + fTemp45;
			float fTemp53 = fRec30[1] - fRec59[1];
			fRec59[0] = fRec59[1] + fConst10 * fTemp53;
			float fRec60 = fRec59[1] + fConst9 * fTemp53;
			float fTemp54 = fSlow82 * (fRec30[1] + fSlow83 * fRec60);
			fVec21[0] = fTemp54;
			fRec61[0] = fSlow87 * (fRec61[1] + std::min<float>(3.4028235e+38f, fVec21[1] - fTemp54));
			fVec22[IOTA0 & 65535] = 0.35355338f * (fRec61[0] + fTemp54) + 1e-20f;
			float fTemp55 = fVec22[(IOTA0 - iConst45) & 65535] + fTemp41 + 0.6f * fRec57[1];
			fVec23[IOTA0 & 8191] = fTemp55;
			fRec57[0] = fVec23[(IOTA0 - iConst46) & 8191];
			float fRec58 = -(0.6f * fTemp55);
			float fTemp56 = fRec34[1] - fRec64[1];
			fRec64[0] = fRec64[1] + fConst10 * fTemp56;
			float fRec65 = fRec64[1] + fConst9 * fTemp56;
			float fTemp57 = fSlow88 * (fRec34[1] + fSlow89 * fRec65);
			fVec24[0] = fTemp57;
			fRec66[0] = fSlow93 * (fRec66[1] + std::min<float>(3.4028235e+38f, fVec24[1] - fTemp57));
			fVec25[IOTA0 & 65535] = 0.35355338f * (fRec66[0] + fTemp57) + 1e-20f;
			float fTemp58 = fVec25[(IOTA0 - iConst52) & 65535] + fTemp37 + 0.6f * fRec62[1];
			fVec26[IOTA0 & 8191] = fTemp58;
			fRec62[0] = fVec26[(IOTA0 - iConst53) & 8191];
			float fRec63 = -(0.6f * fTemp58);
			float fTemp59 = fRec32[1] - fRec69[1];
			fRec69[0] = fRec69[1] + fConst10 * fTemp59;
			float fRec70 = fRec69[1] + fConst9 * fTemp59;
			float fTemp60 = fSlow94 * (fRec32[1] + fSlow95 * fRec70);
			fVec27[0] = fTemp60;
			fRec71[0] = fSlow99 * (fRec71[1] + std::min<float>(3.4028235e+38f, fVec27[1] - fTemp60));
			fVec28[IOTA0 & 65535] = 0.35355338f * (fRec71[0] + fTemp60) + 1e-20f;
			float fTemp61 = 0.6f * fRec67[1] + fVec28[(IOTA0 - iConst59) & 65535];
			fVec29[IOTA0 & 8191] = fTemp61 - fTemp41;
			fRec67[0] = fVec29[(IOTA0 - iConst60) & 8191];
			float fRec68 = 0.6f * (fTemp41 - fTemp61);
			float fTemp62 = fRec36[1] - fRec74[1];
			fRec74[0] = fRec74[1] + fConst10 * fTemp62;
			float fRec75 = fRec74[1] + fConst9 * fTemp62;
			float fTemp63 = fSlow100 * (fRec36[1] + fSlow101 * fRec75);
			fVec30[0] = fTemp63;
			fRec76[0] = fSlow105 * (fRec76[1] + std::min<float>(3.4028235e+38f, fVec30[1] - fTemp63));
			fVec31[IOTA0 & 65535] = 0.35355338f * (fRec76[0] + fTemp63) + 1e-20f;
			float fTemp64 = 0.6f * fRec72[1] + fVec31[(IOTA0 - iConst66) & 65535];
			fVec32[IOTA0 & 4095] = fTemp64 - fTemp37;
			fRec72[0] = fVec32[(IOTA0 - iConst67) & 4095];
			float fRec73 = 0.6f * (fTemp37 - fTemp64);
			fRec29[0] = fRec72[1] + fRec67[1] + fRec62[1] + fRec57[1] + fRec52[1] + fRec47[1] + fRec37[1] + fRec42[1] + fRec73 + fRec68 + fRec63 + fRec58 + fTemp52;
			fRec30[0] = fRec52[1] + fRec47[1] + fRec37[1] + fRec42[1] + fTemp52 - (fRec72[1] + fRec67[1] + fRec62[1] + fRec57[1] + fRec73 + fRec68 + fRec58 + fRec63);
			float fTemp65 = fRec48 + fRec53;
			fRec31[0] = fRec62[1] + fRec57[1] + fRec37[1] + fRec42[1] + fRec63 + fRec58 + fTemp45 - (fRec72[1] + fRec67[1] + fRec52[1] + fRec47[1] + fRec73 + fRec68 + fTemp65);
			fRec32[0] = fRec72[1] + fRec67[1] + fRec37[1] + fRec42[1] + fRec73 + fRec68 + fTemp45 - (fRec62[1] + fRec57[1] + fRec52[1] + fRec47[1] + fRec63 + fRec58 + fTemp65);
			float fTemp66 = fRec38 + fRec53;
			float fTemp67 = fRec43 + fRec48;
			fRec33[0] = fRec67[1] + fRec57[1] + fRec47[1] + fRec42[1] + fRec68 + fRec58 + fTemp67 - (fRec72[1] + fRec62[1] + fRec52[1] + fRec37[1] + fRec73 + fRec63 + fTemp66);
			fRec34[0] = fRec72[1] + fRec62[1] + fRec47[1] + fRec42[1] + fRec73 + fRec63 + fTemp67 - (fRec67[1] + fRec57[1] + fRec52[1] + fRec37[1] + fRec68 + fRec58 + fTemp66);
			float fTemp68 = fRec38 + fRec48;
			float fTemp69 = fRec43 + fRec53;
			fRec35[0] = fRec72[1] + fRec57[1] + fRec52[1] + fRec42[1] + fRec73 + fRec58 + fTemp69 - (fRec67[1] + fRec62[1] + fRec47[1] + fRec37[1] + fRec68 + fRec63 + fTemp68);
			fRec36[0] = fRec67[1] + fRec62[1] + fRec52[1] + fRec42[1] + fRec68 + fRec63 + fTemp69 - (fRec72[1] + fRec57[1] + fRec47[1] + fRec37[1] + fRec73 + fRec58 + fTemp68);
			output0[i0] = FAUSTFLOAT(fSlow106 * (fRec30[0] + fRec31[0]) + fSlow52 * fTemp34 * fTemp0);
			output1[i0] = FAUSTFLOAT(fSlow106 * (fRec30[0] - fRec31[0]) + fSlow49 * fTemp35 * fTemp0);
			fVec0[1] = fVec0[0];
			iVec1[1] = iVec1[0];
			fRec0[1] = fRec0[0];
			fVec2[1] = fVec2[0];
			fRec4[1] = fRec4[0];
			IOTA0 = IOTA0 + 1;
			fVec3[1] = fVec3[0];
			fVec4[1] = fVec4[0];
			iRec5[1] = iRec5[0];
			fRec6[1] = fRec6[0];
			fRec12[1] = fRec12[0];
			fRec11[1] = fRec11[0];
			fRec10[1] = fRec10[0];
			fRec9[1] = fRec9[0];
			fRec8[1] = fRec8[0];
			fRec7[1] = fRec7[0];
			fVec6[1] = fVec6[0];
			fRec16[1] = fRec16[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			fRec22[1] = fRec22[0];
			fRec21[1] = fRec21[0];
			fRec20[1] = fRec20[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			fRec17[1] = fRec17[0];
			fRec3[1] = fRec3[0];
			fRec2[1] = fRec2[0];
			iRec23[1] = iRec23[0];
			iRec24[1] = iRec24[0];
			iRec25[1] = iRec25[0];
			iRec26[1] = iRec26[0];
			fRec27[1] = fRec27[0];
			iRec28[1] = iRec28[0];
			fRec39[1] = fRec39[0];
			fVec9[1] = fVec9[0];
			fRec41[1] = fRec41[0];
			fRec37[1] = fRec37[0];
			fRec44[1] = fRec44[0];
			fVec12[1] = fVec12[0];
			fRec46[1] = fRec46[0];
			fRec42[1] = fRec42[0];
			fRec49[1] = fRec49[0];
			fVec15[1] = fVec15[0];
			fRec51[1] = fRec51[0];
			fRec47[1] = fRec47[0];
			fRec54[1] = fRec54[0];
			fVec18[1] = fVec18[0];
			fRec56[1] = fRec56[0];
			fRec52[1] = fRec52[0];
			fRec59[1] = fRec59[0];
			fVec21[1] = fVec21[0];
			fRec61[1] = fRec61[0];
			fRec57[1] = fRec57[0];
			fRec64[1] = fRec64[0];
			fVec24[1] = fVec24[0];
			fRec66[1] = fRec66[0];
			fRec62[1] = fRec62[0];
			fRec69[1] = fRec69[0];
			fVec27[1] = fVec27[0];
			fRec71[1] = fRec71[0];
			fRec67[1] = fRec67[0];
			fRec74[1] = fRec74[0];
			fVec30[1] = fVec30[0];
			fRec76[1] = fRec76[0];
			fRec72[1] = fRec72[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
		}
	}
};
dsp* makeFfi_flute()    { return new Ffi_flute(); }

class Ffi_flute2SIG0 {
  private:
	int iVec5[2];
	int iRec13[2];
  public:
	int getNumInputsFfi_flute2SIG0() {
		return 0;
	}
	int getNumOutputsFfi_flute2SIG0() {
		return 1;
	}
	void instanceInitFfi_flute2SIG0(int sample_rate) {
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iVec5[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec13[l16] = 0;
		}
	}
	void fillFfi_flute2SIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec5[0] = 1;
			iRec13[0] = (iVec5[1] + iRec13[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec13[0]));
			iVec5[1] = iVec5[0];
			iRec13[1] = iRec13[0];
		}
	}
};
static Ffi_flute2SIG0* newFfi_flute2SIG0() { return (Ffi_flute2SIG0*)new Ffi_flute2SIG0(); }
static void deleteFfi_flute2SIG0(Ffi_flute2SIG0* dsp) { delete dsp; }
static float Ffi_flute2_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Ffi_flute2SIG0[65536];
static float Ffi_flute2_faustpower3_f(float value) {
	return value * value * value;
}
class Ffi_flute2 : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	int iVec1[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec0[2];
	FAUSTFLOAT fButton0;
	int iVec2[2];
	int iRec1[2];
	FAUSTFLOAT fHslider1;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fVec3[2];
	float fRec6[2];
	int IOTA0;
	FAUSTFLOAT fEntry0;
	float fVec4[2];
	FAUSTFLOAT fEntry1;
	float fConst2;
	FAUSTFLOAT fHslider4;
	float fRec12[2];
	float fRec11[2];
	float fRec10[2];
	float fRec9[2];
	float fRec8[2];
	float fRec7[2];
	FAUSTFLOAT fHslider5;
	float fVec6[2];
	float fRec16[2];
	float fConst3;
	int iRec14[2];
	int iRec15[2];
	float fRec22[2];
	float fRec21[2];
	float fRec20[2];
	float fRec19[2];
	float fRec18[2];
	float fRec17[2];
	FAUSTFLOAT fHslider6;
	int iRec23[2];
	int iRec24[2];
	int iRec25[2];
	int iRec26[2];
	FAUSTFLOAT fHslider7;
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT fHslider9;
	float fRec27[2];
	FAUSTFLOAT fHslider10;
	int iRec28[2];
	FAUSTFLOAT fHslider11;
	FAUSTFLOAT fCheckbox0;
	int iVec7[2];
	int iRec29[2];
	FAUSTFLOAT fHslider12;
	float fRec30[2];
	FAUSTFLOAT fHslider13;
	FAUSTFLOAT fHslider14;
	FAUSTFLOAT fHslider15;
	float fVec8[2];
	float fRec31[2];
	float fVec9[8192];
	float fConst4;
	float fConst6;
	float fConst7;
	float fRec4[2];
	float fRec3[8192];
	FAUSTFLOAT fHslider16;
	FAUSTFLOAT fEntry2;
	float fVec10[8192];
	FAUSTFLOAT fHslider17;
	float fConst9;
	float fConst10;
	float fRec42[2];
	FAUSTFLOAT fHslider18;
	float fConst13;
	float fConst14;
	float fVec11[2];
	float fConst15;
	float fRec44[2];
	float fVec12[65536];
	int iConst17;
	float fVec13[8192];
	int iConst18;
	float fRec40[2];
	float fRec47[2];
	float fConst21;
	float fConst22;
	float fVec14[2];
	float fRec49[2];
	float fVec15[32768];
	int iConst24;
	float fVec16[4096];
	int iConst25;
	float fRec45[2];
	float fRec52[2];
	float fConst28;
	float fConst29;
	float fVec17[2];
	float fRec54[2];
	float fVec18[32768];
	int iConst31;
	float fVec19[8192];
	int iConst32;
	float fRec50[2];
	float fRec57[2];
	float fConst35;
	float fConst36;
	float fVec20[2];
	float fRec59[2];
	float fVec21[32768];
	int iConst38;
	float fVec22[4096];
	int iConst39;
	float fRec55[2];
	float fRec62[2];
	float fConst42;
	float fConst43;
	float fVec23[2];
	float fRec64[2];
	float fVec24[65536];
	int iConst45;
	float fVec25[8192];
	int iConst46;
	float fRec60[2];
	float fRec67[2];
	float fConst49;
	float fConst50;
	float fVec26[2];
	float fRec69[2];
	float fVec27[65536];
	int iConst52;
	float fVec28[8192];
	int iConst53;
	float fRec65[2];
	float fRec72[2];
	float fConst56;
	float fConst57;
	float fVec29[2];
	float fRec74[2];
	float fVec30[65536];
	int iConst59;
	float fVec31[8192];
	int iConst60;
	float fRec70[2];
	float fRec77[2];
	float fConst63;
	float fConst64;
	float fVec32[2];
	float fRec79[2];
	float fVec33[65536];
	int iConst66;
	float fVec34[4096];
	int iConst67;
	float fRec75[2];
	float fRec32[2];
	float fRec33[2];
	float fRec34[2];
	float fRec35[2];
	float fRec36[2];
	float fRec37[2];
	float fRec38[2];
	float fRec39[2];
 public:
	Ffi_flute2() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffi_flute2SIG0* sig0 = newFfi_flute2SIG0();
		sig0->instanceInitFfi_flute2SIG0(sample_rate);
		sig0->fillFfi_flute2SIG0(65536, ftbl0Ffi_flute2SIG0);
		deleteFfi_flute2SIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f - 44.1f / fConst0;
		fConst2 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst3 = 1.0f / fConst0;
		fConst4 = 0.5f * fConst0;
		float fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(6283.1855f / fConst0, 1.5676547f)));
		fConst6 = fConst5 * std::min<float>(3.4028235e+38f, 1.0f / (fConst5 + 1.0f));
		fConst7 = 2.0f * fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst9 = fConst8 * std::min<float>(3.4028235e+38f, 1.0f / (fConst8 + 1.0f));
		fConst10 = 2.0f * fConst9;
		float fConst11 = std::floor(0.174713f * fConst0 + 0.5f);
		float fConst12 = fConst11 / fConst0;
		fConst13 = 3.4538777f * fConst12;
		fConst14 = 2.3025851f * fConst12;
		fConst15 = ((6e+03f > (0.49f * fConst0)) ? -1.0f : std::cos(37699.113f / fConst0));
		float fConst16 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst17 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst11 + (-1.0f - fConst16))));
		iConst18 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst16 + -1.0f)));
		float fConst19 = std::floor(0.153129f * fConst0 + 0.5f);
		float fConst20 = fConst19 / fConst0;
		fConst21 = 3.4538777f * fConst20;
		fConst22 = 2.3025851f * fConst20;
		float fConst23 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst24 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst19 + (-1.0f - fConst23))));
		iConst25 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst23 + -1.0f)));
		float fConst26 = std::floor(0.127837f * fConst0 + 0.5f);
		float fConst27 = fConst26 / fConst0;
		fConst28 = 3.4538777f * fConst27;
		fConst29 = 2.3025851f * fConst27;
		float fConst30 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst31 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst26 + (-1.0f - fConst30))));
		iConst32 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst30 + -1.0f)));
		float fConst33 = std::floor(0.125f * fConst0 + 0.5f);
		float fConst34 = fConst33 / fConst0;
		fConst35 = 3.4538777f * fConst34;
		fConst36 = 2.3025851f * fConst34;
		float fConst37 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst38 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst33 + (-1.0f - fConst37))));
		iConst39 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst37 + -1.0f)));
		float fConst40 = std::floor(0.210389f * fConst0 + 0.5f);
		float fConst41 = fConst40 / fConst0;
		fConst42 = 3.4538777f * fConst41;
		fConst43 = 2.3025851f * fConst41;
		float fConst44 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst45 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst40 + (-1.0f - fConst44))));
		iConst46 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst44 + -1.0f)));
		float fConst47 = std::floor(0.192303f * fConst0 + 0.5f);
		float fConst48 = fConst47 / fConst0;
		fConst49 = 3.4538777f * fConst48;
		fConst50 = 2.3025851f * fConst48;
		float fConst51 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst52 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst47 + (-1.0f - fConst51))));
		iConst53 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst51 + -1.0f)));
		float fConst54 = std::floor(0.256891f * fConst0 + 0.5f);
		float fConst55 = fConst54 / fConst0;
		fConst56 = 3.4538777f * fConst55;
		fConst57 = 2.3025851f * fConst55;
		float fConst58 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst59 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst54 + (-1.0f - fConst58))));
		iConst60 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst58 + -1.0f)));
		float fConst61 = std::floor(0.219991f * fConst0 + 0.5f);
		float fConst62 = fConst61 / fConst0;
		fConst63 = 3.4538777f * fConst62;
		fConst64 = 2.3025851f * fConst62;
		float fConst65 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst66 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst61 + (-1.0f - fConst65))));
		iConst67 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst65 + -1.0f)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.137f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(0.1f);
		fHslider2 = FAUSTFLOAT(0.1f);
		fHslider3 = FAUSTFLOAT(0.0f);
		fEntry0 = FAUSTFLOAT(4.4e+02f);
		fEntry1 = FAUSTFLOAT(0.0f);
		fHslider4 = FAUSTFLOAT(0.1f);
		fHslider5 = FAUSTFLOAT(2.2e+02f);
		fHslider6 = FAUSTFLOAT(5.0f);
		fHslider7 = FAUSTFLOAT(0.2f);
		fHslider8 = FAUSTFLOAT(0.1f);
		fHslider9 = FAUSTFLOAT(0.5f);
		fHslider10 = FAUSTFLOAT(0.1f);
		fHslider11 = FAUSTFLOAT(0.1f);
		fCheckbox0 = FAUSTFLOAT(0.0f);
		fHslider12 = FAUSTFLOAT(1.0f);
		fHslider13 = FAUSTFLOAT(0.05f);
		fHslider14 = FAUSTFLOAT(0.2f);
		fHslider15 = FAUSTFLOAT(0.9f);
		fHslider16 = FAUSTFLOAT(0.6f);
		fEntry2 = FAUSTFLOAT(1.0f);
		fHslider17 = FAUSTFLOAT(0.5f);
		fHslider18 = FAUSTFLOAT(0.72f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iVec2[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec1[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec6[l7] = 0.0f;
		}
		IOTA0 = 0;
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec4[l8] = 0.0f;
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
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fVec6[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec16[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec14[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec15[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec22[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec21[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec20[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec19[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec18[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec17[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			iRec23[l27] = 0;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			iRec24[l28] = 0;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			iRec25[l29] = 0;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			iRec26[l30] = 0;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec27[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			iRec28[l32] = 0;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			iVec7[l33] = 0;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			iRec29[l34] = 0;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec30[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fVec8[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec31[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 8192; l38 = l38 + 1) {
			fVec9[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec4[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 8192; l40 = l40 + 1) {
			fRec3[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 8192; l41 = l41 + 1) {
			fVec10[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec42[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fVec11[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec44[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 65536; l45 = l45 + 1) {
			fVec12[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 8192; l46 = l46 + 1) {
			fVec13[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec40[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec47[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fVec14[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec49[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 32768; l51 = l51 + 1) {
			fVec15[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 4096; l52 = l52 + 1) {
			fVec16[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec45[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec52[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fVec17[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec54[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 32768; l57 = l57 + 1) {
			fVec18[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 8192; l58 = l58 + 1) {
			fVec19[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec50[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec57[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fVec20[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec59[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 32768; l63 = l63 + 1) {
			fVec21[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 4096; l64 = l64 + 1) {
			fVec22[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec55[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec62[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fVec23[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec64[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 65536; l69 = l69 + 1) {
			fVec24[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 8192; l70 = l70 + 1) {
			fVec25[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec60[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec67[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fVec26[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec69[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 65536; l75 = l75 + 1) {
			fVec27[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 8192; l76 = l76 + 1) {
			fVec28[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec65[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec72[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fVec29[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec74[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 65536; l81 = l81 + 1) {
			fVec30[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 8192; l82 = l82 + 1) {
			fVec31[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec70[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec77[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fVec32[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec79[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 65536; l87 = l87 + 1) {
			fVec33[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 4096; l88 = l88 + 1) {
			fVec34[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec75[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec32[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec33[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec34[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec35[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec36[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fRec37[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			fRec38[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			fRec39[l97] = 0.0f;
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
	virtual Ffi_flute2* clone() {
		return new Ffi_flute2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("flute");
		ui_interface->openHorizontalBox("Basic_Parameters");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "tooltip", "Tone frequency");
		ui_interface->declare(&fEntry0, "unit", "Hz");
		ui_interface->addNumEntry("freq", &fEntry0, FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fEntry2, "1", "");
		ui_interface->declare(&fEntry2, "tooltip", "Gain (value between 0 and 1)");
		ui_interface->addNumEntry("gain", &fEntry2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fButton0, "1", "");
		ui_interface->declare(&fButton0, "tooltip", "noteOn = 1, noteOff = 0");
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Envelopes_and_Vibrato");
		ui_interface->openVerticalBox("Global_Envelope_Parameters");
		ui_interface->declare(&fHslider2, "6", "");
		ui_interface->declare(&fHslider2, "tooltip", "Global envelope attack duration");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Glob_Env_Attack", &fHslider2, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider1, "6", "");
		ui_interface->declare(&fHslider1, "tooltip", "Global envelope release duration");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Glob_Env_Release", &fHslider1, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Pressure_Envelope_Parameters");
		ui_interface->declare(&fHslider13, "5", "");
		ui_interface->declare(&fHslider13, "tooltip", "Pressure envelope attack duration");
		ui_interface->declare(&fHslider13, "unit", "s");
		ui_interface->addHorizontalSlider("Press_Env_Attack", &fHslider13, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider14, "5", "");
		ui_interface->declare(&fHslider14, "tooltip", "Pressure envelope decay duration");
		ui_interface->declare(&fHslider14, "unit", "s");
		ui_interface->addHorizontalSlider("Press_Env_Decay", &fHslider14, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider12, "5", "");
		ui_interface->declare(&fHslider12, "tooltip", "Pressure envelope release duration");
		ui_interface->declare(&fHslider12, "unit", "s");
		ui_interface->addHorizontalSlider("Press_Env_Release", &fHslider12, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fCheckbox0, "5", "");
		ui_interface->declare(&fCheckbox0, "tooltip", "Activate Pressure envelope");
		ui_interface->declare(&fCheckbox0, "unit", "s");
		ui_interface->addCheckButton("Pressure_Env", &fCheckbox0);
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Vibrato_Parameters");
		ui_interface->declare(&fHslider9, "4", "");
		ui_interface->declare(&fHslider9, "tooltip", "Vibrato attack duration");
		ui_interface->declare(&fHslider9, "unit", "s");
		ui_interface->addHorizontalSlider("Vibrato_Attack", &fHslider9, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider8, "4", "");
		ui_interface->declare(&fHslider8, "tooltip", "Vibrato silence duration before attack");
		ui_interface->declare(&fHslider8, "unit", "s");
		ui_interface->addHorizontalSlider("Vibrato_Begin", &fHslider8, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider6, "4", "");
		ui_interface->declare(&fHslider6, "unit", "Hz");
		ui_interface->addHorizontalSlider("Vibrato_Freq", &fHslider6, FAUSTFLOAT(5.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider10, "4", "");
		ui_interface->declare(&fHslider10, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Vibrato_Gain", &fHslider10, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider7, "4", "");
		ui_interface->declare(&fHslider7, "tooltip", "Vibrato release duration");
		ui_interface->declare(&fHslider7, "unit", "s");
		ui_interface->addHorizontalSlider("Vibrato_Release", &fHslider7, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Physical_and_Nonlinearity");
		ui_interface->openVerticalBox("Nonlinear_Filter_Parameters");
		ui_interface->declare(&fHslider5, "3", "");
		ui_interface->declare(&fHslider5, "tooltip", "Frequency of the sine wave for the modulation of theta (works if Modulation Type=3)");
		ui_interface->declare(&fHslider5, "unit", "Hz");
		ui_interface->addHorizontalSlider("Modulation_Frequency", &fHslider5, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fEntry1, "3", "");
		ui_interface->declare(&fEntry1, "tooltip", "0=theta is modulated by the incoming signal; 1=theta is modulated by the averaged incoming signal; 2=theta is modulated by the squared incoming signal; 3=theta is modulated by a sine wave of frequency freqMod; 4=theta is modulated by a sine wave of frequency freq;");
		ui_interface->addNumEntry("Modulation_Type", &fEntry1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "tooltip", "Nonlinearity factor (value between 0 and 1)");
		ui_interface->addHorizontalSlider("Nonlinearity", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "Attack duration of the nonlinearity", "");
		ui_interface->declare(&fHslider4, "unit", "s");
		ui_interface->addHorizontalSlider("Nonlinearity Attack", &fHslider4, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Physical_Parameters");
		ui_interface->declare(&fHslider11, "2", "");
		ui_interface->declare(&fHslider11, "tooltip", "Breath noise gain (value between 0 and 1)");
		ui_interface->addHorizontalSlider("Noise Gain", &fHslider11, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider15, "2", "");
		ui_interface->declare(&fHslider15, "tooltip", "Breath pressure (value bewteen 0 and 1)");
		ui_interface->addHorizontalSlider("Pressure", &fHslider15, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Reverb");
		ui_interface->addHorizontalSlider("reverbGain", &fHslider0, FAUSTFLOAT(0.137f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("roomSize", &fHslider18, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Spat");
		ui_interface->addHorizontalSlider("pan angle", &fHslider16, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("spatial width", &fHslider17, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		int iSlow1 = int(float(fButton0));
		int iSlow2 = iSlow1 == 0;
		float fSlow3 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider1));
		int iSlow4 = iSlow1 > 0;
		float fSlow5 = float(iSlow4);
		float fSlow6 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider2));
		float fSlow7 = float(fHslider3);
		float fSlow8 = float(fEntry0);
		float fSlow9 = std::max<float>(0.0f, fConst0 / fSlow8 + -2.0f);
		int iSlow10 = int(std::min<float>(4097.0f, fSlow9));
		int iSlow11 = std::min<int>(4097, std::max<int>(0, iSlow10 + 1)) + 1;
		float fSlow12 = std::floor(fSlow9);
		float fSlow13 = fSlow9 - fSlow12;
		int iSlow14 = std::min<int>(4097, std::max<int>(0, iSlow10)) + 1;
		float fSlow15 = fSlow12 + (1.0f - fSlow9);
		float fSlow16 = float(fEntry1);
		float fSlow17 = 3.1415927f * float(fSlow16 == 2.0f);
		float fSlow18 = 1.5707964f * float(fSlow16 == 1.0f);
		float fSlow19 = 3.1415927f * float(fSlow16 == 0.0f);
		float fSlow20 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider4));
		float fSlow21 = float(fSlow16 < 3.0f);
		float fSlow22 = float(fHslider5);
		float fSlow23 = float(fSlow16 != 4.0f);
		float fSlow24 = fSlow8 * float(fSlow16 == 4.0f);
		float fSlow25 = float(fSlow16 >= 3.0f);
		float fSlow26 = fConst3 * float(fHslider6);
		float fSlow27 = 1.0737418e+09f * (fSlow26 - std::rint(fSlow26));
		float fSlow28 = std::floor(fSlow27);
		int iSlow29 = int(16777216.0f * (fSlow27 - fSlow28));
		int iSlow30 = int(fSlow28);
		int iSlow31 = iSlow1 <= 0;
		float fSlow32 = 1.0f - 1.0f / std::pow(1e+05f, 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider7)));
		float fSlow33 = fConst0 * float(fHslider8);
		float fSlow34 = std::max<float>(1.0f, fSlow33);
		float fSlow35 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider9));
		float fSlow36 = float(fHslider10);
		float fSlow37 = 5.122274e-11f * float(fHslider11);
		int iSlow38 = iSlow1 | int(float(fCheckbox0));
		int iSlow39 = iSlow38 == 0;
		float fSlow40 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider12));
		float fSlow41 = float(iSlow38 > 0);
		float fSlow42 = std::max<float>(1.0f, fConst0 * float(fHslider13));
		float fSlow43 = 1.0f / fSlow42;
		float fSlow44 = 0.1f / std::max<float>(1.0f, fConst0 * float(fHslider14));
		float fSlow45 = float(fHslider15);
		float fSlow46 = std::max<float>(0.0f, fConst4 / fSlow8 + -2.0f);
		int iSlow47 = int(std::min<float>(4097.0f, fSlow46));
		int iSlow48 = std::min<int>(4097, std::max<int>(0, iSlow47 + 1));
		float fSlow49 = std::floor(fSlow46);
		float fSlow50 = fSlow46 - fSlow49;
		int iSlow51 = std::min<int>(4097, std::max<int>(0, iSlow47));
		float fSlow52 = fSlow49 + (1.0f - fSlow46);
		float fSlow53 = float(fHslider16);
		float fSlow54 = float(fEntry2);
		float fSlow55 = fSlow54 * (1.0f - fSlow53);
		float fSlow56 = 0.5f * fSlow55;
		float fSlow57 = 0.5f * fSlow54;
		int iSlow58 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst4 * (float(fHslider17) / fSlow8))));
		float fSlow59 = 0.3f * fSlow53;
		float fSlow60 = float(fHslider18);
		float fSlow61 = std::exp(-(fConst13 / fSlow60));
		float fSlow62 = std::exp(-(fConst14 / fSlow60)) / fSlow61 + -1.0f;
		float fSlow63 = Ffi_flute2_faustpower2_f(fSlow61);
		float fSlow64 = 1.0f - fSlow63 * fConst15;
		float fSlow65 = 1.0f - fSlow63;
		float fSlow66 = 1.0f / fSlow65 * fSlow64 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_flute2_faustpower2_f(fSlow65) * Ffi_flute2_faustpower2_f(fSlow64) + -1.0f));
		float fSlow67 = 0.15f * fSlow55;
		float fSlow68 = std::exp(-(fConst21 / fSlow60));
		float fSlow69 = std::exp(-(fConst22 / fSlow60)) / fSlow68 + -1.0f;
		float fSlow70 = Ffi_flute2_faustpower2_f(fSlow68);
		float fSlow71 = 1.0f - fSlow70 * fConst15;
		float fSlow72 = 1.0f - fSlow70;
		float fSlow73 = 1.0f / fSlow72 * fSlow71 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_flute2_faustpower2_f(fSlow72) * Ffi_flute2_faustpower2_f(fSlow71) + -1.0f));
		float fSlow74 = std::exp(-(fConst28 / fSlow60));
		float fSlow75 = std::exp(-(fConst29 / fSlow60)) / fSlow74 + -1.0f;
		float fSlow76 = Ffi_flute2_faustpower2_f(fSlow74);
		float fSlow77 = 1.0f - fSlow76 * fConst15;
		float fSlow78 = 1.0f - fSlow76;
		float fSlow79 = 1.0f / fSlow78 * fSlow77 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_flute2_faustpower2_f(fSlow78) * Ffi_flute2_faustpower2_f(fSlow77) + -1.0f));
		float fSlow80 = std::exp(-(fConst35 / fSlow60));
		float fSlow81 = std::exp(-(fConst36 / fSlow60)) / fSlow80 + -1.0f;
		float fSlow82 = Ffi_flute2_faustpower2_f(fSlow80);
		float fSlow83 = 1.0f - fSlow82 * fConst15;
		float fSlow84 = 1.0f - fSlow82;
		float fSlow85 = 1.0f / fSlow84 * fSlow83 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_flute2_faustpower2_f(fSlow84) * Ffi_flute2_faustpower2_f(fSlow83) + -1.0f));
		float fSlow86 = std::exp(-(fConst42 / fSlow60));
		float fSlow87 = std::exp(-(fConst43 / fSlow60)) / fSlow86 + -1.0f;
		float fSlow88 = Ffi_flute2_faustpower2_f(fSlow86);
		float fSlow89 = 1.0f - fSlow88 * fConst15;
		float fSlow90 = 1.0f - fSlow88;
		float fSlow91 = 1.0f / fSlow90 * fSlow89 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_flute2_faustpower2_f(fSlow90) * Ffi_flute2_faustpower2_f(fSlow89) + -1.0f));
		float fSlow92 = std::exp(-(fConst49 / fSlow60));
		float fSlow93 = std::exp(-(fConst50 / fSlow60)) / fSlow92 + -1.0f;
		float fSlow94 = Ffi_flute2_faustpower2_f(fSlow92);
		float fSlow95 = 1.0f - fSlow94 * fConst15;
		float fSlow96 = 1.0f - fSlow94;
		float fSlow97 = 1.0f / fSlow96 * fSlow95 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_flute2_faustpower2_f(fSlow96) * Ffi_flute2_faustpower2_f(fSlow95) + -1.0f));
		float fSlow98 = std::exp(-(fConst56 / fSlow60));
		float fSlow99 = std::exp(-(fConst57 / fSlow60)) / fSlow98 + -1.0f;
		float fSlow100 = Ffi_flute2_faustpower2_f(fSlow98);
		float fSlow101 = 1.0f - fSlow100 * fConst15;
		float fSlow102 = 1.0f - fSlow100;
		float fSlow103 = 1.0f / fSlow102 * fSlow101 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_flute2_faustpower2_f(fSlow102) * Ffi_flute2_faustpower2_f(fSlow101) + -1.0f));
		float fSlow104 = std::exp(-(fConst63 / fSlow60));
		float fSlow105 = std::exp(-(fConst64 / fSlow60)) / fSlow104 + -1.0f;
		float fSlow106 = Ffi_flute2_faustpower2_f(fSlow104);
		float fSlow107 = 1.0f - fSlow106 * fConst15;
		float fSlow108 = 1.0f - fSlow106;
		float fSlow109 = 1.0f / fSlow108 * fSlow107 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_flute2_faustpower2_f(fSlow108) * Ffi_flute2_faustpower2_f(fSlow107) + -1.0f));
		float fSlow110 = 0.525f / std::sqrt(2.0f * fSlow60);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iVec1[0] = 1;
			fRec0[0] = fConst1 * (fRec0[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0));
			float fTemp0 = 1.0f - fRec0[0] - fSlow0;
			iVec2[0] = iSlow1;
			iRec1[0] = iSlow2 * (iRec1[1] + 1);
			float fTemp1 = float(iRec1[0]);
			fRec2[0] = fSlow5 + fRec2[1] * float(iVec2[1] >= iSlow1);
			float fTemp2 = std::max<float>(0.0f, std::min<float>(fSlow6 * fRec2[0], 1.0f) - fSlow3 * fTemp1);
			fVec3[0] = fSlow7;
			fRec6[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec3[1] - fSlow7) + fRec6[1]);
			float fTemp3 = fSlow15 * fRec3[(IOTA0 - iSlow14) & 8191] + fSlow13 * fRec3[(IOTA0 - iSlow11) & 8191];
			fVec4[0] = fTemp3;
			float fTemp4 = std::max<float>(0.0f, std::min<float>(fSlow20 * fRec2[0], 1.0f) - fConst2 * fTemp1);
			float fTemp5 = fSlow7 + fRec6[0];
			float fTemp6 = fTemp5 * fTemp4 * (fSlow19 * fTemp3 + fSlow18 * (fTemp3 + fVec4[1]) + fSlow17 * Ffi_flute2_faustpower2_f(fTemp3));
			float fTemp7 = std::cos(fTemp6);
			float fTemp8 = std::sin(fTemp6);
			float fTemp9 = fTemp3 * fTemp7 - fTemp8 * fRec7[1];
			float fTemp10 = fTemp7 * fTemp9 - fTemp8 * fRec8[1];
			float fTemp11 = fTemp7 * fTemp10 - fTemp8 * fRec9[1];
			float fTemp12 = fTemp7 * fTemp11 - fTemp8 * fRec10[1];
			float fTemp13 = fTemp7 * fTemp12 - fTemp8 * fRec11[1];
			fRec12[0] = fTemp7 * fTemp13 - fTemp8 * fRec12[1];
			fRec11[0] = fTemp8 * fTemp13 + fTemp7 * fRec12[1];
			fRec10[0] = fTemp8 * fTemp12 + fTemp7 * fRec11[1];
			fRec9[0] = fTemp8 * fTemp11 + fTemp7 * fRec10[1];
			fRec8[0] = fTemp8 * fTemp10 + fTemp7 * fRec9[1];
			fRec7[0] = fTemp8 * fTemp9 + fTemp7 * fRec8[1];
			int iTemp14 = 1 - iVec1[1];
			fVec6[0] = fSlow22;
			fRec16[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec6[1] - fSlow22) + fRec16[1]);
			float fTemp15 = fConst3 * (fSlow24 + fSlow23 * (fSlow22 + fRec16[0]));
			float fTemp16 = 1.0737418e+09f * (fTemp15 - std::rint(fTemp15));
			float fTemp17 = std::floor(fTemp16);
			int iTemp18 = iRec15[1] + int(16777216.0f * (fTemp16 - fTemp17));
			iRec14[0] = ((iTemp14) ? 0 : (iRec14[1] + int(fTemp17) + (iTemp18 >> 24)) & 1073741823);
			iRec15[0] = ((iTemp14) ? 0 : iTemp18 & 16777215);
			float fTemp19 = 3.1415927f * fTemp5 * ftbl0Ffi_flute2SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec14[0] >> 6)), 65535))] * fTemp4;
			float fTemp20 = std::cos(fTemp19);
			float fTemp21 = std::sin(fTemp19);
			float fTemp22 = fTemp3 * fTemp20 - fTemp21 * fRec17[1];
			float fTemp23 = fTemp20 * fTemp22 - fTemp21 * fRec18[1];
			float fTemp24 = fTemp20 * fTemp23 - fTemp21 * fRec19[1];
			float fTemp25 = fTemp20 * fTemp24 - fTemp21 * fRec20[1];
			float fTemp26 = fTemp20 * fTemp25 - fTemp21 * fRec21[1];
			fRec22[0] = fTemp20 * fTemp26 - fTemp21 * fRec22[1];
			fRec21[0] = fTemp21 * fTemp26 + fTemp20 * fRec22[1];
			fRec20[0] = fTemp21 * fTemp25 + fTemp20 * fRec21[1];
			fRec19[0] = fTemp21 * fTemp24 + fTemp20 * fRec20[1];
			fRec18[0] = fTemp21 * fTemp23 + fTemp20 * fRec19[1];
			fRec17[0] = fTemp21 * fTemp22 + fTemp20 * fRec18[1];
			float fTemp27 = 0.4f * (fSlow25 * (fTemp3 * fTemp21 + fRec17[1] * fTemp20) + fSlow21 * (fTemp5 * (fTemp3 * fTemp8 + fRec7[1] * fTemp7) + fTemp3 * (1.0f - fRec6[0] - fSlow7)));
			int iTemp28 = iSlow29 + iRec24[1];
			iRec23[0] = ((iTemp14) ? 0 : (iSlow30 + iRec23[1] + (iTemp28 >> 24)) & 1073741823);
			iRec24[0] = ((iTemp14) ? 0 : iTemp28 & 16777215);
			iRec25[0] = iSlow4 & (iRec25[1] | (fRec27[1] >= 1.0f));
			iRec26[0] = iSlow4 * (iRec26[1] + 1);
			int iTemp29 = iSlow31 & (fRec27[1] > 0.0f);
			float fTemp30 = float(iRec26[1]);
			fRec27[0] = (fSlow35 * float(((((iRec25[1] == 0) & iSlow4) & (fRec27[1] < 1.0f)) & (fTemp30 > fSlow33)) * (1 - (fTemp30 < fSlow34))) + fRec27[1] * (1.0f - fSlow32 * float(iTemp29))) * float((iTemp29 == 0) | (fRec27[1] >= 1e-06f));
			iRec28[0] = 1103515245 * iRec28[1] + 12345;
			iVec7[0] = iSlow38;
			iRec29[0] = iSlow39 * (iRec29[1] + 1);
			fRec30[0] = fSlow41 + fRec30[1] * float(iVec7[1] >= iSlow38);
			fVec8[0] = fSlow45;
			fRec31[0] = fConst1 * (fRec31[1] + std::min<float>(3.4028235e+38f, fVec8[1] - fSlow45));
			float fTemp31 = (fSlow45 + fRec31[0]) * std::max<float>(0.0f, std::min<float>(fSlow43 * fRec30[0], std::max<float>(fSlow44 * (fSlow42 - fRec30[0]) + 1.0f, 0.9f)) * (1.0f - fSlow40 * float(iRec29[0]))) * (fSlow37 * float(iRec28[0]) + 1.1f) + fSlow36 * fRec27[0] * ftbl0Ffi_flute2SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec23[0] >> 6)), 65535))] + fTemp27;
			fVec9[IOTA0 & 8191] = fTemp31;
			float fTemp32 = fSlow50 * fVec9[(IOTA0 - iSlow48) & 8191];
			float fTemp33 = fSlow52 * fVec9[(IOTA0 - iSlow51) & 8191];
			float fTemp34 = fTemp32 + fTemp27 + fTemp33 - (Ffi_flute2_faustpower3_f(fTemp33 + fTemp32) + fRec4[1]);
			fRec4[0] = fRec4[1] + fConst7 * fTemp34;
			float fRec5 = fRec4[1] + fConst6 * fTemp34;
			fRec3[IOTA0 & 8191] = fRec5;
			float fTemp35 = fRec3[IOTA0 & 8191];
			float fTemp36 = fTemp35 * fTemp2;
			fVec10[IOTA0 & 8191] = fSlow57 * fTemp36;
			float fTemp37 = fVec10[(IOTA0 - iSlow58) & 8191];
			float fTemp38 = fSlow0 + fRec0[0];
			float fTemp39 = fSlow59 * fTemp38 * fTemp37;
			float fTemp40 = fRec36[1] - fRec42[1];
			fRec42[0] = fRec42[1] + fConst10 * fTemp40;
			float fRec43 = fRec42[1] + fConst9 * fTemp40;
			float fTemp41 = fSlow61 * (fRec36[1] + fSlow62 * fRec43);
			fVec11[0] = fTemp41;
			fRec44[0] = fSlow66 * (fRec44[1] + std::min<float>(3.4028235e+38f, fVec11[1] - fTemp41));
			fVec12[IOTA0 & 65535] = 0.35355338f * (fRec44[0] + fTemp41) + 1e-20f;
			float fTemp42 = fVec12[(IOTA0 - iConst17) & 65535] + fTemp39 - 0.6f * fRec40[1];
			fVec13[IOTA0 & 8191] = fTemp42;
			fRec40[0] = fVec13[(IOTA0 - iConst18) & 8191];
			float fRec41 = 0.6f * fTemp42;
			float fTemp43 = fSlow67 * fTemp35 * fTemp38 * fTemp2;
			float fTemp44 = fRec32[1] - fRec47[1];
			fRec47[0] = fRec47[1] + fConst10 * fTemp44;
			float fRec48 = fRec47[1] + fConst9 * fTemp44;
			float fTemp45 = fSlow68 * (fRec32[1] + fSlow69 * fRec48);
			fVec14[0] = fTemp45;
			fRec49[0] = fSlow73 * (fRec49[1] + std::min<float>(3.4028235e+38f, fVec14[1] - fTemp45));
			fVec15[IOTA0 & 32767] = 0.35355338f * (fRec49[0] + fTemp45) + 1e-20f;
			float fTemp46 = fVec15[(IOTA0 - iConst24) & 32767] + fTemp43 - 0.6f * fRec45[1];
			fVec16[IOTA0 & 4095] = fTemp46;
			fRec45[0] = fVec16[(IOTA0 - iConst25) & 4095];
			float fRec46 = 0.6f * fTemp46;
			float fTemp47 = fRec46 + fRec41;
			float fTemp48 = fRec34[1] - fRec52[1];
			fRec52[0] = fRec52[1] + fConst10 * fTemp48;
			float fRec53 = fRec52[1] + fConst9 * fTemp48;
			float fTemp49 = fSlow74 * (fRec34[1] + fSlow75 * fRec53);
			fVec17[0] = fTemp49;
			fRec54[0] = fSlow79 * (fRec54[1] + std::min<float>(3.4028235e+38f, fVec17[1] - fTemp49));
			fVec18[IOTA0 & 32767] = 0.35355338f * (fRec54[0] + fTemp49) + 1e-20f;
			float fTemp50 = fVec18[(IOTA0 - iConst31) & 32767] - (fTemp43 + 0.6f * fRec50[1]);
			fVec19[IOTA0 & 8191] = fTemp50;
			fRec50[0] = fVec19[(IOTA0 - iConst32) & 8191];
			float fRec51 = 0.6f * fTemp50;
			float fTemp51 = fRec38[1] - fRec57[1];
			fRec57[0] = fRec57[1] + fConst10 * fTemp51;
			float fRec58 = fRec57[1] + fConst9 * fTemp51;
			float fTemp52 = fSlow80 * (fRec38[1] + fSlow81 * fRec58);
			fVec20[0] = fTemp52;
			fRec59[0] = fSlow85 * (fRec59[1] + std::min<float>(3.4028235e+38f, fVec20[1] - fTemp52));
			fVec21[IOTA0 & 32767] = 0.35355338f * (fRec59[0] + fTemp52) + 1e-20f;
			float fTemp53 = fVec21[(IOTA0 - iConst38) & 32767] - (fTemp39 + 0.6f * fRec55[1]);
			fVec22[IOTA0 & 4095] = fTemp53;
			fRec55[0] = fVec22[(IOTA0 - iConst39) & 4095];
			float fRec56 = 0.6f * fTemp53;
			float fTemp54 = fRec56 + fRec51 + fTemp47;
			float fTemp55 = fRec33[1] - fRec62[1];
			fRec62[0] = fRec62[1] + fConst10 * fTemp55;
			float fRec63 = fRec62[1] + fConst9 * fTemp55;
			float fTemp56 = fSlow86 * (fRec33[1] + fSlow87 * fRec63);
			fVec23[0] = fTemp56;
			fRec64[0] = fSlow91 * (fRec64[1] + std::min<float>(3.4028235e+38f, fVec23[1] - fTemp56));
			fVec24[IOTA0 & 65535] = 0.35355338f * (fRec64[0] + fTemp56) + 1e-20f;
			float fTemp57 = fVec24[(IOTA0 - iConst45) & 65535] + fTemp43 + 0.6f * fRec60[1];
			fVec25[IOTA0 & 8191] = fTemp57;
			fRec60[0] = fVec25[(IOTA0 - iConst46) & 8191];
			float fRec61 = -(0.6f * fTemp57);
			float fTemp58 = fRec37[1] - fRec67[1];
			fRec67[0] = fRec67[1] + fConst10 * fTemp58;
			float fRec68 = fRec67[1] + fConst9 * fTemp58;
			float fTemp59 = fSlow92 * (fRec37[1] + fSlow93 * fRec68);
			fVec26[0] = fTemp59;
			fRec69[0] = fSlow97 * (fRec69[1] + std::min<float>(3.4028235e+38f, fVec26[1] - fTemp59));
			fVec27[IOTA0 & 65535] = 0.35355338f * (fRec69[0] + fTemp59) + 1e-20f;
			float fTemp60 = fVec27[(IOTA0 - iConst52) & 65535] + fTemp39 + 0.6f * fRec65[1];
			fVec28[IOTA0 & 8191] = fTemp60;
			fRec65[0] = fVec28[(IOTA0 - iConst53) & 8191];
			float fRec66 = -(0.6f * fTemp60);
			float fTemp61 = fRec35[1] - fRec72[1];
			fRec72[0] = fRec72[1] + fConst10 * fTemp61;
			float fRec73 = fRec72[1] + fConst9 * fTemp61;
			float fTemp62 = fSlow98 * (fRec35[1] + fSlow99 * fRec73);
			fVec29[0] = fTemp62;
			fRec74[0] = fSlow103 * (fRec74[1] + std::min<float>(3.4028235e+38f, fVec29[1] - fTemp62));
			fVec30[IOTA0 & 65535] = 0.35355338f * (fRec74[0] + fTemp62) + 1e-20f;
			float fTemp63 = 0.6f * fRec70[1] + fVec30[(IOTA0 - iConst59) & 65535];
			fVec31[IOTA0 & 8191] = fTemp63 - fTemp43;
			fRec70[0] = fVec31[(IOTA0 - iConst60) & 8191];
			float fRec71 = 0.6f * (fTemp43 - fTemp63);
			float fTemp64 = fRec39[1] - fRec77[1];
			fRec77[0] = fRec77[1] + fConst10 * fTemp64;
			float fRec78 = fRec77[1] + fConst9 * fTemp64;
			float fTemp65 = fSlow104 * (fRec39[1] + fSlow105 * fRec78);
			fVec32[0] = fTemp65;
			fRec79[0] = fSlow109 * (fRec79[1] + std::min<float>(3.4028235e+38f, fVec32[1] - fTemp65));
			fVec33[IOTA0 & 65535] = 0.35355338f * (fRec79[0] + fTemp65) + 1e-20f;
			float fTemp66 = 0.6f * fRec75[1] + fVec33[(IOTA0 - iConst66) & 65535];
			fVec34[IOTA0 & 4095] = fTemp66 - fTemp39;
			fRec75[0] = fVec34[(IOTA0 - iConst67) & 4095];
			float fRec76 = 0.6f * (fTemp39 - fTemp66);
			fRec32[0] = fRec75[1] + fRec70[1] + fRec65[1] + fRec60[1] + fRec55[1] + fRec50[1] + fRec40[1] + fRec45[1] + fRec76 + fRec71 + fRec66 + fRec61 + fTemp54;
			fRec33[0] = fRec55[1] + fRec50[1] + fRec40[1] + fRec45[1] + fTemp54 - (fRec75[1] + fRec70[1] + fRec65[1] + fRec60[1] + fRec76 + fRec71 + fRec61 + fRec66);
			float fTemp67 = fRec51 + fRec56;
			fRec34[0] = fRec65[1] + fRec60[1] + fRec40[1] + fRec45[1] + fRec66 + fRec61 + fTemp47 - (fRec75[1] + fRec70[1] + fRec55[1] + fRec50[1] + fRec76 + fRec71 + fTemp67);
			fRec35[0] = fRec75[1] + fRec70[1] + fRec40[1] + fRec45[1] + fRec76 + fRec71 + fTemp47 - (fRec65[1] + fRec60[1] + fRec55[1] + fRec50[1] + fRec66 + fRec61 + fTemp67);
			float fTemp68 = fRec41 + fRec56;
			float fTemp69 = fRec46 + fRec51;
			fRec36[0] = fRec70[1] + fRec60[1] + fRec50[1] + fRec45[1] + fRec71 + fRec61 + fTemp69 - (fRec75[1] + fRec65[1] + fRec55[1] + fRec40[1] + fRec76 + fRec66 + fTemp68);
			fRec37[0] = fRec75[1] + fRec65[1] + fRec50[1] + fRec45[1] + fRec76 + fRec66 + fTemp69 - (fRec70[1] + fRec60[1] + fRec55[1] + fRec40[1] + fRec71 + fRec61 + fTemp68);
			float fTemp70 = fRec41 + fRec51;
			float fTemp71 = fRec46 + fRec56;
			fRec38[0] = fRec75[1] + fRec60[1] + fRec55[1] + fRec45[1] + fRec76 + fRec61 + fTemp71 - (fRec70[1] + fRec65[1] + fRec50[1] + fRec40[1] + fRec71 + fRec66 + fTemp70);
			fRec39[0] = fRec70[1] + fRec65[1] + fRec55[1] + fRec45[1] + fRec71 + fRec66 + fTemp71 - (fRec75[1] + fRec60[1] + fRec50[1] + fRec40[1] + fRec76 + fRec61 + fTemp70);
			output0[i0] = FAUSTFLOAT(fSlow110 * (fRec33[0] + fRec34[0]) + fSlow56 * fTemp36 * fTemp0);
			output1[i0] = FAUSTFLOAT(fSlow110 * (fRec33[0] - fRec34[0]) + fSlow53 * fTemp37 * fTemp0);
			fVec0[1] = fVec0[0];
			iVec1[1] = iVec1[0];
			fRec0[1] = fRec0[0];
			iVec2[1] = iVec2[0];
			iRec1[1] = iRec1[0];
			fRec2[1] = fRec2[0];
			fVec3[1] = fVec3[0];
			fRec6[1] = fRec6[0];
			IOTA0 = IOTA0 + 1;
			fVec4[1] = fVec4[0];
			fRec12[1] = fRec12[0];
			fRec11[1] = fRec11[0];
			fRec10[1] = fRec10[0];
			fRec9[1] = fRec9[0];
			fRec8[1] = fRec8[0];
			fRec7[1] = fRec7[0];
			fVec6[1] = fVec6[0];
			fRec16[1] = fRec16[0];
			iRec14[1] = iRec14[0];
			iRec15[1] = iRec15[0];
			fRec22[1] = fRec22[0];
			fRec21[1] = fRec21[0];
			fRec20[1] = fRec20[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			fRec17[1] = fRec17[0];
			iRec23[1] = iRec23[0];
			iRec24[1] = iRec24[0];
			iRec25[1] = iRec25[0];
			iRec26[1] = iRec26[0];
			fRec27[1] = fRec27[0];
			iRec28[1] = iRec28[0];
			iVec7[1] = iVec7[0];
			iRec29[1] = iRec29[0];
			fRec30[1] = fRec30[0];
			fVec8[1] = fVec8[0];
			fRec31[1] = fRec31[0];
			fRec4[1] = fRec4[0];
			fRec42[1] = fRec42[0];
			fVec11[1] = fVec11[0];
			fRec44[1] = fRec44[0];
			fRec40[1] = fRec40[0];
			fRec47[1] = fRec47[0];
			fVec14[1] = fVec14[0];
			fRec49[1] = fRec49[0];
			fRec45[1] = fRec45[0];
			fRec52[1] = fRec52[0];
			fVec17[1] = fVec17[0];
			fRec54[1] = fRec54[0];
			fRec50[1] = fRec50[0];
			fRec57[1] = fRec57[0];
			fVec20[1] = fVec20[0];
			fRec59[1] = fRec59[0];
			fRec55[1] = fRec55[0];
			fRec62[1] = fRec62[0];
			fVec23[1] = fVec23[0];
			fRec64[1] = fRec64[0];
			fRec60[1] = fRec60[0];
			fRec67[1] = fRec67[0];
			fVec26[1] = fVec26[0];
			fRec69[1] = fRec69[0];
			fRec65[1] = fRec65[0];
			fRec72[1] = fRec72[0];
			fVec29[1] = fVec29[0];
			fRec74[1] = fRec74[0];
			fRec70[1] = fRec70[0];
			fRec77[1] = fRec77[0];
			fVec32[1] = fVec32[0];
			fRec79[1] = fRec79[0];
			fRec75[1] = fRec75[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec39[1] = fRec39[0];
		}
	}
};
dsp* makeFfi_flute2()    { return new Ffi_flute2(); }

class Ffi_clarSIG0 {
  private:
	int iVec2[2];
	int iRec2[2];
  public:
	int getNumInputsFfi_clarSIG0() {
		return 0;
	}
	int getNumOutputsFfi_clarSIG0() {
		return 1;
	}
	void instanceInitFfi_clarSIG0(int sample_rate) {
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iVec2[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec2[l4] = 0;
		}
	}
	void fillFfi_clarSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec2[0] = (iVec2[1] + iRec2[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec2[0]));
			iVec2[1] = iVec2[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Ffi_clarSIG0* newFfi_clarSIG0() { return (Ffi_clarSIG0*)new Ffi_clarSIG0(); }
static void deleteFfi_clarSIG0(Ffi_clarSIG0* dsp) { delete dsp; }
static float ftbl0Ffi_clarSIG0[65536];
static float Ffi_clar_faustpower2_f(float value) {
	return value * value;
}
class Ffi_clar : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	int iVec1[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	float fConst2;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fButton0;
	float fVec3[2];
	int iRec5[2];
	int iRec6[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst3;
	float fConst4;
	float fRec7[2];
	FAUSTFLOAT fHslider4;
	int iRec8[2];
	FAUSTFLOAT fHslider5;
	int iRec9[2];
	FAUSTFLOAT fHslider6;
	float fRec10[2];
	FAUSTFLOAT fHslider7;
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT fHslider9;
	float fVec4[2];
	float fRec12[2];
	int IOTA0;
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fEntry1;
	float fConst5;
	float fVec5[2];
	FAUSTFLOAT fHslider10;
	float fRec18[2];
	float fRec17[2];
	float fRec16[2];
	float fRec15[2];
	float fRec14[2];
	float fRec13[2];
	FAUSTFLOAT fHslider11;
	float fVec6[2];
	float fRec21[2];
	int iRec19[2];
	int iRec20[2];
	float fRec27[2];
	float fRec26[2];
	float fRec25[2];
	float fRec24[2];
	float fRec23[2];
	float fRec22[2];
	float fRec11[2];
	FAUSTFLOAT fHslider12;
	float fRec1[8192];
	FAUSTFLOAT fHslider13;
	FAUSTFLOAT fEntry2;
	float fVec7[8192];
	FAUSTFLOAT fHslider14;
	float fConst7;
	float fConst8;
	float fRec38[2];
	FAUSTFLOAT fHslider15;
	float fConst11;
	float fConst12;
	float fVec8[2];
	float fConst13;
	float fRec40[2];
	float fVec9[65536];
	int iConst15;
	float fVec10[8192];
	int iConst16;
	float fRec36[2];
	float fRec43[2];
	float fConst19;
	float fConst20;
	float fVec11[2];
	float fRec45[2];
	float fVec12[32768];
	int iConst22;
	float fVec13[4096];
	int iConst23;
	float fRec41[2];
	float fRec48[2];
	float fConst26;
	float fConst27;
	float fVec14[2];
	float fRec50[2];
	float fVec15[32768];
	int iConst29;
	float fVec16[8192];
	int iConst30;
	float fRec46[2];
	float fRec53[2];
	float fConst33;
	float fConst34;
	float fVec17[2];
	float fRec55[2];
	float fVec18[32768];
	int iConst36;
	float fVec19[4096];
	int iConst37;
	float fRec51[2];
	float fRec58[2];
	float fConst40;
	float fConst41;
	float fVec20[2];
	float fRec60[2];
	float fVec21[65536];
	int iConst43;
	float fVec22[8192];
	int iConst44;
	float fRec56[2];
	float fRec63[2];
	float fConst47;
	float fConst48;
	float fVec23[2];
	float fRec65[2];
	float fVec24[65536];
	int iConst50;
	float fVec25[8192];
	int iConst51;
	float fRec61[2];
	float fRec68[2];
	float fConst54;
	float fConst55;
	float fVec26[2];
	float fRec70[2];
	float fVec27[65536];
	int iConst57;
	float fVec28[8192];
	int iConst58;
	float fRec66[2];
	float fRec73[2];
	float fConst61;
	float fConst62;
	float fVec29[2];
	float fRec75[2];
	float fVec30[65536];
	int iConst64;
	float fVec31[4096];
	int iConst65;
	float fRec71[2];
	float fRec28[2];
	float fRec29[2];
	float fRec30[2];
	float fRec31[2];
	float fRec32[2];
	float fRec33[2];
	float fRec34[2];
	float fRec35[2];
 public:
	Ffi_clar() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffi_clarSIG0* sig0 = newFfi_clarSIG0();
		sig0->instanceInitFfi_clarSIG0(sample_rate);
		sig0->fillFfi_clarSIG0(65536, ftbl0Ffi_clarSIG0);
		deleteFfi_clarSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f - 44.1f / fConst0;
		fConst2 = 1.0f / fConst0;
		fConst3 = 0.2f * fConst0;
		fConst4 = 1.8f * fConst0;
		fConst5 = 0.5f * fConst0;
		float fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst7 = fConst6 * std::min<float>(3.4028235e+38f, 1.0f / (fConst6 + 1.0f));
		fConst8 = 2.0f * fConst7;
		float fConst9 = std::floor(0.174713f * fConst0 + 0.5f);
		float fConst10 = fConst9 / fConst0;
		fConst11 = 3.4538777f * fConst10;
		fConst12 = 2.3025851f * fConst10;
		fConst13 = ((6e+03f > (0.49f * fConst0)) ? -1.0f : std::cos(37699.113f / fConst0));
		float fConst14 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst15 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst9 + (-1.0f - fConst14))));
		iConst16 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst14 + -1.0f)));
		float fConst17 = std::floor(0.153129f * fConst0 + 0.5f);
		float fConst18 = fConst17 / fConst0;
		fConst19 = 3.4538777f * fConst18;
		fConst20 = 2.3025851f * fConst18;
		float fConst21 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst22 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst17 + (-1.0f - fConst21))));
		iConst23 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst21 + -1.0f)));
		float fConst24 = std::floor(0.127837f * fConst0 + 0.5f);
		float fConst25 = fConst24 / fConst0;
		fConst26 = 3.4538777f * fConst25;
		fConst27 = 2.3025851f * fConst25;
		float fConst28 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst29 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst24 + (-1.0f - fConst28))));
		iConst30 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst28 + -1.0f)));
		float fConst31 = std::floor(0.125f * fConst0 + 0.5f);
		float fConst32 = fConst31 / fConst0;
		fConst33 = 3.4538777f * fConst32;
		fConst34 = 2.3025851f * fConst32;
		float fConst35 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst36 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst31 + (-1.0f - fConst35))));
		iConst37 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst35 + -1.0f)));
		float fConst38 = std::floor(0.210389f * fConst0 + 0.5f);
		float fConst39 = fConst38 / fConst0;
		fConst40 = 3.4538777f * fConst39;
		fConst41 = 2.3025851f * fConst39;
		float fConst42 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst43 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst38 + (-1.0f - fConst42))));
		iConst44 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst42 + -1.0f)));
		float fConst45 = std::floor(0.192303f * fConst0 + 0.5f);
		float fConst46 = fConst45 / fConst0;
		fConst47 = 3.4538777f * fConst46;
		fConst48 = 2.3025851f * fConst46;
		float fConst49 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst50 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst45 + (-1.0f - fConst49))));
		iConst51 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst49 + -1.0f)));
		float fConst52 = std::floor(0.256891f * fConst0 + 0.5f);
		float fConst53 = fConst52 / fConst0;
		fConst54 = 3.4538777f * fConst53;
		fConst55 = 2.3025851f * fConst53;
		float fConst56 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst57 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst52 + (-1.0f - fConst56))));
		iConst58 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst56 + -1.0f)));
		float fConst59 = std::floor(0.219991f * fConst0 + 0.5f);
		float fConst60 = fConst59 / fConst0;
		fConst61 = 3.4538777f * fConst60;
		fConst62 = 2.3025851f * fConst60;
		float fConst63 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst64 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst59 + (-1.0f - fConst63))));
		iConst65 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst63 + -1.0f)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.137f);
		fHslider1 = FAUSTFLOAT(5.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.01f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(0.1f);
		fHslider5 = FAUSTFLOAT(0.0f);
		fHslider6 = FAUSTFLOAT(0.1f);
		fHslider7 = FAUSTFLOAT(0.01f);
		fHslider8 = FAUSTFLOAT(1.0f);
		fHslider9 = FAUSTFLOAT(0.0f);
		fEntry0 = FAUSTFLOAT(0.0f);
		fEntry1 = FAUSTFLOAT(4.4e+02f);
		fHslider10 = FAUSTFLOAT(0.1f);
		fHslider11 = FAUSTFLOAT(2.2e+02f);
		fHslider12 = FAUSTFLOAT(0.5f);
		fHslider13 = FAUSTFLOAT(0.6f);
		fEntry2 = FAUSTFLOAT(1.0f);
		fHslider14 = FAUSTFLOAT(0.5f);
		fHslider15 = FAUSTFLOAT(0.72f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec3[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec4[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec5[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec6[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec7[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec8[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec9[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec10[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fVec4[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec12[l15] = 0.0f;
		}
		IOTA0 = 0;
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fVec5[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec18[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec17[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec16[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec15[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec14[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec13[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fVec6[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec21[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec19[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec20[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec27[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec26[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec25[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec24[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec23[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec22[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec11[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 8192; l34 = l34 + 1) {
			fRec1[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 8192; l35 = l35 + 1) {
			fVec7[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec38[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fVec8[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec40[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 65536; l39 = l39 + 1) {
			fVec9[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 8192; l40 = l40 + 1) {
			fVec10[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec36[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec43[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fVec11[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec45[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 32768; l45 = l45 + 1) {
			fVec12[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 4096; l46 = l46 + 1) {
			fVec13[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec41[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec48[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fVec14[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec50[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 32768; l51 = l51 + 1) {
			fVec15[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 8192; l52 = l52 + 1) {
			fVec16[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec46[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec53[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fVec17[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec55[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 32768; l57 = l57 + 1) {
			fVec18[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 4096; l58 = l58 + 1) {
			fVec19[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec51[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec58[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fVec20[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec60[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 65536; l63 = l63 + 1) {
			fVec21[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 8192; l64 = l64 + 1) {
			fVec22[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec56[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec63[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fVec23[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec65[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 65536; l69 = l69 + 1) {
			fVec24[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 8192; l70 = l70 + 1) {
			fVec25[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec61[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec68[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fVec26[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec70[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 65536; l75 = l75 + 1) {
			fVec27[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 8192; l76 = l76 + 1) {
			fVec28[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec66[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec73[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fVec29[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec75[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 65536; l81 = l81 + 1) {
			fVec30[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 4096; l82 = l82 + 1) {
			fVec31[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec71[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec28[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fRec29[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec30[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec31[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec32[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec33[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec34[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec35[l91] = 0.0f;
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
	virtual Ffi_clar* clone() {
		return new Ffi_clar();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("clarinet");
		ui_interface->openHorizontalBox("Basic_Parameters");
		ui_interface->declare(&fEntry1, "1", "");
		ui_interface->declare(&fEntry1, "tooltip", "Tone frequency");
		ui_interface->declare(&fEntry1, "unit", "Hz");
		ui_interface->addNumEntry("freq", &fEntry1, FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fEntry2, "1", "");
		ui_interface->declare(&fEntry2, "tooltip", "Gain (value between 0 and 1)");
		ui_interface->addNumEntry("gain", &fEntry2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fButton0, "1", "");
		ui_interface->declare(&fButton0, "tooltip", "noteOn = 1, noteOff = 0");
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Envelopes_and_Vibrato");
		ui_interface->openVerticalBox("Envelope_Parameters");
		ui_interface->declare(&fHslider7, "5", "");
		ui_interface->declare(&fHslider7, "tooltip", "Envelope attack duration");
		ui_interface->declare(&fHslider7, "unit", "s");
		ui_interface->addHorizontalSlider("Envelope_Attack", &fHslider7, FAUSTFLOAT(0.01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider6, "5", "");
		ui_interface->declare(&fHslider6, "tooltip", "Envelope release duration");
		ui_interface->declare(&fHslider6, "unit", "s");
		ui_interface->addHorizontalSlider("Envelope_Release", &fHslider6, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Vibrato_Parameters");
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "tooltip", "Vibrato attack duration");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Vibrato_Attack", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Vibrato_Freq", &fHslider1, FAUSTFLOAT(5.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->declare(&fHslider4, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Vibrato_Gain", &fHslider4, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->declare(&fHslider2, "tooltip", "Vibrato release duration");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Vibrato_Release", &fHslider2, FAUSTFLOAT(0.01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Physical_and_Nonlinearity");
		ui_interface->openVerticalBox("Nonlinear_Filter_Parameters");
		ui_interface->declare(&fHslider11, "3", "");
		ui_interface->declare(&fHslider11, "tooltip", "Frequency of the sine wave for the modulation of theta (works if Modulation Type=3)");
		ui_interface->declare(&fHslider11, "unit", "Hz");
		ui_interface->addHorizontalSlider("Modulation_Frequency", &fHslider11, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fEntry0, "3", "");
		ui_interface->declare(&fEntry0, "tooltip", "0=theta is modulated by the incoming signal; 1=theta is modulated by the averaged incoming signal; 2=theta is modulated by the squared incoming signal; 3=theta is modulated by a sine wave of frequency freqMod; 4=theta is modulated by a sine wave of frequency freq;");
		ui_interface->addNumEntry("Modulation_Type", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider9, "3", "");
		ui_interface->declare(&fHslider9, "tooltip", "Nonlinearity factor (value between 0 and 1)");
		ui_interface->addHorizontalSlider("Nonlinearity", &fHslider9, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider10, "3", "");
		ui_interface->declare(&fHslider10, "Attack duration of the nonlinearity", "");
		ui_interface->declare(&fHslider10, "unit", "s");
		ui_interface->addHorizontalSlider("Nonlinearity_Attack", &fHslider10, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Physical_Parameters");
		ui_interface->declare(&fHslider5, "2", "");
		ui_interface->declare(&fHslider5, "tooltip", "Breath noise gain (value between 0 and 1)");
		ui_interface->addHorizontalSlider("Noise_Gain", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider8, "2", "");
		ui_interface->declare(&fHslider8, "tooltip", "Breath pressure (value bewteen 0 and 1)");
		ui_interface->addHorizontalSlider("Pressure", &fHslider8, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider12, "2", "");
		ui_interface->declare(&fHslider12, "tooltip", "Reed stiffness (value between 0 and 1)");
		ui_interface->addHorizontalSlider("Reed_Stiffness", &fHslider12, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Reverb");
		ui_interface->addHorizontalSlider("reverbGain", &fHslider0, FAUSTFLOAT(0.137f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("roomSize", &fHslider15, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Spat");
		ui_interface->addHorizontalSlider("pan angle", &fHslider13, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("spatial width", &fHslider14, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst2 * float(fHslider1);
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = float(fButton0);
		int iSlow7 = fSlow6 > 0.0f;
		int iSlow8 = fSlow6 <= 0.0f;
		float fSlow9 = 1.0f - 1.0f / std::pow(1e+05f, 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider2)));
		float fSlow10 = float(fHslider3);
		float fSlow11 = fConst3 * fSlow10;
		float fSlow12 = std::max<float>(1.0f, fSlow11);
		float fSlow13 = 1.0f / std::max<float>(1.0f, fConst4 * fSlow10);
		float fSlow14 = float(fHslider4);
		float fSlow15 = 4.1909515e-10f * float(fHslider5);
		int iSlow16 = fSlow6 == 0.0f;
		float fSlow17 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider6));
		float fSlow18 = float(iSlow7);
		float fSlow19 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider7));
		float fSlow20 = float(fHslider8);
		float fSlow21 = float(fHslider9);
		float fSlow22 = float(fEntry0);
		float fSlow23 = float(fEntry1);
		float fSlow24 = std::max<float>(0.0f, fConst5 / fSlow23 + (-1.5f - 6.0f * fSlow21 * float(fSlow22 < 2.0f)));
		int iSlow25 = int(std::min<float>(4097.0f, fSlow24));
		int iSlow26 = std::min<int>(4097, std::max<int>(0, iSlow25 + 1)) + 1;
		float fSlow27 = std::floor(fSlow24);
		float fSlow28 = fSlow24 - fSlow27;
		int iSlow29 = std::min<int>(4097, std::max<int>(0, iSlow25)) + 1;
		float fSlow30 = fSlow27 + (1.0f - fSlow24);
		float fSlow31 = 3.1415927f * float(fSlow22 == 2.0f);
		float fSlow32 = 1.5707964f * float(fSlow22 == 1.0f);
		float fSlow33 = 3.1415927f * float(fSlow22 == 0.0f);
		float fSlow34 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider10));
		float fSlow35 = float(fSlow22 < 3.0f);
		float fSlow36 = float(fHslider11);
		float fSlow37 = float(fSlow22 != 4.0f);
		float fSlow38 = fSlow23 * float(fSlow22 == 4.0f);
		float fSlow39 = float(fSlow22 >= 3.0f);
		float fSlow40 = 0.26f * float(fHslider12) + -0.44f;
		float fSlow41 = float(fHslider13);
		float fSlow42 = float(fEntry2);
		float fSlow43 = fSlow42 * (1.0f - fSlow41);
		float fSlow44 = 1.5f * fSlow43;
		float fSlow45 = 1.5f * fSlow42;
		int iSlow46 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst5 * (float(fHslider14) / fSlow23))));
		float fSlow47 = 0.3f * fSlow41;
		float fSlow48 = float(fHslider15);
		float fSlow49 = std::exp(-(fConst11 / fSlow48));
		float fSlow50 = std::exp(-(fConst12 / fSlow48)) / fSlow49 + -1.0f;
		float fSlow51 = Ffi_clar_faustpower2_f(fSlow49);
		float fSlow52 = 1.0f - fSlow51 * fConst13;
		float fSlow53 = 1.0f - fSlow51;
		float fSlow54 = 1.0f / fSlow53 * fSlow52 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_clar_faustpower2_f(fSlow53) * Ffi_clar_faustpower2_f(fSlow52) + -1.0f));
		float fSlow55 = 0.45f * fSlow43;
		float fSlow56 = std::exp(-(fConst19 / fSlow48));
		float fSlow57 = std::exp(-(fConst20 / fSlow48)) / fSlow56 + -1.0f;
		float fSlow58 = Ffi_clar_faustpower2_f(fSlow56);
		float fSlow59 = 1.0f - fSlow58 * fConst13;
		float fSlow60 = 1.0f - fSlow58;
		float fSlow61 = 1.0f / fSlow60 * fSlow59 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_clar_faustpower2_f(fSlow60) * Ffi_clar_faustpower2_f(fSlow59) + -1.0f));
		float fSlow62 = std::exp(-(fConst26 / fSlow48));
		float fSlow63 = std::exp(-(fConst27 / fSlow48)) / fSlow62 + -1.0f;
		float fSlow64 = Ffi_clar_faustpower2_f(fSlow62);
		float fSlow65 = 1.0f - fSlow64 * fConst13;
		float fSlow66 = 1.0f - fSlow64;
		float fSlow67 = 1.0f / fSlow66 * fSlow65 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_clar_faustpower2_f(fSlow66) * Ffi_clar_faustpower2_f(fSlow65) + -1.0f));
		float fSlow68 = std::exp(-(fConst33 / fSlow48));
		float fSlow69 = std::exp(-(fConst34 / fSlow48)) / fSlow68 + -1.0f;
		float fSlow70 = Ffi_clar_faustpower2_f(fSlow68);
		float fSlow71 = 1.0f - fSlow70 * fConst13;
		float fSlow72 = 1.0f - fSlow70;
		float fSlow73 = 1.0f / fSlow72 * fSlow71 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_clar_faustpower2_f(fSlow72) * Ffi_clar_faustpower2_f(fSlow71) + -1.0f));
		float fSlow74 = std::exp(-(fConst40 / fSlow48));
		float fSlow75 = std::exp(-(fConst41 / fSlow48)) / fSlow74 + -1.0f;
		float fSlow76 = Ffi_clar_faustpower2_f(fSlow74);
		float fSlow77 = 1.0f - fSlow76 * fConst13;
		float fSlow78 = 1.0f - fSlow76;
		float fSlow79 = 1.0f / fSlow78 * fSlow77 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_clar_faustpower2_f(fSlow78) * Ffi_clar_faustpower2_f(fSlow77) + -1.0f));
		float fSlow80 = std::exp(-(fConst47 / fSlow48));
		float fSlow81 = std::exp(-(fConst48 / fSlow48)) / fSlow80 + -1.0f;
		float fSlow82 = Ffi_clar_faustpower2_f(fSlow80);
		float fSlow83 = 1.0f - fSlow82 * fConst13;
		float fSlow84 = 1.0f - fSlow82;
		float fSlow85 = 1.0f / fSlow84 * fSlow83 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_clar_faustpower2_f(fSlow84) * Ffi_clar_faustpower2_f(fSlow83) + -1.0f));
		float fSlow86 = std::exp(-(fConst54 / fSlow48));
		float fSlow87 = std::exp(-(fConst55 / fSlow48)) / fSlow86 + -1.0f;
		float fSlow88 = Ffi_clar_faustpower2_f(fSlow86);
		float fSlow89 = 1.0f - fSlow88 * fConst13;
		float fSlow90 = 1.0f - fSlow88;
		float fSlow91 = 1.0f / fSlow90 * fSlow89 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_clar_faustpower2_f(fSlow90) * Ffi_clar_faustpower2_f(fSlow89) + -1.0f));
		float fSlow92 = std::exp(-(fConst61 / fSlow48));
		float fSlow93 = std::exp(-(fConst62 / fSlow48)) / fSlow92 + -1.0f;
		float fSlow94 = Ffi_clar_faustpower2_f(fSlow92);
		float fSlow95 = 1.0f - fSlow94 * fConst13;
		float fSlow96 = 1.0f - fSlow94;
		float fSlow97 = 1.0f / fSlow96 * fSlow95 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_clar_faustpower2_f(fSlow96) * Ffi_clar_faustpower2_f(fSlow95) + -1.0f));
		float fSlow98 = 0.525f / std::sqrt(2.0f * fSlow48);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iVec1[0] = 1;
			fRec0[0] = fConst1 * (fRec0[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0));
			float fTemp0 = 1.0f - fRec0[0] - fSlow0;
			int iTemp1 = 1 - iVec1[1];
			int iTemp2 = iSlow4 + iRec4[1];
			iRec3[0] = ((iTemp1) ? 0 : (iSlow5 + iRec3[1] + (iTemp2 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			fVec3[0] = fSlow6;
			iRec5[0] = iSlow7 & (iRec5[1] | (fRec7[1] >= 1.0f));
			iRec6[0] = iSlow7 * (iRec6[1] + 1);
			int iTemp3 = iSlow8 & (fRec7[1] > 0.0f);
			float fTemp4 = float(iRec6[1]);
			fRec7[0] = (fSlow13 * float(((((iRec5[1] == 0) & iSlow7) & (fRec7[1] < 1.0f)) & (fTemp4 > fSlow11)) * (1 - (fTemp4 < fSlow12))) + fRec7[1] * (1.0f - fSlow9 * float(iTemp3))) * float((iTemp3 == 0) | (fRec7[1] >= 1e-06f));
			iRec8[0] = 1103515245 * iRec8[1] + 12345;
			iRec9[0] = iSlow16 * (iRec9[1] + 1);
			float fTemp5 = fSlow17 * float(iRec9[0]);
			fRec10[0] = fSlow18 + fRec10[1] * float(fVec3[1] >= fSlow6);
			float fTemp6 = fSlow20 * std::max<float>(0.0f, std::min<float>(fSlow19 * fRec10[0], 1.0f) * (1.0f - fTemp5)) * (fSlow15 * float(iRec8[0]) + 0.9f) * (fSlow14 * fRec7[0] * ftbl0Ffi_clarSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))] + 1.0f);
			fVec4[0] = fSlow21;
			fRec12[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec4[1] - fSlow21) + fRec12[1]);
			float fTemp7 = fSlow30 * fRec1[(IOTA0 - iSlow29) & 8191] + fSlow28 * fRec1[(IOTA0 - iSlow26) & 8191];
			fVec5[0] = fTemp7;
			float fTemp8 = std::max<float>(0.0f, std::min<float>(fSlow34 * fRec10[0], 1.0f) - fTemp5);
			float fTemp9 = fSlow21 + fRec12[0];
			float fTemp10 = fTemp9 * fTemp8 * (fSlow33 * fTemp7 + fSlow32 * (fTemp7 + fVec5[1]) + fSlow31 * Ffi_clar_faustpower2_f(fTemp7));
			float fTemp11 = std::cos(fTemp10);
			float fTemp12 = std::sin(fTemp10);
			float fTemp13 = fTemp7 * fTemp11 - fTemp12 * fRec13[1];
			float fTemp14 = fTemp11 * fTemp13 - fTemp12 * fRec14[1];
			float fTemp15 = fTemp11 * fTemp14 - fTemp12 * fRec15[1];
			float fTemp16 = fTemp11 * fTemp15 - fTemp12 * fRec16[1];
			float fTemp17 = fTemp11 * fTemp16 - fTemp12 * fRec17[1];
			fRec18[0] = fTemp11 * fTemp17 - fTemp12 * fRec18[1];
			fRec17[0] = fTemp12 * fTemp17 + fTemp11 * fRec18[1];
			fRec16[0] = fTemp12 * fTemp16 + fTemp11 * fRec17[1];
			fRec15[0] = fTemp12 * fTemp15 + fTemp11 * fRec16[1];
			fRec14[0] = fTemp12 * fTemp14 + fTemp11 * fRec15[1];
			fRec13[0] = fTemp12 * fTemp13 + fTemp11 * fRec14[1];
			fVec6[0] = fSlow36;
			fRec21[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec6[1] - fSlow36) + fRec21[1]);
			float fTemp18 = fConst2 * (fSlow38 + fSlow37 * (fSlow36 + fRec21[0]));
			float fTemp19 = 1.0737418e+09f * (fTemp18 - std::rint(fTemp18));
			float fTemp20 = std::floor(fTemp19);
			int iTemp21 = iRec20[1] + int(16777216.0f * (fTemp19 - fTemp20));
			iRec19[0] = ((iTemp1) ? 0 : (iRec19[1] + int(fTemp20) + (iTemp21 >> 24)) & 1073741823);
			iRec20[0] = ((iTemp1) ? 0 : iTemp21 & 16777215);
			float fTemp22 = 3.1415927f * fTemp9 * ftbl0Ffi_clarSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec19[0] >> 6)), 65535))] * fTemp8;
			float fTemp23 = std::cos(fTemp22);
			float fTemp24 = std::sin(fTemp22);
			float fTemp25 = fTemp7 * fTemp23 - fTemp24 * fRec22[1];
			float fTemp26 = fTemp23 * fTemp25 - fTemp24 * fRec23[1];
			float fTemp27 = fTemp23 * fTemp26 - fTemp24 * fRec24[1];
			float fTemp28 = fTemp23 * fTemp27 - fTemp24 * fRec25[1];
			float fTemp29 = fTemp23 * fTemp28 - fTemp24 * fRec26[1];
			fRec27[0] = fTemp23 * fTemp29 - fTemp24 * fRec27[1];
			fRec26[0] = fTemp24 * fTemp29 + fTemp23 * fRec27[1];
			fRec25[0] = fTemp24 * fTemp28 + fTemp23 * fRec26[1];
			fRec24[0] = fTemp24 * fTemp27 + fTemp23 * fRec25[1];
			fRec23[0] = fTemp24 * fTemp26 + fTemp23 * fRec24[1];
			fRec22[0] = fTemp24 * fTemp25 + fTemp23 * fRec23[1];
			fRec11[0] = 0.5f * (fRec11[1] + fSlow39 * (fTemp7 * fTemp24 + fRec22[1] * fTemp23) + fSlow35 * (fTemp9 * (fTemp7 * fTemp12 + fRec13[1] * fTemp11) + fTemp7 * (1.0f - fRec12[0] - fSlow21)));
			float fTemp30 = 0.95f * fRec11[0] + fTemp6;
			float fTemp31 = 0.7f - fSlow40 * fTemp30;
			float fTemp32 = float(fTemp31 > 1.0f) + fTemp31 * float(fTemp31 <= 1.0f);
			fRec1[IOTA0 & 8191] = fTemp6 - fTemp30 * (float(-(fTemp32 < -1.0f)) + fTemp32 * float(fTemp32 >= -1.0f));
			float fTemp33 = fRec1[IOTA0 & 8191];
			fVec7[IOTA0 & 8191] = fSlow45 * fTemp33;
			float fTemp34 = fVec7[(IOTA0 - iSlow46) & 8191];
			float fTemp35 = fSlow0 + fRec0[0];
			float fTemp36 = fSlow47 * fTemp35 * fTemp34;
			float fTemp37 = fRec32[1] - fRec38[1];
			fRec38[0] = fRec38[1] + fConst8 * fTemp37;
			float fRec39 = fRec38[1] + fConst7 * fTemp37;
			float fTemp38 = fSlow49 * (fRec32[1] + fSlow50 * fRec39);
			fVec8[0] = fTemp38;
			fRec40[0] = fSlow54 * (fRec40[1] + std::min<float>(3.4028235e+38f, fVec8[1] - fTemp38));
			fVec9[IOTA0 & 65535] = 0.35355338f * (fRec40[0] + fTemp38) + 1e-20f;
			float fTemp39 = fVec9[(IOTA0 - iConst15) & 65535] + fTemp36 - 0.6f * fRec36[1];
			fVec10[IOTA0 & 8191] = fTemp39;
			fRec36[0] = fVec10[(IOTA0 - iConst16) & 8191];
			float fRec37 = 0.6f * fTemp39;
			float fTemp40 = fSlow55 * fTemp33 * fTemp35;
			float fTemp41 = fRec28[1] - fRec43[1];
			fRec43[0] = fRec43[1] + fConst8 * fTemp41;
			float fRec44 = fRec43[1] + fConst7 * fTemp41;
			float fTemp42 = fSlow56 * (fRec28[1] + fSlow57 * fRec44);
			fVec11[0] = fTemp42;
			fRec45[0] = fSlow61 * (fRec45[1] + std::min<float>(3.4028235e+38f, fVec11[1] - fTemp42));
			fVec12[IOTA0 & 32767] = 0.35355338f * (fRec45[0] + fTemp42) + 1e-20f;
			float fTemp43 = fVec12[(IOTA0 - iConst22) & 32767] + fTemp40 - 0.6f * fRec41[1];
			fVec13[IOTA0 & 4095] = fTemp43;
			fRec41[0] = fVec13[(IOTA0 - iConst23) & 4095];
			float fRec42 = 0.6f * fTemp43;
			float fTemp44 = fRec42 + fRec37;
			float fTemp45 = fRec30[1] - fRec48[1];
			fRec48[0] = fRec48[1] + fConst8 * fTemp45;
			float fRec49 = fRec48[1] + fConst7 * fTemp45;
			float fTemp46 = fSlow62 * (fRec30[1] + fSlow63 * fRec49);
			fVec14[0] = fTemp46;
			fRec50[0] = fSlow67 * (fRec50[1] + std::min<float>(3.4028235e+38f, fVec14[1] - fTemp46));
			fVec15[IOTA0 & 32767] = 0.35355338f * (fRec50[0] + fTemp46) + 1e-20f;
			float fTemp47 = fVec15[(IOTA0 - iConst29) & 32767] - (fTemp40 + 0.6f * fRec46[1]);
			fVec16[IOTA0 & 8191] = fTemp47;
			fRec46[0] = fVec16[(IOTA0 - iConst30) & 8191];
			float fRec47 = 0.6f * fTemp47;
			float fTemp48 = fRec34[1] - fRec53[1];
			fRec53[0] = fRec53[1] + fConst8 * fTemp48;
			float fRec54 = fRec53[1] + fConst7 * fTemp48;
			float fTemp49 = fSlow68 * (fRec34[1] + fSlow69 * fRec54);
			fVec17[0] = fTemp49;
			fRec55[0] = fSlow73 * (fRec55[1] + std::min<float>(3.4028235e+38f, fVec17[1] - fTemp49));
			fVec18[IOTA0 & 32767] = 0.35355338f * (fRec55[0] + fTemp49) + 1e-20f;
			float fTemp50 = fVec18[(IOTA0 - iConst36) & 32767] - (fTemp36 + 0.6f * fRec51[1]);
			fVec19[IOTA0 & 4095] = fTemp50;
			fRec51[0] = fVec19[(IOTA0 - iConst37) & 4095];
			float fRec52 = 0.6f * fTemp50;
			float fTemp51 = fRec52 + fRec47 + fTemp44;
			float fTemp52 = fRec29[1] - fRec58[1];
			fRec58[0] = fRec58[1] + fConst8 * fTemp52;
			float fRec59 = fRec58[1] + fConst7 * fTemp52;
			float fTemp53 = fSlow74 * (fRec29[1] + fSlow75 * fRec59);
			fVec20[0] = fTemp53;
			fRec60[0] = fSlow79 * (fRec60[1] + std::min<float>(3.4028235e+38f, fVec20[1] - fTemp53));
			fVec21[IOTA0 & 65535] = 0.35355338f * (fRec60[0] + fTemp53) + 1e-20f;
			float fTemp54 = fVec21[(IOTA0 - iConst43) & 65535] + fTemp40 + 0.6f * fRec56[1];
			fVec22[IOTA0 & 8191] = fTemp54;
			fRec56[0] = fVec22[(IOTA0 - iConst44) & 8191];
			float fRec57 = -(0.6f * fTemp54);
			float fTemp55 = fRec33[1] - fRec63[1];
			fRec63[0] = fRec63[1] + fConst8 * fTemp55;
			float fRec64 = fRec63[1] + fConst7 * fTemp55;
			float fTemp56 = fSlow80 * (fRec33[1] + fSlow81 * fRec64);
			fVec23[0] = fTemp56;
			fRec65[0] = fSlow85 * (fRec65[1] + std::min<float>(3.4028235e+38f, fVec23[1] - fTemp56));
			fVec24[IOTA0 & 65535] = 0.35355338f * (fRec65[0] + fTemp56) + 1e-20f;
			float fTemp57 = fVec24[(IOTA0 - iConst50) & 65535] + fTemp36 + 0.6f * fRec61[1];
			fVec25[IOTA0 & 8191] = fTemp57;
			fRec61[0] = fVec25[(IOTA0 - iConst51) & 8191];
			float fRec62 = -(0.6f * fTemp57);
			float fTemp58 = fRec31[1] - fRec68[1];
			fRec68[0] = fRec68[1] + fConst8 * fTemp58;
			float fRec69 = fRec68[1] + fConst7 * fTemp58;
			float fTemp59 = fSlow86 * (fRec31[1] + fSlow87 * fRec69);
			fVec26[0] = fTemp59;
			fRec70[0] = fSlow91 * (fRec70[1] + std::min<float>(3.4028235e+38f, fVec26[1] - fTemp59));
			fVec27[IOTA0 & 65535] = 0.35355338f * (fRec70[0] + fTemp59) + 1e-20f;
			float fTemp60 = 0.6f * fRec66[1] + fVec27[(IOTA0 - iConst57) & 65535];
			fVec28[IOTA0 & 8191] = fTemp60 - fTemp40;
			fRec66[0] = fVec28[(IOTA0 - iConst58) & 8191];
			float fRec67 = 0.6f * (fTemp40 - fTemp60);
			float fTemp61 = fRec35[1] - fRec73[1];
			fRec73[0] = fRec73[1] + fConst8 * fTemp61;
			float fRec74 = fRec73[1] + fConst7 * fTemp61;
			float fTemp62 = fSlow92 * (fRec35[1] + fSlow93 * fRec74);
			fVec29[0] = fTemp62;
			fRec75[0] = fSlow97 * (fRec75[1] + std::min<float>(3.4028235e+38f, fVec29[1] - fTemp62));
			fVec30[IOTA0 & 65535] = 0.35355338f * (fRec75[0] + fTemp62) + 1e-20f;
			float fTemp63 = 0.6f * fRec71[1] + fVec30[(IOTA0 - iConst64) & 65535];
			fVec31[IOTA0 & 4095] = fTemp63 - fTemp36;
			fRec71[0] = fVec31[(IOTA0 - iConst65) & 4095];
			float fRec72 = 0.6f * (fTemp36 - fTemp63);
			fRec28[0] = fRec71[1] + fRec66[1] + fRec61[1] + fRec56[1] + fRec51[1] + fRec46[1] + fRec36[1] + fRec41[1] + fRec72 + fRec67 + fRec62 + fRec57 + fTemp51;
			fRec29[0] = fRec51[1] + fRec46[1] + fRec36[1] + fRec41[1] + fTemp51 - (fRec71[1] + fRec66[1] + fRec61[1] + fRec56[1] + fRec72 + fRec67 + fRec57 + fRec62);
			float fTemp64 = fRec47 + fRec52;
			fRec30[0] = fRec61[1] + fRec56[1] + fRec36[1] + fRec41[1] + fRec62 + fRec57 + fTemp44 - (fRec71[1] + fRec66[1] + fRec51[1] + fRec46[1] + fRec72 + fRec67 + fTemp64);
			fRec31[0] = fRec71[1] + fRec66[1] + fRec36[1] + fRec41[1] + fRec72 + fRec67 + fTemp44 - (fRec61[1] + fRec56[1] + fRec51[1] + fRec46[1] + fRec62 + fRec57 + fTemp64);
			float fTemp65 = fRec37 + fRec52;
			float fTemp66 = fRec42 + fRec47;
			fRec32[0] = fRec66[1] + fRec56[1] + fRec46[1] + fRec41[1] + fRec67 + fRec57 + fTemp66 - (fRec71[1] + fRec61[1] + fRec51[1] + fRec36[1] + fRec72 + fRec62 + fTemp65);
			fRec33[0] = fRec71[1] + fRec61[1] + fRec46[1] + fRec41[1] + fRec72 + fRec62 + fTemp66 - (fRec66[1] + fRec56[1] + fRec51[1] + fRec36[1] + fRec67 + fRec57 + fTemp65);
			float fTemp67 = fRec37 + fRec47;
			float fTemp68 = fRec42 + fRec52;
			fRec34[0] = fRec71[1] + fRec56[1] + fRec51[1] + fRec41[1] + fRec72 + fRec57 + fTemp68 - (fRec66[1] + fRec61[1] + fRec46[1] + fRec36[1] + fRec67 + fRec62 + fTemp67);
			fRec35[0] = fRec66[1] + fRec61[1] + fRec51[1] + fRec41[1] + fRec67 + fRec62 + fTemp68 - (fRec71[1] + fRec56[1] + fRec46[1] + fRec36[1] + fRec72 + fRec57 + fTemp67);
			output0[i0] = FAUSTFLOAT(fSlow98 * (fRec29[0] + fRec30[0]) + fSlow44 * fTemp33 * fTemp0);
			output1[i0] = FAUSTFLOAT(fSlow98 * (fRec29[0] - fRec30[0]) + fSlow41 * fTemp34 * fTemp0);
			fVec0[1] = fVec0[0];
			iVec1[1] = iVec1[0];
			fRec0[1] = fRec0[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec3[1] = fVec3[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			fRec7[1] = fRec7[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fRec10[1] = fRec10[0];
			fVec4[1] = fVec4[0];
			fRec12[1] = fRec12[0];
			IOTA0 = IOTA0 + 1;
			fVec5[1] = fVec5[0];
			fRec18[1] = fRec18[0];
			fRec17[1] = fRec17[0];
			fRec16[1] = fRec16[0];
			fRec15[1] = fRec15[0];
			fRec14[1] = fRec14[0];
			fRec13[1] = fRec13[0];
			fVec6[1] = fVec6[0];
			fRec21[1] = fRec21[0];
			iRec19[1] = iRec19[0];
			iRec20[1] = iRec20[0];
			fRec27[1] = fRec27[0];
			fRec26[1] = fRec26[0];
			fRec25[1] = fRec25[0];
			fRec24[1] = fRec24[0];
			fRec23[1] = fRec23[0];
			fRec22[1] = fRec22[0];
			fRec11[1] = fRec11[0];
			fRec38[1] = fRec38[0];
			fVec8[1] = fVec8[0];
			fRec40[1] = fRec40[0];
			fRec36[1] = fRec36[0];
			fRec43[1] = fRec43[0];
			fVec11[1] = fVec11[0];
			fRec45[1] = fRec45[0];
			fRec41[1] = fRec41[0];
			fRec48[1] = fRec48[0];
			fVec14[1] = fVec14[0];
			fRec50[1] = fRec50[0];
			fRec46[1] = fRec46[0];
			fRec53[1] = fRec53[0];
			fVec17[1] = fVec17[0];
			fRec55[1] = fRec55[0];
			fRec51[1] = fRec51[0];
			fRec58[1] = fRec58[0];
			fVec20[1] = fVec20[0];
			fRec60[1] = fRec60[0];
			fRec56[1] = fRec56[0];
			fRec63[1] = fRec63[0];
			fVec23[1] = fVec23[0];
			fRec65[1] = fRec65[0];
			fRec61[1] = fRec61[0];
			fRec68[1] = fRec68[0];
			fVec26[1] = fVec26[0];
			fRec70[1] = fRec70[0];
			fRec66[1] = fRec66[0];
			fRec73[1] = fRec73[0];
			fVec29[1] = fVec29[0];
			fRec75[1] = fRec75[0];
			fRec71[1] = fRec71[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
		}
	}
};
dsp* makeFfi_clar()    { return new Ffi_clar(); }

class Ffi_saxSIG0 {
  private:
	int iVec5[2];
	int iRec12[2];
  public:
	int getNumInputsFfi_saxSIG0() {
		return 0;
	}
	int getNumOutputsFfi_saxSIG0() {
		return 1;
	}
	void instanceInitFfi_saxSIG0(int sample_rate) {
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iVec5[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec12[l16] = 0;
		}
	}
	void fillFfi_saxSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec5[0] = 1;
			iRec12[0] = (iVec5[1] + iRec12[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec12[0]));
			iVec5[1] = iVec5[0];
			iRec12[1] = iRec12[0];
		}
	}
};
static Ffi_saxSIG0* newFfi_saxSIG0() { return (Ffi_saxSIG0*)new Ffi_saxSIG0(); }
static void deleteFfi_saxSIG0(Ffi_saxSIG0* dsp) { delete dsp; }
static float Ffi_sax_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Ffi_saxSIG0[65536];
class Ffi_sax : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	int iVec1[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	float fVec2[2];
	float fRec3[2];
	int IOTA0;
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fHslider2;
	float fVec3[2];
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT fButton0;
	float fVec4[2];
	int iRec4[2];
	FAUSTFLOAT fHslider3;
	float fRec5[2];
	FAUSTFLOAT fHslider4;
	float fRec11[2];
	float fRec10[2];
	float fRec9[2];
	float fRec8[2];
	float fRec7[2];
	float fRec6[2];
	FAUSTFLOAT fHslider5;
	float fVec6[2];
	float fRec15[2];
	float fConst2;
	int iRec13[2];
	int iRec14[2];
	float fRec21[2];
	float fRec20[2];
	float fRec19[2];
	float fRec18[2];
	float fRec17[2];
	float fRec16[2];
	float fVec7[2];
	float fVec8[8192];
	FAUSTFLOAT fHslider6;
	int iRec22[2];
	int iRec23[2];
	FAUSTFLOAT fHslider7;
	int iRec24[2];
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT fHslider9;
	FAUSTFLOAT fHslider10;
	FAUSTFLOAT fHslider11;
	float fRec1[8192];
	FAUSTFLOAT fHslider12;
	FAUSTFLOAT fEntry2;
	float fVec9[8192];
	FAUSTFLOAT fHslider13;
	float fConst3;
	float fConst5;
	float fConst6;
	float fRec35[2];
	FAUSTFLOAT fHslider14;
	float fConst9;
	float fConst10;
	float fVec10[2];
	float fConst11;
	float fRec37[2];
	float fVec11[65536];
	int iConst13;
	float fVec12[8192];
	int iConst14;
	float fRec33[2];
	float fRec40[2];
	float fConst17;
	float fConst18;
	float fVec13[2];
	float fRec42[2];
	float fVec14[32768];
	int iConst20;
	float fVec15[4096];
	int iConst21;
	float fRec38[2];
	float fRec45[2];
	float fConst24;
	float fConst25;
	float fVec16[2];
	float fRec47[2];
	float fVec17[32768];
	int iConst27;
	float fVec18[8192];
	int iConst28;
	float fRec43[2];
	float fRec50[2];
	float fConst31;
	float fConst32;
	float fVec19[2];
	float fRec52[2];
	float fVec20[32768];
	int iConst34;
	float fVec21[4096];
	int iConst35;
	float fRec48[2];
	float fRec55[2];
	float fConst38;
	float fConst39;
	float fVec22[2];
	float fRec57[2];
	float fVec23[65536];
	int iConst41;
	float fVec24[8192];
	int iConst42;
	float fRec53[2];
	float fRec60[2];
	float fConst45;
	float fConst46;
	float fVec25[2];
	float fRec62[2];
	float fVec26[65536];
	int iConst48;
	float fVec27[8192];
	int iConst49;
	float fRec58[2];
	float fRec65[2];
	float fConst52;
	float fConst53;
	float fVec28[2];
	float fRec67[2];
	float fVec29[65536];
	int iConst55;
	float fVec30[8192];
	int iConst56;
	float fRec63[2];
	float fRec70[2];
	float fConst59;
	float fConst60;
	float fVec31[2];
	float fRec72[2];
	float fVec32[65536];
	int iConst62;
	float fVec33[4096];
	int iConst63;
	float fRec68[2];
	float fRec25[2];
	float fRec26[2];
	float fRec27[2];
	float fRec28[2];
	float fRec29[2];
	float fRec30[2];
	float fRec31[2];
	float fRec32[2];
 public:
	Ffi_sax() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffi_saxSIG0* sig0 = newFfi_saxSIG0();
		sig0->instanceInitFfi_saxSIG0(sample_rate);
		sig0->fillFfi_saxSIG0(65536, ftbl0Ffi_saxSIG0);
		deleteFfi_saxSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f - 44.1f / fConst0;
		fConst2 = 1.0f / fConst0;
		fConst3 = 0.5f * fConst0;
		float fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst5 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 + 1.0f));
		fConst6 = 2.0f * fConst5;
		float fConst7 = std::floor(0.174713f * fConst0 + 0.5f);
		float fConst8 = fConst7 / fConst0;
		fConst9 = 3.4538777f * fConst8;
		fConst10 = 2.3025851f * fConst8;
		fConst11 = ((6e+03f > (0.49f * fConst0)) ? -1.0f : std::cos(37699.113f / fConst0));
		float fConst12 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst13 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst7 + (-1.0f - fConst12))));
		iConst14 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst12 + -1.0f)));
		float fConst15 = std::floor(0.153129f * fConst0 + 0.5f);
		float fConst16 = fConst15 / fConst0;
		fConst17 = 3.4538777f * fConst16;
		fConst18 = 2.3025851f * fConst16;
		float fConst19 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst20 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst15 + (-1.0f - fConst19))));
		iConst21 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst19 + -1.0f)));
		float fConst22 = std::floor(0.127837f * fConst0 + 0.5f);
		float fConst23 = fConst22 / fConst0;
		fConst24 = 3.4538777f * fConst23;
		fConst25 = 2.3025851f * fConst23;
		float fConst26 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst27 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst22 + (-1.0f - fConst26))));
		iConst28 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst26 + -1.0f)));
		float fConst29 = std::floor(0.125f * fConst0 + 0.5f);
		float fConst30 = fConst29 / fConst0;
		fConst31 = 3.4538777f * fConst30;
		fConst32 = 2.3025851f * fConst30;
		float fConst33 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst34 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst29 + (-1.0f - fConst33))));
		iConst35 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst33 + -1.0f)));
		float fConst36 = std::floor(0.210389f * fConst0 + 0.5f);
		float fConst37 = fConst36 / fConst0;
		fConst38 = 3.4538777f * fConst37;
		fConst39 = 2.3025851f * fConst37;
		float fConst40 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst41 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst36 + (-1.0f - fConst40))));
		iConst42 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst40 + -1.0f)));
		float fConst43 = std::floor(0.192303f * fConst0 + 0.5f);
		float fConst44 = fConst43 / fConst0;
		fConst45 = 3.4538777f * fConst44;
		fConst46 = 2.3025851f * fConst44;
		float fConst47 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst48 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst43 + (-1.0f - fConst47))));
		iConst49 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst47 + -1.0f)));
		float fConst50 = std::floor(0.256891f * fConst0 + 0.5f);
		float fConst51 = fConst50 / fConst0;
		fConst52 = 3.4538777f * fConst51;
		fConst53 = 2.3025851f * fConst51;
		float fConst54 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst55 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst50 + (-1.0f - fConst54))));
		iConst56 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst54 + -1.0f)));
		float fConst57 = std::floor(0.219991f * fConst0 + 0.5f);
		float fConst58 = fConst57 / fConst0;
		fConst59 = 3.4538777f * fConst58;
		fConst60 = 2.3025851f * fConst58;
		float fConst61 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst62 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst57 + (-1.0f - fConst61))));
		iConst63 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst61 + -1.0f)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.137f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fEntry0 = FAUSTFLOAT(4.4e+02f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fEntry1 = FAUSTFLOAT(0.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.01f);
		fHslider4 = FAUSTFLOAT(0.1f);
		fHslider5 = FAUSTFLOAT(2.2e+02f);
		fHslider6 = FAUSTFLOAT(6.0f);
		fHslider7 = FAUSTFLOAT(0.1f);
		fHslider8 = FAUSTFLOAT(0.05f);
		fHslider9 = FAUSTFLOAT(1.0f);
		fHslider10 = FAUSTFLOAT(0.05f);
		fHslider11 = FAUSTFLOAT(0.3f);
		fHslider12 = FAUSTFLOAT(0.6f);
		fEntry2 = FAUSTFLOAT(1.0f);
		fHslider13 = FAUSTFLOAT(0.5f);
		fHslider14 = FAUSTFLOAT(0.72f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec4[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec5[l8] = 0.0f;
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
			fRec6[l14] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fVec6[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec15[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec13[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec14[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec21[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec20[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec19[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec18[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec17[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec16[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fVec7[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 8192; l28 = l28 + 1) {
			fVec8[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			iRec22[l29] = 0;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			iRec23[l30] = 0;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			iRec24[l31] = 0;
		}
		for (int l32 = 0; l32 < 8192; l32 = l32 + 1) {
			fRec1[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 8192; l33 = l33 + 1) {
			fVec9[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec35[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fVec10[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec37[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 65536; l37 = l37 + 1) {
			fVec11[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 8192; l38 = l38 + 1) {
			fVec12[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec33[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec40[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fVec13[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec42[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 32768; l43 = l43 + 1) {
			fVec14[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 4096; l44 = l44 + 1) {
			fVec15[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec38[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec45[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fVec16[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec47[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 32768; l49 = l49 + 1) {
			fVec17[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 8192; l50 = l50 + 1) {
			fVec18[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec43[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec50[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fVec19[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec52[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 32768; l55 = l55 + 1) {
			fVec20[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 4096; l56 = l56 + 1) {
			fVec21[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec48[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec55[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fVec22[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec57[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 65536; l61 = l61 + 1) {
			fVec23[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 8192; l62 = l62 + 1) {
			fVec24[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec53[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec60[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fVec25[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec62[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 65536; l67 = l67 + 1) {
			fVec26[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 8192; l68 = l68 + 1) {
			fVec27[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec58[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec65[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fVec28[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec67[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 65536; l73 = l73 + 1) {
			fVec29[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 8192; l74 = l74 + 1) {
			fVec30[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec63[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec70[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fVec31[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec72[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 65536; l79 = l79 + 1) {
			fVec32[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 4096; l80 = l80 + 1) {
			fVec33[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec68[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec25[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec26[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec27[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fRec28[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec29[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec30[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec31[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec32[l89] = 0.0f;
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
	virtual Ffi_sax* clone() {
		return new Ffi_sax();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("saxophony");
		ui_interface->openHorizontalBox("Basic_Parameters");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "tooltip", "Tone frequency");
		ui_interface->declare(&fEntry0, "unit", "Hz");
		ui_interface->addNumEntry("freq", &fEntry0, FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fEntry2, "1", "");
		ui_interface->declare(&fEntry2, "tooltip", "Gain (value between 0 and 1)");
		ui_interface->addNumEntry("gain", &fEntry2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fButton0, "1", "");
		ui_interface->declare(&fButton0, "tooltip", "noteOn = 1, noteOff = 0");
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Envelopes_and_Vibrato");
		ui_interface->openVerticalBox("Envelope_Parameters");
		ui_interface->declare(&fHslider10, "5", "");
		ui_interface->declare(&fHslider10, "tooltip", "Envelope attack duration");
		ui_interface->declare(&fHslider10, "unit", "s");
		ui_interface->addHorizontalSlider("Envelope_Attack", &fHslider10, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider3, "5", "");
		ui_interface->declare(&fHslider3, "tooltip", "Envelope release duration");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Envelope_Release", &fHslider3, FAUSTFLOAT(0.01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Vibrato_Parameters");
		ui_interface->declare(&fHslider6, "4", "");
		ui_interface->declare(&fHslider6, "unit", "Hz");
		ui_interface->addHorizontalSlider("Vibrato_Freq", &fHslider6, FAUSTFLOAT(6.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider7, "4", "");
		ui_interface->declare(&fHslider7, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Vibrato_Gain", &fHslider7, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Physical_and_Nonlinearity");
		ui_interface->openVerticalBox("Nonlinear_Filter_Parameters");
		ui_interface->declare(&fHslider5, "3", "");
		ui_interface->declare(&fHslider5, "tooltip", "Frequency of the sine wave for the modulation of theta (works if Modulation Type=3)");
		ui_interface->declare(&fHslider5, "unit", "Hz");
		ui_interface->addHorizontalSlider("Modulation_Frequency", &fHslider5, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fEntry1, "3", "");
		ui_interface->declare(&fEntry1, "tooltip", "0=theta is modulated by the incoming signal; 1=theta is modulated by the averaged incoming signal; 2=theta is modulated by the squared incoming signal; 3=theta is modulated by a sine wave of frequency freqMod; 4=theta is modulated by a sine wave of frequency freq;");
		ui_interface->addNumEntry("Modulation_Type", &fEntry1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "tooltip", "Nonlinearity factor (value between 0 and 1)");
		ui_interface->addHorizontalSlider("Nonlinearity", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "Attack duration of the nonlinearity", "");
		ui_interface->declare(&fHslider4, "unit", "s");
		ui_interface->addHorizontalSlider("Nonlinearity_Attack", &fHslider4, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Physical_Parameters");
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Blow_Position", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("Noise_Gain", &fHslider8, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider9, "2", "");
		ui_interface->declare(&fHslider9, "tooltip", "Breath pressure (a value between 0 and 1)");
		ui_interface->addHorizontalSlider("Pressure", &fHslider9, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider11, "2", "");
		ui_interface->declare(&fHslider11, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Reed_Stiffness", &fHslider11, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Reverb");
		ui_interface->addHorizontalSlider("reverbGain", &fHslider0, FAUSTFLOAT(0.137f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("roomSize", &fHslider14, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Spat");
		ui_interface->addHorizontalSlider("pan angle", &fHslider12, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("spatial width", &fHslider13, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = float(fEntry0);
		float fSlow3 = fConst0 / fSlow2 + -3.0f;
		float fSlow4 = float(fHslider2);
		float fSlow5 = std::max<float>(0.0f, (1.0f - fSlow4) * fSlow3);
		int iSlow6 = int(std::min<float>(4097.0f, fSlow5));
		int iSlow7 = std::min<int>(4097, std::max<int>(0, iSlow6 + 1)) + 1;
		float fSlow8 = std::floor(fSlow5);
		float fSlow9 = fSlow5 - fSlow8;
		int iSlow10 = std::min<int>(4097, std::max<int>(0, iSlow6)) + 1;
		float fSlow11 = fSlow8 + (1.0f - fSlow5);
		float fSlow12 = float(fEntry1);
		float fSlow13 = 3.1415927f * float(fSlow12 == 2.0f);
		float fSlow14 = 1.5707964f * float(fSlow12 == 1.0f);
		float fSlow15 = 3.1415927f * float(fSlow12 == 0.0f);
		float fSlow16 = float(fButton0);
		int iSlow17 = fSlow16 == 0.0f;
		float fSlow18 = float(fHslider3);
		float fSlow19 = 1.0f / std::max<float>(1.0f, fConst0 * fSlow18);
		float fSlow20 = float(fSlow16 > 0.0f);
		float fSlow21 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider4));
		float fSlow22 = float(fSlow12 < 3.0f);
		float fSlow23 = float(fHslider5);
		float fSlow24 = float(fSlow12 != 4.0f);
		float fSlow25 = fSlow2 * float(fSlow12 == 4.0f);
		float fSlow26 = float(fSlow12 >= 3.0f);
		float fSlow27 = std::max<float>(0.0f, fSlow4 * fSlow3 + 1.0f);
		int iSlow28 = int(std::min<float>(4097.0f, fSlow27));
		int iSlow29 = std::min<int>(4097, std::max<int>(0, iSlow28 + 1));
		float fSlow30 = std::floor(fSlow27);
		float fSlow31 = fSlow27 - fSlow30;
		int iSlow32 = std::min<int>(4097, std::max<int>(0, iSlow28));
		float fSlow33 = fSlow30 + (1.0f - fSlow27);
		float fSlow34 = fConst2 * float(fHslider6);
		float fSlow35 = 1.0737418e+09f * (fSlow34 - std::rint(fSlow34));
		float fSlow36 = std::floor(fSlow35);
		int iSlow37 = int(16777216.0f * (fSlow35 - fSlow36));
		int iSlow38 = int(fSlow36);
		float fSlow39 = float(fHslider7);
		float fSlow40 = 4.656613e-10f * float(fHslider8);
		float fSlow41 = float(fHslider9);
		float fSlow42 = 1.0f / std::max<float>(1.0f, fConst0 * fSlow18 * fSlow41);
		float fSlow43 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider10) * fSlow41);
		float fSlow44 = 0.3f * fSlow41 + 0.55f;
		float fSlow45 = 0.4f * float(fHslider11) + 0.1f;
		float fSlow46 = float(fHslider12);
		float fSlow47 = float(fEntry2);
		float fSlow48 = fSlow47 * (1.0f - fSlow46);
		int iSlow49 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst3 * (float(fHslider13) / fSlow2))));
		float fSlow50 = 0.3f * fSlow46;
		float fSlow51 = float(fHslider14);
		float fSlow52 = std::exp(-(fConst9 / fSlow51));
		float fSlow53 = std::exp(-(fConst10 / fSlow51)) / fSlow52 + -1.0f;
		float fSlow54 = Ffi_sax_faustpower2_f(fSlow52);
		float fSlow55 = 1.0f - fSlow54 * fConst11;
		float fSlow56 = 1.0f - fSlow54;
		float fSlow57 = 1.0f / fSlow56 * fSlow55 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_sax_faustpower2_f(fSlow56) * Ffi_sax_faustpower2_f(fSlow55) + -1.0f));
		float fSlow58 = 0.3f * fSlow48;
		float fSlow59 = std::exp(-(fConst17 / fSlow51));
		float fSlow60 = std::exp(-(fConst18 / fSlow51)) / fSlow59 + -1.0f;
		float fSlow61 = Ffi_sax_faustpower2_f(fSlow59);
		float fSlow62 = 1.0f - fSlow61 * fConst11;
		float fSlow63 = 1.0f - fSlow61;
		float fSlow64 = 1.0f / fSlow63 * fSlow62 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_sax_faustpower2_f(fSlow63) * Ffi_sax_faustpower2_f(fSlow62) + -1.0f));
		float fSlow65 = std::exp(-(fConst24 / fSlow51));
		float fSlow66 = std::exp(-(fConst25 / fSlow51)) / fSlow65 + -1.0f;
		float fSlow67 = Ffi_sax_faustpower2_f(fSlow65);
		float fSlow68 = 1.0f - fSlow67 * fConst11;
		float fSlow69 = 1.0f - fSlow67;
		float fSlow70 = 1.0f / fSlow69 * fSlow68 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_sax_faustpower2_f(fSlow69) * Ffi_sax_faustpower2_f(fSlow68) + -1.0f));
		float fSlow71 = std::exp(-(fConst31 / fSlow51));
		float fSlow72 = std::exp(-(fConst32 / fSlow51)) / fSlow71 + -1.0f;
		float fSlow73 = Ffi_sax_faustpower2_f(fSlow71);
		float fSlow74 = 1.0f - fSlow73 * fConst11;
		float fSlow75 = 1.0f - fSlow73;
		float fSlow76 = 1.0f / fSlow75 * fSlow74 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_sax_faustpower2_f(fSlow75) * Ffi_sax_faustpower2_f(fSlow74) + -1.0f));
		float fSlow77 = std::exp(-(fConst38 / fSlow51));
		float fSlow78 = std::exp(-(fConst39 / fSlow51)) / fSlow77 + -1.0f;
		float fSlow79 = Ffi_sax_faustpower2_f(fSlow77);
		float fSlow80 = 1.0f - fSlow79 * fConst11;
		float fSlow81 = 1.0f - fSlow79;
		float fSlow82 = 1.0f / fSlow81 * fSlow80 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_sax_faustpower2_f(fSlow81) * Ffi_sax_faustpower2_f(fSlow80) + -1.0f));
		float fSlow83 = std::exp(-(fConst45 / fSlow51));
		float fSlow84 = std::exp(-(fConst46 / fSlow51)) / fSlow83 + -1.0f;
		float fSlow85 = Ffi_sax_faustpower2_f(fSlow83);
		float fSlow86 = 1.0f - fSlow85 * fConst11;
		float fSlow87 = 1.0f - fSlow85;
		float fSlow88 = 1.0f / fSlow87 * fSlow86 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_sax_faustpower2_f(fSlow87) * Ffi_sax_faustpower2_f(fSlow86) + -1.0f));
		float fSlow89 = std::exp(-(fConst52 / fSlow51));
		float fSlow90 = std::exp(-(fConst53 / fSlow51)) / fSlow89 + -1.0f;
		float fSlow91 = Ffi_sax_faustpower2_f(fSlow89);
		float fSlow92 = 1.0f - fSlow91 * fConst11;
		float fSlow93 = 1.0f - fSlow91;
		float fSlow94 = 1.0f / fSlow93 * fSlow92 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_sax_faustpower2_f(fSlow93) * Ffi_sax_faustpower2_f(fSlow92) + -1.0f));
		float fSlow95 = std::exp(-(fConst59 / fSlow51));
		float fSlow96 = std::exp(-(fConst60 / fSlow51)) / fSlow95 + -1.0f;
		float fSlow97 = Ffi_sax_faustpower2_f(fSlow95);
		float fSlow98 = 1.0f - fSlow97 * fConst11;
		float fSlow99 = 1.0f - fSlow97;
		float fSlow100 = 1.0f / fSlow99 * fSlow98 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_sax_faustpower2_f(fSlow99) * Ffi_sax_faustpower2_f(fSlow98) + -1.0f));
		float fSlow101 = 0.525f / std::sqrt(2.0f * fSlow51);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iVec1[0] = 1;
			fRec0[0] = fConst1 * (fRec0[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0));
			float fTemp0 = 1.0f - fRec0[0] - fSlow0;
			fVec2[0] = fSlow1;
			fRec3[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec2[1] - fSlow1) + fRec3[1]);
			float fTemp1 = fSlow11 * fRec1[(IOTA0 - iSlow10) & 8191] + fSlow9 * fRec1[(IOTA0 - iSlow7) & 8191];
			fVec3[0] = fTemp1;
			fVec4[0] = fSlow16;
			iRec4[0] = iSlow17 * (iRec4[1] + 1);
			float fTemp2 = float(iRec4[0]);
			fRec5[0] = fSlow20 + fRec5[1] * float(fVec4[1] >= fSlow16);
			float fTemp3 = std::max<float>(0.0f, std::min<float>(fSlow21 * fRec5[0], 1.0f) - fSlow19 * fTemp2);
			float fTemp4 = fSlow1 + fRec3[0];
			float fTemp5 = fTemp4 * fTemp3 * (fSlow15 * fTemp1 + fSlow14 * (fTemp1 + fVec3[1]) + fSlow13 * Ffi_sax_faustpower2_f(fTemp1));
			float fTemp6 = std::cos(fTemp5);
			float fTemp7 = std::sin(fTemp5);
			float fTemp8 = fTemp1 * fTemp6 - fTemp7 * fRec6[1];
			float fTemp9 = fTemp6 * fTemp8 - fTemp7 * fRec7[1];
			float fTemp10 = fTemp6 * fTemp9 - fTemp7 * fRec8[1];
			float fTemp11 = fTemp6 * fTemp10 - fTemp7 * fRec9[1];
			float fTemp12 = fTemp6 * fTemp11 - fTemp7 * fRec10[1];
			fRec11[0] = fTemp6 * fTemp12 - fTemp7 * fRec11[1];
			fRec10[0] = fTemp7 * fTemp12 + fTemp6 * fRec11[1];
			fRec9[0] = fTemp7 * fTemp11 + fTemp6 * fRec10[1];
			fRec8[0] = fTemp7 * fTemp10 + fTemp6 * fRec9[1];
			fRec7[0] = fTemp7 * fTemp9 + fTemp6 * fRec8[1];
			fRec6[0] = fTemp7 * fTemp8 + fTemp6 * fRec7[1];
			int iTemp13 = 1 - iVec1[1];
			fVec6[0] = fSlow23;
			fRec15[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec6[1] - fSlow23) + fRec15[1]);
			float fTemp14 = fConst2 * (fSlow25 + fSlow24 * (fSlow23 + fRec15[0]));
			float fTemp15 = 1.0737418e+09f * (fTemp14 - std::rint(fTemp14));
			float fTemp16 = std::floor(fTemp15);
			int iTemp17 = iRec14[1] + int(16777216.0f * (fTemp15 - fTemp16));
			iRec13[0] = ((iTemp13) ? 0 : (iRec13[1] + int(fTemp16) + (iTemp17 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp13) ? 0 : iTemp17 & 16777215);
			float fTemp18 = 3.1415927f * fTemp4 * ftbl0Ffi_saxSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec13[0] >> 6)), 65535))] * fTemp3;
			float fTemp19 = std::cos(fTemp18);
			float fTemp20 = std::sin(fTemp18);
			float fTemp21 = fTemp1 * fTemp19 - fTemp20 * fRec16[1];
			float fTemp22 = fTemp19 * fTemp21 - fTemp20 * fRec17[1];
			float fTemp23 = fTemp19 * fTemp22 - fTemp20 * fRec18[1];
			float fTemp24 = fTemp19 * fTemp23 - fTemp20 * fRec19[1];
			float fTemp25 = fTemp19 * fTemp24 - fTemp20 * fRec20[1];
			fRec21[0] = fTemp19 * fTemp25 - fTemp20 * fRec21[1];
			fRec20[0] = fTemp20 * fTemp25 + fTemp19 * fRec21[1];
			fRec19[0] = fTemp20 * fTemp24 + fTemp19 * fRec20[1];
			fRec18[0] = fTemp20 * fTemp23 + fTemp19 * fRec19[1];
			fRec17[0] = fTemp20 * fTemp22 + fTemp19 * fRec18[1];
			fRec16[0] = fTemp20 * fTemp21 + fTemp19 * fRec17[1];
			float fTemp26 = fSlow26 * (fTemp1 * fTemp20 + fRec16[1] * fTemp19) + fSlow22 * (fTemp4 * (fTemp1 * fTemp7 + fRec6[1] * fTemp6) + fTemp1 * (1.0f - fRec3[0] - fSlow1));
			fVec7[0] = fTemp26;
			float fTemp27 = fTemp26 + fVec7[1];
			fVec8[IOTA0 & 8191] = fTemp27;
			float fTemp28 = 0.475f * (fTemp27 - (fSlow33 * fVec8[(IOTA0 - iSlow32) & 8191] + fSlow31 * fVec8[(IOTA0 - iSlow29) & 8191]));
			int iTemp29 = iSlow37 + iRec23[1];
			iRec22[0] = ((iTemp13) ? 0 : (iSlow38 + iRec22[1] + (iTemp29 >> 24)) & 1073741823);
			iRec23[0] = ((iTemp13) ? 0 : iTemp29 & 16777215);
			iRec24[0] = 1103515245 * iRec24[1] + 12345;
			float fTemp30 = fSlow44 * std::max<float>(0.0f, std::min<float>(fSlow43 * fRec5[0], 1.0f) - fSlow42 * fTemp2) * (fSlow40 * float(iRec24[0]) + 1.0f) * (fSlow39 * ftbl0Ffi_saxSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec22[0] >> 6)), 65535))] + 1.0f);
			float fTemp31 = fTemp30 + fTemp28;
			float fTemp32 = fSlow45 * fTemp31 + 0.7f;
			float fTemp33 = float(fTemp32 > 1.0f) + fTemp32 * float(fTemp32 <= 1.0f);
			fRec1[IOTA0 & 8191] = fTemp30 + 0.475f * fTemp27 - fTemp31 * (float(-(fTemp33 < -1.0f)) + fTemp33 * float(fTemp33 >= -1.0f));
			float fRec2 = -fTemp28;
			fVec9[IOTA0 & 8191] = fSlow47 * fRec2;
			float fTemp34 = fVec9[(IOTA0 - iSlow49) & 8191];
			float fTemp35 = fSlow0 + fRec0[0];
			float fTemp36 = fSlow50 * fTemp35 * fTemp34;
			float fTemp37 = fRec29[1] - fRec35[1];
			fRec35[0] = fRec35[1] + fConst6 * fTemp37;
			float fRec36 = fRec35[1] + fConst5 * fTemp37;
			float fTemp38 = fSlow52 * (fRec29[1] + fSlow53 * fRec36);
			fVec10[0] = fTemp38;
			fRec37[0] = fSlow57 * (fRec37[1] + std::min<float>(3.4028235e+38f, fVec10[1] - fTemp38));
			fVec11[IOTA0 & 65535] = 0.35355338f * (fRec37[0] + fTemp38) + 1e-20f;
			float fTemp39 = fVec11[(IOTA0 - iConst13) & 65535] + fTemp36 - 0.6f * fRec33[1];
			fVec12[IOTA0 & 8191] = fTemp39;
			fRec33[0] = fVec12[(IOTA0 - iConst14) & 8191];
			float fRec34 = 0.6f * fTemp39;
			float fTemp40 = fSlow58 * fRec2 * fTemp35;
			float fTemp41 = fRec25[1] - fRec40[1];
			fRec40[0] = fRec40[1] + fConst6 * fTemp41;
			float fRec41 = fRec40[1] + fConst5 * fTemp41;
			float fTemp42 = fSlow59 * (fRec25[1] + fSlow60 * fRec41);
			fVec13[0] = fTemp42;
			fRec42[0] = fSlow64 * (fRec42[1] + std::min<float>(3.4028235e+38f, fVec13[1] - fTemp42));
			fVec14[IOTA0 & 32767] = 0.35355338f * (fRec42[0] + fTemp42) + 1e-20f;
			float fTemp43 = fVec14[(IOTA0 - iConst20) & 32767] + fTemp40 - 0.6f * fRec38[1];
			fVec15[IOTA0 & 4095] = fTemp43;
			fRec38[0] = fVec15[(IOTA0 - iConst21) & 4095];
			float fRec39 = 0.6f * fTemp43;
			float fTemp44 = fRec39 + fRec34;
			float fTemp45 = fRec27[1] - fRec45[1];
			fRec45[0] = fRec45[1] + fConst6 * fTemp45;
			float fRec46 = fRec45[1] + fConst5 * fTemp45;
			float fTemp46 = fSlow65 * (fRec27[1] + fSlow66 * fRec46);
			fVec16[0] = fTemp46;
			fRec47[0] = fSlow70 * (fRec47[1] + std::min<float>(3.4028235e+38f, fVec16[1] - fTemp46));
			fVec17[IOTA0 & 32767] = 0.35355338f * (fRec47[0] + fTemp46) + 1e-20f;
			float fTemp47 = fVec17[(IOTA0 - iConst27) & 32767] - (fTemp40 + 0.6f * fRec43[1]);
			fVec18[IOTA0 & 8191] = fTemp47;
			fRec43[0] = fVec18[(IOTA0 - iConst28) & 8191];
			float fRec44 = 0.6f * fTemp47;
			float fTemp48 = fRec31[1] - fRec50[1];
			fRec50[0] = fRec50[1] + fConst6 * fTemp48;
			float fRec51 = fRec50[1] + fConst5 * fTemp48;
			float fTemp49 = fSlow71 * (fRec31[1] + fSlow72 * fRec51);
			fVec19[0] = fTemp49;
			fRec52[0] = fSlow76 * (fRec52[1] + std::min<float>(3.4028235e+38f, fVec19[1] - fTemp49));
			fVec20[IOTA0 & 32767] = 0.35355338f * (fRec52[0] + fTemp49) + 1e-20f;
			float fTemp50 = fVec20[(IOTA0 - iConst34) & 32767] - (fTemp36 + 0.6f * fRec48[1]);
			fVec21[IOTA0 & 4095] = fTemp50;
			fRec48[0] = fVec21[(IOTA0 - iConst35) & 4095];
			float fRec49 = 0.6f * fTemp50;
			float fTemp51 = fRec49 + fRec44 + fTemp44;
			float fTemp52 = fRec26[1] - fRec55[1];
			fRec55[0] = fRec55[1] + fConst6 * fTemp52;
			float fRec56 = fRec55[1] + fConst5 * fTemp52;
			float fTemp53 = fSlow77 * (fRec26[1] + fSlow78 * fRec56);
			fVec22[0] = fTemp53;
			fRec57[0] = fSlow82 * (fRec57[1] + std::min<float>(3.4028235e+38f, fVec22[1] - fTemp53));
			fVec23[IOTA0 & 65535] = 0.35355338f * (fRec57[0] + fTemp53) + 1e-20f;
			float fTemp54 = fVec23[(IOTA0 - iConst41) & 65535] + fTemp40 + 0.6f * fRec53[1];
			fVec24[IOTA0 & 8191] = fTemp54;
			fRec53[0] = fVec24[(IOTA0 - iConst42) & 8191];
			float fRec54 = -(0.6f * fTemp54);
			float fTemp55 = fRec30[1] - fRec60[1];
			fRec60[0] = fRec60[1] + fConst6 * fTemp55;
			float fRec61 = fRec60[1] + fConst5 * fTemp55;
			float fTemp56 = fSlow83 * (fRec30[1] + fSlow84 * fRec61);
			fVec25[0] = fTemp56;
			fRec62[0] = fSlow88 * (fRec62[1] + std::min<float>(3.4028235e+38f, fVec25[1] - fTemp56));
			fVec26[IOTA0 & 65535] = 0.35355338f * (fRec62[0] + fTemp56) + 1e-20f;
			float fTemp57 = fVec26[(IOTA0 - iConst48) & 65535] + fTemp36 + 0.6f * fRec58[1];
			fVec27[IOTA0 & 8191] = fTemp57;
			fRec58[0] = fVec27[(IOTA0 - iConst49) & 8191];
			float fRec59 = -(0.6f * fTemp57);
			float fTemp58 = fRec28[1] - fRec65[1];
			fRec65[0] = fRec65[1] + fConst6 * fTemp58;
			float fRec66 = fRec65[1] + fConst5 * fTemp58;
			float fTemp59 = fSlow89 * (fRec28[1] + fSlow90 * fRec66);
			fVec28[0] = fTemp59;
			fRec67[0] = fSlow94 * (fRec67[1] + std::min<float>(3.4028235e+38f, fVec28[1] - fTemp59));
			fVec29[IOTA0 & 65535] = 0.35355338f * (fRec67[0] + fTemp59) + 1e-20f;
			float fTemp60 = 0.6f * fRec63[1] + fVec29[(IOTA0 - iConst55) & 65535];
			fVec30[IOTA0 & 8191] = fTemp60 - fTemp40;
			fRec63[0] = fVec30[(IOTA0 - iConst56) & 8191];
			float fRec64 = 0.6f * (fTemp40 - fTemp60);
			float fTemp61 = fRec32[1] - fRec70[1];
			fRec70[0] = fRec70[1] + fConst6 * fTemp61;
			float fRec71 = fRec70[1] + fConst5 * fTemp61;
			float fTemp62 = fSlow95 * (fRec32[1] + fSlow96 * fRec71);
			fVec31[0] = fTemp62;
			fRec72[0] = fSlow100 * (fRec72[1] + std::min<float>(3.4028235e+38f, fVec31[1] - fTemp62));
			fVec32[IOTA0 & 65535] = 0.35355338f * (fRec72[0] + fTemp62) + 1e-20f;
			float fTemp63 = 0.6f * fRec68[1] + fVec32[(IOTA0 - iConst62) & 65535];
			fVec33[IOTA0 & 4095] = fTemp63 - fTemp36;
			fRec68[0] = fVec33[(IOTA0 - iConst63) & 4095];
			float fRec69 = 0.6f * (fTemp36 - fTemp63);
			fRec25[0] = fRec68[1] + fRec63[1] + fRec58[1] + fRec53[1] + fRec48[1] + fRec43[1] + fRec33[1] + fRec38[1] + fRec69 + fRec64 + fRec59 + fRec54 + fTemp51;
			fRec26[0] = fRec48[1] + fRec43[1] + fRec33[1] + fRec38[1] + fTemp51 - (fRec68[1] + fRec63[1] + fRec58[1] + fRec53[1] + fRec69 + fRec64 + fRec54 + fRec59);
			float fTemp64 = fRec44 + fRec49;
			fRec27[0] = fRec58[1] + fRec53[1] + fRec33[1] + fRec38[1] + fRec59 + fRec54 + fTemp44 - (fRec68[1] + fRec63[1] + fRec48[1] + fRec43[1] + fRec69 + fRec64 + fTemp64);
			fRec28[0] = fRec68[1] + fRec63[1] + fRec33[1] + fRec38[1] + fRec69 + fRec64 + fTemp44 - (fRec58[1] + fRec53[1] + fRec48[1] + fRec43[1] + fRec59 + fRec54 + fTemp64);
			float fTemp65 = fRec34 + fRec49;
			float fTemp66 = fRec39 + fRec44;
			fRec29[0] = fRec63[1] + fRec53[1] + fRec43[1] + fRec38[1] + fRec64 + fRec54 + fTemp66 - (fRec68[1] + fRec58[1] + fRec48[1] + fRec33[1] + fRec69 + fRec59 + fTemp65);
			fRec30[0] = fRec68[1] + fRec58[1] + fRec43[1] + fRec38[1] + fRec69 + fRec59 + fTemp66 - (fRec63[1] + fRec53[1] + fRec48[1] + fRec33[1] + fRec64 + fRec54 + fTemp65);
			float fTemp67 = fRec34 + fRec44;
			float fTemp68 = fRec39 + fRec49;
			fRec31[0] = fRec68[1] + fRec53[1] + fRec48[1] + fRec38[1] + fRec69 + fRec54 + fTemp68 - (fRec63[1] + fRec58[1] + fRec43[1] + fRec33[1] + fRec64 + fRec59 + fTemp67);
			fRec32[0] = fRec63[1] + fRec58[1] + fRec48[1] + fRec38[1] + fRec64 + fRec59 + fTemp68 - (fRec68[1] + fRec53[1] + fRec43[1] + fRec33[1] + fRec69 + fRec54 + fTemp67);
			output0[i0] = FAUSTFLOAT(fSlow101 * (fRec26[0] + fRec27[0]) + fSlow48 * fRec2 * fTemp0);
			output1[i0] = FAUSTFLOAT(fSlow101 * (fRec26[0] - fRec27[0]) + fSlow46 * fTemp34 * fTemp0);
			fVec0[1] = fVec0[0];
			iVec1[1] = iVec1[0];
			fRec0[1] = fRec0[0];
			fVec2[1] = fVec2[0];
			fRec3[1] = fRec3[0];
			IOTA0 = IOTA0 + 1;
			fVec3[1] = fVec3[0];
			fVec4[1] = fVec4[0];
			iRec4[1] = iRec4[0];
			fRec5[1] = fRec5[0];
			fRec11[1] = fRec11[0];
			fRec10[1] = fRec10[0];
			fRec9[1] = fRec9[0];
			fRec8[1] = fRec8[0];
			fRec7[1] = fRec7[0];
			fRec6[1] = fRec6[0];
			fVec6[1] = fVec6[0];
			fRec15[1] = fRec15[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			fRec21[1] = fRec21[0];
			fRec20[1] = fRec20[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			fRec17[1] = fRec17[0];
			fRec16[1] = fRec16[0];
			fVec7[1] = fVec7[0];
			iRec22[1] = iRec22[0];
			iRec23[1] = iRec23[0];
			iRec24[1] = iRec24[0];
			fRec35[1] = fRec35[0];
			fVec10[1] = fVec10[0];
			fRec37[1] = fRec37[0];
			fRec33[1] = fRec33[0];
			fRec40[1] = fRec40[0];
			fVec13[1] = fVec13[0];
			fRec42[1] = fRec42[0];
			fRec38[1] = fRec38[0];
			fRec45[1] = fRec45[0];
			fVec16[1] = fVec16[0];
			fRec47[1] = fRec47[0];
			fRec43[1] = fRec43[0];
			fRec50[1] = fRec50[0];
			fVec19[1] = fVec19[0];
			fRec52[1] = fRec52[0];
			fRec48[1] = fRec48[0];
			fRec55[1] = fRec55[0];
			fVec22[1] = fVec22[0];
			fRec57[1] = fRec57[0];
			fRec53[1] = fRec53[0];
			fRec60[1] = fRec60[0];
			fVec25[1] = fVec25[0];
			fRec62[1] = fRec62[0];
			fRec58[1] = fRec58[0];
			fRec65[1] = fRec65[0];
			fVec28[1] = fVec28[0];
			fRec67[1] = fRec67[0];
			fRec63[1] = fRec63[0];
			fRec70[1] = fRec70[0];
			fVec31[1] = fVec31[0];
			fRec72[1] = fRec72[0];
			fRec68[1] = fRec68[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
		}
	}
};
dsp* makeFfi_sax()    { return new Ffi_sax(); }

class Ffi_brassSIG0 {
  private:
	int iVec5[2];
	int iRec12[2];
  public:
	int getNumInputsFfi_brassSIG0() {
		return 0;
	}
	int getNumOutputsFfi_brassSIG0() {
		return 1;
	}
	void instanceInitFfi_brassSIG0(int sample_rate) {
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iVec5[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec12[l16] = 0;
		}
	}
	void fillFfi_brassSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec5[0] = 1;
			iRec12[0] = (iVec5[1] + iRec12[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec12[0]));
			iVec5[1] = iVec5[0];
			iRec12[1] = iRec12[0];
		}
	}
};
static Ffi_brassSIG0* newFfi_brassSIG0() { return (Ffi_brassSIG0*)new Ffi_brassSIG0(); }
static void deleteFfi_brassSIG0(Ffi_brassSIG0* dsp) { delete dsp; }
static float Ffi_brass_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Ffi_brassSIG0[65536];
class Ffi_brass : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	int iVec1[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec0[2];
	FAUSTFLOAT fHslider1;
	float fVec2[2];
	float fRec3[2];
	int IOTA0;
	FAUSTFLOAT fEntry0;
	float fConst2;
	FAUSTFLOAT fHslider2;
	float fVec3[2];
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT fButton0;
	float fVec4[2];
	int iRec4[2];
	FAUSTFLOAT fHslider3;
	float fRec5[2];
	FAUSTFLOAT fHslider4;
	float fRec11[2];
	float fRec10[2];
	float fRec9[2];
	float fRec8[2];
	float fRec7[2];
	float fRec6[2];
	FAUSTFLOAT fHslider5;
	float fVec6[2];
	float fRec15[2];
	float fConst3;
	int iRec13[2];
	int iRec14[2];
	float fRec21[2];
	float fRec20[2];
	float fRec19[2];
	float fRec18[2];
	float fRec17[2];
	float fRec16[2];
	FAUSTFLOAT fHslider6;
	int iRec22[2];
	int iRec23[2];
	int iRec24[2];
	int iRec25[2];
	FAUSTFLOAT fHslider7;
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT fHslider9;
	float fRec26[2];
	FAUSTFLOAT fHslider10;
	FAUSTFLOAT fHslider11;
	FAUSTFLOAT fHslider12;
	FAUSTFLOAT fHslider13;
	float fConst4;
	int iVec7[2];
	float fVec8[2];
	float fRec27[2];
	float fRec28[2];
	float fVec9[2];
	float fConst5;
	float fRec2[2];
	float fRec1[8192];
	FAUSTFLOAT fHslider14;
	FAUSTFLOAT fEntry2;
	float fVec10[8192];
	FAUSTFLOAT fHslider15;
	float fConst6;
	float fConst8;
	float fConst9;
	float fRec40[2];
	FAUSTFLOAT fHslider16;
	float fConst12;
	float fConst13;
	float fVec11[2];
	float fConst14;
	float fRec42[2];
	float fVec12[65536];
	int iConst16;
	float fVec13[8192];
	int iConst17;
	float fRec38[2];
	float fRec45[2];
	float fConst20;
	float fConst21;
	float fVec14[2];
	float fRec47[2];
	float fVec15[32768];
	int iConst23;
	float fVec16[4096];
	int iConst24;
	float fRec43[2];
	float fRec50[2];
	float fConst27;
	float fConst28;
	float fVec17[2];
	float fRec52[2];
	float fVec18[32768];
	int iConst30;
	float fVec19[8192];
	int iConst31;
	float fRec48[2];
	float fRec55[2];
	float fConst34;
	float fConst35;
	float fVec20[2];
	float fRec57[2];
	float fVec21[32768];
	int iConst37;
	float fVec22[4096];
	int iConst38;
	float fRec53[2];
	float fRec60[2];
	float fConst41;
	float fConst42;
	float fVec23[2];
	float fRec62[2];
	float fVec24[65536];
	int iConst44;
	float fVec25[8192];
	int iConst45;
	float fRec58[2];
	float fRec65[2];
	float fConst48;
	float fConst49;
	float fVec26[2];
	float fRec67[2];
	float fVec27[65536];
	int iConst51;
	float fVec28[8192];
	int iConst52;
	float fRec63[2];
	float fRec70[2];
	float fConst55;
	float fConst56;
	float fVec29[2];
	float fRec72[2];
	float fVec30[65536];
	int iConst58;
	float fVec31[8192];
	int iConst59;
	float fRec68[2];
	float fRec75[2];
	float fConst62;
	float fConst63;
	float fVec32[2];
	float fRec77[2];
	float fVec33[65536];
	int iConst65;
	float fVec34[4096];
	int iConst66;
	float fRec73[2];
	float fRec30[2];
	float fRec31[2];
	float fRec32[2];
	float fRec33[2];
	float fRec34[2];
	float fRec35[2];
	float fRec36[2];
	float fRec37[2];
 public:
	Ffi_brass() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffi_brassSIG0* sig0 = newFfi_brassSIG0();
		sig0->instanceInitFfi_brassSIG0(sample_rate);
		sig0->fillFfi_brassSIG0(65536, ftbl0Ffi_brassSIG0);
		deleteFfi_brassSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f - 44.1f / fConst0;
		fConst2 = 2.0f * fConst0;
		fConst3 = 1.0f / fConst0;
		fConst4 = 3.1415927f / fConst0;
		fConst5 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst6 = 0.5f * fConst0;
		float fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst8 = fConst7 * std::min<float>(3.4028235e+38f, 1.0f / (fConst7 + 1.0f));
		fConst9 = 2.0f * fConst8;
		float fConst10 = std::floor(0.174713f * fConst0 + 0.5f);
		float fConst11 = fConst10 / fConst0;
		fConst12 = 3.4538777f * fConst11;
		fConst13 = 2.3025851f * fConst11;
		fConst14 = ((6e+03f > (0.49f * fConst0)) ? -1.0f : std::cos(37699.113f / fConst0));
		float fConst15 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst16 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst10 + (-1.0f - fConst15))));
		iConst17 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst15 + -1.0f)));
		float fConst18 = std::floor(0.153129f * fConst0 + 0.5f);
		float fConst19 = fConst18 / fConst0;
		fConst20 = 3.4538777f * fConst19;
		fConst21 = 2.3025851f * fConst19;
		float fConst22 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst23 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst18 + (-1.0f - fConst22))));
		iConst24 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst22 + -1.0f)));
		float fConst25 = std::floor(0.127837f * fConst0 + 0.5f);
		float fConst26 = fConst25 / fConst0;
		fConst27 = 3.4538777f * fConst26;
		fConst28 = 2.3025851f * fConst26;
		float fConst29 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst30 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst25 + (-1.0f - fConst29))));
		iConst31 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst29 + -1.0f)));
		float fConst32 = std::floor(0.125f * fConst0 + 0.5f);
		float fConst33 = fConst32 / fConst0;
		fConst34 = 3.4538777f * fConst33;
		fConst35 = 2.3025851f * fConst33;
		float fConst36 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst37 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst32 + (-1.0f - fConst36))));
		iConst38 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst36 + -1.0f)));
		float fConst39 = std::floor(0.210389f * fConst0 + 0.5f);
		float fConst40 = fConst39 / fConst0;
		fConst41 = 3.4538777f * fConst40;
		fConst42 = 2.3025851f * fConst40;
		float fConst43 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst44 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst39 + (-1.0f - fConst43))));
		iConst45 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst43 + -1.0f)));
		float fConst46 = std::floor(0.192303f * fConst0 + 0.5f);
		float fConst47 = fConst46 / fConst0;
		fConst48 = 3.4538777f * fConst47;
		fConst49 = 2.3025851f * fConst47;
		float fConst50 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst51 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst46 + (-1.0f - fConst50))));
		iConst52 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst50 + -1.0f)));
		float fConst53 = std::floor(0.256891f * fConst0 + 0.5f);
		float fConst54 = fConst53 / fConst0;
		fConst55 = 3.4538777f * fConst54;
		fConst56 = 2.3025851f * fConst54;
		float fConst57 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst58 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst53 + (-1.0f - fConst57))));
		iConst59 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst57 + -1.0f)));
		float fConst60 = std::floor(0.219991f * fConst0 + 0.5f);
		float fConst61 = fConst60 / fConst0;
		fConst62 = 3.4538777f * fConst61;
		fConst63 = 2.3025851f * fConst61;
		float fConst64 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst65 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst60 + (-1.0f - fConst64))));
		iConst66 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst64 + -1.0f)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.137f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fEntry0 = FAUSTFLOAT(4.4e+02f);
		fHslider2 = FAUSTFLOAT(0.041f);
		fEntry1 = FAUSTFLOAT(0.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.07f);
		fHslider4 = FAUSTFLOAT(0.1f);
		fHslider5 = FAUSTFLOAT(2.2e+02f);
		fHslider6 = FAUSTFLOAT(6.0f);
		fHslider7 = FAUSTFLOAT(0.1f);
		fHslider8 = FAUSTFLOAT(0.05f);
		fHslider9 = FAUSTFLOAT(0.5f);
		fHslider10 = FAUSTFLOAT(0.05f);
		fHslider11 = FAUSTFLOAT(0.005f);
		fHslider12 = FAUSTFLOAT(1.0f);
		fHslider13 = FAUSTFLOAT(0.78f);
		fHslider14 = FAUSTFLOAT(0.6f);
		fEntry2 = FAUSTFLOAT(1.0f);
		fHslider15 = FAUSTFLOAT(0.5f);
		fHslider16 = FAUSTFLOAT(0.72f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec3[l4] = 0.0f;
		}
		IOTA0 = 0;
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec4[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec5[l8] = 0.0f;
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
			fRec6[l14] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fVec6[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec15[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec13[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec14[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec21[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec20[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec19[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec18[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec17[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec16[l26] = 0.0f;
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
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			iRec25[l30] = 0;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec26[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			iVec7[l32] = 0;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fVec8[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec27[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec28[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fVec9[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec2[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 8192; l38 = l38 + 1) {
			fRec1[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 8192; l39 = l39 + 1) {
			fVec10[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec40[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fVec11[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec42[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 65536; l43 = l43 + 1) {
			fVec12[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 8192; l44 = l44 + 1) {
			fVec13[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec38[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec45[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fVec14[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec47[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 32768; l49 = l49 + 1) {
			fVec15[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 4096; l50 = l50 + 1) {
			fVec16[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec43[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec50[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fVec17[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec52[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 32768; l55 = l55 + 1) {
			fVec18[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 8192; l56 = l56 + 1) {
			fVec19[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec48[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec55[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fVec20[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec57[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 32768; l61 = l61 + 1) {
			fVec21[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 4096; l62 = l62 + 1) {
			fVec22[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec53[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec60[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fVec23[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec62[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 65536; l67 = l67 + 1) {
			fVec24[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 8192; l68 = l68 + 1) {
			fVec25[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec58[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec65[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fVec26[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec67[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 65536; l73 = l73 + 1) {
			fVec27[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 8192; l74 = l74 + 1) {
			fVec28[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec63[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec70[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fVec29[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec72[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 65536; l79 = l79 + 1) {
			fVec30[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 8192; l80 = l80 + 1) {
			fVec31[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec68[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec75[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fVec32[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec77[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 65536; l85 = l85 + 1) {
			fVec33[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 4096; l86 = l86 + 1) {
			fVec34[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec73[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec30[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec31[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec32[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec33[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec34[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec35[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec36[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fRec37[l95] = 0.0f;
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
	virtual Ffi_brass* clone() {
		return new Ffi_brass();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("brass");
		ui_interface->openHorizontalBox("Basic_Parameters");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "tooltip", "Tone frequency");
		ui_interface->declare(&fEntry0, "unit", "Hz");
		ui_interface->addNumEntry("freq", &fEntry0, FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fEntry2, "1", "");
		ui_interface->declare(&fEntry2, "tooltip", "Gain (value between 0 and 1)");
		ui_interface->addNumEntry("gain", &fEntry2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fButton0, "1", "");
		ui_interface->declare(&fButton0, "tooltip", "noteOn = 1, noteOff = 0");
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Envelopes_and_Vibrato");
		ui_interface->openVerticalBox("Envelope_Parameters");
		ui_interface->declare(&fHslider11, "5", "");
		ui_interface->declare(&fHslider11, "tooltip", "Envelope attack duration");
		ui_interface->declare(&fHslider11, "unit", "s");
		ui_interface->addHorizontalSlider("Envelope_Attack", &fHslider11, FAUSTFLOAT(0.005f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider3, "5", "");
		ui_interface->declare(&fHslider3, "tooltip", "Envelope release duration");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Envelope_Release", &fHslider3, FAUSTFLOAT(0.07f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Vibrato_Parameters");
		ui_interface->declare(&fHslider9, "4", "");
		ui_interface->declare(&fHslider9, "tooltip", "Vibrato attack duration");
		ui_interface->declare(&fHslider9, "unit", "s");
		ui_interface->addHorizontalSlider("Vibrato_Attack", &fHslider9, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider8, "4", "");
		ui_interface->declare(&fHslider8, "tooltip", "Vibrato silence duration before attack");
		ui_interface->declare(&fHslider8, "unit", "s");
		ui_interface->addHorizontalSlider("Vibrato_Begin", &fHslider8, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider6, "4", "");
		ui_interface->declare(&fHslider6, "unit", "Hz");
		ui_interface->addHorizontalSlider("Vibrato_Freq", &fHslider6, FAUSTFLOAT(6.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider10, "4", "");
		ui_interface->declare(&fHslider10, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Vibrato_Gain", &fHslider10, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider7, "4", "");
		ui_interface->declare(&fHslider7, "tooltip", "Vibrato release duration");
		ui_interface->declare(&fHslider7, "unit", "s");
		ui_interface->addHorizontalSlider("Vibrato_Release", &fHslider7, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Physical_and_Nonlinearity");
		ui_interface->openVerticalBox("Nonlinear_Filter_Parameters");
		ui_interface->declare(&fHslider5, "3", "");
		ui_interface->declare(&fHslider5, "tooltip", "Frequency of the sine wave for the modulation of theta (works if Modulation Type=3)");
		ui_interface->declare(&fHslider5, "unit", "Hz");
		ui_interface->addHorizontalSlider("Modulation_Frequency", &fHslider5, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fEntry1, "3", "");
		ui_interface->declare(&fEntry1, "tooltip", "0=theta is modulated by the incoming signal; 1=theta is modulated by the averaged incoming signal; 2=theta is modulated by the squared incoming signal; 3=theta is modulated by a sine wave of frequency freqMod; 4=theta is modulated by a sine wave of frequency freq;");
		ui_interface->addNumEntry("Modulation_Type", &fEntry1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "tooltip", "Nonlinearity factor (value between 0 and 1)");
		ui_interface->addHorizontalSlider("Nonlinearity", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "Attack duration of the nonlinearity", "");
		ui_interface->declare(&fHslider4, "unit", "s");
		ui_interface->addHorizontalSlider("Nonlinearity_Attack", &fHslider4, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Physical_Parameters");
		ui_interface->declare(&fHslider13, "2", "");
		ui_interface->declare(&fHslider13, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Lip_Tension", &fHslider13, FAUSTFLOAT(0.78f), FAUSTFLOAT(0.01f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider12, "2", "");
		ui_interface->declare(&fHslider12, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Pressure", &fHslider12, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Slide_Length", &fHslider2, FAUSTFLOAT(0.041f), FAUSTFLOAT(0.01f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Reverb");
		ui_interface->addHorizontalSlider("reverbGain", &fHslider0, FAUSTFLOAT(0.137f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("roomSize", &fHslider16, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Spat");
		ui_interface->addHorizontalSlider("pan angle", &fHslider14, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("spatial width", &fHslider15, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fHslider1);
		float fSlow2 = float(fEntry0);
		float fSlow3 = std::max<float>(0.0f, (float(fHslider2) + 0.5f) * (fConst2 / fSlow2 + 3.0f));
		int iSlow4 = int(std::min<float>(4097.0f, fSlow3));
		int iSlow5 = std::min<int>(4097, std::max<int>(0, iSlow4 + 1)) + 1;
		float fSlow6 = std::floor(fSlow3);
		float fSlow7 = fSlow3 - fSlow6;
		int iSlow8 = std::min<int>(4097, std::max<int>(0, iSlow4)) + 1;
		float fSlow9 = fSlow6 + (1.0f - fSlow3);
		float fSlow10 = float(fEntry1);
		float fSlow11 = 3.1415927f * float(fSlow10 == 2.0f);
		float fSlow12 = 1.5707964f * float(fSlow10 == 1.0f);
		float fSlow13 = 3.1415927f * float(fSlow10 == 0.0f);
		float fSlow14 = float(fButton0);
		int iSlow15 = fSlow14 == 0.0f;
		float fSlow16 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider3));
		int iSlow17 = fSlow14 > 0.0f;
		float fSlow18 = float(iSlow17);
		float fSlow19 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider4));
		float fSlow20 = float(fSlow10 < 3.0f);
		float fSlow21 = float(fHslider5);
		float fSlow22 = float(fSlow10 != 4.0f);
		float fSlow23 = fSlow2 * float(fSlow10 == 4.0f);
		float fSlow24 = float(fSlow10 >= 3.0f);
		float fSlow25 = fConst3 * float(fHslider6);
		float fSlow26 = 1.0737418e+09f * (fSlow25 - std::rint(fSlow25));
		float fSlow27 = std::floor(fSlow26);
		int iSlow28 = int(16777216.0f * (fSlow26 - fSlow27));
		int iSlow29 = int(fSlow27);
		int iSlow30 = fSlow14 <= 0.0f;
		float fSlow31 = 1.0f - 1.0f / std::pow(1e+05f, 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider7)));
		float fSlow32 = fConst0 * float(fHslider8);
		float fSlow33 = std::max<float>(1.0f, fSlow32);
		float fSlow34 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider9));
		float fSlow35 = float(fHslider10);
		float fSlow36 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider11));
		float fSlow37 = float(fHslider12);
		float fSlow38 = fConst4 * fSlow2 * std::pow(4.0f, 2.0f * float(fHslider13) + -1.0f);
		float fSlow39 = 3.988f * Ffi_brass_faustpower2_f(std::cos(fSlow38)) + 9e-06f;
		float fSlow40 = 3.988f * Ffi_brass_faustpower2_f(std::sin(fSlow38)) + 9e-06f;
		int iSlow41 = fSlow40 > fSlow39;
		float fSlow42 = std::max<float>(((iSlow41) ? fSlow40 : fSlow39), 1.4210855e-14f);
		float fSlow43 = std::min<float>(3.4028235e+38f, 1.0f / fSlow42);
		float fSlow44 = std::max<float>(((iSlow41) ? fSlow39 : fSlow40), 1.4210855e-14f);
		float fSlow45 = std::sqrt(fSlow43 * fSlow44);
		float fSlow46 = fSlow43 * std::min<float>(3.4028235e+38f, 1.0f / fSlow45);
		float fSlow47 = fSlow46 * (2.0f - 0.011982f * fSlow43);
		float fSlow48 = std::min<float>(3.4028235e+38f, 1.0f / fSlow44) - fSlow43;
		float fSlow49 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fSlow47), std::fabs(fSlow48)));
		float fSlow50 = std::min<float>(3.4028235e+38f, 1.0f / fSlow49);
		float fSlow51 = fSlow45 * fSlow49;
		float fSlow52 = fSlow46 * (fSlow44 + 0.011982f);
		float fSlow53 = fSlow42 * fSlow45;
		float fSlow54 = float(1 - 2 * iSlow41);
		float fSlow55 = float(fHslider14);
		float fSlow56 = float(fEntry2);
		float fSlow57 = fSlow56 * (1.0f - fSlow55);
		float fSlow58 = 4.0f * fSlow57;
		float fSlow59 = 4.0f * fSlow56;
		int iSlow60 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst6 * (float(fHslider15) / fSlow2))));
		float fSlow61 = 0.3f * fSlow55;
		float fSlow62 = float(fHslider16);
		float fSlow63 = std::exp(-(fConst12 / fSlow62));
		float fSlow64 = std::exp(-(fConst13 / fSlow62)) / fSlow63 + -1.0f;
		float fSlow65 = Ffi_brass_faustpower2_f(fSlow63);
		float fSlow66 = 1.0f - fSlow65 * fConst14;
		float fSlow67 = 1.0f - fSlow65;
		float fSlow68 = 1.0f / fSlow67 * fSlow66 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_brass_faustpower2_f(fSlow67) * Ffi_brass_faustpower2_f(fSlow66) + -1.0f));
		float fSlow69 = 1.2f * fSlow57;
		float fSlow70 = std::exp(-(fConst20 / fSlow62));
		float fSlow71 = std::exp(-(fConst21 / fSlow62)) / fSlow70 + -1.0f;
		float fSlow72 = Ffi_brass_faustpower2_f(fSlow70);
		float fSlow73 = 1.0f - fSlow72 * fConst14;
		float fSlow74 = 1.0f - fSlow72;
		float fSlow75 = 1.0f / fSlow74 * fSlow73 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_brass_faustpower2_f(fSlow74) * Ffi_brass_faustpower2_f(fSlow73) + -1.0f));
		float fSlow76 = std::exp(-(fConst27 / fSlow62));
		float fSlow77 = std::exp(-(fConst28 / fSlow62)) / fSlow76 + -1.0f;
		float fSlow78 = Ffi_brass_faustpower2_f(fSlow76);
		float fSlow79 = 1.0f - fSlow78 * fConst14;
		float fSlow80 = 1.0f - fSlow78;
		float fSlow81 = 1.0f / fSlow80 * fSlow79 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_brass_faustpower2_f(fSlow80) * Ffi_brass_faustpower2_f(fSlow79) + -1.0f));
		float fSlow82 = std::exp(-(fConst34 / fSlow62));
		float fSlow83 = std::exp(-(fConst35 / fSlow62)) / fSlow82 + -1.0f;
		float fSlow84 = Ffi_brass_faustpower2_f(fSlow82);
		float fSlow85 = 1.0f - fSlow84 * fConst14;
		float fSlow86 = 1.0f - fSlow84;
		float fSlow87 = 1.0f / fSlow86 * fSlow85 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_brass_faustpower2_f(fSlow86) * Ffi_brass_faustpower2_f(fSlow85) + -1.0f));
		float fSlow88 = std::exp(-(fConst41 / fSlow62));
		float fSlow89 = std::exp(-(fConst42 / fSlow62)) / fSlow88 + -1.0f;
		float fSlow90 = Ffi_brass_faustpower2_f(fSlow88);
		float fSlow91 = 1.0f - fSlow90 * fConst14;
		float fSlow92 = 1.0f - fSlow90;
		float fSlow93 = 1.0f / fSlow92 * fSlow91 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_brass_faustpower2_f(fSlow92) * Ffi_brass_faustpower2_f(fSlow91) + -1.0f));
		float fSlow94 = std::exp(-(fConst48 / fSlow62));
		float fSlow95 = std::exp(-(fConst49 / fSlow62)) / fSlow94 + -1.0f;
		float fSlow96 = Ffi_brass_faustpower2_f(fSlow94);
		float fSlow97 = 1.0f - fSlow96 * fConst14;
		float fSlow98 = 1.0f - fSlow96;
		float fSlow99 = 1.0f / fSlow98 * fSlow97 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_brass_faustpower2_f(fSlow98) * Ffi_brass_faustpower2_f(fSlow97) + -1.0f));
		float fSlow100 = std::exp(-(fConst55 / fSlow62));
		float fSlow101 = std::exp(-(fConst56 / fSlow62)) / fSlow100 + -1.0f;
		float fSlow102 = Ffi_brass_faustpower2_f(fSlow100);
		float fSlow103 = 1.0f - fSlow102 * fConst14;
		float fSlow104 = 1.0f - fSlow102;
		float fSlow105 = 1.0f / fSlow104 * fSlow103 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_brass_faustpower2_f(fSlow104) * Ffi_brass_faustpower2_f(fSlow103) + -1.0f));
		float fSlow106 = std::exp(-(fConst62 / fSlow62));
		float fSlow107 = std::exp(-(fConst63 / fSlow62)) / fSlow106 + -1.0f;
		float fSlow108 = Ffi_brass_faustpower2_f(fSlow106);
		float fSlow109 = 1.0f - fSlow108 * fConst14;
		float fSlow110 = 1.0f - fSlow108;
		float fSlow111 = 1.0f / fSlow110 * fSlow109 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_brass_faustpower2_f(fSlow110) * Ffi_brass_faustpower2_f(fSlow109) + -1.0f));
		float fSlow112 = 0.525f / std::sqrt(2.0f * fSlow62);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iVec1[0] = 1;
			fRec0[0] = fConst1 * (fRec0[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0));
			float fTemp0 = 1.0f - fRec0[0] - fSlow0;
			fVec2[0] = fSlow1;
			fRec3[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec2[1] - fSlow1) + fRec3[1]);
			float fTemp1 = fSlow9 * fRec1[(IOTA0 - iSlow8) & 8191] + fSlow7 * fRec1[(IOTA0 - iSlow5) & 8191];
			fVec3[0] = fTemp1;
			fVec4[0] = fSlow14;
			iRec4[0] = iSlow15 * (iRec4[1] + 1);
			float fTemp2 = fSlow16 * float(iRec4[0]);
			fRec5[0] = fSlow18 + fRec5[1] * float(fVec4[1] >= fSlow14);
			float fTemp3 = std::max<float>(0.0f, std::min<float>(fSlow19 * fRec5[0], 1.0f) - fTemp2);
			float fTemp4 = fSlow1 + fRec3[0];
			float fTemp5 = fTemp4 * fTemp3 * (fSlow13 * fTemp1 + fSlow12 * (fTemp1 + fVec3[1]) + fSlow11 * Ffi_brass_faustpower2_f(fTemp1));
			float fTemp6 = std::cos(fTemp5);
			float fTemp7 = std::sin(fTemp5);
			float fTemp8 = fTemp1 * fTemp6 - fTemp7 * fRec6[1];
			float fTemp9 = fTemp6 * fTemp8 - fTemp7 * fRec7[1];
			float fTemp10 = fTemp6 * fTemp9 - fTemp7 * fRec8[1];
			float fTemp11 = fTemp6 * fTemp10 - fTemp7 * fRec9[1];
			float fTemp12 = fTemp6 * fTemp11 - fTemp7 * fRec10[1];
			fRec11[0] = fTemp6 * fTemp12 - fTemp7 * fRec11[1];
			fRec10[0] = fTemp7 * fTemp12 + fTemp6 * fRec11[1];
			fRec9[0] = fTemp7 * fTemp11 + fTemp6 * fRec10[1];
			fRec8[0] = fTemp7 * fTemp10 + fTemp6 * fRec9[1];
			fRec7[0] = fTemp7 * fTemp9 + fTemp6 * fRec8[1];
			fRec6[0] = fTemp7 * fTemp8 + fTemp6 * fRec7[1];
			int iTemp13 = 1 - iVec1[1];
			fVec6[0] = fSlow21;
			fRec15[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec6[1] - fSlow21) + fRec15[1]);
			float fTemp14 = fConst3 * (fSlow23 + fSlow22 * (fSlow21 + fRec15[0]));
			float fTemp15 = 1.0737418e+09f * (fTemp14 - std::rint(fTemp14));
			float fTemp16 = std::floor(fTemp15);
			int iTemp17 = iRec14[1] + int(16777216.0f * (fTemp15 - fTemp16));
			iRec13[0] = ((iTemp13) ? 0 : (iRec13[1] + int(fTemp16) + (iTemp17 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp13) ? 0 : iTemp17 & 16777215);
			float fTemp18 = 3.1415927f * fTemp4 * ftbl0Ffi_brassSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec13[0] >> 6)), 65535))] * fTemp3;
			float fTemp19 = std::cos(fTemp18);
			float fTemp20 = std::sin(fTemp18);
			float fTemp21 = fTemp1 * fTemp19 - fTemp20 * fRec16[1];
			float fTemp22 = fTemp19 * fTemp21 - fTemp20 * fRec17[1];
			float fTemp23 = fTemp19 * fTemp22 - fTemp20 * fRec18[1];
			float fTemp24 = fTemp19 * fTemp23 - fTemp20 * fRec19[1];
			float fTemp25 = fTemp19 * fTemp24 - fTemp20 * fRec20[1];
			fRec21[0] = fTemp19 * fTemp25 - fTemp20 * fRec21[1];
			fRec20[0] = fTemp20 * fTemp25 + fTemp19 * fRec21[1];
			fRec19[0] = fTemp20 * fTemp24 + fTemp19 * fRec20[1];
			fRec18[0] = fTemp20 * fTemp23 + fTemp19 * fRec19[1];
			fRec17[0] = fTemp20 * fTemp22 + fTemp19 * fRec18[1];
			fRec16[0] = fTemp20 * fTemp21 + fTemp19 * fRec17[1];
			float fTemp26 = fSlow24 * (fTemp1 * fTemp20 + fRec16[1] * fTemp19) + fSlow20 * (fTemp4 * (fTemp1 * fTemp7 + fRec6[1] * fTemp6) + fTemp1 * (1.0f - fRec3[0] - fSlow1));
			int iTemp27 = iSlow28 + iRec23[1];
			iRec22[0] = ((iTemp13) ? 0 : (iSlow29 + iRec22[1] + (iTemp27 >> 24)) & 1073741823);
			iRec23[0] = ((iTemp13) ? 0 : iTemp27 & 16777215);
			iRec24[0] = iSlow17 & (iRec24[1] | (fRec26[1] >= 1.0f));
			iRec25[0] = iSlow17 * (iRec25[1] + 1);
			int iTemp28 = iSlow30 & (fRec26[1] > 0.0f);
			float fTemp29 = float(iRec25[1]);
			fRec26[0] = (fSlow34 * float(((((iRec24[1] == 0) & iSlow17) & (fRec26[1] < 1.0f)) & (fTemp29 > fSlow32)) * (1 - (fTemp29 < fSlow33))) + fRec26[1] * (1.0f - fSlow31 * float(iTemp28))) * float((iTemp28 == 0) | (fRec26[1] >= 1e-06f));
			float fTemp30 = fSlow37 * std::max<float>(0.0f, std::min<float>(fSlow36 * fRec5[0], 1.0f) * (1.0f - fTemp2)) + fSlow35 * fRec26[0] * ftbl0Ffi_brassSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec22[0] >> 6)), 65535))];
			float fTemp31 = 0.3f * fTemp30 - 0.85f * fTemp26;
			iVec7[0] = iSlow41;
			int iTemp32 = iSlow41 != iVec7[1];
			fVec8[0] = fSlow50;
			float fTemp33 = ((iTemp32) ? -(fSlow51 * fRec27[1] * fVec8[1]) : fRec28[1]);
			float fTemp34 = ((iTemp32) ? -(fSlow51 * fVec8[1] * fRec28[1]) : fRec27[1]);
			float fTemp35 = fSlow53 * (0.03f * fTemp31 * fSlow49 - (fSlow52 * fTemp34 + fTemp33));
			fRec27[0] = fSlow54 * (fTemp34 + 0.5f * fTemp35);
			float fTemp36 = fTemp34 + 0.25f * fTemp35;
			float fTemp37 = fSlow45 * fTemp36;
			fRec28[0] = fSlow54 * (fTemp33 + 2.0f * fTemp37);
			float fRec29 = fSlow50 * (fSlow47 * fTemp36 + fSlow48 * (fTemp33 + fTemp37));
			float fTemp38 = Ffi_brass_faustpower2_f(fRec29 + 0.03f * fSlow43 * fTemp31);
			float fTemp39 = float(fTemp38 > 1.0f) + fTemp38 * float(fTemp38 <= 1.0f);
			float fTemp40 = 0.85f * fTemp26 * (1.0f - fTemp39);
			float fTemp41 = 0.3f * fTemp30 * fTemp39;
			fVec9[0] = fTemp41 + fTemp40;
			fRec2[0] = fTemp40 + fConst5 * fRec2[1] + fTemp41 - fVec9[1];
			fRec1[IOTA0 & 8191] = fRec2[0];
			float fTemp42 = fRec1[IOTA0 & 8191];
			fVec10[IOTA0 & 8191] = fSlow59 * fTemp42;
			float fTemp43 = fVec10[(IOTA0 - iSlow60) & 8191];
			float fTemp44 = fSlow0 + fRec0[0];
			float fTemp45 = fSlow61 * fTemp44 * fTemp43;
			float fTemp46 = fRec34[1] - fRec40[1];
			fRec40[0] = fRec40[1] + fConst9 * fTemp46;
			float fRec41 = fRec40[1] + fConst8 * fTemp46;
			float fTemp47 = fSlow63 * (fRec34[1] + fSlow64 * fRec41);
			fVec11[0] = fTemp47;
			fRec42[0] = fSlow68 * (fRec42[1] + std::min<float>(3.4028235e+38f, fVec11[1] - fTemp47));
			fVec12[IOTA0 & 65535] = 0.35355338f * (fRec42[0] + fTemp47) + 1e-20f;
			float fTemp48 = fVec12[(IOTA0 - iConst16) & 65535] + fTemp45 - 0.6f * fRec38[1];
			fVec13[IOTA0 & 8191] = fTemp48;
			fRec38[0] = fVec13[(IOTA0 - iConst17) & 8191];
			float fRec39 = 0.6f * fTemp48;
			float fTemp49 = fSlow69 * fTemp42 * fTemp44;
			float fTemp50 = fRec30[1] - fRec45[1];
			fRec45[0] = fRec45[1] + fConst9 * fTemp50;
			float fRec46 = fRec45[1] + fConst8 * fTemp50;
			float fTemp51 = fSlow70 * (fRec30[1] + fSlow71 * fRec46);
			fVec14[0] = fTemp51;
			fRec47[0] = fSlow75 * (fRec47[1] + std::min<float>(3.4028235e+38f, fVec14[1] - fTemp51));
			fVec15[IOTA0 & 32767] = 0.35355338f * (fRec47[0] + fTemp51) + 1e-20f;
			float fTemp52 = fVec15[(IOTA0 - iConst23) & 32767] + fTemp49 - 0.6f * fRec43[1];
			fVec16[IOTA0 & 4095] = fTemp52;
			fRec43[0] = fVec16[(IOTA0 - iConst24) & 4095];
			float fRec44 = 0.6f * fTemp52;
			float fTemp53 = fRec44 + fRec39;
			float fTemp54 = fRec32[1] - fRec50[1];
			fRec50[0] = fRec50[1] + fConst9 * fTemp54;
			float fRec51 = fRec50[1] + fConst8 * fTemp54;
			float fTemp55 = fSlow76 * (fRec32[1] + fSlow77 * fRec51);
			fVec17[0] = fTemp55;
			fRec52[0] = fSlow81 * (fRec52[1] + std::min<float>(3.4028235e+38f, fVec17[1] - fTemp55));
			fVec18[IOTA0 & 32767] = 0.35355338f * (fRec52[0] + fTemp55) + 1e-20f;
			float fTemp56 = fVec18[(IOTA0 - iConst30) & 32767] - (fTemp49 + 0.6f * fRec48[1]);
			fVec19[IOTA0 & 8191] = fTemp56;
			fRec48[0] = fVec19[(IOTA0 - iConst31) & 8191];
			float fRec49 = 0.6f * fTemp56;
			float fTemp57 = fRec36[1] - fRec55[1];
			fRec55[0] = fRec55[1] + fConst9 * fTemp57;
			float fRec56 = fRec55[1] + fConst8 * fTemp57;
			float fTemp58 = fSlow82 * (fRec36[1] + fSlow83 * fRec56);
			fVec20[0] = fTemp58;
			fRec57[0] = fSlow87 * (fRec57[1] + std::min<float>(3.4028235e+38f, fVec20[1] - fTemp58));
			fVec21[IOTA0 & 32767] = 0.35355338f * (fRec57[0] + fTemp58) + 1e-20f;
			float fTemp59 = fVec21[(IOTA0 - iConst37) & 32767] - (fTemp45 + 0.6f * fRec53[1]);
			fVec22[IOTA0 & 4095] = fTemp59;
			fRec53[0] = fVec22[(IOTA0 - iConst38) & 4095];
			float fRec54 = 0.6f * fTemp59;
			float fTemp60 = fRec54 + fRec49 + fTemp53;
			float fTemp61 = fRec31[1] - fRec60[1];
			fRec60[0] = fRec60[1] + fConst9 * fTemp61;
			float fRec61 = fRec60[1] + fConst8 * fTemp61;
			float fTemp62 = fSlow88 * (fRec31[1] + fSlow89 * fRec61);
			fVec23[0] = fTemp62;
			fRec62[0] = fSlow93 * (fRec62[1] + std::min<float>(3.4028235e+38f, fVec23[1] - fTemp62));
			fVec24[IOTA0 & 65535] = 0.35355338f * (fRec62[0] + fTemp62) + 1e-20f;
			float fTemp63 = fVec24[(IOTA0 - iConst44) & 65535] + fTemp49 + 0.6f * fRec58[1];
			fVec25[IOTA0 & 8191] = fTemp63;
			fRec58[0] = fVec25[(IOTA0 - iConst45) & 8191];
			float fRec59 = -(0.6f * fTemp63);
			float fTemp64 = fRec35[1] - fRec65[1];
			fRec65[0] = fRec65[1] + fConst9 * fTemp64;
			float fRec66 = fRec65[1] + fConst8 * fTemp64;
			float fTemp65 = fSlow94 * (fRec35[1] + fSlow95 * fRec66);
			fVec26[0] = fTemp65;
			fRec67[0] = fSlow99 * (fRec67[1] + std::min<float>(3.4028235e+38f, fVec26[1] - fTemp65));
			fVec27[IOTA0 & 65535] = 0.35355338f * (fRec67[0] + fTemp65) + 1e-20f;
			float fTemp66 = fVec27[(IOTA0 - iConst51) & 65535] + fTemp45 + 0.6f * fRec63[1];
			fVec28[IOTA0 & 8191] = fTemp66;
			fRec63[0] = fVec28[(IOTA0 - iConst52) & 8191];
			float fRec64 = -(0.6f * fTemp66);
			float fTemp67 = fRec33[1] - fRec70[1];
			fRec70[0] = fRec70[1] + fConst9 * fTemp67;
			float fRec71 = fRec70[1] + fConst8 * fTemp67;
			float fTemp68 = fSlow100 * (fRec33[1] + fSlow101 * fRec71);
			fVec29[0] = fTemp68;
			fRec72[0] = fSlow105 * (fRec72[1] + std::min<float>(3.4028235e+38f, fVec29[1] - fTemp68));
			fVec30[IOTA0 & 65535] = 0.35355338f * (fRec72[0] + fTemp68) + 1e-20f;
			float fTemp69 = 0.6f * fRec68[1] + fVec30[(IOTA0 - iConst58) & 65535];
			fVec31[IOTA0 & 8191] = fTemp69 - fTemp49;
			fRec68[0] = fVec31[(IOTA0 - iConst59) & 8191];
			float fRec69 = 0.6f * (fTemp49 - fTemp69);
			float fTemp70 = fRec37[1] - fRec75[1];
			fRec75[0] = fRec75[1] + fConst9 * fTemp70;
			float fRec76 = fRec75[1] + fConst8 * fTemp70;
			float fTemp71 = fSlow106 * (fRec37[1] + fSlow107 * fRec76);
			fVec32[0] = fTemp71;
			fRec77[0] = fSlow111 * (fRec77[1] + std::min<float>(3.4028235e+38f, fVec32[1] - fTemp71));
			fVec33[IOTA0 & 65535] = 0.35355338f * (fRec77[0] + fTemp71) + 1e-20f;
			float fTemp72 = 0.6f * fRec73[1] + fVec33[(IOTA0 - iConst65) & 65535];
			fVec34[IOTA0 & 4095] = fTemp72 - fTemp45;
			fRec73[0] = fVec34[(IOTA0 - iConst66) & 4095];
			float fRec74 = 0.6f * (fTemp45 - fTemp72);
			fRec30[0] = fRec73[1] + fRec68[1] + fRec63[1] + fRec58[1] + fRec53[1] + fRec48[1] + fRec38[1] + fRec43[1] + fRec74 + fRec69 + fRec64 + fRec59 + fTemp60;
			fRec31[0] = fRec53[1] + fRec48[1] + fRec38[1] + fRec43[1] + fTemp60 - (fRec73[1] + fRec68[1] + fRec63[1] + fRec58[1] + fRec74 + fRec69 + fRec59 + fRec64);
			float fTemp73 = fRec49 + fRec54;
			fRec32[0] = fRec63[1] + fRec58[1] + fRec38[1] + fRec43[1] + fRec64 + fRec59 + fTemp53 - (fRec73[1] + fRec68[1] + fRec53[1] + fRec48[1] + fRec74 + fRec69 + fTemp73);
			fRec33[0] = fRec73[1] + fRec68[1] + fRec38[1] + fRec43[1] + fRec74 + fRec69 + fTemp53 - (fRec63[1] + fRec58[1] + fRec53[1] + fRec48[1] + fRec64 + fRec59 + fTemp73);
			float fTemp74 = fRec39 + fRec54;
			float fTemp75 = fRec44 + fRec49;
			fRec34[0] = fRec68[1] + fRec58[1] + fRec48[1] + fRec43[1] + fRec69 + fRec59 + fTemp75 - (fRec73[1] + fRec63[1] + fRec53[1] + fRec38[1] + fRec74 + fRec64 + fTemp74);
			fRec35[0] = fRec73[1] + fRec63[1] + fRec48[1] + fRec43[1] + fRec74 + fRec64 + fTemp75 - (fRec68[1] + fRec58[1] + fRec53[1] + fRec38[1] + fRec69 + fRec59 + fTemp74);
			float fTemp76 = fRec39 + fRec49;
			float fTemp77 = fRec44 + fRec54;
			fRec36[0] = fRec73[1] + fRec58[1] + fRec53[1] + fRec43[1] + fRec74 + fRec59 + fTemp77 - (fRec68[1] + fRec63[1] + fRec48[1] + fRec38[1] + fRec69 + fRec64 + fTemp76);
			fRec37[0] = fRec68[1] + fRec63[1] + fRec53[1] + fRec43[1] + fRec69 + fRec64 + fTemp77 - (fRec73[1] + fRec58[1] + fRec48[1] + fRec38[1] + fRec74 + fRec59 + fTemp76);
			output0[i0] = FAUSTFLOAT(fSlow112 * (fRec31[0] + fRec32[0]) + fSlow58 * fTemp42 * fTemp0);
			output1[i0] = FAUSTFLOAT(fSlow112 * (fRec31[0] - fRec32[0]) + fSlow55 * fTemp43 * fTemp0);
			fVec0[1] = fVec0[0];
			iVec1[1] = iVec1[0];
			fRec0[1] = fRec0[0];
			fVec2[1] = fVec2[0];
			fRec3[1] = fRec3[0];
			IOTA0 = IOTA0 + 1;
			fVec3[1] = fVec3[0];
			fVec4[1] = fVec4[0];
			iRec4[1] = iRec4[0];
			fRec5[1] = fRec5[0];
			fRec11[1] = fRec11[0];
			fRec10[1] = fRec10[0];
			fRec9[1] = fRec9[0];
			fRec8[1] = fRec8[0];
			fRec7[1] = fRec7[0];
			fRec6[1] = fRec6[0];
			fVec6[1] = fVec6[0];
			fRec15[1] = fRec15[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			fRec21[1] = fRec21[0];
			fRec20[1] = fRec20[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			fRec17[1] = fRec17[0];
			fRec16[1] = fRec16[0];
			iRec22[1] = iRec22[0];
			iRec23[1] = iRec23[0];
			iRec24[1] = iRec24[0];
			iRec25[1] = iRec25[0];
			fRec26[1] = fRec26[0];
			iVec7[1] = iVec7[0];
			fVec8[1] = fVec8[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fVec9[1] = fVec9[0];
			fRec2[1] = fRec2[0];
			fRec40[1] = fRec40[0];
			fVec11[1] = fVec11[0];
			fRec42[1] = fRec42[0];
			fRec38[1] = fRec38[0];
			fRec45[1] = fRec45[0];
			fVec14[1] = fVec14[0];
			fRec47[1] = fRec47[0];
			fRec43[1] = fRec43[0];
			fRec50[1] = fRec50[0];
			fVec17[1] = fVec17[0];
			fRec52[1] = fRec52[0];
			fRec48[1] = fRec48[0];
			fRec55[1] = fRec55[0];
			fVec20[1] = fVec20[0];
			fRec57[1] = fRec57[0];
			fRec53[1] = fRec53[0];
			fRec60[1] = fRec60[0];
			fVec23[1] = fVec23[0];
			fRec62[1] = fRec62[0];
			fRec58[1] = fRec58[0];
			fRec65[1] = fRec65[0];
			fVec26[1] = fVec26[0];
			fRec67[1] = fRec67[0];
			fRec63[1] = fRec63[0];
			fRec70[1] = fRec70[0];
			fVec29[1] = fVec29[0];
			fRec72[1] = fRec72[0];
			fRec68[1] = fRec68[0];
			fRec75[1] = fRec75[0];
			fVec32[1] = fVec32[0];
			fRec77[1] = fRec77[0];
			fRec73[1] = fRec73[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
		}
	}
};
dsp* makeFfi_brass()    { return new Ffi_brass(); }

class Ffi_bottleSIG0 {
  private:
	int iVec5[2];
	int iRec9[2];
  public:
	int getNumInputsFfi_bottleSIG0() {
		return 0;
	}
	int getNumOutputsFfi_bottleSIG0() {
		return 1;
	}
	void instanceInitFfi_bottleSIG0(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec5[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec9[l9] = 0;
		}
	}
	void fillFfi_bottleSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec5[0] = 1;
			iRec9[0] = (iVec5[1] + iRec9[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec9[0]));
			iVec5[1] = iVec5[0];
			iRec9[1] = iRec9[0];
		}
	}
};
static Ffi_bottleSIG0* newFfi_bottleSIG0() { return (Ffi_bottleSIG0*)new Ffi_bottleSIG0(); }
static void deleteFfi_bottleSIG0(Ffi_bottleSIG0* dsp) { delete dsp; }
static float Ffi_bottle_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Ffi_bottleSIG0[65536];
class Ffi_bottle : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	int iVec1[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec0[2];
	FAUSTFLOAT fButton0;
	float fVec2[2];
	int iRec1[2];
	FAUSTFLOAT fHslider1;
	float fRec2[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fEntry1;
	float fConst2;
	int iVec3[2];
	float fVec4[2];
	FAUSTFLOAT fHslider3;
	float fConst3;
	int iRec10[2];
	int iRec11[2];
	int iRec12[2];
	int iRec13[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
	float fRec14[2];
	FAUSTFLOAT fHslider7;
	float fConst4;
	float fConst5;
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT fHslider9;
	float fVec6[2];
	float fRec15[2];
	FAUSTFLOAT fEntry2;
	FAUSTFLOAT fHslider10;
	float fRec21[2];
	float fRec20[2];
	float fRec19[2];
	float fRec18[2];
	float fRec17[2];
	float fRec16[2];
	FAUSTFLOAT fHslider11;
	float fVec7[2];
	float fRec24[2];
	int iRec22[2];
	int iRec23[2];
	float fRec30[2];
	float fRec29[2];
	float fRec28[2];
	float fRec27[2];
	float fRec26[2];
	float fRec25[2];
	int iRec31[2];
	FAUSTFLOAT fHslider12;
	float fRec6[2];
	float fRec7[2];
	float fRec4[3];
	float fRec5[2];
	float fConst6;
	float fRec3[2];
	FAUSTFLOAT fHslider13;
	int IOTA0;
	float fVec8[8192];
	FAUSTFLOAT fHslider14;
	float fConst7;
	float fConst9;
	float fConst10;
	float fRec42[2];
	FAUSTFLOAT fHslider15;
	float fConst13;
	float fConst14;
	float fVec9[2];
	float fConst15;
	float fRec44[2];
	float fVec10[65536];
	int iConst17;
	float fVec11[8192];
	int iConst18;
	float fRec40[2];
	float fRec47[2];
	float fConst21;
	float fConst22;
	float fVec12[2];
	float fRec49[2];
	float fVec13[32768];
	int iConst24;
	float fVec14[4096];
	int iConst25;
	float fRec45[2];
	float fRec52[2];
	float fConst28;
	float fConst29;
	float fVec15[2];
	float fRec54[2];
	float fVec16[32768];
	int iConst31;
	float fVec17[8192];
	int iConst32;
	float fRec50[2];
	float fRec57[2];
	float fConst35;
	float fConst36;
	float fVec18[2];
	float fRec59[2];
	float fVec19[32768];
	int iConst38;
	float fVec20[4096];
	int iConst39;
	float fRec55[2];
	float fRec62[2];
	float fConst42;
	float fConst43;
	float fVec21[2];
	float fRec64[2];
	float fVec22[65536];
	int iConst45;
	float fVec23[8192];
	int iConst46;
	float fRec60[2];
	float fRec67[2];
	float fConst49;
	float fConst50;
	float fVec24[2];
	float fRec69[2];
	float fVec25[65536];
	int iConst52;
	float fVec26[8192];
	int iConst53;
	float fRec65[2];
	float fRec72[2];
	float fConst56;
	float fConst57;
	float fVec27[2];
	float fRec74[2];
	float fVec28[65536];
	int iConst59;
	float fVec29[8192];
	int iConst60;
	float fRec70[2];
	float fRec77[2];
	float fConst63;
	float fConst64;
	float fVec30[2];
	float fRec79[2];
	float fVec31[65536];
	int iConst66;
	float fVec32[4096];
	int iConst67;
	float fRec75[2];
	float fRec32[2];
	float fRec33[2];
	float fRec34[2];
	float fRec35[2];
	float fRec36[2];
	float fRec37[2];
	float fRec38[2];
	float fRec39[2];
 public:
	Ffi_bottle() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffi_bottleSIG0* sig0 = newFfi_bottleSIG0();
		sig0->instanceInitFfi_bottleSIG0(sample_rate);
		sig0->fillFfi_bottleSIG0(65536, ftbl0Ffi_bottleSIG0);
		deleteFfi_bottleSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f - 44.1f / fConst0;
		fConst2 = 3.1415927f / fConst0;
		fConst3 = 1.0f / fConst0;
		fConst4 = 0.2f * fConst0;
		fConst5 = 0.02f * fConst0;
		fConst6 = std::pow(0.995f, 4.41e+04f / fConst0);
		fConst7 = 0.5f * fConst0;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst9 = fConst8 * std::min<float>(3.4028235e+38f, 1.0f / (fConst8 + 1.0f));
		fConst10 = 2.0f * fConst9;
		float fConst11 = std::floor(0.174713f * fConst0 + 0.5f);
		float fConst12 = fConst11 / fConst0;
		fConst13 = 3.4538777f * fConst12;
		fConst14 = 2.3025851f * fConst12;
		fConst15 = ((6e+03f > (0.49f * fConst0)) ? -1.0f : std::cos(37699.113f / fConst0));
		float fConst16 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst17 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst11 + (-1.0f - fConst16))));
		iConst18 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst16 + -1.0f)));
		float fConst19 = std::floor(0.153129f * fConst0 + 0.5f);
		float fConst20 = fConst19 / fConst0;
		fConst21 = 3.4538777f * fConst20;
		fConst22 = 2.3025851f * fConst20;
		float fConst23 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst24 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst19 + (-1.0f - fConst23))));
		iConst25 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst23 + -1.0f)));
		float fConst26 = std::floor(0.127837f * fConst0 + 0.5f);
		float fConst27 = fConst26 / fConst0;
		fConst28 = 3.4538777f * fConst27;
		fConst29 = 2.3025851f * fConst27;
		float fConst30 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst31 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst26 + (-1.0f - fConst30))));
		iConst32 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst30 + -1.0f)));
		float fConst33 = std::floor(0.125f * fConst0 + 0.5f);
		float fConst34 = fConst33 / fConst0;
		fConst35 = 3.4538777f * fConst34;
		fConst36 = 2.3025851f * fConst34;
		float fConst37 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst38 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst33 + (-1.0f - fConst37))));
		iConst39 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst37 + -1.0f)));
		float fConst40 = std::floor(0.210389f * fConst0 + 0.5f);
		float fConst41 = fConst40 / fConst0;
		fConst42 = 3.4538777f * fConst41;
		fConst43 = 2.3025851f * fConst41;
		float fConst44 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst45 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst40 + (-1.0f - fConst44))));
		iConst46 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst44 + -1.0f)));
		float fConst47 = std::floor(0.192303f * fConst0 + 0.5f);
		float fConst48 = fConst47 / fConst0;
		fConst49 = 3.4538777f * fConst48;
		fConst50 = 2.3025851f * fConst48;
		float fConst51 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst52 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst47 + (-1.0f - fConst51))));
		iConst53 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst51 + -1.0f)));
		float fConst54 = std::floor(0.256891f * fConst0 + 0.5f);
		float fConst55 = fConst54 / fConst0;
		fConst56 = 3.4538777f * fConst55;
		fConst57 = 2.3025851f * fConst55;
		float fConst58 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst59 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst54 + (-1.0f - fConst58))));
		iConst60 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst58 + -1.0f)));
		float fConst61 = std::floor(0.219991f * fConst0 + 0.5f);
		float fConst62 = fConst61 / fConst0;
		fConst63 = 3.4538777f * fConst62;
		fConst64 = 2.3025851f * fConst62;
		float fConst65 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst66 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst61 + (-1.0f - fConst65))));
		iConst67 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst65 + -1.0f)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.137f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.01f);
		fEntry0 = FAUSTFLOAT(1.0f);
		fEntry1 = FAUSTFLOAT(4.4e+02f);
		fHslider3 = FAUSTFLOAT(5.0f);
		fHslider4 = FAUSTFLOAT(0.01f);
		fHslider5 = FAUSTFLOAT(0.05f);
		fHslider6 = FAUSTFLOAT(0.5f);
		fHslider7 = FAUSTFLOAT(0.1f);
		fHslider8 = FAUSTFLOAT(1.0f);
		fHslider9 = FAUSTFLOAT(0.0f);
		fEntry2 = FAUSTFLOAT(0.0f);
		fHslider10 = FAUSTFLOAT(0.1f);
		fHslider11 = FAUSTFLOAT(2.2e+02f);
		fHslider12 = FAUSTFLOAT(0.5f);
		fHslider13 = FAUSTFLOAT(0.6f);
		fHslider14 = FAUSTFLOAT(0.5f);
		fHslider15 = FAUSTFLOAT(0.72f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec1[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iVec3[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec4[l7] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec10[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec11[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec12[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec13[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec14[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fVec6[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec15[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec21[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec20[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec19[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec18[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec17[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec16[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fVec7[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec24[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec22[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec23[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec30[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec29[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec28[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec27[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec26[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec25[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			iRec31[l33] = 0;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec6[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec7[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 3; l36 = l36 + 1) {
			fRec4[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec5[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec3[l38] = 0.0f;
		}
		IOTA0 = 0;
		for (int l39 = 0; l39 < 8192; l39 = l39 + 1) {
			fVec8[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec42[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fVec9[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec44[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 65536; l43 = l43 + 1) {
			fVec10[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 8192; l44 = l44 + 1) {
			fVec11[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec40[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec47[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fVec12[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec49[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 32768; l49 = l49 + 1) {
			fVec13[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 4096; l50 = l50 + 1) {
			fVec14[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec45[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec52[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fVec15[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec54[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 32768; l55 = l55 + 1) {
			fVec16[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 8192; l56 = l56 + 1) {
			fVec17[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec50[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec57[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fVec18[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec59[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 32768; l61 = l61 + 1) {
			fVec19[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 4096; l62 = l62 + 1) {
			fVec20[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec55[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec62[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fVec21[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec64[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 65536; l67 = l67 + 1) {
			fVec22[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 8192; l68 = l68 + 1) {
			fVec23[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec60[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec67[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fVec24[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec69[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 65536; l73 = l73 + 1) {
			fVec25[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 8192; l74 = l74 + 1) {
			fVec26[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec65[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec72[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fVec27[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec74[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 65536; l79 = l79 + 1) {
			fVec28[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 8192; l80 = l80 + 1) {
			fVec29[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec70[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec77[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fVec30[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec79[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 65536; l85 = l85 + 1) {
			fVec31[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 4096; l86 = l86 + 1) {
			fVec32[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec75[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec32[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec33[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec34[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec35[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec36[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec37[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec38[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fRec39[l95] = 0.0f;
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
	virtual Ffi_bottle* clone() {
		return new Ffi_bottle();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("blowBottle");
		ui_interface->openHorizontalBox("Basic_Parameters");
		ui_interface->declare(&fEntry1, "1", "");
		ui_interface->declare(&fEntry1, "tooltip", "Tone frequency");
		ui_interface->declare(&fEntry1, "unit", "Hz");
		ui_interface->addNumEntry("freq", &fEntry1, FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "tooltip", "Gain (value between 0 and 1)");
		ui_interface->addNumEntry("gain", &fEntry0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fButton0, "1", "");
		ui_interface->declare(&fButton0, "tooltip", "noteOn = 1, noteOff = 0");
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Envelopes_and_Vibrato");
		ui_interface->openVerticalBox("Envelope_Parameters");
		ui_interface->declare(&fHslider2, "5", "");
		ui_interface->declare(&fHslider2, "tooltip", "Envelope attack duration");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Envelope_Attack", &fHslider2, FAUSTFLOAT(0.01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider1, "5", "");
		ui_interface->declare(&fHslider1, "tooltip", "Envelope release duration");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Envelope_Release", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Vibrato_Parameters");
		ui_interface->declare(&fHslider6, "4", "");
		ui_interface->declare(&fHslider6, "tooltip", "Vibrato attack duration");
		ui_interface->declare(&fHslider6, "unit", "s");
		ui_interface->addHorizontalSlider("Vibrato_Attack", &fHslider6, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider5, "4", "");
		ui_interface->declare(&fHslider5, "tooltip", "Vibrato silence duration before attack");
		ui_interface->declare(&fHslider5, "unit", "s");
		ui_interface->addHorizontalSlider("Vibrato_Begin", &fHslider5, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Vibrato_Freq", &fHslider3, FAUSTFLOAT(5.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider7, "4", "");
		ui_interface->declare(&fHslider7, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Vibrato_Gain", &fHslider7, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->declare(&fHslider4, "tooltip", "Vibrato release duration");
		ui_interface->declare(&fHslider4, "unit", "s");
		ui_interface->addHorizontalSlider("Vibrato_Release", &fHslider4, FAUSTFLOAT(0.01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Physical_and_Nonlinearity");
		ui_interface->openVerticalBox("Nonlinear_Filter_Parameters");
		ui_interface->declare(&fHslider11, "3", "");
		ui_interface->declare(&fHslider11, "tooltip", "Frequency of the sine wave for the modulation of theta (works if Modulation Type=3)");
		ui_interface->declare(&fHslider11, "unit", "Hz");
		ui_interface->addHorizontalSlider("Modulation_Frequency", &fHslider11, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fEntry2, "3", "");
		ui_interface->declare(&fEntry2, "tooltip", "0=theta is modulated by the incoming signal; 1=theta is modulated by the averaged incoming signal; 2=theta is modulated by the squared incoming signal; 3=theta is modulated by a sine wave of frequency freqMod; 4=theta is modulated by a sine wave of frequency freq;");
		ui_interface->addNumEntry("Modulation_Type", &fEntry2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider9, "3", "");
		ui_interface->declare(&fHslider9, "tooltip", "Nonlinearity factor (value between 0 and 1)");
		ui_interface->addHorizontalSlider("Nonlinearity", &fHslider9, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider10, "3", "");
		ui_interface->declare(&fHslider10, "Attack duration of the nonlinearity", "");
		ui_interface->declare(&fHslider10, "unit", "s");
		ui_interface->addHorizontalSlider("Nonlinearity_Attack", &fHslider10, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Physical_Parameters");
		ui_interface->declare(&fHslider12, "2", "");
		ui_interface->declare(&fHslider12, "tooltip", "Breath noise gain (value between 0 and 1)");
		ui_interface->addHorizontalSlider("Noise_Gain", &fHslider12, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider8, "2", "");
		ui_interface->declare(&fHslider8, "tooltip", "Breath pressure (value bewteen 0 and 1)");
		ui_interface->addHorizontalSlider("Pressure", &fHslider8, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Reverb");
		ui_interface->addHorizontalSlider("reverbGain", &fHslider0, FAUSTFLOAT(0.137f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("roomSize", &fHslider15, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Spat");
		ui_interface->addHorizontalSlider("pan angle", &fHslider13, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("spatial width", &fHslider14, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fButton0);
		int iSlow2 = fSlow1 == 0.0f;
		float fSlow3 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider1));
		int iSlow4 = fSlow1 > 0.0f;
		float fSlow5 = float(iSlow4);
		float fSlow6 = float(fEntry0);
		float fSlow7 = 1.0f / std::max<float>(1.0f, fConst0 * fSlow6 * float(fHslider2));
		float fSlow8 = float(fEntry1);
		float fSlow9 = fConst2 * fSlow8;
		float fSlow10 = 3.996f * Ffi_bottle_faustpower2_f(std::cos(fSlow9)) + 1e-06f;
		float fSlow11 = 3.996f * Ffi_bottle_faustpower2_f(std::sin(fSlow9)) + 1e-06f;
		int iSlow12 = fSlow11 > fSlow10;
		float fSlow13 = std::max<float>(((iSlow12) ? fSlow10 : fSlow11), 1.4210855e-14f);
		float fSlow14 = std::max<float>(((iSlow12) ? fSlow11 : fSlow10), 1.4210855e-14f);
		float fSlow15 = std::min<float>(3.4028235e+38f, 1.0f / fSlow14);
		float fSlow16 = std::sqrt(fSlow15 * fSlow13);
		float fSlow17 = fSlow15 * std::min<float>(3.4028235e+38f, 1.0f / fSlow16);
		float fSlow18 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(0.003998f * fSlow17), 0.0f));
		float fSlow19 = std::min<float>(3.4028235e+38f, 1.0f / fSlow18);
		float fSlow20 = fSlow16 * fSlow18;
		float fSlow21 = fSlow17 * (fSlow13 + 0.003998f);
		float fSlow22 = fConst3 * float(fHslider3);
		float fSlow23 = 1.0737418e+09f * (fSlow22 - std::rint(fSlow22));
		float fSlow24 = std::floor(fSlow23);
		int iSlow25 = int(16777216.0f * (fSlow23 - fSlow24));
		int iSlow26 = int(fSlow24);
		int iSlow27 = fSlow1 <= 0.0f;
		float fSlow28 = 1.0f - 1.0f / std::pow(1e+05f, 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider4)));
		float fSlow29 = fConst0 * float(fHslider5);
		float fSlow30 = std::max<float>(1.0f, fSlow29);
		float fSlow31 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider6));
		float fSlow32 = float(fHslider7);
		float fSlow33 = 1.0f / std::max<float>(1.0f, fConst4 * fSlow6);
		float fSlow34 = 1.0f / std::max<float>(1.0f, fConst5 * fSlow6);
		float fSlow35 = float(fHslider8);
		float fSlow36 = float(fHslider9);
		float fSlow37 = float(fEntry2);
		float fSlow38 = 3.1415927f * float(fSlow37 == 2.0f);
		float fSlow39 = 1.5707964f * float(fSlow37 == 1.0f);
		float fSlow40 = 3.1415927f * float(fSlow37 == 0.0f);
		float fSlow41 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider10));
		float fSlow42 = float(fSlow37 < 3.0f);
		float fSlow43 = float(fHslider11);
		float fSlow44 = float(fSlow37 != 4.0f);
		float fSlow45 = fSlow8 * float(fSlow37 == 4.0f);
		float fSlow46 = float(fSlow37 >= 3.0f);
		float fSlow47 = 9.313226e-10f * float(fHslider12);
		float fSlow48 = fSlow14 * fSlow16;
		float fSlow49 = float(1 - 2 * iSlow12);
		float fSlow50 = fSlow17 * fSlow19;
		float fSlow51 = float(fHslider13);
		float fSlow52 = fSlow6 * (1.0f - fSlow51);
		float fSlow53 = 0.5f * fSlow52;
		float fSlow54 = 0.5f * fSlow6;
		int iSlow55 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst7 * (float(fHslider14) / fSlow8))));
		float fSlow56 = 0.3f * fSlow51;
		float fSlow57 = float(fHslider15);
		float fSlow58 = std::exp(-(fConst13 / fSlow57));
		float fSlow59 = std::exp(-(fConst14 / fSlow57)) / fSlow58 + -1.0f;
		float fSlow60 = Ffi_bottle_faustpower2_f(fSlow58);
		float fSlow61 = 1.0f - fSlow60 * fConst15;
		float fSlow62 = 1.0f - fSlow60;
		float fSlow63 = 1.0f / fSlow62 * fSlow61 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_bottle_faustpower2_f(fSlow62) * Ffi_bottle_faustpower2_f(fSlow61) + -1.0f));
		float fSlow64 = 0.15f * fSlow52;
		float fSlow65 = std::exp(-(fConst21 / fSlow57));
		float fSlow66 = std::exp(-(fConst22 / fSlow57)) / fSlow65 + -1.0f;
		float fSlow67 = Ffi_bottle_faustpower2_f(fSlow65);
		float fSlow68 = 1.0f - fSlow67 * fConst15;
		float fSlow69 = 1.0f - fSlow67;
		float fSlow70 = 1.0f / fSlow69 * fSlow68 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_bottle_faustpower2_f(fSlow69) * Ffi_bottle_faustpower2_f(fSlow68) + -1.0f));
		float fSlow71 = std::exp(-(fConst28 / fSlow57));
		float fSlow72 = std::exp(-(fConst29 / fSlow57)) / fSlow71 + -1.0f;
		float fSlow73 = Ffi_bottle_faustpower2_f(fSlow71);
		float fSlow74 = 1.0f - fSlow73 * fConst15;
		float fSlow75 = 1.0f - fSlow73;
		float fSlow76 = 1.0f / fSlow75 * fSlow74 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_bottle_faustpower2_f(fSlow75) * Ffi_bottle_faustpower2_f(fSlow74) + -1.0f));
		float fSlow77 = std::exp(-(fConst35 / fSlow57));
		float fSlow78 = std::exp(-(fConst36 / fSlow57)) / fSlow77 + -1.0f;
		float fSlow79 = Ffi_bottle_faustpower2_f(fSlow77);
		float fSlow80 = 1.0f - fSlow79 * fConst15;
		float fSlow81 = 1.0f - fSlow79;
		float fSlow82 = 1.0f / fSlow81 * fSlow80 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_bottle_faustpower2_f(fSlow81) * Ffi_bottle_faustpower2_f(fSlow80) + -1.0f));
		float fSlow83 = std::exp(-(fConst42 / fSlow57));
		float fSlow84 = std::exp(-(fConst43 / fSlow57)) / fSlow83 + -1.0f;
		float fSlow85 = Ffi_bottle_faustpower2_f(fSlow83);
		float fSlow86 = 1.0f - fSlow85 * fConst15;
		float fSlow87 = 1.0f - fSlow85;
		float fSlow88 = 1.0f / fSlow87 * fSlow86 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_bottle_faustpower2_f(fSlow87) * Ffi_bottle_faustpower2_f(fSlow86) + -1.0f));
		float fSlow89 = std::exp(-(fConst49 / fSlow57));
		float fSlow90 = std::exp(-(fConst50 / fSlow57)) / fSlow89 + -1.0f;
		float fSlow91 = Ffi_bottle_faustpower2_f(fSlow89);
		float fSlow92 = 1.0f - fSlow91 * fConst15;
		float fSlow93 = 1.0f - fSlow91;
		float fSlow94 = 1.0f / fSlow93 * fSlow92 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_bottle_faustpower2_f(fSlow93) * Ffi_bottle_faustpower2_f(fSlow92) + -1.0f));
		float fSlow95 = std::exp(-(fConst56 / fSlow57));
		float fSlow96 = std::exp(-(fConst57 / fSlow57)) / fSlow95 + -1.0f;
		float fSlow97 = Ffi_bottle_faustpower2_f(fSlow95);
		float fSlow98 = 1.0f - fSlow97 * fConst15;
		float fSlow99 = 1.0f - fSlow97;
		float fSlow100 = 1.0f / fSlow99 * fSlow98 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_bottle_faustpower2_f(fSlow99) * Ffi_bottle_faustpower2_f(fSlow98) + -1.0f));
		float fSlow101 = std::exp(-(fConst63 / fSlow57));
		float fSlow102 = std::exp(-(fConst64 / fSlow57)) / fSlow101 + -1.0f;
		float fSlow103 = Ffi_bottle_faustpower2_f(fSlow101);
		float fSlow104 = 1.0f - fSlow103 * fConst15;
		float fSlow105 = 1.0f - fSlow103;
		float fSlow106 = 1.0f / fSlow105 * fSlow104 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_bottle_faustpower2_f(fSlow105) * Ffi_bottle_faustpower2_f(fSlow104) + -1.0f));
		float fSlow107 = 0.525f / std::sqrt(2.0f * fSlow57);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iVec1[0] = 1;
			fRec0[0] = fConst1 * (fRec0[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0));
			float fTemp0 = 1.0f - fRec0[0] - fSlow0;
			fVec2[0] = fSlow1;
			iRec1[0] = iSlow2 * (iRec1[1] + 1);
			float fTemp1 = float(iRec1[0]);
			float fTemp2 = fSlow3 * fTemp1;
			fRec2[0] = fSlow5 + fRec2[1] * float(fVec2[1] >= fSlow1);
			float fTemp3 = std::max<float>(0.0f, std::min<float>(fSlow7 * fRec2[0], 1.0f) * (1.0f - fTemp2));
			iVec3[0] = iSlow12;
			int iTemp4 = iSlow12 != iVec3[1];
			fVec4[0] = fSlow19;
			float fTemp5 = ((iTemp4) ? -(fSlow20 * fRec6[1] * fVec4[1]) : fRec7[1]);
			float fTemp6 = ((iTemp4) ? -(fSlow20 * fVec4[1] * fRec7[1]) : fRec6[1]);
			int iTemp7 = 1 - iVec1[1];
			int iTemp8 = iSlow25 + iRec11[1];
			iRec10[0] = ((iTemp7) ? 0 : (iSlow26 + iRec10[1] + (iTemp8 >> 24)) & 1073741823);
			iRec11[0] = ((iTemp7) ? 0 : iTemp8 & 16777215);
			iRec12[0] = iSlow4 & (iRec12[1] | (fRec14[1] >= 1.0f));
			iRec13[0] = iSlow4 * (iRec13[1] + 1);
			int iTemp9 = iSlow27 & (fRec14[1] > 0.0f);
			float fTemp10 = float(iRec13[1]);
			fRec14[0] = (fSlow31 * float(((((iRec12[1] == 0) & iSlow4) & (fRec14[1] < 1.0f)) & (fTemp10 > fSlow29)) * (1 - (fTemp10 < fSlow30))) + fRec14[1] * (1.0f - fSlow28 * float(iTemp9))) * float((iTemp9 == 0) | (fRec14[1] >= 1e-06f));
			float fTemp11 = fSlow35 * std::max<float>(0.0f, std::min<float>(fSlow34 * fRec2[0], 1.0f) * (1.0f - fSlow33 * fTemp1)) + fSlow32 * fRec14[0] * Ffi_bottle_faustpower2_f(ftbl0Ffi_bottleSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec10[0] >> 6)), 65535))]);
			fVec6[0] = fSlow36;
			fRec15[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec6[1] - fSlow36) + fRec15[1]);
			float fTemp12 = std::max<float>(0.0f, std::min<float>(fSlow41 * fRec2[0], 1.0f) - fTemp2);
			float fTemp13 = fSlow36 + fRec15[0];
			float fTemp14 = fTemp13 * fTemp12 * (fSlow40 * fRec4[1] + fSlow39 * (fRec4[1] + fRec4[2]) + fSlow38 * Ffi_bottle_faustpower2_f(fRec4[1]));
			float fTemp15 = std::cos(fTemp14);
			float fTemp16 = std::sin(fTemp14);
			float fTemp17 = fRec4[1] * fTemp15 - fTemp16 * fRec16[1];
			float fTemp18 = fTemp15 * fTemp17 - fTemp16 * fRec17[1];
			float fTemp19 = fTemp15 * fTemp18 - fTemp16 * fRec18[1];
			float fTemp20 = fTemp15 * fTemp19 - fTemp16 * fRec19[1];
			float fTemp21 = fTemp15 * fTemp20 - fTemp16 * fRec20[1];
			fRec21[0] = fTemp15 * fTemp21 - fTemp16 * fRec21[1];
			fRec20[0] = fTemp16 * fTemp21 + fTemp15 * fRec21[1];
			fRec19[0] = fTemp16 * fTemp20 + fTemp15 * fRec20[1];
			fRec18[0] = fTemp16 * fTemp19 + fTemp15 * fRec19[1];
			fRec17[0] = fTemp16 * fTemp18 + fTemp15 * fRec18[1];
			fRec16[0] = fTemp16 * fTemp17 + fTemp15 * fRec17[1];
			fVec7[0] = fSlow43;
			fRec24[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec7[1] - fSlow43) + fRec24[1]);
			float fTemp22 = fConst3 * (fSlow45 + fSlow44 * (fSlow43 + fRec24[0]));
			float fTemp23 = 1.0737418e+09f * (fTemp22 - std::rint(fTemp22));
			float fTemp24 = std::floor(fTemp23);
			int iTemp25 = iRec23[1] + int(16777216.0f * (fTemp23 - fTemp24));
			iRec22[0] = ((iTemp7) ? 0 : (iRec22[1] + int(fTemp24) + (iTemp25 >> 24)) & 1073741823);
			iRec23[0] = ((iTemp7) ? 0 : iTemp25 & 16777215);
			float fTemp26 = 3.1415927f * fTemp13 * ftbl0Ffi_bottleSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec22[0] >> 6)), 65535))] * fTemp12;
			float fTemp27 = std::cos(fTemp26);
			float fTemp28 = std::sin(fTemp26);
			float fTemp29 = fRec4[1] * fTemp27 - fTemp28 * fRec25[1];
			float fTemp30 = fTemp27 * fTemp29 - fTemp28 * fRec26[1];
			float fTemp31 = fTemp27 * fTemp30 - fTemp28 * fRec27[1];
			float fTemp32 = fTemp27 * fTemp31 - fTemp28 * fRec28[1];
			float fTemp33 = fTemp27 * fTemp32 - fTemp28 * fRec29[1];
			fRec30[0] = fTemp27 * fTemp33 - fTemp28 * fRec30[1];
			fRec29[0] = fTemp28 * fTemp33 + fTemp27 * fRec30[1];
			fRec28[0] = fTemp28 * fTemp32 + fTemp27 * fRec29[1];
			fRec27[0] = fTemp28 * fTemp31 + fTemp27 * fRec28[1];
			fRec26[0] = fTemp28 * fTemp30 + fTemp27 * fRec27[1];
			fRec25[0] = fTemp28 * fTemp29 + fTemp27 * fRec26[1];
			float fTemp34 = fSlow46 * (fRec4[1] * fTemp28 + fRec25[1] * fTemp27) + fSlow42 * (fTemp13 * (fRec4[1] * fTemp16 + fRec16[1] * fTemp15) + fRec4[1] * (1.0f - fRec15[0] - fSlow36));
			float fTemp35 = fTemp34 - fTemp11;
			float fTemp36 = fTemp35 * (Ffi_bottle_faustpower2_f(fTemp35) + -1.0f);
			float fTemp37 = float(fTemp36 > 1.0f) + fTemp36 * float(fTemp36 <= 1.0f);
			iRec31[0] = 1103515245 * iRec31[1] + 12345;
			float fTemp38 = fSlow48 * ((fTemp11 + fSlow47 * float(iRec31[0]) * fTemp11 * (fTemp34 + (1.0f - fTemp11)) - fTemp35 * (float(-(fTemp37 < -1.0f)) + fTemp37 * float(fTemp37 >= -1.0f))) * fSlow18 - (fSlow21 * fTemp6 + fTemp5));
			fRec6[0] = fSlow49 * (fTemp6 + 0.5f * fTemp38);
			float fTemp39 = fTemp6 + 0.25f * fTemp38;
			fRec7[0] = fSlow49 * (fTemp5 + 2.0f * fSlow16 * fTemp39);
			float fRec8 = 0.003998f * fSlow50 * fTemp39;
			fRec4[0] = fRec8;
			fRec5[0] = fTemp35;
			fRec3[0] = fRec5[0] + fConst6 * fRec3[1] - fRec5[1];
			float fTemp40 = fRec3[0] * fTemp3;
			fVec8[IOTA0 & 8191] = fSlow54 * fTemp40;
			float fTemp41 = fVec8[(IOTA0 - iSlow55) & 8191];
			float fTemp42 = fSlow0 + fRec0[0];
			float fTemp43 = fSlow56 * fTemp42 * fTemp41;
			float fTemp44 = fRec36[1] - fRec42[1];
			fRec42[0] = fRec42[1] + fConst10 * fTemp44;
			float fRec43 = fRec42[1] + fConst9 * fTemp44;
			float fTemp45 = fSlow58 * (fRec36[1] + fSlow59 * fRec43);
			fVec9[0] = fTemp45;
			fRec44[0] = fSlow63 * (fRec44[1] + std::min<float>(3.4028235e+38f, fVec9[1] - fTemp45));
			fVec10[IOTA0 & 65535] = 0.35355338f * (fRec44[0] + fTemp45) + 1e-20f;
			float fTemp46 = fVec10[(IOTA0 - iConst17) & 65535] + fTemp43 - 0.6f * fRec40[1];
			fVec11[IOTA0 & 8191] = fTemp46;
			fRec40[0] = fVec11[(IOTA0 - iConst18) & 8191];
			float fRec41 = 0.6f * fTemp46;
			float fTemp47 = fSlow64 * fRec3[0] * fTemp42 * fTemp3;
			float fTemp48 = fRec32[1] - fRec47[1];
			fRec47[0] = fRec47[1] + fConst10 * fTemp48;
			float fRec48 = fRec47[1] + fConst9 * fTemp48;
			float fTemp49 = fSlow65 * (fRec32[1] + fSlow66 * fRec48);
			fVec12[0] = fTemp49;
			fRec49[0] = fSlow70 * (fRec49[1] + std::min<float>(3.4028235e+38f, fVec12[1] - fTemp49));
			fVec13[IOTA0 & 32767] = 0.35355338f * (fRec49[0] + fTemp49) + 1e-20f;
			float fTemp50 = fVec13[(IOTA0 - iConst24) & 32767] + fTemp47 - 0.6f * fRec45[1];
			fVec14[IOTA0 & 4095] = fTemp50;
			fRec45[0] = fVec14[(IOTA0 - iConst25) & 4095];
			float fRec46 = 0.6f * fTemp50;
			float fTemp51 = fRec46 + fRec41;
			float fTemp52 = fRec34[1] - fRec52[1];
			fRec52[0] = fRec52[1] + fConst10 * fTemp52;
			float fRec53 = fRec52[1] + fConst9 * fTemp52;
			float fTemp53 = fSlow71 * (fRec34[1] + fSlow72 * fRec53);
			fVec15[0] = fTemp53;
			fRec54[0] = fSlow76 * (fRec54[1] + std::min<float>(3.4028235e+38f, fVec15[1] - fTemp53));
			fVec16[IOTA0 & 32767] = 0.35355338f * (fRec54[0] + fTemp53) + 1e-20f;
			float fTemp54 = fVec16[(IOTA0 - iConst31) & 32767] - (fTemp47 + 0.6f * fRec50[1]);
			fVec17[IOTA0 & 8191] = fTemp54;
			fRec50[0] = fVec17[(IOTA0 - iConst32) & 8191];
			float fRec51 = 0.6f * fTemp54;
			float fTemp55 = fRec38[1] - fRec57[1];
			fRec57[0] = fRec57[1] + fConst10 * fTemp55;
			float fRec58 = fRec57[1] + fConst9 * fTemp55;
			float fTemp56 = fSlow77 * (fRec38[1] + fSlow78 * fRec58);
			fVec18[0] = fTemp56;
			fRec59[0] = fSlow82 * (fRec59[1] + std::min<float>(3.4028235e+38f, fVec18[1] - fTemp56));
			fVec19[IOTA0 & 32767] = 0.35355338f * (fRec59[0] + fTemp56) + 1e-20f;
			float fTemp57 = fVec19[(IOTA0 - iConst38) & 32767] - (fTemp43 + 0.6f * fRec55[1]);
			fVec20[IOTA0 & 4095] = fTemp57;
			fRec55[0] = fVec20[(IOTA0 - iConst39) & 4095];
			float fRec56 = 0.6f * fTemp57;
			float fTemp58 = fRec56 + fRec51 + fTemp51;
			float fTemp59 = fRec33[1] - fRec62[1];
			fRec62[0] = fRec62[1] + fConst10 * fTemp59;
			float fRec63 = fRec62[1] + fConst9 * fTemp59;
			float fTemp60 = fSlow83 * (fRec33[1] + fSlow84 * fRec63);
			fVec21[0] = fTemp60;
			fRec64[0] = fSlow88 * (fRec64[1] + std::min<float>(3.4028235e+38f, fVec21[1] - fTemp60));
			fVec22[IOTA0 & 65535] = 0.35355338f * (fRec64[0] + fTemp60) + 1e-20f;
			float fTemp61 = fVec22[(IOTA0 - iConst45) & 65535] + fTemp47 + 0.6f * fRec60[1];
			fVec23[IOTA0 & 8191] = fTemp61;
			fRec60[0] = fVec23[(IOTA0 - iConst46) & 8191];
			float fRec61 = -(0.6f * fTemp61);
			float fTemp62 = fRec37[1] - fRec67[1];
			fRec67[0] = fRec67[1] + fConst10 * fTemp62;
			float fRec68 = fRec67[1] + fConst9 * fTemp62;
			float fTemp63 = fSlow89 * (fRec37[1] + fSlow90 * fRec68);
			fVec24[0] = fTemp63;
			fRec69[0] = fSlow94 * (fRec69[1] + std::min<float>(3.4028235e+38f, fVec24[1] - fTemp63));
			fVec25[IOTA0 & 65535] = 0.35355338f * (fRec69[0] + fTemp63) + 1e-20f;
			float fTemp64 = fVec25[(IOTA0 - iConst52) & 65535] + fTemp43 + 0.6f * fRec65[1];
			fVec26[IOTA0 & 8191] = fTemp64;
			fRec65[0] = fVec26[(IOTA0 - iConst53) & 8191];
			float fRec66 = -(0.6f * fTemp64);
			float fTemp65 = fRec35[1] - fRec72[1];
			fRec72[0] = fRec72[1] + fConst10 * fTemp65;
			float fRec73 = fRec72[1] + fConst9 * fTemp65;
			float fTemp66 = fSlow95 * (fRec35[1] + fSlow96 * fRec73);
			fVec27[0] = fTemp66;
			fRec74[0] = fSlow100 * (fRec74[1] + std::min<float>(3.4028235e+38f, fVec27[1] - fTemp66));
			fVec28[IOTA0 & 65535] = 0.35355338f * (fRec74[0] + fTemp66) + 1e-20f;
			float fTemp67 = 0.6f * fRec70[1] + fVec28[(IOTA0 - iConst59) & 65535];
			fVec29[IOTA0 & 8191] = fTemp67 - fTemp47;
			fRec70[0] = fVec29[(IOTA0 - iConst60) & 8191];
			float fRec71 = 0.6f * (fTemp47 - fTemp67);
			float fTemp68 = fRec39[1] - fRec77[1];
			fRec77[0] = fRec77[1] + fConst10 * fTemp68;
			float fRec78 = fRec77[1] + fConst9 * fTemp68;
			float fTemp69 = fSlow101 * (fRec39[1] + fSlow102 * fRec78);
			fVec30[0] = fTemp69;
			fRec79[0] = fSlow106 * (fRec79[1] + std::min<float>(3.4028235e+38f, fVec30[1] - fTemp69));
			fVec31[IOTA0 & 65535] = 0.35355338f * (fRec79[0] + fTemp69) + 1e-20f;
			float fTemp70 = 0.6f * fRec75[1] + fVec31[(IOTA0 - iConst66) & 65535];
			fVec32[IOTA0 & 4095] = fTemp70 - fTemp43;
			fRec75[0] = fVec32[(IOTA0 - iConst67) & 4095];
			float fRec76 = 0.6f * (fTemp43 - fTemp70);
			fRec32[0] = fRec75[1] + fRec70[1] + fRec65[1] + fRec60[1] + fRec55[1] + fRec50[1] + fRec40[1] + fRec45[1] + fRec76 + fRec71 + fRec66 + fRec61 + fTemp58;
			fRec33[0] = fRec55[1] + fRec50[1] + fRec40[1] + fRec45[1] + fTemp58 - (fRec75[1] + fRec70[1] + fRec65[1] + fRec60[1] + fRec76 + fRec71 + fRec61 + fRec66);
			float fTemp71 = fRec51 + fRec56;
			fRec34[0] = fRec65[1] + fRec60[1] + fRec40[1] + fRec45[1] + fRec66 + fRec61 + fTemp51 - (fRec75[1] + fRec70[1] + fRec55[1] + fRec50[1] + fRec76 + fRec71 + fTemp71);
			fRec35[0] = fRec75[1] + fRec70[1] + fRec40[1] + fRec45[1] + fRec76 + fRec71 + fTemp51 - (fRec65[1] + fRec60[1] + fRec55[1] + fRec50[1] + fRec66 + fRec61 + fTemp71);
			float fTemp72 = fRec41 + fRec56;
			float fTemp73 = fRec46 + fRec51;
			fRec36[0] = fRec70[1] + fRec60[1] + fRec50[1] + fRec45[1] + fRec71 + fRec61 + fTemp73 - (fRec75[1] + fRec65[1] + fRec55[1] + fRec40[1] + fRec76 + fRec66 + fTemp72);
			fRec37[0] = fRec75[1] + fRec65[1] + fRec50[1] + fRec45[1] + fRec76 + fRec66 + fTemp73 - (fRec70[1] + fRec60[1] + fRec55[1] + fRec40[1] + fRec71 + fRec61 + fTemp72);
			float fTemp74 = fRec41 + fRec51;
			float fTemp75 = fRec46 + fRec56;
			fRec38[0] = fRec75[1] + fRec60[1] + fRec55[1] + fRec45[1] + fRec76 + fRec61 + fTemp75 - (fRec70[1] + fRec65[1] + fRec50[1] + fRec40[1] + fRec71 + fRec66 + fTemp74);
			fRec39[0] = fRec70[1] + fRec65[1] + fRec55[1] + fRec45[1] + fRec71 + fRec66 + fTemp75 - (fRec75[1] + fRec60[1] + fRec50[1] + fRec40[1] + fRec76 + fRec61 + fTemp74);
			output0[i0] = FAUSTFLOAT(fSlow107 * (fRec33[0] + fRec34[0]) + fSlow53 * fTemp40 * fTemp0);
			output1[i0] = FAUSTFLOAT(fSlow107 * (fRec33[0] - fRec34[0]) + fSlow51 * fTemp41 * fTemp0);
			fVec0[1] = fVec0[0];
			iVec1[1] = iVec1[0];
			fRec0[1] = fRec0[0];
			fVec2[1] = fVec2[0];
			iRec1[1] = iRec1[0];
			fRec2[1] = fRec2[0];
			iVec3[1] = iVec3[0];
			fVec4[1] = fVec4[0];
			iRec10[1] = iRec10[0];
			iRec11[1] = iRec11[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
			fRec14[1] = fRec14[0];
			fVec6[1] = fVec6[0];
			fRec15[1] = fRec15[0];
			fRec21[1] = fRec21[0];
			fRec20[1] = fRec20[0];
			fRec19[1] = fRec19[0];
			fRec18[1] = fRec18[0];
			fRec17[1] = fRec17[0];
			fRec16[1] = fRec16[0];
			fVec7[1] = fVec7[0];
			fRec24[1] = fRec24[0];
			iRec22[1] = iRec22[0];
			iRec23[1] = iRec23[0];
			fRec30[1] = fRec30[0];
			fRec29[1] = fRec29[0];
			fRec28[1] = fRec28[0];
			fRec27[1] = fRec27[0];
			fRec26[1] = fRec26[0];
			fRec25[1] = fRec25[0];
			iRec31[1] = iRec31[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec4[2] = fRec4[1];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec3[1] = fRec3[0];
			IOTA0 = IOTA0 + 1;
			fRec42[1] = fRec42[0];
			fVec9[1] = fVec9[0];
			fRec44[1] = fRec44[0];
			fRec40[1] = fRec40[0];
			fRec47[1] = fRec47[0];
			fVec12[1] = fVec12[0];
			fRec49[1] = fRec49[0];
			fRec45[1] = fRec45[0];
			fRec52[1] = fRec52[0];
			fVec15[1] = fVec15[0];
			fRec54[1] = fRec54[0];
			fRec50[1] = fRec50[0];
			fRec57[1] = fRec57[0];
			fVec18[1] = fVec18[0];
			fRec59[1] = fRec59[0];
			fRec55[1] = fRec55[0];
			fRec62[1] = fRec62[0];
			fVec21[1] = fVec21[0];
			fRec64[1] = fRec64[0];
			fRec60[1] = fRec60[0];
			fRec67[1] = fRec67[0];
			fVec24[1] = fVec24[0];
			fRec69[1] = fRec69[0];
			fRec65[1] = fRec65[0];
			fRec72[1] = fRec72[0];
			fVec27[1] = fVec27[0];
			fRec74[1] = fRec74[0];
			fRec70[1] = fRec70[0];
			fRec77[1] = fRec77[0];
			fVec30[1] = fVec30[0];
			fRec79[1] = fRec79[0];
			fRec75[1] = fRec75[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec39[1] = fRec39[0];
		}
	}
};
dsp* makeFfi_bottle()    { return new Ffi_bottle(); }

class Ffi_glassSIG0 {
  private:
	int iVec21[2];
	int iRec39[2];
  public:
	int getNumInputsFfi_glassSIG0() {
		return 0;
	}
	int getNumOutputsFfi_glassSIG0() {
		return 1;
	}
	void instanceInitFfi_glassSIG0(int sample_rate) {
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			iVec21[l53] = 0;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			iRec39[l54] = 0;
		}
	}
	void fillFfi_glassSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec21[0] = 1;
			iRec39[0] = (iVec21[1] + iRec39[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec39[0]));
			iVec21[1] = iVec21[0];
			iRec39[1] = iRec39[0];
		}
	}
};
static Ffi_glassSIG0* newFfi_glassSIG0() { return (Ffi_glassSIG0*)new Ffi_glassSIG0(); }
static void deleteFfi_glassSIG0(Ffi_glassSIG0* dsp) { delete dsp; }
static float Ffi_glass_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Ffi_glassSIG0[65536];
class Ffi_glass : public dsp {
 private:
	FAUSTFLOAT fEntry0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst3;
	float fConst4;
	int iVec0[2];
	int iVec1[2];
	float fConst5;
	float fVec2[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fButton0;
	float fVec3[2];
	int iRec10[2];
	float fConst6;
	float fRec11[2];
	float fConst7;
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fEntry2;
	int IOTA0;
	float fVec4[8192];
	float fRec7[2];
	float fRec8[2];
	float fRec6[2];
	float fRec0[2];
	float fConst8;
	int iVec5[2];
	float fVec6[2];
	float fVec7[8192];
	float fConst9;
	float fRec13[2];
	float fRec14[2];
	float fRec12[2];
	float fRec1[2];
	float fConst10;
	int iVec8[2];
	float fVec9[2];
	float fVec10[4096];
	float fConst11;
	float fRec17[2];
	float fRec18[2];
	float fRec16[2];
	float fRec2[2];
	float fConst12;
	int iVec11[2];
	float fVec12[2];
	float fVec13[2048];
	float fConst13;
	float fRec21[2];
	float fRec22[2];
	float fRec20[2];
	float fRec3[2];
	float fConst14;
	int iVec14[2];
	float fVec15[2];
	float fVec16[1024];
	float fConst15;
	float fRec25[2];
	float fRec26[2];
	float fRec24[2];
	float fRec4[2];
	float fConst16;
	int iVec17[2];
	float fVec18[2];
	float fRec29[2];
	float fRec30[2];
	float fRec5[2];
	float fVec19[2];
	FAUSTFLOAT fEntry3;
	FAUSTFLOAT fHslider3;
	float fVec20[2];
	float fConst17;
	float fRec32[2];
	float fRec38[2];
	float fRec37[2];
	float fRec36[2];
	float fRec35[2];
	float fRec34[2];
	float fRec33[2];
	FAUSTFLOAT fHslider4;
	float fVec22[2];
	float fRec42[2];
	float fConst18;
	int iRec40[2];
	int iRec41[2];
	float fRec48[2];
	float fRec47[2];
	float fRec46[2];
	float fRec45[2];
	float fRec44[2];
	float fRec43[2];
	float fVec23[8192];
	FAUSTFLOAT fHslider5;
	float fVec24[2];
	float fRec49[2];
	FAUSTFLOAT fHslider6;
	float fVec25[8192];
	FAUSTFLOAT fHslider7;
	float fConst19;
	float fConst21;
	float fConst22;
	float fRec60[2];
	FAUSTFLOAT fHslider8;
	float fConst25;
	float fConst26;
	float fVec26[2];
	float fConst27;
	float fRec62[2];
	float fVec27[65536];
	int iConst29;
	float fVec28[8192];
	int iConst30;
	float fRec58[2];
	float fRec65[2];
	float fConst33;
	float fConst34;
	float fVec29[2];
	float fRec67[2];
	float fVec30[32768];
	int iConst36;
	float fVec31[4096];
	int iConst37;
	float fRec63[2];
	float fRec70[2];
	float fConst40;
	float fConst41;
	float fVec32[2];
	float fRec72[2];
	float fVec33[32768];
	int iConst43;
	float fVec34[8192];
	int iConst44;
	float fRec68[2];
	float fRec75[2];
	float fConst47;
	float fConst48;
	float fVec35[2];
	float fRec77[2];
	float fVec36[32768];
	int iConst50;
	float fVec37[4096];
	int iConst51;
	float fRec73[2];
	float fRec80[2];
	float fConst54;
	float fConst55;
	float fVec38[2];
	float fRec82[2];
	float fVec39[65536];
	int iConst57;
	float fVec40[8192];
	int iConst58;
	float fRec78[2];
	float fRec85[2];
	float fConst61;
	float fConst62;
	float fVec41[2];
	float fRec87[2];
	float fVec42[65536];
	int iConst64;
	float fVec43[8192];
	int iConst65;
	float fRec83[2];
	float fRec90[2];
	float fConst68;
	float fConst69;
	float fVec44[2];
	float fRec92[2];
	float fVec45[65536];
	int iConst71;
	float fVec46[8192];
	int iConst72;
	float fRec88[2];
	float fRec95[2];
	float fConst75;
	float fConst76;
	float fVec47[2];
	float fRec97[2];
	float fVec48[65536];
	int iConst78;
	float fVec49[4096];
	int iConst79;
	float fRec93[2];
	float fRec50[2];
	float fRec51[2];
	float fRec52[2];
	float fRec53[2];
	float fRec54[2];
	float fRec55[2];
	float fRec56[2];
	float fRec57[2];
 public:
	Ffi_glass() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffi_glassSIG0* sig0 = newFfi_glassSIG0();
		sig0->instanceInitFfi_glassSIG0(sample_rate);
		sig0->fillFfi_glassSIG0(65536, ftbl0Ffi_glassSIG0);
		deleteFfi_glassSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 3.1415927f / fConst0;
		float fConst2 = 100.53097f / fConst0;
		fConst3 = 4.0f * (1.0f - fConst2);
		fConst4 = 10106.475f / Ffi_glass_faustpower2_f(fConst0);
		fConst5 = 201.06194f * ((2.0f - fConst2) / fConst0);
		fConst6 = 1.0f / std::max<float>(1.0f, 0.01f * fConst0);
		fConst7 = 1.0f / std::max<float>(1.0f, 0.02f * fConst0);
		fConst8 = 7.288495f / fConst0;
		fConst9 = 0.43103448f * fConst0;
		fConst10 = 13.3517685f / fConst0;
		fConst11 = 0.23529412f * fConst0;
		fConst12 = 20.82876f / fConst0;
		fConst13 = 0.15082957f * fConst0;
		fConst14 = 29.46814f / fConst0;
		fConst15 = 0.10660981f * fConst0;
		fConst16 = 28.274334f / fConst0;
		fConst17 = 1.0f - 44.1f / fConst0;
		fConst18 = 1.0f / fConst0;
		fConst19 = 0.5f * fConst0;
		float fConst20 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst21 = fConst20 * std::min<float>(3.4028235e+38f, 1.0f / (fConst20 + 1.0f));
		fConst22 = 2.0f * fConst21;
		float fConst23 = std::floor(0.174713f * fConst0 + 0.5f);
		float fConst24 = fConst23 / fConst0;
		fConst25 = 3.4538777f * fConst24;
		fConst26 = 2.3025851f * fConst24;
		fConst27 = ((6e+03f > (0.49f * fConst0)) ? -1.0f : std::cos(37699.113f / fConst0));
		float fConst28 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst29 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst23 + (-1.0f - fConst28))));
		iConst30 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst28 + -1.0f)));
		float fConst31 = std::floor(0.153129f * fConst0 + 0.5f);
		float fConst32 = fConst31 / fConst0;
		fConst33 = 3.4538777f * fConst32;
		fConst34 = 2.3025851f * fConst32;
		float fConst35 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst36 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst31 + (-1.0f - fConst35))));
		iConst37 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst35 + -1.0f)));
		float fConst38 = std::floor(0.127837f * fConst0 + 0.5f);
		float fConst39 = fConst38 / fConst0;
		fConst40 = 3.4538777f * fConst39;
		fConst41 = 2.3025851f * fConst39;
		float fConst42 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst43 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst38 + (-1.0f - fConst42))));
		iConst44 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst42 + -1.0f)));
		float fConst45 = std::floor(0.125f * fConst0 + 0.5f);
		float fConst46 = fConst45 / fConst0;
		fConst47 = 3.4538777f * fConst46;
		fConst48 = 2.3025851f * fConst46;
		float fConst49 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst50 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst45 + (-1.0f - fConst49))));
		iConst51 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst49 + -1.0f)));
		float fConst52 = std::floor(0.210389f * fConst0 + 0.5f);
		float fConst53 = fConst52 / fConst0;
		fConst54 = 3.4538777f * fConst53;
		fConst55 = 2.3025851f * fConst53;
		float fConst56 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst57 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst52 + (-1.0f - fConst56))));
		iConst58 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst56 + -1.0f)));
		float fConst59 = std::floor(0.192303f * fConst0 + 0.5f);
		float fConst60 = fConst59 / fConst0;
		fConst61 = 3.4538777f * fConst60;
		fConst62 = 2.3025851f * fConst60;
		float fConst63 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst64 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst59 + (-1.0f - fConst63))));
		iConst65 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst63 + -1.0f)));
		float fConst66 = std::floor(0.256891f * fConst0 + 0.5f);
		float fConst67 = fConst66 / fConst0;
		fConst68 = 3.4538777f * fConst67;
		fConst69 = 2.3025851f * fConst67;
		float fConst70 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst71 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst66 + (-1.0f - fConst70))));
		iConst72 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst70 + -1.0f)));
		float fConst73 = std::floor(0.219991f * fConst0 + 0.5f);
		float fConst74 = fConst73 / fConst0;
		fConst75 = 3.4538777f * fConst74;
		fConst76 = 2.3025851f * fConst74;
		float fConst77 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst78 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst73 + (-1.0f - fConst77))));
		iConst79 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst77 + -1.0f)));
	}
	virtual void instanceResetUserInterface() {
		fEntry0 = FAUSTFLOAT(4.4e+02f);
		fHslider0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fEntry1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(0.2f);
		fEntry2 = FAUSTFLOAT(0.0f);
		fEntry3 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
		fHslider4 = FAUSTFLOAT(2.2e+02f);
		fHslider5 = FAUSTFLOAT(0.137f);
		fHslider6 = FAUSTFLOAT(0.6f);
		fHslider7 = FAUSTFLOAT(0.5f);
		fHslider8 = FAUSTFLOAT(0.72f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec10[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec11[l5] = 0.0f;
		}
		IOTA0 = 0;
		for (int l6 = 0; l6 < 8192; l6 = l6 + 1) {
			fVec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec7[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec8[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec6[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec0[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iVec5[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 8192; l13 = l13 + 1) {
			fVec7[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec13[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec14[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec12[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec1[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iVec8[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fVec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 4096; l20 = l20 + 1) {
			fVec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec17[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec18[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec16[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec2[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iVec11[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fVec12[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2048; l27 = l27 + 1) {
			fVec13[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec21[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec22[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec20[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec3[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			iVec14[l32] = 0;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fVec15[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 1024; l34 = l34 + 1) {
			fVec16[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec25[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec26[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec24[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec4[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			iVec17[l39] = 0;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fVec18[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec29[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec30[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec5[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fVec19[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fVec20[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec32[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec38[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec37[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec36[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec35[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec34[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec33[l52] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fVec22[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec42[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			iRec40[l57] = 0;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			iRec41[l58] = 0;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec48[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec47[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec46[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec45[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec44[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec43[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 8192; l65 = l65 + 1) {
			fVec23[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fVec24[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec49[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 8192; l68 = l68 + 1) {
			fVec25[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec60[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fVec26[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec62[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 65536; l72 = l72 + 1) {
			fVec27[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 8192; l73 = l73 + 1) {
			fVec28[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec58[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec65[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fVec29[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec67[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 32768; l78 = l78 + 1) {
			fVec30[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 4096; l79 = l79 + 1) {
			fVec31[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec63[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec70[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fVec32[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec72[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 32768; l84 = l84 + 1) {
			fVec33[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 8192; l85 = l85 + 1) {
			fVec34[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec68[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec75[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fVec35[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec77[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 32768; l90 = l90 + 1) {
			fVec36[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 4096; l91 = l91 + 1) {
			fVec37[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec73[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec80[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fVec38[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fRec82[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 65536; l96 = l96 + 1) {
			fVec39[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 8192; l97 = l97 + 1) {
			fVec40[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			fRec78[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 2; l99 = l99 + 1) {
			fRec85[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = l100 + 1) {
			fVec41[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = l101 + 1) {
			fRec87[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 65536; l102 = l102 + 1) {
			fVec42[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 8192; l103 = l103 + 1) {
			fVec43[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			fRec83[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = l105 + 1) {
			fRec90[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = l106 + 1) {
			fVec44[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec92[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 65536; l108 = l108 + 1) {
			fVec45[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 8192; l109 = l109 + 1) {
			fVec46[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 2; l110 = l110 + 1) {
			fRec88[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = l111 + 1) {
			fRec95[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			fVec47[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = l113 + 1) {
			fRec97[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 65536; l114 = l114 + 1) {
			fVec48[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 4096; l115 = l115 + 1) {
			fVec49[l115] = 0.0f;
		}
		for (int l116 = 0; l116 < 2; l116 = l116 + 1) {
			fRec93[l116] = 0.0f;
		}
		for (int l117 = 0; l117 < 2; l117 = l117 + 1) {
			fRec50[l117] = 0.0f;
		}
		for (int l118 = 0; l118 < 2; l118 = l118 + 1) {
			fRec51[l118] = 0.0f;
		}
		for (int l119 = 0; l119 < 2; l119 = l119 + 1) {
			fRec52[l119] = 0.0f;
		}
		for (int l120 = 0; l120 < 2; l120 = l120 + 1) {
			fRec53[l120] = 0.0f;
		}
		for (int l121 = 0; l121 < 2; l121 = l121 + 1) {
			fRec54[l121] = 0.0f;
		}
		for (int l122 = 0; l122 < 2; l122 = l122 + 1) {
			fRec55[l122] = 0.0f;
		}
		for (int l123 = 0; l123 < 2; l123 = l123 + 1) {
			fRec56[l123] = 0.0f;
		}
		for (int l124 = 0; l124 < 2; l124 = l124 + 1) {
			fRec57[l124] = 0.0f;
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
	virtual Ffi_glass* clone() {
		return new Ffi_glass();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("glassHarmonica");
		ui_interface->openHorizontalBox("Basic_Parameters");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "tooltip", "Tone frequency");
		ui_interface->declare(&fEntry0, "unit", "Hz");
		ui_interface->addNumEntry("freq", &fEntry0, FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fEntry1, "1", "");
		ui_interface->declare(&fEntry1, "tooltip", "Gain (value between 0 and 1)");
		ui_interface->addNumEntry("gain", &fEntry1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fButton0, "1", "");
		ui_interface->declare(&fButton0, "tooltip", "noteOn = 1, noteOff = 0");
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Physical_and_Nonlinearity");
		ui_interface->openVerticalBox("Nonlinear_Filter_Parameters");
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "tooltip", "Frequency of the sine wave for the modulation of theta (works if Modulation Type=3)");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Modulation_Frequency", &fHslider4, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fEntry3, "3", "");
		ui_interface->declare(&fEntry3, "tooltip", "0=theta is modulated by the incoming signal; 1=theta is modulated by the averaged incoming signal; 2=theta is modulated by the squared incoming signal; 3=theta is modulated by a sine wave of frequency freqMod; 4=theta is modulated by a sine wave of frequency freq;");
		ui_interface->addNumEntry("Modulation_Type", &fEntry3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "tooltip", "Nonlinearity factor (value between 0 and 1)");
		ui_interface->addHorizontalSlider("Nonlinearity", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Physical_Parameters");
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Base_Gain", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "tooltip", "Bow pressure on the instrument (Value between 0 and 1)");
		ui_interface->addHorizontalSlider("Bow_Pressure", &fHslider2, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fEntry2, "2", "");
		ui_interface->declare(&fEntry2, "tooltip", "0=Bow; 1=Strike");
		ui_interface->addNumEntry("Excitation_Selector", &fEntry2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Integration_Constant", &fHslider0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Reverb");
		ui_interface->addHorizontalSlider("reverbGain", &fHslider5, FAUSTFLOAT(0.137f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("roomSize", &fHslider8, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Spat");
		ui_interface->addHorizontalSlider("pan angle", &fHslider6, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("spatial width", &fHslider7, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fEntry0);
		float fSlow1 = fConst1 * fSlow0;
		float fSlow2 = fConst4 + fConst3 * Ffi_glass_faustpower2_f(std::cos(fSlow1));
		float fSlow3 = fConst4 + fConst3 * Ffi_glass_faustpower2_f(std::sin(fSlow1));
		int iSlow4 = fSlow3 > fSlow2;
		float fSlow5 = std::max<float>(((iSlow4) ? fSlow2 : fSlow3), 1.4210855e-14f);
		float fSlow6 = std::max<float>(((iSlow4) ? fSlow3 : fSlow2), 1.4210855e-14f);
		float fSlow7 = std::min<float>(3.4028235e+38f, 1.0f / fSlow6);
		float fSlow8 = std::sqrt(fSlow7 * fSlow5);
		float fSlow9 = fSlow7 * std::min<float>(3.4028235e+38f, 1.0f / fSlow8);
		float fSlow10 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow9), 0.0f));
		float fSlow11 = std::min<float>(3.4028235e+38f, 1.0f / fSlow10);
		float fSlow12 = fSlow8 * fSlow10;
		float fSlow13 = fSlow9 * (fConst5 + fSlow5);
		float fSlow14 = float(fHslider0);
		float fSlow15 = 0.1f * float(fHslider1) + 0.9f;
		float fSlow16 = float(fButton0);
		int iSlow17 = fSlow16 == 0.0f;
		float fSlow18 = float(fSlow16 > 0.0f);
		float fSlow19 = float(fEntry1);
		float fSlow20 = 0.1f * fSlow19 + 0.03f;
		float fSlow21 = 1e+01f - 9.0f * float(fHslider2);
		float fSlow22 = float(fEntry2);
		float fSlow23 = 0.16666667f * (fSlow22 + -1.0f);
		float fSlow24 = 0.2f * fSlow16 * fSlow22 * fSlow19;
		int iSlow25 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst0 / fSlow0)));
		float fSlow26 = fSlow6 * fSlow8;
		float fSlow27 = float(1 - 2 * iSlow4);
		float fSlow28 = fSlow9 * fSlow11;
		float fSlow29 = fConst8 * fSlow0;
		float fSlow30 = fConst4 + fConst3 * Ffi_glass_faustpower2_f(std::cos(fSlow29));
		float fSlow31 = fConst4 + fConst3 * Ffi_glass_faustpower2_f(std::sin(fSlow29));
		int iSlow32 = fSlow31 > fSlow30;
		float fSlow33 = std::max<float>(((iSlow32) ? fSlow30 : fSlow31), 1.4210855e-14f);
		float fSlow34 = std::max<float>(((iSlow32) ? fSlow31 : fSlow30), 1.4210855e-14f);
		float fSlow35 = std::min<float>(3.4028235e+38f, 1.0f / fSlow34);
		float fSlow36 = std::sqrt(fSlow35 * fSlow33);
		float fSlow37 = fSlow35 * std::min<float>(3.4028235e+38f, 1.0f / fSlow36);
		float fSlow38 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow37), 0.0f));
		float fSlow39 = std::min<float>(3.4028235e+38f, 1.0f / fSlow38);
		float fSlow40 = fSlow36 * fSlow38;
		float fSlow41 = fSlow37 * (fConst5 + fSlow33);
		int iSlow42 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst9 / fSlow0)));
		float fSlow43 = fSlow34 * fSlow36;
		float fSlow44 = float(1 - 2 * iSlow32);
		float fSlow45 = fSlow37 * fSlow39;
		float fSlow46 = fConst10 * fSlow0;
		float fSlow47 = fConst4 + fConst3 * Ffi_glass_faustpower2_f(std::cos(fSlow46));
		float fSlow48 = fConst4 + fConst3 * Ffi_glass_faustpower2_f(std::sin(fSlow46));
		int iSlow49 = fSlow48 > fSlow47;
		float fSlow50 = std::max<float>(((iSlow49) ? fSlow47 : fSlow48), 1.4210855e-14f);
		float fSlow51 = std::max<float>(((iSlow49) ? fSlow48 : fSlow47), 1.4210855e-14f);
		float fSlow52 = std::min<float>(3.4028235e+38f, 1.0f / fSlow51);
		float fSlow53 = std::sqrt(fSlow52 * fSlow50);
		float fSlow54 = fSlow52 * std::min<float>(3.4028235e+38f, 1.0f / fSlow53);
		float fSlow55 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow54), 0.0f));
		float fSlow56 = std::min<float>(3.4028235e+38f, 1.0f / fSlow55);
		float fSlow57 = fSlow53 * fSlow55;
		float fSlow58 = fSlow54 * (fConst5 + fSlow50);
		int iSlow59 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst11 / fSlow0)));
		float fSlow60 = fSlow51 * fSlow53;
		float fSlow61 = float(1 - 2 * iSlow49);
		float fSlow62 = fSlow54 * fSlow56;
		float fSlow63 = fConst12 * fSlow0;
		float fSlow64 = fConst4 + fConst3 * Ffi_glass_faustpower2_f(std::cos(fSlow63));
		float fSlow65 = fConst4 + fConst3 * Ffi_glass_faustpower2_f(std::sin(fSlow63));
		int iSlow66 = fSlow65 > fSlow64;
		float fSlow67 = std::max<float>(((iSlow66) ? fSlow64 : fSlow65), 1.4210855e-14f);
		float fSlow68 = std::max<float>(((iSlow66) ? fSlow65 : fSlow64), 1.4210855e-14f);
		float fSlow69 = std::min<float>(3.4028235e+38f, 1.0f / fSlow68);
		float fSlow70 = std::sqrt(fSlow69 * fSlow67);
		float fSlow71 = fSlow69 * std::min<float>(3.4028235e+38f, 1.0f / fSlow70);
		float fSlow72 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow71), 0.0f));
		float fSlow73 = std::min<float>(3.4028235e+38f, 1.0f / fSlow72);
		float fSlow74 = fSlow70 * fSlow72;
		float fSlow75 = fSlow71 * (fConst5 + fSlow67);
		int iSlow76 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst13 / fSlow0)));
		float fSlow77 = fSlow68 * fSlow70;
		float fSlow78 = float(1 - 2 * iSlow66);
		float fSlow79 = fSlow71 * fSlow73;
		float fSlow80 = fConst14 * fSlow0;
		float fSlow81 = fConst4 + fConst3 * Ffi_glass_faustpower2_f(std::cos(fSlow80));
		float fSlow82 = fConst4 + fConst3 * Ffi_glass_faustpower2_f(std::sin(fSlow80));
		int iSlow83 = fSlow82 > fSlow81;
		float fSlow84 = std::max<float>(((iSlow83) ? fSlow81 : fSlow82), 1.4210855e-14f);
		float fSlow85 = std::max<float>(((iSlow83) ? fSlow82 : fSlow81), 1.4210855e-14f);
		float fSlow86 = std::min<float>(3.4028235e+38f, 1.0f / fSlow85);
		float fSlow87 = std::sqrt(fSlow86 * fSlow84);
		float fSlow88 = fSlow86 * std::min<float>(3.4028235e+38f, 1.0f / fSlow87);
		float fSlow89 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow88), 0.0f));
		float fSlow90 = std::min<float>(3.4028235e+38f, 1.0f / fSlow89);
		float fSlow91 = fSlow87 * fSlow89;
		float fSlow92 = fSlow88 * (fConst5 + fSlow84);
		int iSlow93 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst15 / fSlow0)));
		float fSlow94 = fSlow85 * fSlow87;
		float fSlow95 = float(1 - 2 * iSlow83);
		float fSlow96 = fSlow88 * fSlow90;
		float fSlow97 = fConst16 * fSlow0;
		float fSlow98 = fConst4 + fConst3 * Ffi_glass_faustpower2_f(std::cos(fSlow97));
		float fSlow99 = fConst4 + fConst3 * Ffi_glass_faustpower2_f(std::sin(fSlow97));
		int iSlow100 = fSlow99 > fSlow98;
		float fSlow101 = std::max<float>(((iSlow100) ? fSlow98 : fSlow99), 1.4210855e-14f);
		float fSlow102 = std::max<float>(((iSlow100) ? fSlow99 : fSlow98), 1.4210855e-14f);
		float fSlow103 = std::min<float>(3.4028235e+38f, 1.0f / fSlow102);
		float fSlow104 = std::sqrt(fSlow103 * fSlow101);
		float fSlow105 = fSlow103 * std::min<float>(3.4028235e+38f, 1.0f / fSlow104);
		float fSlow106 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow105), 0.0f));
		float fSlow107 = std::min<float>(3.4028235e+38f, 1.0f / fSlow106);
		float fSlow108 = fSlow104 * fSlow106;
		float fSlow109 = fSlow105 * (fConst5 + fSlow101);
		float fSlow110 = fSlow102 * fSlow104;
		float fSlow111 = float(1 - 2 * iSlow100);
		float fSlow112 = fSlow105 * fSlow107;
		float fSlow113 = float(fEntry3);
		float fSlow114 = 50.265484f * float(fSlow113 == 2.0f);
		float fSlow115 = 12.566371f * float(fSlow113 == 0.0f);
		float fSlow116 = 6.2831855f * float(fSlow113 == 1.0f);
		float fSlow117 = float(fHslider3);
		float fSlow118 = float(fSlow113 < 3.0f);
		float fSlow119 = float(fHslider4);
		float fSlow120 = float(fSlow113 != 4.0f);
		float fSlow121 = fSlow0 * float(fSlow113 == 4.0f);
		float fSlow122 = float(fSlow113 >= 3.0f);
		float fSlow123 = float(fHslider5);
		float fSlow124 = float(fHslider6);
		float fSlow125 = 1.0f - fSlow124;
		int iSlow126 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst19 * (float(fHslider7) / fSlow0))));
		float fSlow127 = 0.3f * fSlow124;
		float fSlow128 = float(fHslider8);
		float fSlow129 = std::exp(-(fConst25 / fSlow128));
		float fSlow130 = std::exp(-(fConst26 / fSlow128)) / fSlow129 + -1.0f;
		float fSlow131 = Ffi_glass_faustpower2_f(fSlow129);
		float fSlow132 = 1.0f - fSlow131 * fConst27;
		float fSlow133 = 1.0f - fSlow131;
		float fSlow134 = 1.0f / fSlow133 * fSlow132 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_glass_faustpower2_f(fSlow133) * Ffi_glass_faustpower2_f(fSlow132) + -1.0f));
		float fSlow135 = 0.3f * fSlow125;
		float fSlow136 = std::exp(-(fConst33 / fSlow128));
		float fSlow137 = std::exp(-(fConst34 / fSlow128)) / fSlow136 + -1.0f;
		float fSlow138 = Ffi_glass_faustpower2_f(fSlow136);
		float fSlow139 = 1.0f - fSlow138 * fConst27;
		float fSlow140 = 1.0f - fSlow138;
		float fSlow141 = 1.0f / fSlow140 * fSlow139 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_glass_faustpower2_f(fSlow140) * Ffi_glass_faustpower2_f(fSlow139) + -1.0f));
		float fSlow142 = std::exp(-(fConst40 / fSlow128));
		float fSlow143 = std::exp(-(fConst41 / fSlow128)) / fSlow142 + -1.0f;
		float fSlow144 = Ffi_glass_faustpower2_f(fSlow142);
		float fSlow145 = 1.0f - fSlow144 * fConst27;
		float fSlow146 = 1.0f - fSlow144;
		float fSlow147 = 1.0f / fSlow146 * fSlow145 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_glass_faustpower2_f(fSlow146) * Ffi_glass_faustpower2_f(fSlow145) + -1.0f));
		float fSlow148 = std::exp(-(fConst47 / fSlow128));
		float fSlow149 = std::exp(-(fConst48 / fSlow128)) / fSlow148 + -1.0f;
		float fSlow150 = Ffi_glass_faustpower2_f(fSlow148);
		float fSlow151 = 1.0f - fSlow150 * fConst27;
		float fSlow152 = 1.0f - fSlow150;
		float fSlow153 = 1.0f / fSlow152 * fSlow151 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_glass_faustpower2_f(fSlow152) * Ffi_glass_faustpower2_f(fSlow151) + -1.0f));
		float fSlow154 = std::exp(-(fConst54 / fSlow128));
		float fSlow155 = std::exp(-(fConst55 / fSlow128)) / fSlow154 + -1.0f;
		float fSlow156 = Ffi_glass_faustpower2_f(fSlow154);
		float fSlow157 = 1.0f - fSlow156 * fConst27;
		float fSlow158 = 1.0f - fSlow156;
		float fSlow159 = 1.0f / fSlow158 * fSlow157 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_glass_faustpower2_f(fSlow158) * Ffi_glass_faustpower2_f(fSlow157) + -1.0f));
		float fSlow160 = std::exp(-(fConst61 / fSlow128));
		float fSlow161 = std::exp(-(fConst62 / fSlow128)) / fSlow160 + -1.0f;
		float fSlow162 = Ffi_glass_faustpower2_f(fSlow160);
		float fSlow163 = 1.0f - fSlow162 * fConst27;
		float fSlow164 = 1.0f - fSlow162;
		float fSlow165 = 1.0f / fSlow164 * fSlow163 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_glass_faustpower2_f(fSlow164) * Ffi_glass_faustpower2_f(fSlow163) + -1.0f));
		float fSlow166 = std::exp(-(fConst68 / fSlow128));
		float fSlow167 = std::exp(-(fConst69 / fSlow128)) / fSlow166 + -1.0f;
		float fSlow168 = Ffi_glass_faustpower2_f(fSlow166);
		float fSlow169 = 1.0f - fSlow168 * fConst27;
		float fSlow170 = 1.0f - fSlow168;
		float fSlow171 = 1.0f / fSlow170 * fSlow169 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_glass_faustpower2_f(fSlow170) * Ffi_glass_faustpower2_f(fSlow169) + -1.0f));
		float fSlow172 = std::exp(-(fConst75 / fSlow128));
		float fSlow173 = std::exp(-(fConst76 / fSlow128)) / fSlow172 + -1.0f;
		float fSlow174 = Ffi_glass_faustpower2_f(fSlow172);
		float fSlow175 = 1.0f - fSlow174 * fConst27;
		float fSlow176 = 1.0f - fSlow174;
		float fSlow177 = 1.0f / fSlow176 * fSlow175 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_glass_faustpower2_f(fSlow176) * Ffi_glass_faustpower2_f(fSlow175) + -1.0f));
		float fSlow178 = 0.525f / std::sqrt(2.0f * fSlow128);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = iSlow4;
			iVec1[0] = 1;
			int iTemp0 = iSlow4 != iVec0[1];
			fVec2[0] = fSlow11;
			float fTemp1 = ((iTemp0) ? -(fSlow12 * fRec7[1] * fVec2[1]) : fRec8[1]);
			float fTemp2 = ((iTemp0) ? -(fSlow12 * fVec2[1] * fRec8[1]) : fRec7[1]);
			fVec3[0] = fSlow16;
			iRec10[0] = iSlow17 * (iRec10[1] + 1);
			fRec11[0] = fSlow18 + fRec11[1] * float(fVec3[1] >= fSlow16);
			float fTemp3 = fSlow20 * std::max<float>(0.0f, std::min<float>(fConst7 * fRec11[0], 1.0f) * (1.0f - fConst6 * float(iRec10[0]))) - fSlow15 * (fRec0[1] + fRec2[1] + fRec4[1] + fRec1[1] + fRec3[1] + fRec5[1]) - fSlow14;
			float fTemp4 = std::pow(std::fabs(fSlow21 * fTemp3) + 0.75f, -4.0f);
			float fTemp5 = fSlow23 * fTemp3 * (float(fTemp4 > 1.0f) + fTemp4 * float(fTemp4 <= 1.0f));
			fVec4[IOTA0 & 8191] = fSlow24 + (fRec6[1] - fTemp5);
			float fTemp6 = fSlow26 * (0.999f * fVec4[(IOTA0 - iSlow25) & 8191] * fSlow10 - (fSlow13 * fTemp2 + fTemp1));
			fRec7[0] = fSlow27 * (fTemp2 + 0.5f * fTemp6);
			float fTemp7 = fTemp2 + 0.25f * fTemp6;
			fRec8[0] = fSlow27 * (fTemp1 + 2.0f * fSlow8 * fTemp7);
			float fRec9 = fConst5 * fSlow28 * fTemp7;
			fRec6[0] = fRec9;
			fRec0[0] = fRec6[0];
			iVec5[0] = iSlow32;
			int iTemp8 = iSlow32 != iVec5[1];
			fVec6[0] = fSlow39;
			float fTemp9 = ((iTemp8) ? -(fSlow40 * fRec13[1] * fVec6[1]) : fRec14[1]);
			float fTemp10 = ((iTemp8) ? -(fSlow40 * fVec6[1] * fRec14[1]) : fRec13[1]);
			fVec7[IOTA0 & 8191] = fSlow24 + (fRec12[1] - fTemp5);
			float fTemp11 = fSlow43 * (0.998001f * fVec7[(IOTA0 - iSlow42) & 8191] * fSlow38 - (fSlow41 * fTemp10 + fTemp9));
			fRec13[0] = fSlow44 * (fTemp10 + 0.5f * fTemp11);
			float fTemp12 = fTemp10 + 0.25f * fTemp11;
			fRec14[0] = fSlow44 * (fTemp9 + 2.0f * fSlow36 * fTemp12);
			float fRec15 = fConst5 * fSlow45 * fTemp12;
			fRec12[0] = fRec15;
			fRec1[0] = fRec12[0];
			iVec8[0] = iSlow49;
			int iTemp13 = iSlow49 != iVec8[1];
			fVec9[0] = fSlow56;
			float fTemp14 = ((iTemp13) ? -(fSlow57 * fRec17[1] * fVec9[1]) : fRec18[1]);
			float fTemp15 = ((iTemp13) ? -(fSlow57 * fVec9[1] * fRec18[1]) : fRec17[1]);
			fVec10[IOTA0 & 4095] = fSlow24 + (fRec16[1] - fTemp5);
			float fTemp16 = fSlow60 * (0.997003f * fVec10[(IOTA0 - iSlow59) & 4095] * fSlow55 - (fSlow58 * fTemp15 + fTemp14));
			fRec17[0] = fSlow61 * (fTemp15 + 0.5f * fTemp16);
			float fTemp17 = fTemp15 + 0.25f * fTemp16;
			fRec18[0] = fSlow61 * (fTemp14 + 2.0f * fSlow53 * fTemp17);
			float fRec19 = fConst5 * fSlow62 * fTemp17;
			fRec16[0] = fRec19;
			fRec2[0] = fRec16[0];
			iVec11[0] = iSlow66;
			int iTemp18 = iSlow66 != iVec11[1];
			fVec12[0] = fSlow73;
			float fTemp19 = ((iTemp18) ? -(fSlow74 * fRec21[1] * fVec12[1]) : fRec22[1]);
			float fTemp20 = ((iTemp18) ? -(fSlow74 * fVec12[1] * fRec22[1]) : fRec21[1]);
			fVec13[IOTA0 & 2047] = fSlow24 + (fRec20[1] - fTemp5);
			float fTemp21 = fSlow77 * (0.996006f * fVec13[(IOTA0 - iSlow76) & 2047] * fSlow72 - (fSlow75 * fTemp20 + fTemp19));
			fRec21[0] = fSlow78 * (fTemp20 + 0.5f * fTemp21);
			float fTemp22 = fTemp20 + 0.25f * fTemp21;
			fRec22[0] = fSlow78 * (fTemp19 + 2.0f * fSlow70 * fTemp22);
			float fRec23 = fConst5 * fSlow79 * fTemp22;
			fRec20[0] = fRec23;
			fRec3[0] = fRec20[0];
			iVec14[0] = iSlow83;
			int iTemp23 = iSlow83 != iVec14[1];
			fVec15[0] = fSlow90;
			float fTemp24 = ((iTemp23) ? -(fSlow91 * fRec25[1] * fVec15[1]) : fRec26[1]);
			float fTemp25 = ((iTemp23) ? -(fSlow91 * fVec15[1] * fRec26[1]) : fRec25[1]);
			fVec16[IOTA0 & 1023] = fSlow24 + (fRec24[1] - fTemp5);
			float fTemp26 = fSlow94 * (0.99501f * fVec16[(IOTA0 - iSlow93) & 1023] * fSlow89 - (fSlow92 * fTemp25 + fTemp24));
			fRec25[0] = fSlow95 * (fTemp25 + 0.5f * fTemp26);
			float fTemp27 = fTemp25 + 0.25f * fTemp26;
			fRec26[0] = fSlow95 * (fTemp24 + 2.0f * fSlow87 * fTemp27);
			float fRec27 = fConst5 * fSlow96 * fTemp27;
			fRec24[0] = fRec27;
			fRec4[0] = fRec24[0];
			iVec17[0] = iSlow100;
			int iTemp28 = iSlow100 != iVec17[1];
			fVec18[0] = fSlow107;
			float fTemp29 = ((iTemp28) ? -(fSlow108 * fRec29[1] * fVec18[1]) : fRec30[1]);
			float fTemp30 = ((iTemp28) ? -(fSlow108 * fVec18[1] * fRec30[1]) : fRec29[1]);
			float fTemp31 = fSlow110 * (fSlow109 * fTemp30 + fTemp29);
			fRec29[0] = fSlow111 * (fTemp30 - 0.5f * fTemp31);
			float fTemp32 = fTemp30 - 0.25f * fTemp31;
			fRec30[0] = fSlow111 * (fTemp29 + 2.0f * fSlow104 * fTemp32);
			float fRec31 = fConst5 * fSlow112 * fTemp32;
			float fRec28 = fRec31;
			fRec5[0] = fRec28;
			float fTemp33 = fRec5[0] + fRec3[0] + fRec0[0] + fRec2[0] + fRec4[0] + fRec1[0];
			fVec19[0] = fTemp33;
			float fTemp34 = fSlow116 * (fTemp33 + fVec19[1]);
			fVec20[0] = fSlow117;
			fRec32[0] = fConst17 * (std::min<float>(3.4028235e+38f, fVec20[1] - fSlow117) + fRec32[1]);
			float fTemp35 = fSlow117 + fRec32[0];
			float fTemp36 = fTemp35 * (fTemp34 + fTemp33 * (fSlow115 + fSlow114 * fTemp33));
			float fTemp37 = fTemp35 * (fSlow115 * fTemp33 + fTemp34 + fSlow114 * Ffi_glass_faustpower2_f(fTemp33));
			float fTemp38 = std::sin(fTemp37);
			float fTemp39 = std::cos(fTemp37);
			float fTemp40 = 4.0f * fTemp33 * fTemp39 - fTemp38 * fRec33[1];
			float fTemp41 = fTemp39 * fTemp40 - fTemp38 * fRec34[1];
			float fTemp42 = fTemp39 * fTemp41 - fTemp38 * fRec35[1];
			float fTemp43 = fTemp39 * fTemp42 - fTemp38 * fRec36[1];
			float fTemp44 = fTemp39 * fTemp43 - fTemp38 * fRec37[1];
			fRec38[0] = fTemp39 * fTemp44 - fTemp38 * fRec38[1];
			fRec37[0] = fTemp38 * fTemp44 + fTemp39 * fRec38[1];
			fRec36[0] = fTemp38 * fTemp43 + fTemp39 * fRec37[1];
			fRec35[0] = fTemp38 * fTemp42 + fTemp39 * fRec36[1];
			fRec34[0] = fTemp38 * fTemp41 + fTemp39 * fRec35[1];
			fRec33[0] = fTemp38 * fTemp40 + fTemp39 * fRec34[1];
			float fTemp45 = 4.0f * fTemp33 * (1.0f - fRec32[0] - fSlow117);
			int iTemp46 = 1 - iVec1[1];
			fVec22[0] = fSlow119;
			fRec42[0] = fConst17 * (std::min<float>(3.4028235e+38f, fVec22[1] - fSlow119) + fRec42[1]);
			float fTemp47 = fConst18 * (fSlow121 + fSlow120 * (fSlow119 + fRec42[0]));
			float fTemp48 = 1.0737418e+09f * (fTemp47 - std::rint(fTemp47));
			float fTemp49 = std::floor(fTemp48);
			int iTemp50 = iRec41[1] + int(16777216.0f * (fTemp48 - fTemp49));
			iRec40[0] = ((iTemp46) ? 0 : (iRec40[1] + int(fTemp49) + (iTemp50 >> 24)) & 1073741823);
			iRec41[0] = ((iTemp46) ? 0 : iTemp50 & 16777215);
			float fTemp51 = 3.1415927f * fTemp35 * ftbl0Ffi_glassSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec40[0] >> 6)), 65535))];
			float fTemp52 = std::cos(fTemp51);
			float fTemp53 = std::sin(fTemp51);
			float fTemp54 = 4.0f * fTemp33 * fTemp52 - fTemp53 * fRec43[1];
			float fTemp55 = fTemp52 * fTemp54 - fTemp53 * fRec44[1];
			float fTemp56 = fTemp52 * fTemp55 - fTemp53 * fRec45[1];
			float fTemp57 = fTemp52 * fTemp56 - fTemp53 * fRec46[1];
			float fTemp58 = fTemp52 * fTemp57 - fTemp53 * fRec47[1];
			fRec48[0] = fTemp52 * fTemp58 - fTemp53 * fRec48[1];
			fRec47[0] = fTemp53 * fTemp58 + fTemp52 * fRec48[1];
			fRec46[0] = fTemp53 * fTemp57 + fTemp52 * fRec47[1];
			fRec45[0] = fTemp53 * fTemp56 + fTemp52 * fRec46[1];
			fRec44[0] = fTemp53 * fTemp55 + fTemp52 * fRec45[1];
			fRec43[0] = fTemp53 * fTemp54 + fTemp52 * fRec44[1];
			float fTemp59 = fSlow122 * (4.0f * fTemp33 * fTemp53 + fRec43[1] * fTemp52);
			float fTemp60 = fTemp59 + fSlow118 * (fTemp45 + fTemp35 * (4.0f * fTemp33 * std::sin(fTemp36) + fRec33[1] * std::cos(fTemp36)));
			fVec23[IOTA0 & 8191] = fTemp60;
			fVec24[0] = fSlow123;
			fRec49[0] = fConst17 * (fRec49[1] + std::min<float>(3.4028235e+38f, fVec24[1] - fSlow123));
			float fTemp61 = 1.0f - fRec49[0] - fSlow123;
			float fTemp62 = fTemp59 + fSlow118 * (fTemp35 * (4.0f * fTemp33 * fTemp38 + fRec33[1] * fTemp39) + fTemp45);
			fVec25[IOTA0 & 8191] = fTemp62;
			float fTemp63 = fSlow123 + fRec49[0];
			float fTemp64 = fSlow127 * fTemp63 * fVec25[(IOTA0 - iSlow126) & 8191];
			float fTemp65 = fRec54[1] - fRec60[1];
			fRec60[0] = fRec60[1] + fConst22 * fTemp65;
			float fRec61 = fRec60[1] + fConst21 * fTemp65;
			float fTemp66 = fSlow129 * (fRec54[1] + fSlow130 * fRec61);
			fVec26[0] = fTemp66;
			fRec62[0] = fSlow134 * (fRec62[1] + std::min<float>(3.4028235e+38f, fVec26[1] - fTemp66));
			fVec27[IOTA0 & 65535] = 0.35355338f * (fRec62[0] + fTemp66) + 1e-20f;
			float fTemp67 = fVec27[(IOTA0 - iConst29) & 65535] + fTemp64 - 0.6f * fRec58[1];
			fVec28[IOTA0 & 8191] = fTemp67;
			fRec58[0] = fVec28[(IOTA0 - iConst30) & 8191];
			float fRec59 = 0.6f * fTemp67;
			float fTemp68 = fSlow135 * fTemp63 * fTemp62;
			float fTemp69 = fRec50[1] - fRec65[1];
			fRec65[0] = fRec65[1] + fConst22 * fTemp69;
			float fRec66 = fRec65[1] + fConst21 * fTemp69;
			float fTemp70 = fSlow136 * (fRec50[1] + fSlow137 * fRec66);
			fVec29[0] = fTemp70;
			fRec67[0] = fSlow141 * (fRec67[1] + std::min<float>(3.4028235e+38f, fVec29[1] - fTemp70));
			fVec30[IOTA0 & 32767] = 0.35355338f * (fRec67[0] + fTemp70) + 1e-20f;
			float fTemp71 = fVec30[(IOTA0 - iConst36) & 32767] + fTemp68 - 0.6f * fRec63[1];
			fVec31[IOTA0 & 4095] = fTemp71;
			fRec63[0] = fVec31[(IOTA0 - iConst37) & 4095];
			float fRec64 = 0.6f * fTemp71;
			float fTemp72 = fRec64 + fRec59;
			float fTemp73 = fRec52[1] - fRec70[1];
			fRec70[0] = fRec70[1] + fConst22 * fTemp73;
			float fRec71 = fRec70[1] + fConst21 * fTemp73;
			float fTemp74 = fSlow142 * (fRec52[1] + fSlow143 * fRec71);
			fVec32[0] = fTemp74;
			fRec72[0] = fSlow147 * (fRec72[1] + std::min<float>(3.4028235e+38f, fVec32[1] - fTemp74));
			fVec33[IOTA0 & 32767] = 0.35355338f * (fRec72[0] + fTemp74) + 1e-20f;
			float fTemp75 = fVec33[(IOTA0 - iConst43) & 32767] - (fTemp68 + 0.6f * fRec68[1]);
			fVec34[IOTA0 & 8191] = fTemp75;
			fRec68[0] = fVec34[(IOTA0 - iConst44) & 8191];
			float fRec69 = 0.6f * fTemp75;
			float fTemp76 = fRec56[1] - fRec75[1];
			fRec75[0] = fRec75[1] + fConst22 * fTemp76;
			float fRec76 = fRec75[1] + fConst21 * fTemp76;
			float fTemp77 = fSlow148 * (fRec56[1] + fSlow149 * fRec76);
			fVec35[0] = fTemp77;
			fRec77[0] = fSlow153 * (fRec77[1] + std::min<float>(3.4028235e+38f, fVec35[1] - fTemp77));
			fVec36[IOTA0 & 32767] = 0.35355338f * (fRec77[0] + fTemp77) + 1e-20f;
			float fTemp78 = fVec36[(IOTA0 - iConst50) & 32767] - (fTemp64 + 0.6f * fRec73[1]);
			fVec37[IOTA0 & 4095] = fTemp78;
			fRec73[0] = fVec37[(IOTA0 - iConst51) & 4095];
			float fRec74 = 0.6f * fTemp78;
			float fTemp79 = fRec74 + fRec69 + fTemp72;
			float fTemp80 = fRec51[1] - fRec80[1];
			fRec80[0] = fRec80[1] + fConst22 * fTemp80;
			float fRec81 = fRec80[1] + fConst21 * fTemp80;
			float fTemp81 = fSlow154 * (fRec51[1] + fSlow155 * fRec81);
			fVec38[0] = fTemp81;
			fRec82[0] = fSlow159 * (fRec82[1] + std::min<float>(3.4028235e+38f, fVec38[1] - fTemp81));
			fVec39[IOTA0 & 65535] = 0.35355338f * (fRec82[0] + fTemp81) + 1e-20f;
			float fTemp82 = fVec39[(IOTA0 - iConst57) & 65535] + fTemp68 + 0.6f * fRec78[1];
			fVec40[IOTA0 & 8191] = fTemp82;
			fRec78[0] = fVec40[(IOTA0 - iConst58) & 8191];
			float fRec79 = -(0.6f * fTemp82);
			float fTemp83 = fRec55[1] - fRec85[1];
			fRec85[0] = fRec85[1] + fConst22 * fTemp83;
			float fRec86 = fRec85[1] + fConst21 * fTemp83;
			float fTemp84 = fSlow160 * (fRec55[1] + fSlow161 * fRec86);
			fVec41[0] = fTemp84;
			fRec87[0] = fSlow165 * (fRec87[1] + std::min<float>(3.4028235e+38f, fVec41[1] - fTemp84));
			fVec42[IOTA0 & 65535] = 0.35355338f * (fRec87[0] + fTemp84) + 1e-20f;
			float fTemp85 = fVec42[(IOTA0 - iConst64) & 65535] + fTemp64 + 0.6f * fRec83[1];
			fVec43[IOTA0 & 8191] = fTemp85;
			fRec83[0] = fVec43[(IOTA0 - iConst65) & 8191];
			float fRec84 = -(0.6f * fTemp85);
			float fTemp86 = fRec53[1] - fRec90[1];
			fRec90[0] = fRec90[1] + fConst22 * fTemp86;
			float fRec91 = fRec90[1] + fConst21 * fTemp86;
			float fTemp87 = fSlow166 * (fRec53[1] + fSlow167 * fRec91);
			fVec44[0] = fTemp87;
			fRec92[0] = fSlow171 * (fRec92[1] + std::min<float>(3.4028235e+38f, fVec44[1] - fTemp87));
			fVec45[IOTA0 & 65535] = 0.35355338f * (fRec92[0] + fTemp87) + 1e-20f;
			float fTemp88 = 0.6f * fRec88[1] + fVec45[(IOTA0 - iConst71) & 65535];
			fVec46[IOTA0 & 8191] = fTemp88 - fTemp68;
			fRec88[0] = fVec46[(IOTA0 - iConst72) & 8191];
			float fRec89 = 0.6f * (fTemp68 - fTemp88);
			float fTemp89 = fRec57[1] - fRec95[1];
			fRec95[0] = fRec95[1] + fConst22 * fTemp89;
			float fRec96 = fRec95[1] + fConst21 * fTemp89;
			float fTemp90 = fSlow172 * (fRec57[1] + fSlow173 * fRec96);
			fVec47[0] = fTemp90;
			fRec97[0] = fSlow177 * (fRec97[1] + std::min<float>(3.4028235e+38f, fVec47[1] - fTemp90));
			fVec48[IOTA0 & 65535] = 0.35355338f * (fRec97[0] + fTemp90) + 1e-20f;
			float fTemp91 = 0.6f * fRec93[1] + fVec48[(IOTA0 - iConst78) & 65535];
			fVec49[IOTA0 & 4095] = fTemp91 - fTemp64;
			fRec93[0] = fVec49[(IOTA0 - iConst79) & 4095];
			float fRec94 = 0.6f * (fTemp64 - fTemp91);
			fRec50[0] = fRec93[1] + fRec88[1] + fRec83[1] + fRec78[1] + fRec73[1] + fRec68[1] + fRec58[1] + fRec63[1] + fRec94 + fRec89 + fRec84 + fRec79 + fTemp79;
			fRec51[0] = fRec73[1] + fRec68[1] + fRec58[1] + fRec63[1] + fTemp79 - (fRec93[1] + fRec88[1] + fRec83[1] + fRec78[1] + fRec94 + fRec89 + fRec79 + fRec84);
			float fTemp92 = fRec69 + fRec74;
			fRec52[0] = fRec83[1] + fRec78[1] + fRec58[1] + fRec63[1] + fRec84 + fRec79 + fTemp72 - (fRec93[1] + fRec88[1] + fRec73[1] + fRec68[1] + fRec94 + fRec89 + fTemp92);
			fRec53[0] = fRec93[1] + fRec88[1] + fRec58[1] + fRec63[1] + fRec94 + fRec89 + fTemp72 - (fRec83[1] + fRec78[1] + fRec73[1] + fRec68[1] + fRec84 + fRec79 + fTemp92);
			float fTemp93 = fRec59 + fRec74;
			float fTemp94 = fRec64 + fRec69;
			fRec54[0] = fRec88[1] + fRec78[1] + fRec68[1] + fRec63[1] + fRec89 + fRec79 + fTemp94 - (fRec93[1] + fRec83[1] + fRec73[1] + fRec58[1] + fRec94 + fRec84 + fTemp93);
			fRec55[0] = fRec93[1] + fRec83[1] + fRec68[1] + fRec63[1] + fRec94 + fRec84 + fTemp94 - (fRec88[1] + fRec78[1] + fRec73[1] + fRec58[1] + fRec89 + fRec79 + fTemp93);
			float fTemp95 = fRec59 + fRec69;
			float fTemp96 = fRec64 + fRec74;
			fRec56[0] = fRec93[1] + fRec78[1] + fRec73[1] + fRec63[1] + fRec94 + fRec79 + fTemp96 - (fRec88[1] + fRec83[1] + fRec68[1] + fRec58[1] + fRec89 + fRec84 + fTemp95);
			fRec57[0] = fRec88[1] + fRec83[1] + fRec73[1] + fRec63[1] + fRec89 + fRec84 + fTemp96 - (fRec93[1] + fRec78[1] + fRec68[1] + fRec58[1] + fRec94 + fRec79 + fTemp95);
			output0[i0] = FAUSTFLOAT(fSlow178 * (fRec51[0] + fRec52[0]) + fSlow125 * fTemp61 * fTemp60);
			output1[i0] = FAUSTFLOAT(fSlow178 * (fRec51[0] - fRec52[0]) + fSlow124 * fTemp61 * fVec23[(IOTA0 - iSlow126) & 8191]);
			iVec0[1] = iVec0[0];
			iVec1[1] = iVec1[0];
			fVec2[1] = fVec2[0];
			fVec3[1] = fVec3[0];
			iRec10[1] = iRec10[0];
			fRec11[1] = fRec11[0];
			IOTA0 = IOTA0 + 1;
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec6[1] = fRec6[0];
			fRec0[1] = fRec0[0];
			iVec5[1] = iVec5[0];
			fVec6[1] = fVec6[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec12[1] = fRec12[0];
			fRec1[1] = fRec1[0];
			iVec8[1] = iVec8[0];
			fVec9[1] = fVec9[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec16[1] = fRec16[0];
			fRec2[1] = fRec2[0];
			iVec11[1] = iVec11[0];
			fVec12[1] = fVec12[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec20[1] = fRec20[0];
			fRec3[1] = fRec3[0];
			iVec14[1] = iVec14[0];
			fVec15[1] = fVec15[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec4[1] = fRec4[0];
			iVec17[1] = iVec17[0];
			fVec18[1] = fVec18[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec5[1] = fRec5[0];
			fVec19[1] = fVec19[0];
			fVec20[1] = fVec20[0];
			fRec32[1] = fRec32[0];
			fRec38[1] = fRec38[0];
			fRec37[1] = fRec37[0];
			fRec36[1] = fRec36[0];
			fRec35[1] = fRec35[0];
			fRec34[1] = fRec34[0];
			fRec33[1] = fRec33[0];
			fVec22[1] = fVec22[0];
			fRec42[1] = fRec42[0];
			iRec40[1] = iRec40[0];
			iRec41[1] = iRec41[0];
			fRec48[1] = fRec48[0];
			fRec47[1] = fRec47[0];
			fRec46[1] = fRec46[0];
			fRec45[1] = fRec45[0];
			fRec44[1] = fRec44[0];
			fRec43[1] = fRec43[0];
			fVec24[1] = fVec24[0];
			fRec49[1] = fRec49[0];
			fRec60[1] = fRec60[0];
			fVec26[1] = fVec26[0];
			fRec62[1] = fRec62[0];
			fRec58[1] = fRec58[0];
			fRec65[1] = fRec65[0];
			fVec29[1] = fVec29[0];
			fRec67[1] = fRec67[0];
			fRec63[1] = fRec63[0];
			fRec70[1] = fRec70[0];
			fVec32[1] = fVec32[0];
			fRec72[1] = fRec72[0];
			fRec68[1] = fRec68[0];
			fRec75[1] = fRec75[0];
			fVec35[1] = fVec35[0];
			fRec77[1] = fRec77[0];
			fRec73[1] = fRec73[0];
			fRec80[1] = fRec80[0];
			fVec38[1] = fVec38[0];
			fRec82[1] = fRec82[0];
			fRec78[1] = fRec78[0];
			fRec85[1] = fRec85[0];
			fVec41[1] = fVec41[0];
			fRec87[1] = fRec87[0];
			fRec83[1] = fRec83[0];
			fRec90[1] = fRec90[0];
			fVec44[1] = fVec44[0];
			fRec92[1] = fRec92[0];
			fRec88[1] = fRec88[0];
			fRec95[1] = fRec95[0];
			fVec47[1] = fVec47[0];
			fRec97[1] = fRec97[0];
			fRec93[1] = fRec93[0];
			fRec50[1] = fRec50[0];
			fRec51[1] = fRec51[0];
			fRec52[1] = fRec52[0];
			fRec53[1] = fRec53[0];
			fRec54[1] = fRec54[0];
			fRec55[1] = fRec55[0];
			fRec56[1] = fRec56[0];
			fRec57[1] = fRec57[0];
		}
	}
};
dsp* makeFfi_glass()    { return new Ffi_glass(); }

class Ffi_tibetSIG0 {
  private:
	int iVec37[2];
	int iRec65[2];
  public:
	int getNumInputsFfi_tibetSIG0() {
		return 0;
	}
	int getNumOutputsFfi_tibetSIG0() {
		return 1;
	}
	void instanceInitFfi_tibetSIG0(int sample_rate) {
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			iVec37[l91] = 0;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			iRec65[l92] = 0;
		}
	}
	void fillFfi_tibetSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec37[0] = 1;
			iRec65[0] = (iVec37[1] + iRec65[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec65[0]));
			iVec37[1] = iVec37[0];
			iRec65[1] = iRec65[0];
		}
	}
};
static Ffi_tibetSIG0* newFfi_tibetSIG0() { return (Ffi_tibetSIG0*)new Ffi_tibetSIG0(); }
static void deleteFfi_tibetSIG0(Ffi_tibetSIG0* dsp) { delete dsp; }
static float Ffi_tibet_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Ffi_tibetSIG0[65536];
class Ffi_tibet : public dsp {
 private:
	FAUSTFLOAT fEntry0;
	int fSampleRate;
	float fConst1;
	float fConst3;
	float fConst4;
	int iVec0[2];
	int iVec1[2];
	float fConst5;
	float fVec2[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fButton0;
	float fVec3[2];
	int iRec16[2];
	float fConst6;
	float fRec17[2];
	float fConst7;
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fEntry2;
	int IOTA0;
	float fVec4[8192];
	float fConst8;
	float fRec13[2];
	float fRec14[2];
	float fRec12[2];
	float fRec0[2];
	float fConst9;
	int iVec5[2];
	float fVec6[2];
	float fVec7[8192];
	float fConst10;
	float fRec19[2];
	float fRec20[2];
	float fRec18[2];
	float fRec1[2];
	float fConst11;
	int iVec8[2];
	float fVec9[2];
	float fVec10[4096];
	float fConst12;
	float fRec23[2];
	float fRec24[2];
	float fRec22[2];
	float fRec2[2];
	float fConst13;
	int iVec11[2];
	float fVec12[2];
	float fVec13[4096];
	float fConst14;
	float fRec27[2];
	float fRec28[2];
	float fRec26[2];
	float fRec3[2];
	float fConst15;
	int iVec14[2];
	float fVec15[2];
	float fVec16[2048];
	float fConst16;
	float fRec31[2];
	float fRec32[2];
	float fRec30[2];
	float fRec4[2];
	float fRec5[2];
	float fConst17;
	int iVec17[2];
	float fVec18[2];
	float fVec19[2048];
	float fConst18;
	float fRec35[2];
	float fRec36[2];
	float fRec34[2];
	float fRec6[2];
	float fConst19;
	int iVec20[2];
	float fVec21[2];
	float fVec22[2048];
	float fConst20;
	float fRec39[2];
	float fRec40[2];
	float fRec38[2];
	float fRec7[2];
	float fConst21;
	int iVec23[2];
	float fVec24[2];
	float fVec25[1024];
	float fConst22;
	float fRec43[2];
	float fRec44[2];
	float fRec42[2];
	float fRec8[2];
	float fConst23;
	int iVec26[2];
	float fVec27[2];
	float fVec28[1024];
	float fConst24;
	float fRec47[2];
	float fRec48[2];
	float fRec46[2];
	float fRec9[2];
	float fConst25;
	int iVec29[2];
	float fVec30[2];
	float fVec31[1024];
	float fConst26;
	float fRec51[2];
	float fRec52[2];
	float fRec50[2];
	float fRec10[2];
	float fConst27;
	int iVec32[2];
	float fVec33[2];
	float fVec34[512];
	float fConst28;
	float fRec55[2];
	float fRec56[2];
	float fRec54[2];
	float fRec11[2];
	float fVec35[2];
	FAUSTFLOAT fEntry3;
	FAUSTFLOAT fHslider3;
	float fVec36[2];
	float fConst29;
	float fRec58[2];
	float fRec64[2];
	float fRec63[2];
	float fRec62[2];
	float fRec61[2];
	float fRec60[2];
	float fRec59[2];
	FAUSTFLOAT fHslider4;
	float fVec38[2];
	float fRec68[2];
	float fConst30;
	int iRec66[2];
	int iRec67[2];
	float fRec74[2];
	float fRec73[2];
	float fRec72[2];
	float fRec71[2];
	float fRec70[2];
	float fRec69[2];
	float fVec39[8192];
	FAUSTFLOAT fHslider5;
	float fVec40[2];
	float fRec75[2];
	FAUSTFLOAT fHslider6;
	float fVec41[8192];
	FAUSTFLOAT fHslider7;
	float fConst31;
	float fConst33;
	float fConst34;
	float fRec86[2];
	FAUSTFLOAT fHslider8;
	float fConst37;
	float fConst38;
	float fVec42[2];
	float fConst39;
	float fRec88[2];
	float fVec43[65536];
	int iConst41;
	float fVec44[8192];
	int iConst42;
	float fRec84[2];
	float fRec91[2];
	float fConst45;
	float fConst46;
	float fVec45[2];
	float fRec93[2];
	float fVec46[32768];
	int iConst48;
	float fVec47[4096];
	int iConst49;
	float fRec89[2];
	float fRec96[2];
	float fConst52;
	float fConst53;
	float fVec48[2];
	float fRec98[2];
	float fVec49[32768];
	int iConst55;
	float fVec50[8192];
	int iConst56;
	float fRec94[2];
	float fRec101[2];
	float fConst59;
	float fConst60;
	float fVec51[2];
	float fRec103[2];
	float fVec52[32768];
	int iConst62;
	float fVec53[4096];
	int iConst63;
	float fRec99[2];
	float fRec106[2];
	float fConst66;
	float fConst67;
	float fVec54[2];
	float fRec108[2];
	float fVec55[65536];
	int iConst69;
	float fVec56[8192];
	int iConst70;
	float fRec104[2];
	float fRec111[2];
	float fConst73;
	float fConst74;
	float fVec57[2];
	float fRec113[2];
	float fVec58[65536];
	int iConst76;
	float fVec59[8192];
	int iConst77;
	float fRec109[2];
	float fRec116[2];
	float fConst80;
	float fConst81;
	float fVec60[2];
	float fRec118[2];
	float fVec61[65536];
	int iConst83;
	float fVec62[8192];
	int iConst84;
	float fRec114[2];
	float fRec121[2];
	float fConst87;
	float fConst88;
	float fVec63[2];
	float fRec123[2];
	float fVec64[65536];
	int iConst90;
	float fVec65[4096];
	int iConst91;
	float fRec119[2];
	float fRec76[2];
	float fRec77[2];
	float fRec78[2];
	float fRec79[2];
	float fRec80[2];
	float fRec81[2];
	float fRec82[2];
	float fRec83[2];
 public:
	Ffi_tibet() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffi_tibetSIG0* sig0 = newFfi_tibetSIG0();
		sig0->instanceInitFfi_tibetSIG0(sample_rate);
		sig0->fillFfi_tibetSIG0(65536, ftbl0Ffi_tibetSIG0);
		deleteFfi_tibetSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 3.1293666f / fConst0;
		float fConst2 = 100.53097f / fConst0;
		fConst3 = 4.0f * (1.0f - fConst2);
		fConst4 = 10106.475f / Ffi_tibet_faustpower2_f(fConst0);
		fConst5 = 201.06194f * ((2.0f - fConst2) / fConst0);
		fConst6 = 1.0f / std::max<float>(1.0f, 0.01f * fConst0);
		fConst7 = 1.0f / std::max<float>(1.0f, 0.02f * fConst0);
		fConst8 = 1.0039068f * fConst0;
		fConst9 = 3.1538186f / fConst0;
		fConst10 = 0.99612343f * fConst0;
		fConst11 = 9.359364f / fConst0;
		fConst12 = 0.33566305f * fConst0;
		fConst13 = 9.403722f / fConst0;
		fConst14 = 0.3340797f * fConst0;
		fConst15 = 17.921064f / fConst0;
		fConst16 = 0.17530167f * fConst0;
		fConst17 = 28.268679f / fConst0;
		fConst18 = 0.11113334f * fConst0;
		fConst19 = 28.323019f / fConst0;
		fConst20 = 0.11092012f * fConst0;
		fConst21 = 40.316154f / fConst0;
		fConst22 = 0.07792392f * fConst0;
		fConst23 = 40.235577f / fConst0;
		fConst24 = 0.07807997f * fConst0;
		fConst25 = 54.289303f / fConst0;
		fConst26 = 0.057867616f * fConst0;
		fConst27 = 69.03973f / fConst0;
		fConst28 = 0.04550413f * fConst0;
		fConst29 = 1.0f - 44.1f / fConst0;
		fConst30 = 1.0f / fConst0;
		fConst31 = 0.5f * fConst0;
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst33 = fConst32 * std::min<float>(3.4028235e+38f, 1.0f / (fConst32 + 1.0f));
		fConst34 = 2.0f * fConst33;
		float fConst35 = std::floor(0.174713f * fConst0 + 0.5f);
		float fConst36 = fConst35 / fConst0;
		fConst37 = 3.4538777f * fConst36;
		fConst38 = 2.3025851f * fConst36;
		fConst39 = ((6e+03f > (0.49f * fConst0)) ? -1.0f : std::cos(37699.113f / fConst0));
		float fConst40 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst41 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst35 + (-1.0f - fConst40))));
		iConst42 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst40 + -1.0f)));
		float fConst43 = std::floor(0.153129f * fConst0 + 0.5f);
		float fConst44 = fConst43 / fConst0;
		fConst45 = 3.4538777f * fConst44;
		fConst46 = 2.3025851f * fConst44;
		float fConst47 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst48 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst43 + (-1.0f - fConst47))));
		iConst49 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst47 + -1.0f)));
		float fConst50 = std::floor(0.127837f * fConst0 + 0.5f);
		float fConst51 = fConst50 / fConst0;
		fConst52 = 3.4538777f * fConst51;
		fConst53 = 2.3025851f * fConst51;
		float fConst54 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst55 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst50 + (-1.0f - fConst54))));
		iConst56 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst54 + -1.0f)));
		float fConst57 = std::floor(0.125f * fConst0 + 0.5f);
		float fConst58 = fConst57 / fConst0;
		fConst59 = 3.4538777f * fConst58;
		fConst60 = 2.3025851f * fConst58;
		float fConst61 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst62 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst57 + (-1.0f - fConst61))));
		iConst63 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst61 + -1.0f)));
		float fConst64 = std::floor(0.210389f * fConst0 + 0.5f);
		float fConst65 = fConst64 / fConst0;
		fConst66 = 3.4538777f * fConst65;
		fConst67 = 2.3025851f * fConst65;
		float fConst68 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst69 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst64 + (-1.0f - fConst68))));
		iConst70 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst68 + -1.0f)));
		float fConst71 = std::floor(0.192303f * fConst0 + 0.5f);
		float fConst72 = fConst71 / fConst0;
		fConst73 = 3.4538777f * fConst72;
		fConst74 = 2.3025851f * fConst72;
		float fConst75 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst76 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst71 + (-1.0f - fConst75))));
		iConst77 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst75 + -1.0f)));
		float fConst78 = std::floor(0.256891f * fConst0 + 0.5f);
		float fConst79 = fConst78 / fConst0;
		fConst80 = 3.4538777f * fConst79;
		fConst81 = 2.3025851f * fConst79;
		float fConst82 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst83 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst78 + (-1.0f - fConst82))));
		iConst84 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst82 + -1.0f)));
		float fConst85 = std::floor(0.219991f * fConst0 + 0.5f);
		float fConst86 = fConst85 / fConst0;
		fConst87 = 3.4538777f * fConst86;
		fConst88 = 2.3025851f * fConst86;
		float fConst89 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst90 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst85 + (-1.0f - fConst89))));
		iConst91 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst89 + -1.0f)));
	}
	virtual void instanceResetUserInterface() {
		fEntry0 = FAUSTFLOAT(4.4e+02f);
		fHslider0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fEntry1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(0.2f);
		fEntry2 = FAUSTFLOAT(0.0f);
		fEntry3 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
		fHslider4 = FAUSTFLOAT(2.2e+02f);
		fHslider5 = FAUSTFLOAT(0.137f);
		fHslider6 = FAUSTFLOAT(0.6f);
		fHslider7 = FAUSTFLOAT(0.5f);
		fHslider8 = FAUSTFLOAT(0.72f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec16[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec17[l5] = 0.0f;
		}
		IOTA0 = 0;
		for (int l6 = 0; l6 < 8192; l6 = l6 + 1) {
			fVec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec13[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec14[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec12[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec0[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iVec5[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 8192; l13 = l13 + 1) {
			fVec7[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec19[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec20[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec18[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec1[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iVec8[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fVec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 4096; l20 = l20 + 1) {
			fVec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec23[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec24[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec22[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec2[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iVec11[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fVec12[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 4096; l27 = l27 + 1) {
			fVec13[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec27[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec28[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec26[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec3[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			iVec14[l32] = 0;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fVec15[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2048; l34 = l34 + 1) {
			fVec16[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec31[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec32[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec30[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec4[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec5[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			iVec17[l40] = 0;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fVec18[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2048; l42 = l42 + 1) {
			fVec19[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec35[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec36[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec34[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec6[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			iVec20[l47] = 0;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fVec21[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2048; l49 = l49 + 1) {
			fVec22[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec39[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec40[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec38[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec7[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			iVec23[l54] = 0;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fVec24[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 1024; l56 = l56 + 1) {
			fVec25[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec43[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec44[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec42[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec8[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			iVec26[l61] = 0;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fVec27[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 1024; l63 = l63 + 1) {
			fVec28[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec47[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec48[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec46[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec9[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			iVec29[l68] = 0;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fVec30[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 1024; l70 = l70 + 1) {
			fVec31[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec51[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec52[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fRec50[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec10[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			iVec32[l75] = 0;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fVec33[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 512; l77 = l77 + 1) {
			fVec34[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec55[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec56[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec54[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec11[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fVec35[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fVec36[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec58[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fRec64[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec63[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec62[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec61[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec60[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec59[l90] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fVec38[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec68[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			iRec66[l95] = 0;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			iRec67[l96] = 0;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			fRec74[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			fRec73[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 2; l99 = l99 + 1) {
			fRec72[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = l100 + 1) {
			fRec71[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = l101 + 1) {
			fRec70[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = l102 + 1) {
			fRec69[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 8192; l103 = l103 + 1) {
			fVec39[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			fVec40[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = l105 + 1) {
			fRec75[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 8192; l106 = l106 + 1) {
			fVec41[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec86[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = l108 + 1) {
			fVec42[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 2; l109 = l109 + 1) {
			fRec88[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 65536; l110 = l110 + 1) {
			fVec43[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 8192; l111 = l111 + 1) {
			fVec44[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			fRec84[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = l113 + 1) {
			fRec91[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 2; l114 = l114 + 1) {
			fVec45[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 2; l115 = l115 + 1) {
			fRec93[l115] = 0.0f;
		}
		for (int l116 = 0; l116 < 32768; l116 = l116 + 1) {
			fVec46[l116] = 0.0f;
		}
		for (int l117 = 0; l117 < 4096; l117 = l117 + 1) {
			fVec47[l117] = 0.0f;
		}
		for (int l118 = 0; l118 < 2; l118 = l118 + 1) {
			fRec89[l118] = 0.0f;
		}
		for (int l119 = 0; l119 < 2; l119 = l119 + 1) {
			fRec96[l119] = 0.0f;
		}
		for (int l120 = 0; l120 < 2; l120 = l120 + 1) {
			fVec48[l120] = 0.0f;
		}
		for (int l121 = 0; l121 < 2; l121 = l121 + 1) {
			fRec98[l121] = 0.0f;
		}
		for (int l122 = 0; l122 < 32768; l122 = l122 + 1) {
			fVec49[l122] = 0.0f;
		}
		for (int l123 = 0; l123 < 8192; l123 = l123 + 1) {
			fVec50[l123] = 0.0f;
		}
		for (int l124 = 0; l124 < 2; l124 = l124 + 1) {
			fRec94[l124] = 0.0f;
		}
		for (int l125 = 0; l125 < 2; l125 = l125 + 1) {
			fRec101[l125] = 0.0f;
		}
		for (int l126 = 0; l126 < 2; l126 = l126 + 1) {
			fVec51[l126] = 0.0f;
		}
		for (int l127 = 0; l127 < 2; l127 = l127 + 1) {
			fRec103[l127] = 0.0f;
		}
		for (int l128 = 0; l128 < 32768; l128 = l128 + 1) {
			fVec52[l128] = 0.0f;
		}
		for (int l129 = 0; l129 < 4096; l129 = l129 + 1) {
			fVec53[l129] = 0.0f;
		}
		for (int l130 = 0; l130 < 2; l130 = l130 + 1) {
			fRec99[l130] = 0.0f;
		}
		for (int l131 = 0; l131 < 2; l131 = l131 + 1) {
			fRec106[l131] = 0.0f;
		}
		for (int l132 = 0; l132 < 2; l132 = l132 + 1) {
			fVec54[l132] = 0.0f;
		}
		for (int l133 = 0; l133 < 2; l133 = l133 + 1) {
			fRec108[l133] = 0.0f;
		}
		for (int l134 = 0; l134 < 65536; l134 = l134 + 1) {
			fVec55[l134] = 0.0f;
		}
		for (int l135 = 0; l135 < 8192; l135 = l135 + 1) {
			fVec56[l135] = 0.0f;
		}
		for (int l136 = 0; l136 < 2; l136 = l136 + 1) {
			fRec104[l136] = 0.0f;
		}
		for (int l137 = 0; l137 < 2; l137 = l137 + 1) {
			fRec111[l137] = 0.0f;
		}
		for (int l138 = 0; l138 < 2; l138 = l138 + 1) {
			fVec57[l138] = 0.0f;
		}
		for (int l139 = 0; l139 < 2; l139 = l139 + 1) {
			fRec113[l139] = 0.0f;
		}
		for (int l140 = 0; l140 < 65536; l140 = l140 + 1) {
			fVec58[l140] = 0.0f;
		}
		for (int l141 = 0; l141 < 8192; l141 = l141 + 1) {
			fVec59[l141] = 0.0f;
		}
		for (int l142 = 0; l142 < 2; l142 = l142 + 1) {
			fRec109[l142] = 0.0f;
		}
		for (int l143 = 0; l143 < 2; l143 = l143 + 1) {
			fRec116[l143] = 0.0f;
		}
		for (int l144 = 0; l144 < 2; l144 = l144 + 1) {
			fVec60[l144] = 0.0f;
		}
		for (int l145 = 0; l145 < 2; l145 = l145 + 1) {
			fRec118[l145] = 0.0f;
		}
		for (int l146 = 0; l146 < 65536; l146 = l146 + 1) {
			fVec61[l146] = 0.0f;
		}
		for (int l147 = 0; l147 < 8192; l147 = l147 + 1) {
			fVec62[l147] = 0.0f;
		}
		for (int l148 = 0; l148 < 2; l148 = l148 + 1) {
			fRec114[l148] = 0.0f;
		}
		for (int l149 = 0; l149 < 2; l149 = l149 + 1) {
			fRec121[l149] = 0.0f;
		}
		for (int l150 = 0; l150 < 2; l150 = l150 + 1) {
			fVec63[l150] = 0.0f;
		}
		for (int l151 = 0; l151 < 2; l151 = l151 + 1) {
			fRec123[l151] = 0.0f;
		}
		for (int l152 = 0; l152 < 65536; l152 = l152 + 1) {
			fVec64[l152] = 0.0f;
		}
		for (int l153 = 0; l153 < 4096; l153 = l153 + 1) {
			fVec65[l153] = 0.0f;
		}
		for (int l154 = 0; l154 < 2; l154 = l154 + 1) {
			fRec119[l154] = 0.0f;
		}
		for (int l155 = 0; l155 < 2; l155 = l155 + 1) {
			fRec76[l155] = 0.0f;
		}
		for (int l156 = 0; l156 < 2; l156 = l156 + 1) {
			fRec77[l156] = 0.0f;
		}
		for (int l157 = 0; l157 < 2; l157 = l157 + 1) {
			fRec78[l157] = 0.0f;
		}
		for (int l158 = 0; l158 < 2; l158 = l158 + 1) {
			fRec79[l158] = 0.0f;
		}
		for (int l159 = 0; l159 < 2; l159 = l159 + 1) {
			fRec80[l159] = 0.0f;
		}
		for (int l160 = 0; l160 < 2; l160 = l160 + 1) {
			fRec81[l160] = 0.0f;
		}
		for (int l161 = 0; l161 < 2; l161 = l161 + 1) {
			fRec82[l161] = 0.0f;
		}
		for (int l162 = 0; l162 < 2; l162 = l162 + 1) {
			fRec83[l162] = 0.0f;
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
	virtual Ffi_tibet* clone() {
		return new Ffi_tibet();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("tibetanBowl");
		ui_interface->openHorizontalBox("Basic_Parameters");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "tooltip", "Tone frequency");
		ui_interface->declare(&fEntry0, "unit", "Hz");
		ui_interface->addNumEntry("freq", &fEntry0, FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fEntry1, "1", "");
		ui_interface->declare(&fEntry1, "tooltip", "Gain (value between 0 and 1)");
		ui_interface->addNumEntry("gain", &fEntry1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fButton0, "1", "");
		ui_interface->declare(&fButton0, "tooltip", "noteOn = 1, noteOff = 0");
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Physical_and_Nonlinearity");
		ui_interface->openVerticalBox("Nonlinear_Filter_Parameters");
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "tooltip", "Frequency of the sine wave for the modulation of theta (works if Modulation Type=3)");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Modulation_Frequency", &fHslider4, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fEntry3, "3", "");
		ui_interface->declare(&fEntry3, "tooltip", "0=theta is modulated by the incoming signal; 1=theta is modulated by the averaged incoming signal; 2=theta is modulated by the squared incoming signal; 3=theta is modulated by a sine wave of frequency freqMod; 4=theta is modulated by a sine wave of frequency freq;");
		ui_interface->addNumEntry("Modulation_Type", &fEntry3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "tooltip", "Nonlinearity factor (value between 0 and 1)");
		ui_interface->addHorizontalSlider("Nonlinearity", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Physical_Parameters");
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Base_Gain", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "tooltip", "Bow pressure on the instrument (Value between 0 and 1)");
		ui_interface->addHorizontalSlider("Bow_Pressure", &fHslider2, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fEntry2, "2", "");
		ui_interface->declare(&fEntry2, "tooltip", "0=Bow; 1=Strike");
		ui_interface->addNumEntry("Excitation_Selector", &fEntry2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Integration_Constant", &fHslider0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Reverb");
		ui_interface->addHorizontalSlider("reverbGain", &fHslider5, FAUSTFLOAT(0.137f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("roomSize", &fHslider8, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Spat");
		ui_interface->addHorizontalSlider("pan angle", &fHslider6, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("spatial width", &fHslider7, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fEntry0);
		float fSlow1 = fConst1 * fSlow0;
		float fSlow2 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::cos(fSlow1));
		float fSlow3 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::sin(fSlow1));
		int iSlow4 = fSlow3 > fSlow2;
		float fSlow5 = std::max<float>(((iSlow4) ? fSlow2 : fSlow3), 1.4210855e-14f);
		float fSlow6 = std::max<float>(((iSlow4) ? fSlow3 : fSlow2), 1.4210855e-14f);
		float fSlow7 = std::min<float>(3.4028235e+38f, 1.0f / fSlow6);
		float fSlow8 = std::sqrt(fSlow7 * fSlow5);
		float fSlow9 = fSlow7 * std::min<float>(3.4028235e+38f, 1.0f / fSlow8);
		float fSlow10 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow9), 0.0f));
		float fSlow11 = std::min<float>(3.4028235e+38f, 1.0f / fSlow10);
		float fSlow12 = fSlow8 * fSlow10;
		float fSlow13 = fSlow9 * (fConst5 + fSlow5);
		float fSlow14 = float(fHslider0);
		float fSlow15 = 0.1f * float(fHslider1) + 0.9f;
		float fSlow16 = float(fButton0);
		int iSlow17 = fSlow16 == 0.0f;
		float fSlow18 = float(fSlow16 > 0.0f);
		float fSlow19 = 0.1f * float(fEntry1) + 0.03f;
		float fSlow20 = 1e+01f - 9.0f * float(fHslider2);
		float fSlow21 = float(fEntry2);
		float fSlow22 = 0.083333336f * (fSlow21 + -1.0f);
		float fSlow23 = 1.1900357f * fSlow21;
		int iSlow24 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst8 / fSlow0)));
		float fSlow25 = fSlow6 * fSlow8;
		float fSlow26 = float(1 - 2 * iSlow4);
		float fSlow27 = fSlow9 * fSlow11;
		float fSlow28 = fConst9 * fSlow0;
		float fSlow29 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::cos(fSlow28));
		float fSlow30 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::sin(fSlow28));
		int iSlow31 = fSlow30 > fSlow29;
		float fSlow32 = std::max<float>(((iSlow31) ? fSlow29 : fSlow30), 1.4210855e-14f);
		float fSlow33 = std::max<float>(((iSlow31) ? fSlow30 : fSlow29), 1.4210855e-14f);
		float fSlow34 = std::min<float>(3.4028235e+38f, 1.0f / fSlow33);
		float fSlow35 = std::sqrt(fSlow34 * fSlow32);
		float fSlow36 = fSlow34 * std::min<float>(3.4028235e+38f, 1.0f / fSlow35);
		float fSlow37 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow36), 0.0f));
		float fSlow38 = std::min<float>(3.4028235e+38f, 1.0f / fSlow37);
		float fSlow39 = fSlow35 * fSlow37;
		float fSlow40 = fSlow36 * (fConst5 + fSlow32);
		int iSlow41 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst10 / fSlow0)));
		float fSlow42 = fSlow33 * fSlow35;
		float fSlow43 = float(1 - 2 * iSlow31);
		float fSlow44 = fSlow36 * fSlow38;
		float fSlow45 = fConst11 * fSlow0;
		float fSlow46 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::cos(fSlow45));
		float fSlow47 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::sin(fSlow45));
		int iSlow48 = fSlow47 > fSlow46;
		float fSlow49 = std::max<float>(((iSlow48) ? fSlow46 : fSlow47), 1.4210855e-14f);
		float fSlow50 = std::max<float>(((iSlow48) ? fSlow47 : fSlow46), 1.4210855e-14f);
		float fSlow51 = std::min<float>(3.4028235e+38f, 1.0f / fSlow50);
		float fSlow52 = std::sqrt(fSlow51 * fSlow49);
		float fSlow53 = fSlow51 * std::min<float>(3.4028235e+38f, 1.0f / fSlow52);
		float fSlow54 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow53), 0.0f));
		float fSlow55 = std::min<float>(3.4028235e+38f, 1.0f / fSlow54);
		float fSlow56 = fSlow52 * fSlow54;
		float fSlow57 = fSlow53 * (fConst5 + fSlow49);
		float fSlow58 = 1.0914886f * fSlow21;
		int iSlow59 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst12 / fSlow0)));
		float fSlow60 = fSlow50 * fSlow52;
		float fSlow61 = float(1 - 2 * iSlow48);
		float fSlow62 = fSlow53 * fSlow55;
		float fSlow63 = fConst13 * fSlow0;
		float fSlow64 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::cos(fSlow63));
		float fSlow65 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::sin(fSlow63));
		int iSlow66 = fSlow65 > fSlow64;
		float fSlow67 = std::max<float>(((iSlow66) ? fSlow64 : fSlow65), 1.4210855e-14f);
		float fSlow68 = std::max<float>(((iSlow66) ? fSlow65 : fSlow64), 1.4210855e-14f);
		float fSlow69 = std::min<float>(3.4028235e+38f, 1.0f / fSlow68);
		float fSlow70 = std::sqrt(fSlow69 * fSlow67);
		float fSlow71 = fSlow69 * std::min<float>(3.4028235e+38f, 1.0f / fSlow70);
		float fSlow72 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow71), 0.0f));
		float fSlow73 = std::min<float>(3.4028235e+38f, 1.0f / fSlow72);
		float fSlow74 = fSlow70 * fSlow72;
		float fSlow75 = fSlow71 * (fConst5 + fSlow67);
		int iSlow76 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst14 / fSlow0)));
		float fSlow77 = fSlow68 * fSlow70;
		float fSlow78 = float(1 - 2 * iSlow66);
		float fSlow79 = fSlow71 * fSlow73;
		float fSlow80 = fConst15 * fSlow0;
		float fSlow81 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::cos(fSlow80));
		float fSlow82 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::sin(fSlow80));
		int iSlow83 = fSlow82 > fSlow81;
		float fSlow84 = std::max<float>(((iSlow83) ? fSlow81 : fSlow82), 1.4210855e-14f);
		float fSlow85 = std::max<float>(((iSlow83) ? fSlow82 : fSlow81), 1.4210855e-14f);
		float fSlow86 = std::min<float>(3.4028235e+38f, 1.0f / fSlow85);
		float fSlow87 = std::sqrt(fSlow86 * fSlow84);
		float fSlow88 = fSlow86 * std::min<float>(3.4028235e+38f, 1.0f / fSlow87);
		float fSlow89 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow88), 0.0f));
		float fSlow90 = std::min<float>(3.4028235e+38f, 1.0f / fSlow89);
		float fSlow91 = fSlow87 * fSlow89;
		float fSlow92 = fSlow88 * (fConst5 + fSlow84);
		float fSlow93 = 4.2995043f * fSlow21;
		int iSlow94 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst16 / fSlow0)));
		float fSlow95 = fSlow85 * fSlow87;
		float fSlow96 = float(1 - 2 * iSlow83);
		float fSlow97 = fSlow88 * fSlow90;
		float fSlow98 = fConst17 * fSlow0;
		float fSlow99 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::cos(fSlow98));
		float fSlow100 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::sin(fSlow98));
		int iSlow101 = fSlow100 > fSlow99;
		float fSlow102 = std::max<float>(((iSlow101) ? fSlow99 : fSlow100), 1.4210855e-14f);
		float fSlow103 = std::max<float>(((iSlow101) ? fSlow100 : fSlow99), 1.4210855e-14f);
		float fSlow104 = std::min<float>(3.4028235e+38f, 1.0f / fSlow103);
		float fSlow105 = std::sqrt(fSlow104 * fSlow102);
		float fSlow106 = fSlow104 * std::min<float>(3.4028235e+38f, 1.0f / fSlow105);
		float fSlow107 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow106), 0.0f));
		float fSlow108 = std::min<float>(3.4028235e+38f, 1.0f / fSlow107);
		float fSlow109 = fSlow105 * fSlow107;
		float fSlow110 = fSlow106 * (fConst5 + fSlow102);
		float fSlow111 = 4.0063033f * fSlow21;
		int iSlow112 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst18 / fSlow0)));
		float fSlow113 = fSlow103 * fSlow105;
		float fSlow114 = float(1 - 2 * iSlow101);
		float fSlow115 = fSlow106 * fSlow108;
		float fSlow116 = fConst19 * fSlow0;
		float fSlow117 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::cos(fSlow116));
		float fSlow118 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::sin(fSlow116));
		int iSlow119 = fSlow118 > fSlow117;
		float fSlow120 = std::max<float>(((iSlow119) ? fSlow117 : fSlow118), 1.4210855e-14f);
		float fSlow121 = std::max<float>(((iSlow119) ? fSlow118 : fSlow117), 1.4210855e-14f);
		float fSlow122 = std::min<float>(3.4028235e+38f, 1.0f / fSlow121);
		float fSlow123 = std::sqrt(fSlow122 * fSlow120);
		float fSlow124 = fSlow122 * std::min<float>(3.4028235e+38f, 1.0f / fSlow123);
		float fSlow125 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow124), 0.0f));
		float fSlow126 = std::min<float>(3.4028235e+38f, 1.0f / fSlow125);
		float fSlow127 = fSlow123 * fSlow125;
		float fSlow128 = fSlow124 * (fConst5 + fSlow120);
		int iSlow129 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst20 / fSlow0)));
		float fSlow130 = fSlow121 * fSlow123;
		float fSlow131 = float(1 - 2 * iSlow119);
		float fSlow132 = fSlow124 * fSlow126;
		float fSlow133 = fConst21 * fSlow0;
		float fSlow134 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::cos(fSlow133));
		float fSlow135 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::sin(fSlow133));
		int iSlow136 = fSlow135 > fSlow134;
		float fSlow137 = std::max<float>(((iSlow136) ? fSlow134 : fSlow135), 1.4210855e-14f);
		float fSlow138 = std::max<float>(((iSlow136) ? fSlow135 : fSlow134), 1.4210855e-14f);
		float fSlow139 = std::min<float>(3.4028235e+38f, 1.0f / fSlow138);
		float fSlow140 = std::sqrt(fSlow139 * fSlow137);
		float fSlow141 = fSlow139 * std::min<float>(3.4028235e+38f, 1.0f / fSlow140);
		float fSlow142 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow141), 0.0f));
		float fSlow143 = std::min<float>(3.4028235e+38f, 1.0f / fSlow142);
		float fSlow144 = fSlow140 * fSlow142;
		float fSlow145 = fSlow141 * (fConst5 + fSlow137);
		float fSlow146 = 0.7063034f * fSlow21;
		int iSlow147 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst22 / fSlow0)));
		float fSlow148 = fSlow138 * fSlow140;
		float fSlow149 = float(1 - 2 * iSlow136);
		float fSlow150 = fSlow141 * fSlow143;
		float fSlow151 = fConst23 * fSlow0;
		float fSlow152 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::cos(fSlow151));
		float fSlow153 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::sin(fSlow151));
		int iSlow154 = fSlow153 > fSlow152;
		float fSlow155 = std::max<float>(((iSlow154) ? fSlow152 : fSlow153), 1.4210855e-14f);
		float fSlow156 = std::max<float>(((iSlow154) ? fSlow153 : fSlow152), 1.4210855e-14f);
		float fSlow157 = std::min<float>(3.4028235e+38f, 1.0f / fSlow156);
		float fSlow158 = std::sqrt(fSlow157 * fSlow155);
		float fSlow159 = fSlow157 * std::min<float>(3.4028235e+38f, 1.0f / fSlow158);
		float fSlow160 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow159), 0.0f));
		float fSlow161 = std::min<float>(3.4028235e+38f, 1.0f / fSlow160);
		float fSlow162 = fSlow158 * fSlow160;
		float fSlow163 = fSlow159 * (fConst5 + fSlow155);
		int iSlow164 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst24 / fSlow0)));
		float fSlow165 = fSlow156 * fSlow158;
		float fSlow166 = float(1 - 2 * iSlow154);
		float fSlow167 = fSlow159 * fSlow161;
		float fSlow168 = fConst25 * fSlow0;
		float fSlow169 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::cos(fSlow168));
		float fSlow170 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::sin(fSlow168));
		int iSlow171 = fSlow170 > fSlow169;
		float fSlow172 = std::max<float>(((iSlow171) ? fSlow169 : fSlow170), 1.4210855e-14f);
		float fSlow173 = std::max<float>(((iSlow171) ? fSlow170 : fSlow169), 1.4210855e-14f);
		float fSlow174 = std::min<float>(3.4028235e+38f, 1.0f / fSlow173);
		float fSlow175 = std::sqrt(fSlow174 * fSlow172);
		float fSlow176 = fSlow174 * std::min<float>(3.4028235e+38f, 1.0f / fSlow175);
		float fSlow177 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow176), 0.0f));
		float fSlow178 = std::min<float>(3.4028235e+38f, 1.0f / fSlow177);
		float fSlow179 = fSlow175 * fSlow177;
		float fSlow180 = fSlow176 * (fConst5 + fSlow172);
		float fSlow181 = 5.7063036f * fSlow21;
		int iSlow182 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst26 / fSlow0)));
		float fSlow183 = fSlow173 * fSlow175;
		float fSlow184 = float(1 - 2 * iSlow171);
		float fSlow185 = fSlow176 * fSlow178;
		float fSlow186 = fConst27 * fSlow0;
		float fSlow187 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::cos(fSlow186));
		float fSlow188 = fConst4 + fConst3 * Ffi_tibet_faustpower2_f(std::sin(fSlow186));
		int iSlow189 = fSlow188 > fSlow187;
		float fSlow190 = std::max<float>(((iSlow189) ? fSlow187 : fSlow188), 1.4210855e-14f);
		float fSlow191 = std::max<float>(((iSlow189) ? fSlow188 : fSlow187), 1.4210855e-14f);
		float fSlow192 = std::min<float>(3.4028235e+38f, 1.0f / fSlow191);
		float fSlow193 = std::sqrt(fSlow192 * fSlow190);
		float fSlow194 = fSlow192 * std::min<float>(3.4028235e+38f, 1.0f / fSlow193);
		float fSlow195 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow194), 0.0f));
		float fSlow196 = std::min<float>(3.4028235e+38f, 1.0f / fSlow195);
		float fSlow197 = fSlow193 * fSlow195;
		float fSlow198 = fSlow194 * (fConst5 + fSlow190);
		int iSlow199 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst28 / fSlow0)));
		float fSlow200 = fSlow191 * fSlow193;
		float fSlow201 = float(1 - 2 * iSlow189);
		float fSlow202 = fSlow194 * fSlow196;
		float fSlow203 = float(fEntry3);
		float fSlow204 = float(fSlow203 == 2.0f);
		float fSlow205 = float(fSlow203 == 0.0f);
		float fSlow206 = 1.5707964f * float(fSlow203 == 1.0f);
		float fSlow207 = float(fHslider3);
		float fSlow208 = 3.1415927f * fSlow204;
		float fSlow209 = 3.1415927f * fSlow205;
		float fSlow210 = float(fSlow203 < 3.0f);
		float fSlow211 = float(fHslider4);
		float fSlow212 = float(fSlow203 != 4.0f);
		float fSlow213 = fSlow0 * float(fSlow203 == 4.0f);
		float fSlow214 = float(fSlow203 >= 3.0f);
		float fSlow215 = float(fHslider5);
		float fSlow216 = float(fHslider6);
		float fSlow217 = 1.0f - fSlow216;
		int iSlow218 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst31 * (float(fHslider7) / fSlow0))));
		float fSlow219 = 0.3f * fSlow216;
		float fSlow220 = float(fHslider8);
		float fSlow221 = std::exp(-(fConst37 / fSlow220));
		float fSlow222 = std::exp(-(fConst38 / fSlow220)) / fSlow221 + -1.0f;
		float fSlow223 = Ffi_tibet_faustpower2_f(fSlow221);
		float fSlow224 = 1.0f - fSlow223 * fConst39;
		float fSlow225 = 1.0f - fSlow223;
		float fSlow226 = 1.0f / fSlow225 * fSlow224 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_tibet_faustpower2_f(fSlow225) * Ffi_tibet_faustpower2_f(fSlow224) + -1.0f));
		float fSlow227 = 0.3f * fSlow217;
		float fSlow228 = std::exp(-(fConst45 / fSlow220));
		float fSlow229 = std::exp(-(fConst46 / fSlow220)) / fSlow228 + -1.0f;
		float fSlow230 = Ffi_tibet_faustpower2_f(fSlow228);
		float fSlow231 = 1.0f - fSlow230 * fConst39;
		float fSlow232 = 1.0f - fSlow230;
		float fSlow233 = 1.0f / fSlow232 * fSlow231 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_tibet_faustpower2_f(fSlow232) * Ffi_tibet_faustpower2_f(fSlow231) + -1.0f));
		float fSlow234 = std::exp(-(fConst52 / fSlow220));
		float fSlow235 = std::exp(-(fConst53 / fSlow220)) / fSlow234 + -1.0f;
		float fSlow236 = Ffi_tibet_faustpower2_f(fSlow234);
		float fSlow237 = 1.0f - fSlow236 * fConst39;
		float fSlow238 = 1.0f - fSlow236;
		float fSlow239 = 1.0f / fSlow238 * fSlow237 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_tibet_faustpower2_f(fSlow238) * Ffi_tibet_faustpower2_f(fSlow237) + -1.0f));
		float fSlow240 = std::exp(-(fConst59 / fSlow220));
		float fSlow241 = std::exp(-(fConst60 / fSlow220)) / fSlow240 + -1.0f;
		float fSlow242 = Ffi_tibet_faustpower2_f(fSlow240);
		float fSlow243 = 1.0f - fSlow242 * fConst39;
		float fSlow244 = 1.0f - fSlow242;
		float fSlow245 = 1.0f / fSlow244 * fSlow243 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_tibet_faustpower2_f(fSlow244) * Ffi_tibet_faustpower2_f(fSlow243) + -1.0f));
		float fSlow246 = std::exp(-(fConst66 / fSlow220));
		float fSlow247 = std::exp(-(fConst67 / fSlow220)) / fSlow246 + -1.0f;
		float fSlow248 = Ffi_tibet_faustpower2_f(fSlow246);
		float fSlow249 = 1.0f - fSlow248 * fConst39;
		float fSlow250 = 1.0f - fSlow248;
		float fSlow251 = 1.0f / fSlow250 * fSlow249 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_tibet_faustpower2_f(fSlow250) * Ffi_tibet_faustpower2_f(fSlow249) + -1.0f));
		float fSlow252 = std::exp(-(fConst73 / fSlow220));
		float fSlow253 = std::exp(-(fConst74 / fSlow220)) / fSlow252 + -1.0f;
		float fSlow254 = Ffi_tibet_faustpower2_f(fSlow252);
		float fSlow255 = 1.0f - fSlow254 * fConst39;
		float fSlow256 = 1.0f - fSlow254;
		float fSlow257 = 1.0f / fSlow256 * fSlow255 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_tibet_faustpower2_f(fSlow256) * Ffi_tibet_faustpower2_f(fSlow255) + -1.0f));
		float fSlow258 = std::exp(-(fConst80 / fSlow220));
		float fSlow259 = std::exp(-(fConst81 / fSlow220)) / fSlow258 + -1.0f;
		float fSlow260 = Ffi_tibet_faustpower2_f(fSlow258);
		float fSlow261 = 1.0f - fSlow260 * fConst39;
		float fSlow262 = 1.0f - fSlow260;
		float fSlow263 = 1.0f / fSlow262 * fSlow261 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_tibet_faustpower2_f(fSlow262) * Ffi_tibet_faustpower2_f(fSlow261) + -1.0f));
		float fSlow264 = std::exp(-(fConst87 / fSlow220));
		float fSlow265 = std::exp(-(fConst88 / fSlow220)) / fSlow264 + -1.0f;
		float fSlow266 = Ffi_tibet_faustpower2_f(fSlow264);
		float fSlow267 = 1.0f - fSlow266 * fConst39;
		float fSlow268 = 1.0f - fSlow266;
		float fSlow269 = 1.0f / fSlow268 * fSlow267 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_tibet_faustpower2_f(fSlow268) * Ffi_tibet_faustpower2_f(fSlow267) + -1.0f));
		float fSlow270 = 0.525f / std::sqrt(2.0f * fSlow220);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = iSlow4;
			iVec1[0] = 1;
			int iTemp0 = iSlow4 != iVec0[1];
			fVec2[0] = fSlow11;
			float fTemp1 = ((iTemp0) ? -(fSlow12 * fRec13[1] * fVec2[1]) : fRec14[1]);
			float fTemp2 = ((iTemp0) ? -(fSlow12 * fVec2[1] * fRec14[1]) : fRec13[1]);
			fVec3[0] = fSlow16;
			iRec16[0] = iSlow17 * (iRec16[1] + 1);
			fRec17[0] = fSlow18 + fRec17[1] * float(fVec3[1] >= fSlow16);
			float fTemp3 = fSlow19 * std::max<float>(0.0f, std::min<float>(fConst7 * fRec17[0], 1.0f) * (1.0f - fConst6 * float(iRec16[0]))) - fSlow15 * (fRec0[1] + fRec2[1] + fRec4[1] + fRec6[1] + fRec8[1] + fRec10[1] + fRec1[1] + fRec3[1] + fRec5[1] + fRec7[1] + fRec9[1] + fRec11[1]) - fSlow14;
			float fTemp4 = std::pow(std::fabs(fSlow20 * fTemp3) + 0.75f, -4.0f);
			float fTemp5 = fSlow22 * fTemp3 * (float(fTemp4 > 1.0f) + fTemp4 * float(fTemp4 <= 1.0f));
			fVec4[IOTA0 & 8191] = fSlow23 + (fRec12[1] - fTemp5);
			float fTemp6 = fSlow25 * (0.999926f * fVec4[(IOTA0 - iSlow24) & 8191] * fSlow10 - (fSlow13 * fTemp2 + fTemp1));
			fRec13[0] = fSlow26 * (fTemp2 + 0.5f * fTemp6);
			float fTemp7 = fTemp2 + 0.25f * fTemp6;
			fRec14[0] = fSlow26 * (fTemp1 + 2.0f * fSlow8 * fTemp7);
			float fRec15 = fConst5 * fSlow27 * fTemp7;
			fRec12[0] = fRec15;
			fRec0[0] = fRec12[0];
			iVec5[0] = iSlow31;
			int iTemp8 = iSlow31 != iVec5[1];
			fVec6[0] = fSlow38;
			float fTemp9 = ((iTemp8) ? -(fSlow39 * fRec19[1] * fVec6[1]) : fRec20[1]);
			float fTemp10 = ((iTemp8) ? -(fSlow39 * fVec6[1] * fRec20[1]) : fRec19[1]);
			fVec7[IOTA0 & 8191] = fSlow23 + (fRec18[1] - fTemp5);
			float fTemp11 = fSlow42 * (0.999926f * fVec7[(IOTA0 - iSlow41) & 8191] * fSlow37 - (fSlow40 * fTemp10 + fTemp9));
			fRec19[0] = fSlow43 * (fTemp10 + 0.5f * fTemp11);
			float fTemp12 = fTemp10 + 0.25f * fTemp11;
			fRec20[0] = fSlow43 * (fTemp9 + 2.0f * fSlow35 * fTemp12);
			float fRec21 = fConst5 * fSlow44 * fTemp12;
			fRec18[0] = fRec21;
			fRec1[0] = fRec18[0];
			iVec8[0] = iSlow48;
			int iTemp13 = iSlow48 != iVec8[1];
			fVec9[0] = fSlow55;
			float fTemp14 = ((iTemp13) ? -(fSlow56 * fRec23[1] * fVec9[1]) : fRec24[1]);
			float fTemp15 = ((iTemp13) ? -(fSlow56 * fVec9[1] * fRec24[1]) : fRec23[1]);
			fVec10[IOTA0 & 4095] = fSlow58 + (fRec22[1] - fTemp5);
			float fTemp16 = fSlow60 * (0.9999828f * fVec10[(IOTA0 - iSlow59) & 4095] * fSlow54 - (fSlow57 * fTemp15 + fTemp14));
			fRec23[0] = fSlow61 * (fTemp15 + 0.5f * fTemp16);
			float fTemp17 = fTemp15 + 0.25f * fTemp16;
			fRec24[0] = fSlow61 * (fTemp14 + 2.0f * fSlow52 * fTemp17);
			float fRec25 = fConst5 * fSlow62 * fTemp17;
			fRec22[0] = fRec25;
			fRec2[0] = fRec22[0];
			iVec11[0] = iSlow66;
			int iTemp18 = iSlow66 != iVec11[1];
			fVec12[0] = fSlow73;
			float fTemp19 = ((iTemp18) ? -(fSlow74 * fRec27[1] * fVec12[1]) : fRec28[1]);
			float fTemp20 = ((iTemp18) ? -(fSlow74 * fVec12[1] * fRec28[1]) : fRec27[1]);
			fVec13[IOTA0 & 4095] = fSlow58 + (fRec26[1] - fTemp5);
			float fTemp21 = fSlow77 * (0.9999828f * fVec13[(IOTA0 - iSlow76) & 4095] * fSlow72 - (fSlow75 * fTemp20 + fTemp19));
			fRec27[0] = fSlow78 * (fTemp20 + 0.5f * fTemp21);
			float fTemp22 = fTemp20 + 0.25f * fTemp21;
			fRec28[0] = fSlow78 * (fTemp19 + 2.0f * fSlow70 * fTemp22);
			float fRec29 = fConst5 * fSlow79 * fTemp22;
			fRec26[0] = fRec29;
			fRec3[0] = fRec26[0];
			iVec14[0] = iSlow83;
			int iTemp23 = iSlow83 != iVec14[1];
			fVec15[0] = fSlow90;
			float fTemp24 = ((iTemp23) ? -(fSlow91 * fRec31[1] * fVec15[1]) : fRec32[1]);
			float fTemp25 = ((iTemp23) ? -(fSlow91 * fVec15[1] * fRec32[1]) : fRec31[1]);
			fVec16[IOTA0 & 2047] = fSlow93 + (fRec30[1] - fTemp5);
			float fTemp26 = fSlow95 * (fVec16[(IOTA0 - iSlow94) & 2047] * fSlow89 - (fSlow92 * fTemp25 + fTemp24));
			fRec31[0] = fSlow96 * (fTemp25 + 0.5f * fTemp26);
			float fTemp27 = fTemp25 + 0.25f * fTemp26;
			fRec32[0] = fSlow96 * (fTemp24 + 2.0f * fSlow87 * fTemp27);
			float fRec33 = fConst5 * fSlow97 * fTemp27;
			fRec30[0] = fRec33;
			fRec4[0] = fRec30[0];
			fRec5[0] = fRec30[0];
			iVec17[0] = iSlow101;
			int iTemp28 = iSlow101 != iVec17[1];
			fVec18[0] = fSlow108;
			float fTemp29 = ((iTemp28) ? -(fSlow109 * fRec35[1] * fVec18[1]) : fRec36[1]);
			float fTemp30 = ((iTemp28) ? -(fSlow109 * fVec18[1] * fRec36[1]) : fRec35[1]);
			fVec19[IOTA0 & 2047] = fSlow111 + (fRec34[1] - fTemp5);
			float fTemp31 = fSlow113 * (fVec19[(IOTA0 - iSlow112) & 2047] * fSlow107 - (fSlow110 * fTemp30 + fTemp29));
			fRec35[0] = fSlow114 * (fTemp30 + 0.5f * fTemp31);
			float fTemp32 = fTemp30 + 0.25f * fTemp31;
			fRec36[0] = fSlow114 * (fTemp29 + 2.0f * fSlow105 * fTemp32);
			float fRec37 = fConst5 * fSlow115 * fTemp32;
			fRec34[0] = fRec37;
			fRec6[0] = fRec34[0];
			iVec20[0] = iSlow119;
			int iTemp33 = iSlow119 != iVec20[1];
			fVec21[0] = fSlow126;
			float fTemp34 = ((iTemp33) ? -(fSlow127 * fRec39[1] * fVec21[1]) : fRec40[1]);
			float fTemp35 = ((iTemp33) ? -(fSlow127 * fVec21[1] * fRec40[1]) : fRec39[1]);
			fVec22[IOTA0 & 2047] = fSlow111 + (fRec38[1] - fTemp5);
			float fTemp36 = fSlow130 * (fVec22[(IOTA0 - iSlow129) & 2047] * fSlow125 - (fSlow128 * fTemp35 + fTemp34));
			fRec39[0] = fSlow131 * (fTemp35 + 0.5f * fTemp36);
			float fTemp37 = fTemp35 + 0.25f * fTemp36;
			fRec40[0] = fSlow131 * (fTemp34 + 2.0f * fSlow123 * fTemp37);
			float fRec41 = fConst5 * fSlow132 * fTemp37;
			fRec38[0] = fRec41;
			fRec7[0] = fRec38[0];
			iVec23[0] = iSlow136;
			int iTemp38 = iSlow136 != iVec23[1];
			fVec24[0] = fSlow143;
			float fTemp39 = ((iTemp38) ? -(fSlow144 * fRec43[1] * fVec24[1]) : fRec44[1]);
			float fTemp40 = ((iTemp38) ? -(fSlow144 * fVec24[1] * fRec44[1]) : fRec43[1]);
			fVec25[IOTA0 & 1023] = fSlow146 + (fRec42[1] - fTemp5);
			float fTemp41 = fSlow148 * (0.9999655f * fVec25[(IOTA0 - iSlow147) & 1023] * fSlow142 - (fSlow145 * fTemp40 + fTemp39));
			fRec43[0] = fSlow149 * (fTemp40 + 0.5f * fTemp41);
			float fTemp42 = fTemp40 + 0.25f * fTemp41;
			fRec44[0] = fSlow149 * (fTemp39 + 2.0f * fSlow140 * fTemp42);
			float fRec45 = fConst5 * fSlow150 * fTemp42;
			fRec42[0] = fRec45;
			fRec8[0] = fRec42[0];
			iVec26[0] = iSlow154;
			int iTemp43 = iSlow154 != iVec26[1];
			fVec27[0] = fSlow161;
			float fTemp44 = ((iTemp43) ? -(fSlow162 * fRec47[1] * fVec27[1]) : fRec48[1]);
			float fTemp45 = ((iTemp43) ? -(fSlow162 * fVec27[1] * fRec48[1]) : fRec47[1]);
			fVec28[IOTA0 & 1023] = fSlow146 + (fRec46[1] - fTemp5);
			float fTemp46 = fSlow165 * (0.9999655f * fVec28[(IOTA0 - iSlow164) & 1023] * fSlow160 - (fSlow163 * fTemp45 + fTemp44));
			fRec47[0] = fSlow166 * (fTemp45 + 0.5f * fTemp46);
			float fTemp47 = fTemp45 + 0.25f * fTemp46;
			fRec48[0] = fSlow166 * (fTemp44 + 2.0f * fSlow158 * fTemp47);
			float fRec49 = fConst5 * fSlow167 * fTemp47;
			fRec46[0] = fRec49;
			fRec9[0] = fRec46[0];
			iVec29[0] = iSlow171;
			int iTemp48 = iSlow171 != iVec29[1];
			fVec30[0] = fSlow178;
			float fTemp49 = ((iTemp48) ? -(fSlow179 * fRec51[1] * fVec30[1]) : fRec52[1]);
			float fTemp50 = ((iTemp48) ? -(fSlow179 * fVec30[1] * fRec52[1]) : fRec51[1]);
			fVec31[IOTA0 & 1023] = fSlow181 + (fRec50[1] - fTemp5);
			float fTemp51 = fSlow183 * (fVec31[(IOTA0 - iSlow182) & 1023] * fSlow177 - (fSlow180 * fTemp50 + fTemp49));
			fRec51[0] = fSlow184 * (fTemp50 + 0.5f * fTemp51);
			float fTemp52 = fTemp50 + 0.25f * fTemp51;
			fRec52[0] = fSlow184 * (fTemp49 + 2.0f * fSlow175 * fTemp52);
			float fRec53 = fConst5 * fSlow185 * fTemp52;
			fRec50[0] = fRec53;
			fRec10[0] = fRec50[0];
			iVec32[0] = iSlow189;
			int iTemp53 = iSlow189 != iVec32[1];
			fVec33[0] = fSlow196;
			float fTemp54 = ((iTemp53) ? -(fSlow197 * fRec55[1] * fVec33[1]) : fRec56[1]);
			float fTemp55 = ((iTemp53) ? -(fSlow197 * fVec33[1] * fRec56[1]) : fRec55[1]);
			fVec34[IOTA0 & 511] = fSlow181 + (fRec54[1] - fTemp5);
			float fTemp56 = fSlow200 * (fVec34[(IOTA0 - iSlow199) & 511] * fSlow195 - (fSlow198 * fTemp55 + fTemp54));
			fRec55[0] = fSlow201 * (fTemp55 + 0.5f * fTemp56);
			float fTemp57 = fTemp55 + 0.25f * fTemp56;
			fRec56[0] = fSlow201 * (fTemp54 + 2.0f * fSlow193 * fTemp57);
			float fRec57 = fConst5 * fSlow202 * fTemp57;
			fRec54[0] = fRec57;
			fRec11[0] = fRec54[0];
			float fTemp58 = fRec11[0] + fRec9[0] + fRec7[0] + fRec5[0] + fRec3[0] + fRec0[0] + fRec2[0] + fRec4[0] + fRec6[0] + fRec8[0] + fRec10[0] + fRec1[0];
			fVec35[0] = fTemp58;
			float fTemp59 = fSlow206 * (fTemp58 + fVec35[1]);
			fVec36[0] = fSlow207;
			fRec58[0] = fConst29 * (std::min<float>(3.4028235e+38f, fVec36[1] - fSlow207) + fRec58[1]);
			float fTemp60 = fSlow207 + fRec58[0];
			float fTemp61 = fTemp60 * (fTemp59 + 3.1415927f * fTemp58 * (fSlow205 + fSlow204 * fTemp58));
			float fTemp62 = fTemp60 * (fSlow209 * fTemp58 + fTemp59 + fSlow208 * Ffi_tibet_faustpower2_f(fTemp58));
			float fTemp63 = std::sin(fTemp62);
			float fTemp64 = std::cos(fTemp62);
			float fTemp65 = fTemp58 * fTemp64 - fTemp63 * fRec59[1];
			float fTemp66 = fTemp64 * fTemp65 - fTemp63 * fRec60[1];
			float fTemp67 = fTemp64 * fTemp66 - fTemp63 * fRec61[1];
			float fTemp68 = fTemp64 * fTemp67 - fTemp63 * fRec62[1];
			float fTemp69 = fTemp64 * fTemp68 - fTemp63 * fRec63[1];
			fRec64[0] = fTemp64 * fTemp69 - fTemp63 * fRec64[1];
			fRec63[0] = fTemp63 * fTemp69 + fTemp64 * fRec64[1];
			fRec62[0] = fTemp63 * fTemp68 + fTemp64 * fRec63[1];
			fRec61[0] = fTemp63 * fTemp67 + fTemp64 * fRec62[1];
			fRec60[0] = fTemp63 * fTemp66 + fTemp64 * fRec61[1];
			fRec59[0] = fTemp63 * fTemp65 + fTemp64 * fRec60[1];
			float fTemp70 = fTemp58 * (1.0f - fRec58[0] - fSlow207);
			int iTemp71 = 1 - iVec1[1];
			fVec38[0] = fSlow211;
			fRec68[0] = fConst29 * (std::min<float>(3.4028235e+38f, fVec38[1] - fSlow211) + fRec68[1]);
			float fTemp72 = fConst30 * (fSlow213 + fSlow212 * (fSlow211 + fRec68[0]));
			float fTemp73 = 1.0737418e+09f * (fTemp72 - std::rint(fTemp72));
			float fTemp74 = std::floor(fTemp73);
			int iTemp75 = iRec67[1] + int(16777216.0f * (fTemp73 - fTemp74));
			iRec66[0] = ((iTemp71) ? 0 : (iRec66[1] + int(fTemp74) + (iTemp75 >> 24)) & 1073741823);
			iRec67[0] = ((iTemp71) ? 0 : iTemp75 & 16777215);
			float fTemp76 = 3.1415927f * fTemp60 * ftbl0Ffi_tibetSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec66[0] >> 6)), 65535))];
			float fTemp77 = std::cos(fTemp76);
			float fTemp78 = std::sin(fTemp76);
			float fTemp79 = fTemp58 * fTemp77 - fTemp78 * fRec69[1];
			float fTemp80 = fTemp77 * fTemp79 - fTemp78 * fRec70[1];
			float fTemp81 = fTemp77 * fTemp80 - fTemp78 * fRec71[1];
			float fTemp82 = fTemp77 * fTemp81 - fTemp78 * fRec72[1];
			float fTemp83 = fTemp77 * fTemp82 - fTemp78 * fRec73[1];
			fRec74[0] = fTemp77 * fTemp83 - fTemp78 * fRec74[1];
			fRec73[0] = fTemp78 * fTemp83 + fTemp77 * fRec74[1];
			fRec72[0] = fTemp78 * fTemp82 + fTemp77 * fRec73[1];
			fRec71[0] = fTemp78 * fTemp81 + fTemp77 * fRec72[1];
			fRec70[0] = fTemp78 * fTemp80 + fTemp77 * fRec71[1];
			fRec69[0] = fTemp78 * fTemp79 + fTemp77 * fRec70[1];
			float fTemp84 = fSlow214 * (fTemp58 * fTemp78 + fRec69[1] * fTemp77);
			float fTemp85 = fTemp84 + fSlow210 * (fTemp70 + fTemp60 * (fTemp58 * std::sin(fTemp61) + fRec59[1] * std::cos(fTemp61)));
			fVec39[IOTA0 & 8191] = fTemp85;
			fVec40[0] = fSlow215;
			fRec75[0] = fConst29 * (fRec75[1] + std::min<float>(3.4028235e+38f, fVec40[1] - fSlow215));
			float fTemp86 = 1.0f - fRec75[0] - fSlow215;
			float fTemp87 = fTemp84 + fSlow210 * (fTemp60 * (fTemp58 * fTemp63 + fRec59[1] * fTemp64) + fTemp70);
			fVec41[IOTA0 & 8191] = fTemp87;
			float fTemp88 = fSlow215 + fRec75[0];
			float fTemp89 = fSlow219 * fTemp88 * fVec41[(IOTA0 - iSlow218) & 8191];
			float fTemp90 = fRec80[1] - fRec86[1];
			fRec86[0] = fRec86[1] + fConst34 * fTemp90;
			float fRec87 = fRec86[1] + fConst33 * fTemp90;
			float fTemp91 = fSlow221 * (fRec80[1] + fSlow222 * fRec87);
			fVec42[0] = fTemp91;
			fRec88[0] = fSlow226 * (fRec88[1] + std::min<float>(3.4028235e+38f, fVec42[1] - fTemp91));
			fVec43[IOTA0 & 65535] = 0.35355338f * (fRec88[0] + fTemp91) + 1e-20f;
			float fTemp92 = fVec43[(IOTA0 - iConst41) & 65535] + fTemp89 - 0.6f * fRec84[1];
			fVec44[IOTA0 & 8191] = fTemp92;
			fRec84[0] = fVec44[(IOTA0 - iConst42) & 8191];
			float fRec85 = 0.6f * fTemp92;
			float fTemp93 = fSlow227 * fTemp88 * fTemp87;
			float fTemp94 = fRec76[1] - fRec91[1];
			fRec91[0] = fRec91[1] + fConst34 * fTemp94;
			float fRec92 = fRec91[1] + fConst33 * fTemp94;
			float fTemp95 = fSlow228 * (fRec76[1] + fSlow229 * fRec92);
			fVec45[0] = fTemp95;
			fRec93[0] = fSlow233 * (fRec93[1] + std::min<float>(3.4028235e+38f, fVec45[1] - fTemp95));
			fVec46[IOTA0 & 32767] = 0.35355338f * (fRec93[0] + fTemp95) + 1e-20f;
			float fTemp96 = fVec46[(IOTA0 - iConst48) & 32767] + fTemp93 - 0.6f * fRec89[1];
			fVec47[IOTA0 & 4095] = fTemp96;
			fRec89[0] = fVec47[(IOTA0 - iConst49) & 4095];
			float fRec90 = 0.6f * fTemp96;
			float fTemp97 = fRec90 + fRec85;
			float fTemp98 = fRec78[1] - fRec96[1];
			fRec96[0] = fRec96[1] + fConst34 * fTemp98;
			float fRec97 = fRec96[1] + fConst33 * fTemp98;
			float fTemp99 = fSlow234 * (fRec78[1] + fSlow235 * fRec97);
			fVec48[0] = fTemp99;
			fRec98[0] = fSlow239 * (fRec98[1] + std::min<float>(3.4028235e+38f, fVec48[1] - fTemp99));
			fVec49[IOTA0 & 32767] = 0.35355338f * (fRec98[0] + fTemp99) + 1e-20f;
			float fTemp100 = fVec49[(IOTA0 - iConst55) & 32767] - (fTemp93 + 0.6f * fRec94[1]);
			fVec50[IOTA0 & 8191] = fTemp100;
			fRec94[0] = fVec50[(IOTA0 - iConst56) & 8191];
			float fRec95 = 0.6f * fTemp100;
			float fTemp101 = fRec82[1] - fRec101[1];
			fRec101[0] = fRec101[1] + fConst34 * fTemp101;
			float fRec102 = fRec101[1] + fConst33 * fTemp101;
			float fTemp102 = fSlow240 * (fRec82[1] + fSlow241 * fRec102);
			fVec51[0] = fTemp102;
			fRec103[0] = fSlow245 * (fRec103[1] + std::min<float>(3.4028235e+38f, fVec51[1] - fTemp102));
			fVec52[IOTA0 & 32767] = 0.35355338f * (fRec103[0] + fTemp102) + 1e-20f;
			float fTemp103 = fVec52[(IOTA0 - iConst62) & 32767] - (fTemp89 + 0.6f * fRec99[1]);
			fVec53[IOTA0 & 4095] = fTemp103;
			fRec99[0] = fVec53[(IOTA0 - iConst63) & 4095];
			float fRec100 = 0.6f * fTemp103;
			float fTemp104 = fRec100 + fRec95 + fTemp97;
			float fTemp105 = fRec77[1] - fRec106[1];
			fRec106[0] = fRec106[1] + fConst34 * fTemp105;
			float fRec107 = fRec106[1] + fConst33 * fTemp105;
			float fTemp106 = fSlow246 * (fRec77[1] + fSlow247 * fRec107);
			fVec54[0] = fTemp106;
			fRec108[0] = fSlow251 * (fRec108[1] + std::min<float>(3.4028235e+38f, fVec54[1] - fTemp106));
			fVec55[IOTA0 & 65535] = 0.35355338f * (fRec108[0] + fTemp106) + 1e-20f;
			float fTemp107 = fVec55[(IOTA0 - iConst69) & 65535] + fTemp93 + 0.6f * fRec104[1];
			fVec56[IOTA0 & 8191] = fTemp107;
			fRec104[0] = fVec56[(IOTA0 - iConst70) & 8191];
			float fRec105 = -(0.6f * fTemp107);
			float fTemp108 = fRec81[1] - fRec111[1];
			fRec111[0] = fRec111[1] + fConst34 * fTemp108;
			float fRec112 = fRec111[1] + fConst33 * fTemp108;
			float fTemp109 = fSlow252 * (fRec81[1] + fSlow253 * fRec112);
			fVec57[0] = fTemp109;
			fRec113[0] = fSlow257 * (fRec113[1] + std::min<float>(3.4028235e+38f, fVec57[1] - fTemp109));
			fVec58[IOTA0 & 65535] = 0.35355338f * (fRec113[0] + fTemp109) + 1e-20f;
			float fTemp110 = fVec58[(IOTA0 - iConst76) & 65535] + fTemp89 + 0.6f * fRec109[1];
			fVec59[IOTA0 & 8191] = fTemp110;
			fRec109[0] = fVec59[(IOTA0 - iConst77) & 8191];
			float fRec110 = -(0.6f * fTemp110);
			float fTemp111 = fRec79[1] - fRec116[1];
			fRec116[0] = fRec116[1] + fConst34 * fTemp111;
			float fRec117 = fRec116[1] + fConst33 * fTemp111;
			float fTemp112 = fSlow258 * (fRec79[1] + fSlow259 * fRec117);
			fVec60[0] = fTemp112;
			fRec118[0] = fSlow263 * (fRec118[1] + std::min<float>(3.4028235e+38f, fVec60[1] - fTemp112));
			fVec61[IOTA0 & 65535] = 0.35355338f * (fRec118[0] + fTemp112) + 1e-20f;
			float fTemp113 = 0.6f * fRec114[1] + fVec61[(IOTA0 - iConst83) & 65535];
			fVec62[IOTA0 & 8191] = fTemp113 - fTemp93;
			fRec114[0] = fVec62[(IOTA0 - iConst84) & 8191];
			float fRec115 = 0.6f * (fTemp93 - fTemp113);
			float fTemp114 = fRec83[1] - fRec121[1];
			fRec121[0] = fRec121[1] + fConst34 * fTemp114;
			float fRec122 = fRec121[1] + fConst33 * fTemp114;
			float fTemp115 = fSlow264 * (fRec83[1] + fSlow265 * fRec122);
			fVec63[0] = fTemp115;
			fRec123[0] = fSlow269 * (fRec123[1] + std::min<float>(3.4028235e+38f, fVec63[1] - fTemp115));
			fVec64[IOTA0 & 65535] = 0.35355338f * (fRec123[0] + fTemp115) + 1e-20f;
			float fTemp116 = 0.6f * fRec119[1] + fVec64[(IOTA0 - iConst90) & 65535];
			fVec65[IOTA0 & 4095] = fTemp116 - fTemp89;
			fRec119[0] = fVec65[(IOTA0 - iConst91) & 4095];
			float fRec120 = 0.6f * (fTemp89 - fTemp116);
			fRec76[0] = fRec119[1] + fRec114[1] + fRec109[1] + fRec104[1] + fRec99[1] + fRec94[1] + fRec84[1] + fRec89[1] + fRec120 + fRec115 + fRec110 + fRec105 + fTemp104;
			fRec77[0] = fRec99[1] + fRec94[1] + fRec84[1] + fRec89[1] + fTemp104 - (fRec119[1] + fRec114[1] + fRec109[1] + fRec104[1] + fRec120 + fRec115 + fRec105 + fRec110);
			float fTemp117 = fRec95 + fRec100;
			fRec78[0] = fRec109[1] + fRec104[1] + fRec84[1] + fRec89[1] + fRec110 + fRec105 + fTemp97 - (fRec119[1] + fRec114[1] + fRec99[1] + fRec94[1] + fRec120 + fRec115 + fTemp117);
			fRec79[0] = fRec119[1] + fRec114[1] + fRec84[1] + fRec89[1] + fRec120 + fRec115 + fTemp97 - (fRec109[1] + fRec104[1] + fRec99[1] + fRec94[1] + fRec110 + fRec105 + fTemp117);
			float fTemp118 = fRec85 + fRec100;
			float fTemp119 = fRec90 + fRec95;
			fRec80[0] = fRec114[1] + fRec104[1] + fRec94[1] + fRec89[1] + fRec115 + fRec105 + fTemp119 - (fRec119[1] + fRec109[1] + fRec99[1] + fRec84[1] + fRec120 + fRec110 + fTemp118);
			fRec81[0] = fRec119[1] + fRec109[1] + fRec94[1] + fRec89[1] + fRec120 + fRec110 + fTemp119 - (fRec114[1] + fRec104[1] + fRec99[1] + fRec84[1] + fRec115 + fRec105 + fTemp118);
			float fTemp120 = fRec85 + fRec95;
			float fTemp121 = fRec90 + fRec100;
			fRec82[0] = fRec119[1] + fRec104[1] + fRec99[1] + fRec89[1] + fRec120 + fRec105 + fTemp121 - (fRec114[1] + fRec109[1] + fRec94[1] + fRec84[1] + fRec115 + fRec110 + fTemp120);
			fRec83[0] = fRec114[1] + fRec109[1] + fRec99[1] + fRec89[1] + fRec115 + fRec110 + fTemp121 - (fRec119[1] + fRec104[1] + fRec94[1] + fRec84[1] + fRec120 + fRec105 + fTemp120);
			output0[i0] = FAUSTFLOAT(fSlow270 * (fRec77[0] + fRec78[0]) + fSlow217 * fTemp86 * fTemp85);
			output1[i0] = FAUSTFLOAT(fSlow270 * (fRec77[0] - fRec78[0]) + fSlow216 * fTemp86 * fVec39[(IOTA0 - iSlow218) & 8191]);
			iVec0[1] = iVec0[0];
			iVec1[1] = iVec1[0];
			fVec2[1] = fVec2[0];
			fVec3[1] = fVec3[0];
			iRec16[1] = iRec16[0];
			fRec17[1] = fRec17[0];
			IOTA0 = IOTA0 + 1;
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec12[1] = fRec12[0];
			fRec0[1] = fRec0[0];
			iVec5[1] = iVec5[0];
			fVec6[1] = fVec6[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec18[1] = fRec18[0];
			fRec1[1] = fRec1[0];
			iVec8[1] = iVec8[0];
			fVec9[1] = fVec9[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec22[1] = fRec22[0];
			fRec2[1] = fRec2[0];
			iVec11[1] = iVec11[0];
			fVec12[1] = fVec12[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec3[1] = fRec3[0];
			iVec14[1] = iVec14[0];
			fVec15[1] = fVec15[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec30[1] = fRec30[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			iVec17[1] = iVec17[0];
			fVec18[1] = fVec18[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec34[1] = fRec34[0];
			fRec6[1] = fRec6[0];
			iVec20[1] = iVec20[0];
			fVec21[1] = fVec21[0];
			fRec39[1] = fRec39[0];
			fRec40[1] = fRec40[0];
			fRec38[1] = fRec38[0];
			fRec7[1] = fRec7[0];
			iVec23[1] = iVec23[0];
			fVec24[1] = fVec24[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
			fRec42[1] = fRec42[0];
			fRec8[1] = fRec8[0];
			iVec26[1] = iVec26[0];
			fVec27[1] = fVec27[0];
			fRec47[1] = fRec47[0];
			fRec48[1] = fRec48[0];
			fRec46[1] = fRec46[0];
			fRec9[1] = fRec9[0];
			iVec29[1] = iVec29[0];
			fVec30[1] = fVec30[0];
			fRec51[1] = fRec51[0];
			fRec52[1] = fRec52[0];
			fRec50[1] = fRec50[0];
			fRec10[1] = fRec10[0];
			iVec32[1] = iVec32[0];
			fVec33[1] = fVec33[0];
			fRec55[1] = fRec55[0];
			fRec56[1] = fRec56[0];
			fRec54[1] = fRec54[0];
			fRec11[1] = fRec11[0];
			fVec35[1] = fVec35[0];
			fVec36[1] = fVec36[0];
			fRec58[1] = fRec58[0];
			fRec64[1] = fRec64[0];
			fRec63[1] = fRec63[0];
			fRec62[1] = fRec62[0];
			fRec61[1] = fRec61[0];
			fRec60[1] = fRec60[0];
			fRec59[1] = fRec59[0];
			fVec38[1] = fVec38[0];
			fRec68[1] = fRec68[0];
			iRec66[1] = iRec66[0];
			iRec67[1] = iRec67[0];
			fRec74[1] = fRec74[0];
			fRec73[1] = fRec73[0];
			fRec72[1] = fRec72[0];
			fRec71[1] = fRec71[0];
			fRec70[1] = fRec70[0];
			fRec69[1] = fRec69[0];
			fVec40[1] = fVec40[0];
			fRec75[1] = fRec75[0];
			fRec86[1] = fRec86[0];
			fVec42[1] = fVec42[0];
			fRec88[1] = fRec88[0];
			fRec84[1] = fRec84[0];
			fRec91[1] = fRec91[0];
			fVec45[1] = fVec45[0];
			fRec93[1] = fRec93[0];
			fRec89[1] = fRec89[0];
			fRec96[1] = fRec96[0];
			fVec48[1] = fVec48[0];
			fRec98[1] = fRec98[0];
			fRec94[1] = fRec94[0];
			fRec101[1] = fRec101[0];
			fVec51[1] = fVec51[0];
			fRec103[1] = fRec103[0];
			fRec99[1] = fRec99[0];
			fRec106[1] = fRec106[0];
			fVec54[1] = fVec54[0];
			fRec108[1] = fRec108[0];
			fRec104[1] = fRec104[0];
			fRec111[1] = fRec111[0];
			fVec57[1] = fVec57[0];
			fRec113[1] = fRec113[0];
			fRec109[1] = fRec109[0];
			fRec116[1] = fRec116[0];
			fVec60[1] = fVec60[0];
			fRec118[1] = fRec118[0];
			fRec114[1] = fRec114[0];
			fRec121[1] = fRec121[0];
			fVec63[1] = fVec63[0];
			fRec123[1] = fRec123[0];
			fRec119[1] = fRec119[0];
			fRec76[1] = fRec76[0];
			fRec77[1] = fRec77[0];
			fRec78[1] = fRec78[0];
			fRec79[1] = fRec79[0];
			fRec80[1] = fRec80[0];
			fRec81[1] = fRec81[0];
			fRec82[1] = fRec82[0];
			fRec83[1] = fRec83[0];
		}
	}
};
dsp* makeFfi_tibet()    { return new Ffi_tibet(); }
namespace inFfi_modalbar
{
using namespace stk_modalBar;

/* link with : "" */
class Ffi_modalbarSIG0 {
  private:
	int iRec9[2];
  public:
	int getNumInputsFfi_modalbarSIG0() {
		return 0;
	}
	int getNumOutputsFfi_modalbarSIG0() {
		return 1;
	}
	void instanceInitFfi_modalbarSIG0(int sample_rate) {
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec9[l15] = 0;
		}
	}
	void fillFfi_modalbarSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iRec9[0] = iRec9[1] + 1;
			table[i1] = readMarmstk1(iRec9[1] % 246);
			iRec9[1] = iRec9[0];
		}
	}
};
static Ffi_modalbarSIG0* newFfi_modalbarSIG0() { return (Ffi_modalbarSIG0*)new Ffi_modalbarSIG0(); }
static void deleteFfi_modalbarSIG0(Ffi_modalbarSIG0* dsp) { delete dsp; }
class Ffi_modalbarSIG1 {
  private:
	int iVec16[2];
	int iRec25[2];
  public:
	int getNumInputsFfi_modalbarSIG1() {
		return 0;
	}
	int getNumOutputsFfi_modalbarSIG1() {
		return 1;
	}
	void instanceInitFfi_modalbarSIG1(int sample_rate) {
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			iVec16[l37] = 0;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			iRec25[l38] = 0;
		}
	}
	void fillFfi_modalbarSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec16[0] = 1;
			iRec25[0] = (iVec16[1] + iRec25[1]) % 65536;
			table[i2] = std::sin(9.58738e-05f * float(iRec25[0]));
			iVec16[1] = iVec16[0];
			iRec25[1] = iRec25[0];
		}
	}
};
static Ffi_modalbarSIG1* newFfi_modalbarSIG1() { return (Ffi_modalbarSIG1*)new Ffi_modalbarSIG1(); }
static void deleteFfi_modalbarSIG1(Ffi_modalbarSIG1* dsp) { delete dsp; }
static float Ffi_modalbar_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Ffi_modalbarSIG0[246];
static float ftbl1Ffi_modalbarSIG1[65536];
class Ffi_modalbar : public dsp {
 private:
	FAUSTFLOAT fEntry0;
	int iVec0[2];
	int iVec1[2];
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	FAUSTFLOAT fEntry1;
	float fConst2;
	FAUSTFLOAT fEntry2;
	FAUSTFLOAT fButton0;
	FAUSTFLOAT fEntry3;
	int iVec2[2];
	float fVec3[2];
	float fRec1[2];
	float fRec2[2];
	float fVec4[2];
	float fRec3[2];
	float fRec4[2];
	float fVec5[2];
	float fRec5[2];
	float fRec6[2];
	float fVec6[2];
	float fRec7[2];
	FAUSTFLOAT fHslider0;
	float fRec10[2];
	float fRec11[2];
	float fRec8[2];
	float fConst3;
	int iVec7[2];
	float fVec8[2];
	float fRec12[2];
	float fRec13[2];
	int iVec9[2];
	float fVec10[2];
	float fRec15[2];
	float fRec16[2];
	int iVec11[2];
	float fVec12[2];
	float fRec18[2];
	float fRec19[2];
	int iVec13[2];
	float fVec14[2];
	float fRec21[2];
	float fRec22[2];
	FAUSTFLOAT fHslider1;
	float fVec15[2];
	float fRec24[2];
	FAUSTFLOAT fHslider2;
	float fConst4;
	int iRec26[2];
	int iRec27[2];
	FAUSTFLOAT fHslider3;
	float fVec17[2];
	FAUSTFLOAT fEntry4;
	float fVec18[2];
	float fRec33[2];
	float fRec32[2];
	float fRec31[2];
	float fRec30[2];
	float fRec29[2];
	float fRec28[2];
	FAUSTFLOAT fHslider4;
	float fVec19[2];
	float fRec36[2];
	int iRec34[2];
	int iRec35[2];
	float fRec42[2];
	float fRec41[2];
	float fRec40[2];
	float fRec39[2];
	float fRec38[2];
	float fRec37[2];
	int IOTA0;
	float fVec20[8192];
	FAUSTFLOAT fHslider5;
	float fVec21[2];
	float fRec43[2];
	FAUSTFLOAT fHslider6;
	float fVec22[8192];
	FAUSTFLOAT fHslider7;
	float fConst5;
	float fConst7;
	float fConst8;
	float fRec54[2];
	FAUSTFLOAT fHslider8;
	float fConst11;
	float fConst12;
	float fVec23[2];
	float fConst13;
	float fRec56[2];
	float fVec24[65536];
	int iConst15;
	float fVec25[8192];
	int iConst16;
	float fRec52[2];
	float fRec59[2];
	float fConst19;
	float fConst20;
	float fVec26[2];
	float fRec61[2];
	float fVec27[32768];
	int iConst22;
	float fVec28[4096];
	int iConst23;
	float fRec57[2];
	float fRec64[2];
	float fConst26;
	float fConst27;
	float fVec29[2];
	float fRec66[2];
	float fVec30[32768];
	int iConst29;
	float fVec31[8192];
	int iConst30;
	float fRec62[2];
	float fRec69[2];
	float fConst33;
	float fConst34;
	float fVec32[2];
	float fRec71[2];
	float fVec33[32768];
	int iConst36;
	float fVec34[4096];
	int iConst37;
	float fRec67[2];
	float fRec74[2];
	float fConst40;
	float fConst41;
	float fVec35[2];
	float fRec76[2];
	float fVec36[65536];
	int iConst43;
	float fVec37[8192];
	int iConst44;
	float fRec72[2];
	float fRec79[2];
	float fConst47;
	float fConst48;
	float fVec38[2];
	float fRec81[2];
	float fVec39[65536];
	int iConst50;
	float fVec40[8192];
	int iConst51;
	float fRec77[2];
	float fRec84[2];
	float fConst54;
	float fConst55;
	float fVec41[2];
	float fRec86[2];
	float fVec42[65536];
	int iConst57;
	float fVec43[8192];
	int iConst58;
	float fRec82[2];
	float fRec89[2];
	float fConst61;
	float fConst62;
	float fVec44[2];
	float fRec91[2];
	float fVec45[65536];
	int iConst64;
	float fVec46[4096];
	int iConst65;
	float fRec87[2];
	float fRec44[2];
	float fRec45[2];
	float fRec46[2];
	float fRec47[2];
	float fRec48[2];
	float fRec49[2];
	float fRec50[2];
	float fRec51[2];
 public:
	Ffi_modalbar() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffi_modalbarSIG0* sig0 = newFfi_modalbarSIG0();
		sig0->instanceInitFfi_modalbarSIG0(sample_rate);
		sig0->fillFfi_modalbarSIG0(246, ftbl0Ffi_modalbarSIG0);
		Ffi_modalbarSIG1* sig1 = newFfi_modalbarSIG1();
		sig1->instanceInitFfi_modalbarSIG1(sample_rate);
		sig1->fillFfi_modalbarSIG1(65536, ftbl1Ffi_modalbarSIG1);
		deleteFfi_modalbarSIG0(sig0);
		deleteFfi_modalbarSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f - 44.1f / fConst0;
		fConst2 = 3.1415927f / fConst0;
		fConst3 = 6.2831855f / fConst0;
		fConst4 = 1.0f / fConst0;
		fConst5 = 0.5f * fConst0;
		float fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst7 = fConst6 * std::min<float>(3.4028235e+38f, 1.0f / (fConst6 + 1.0f));
		fConst8 = 2.0f * fConst7;
		float fConst9 = std::floor(0.174713f * fConst0 + 0.5f);
		float fConst10 = fConst9 / fConst0;
		fConst11 = 3.4538777f * fConst10;
		fConst12 = 2.3025851f * fConst10;
		fConst13 = ((6e+03f > (0.49f * fConst0)) ? -1.0f : std::cos(37699.113f / fConst0));
		float fConst14 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst15 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst9 + (-1.0f - fConst14))));
		iConst16 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst14 + -1.0f)));
		float fConst17 = std::floor(0.153129f * fConst0 + 0.5f);
		float fConst18 = fConst17 / fConst0;
		fConst19 = 3.4538777f * fConst18;
		fConst20 = 2.3025851f * fConst18;
		float fConst21 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst22 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst17 + (-1.0f - fConst21))));
		iConst23 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst21 + -1.0f)));
		float fConst24 = std::floor(0.127837f * fConst0 + 0.5f);
		float fConst25 = fConst24 / fConst0;
		fConst26 = 3.4538777f * fConst25;
		fConst27 = 2.3025851f * fConst25;
		float fConst28 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst29 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst24 + (-1.0f - fConst28))));
		iConst30 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst28 + -1.0f)));
		float fConst31 = std::floor(0.125f * fConst0 + 0.5f);
		float fConst32 = fConst31 / fConst0;
		fConst33 = 3.4538777f * fConst32;
		fConst34 = 2.3025851f * fConst32;
		float fConst35 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst36 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst31 + (-1.0f - fConst35))));
		iConst37 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst35 + -1.0f)));
		float fConst38 = std::floor(0.210389f * fConst0 + 0.5f);
		float fConst39 = fConst38 / fConst0;
		fConst40 = 3.4538777f * fConst39;
		fConst41 = 2.3025851f * fConst39;
		float fConst42 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst43 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst38 + (-1.0f - fConst42))));
		iConst44 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst42 + -1.0f)));
		float fConst45 = std::floor(0.192303f * fConst0 + 0.5f);
		float fConst46 = fConst45 / fConst0;
		fConst47 = 3.4538777f * fConst46;
		fConst48 = 2.3025851f * fConst46;
		float fConst49 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst50 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst45 + (-1.0f - fConst49))));
		iConst51 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst49 + -1.0f)));
		float fConst52 = std::floor(0.256891f * fConst0 + 0.5f);
		float fConst53 = fConst52 / fConst0;
		fConst54 = 3.4538777f * fConst53;
		fConst55 = 2.3025851f * fConst53;
		float fConst56 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst57 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst52 + (-1.0f - fConst56))));
		iConst58 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst56 + -1.0f)));
		float fConst59 = std::floor(0.219991f * fConst0 + 0.5f);
		float fConst60 = fConst59 / fConst0;
		fConst61 = 3.4538777f * fConst60;
		fConst62 = 2.3025851f * fConst60;
		float fConst63 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst64 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst59 + (-1.0f - fConst63))));
		iConst65 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst63 + -1.0f)));
	}
	virtual void instanceResetUserInterface() {
		fEntry0 = FAUSTFLOAT(1.0f);
		fEntry1 = FAUSTFLOAT(4.4e+02f);
		fEntry2 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fEntry3 = FAUSTFLOAT(0.8f);
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(6.0f);
		fHslider3 = FAUSTFLOAT(0.1f);
		fEntry4 = FAUSTFLOAT(0.0f);
		fHslider4 = FAUSTFLOAT(2.2e+02f);
		fHslider5 = FAUSTFLOAT(0.137f);
		fHslider6 = FAUSTFLOAT(0.6f);
		fHslider7 = FAUSTFLOAT(0.5f);
		fHslider8 = FAUSTFLOAT(0.72f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iVec2[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fVec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fVec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec7[l14] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec10[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec11[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec8[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iVec7[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fVec8[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec12[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec13[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			iVec9[l23] = 0;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fVec10[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec15[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec16[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			iVec11[l27] = 0;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fVec12[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec18[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec19[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			iVec13[l31] = 0;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fVec14[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec21[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec22[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fVec15[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec24[l36] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			iRec26[l39] = 0;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			iRec27[l40] = 0;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fVec17[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fVec18[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec33[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec32[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec31[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec30[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec29[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec28[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fVec19[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec36[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			iRec34[l51] = 0;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			iRec35[l52] = 0;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec42[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec41[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec40[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec39[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec38[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec37[l58] = 0.0f;
		}
		IOTA0 = 0;
		for (int l59 = 0; l59 < 8192; l59 = l59 + 1) {
			fVec20[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fVec21[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec43[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 8192; l62 = l62 + 1) {
			fVec22[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec54[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fVec23[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec56[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 65536; l66 = l66 + 1) {
			fVec24[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 8192; l67 = l67 + 1) {
			fVec25[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec52[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec59[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fVec26[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec61[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 32768; l72 = l72 + 1) {
			fVec27[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 4096; l73 = l73 + 1) {
			fVec28[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec57[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec64[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fVec29[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec66[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 32768; l78 = l78 + 1) {
			fVec30[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 8192; l79 = l79 + 1) {
			fVec31[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec62[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec69[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fVec32[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec71[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 32768; l84 = l84 + 1) {
			fVec33[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 4096; l85 = l85 + 1) {
			fVec34[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec67[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec74[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fVec35[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec76[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 65536; l90 = l90 + 1) {
			fVec36[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 8192; l91 = l91 + 1) {
			fVec37[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec72[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec79[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fVec38[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fRec81[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 65536; l96 = l96 + 1) {
			fVec39[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 8192; l97 = l97 + 1) {
			fVec40[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			fRec77[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 2; l99 = l99 + 1) {
			fRec84[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = l100 + 1) {
			fVec41[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = l101 + 1) {
			fRec86[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 65536; l102 = l102 + 1) {
			fVec42[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 8192; l103 = l103 + 1) {
			fVec43[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			fRec82[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = l105 + 1) {
			fRec89[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = l106 + 1) {
			fVec44[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec91[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 65536; l108 = l108 + 1) {
			fVec45[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 4096; l109 = l109 + 1) {
			fVec46[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 2; l110 = l110 + 1) {
			fRec87[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = l111 + 1) {
			fRec44[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			fRec45[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = l113 + 1) {
			fRec46[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 2; l114 = l114 + 1) {
			fRec47[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 2; l115 = l115 + 1) {
			fRec48[l115] = 0.0f;
		}
		for (int l116 = 0; l116 < 2; l116 = l116 + 1) {
			fRec49[l116] = 0.0f;
		}
		for (int l117 = 0; l117 < 2; l117 = l117 + 1) {
			fRec50[l117] = 0.0f;
		}
		for (int l118 = 0; l118 < 2; l118 = l118 + 1) {
			fRec51[l118] = 0.0f;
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
	virtual Ffi_modalbar* clone() {
		return new Ffi_modalbar();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("modalBar");
		ui_interface->openHorizontalBox("Basic_Parameters");
		ui_interface->declare(&fEntry1, "1", "");
		ui_interface->declare(&fEntry1, "tooltip", "Tone frequency");
		ui_interface->declare(&fEntry1, "unit", "Hz");
		ui_interface->addNumEntry("freq", &fEntry1, FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fEntry3, "1", "");
		ui_interface->declare(&fEntry3, "tooltip", "Gain (value between 0 and 1)");
		ui_interface->addNumEntry("gain", &fEntry3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fButton0, "1", "");
		ui_interface->declare(&fButton0, "tooltip", "noteOn = 1, noteOff = 0");
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Envelopes_and_Vibrato");
		ui_interface->openVerticalBox("Vibrato_Parameters");
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Vibrato_Freq", &fHslider2, FAUSTFLOAT(6.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(15.0f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->declare(&fHslider3, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Vibrato_Gain", &fHslider3, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Physical_and_Nonlinearity");
		ui_interface->openVerticalBox("Nonlinear_Filter_Parameters");
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "tooltip", "Frequency of the sine wave for the modulation of theta (works if Modulation Type=3)");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Modulation_Frequency", &fHslider4, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fEntry4, "3", "");
		ui_interface->declare(&fEntry4, "tooltip", "0=theta is modulated by the incoming signal; 1=theta is modulated by the averaged incoming signal; 2=theta is modulated by the squared incoming signal; 3=theta is modulated by a sine wave of frequency freqMod; 4=theta is modulated by a sine wave of frequency freq;");
		ui_interface->addNumEntry("Modulation_Type", &fEntry4, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "tooltip", "Nonlinearity factor (value between 0 and 1)");
		ui_interface->addHorizontalSlider("Nonlinearity", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Physical_Parameters");
		ui_interface->declare(&fEntry0, "2", "");
		ui_interface->declare(&fEntry0, "tooltip", "0->Marimba, 1->Vibraphone, 2->Agogo, 3->Wood1, 4->Reso, 5->Wood2, 6->Beats, 7->2Fix; 8->Clump");
		ui_interface->addNumEntry("Preset", &fEntry0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fEntry2, "2", "");
		ui_interface->declare(&fEntry2, "tooltip", "A value between 0 and 1");
		ui_interface->addNumEntry("Resonance", &fEntry2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Stick_Hardness", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Reverb");
		ui_interface->addHorizontalSlider("reverbGain", &fHslider5, FAUSTFLOAT(0.137f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("roomSize", &fHslider8, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Spat");
		ui_interface->addHorizontalSlider("pan angle", &fHslider6, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("spatial width", &fHslider7, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fEntry0);
		int iSlow1 = int(fSlow0);
		float fSlow2 = float(fEntry1);
		float fSlow3 = float(fButton0);
		float fSlow4 = float(fEntry3);
		float fSlow5 = 1.0f - 0.03f * fSlow4 * float((fSlow3 < 1.0f) & (float(fEntry2) != 1.0f));
		float fSlow6 = 4.0f * fSlow5;
		float fSlow7 = loadPreset(iSlow1, 2, 3);
		float fSlow8 = loadPreset(iSlow1, 2, 2);
		float fSlow9 = loadPreset(iSlow1, 2, 1);
		float fSlow10 = loadPreset(iSlow1, 2, 0);
		float fSlow11 = std::pow(4.0f, float(fHslider0));
		float fSlow12 = 0.25f * fSlow11;
		float fSlow13 = 246.0f * fSlow3;
		float fSlow14 = 61.5f * fSlow11;
		float fSlow15 = 0.1f * fSlow3;
		float fSlow16 = loadPreset(iSlow1, 3, 2);
		float fSlow17 = float(fHslider1);
		float fSlow18 = fConst4 * float(fHslider2);
		float fSlow19 = 1.0737418e+09f * (fSlow18 - std::rint(fSlow18));
		float fSlow20 = std::floor(fSlow19);
		int iSlow21 = int(16777216.0f * (fSlow19 - fSlow20));
		int iSlow22 = int(fSlow20);
		float fSlow23 = float(fHslider3) * float(fSlow0 == 1.0f);
		float fSlow24 = float(fEntry4);
		float fSlow25 = float(fSlow24 == 2.0f);
		float fSlow26 = float(fSlow24 == 0.0f);
		float fSlow27 = 1.5707964f * float(fSlow24 == 1.0f);
		float fSlow28 = 3.1415927f * fSlow25;
		float fSlow29 = 3.1415927f * fSlow26;
		float fSlow30 = float(fSlow24 < 3.0f);
		float fSlow31 = float(fHslider4);
		float fSlow32 = float(fSlow24 != 4.0f);
		float fSlow33 = fSlow2 * float(fSlow24 == 4.0f);
		float fSlow34 = float(fSlow24 >= 3.0f);
		float fSlow35 = float(fHslider5);
		float fSlow36 = float(fHslider6);
		float fSlow37 = 1.0f - fSlow36;
		float fSlow38 = 0.6f * fSlow37;
		int iSlow39 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst5 * (float(fHslider7) / fSlow2))));
		float fSlow40 = 0.18f * fSlow36;
		float fSlow41 = float(fHslider8);
		float fSlow42 = std::exp(-(fConst11 / fSlow41));
		float fSlow43 = std::exp(-(fConst12 / fSlow41)) / fSlow42 + -1.0f;
		float fSlow44 = Ffi_modalbar_faustpower2_f(fSlow42);
		float fSlow45 = 1.0f - fSlow44 * fConst13;
		float fSlow46 = 1.0f - fSlow44;
		float fSlow47 = 1.0f / fSlow46 * fSlow45 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_modalbar_faustpower2_f(fSlow46) * Ffi_modalbar_faustpower2_f(fSlow45) + -1.0f));
		float fSlow48 = 0.18f * fSlow37;
		float fSlow49 = std::exp(-(fConst19 / fSlow41));
		float fSlow50 = std::exp(-(fConst20 / fSlow41)) / fSlow49 + -1.0f;
		float fSlow51 = Ffi_modalbar_faustpower2_f(fSlow49);
		float fSlow52 = 1.0f - fSlow51 * fConst13;
		float fSlow53 = 1.0f - fSlow51;
		float fSlow54 = 1.0f / fSlow53 * fSlow52 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_modalbar_faustpower2_f(fSlow53) * Ffi_modalbar_faustpower2_f(fSlow52) + -1.0f));
		float fSlow55 = std::exp(-(fConst26 / fSlow41));
		float fSlow56 = std::exp(-(fConst27 / fSlow41)) / fSlow55 + -1.0f;
		float fSlow57 = Ffi_modalbar_faustpower2_f(fSlow55);
		float fSlow58 = 1.0f - fSlow57 * fConst13;
		float fSlow59 = 1.0f - fSlow57;
		float fSlow60 = 1.0f / fSlow59 * fSlow58 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_modalbar_faustpower2_f(fSlow59) * Ffi_modalbar_faustpower2_f(fSlow58) + -1.0f));
		float fSlow61 = std::exp(-(fConst33 / fSlow41));
		float fSlow62 = std::exp(-(fConst34 / fSlow41)) / fSlow61 + -1.0f;
		float fSlow63 = Ffi_modalbar_faustpower2_f(fSlow61);
		float fSlow64 = 1.0f - fSlow63 * fConst13;
		float fSlow65 = 1.0f - fSlow63;
		float fSlow66 = 1.0f / fSlow65 * fSlow64 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_modalbar_faustpower2_f(fSlow65) * Ffi_modalbar_faustpower2_f(fSlow64) + -1.0f));
		float fSlow67 = std::exp(-(fConst40 / fSlow41));
		float fSlow68 = std::exp(-(fConst41 / fSlow41)) / fSlow67 + -1.0f;
		float fSlow69 = Ffi_modalbar_faustpower2_f(fSlow67);
		float fSlow70 = 1.0f - fSlow69 * fConst13;
		float fSlow71 = 1.0f - fSlow69;
		float fSlow72 = 1.0f / fSlow71 * fSlow70 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_modalbar_faustpower2_f(fSlow71) * Ffi_modalbar_faustpower2_f(fSlow70) + -1.0f));
		float fSlow73 = std::exp(-(fConst47 / fSlow41));
		float fSlow74 = std::exp(-(fConst48 / fSlow41)) / fSlow73 + -1.0f;
		float fSlow75 = Ffi_modalbar_faustpower2_f(fSlow73);
		float fSlow76 = 1.0f - fSlow75 * fConst13;
		float fSlow77 = 1.0f - fSlow75;
		float fSlow78 = 1.0f / fSlow77 * fSlow76 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_modalbar_faustpower2_f(fSlow77) * Ffi_modalbar_faustpower2_f(fSlow76) + -1.0f));
		float fSlow79 = std::exp(-(fConst54 / fSlow41));
		float fSlow80 = std::exp(-(fConst55 / fSlow41)) / fSlow79 + -1.0f;
		float fSlow81 = Ffi_modalbar_faustpower2_f(fSlow79);
		float fSlow82 = 1.0f - fSlow81 * fConst13;
		float fSlow83 = 1.0f - fSlow81;
		float fSlow84 = 1.0f / fSlow83 * fSlow82 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_modalbar_faustpower2_f(fSlow83) * Ffi_modalbar_faustpower2_f(fSlow82) + -1.0f));
		float fSlow85 = std::exp(-(fConst61 / fSlow41));
		float fSlow86 = std::exp(-(fConst62 / fSlow41)) / fSlow85 + -1.0f;
		float fSlow87 = Ffi_modalbar_faustpower2_f(fSlow85);
		float fSlow88 = 1.0f - fSlow87 * fConst13;
		float fSlow89 = 1.0f - fSlow87;
		float fSlow90 = 1.0f / fSlow89 * fSlow88 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_modalbar_faustpower2_f(fSlow89) * Ffi_modalbar_faustpower2_f(fSlow88) + -1.0f));
		float fSlow91 = 0.525f / std::sqrt(2.0f * fSlow41);
		float fSlow92 = 0.6f * fSlow36;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 3;
			iVec1[0] = 1;
			fRec0[0] = fConst1 * (fRec0[1] + std::min<float>(3.4028235e+38f, float(iVec0[1] + -3)));
			int iTemp0 = int(fRec0[0] + 3.0f);
			float fTemp1 = loadPreset(iSlow1, 0, iTemp0);
			int iTemp2 = fTemp1 < 0.0f;
			float fTemp3 = fTemp1 * (float(iTemp2) - fSlow2 * float(-(iTemp2 + -1)));
			float fTemp4 = fConst2 * fTemp3;
			float fTemp5 = loadPreset(iSlow1, 1, iTemp0);
			float fTemp6 = fSlow5 * fTemp5;
			float fTemp7 = 1.0f - fTemp6;
			float fTemp8 = Ffi_modalbar_faustpower2_f(fTemp7);
			float fTemp9 = fTemp8 + fSlow6 * fTemp5 * Ffi_modalbar_faustpower2_f(std::cos(-fTemp4));
			float fTemp10 = fTemp8 + fSlow6 * fTemp5 * Ffi_modalbar_faustpower2_f(std::sin(-fTemp4));
			iVec2[0] = 2;
			fVec3[0] = fSlow7;
			fRec1[0] = fConst1 * (fRec1[1] + std::min<float>(3.4028235e+38f, fVec3[1] - fSlow7));
			float fTemp11 = fSlow7 + fRec1[0];
			fRec2[0] = fConst1 * (fRec2[1] + std::min<float>(3.4028235e+38f, float(iVec2[1] + -2)));
			int iTemp12 = int(fRec2[0] + 2.0f);
			float fTemp13 = loadPreset(iSlow1, 0, iTemp12);
			int iTemp14 = fTemp13 < 0.0f;
			float fTemp15 = fTemp13 * (float(iTemp14) - fSlow2 * float(-(iTemp14 + -1)));
			float fTemp16 = fConst2 * fTemp15;
			float fTemp17 = loadPreset(iSlow1, 1, iTemp12);
			float fTemp18 = fSlow5 * fTemp17;
			float fTemp19 = 1.0f - fTemp18;
			float fTemp20 = Ffi_modalbar_faustpower2_f(fTemp19);
			float fTemp21 = fTemp20 + fSlow6 * fTemp17 * Ffi_modalbar_faustpower2_f(std::cos(-fTemp16));
			float fTemp22 = fTemp20 + fSlow6 * fTemp17 * Ffi_modalbar_faustpower2_f(std::sin(-fTemp16));
			fVec4[0] = fSlow8;
			fRec3[0] = fConst1 * (fRec3[1] + std::min<float>(3.4028235e+38f, fVec4[1] - fSlow8));
			float fTemp23 = fSlow8 + fRec3[0];
			fRec4[0] = fConst1 * (fRec4[1] + std::min<float>(3.4028235e+38f, float(iVec1[1] + -1)));
			int iTemp24 = int(fRec4[0] + 1.0f);
			float fTemp25 = loadPreset(iSlow1, 0, iTemp24);
			int iTemp26 = fTemp25 < 0.0f;
			float fTemp27 = fTemp25 * (float(iTemp26) - fSlow2 * float(-(iTemp26 + -1)));
			float fTemp28 = fConst2 * fTemp27;
			float fTemp29 = loadPreset(iSlow1, 1, iTemp24);
			float fTemp30 = fSlow5 * fTemp29;
			float fTemp31 = 1.0f - fTemp30;
			float fTemp32 = Ffi_modalbar_faustpower2_f(fTemp31);
			float fTemp33 = fTemp32 + fSlow6 * fTemp29 * Ffi_modalbar_faustpower2_f(std::cos(-fTemp28));
			float fTemp34 = fTemp32 + fSlow6 * fTemp29 * Ffi_modalbar_faustpower2_f(std::sin(-fTemp28));
			fVec5[0] = fSlow9;
			fRec5[0] = fConst1 * (fRec5[1] + std::min<float>(3.4028235e+38f, fVec5[1] - fSlow9));
			float fTemp35 = fSlow9 + fRec5[0];
			fRec6[0] = fConst1 * fRec6[1];
			int iTemp36 = int(fRec6[0]);
			float fTemp37 = loadPreset(iSlow1, 0, iTemp36);
			int iTemp38 = fTemp37 < 0.0f;
			float fTemp39 = fTemp37 * (float(iTemp38) - fSlow2 * float(-(iTemp38 + -1)));
			float fTemp40 = fConst2 * fTemp39;
			float fTemp41 = loadPreset(iSlow1, 1, iTemp36);
			float fTemp42 = fSlow5 * fTemp41;
			float fTemp43 = 1.0f - fTemp42;
			float fTemp44 = Ffi_modalbar_faustpower2_f(fTemp43);
			float fTemp45 = fTemp44 + fSlow6 * fTemp41 * Ffi_modalbar_faustpower2_f(std::cos(-fTemp40));
			float fTemp46 = fTemp44 + fSlow6 * fTemp41 * Ffi_modalbar_faustpower2_f(std::sin(-fTemp40));
			fVec6[0] = fSlow10;
			fRec7[0] = fConst1 * (fRec7[1] + std::min<float>(3.4028235e+38f, fVec6[1] - fSlow10));
			float fTemp47 = fSlow10 + fRec7[0];
			float fTemp48 = fTemp47 * std::min<float>(3.4028235e+38f, 1.0f / std::max<float>(((fTemp46 > fTemp45) ? fTemp46 : fTemp45), 1.4210855e-14f)) + fTemp35 * std::min<float>(3.4028235e+38f, 1.0f / std::max<float>(((fTemp34 > fTemp33) ? fTemp34 : fTemp33), 1.4210855e-14f)) + fTemp23 * std::min<float>(3.4028235e+38f, 1.0f / std::max<float>(((fTemp22 > fTemp21) ? fTemp22 : fTemp21), 1.4210855e-14f)) + fTemp11 * std::min<float>(3.4028235e+38f, 1.0f / std::max<float>(((fTemp10 > fTemp9) ? fTemp10 : fTemp9), 1.4210855e-14f));
			fRec10[0] = fSlow12 + (fRec10[1] - std::floor(fSlow12 + fRec10[1]));
			fRec11[0] = fSlow3 * fRec11[1] + 1.0f;
			fRec8[0] = fSlow15 * float((fRec11[0] + -1.0f) < fSlow14) * ftbl0Ffi_modalbarSIG0[std::max<int>(0, std::min<int>(int(fSlow13 * fRec10[0]), 245))] + 0.9f * fRec8[1];
			float fTemp49 = -0.5f * fConst3 * fTemp27;
			float fTemp50 = fTemp32 + fSlow6 * fTemp29 * Ffi_modalbar_faustpower2_f(std::cos(fTemp49));
			float fTemp51 = fTemp32 + fSlow6 * fTemp29 * Ffi_modalbar_faustpower2_f(std::sin(fTemp49));
			int iTemp52 = fTemp51 > fTemp50;
			iVec7[0] = iTemp52;
			int iTemp53 = iTemp52 != iVec7[1];
			float fTemp54 = fTemp30 + 1.0f;
			float fTemp55 = std::max<float>(((iTemp52) ? fTemp51 : fTemp50), 1.4210855e-14f);
			float fTemp56 = std::min<float>(3.4028235e+38f, 1.0f / fTemp55);
			float fTemp57 = std::max<float>(((iTemp52) ? fTemp50 : fTemp51), 1.4210855e-14f);
			float fTemp58 = std::sqrt(fTemp56 * fTemp57);
			float fTemp59 = fTemp56 * std::min<float>(3.4028235e+38f, 1.0f / fTemp58);
			float fTemp60 = fTemp59 * (1.0f - fTemp31 * fTemp56 * fTemp54);
			float fTemp61 = std::min<float>(3.4028235e+38f, 1.0f / fTemp57) - fTemp56;
			float fTemp62 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(2.0f * fTemp60), std::fabs(fTemp61)));
			float fTemp63 = std::min<float>(3.4028235e+38f, 1.0f / fTemp62);
			fVec8[0] = fTemp63;
			float fTemp64 = fTemp58 * fTemp62;
			float fTemp65 = ((iTemp53) ? -(fTemp64 * fRec12[1] * fVec8[1]) : fRec13[1]);
			float fTemp66 = ((iTemp53) ? -(fTemp64 * fVec8[1] * fRec13[1]) : fRec12[1]);
			float fTemp67 = fTemp55 * fTemp58 * (fSlow4 * fRec8[0] * fTemp35 * fTemp62 - (fTemp59 * (fTemp57 + 2.0f * fTemp31 * fTemp54) * fTemp66 + fTemp65));
			float fTemp68 = float(1 - 2 * iTemp52);
			fRec12[0] = fTemp68 * (fTemp66 + 0.5f * fTemp67);
			float fTemp69 = fTemp66 + 0.25f * fTemp67;
			float fTemp70 = fTemp58 * fTemp69;
			fRec13[0] = fTemp68 * (fTemp65 + 2.0f * fTemp70);
			float fRec14 = fTemp63 * (2.0f * fTemp60 * fTemp69 + fTemp61 * (fTemp65 + fTemp70));
			float fTemp71 = -0.5f * fConst3 * fTemp39;
			float fTemp72 = fTemp44 + fSlow6 * fTemp41 * Ffi_modalbar_faustpower2_f(std::cos(fTemp71));
			float fTemp73 = fTemp44 + fSlow6 * fTemp41 * Ffi_modalbar_faustpower2_f(std::sin(fTemp71));
			int iTemp74 = fTemp73 > fTemp72;
			iVec9[0] = iTemp74;
			int iTemp75 = iTemp74 != iVec9[1];
			float fTemp76 = fTemp42 + 1.0f;
			float fTemp77 = std::max<float>(((iTemp74) ? fTemp73 : fTemp72), 1.4210855e-14f);
			float fTemp78 = std::min<float>(3.4028235e+38f, 1.0f / fTemp77);
			float fTemp79 = std::max<float>(((iTemp74) ? fTemp72 : fTemp73), 1.4210855e-14f);
			float fTemp80 = std::sqrt(fTemp78 * fTemp79);
			float fTemp81 = fTemp78 * std::min<float>(3.4028235e+38f, 1.0f / fTemp80);
			float fTemp82 = fTemp81 * (1.0f - fTemp43 * fTemp78 * fTemp76);
			float fTemp83 = std::min<float>(3.4028235e+38f, 1.0f / fTemp79) - fTemp78;
			float fTemp84 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(2.0f * fTemp82), std::fabs(fTemp83)));
			float fTemp85 = std::min<float>(3.4028235e+38f, 1.0f / fTemp84);
			fVec10[0] = fTemp85;
			float fTemp86 = fTemp80 * fTemp84;
			float fTemp87 = ((iTemp75) ? -(fTemp86 * fRec15[1] * fVec10[1]) : fRec16[1]);
			float fTemp88 = ((iTemp75) ? -(fTemp86 * fVec10[1] * fRec16[1]) : fRec15[1]);
			float fTemp89 = fTemp77 * fTemp80 * (fSlow4 * fRec8[0] * fTemp47 * fTemp84 - (fTemp81 * (fTemp79 + 2.0f * fTemp43 * fTemp76) * fTemp88 + fTemp87));
			float fTemp90 = float(1 - 2 * iTemp74);
			fRec15[0] = fTemp90 * (fTemp88 + 0.5f * fTemp89);
			float fTemp91 = fTemp88 + 0.25f * fTemp89;
			float fTemp92 = fTemp80 * fTemp91;
			fRec16[0] = fTemp90 * (fTemp87 + 2.0f * fTemp92);
			float fRec17 = fTemp85 * (2.0f * fTemp82 * fTemp91 + fTemp83 * (fTemp87 + fTemp92));
			float fTemp93 = -0.5f * fConst3 * fTemp15;
			float fTemp94 = fTemp20 + fSlow6 * fTemp17 * Ffi_modalbar_faustpower2_f(std::cos(fTemp93));
			float fTemp95 = fTemp20 + fSlow6 * fTemp17 * Ffi_modalbar_faustpower2_f(std::sin(fTemp93));
			int iTemp96 = fTemp95 > fTemp94;
			iVec11[0] = iTemp96;
			int iTemp97 = iTemp96 != iVec11[1];
			float fTemp98 = fTemp18 + 1.0f;
			float fTemp99 = std::max<float>(((iTemp96) ? fTemp95 : fTemp94), 1.4210855e-14f);
			float fTemp100 = std::min<float>(3.4028235e+38f, 1.0f / fTemp99);
			float fTemp101 = std::max<float>(((iTemp96) ? fTemp94 : fTemp95), 1.4210855e-14f);
			float fTemp102 = std::sqrt(fTemp100 * fTemp101);
			float fTemp103 = fTemp100 * std::min<float>(3.4028235e+38f, 1.0f / fTemp102);
			float fTemp104 = fTemp103 * (1.0f - fTemp19 * fTemp100 * fTemp98);
			float fTemp105 = std::min<float>(3.4028235e+38f, 1.0f / fTemp101) - fTemp100;
			float fTemp106 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(2.0f * fTemp104), std::fabs(fTemp105)));
			float fTemp107 = std::min<float>(3.4028235e+38f, 1.0f / fTemp106);
			fVec12[0] = fTemp107;
			float fTemp108 = fTemp102 * fTemp106;
			float fTemp109 = ((iTemp97) ? -(fTemp108 * fRec18[1] * fVec12[1]) : fRec19[1]);
			float fTemp110 = ((iTemp97) ? -(fTemp108 * fVec12[1] * fRec19[1]) : fRec18[1]);
			float fTemp111 = fTemp99 * fTemp102 * (fSlow4 * fRec8[0] * fTemp23 * fTemp106 - (fTemp103 * (fTemp101 + 2.0f * fTemp19 * fTemp98) * fTemp110 + fTemp109));
			float fTemp112 = float(1 - 2 * iTemp96);
			fRec18[0] = fTemp112 * (fTemp110 + 0.5f * fTemp111);
			float fTemp113 = fTemp110 + 0.25f * fTemp111;
			float fTemp114 = fTemp102 * fTemp113;
			fRec19[0] = fTemp112 * (fTemp109 + 2.0f * fTemp114);
			float fRec20 = fTemp107 * (2.0f * fTemp104 * fTemp113 + fTemp105 * (fTemp109 + fTemp114));
			float fTemp115 = -0.5f * fConst3 * fTemp3;
			float fTemp116 = fTemp8 + fSlow6 * fTemp5 * Ffi_modalbar_faustpower2_f(std::cos(fTemp115));
			float fTemp117 = fTemp8 + fSlow6 * fTemp5 * Ffi_modalbar_faustpower2_f(std::sin(fTemp115));
			int iTemp118 = fTemp117 > fTemp116;
			iVec13[0] = iTemp118;
			int iTemp119 = iTemp118 != iVec13[1];
			float fTemp120 = fTemp6 + 1.0f;
			float fTemp121 = std::max<float>(((iTemp118) ? fTemp117 : fTemp116), 1.4210855e-14f);
			float fTemp122 = std::min<float>(3.4028235e+38f, 1.0f / fTemp121);
			float fTemp123 = std::max<float>(((iTemp118) ? fTemp116 : fTemp117), 1.4210855e-14f);
			float fTemp124 = std::sqrt(fTemp122 * fTemp123);
			float fTemp125 = fTemp122 * std::min<float>(3.4028235e+38f, 1.0f / fTemp124);
			float fTemp126 = fTemp125 * (1.0f - fTemp7 * fTemp122 * fTemp120);
			float fTemp127 = std::min<float>(3.4028235e+38f, 1.0f / fTemp123) - fTemp122;
			float fTemp128 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(2.0f * fTemp126), std::fabs(fTemp127)));
			float fTemp129 = std::min<float>(3.4028235e+38f, 1.0f / fTemp128);
			fVec14[0] = fTemp129;
			float fTemp130 = fTemp124 * fTemp128;
			float fTemp131 = ((iTemp119) ? -(fTemp130 * fRec21[1] * fVec14[1]) : fRec22[1]);
			float fTemp132 = ((iTemp119) ? -(fTemp130 * fVec14[1] * fRec22[1]) : fRec21[1]);
			float fTemp133 = fTemp121 * fTemp124 * (fSlow4 * fRec8[0] * fTemp11 * fTemp128 - (fTemp125 * (fTemp123 + 2.0f * fTemp7 * fTemp120) * fTemp132 + fTemp131));
			float fTemp134 = float(1 - 2 * iTemp118);
			fRec21[0] = fTemp134 * (fTemp132 + 0.5f * fTemp133);
			float fTemp135 = fTemp132 + 0.25f * fTemp133;
			float fTemp136 = fTemp124 * fTemp135;
			fRec22[0] = fTemp134 * (fTemp131 + 2.0f * fTemp136);
			float fRec23 = fTemp129 * (2.0f * fTemp126 * fTemp135 + fTemp127 * (fTemp131 + fTemp136));
			float fTemp137 = fRec23 + fRec20 + fRec17 + fRec14;
			float fTemp138 = fTemp137 + fSlow4 * fRec8[0] * (fSlow16 + fTemp48) - fSlow16 * (fTemp137 + fSlow4 * fRec8[0] * fTemp48);
			fVec15[0] = fSlow17;
			fRec24[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec15[1] - fSlow17) + fRec24[1]);
			float fTemp139 = 1.0f - fRec24[0] - fSlow17;
			int iTemp140 = 1 - iVec1[1];
			int iTemp141 = iSlow21 + iRec27[1];
			iRec26[0] = ((iTemp140) ? 0 : (iSlow22 + iRec26[1] + (iTemp141 >> 24)) & 1073741823);
			iRec27[0] = ((iTemp140) ? 0 : iTemp141 & 16777215);
			float fTemp142 = fSlow23 * ftbl1Ffi_modalbarSIG1[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec26[0] >> 6)), 65535))] + 1.0f;
			float fTemp143 = fTemp142 * fTemp138;
			fVec17[0] = fTemp143;
			float fTemp144 = fSlow17 + fRec24[0];
			float fTemp145 = fTemp144 * (fSlow27 * (fTemp143 + fVec17[1]) + 3.1415927f * fTemp143 * (fSlow26 + fSlow25 * fTemp143));
			float fTemp146 = fTemp47 * fTemp78 + fTemp35 * fTemp56 + fTemp23 * fTemp100 + fTemp11 * fTemp122;
			float fTemp147 = fTemp137 + fSlow4 * fRec8[0] * (fSlow16 + fTemp146) - fSlow16 * (fSlow4 * fRec8[0] * fTemp146 + fTemp137);
			float fTemp148 = fTemp147 * fTemp142;
			fVec18[0] = fTemp148;
			float fTemp149 = fTemp144 * (fSlow29 * fTemp148 + fSlow27 * (fTemp148 + fVec18[1]) + fSlow28 * Ffi_modalbar_faustpower2_f(fTemp147) * Ffi_modalbar_faustpower2_f(fTemp142));
			float fTemp150 = std::sin(fTemp149);
			float fTemp151 = std::cos(fTemp149);
			float fTemp152 = fTemp148 * fTemp151 - fTemp150 * fRec28[1];
			float fTemp153 = fTemp151 * fTemp152 - fTemp150 * fRec29[1];
			float fTemp154 = fTemp151 * fTemp153 - fTemp150 * fRec30[1];
			float fTemp155 = fTemp151 * fTemp154 - fTemp150 * fRec31[1];
			float fTemp156 = fTemp151 * fTemp155 - fTemp150 * fRec32[1];
			fRec33[0] = fTemp151 * fTemp156 - fTemp150 * fRec33[1];
			fRec32[0] = fTemp150 * fTemp156 + fTemp151 * fRec33[1];
			fRec31[0] = fTemp150 * fTemp155 + fTemp151 * fRec32[1];
			fRec30[0] = fTemp150 * fTemp154 + fTemp151 * fRec31[1];
			fRec29[0] = fTemp150 * fTemp153 + fTemp151 * fRec30[1];
			fRec28[0] = fTemp150 * fTemp152 + fTemp151 * fRec29[1];
			fVec19[0] = fSlow31;
			fRec36[0] = fConst1 * (std::min<float>(3.4028235e+38f, fVec19[1] - fSlow31) + fRec36[1]);
			float fTemp157 = fConst4 * (fSlow33 + fSlow32 * (fSlow31 + fRec36[0]));
			float fTemp158 = 1.0737418e+09f * (fTemp157 - std::rint(fTemp157));
			float fTemp159 = std::floor(fTemp158);
			int iTemp160 = iRec35[1] + int(16777216.0f * (fTemp158 - fTemp159));
			iRec34[0] = ((iTemp140) ? 0 : (iRec34[1] + int(fTemp159) + (iTemp160 >> 24)) & 1073741823);
			iRec35[0] = ((iTemp140) ? 0 : iTemp160 & 16777215);
			float fTemp161 = 3.1415927f * fTemp144 * ftbl1Ffi_modalbarSIG1[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec34[0] >> 6)), 65535))];
			float fTemp162 = std::sin(fTemp161);
			float fTemp163 = std::cos(fTemp161);
			float fTemp164 = fTemp148 * fTemp163 - fTemp162 * fRec37[1];
			float fTemp165 = fTemp163 * fTemp164 - fTemp162 * fRec38[1];
			float fTemp166 = fTemp163 * fTemp165 - fTemp162 * fRec39[1];
			float fTemp167 = fTemp163 * fTemp166 - fTemp162 * fRec40[1];
			float fTemp168 = fTemp163 * fTemp167 - fTemp162 * fRec41[1];
			fRec42[0] = fTemp163 * fTemp168 - fTemp162 * fRec42[1];
			fRec41[0] = fTemp162 * fTemp168 + fTemp163 * fRec42[1];
			fRec40[0] = fTemp162 * fTemp167 + fTemp163 * fRec41[1];
			fRec39[0] = fTemp162 * fTemp166 + fTemp163 * fRec40[1];
			fRec38[0] = fTemp162 * fTemp165 + fTemp163 * fRec39[1];
			fRec37[0] = fTemp162 * fTemp164 + fTemp163 * fRec38[1];
			float fTemp169 = fRec37[1] * fTemp163;
			float fTemp170 = fSlow34 * (fTemp169 + fTemp142 * fTemp162 * fTemp138) + fSlow30 * (fTemp144 * (fTemp143 * std::sin(fTemp145) + fRec28[1] * std::cos(fTemp145)) + fTemp142 * fTemp139 * fTemp138);
			fVec20[IOTA0 & 8191] = fTemp170;
			fVec21[0] = fSlow35;
			fRec43[0] = fConst1 * (fRec43[1] + std::min<float>(3.4028235e+38f, fVec21[1] - fSlow35));
			float fTemp171 = 1.0f - fRec43[0] - fSlow35;
			float fTemp172 = fSlow34 * (fTemp148 * fTemp162 + fTemp169) + fSlow30 * (fTemp144 * (fTemp148 * fTemp150 + fRec28[1] * fTemp151) + fTemp148 * fTemp139);
			fVec22[IOTA0 & 8191] = fTemp172;
			float fTemp173 = fSlow35 + fRec43[0];
			float fTemp174 = fSlow40 * fTemp173 * fVec22[(IOTA0 - iSlow39) & 8191];
			float fTemp175 = fRec48[1] - fRec54[1];
			fRec54[0] = fRec54[1] + fConst8 * fTemp175;
			float fRec55 = fRec54[1] + fConst7 * fTemp175;
			float fTemp176 = fSlow42 * (fRec48[1] + fSlow43 * fRec55);
			fVec23[0] = fTemp176;
			fRec56[0] = fSlow47 * (fRec56[1] + std::min<float>(3.4028235e+38f, fVec23[1] - fTemp176));
			fVec24[IOTA0 & 65535] = 0.35355338f * (fRec56[0] + fTemp176) + 1e-20f;
			float fTemp177 = fVec24[(IOTA0 - iConst15) & 65535] + fTemp174 - 0.6f * fRec52[1];
			fVec25[IOTA0 & 8191] = fTemp177;
			fRec52[0] = fVec25[(IOTA0 - iConst16) & 8191];
			float fRec53 = 0.6f * fTemp177;
			float fTemp178 = fSlow48 * fTemp173 * fTemp172;
			float fTemp179 = fRec44[1] - fRec59[1];
			fRec59[0] = fRec59[1] + fConst8 * fTemp179;
			float fRec60 = fRec59[1] + fConst7 * fTemp179;
			float fTemp180 = fSlow49 * (fRec44[1] + fSlow50 * fRec60);
			fVec26[0] = fTemp180;
			fRec61[0] = fSlow54 * (fRec61[1] + std::min<float>(3.4028235e+38f, fVec26[1] - fTemp180));
			fVec27[IOTA0 & 32767] = 0.35355338f * (fRec61[0] + fTemp180) + 1e-20f;
			float fTemp181 = fVec27[(IOTA0 - iConst22) & 32767] + fTemp178 - 0.6f * fRec57[1];
			fVec28[IOTA0 & 4095] = fTemp181;
			fRec57[0] = fVec28[(IOTA0 - iConst23) & 4095];
			float fRec58 = 0.6f * fTemp181;
			float fTemp182 = fRec58 + fRec53;
			float fTemp183 = fRec46[1] - fRec64[1];
			fRec64[0] = fRec64[1] + fConst8 * fTemp183;
			float fRec65 = fRec64[1] + fConst7 * fTemp183;
			float fTemp184 = fSlow55 * (fRec46[1] + fSlow56 * fRec65);
			fVec29[0] = fTemp184;
			fRec66[0] = fSlow60 * (fRec66[1] + std::min<float>(3.4028235e+38f, fVec29[1] - fTemp184));
			fVec30[IOTA0 & 32767] = 0.35355338f * (fRec66[0] + fTemp184) + 1e-20f;
			float fTemp185 = fVec30[(IOTA0 - iConst29) & 32767] - (fTemp178 + 0.6f * fRec62[1]);
			fVec31[IOTA0 & 8191] = fTemp185;
			fRec62[0] = fVec31[(IOTA0 - iConst30) & 8191];
			float fRec63 = 0.6f * fTemp185;
			float fTemp186 = fRec50[1] - fRec69[1];
			fRec69[0] = fRec69[1] + fConst8 * fTemp186;
			float fRec70 = fRec69[1] + fConst7 * fTemp186;
			float fTemp187 = fSlow61 * (fRec50[1] + fSlow62 * fRec70);
			fVec32[0] = fTemp187;
			fRec71[0] = fSlow66 * (fRec71[1] + std::min<float>(3.4028235e+38f, fVec32[1] - fTemp187));
			fVec33[IOTA0 & 32767] = 0.35355338f * (fRec71[0] + fTemp187) + 1e-20f;
			float fTemp188 = fVec33[(IOTA0 - iConst36) & 32767] - (fTemp174 + 0.6f * fRec67[1]);
			fVec34[IOTA0 & 4095] = fTemp188;
			fRec67[0] = fVec34[(IOTA0 - iConst37) & 4095];
			float fRec68 = 0.6f * fTemp188;
			float fTemp189 = fRec68 + fRec63 + fTemp182;
			float fTemp190 = fRec45[1] - fRec74[1];
			fRec74[0] = fRec74[1] + fConst8 * fTemp190;
			float fRec75 = fRec74[1] + fConst7 * fTemp190;
			float fTemp191 = fSlow67 * (fRec45[1] + fSlow68 * fRec75);
			fVec35[0] = fTemp191;
			fRec76[0] = fSlow72 * (fRec76[1] + std::min<float>(3.4028235e+38f, fVec35[1] - fTemp191));
			fVec36[IOTA0 & 65535] = 0.35355338f * (fRec76[0] + fTemp191) + 1e-20f;
			float fTemp192 = fVec36[(IOTA0 - iConst43) & 65535] + fTemp178 + 0.6f * fRec72[1];
			fVec37[IOTA0 & 8191] = fTemp192;
			fRec72[0] = fVec37[(IOTA0 - iConst44) & 8191];
			float fRec73 = -(0.6f * fTemp192);
			float fTemp193 = fRec49[1] - fRec79[1];
			fRec79[0] = fRec79[1] + fConst8 * fTemp193;
			float fRec80 = fRec79[1] + fConst7 * fTemp193;
			float fTemp194 = fSlow73 * (fRec49[1] + fSlow74 * fRec80);
			fVec38[0] = fTemp194;
			fRec81[0] = fSlow78 * (fRec81[1] + std::min<float>(3.4028235e+38f, fVec38[1] - fTemp194));
			fVec39[IOTA0 & 65535] = 0.35355338f * (fRec81[0] + fTemp194) + 1e-20f;
			float fTemp195 = fVec39[(IOTA0 - iConst50) & 65535] + fTemp174 + 0.6f * fRec77[1];
			fVec40[IOTA0 & 8191] = fTemp195;
			fRec77[0] = fVec40[(IOTA0 - iConst51) & 8191];
			float fRec78 = -(0.6f * fTemp195);
			float fTemp196 = fRec47[1] - fRec84[1];
			fRec84[0] = fRec84[1] + fConst8 * fTemp196;
			float fRec85 = fRec84[1] + fConst7 * fTemp196;
			float fTemp197 = fSlow79 * (fRec47[1] + fSlow80 * fRec85);
			fVec41[0] = fTemp197;
			fRec86[0] = fSlow84 * (fRec86[1] + std::min<float>(3.4028235e+38f, fVec41[1] - fTemp197));
			fVec42[IOTA0 & 65535] = 0.35355338f * (fRec86[0] + fTemp197) + 1e-20f;
			float fTemp198 = 0.6f * fRec82[1] + fVec42[(IOTA0 - iConst57) & 65535];
			fVec43[IOTA0 & 8191] = fTemp198 - fTemp178;
			fRec82[0] = fVec43[(IOTA0 - iConst58) & 8191];
			float fRec83 = 0.6f * (fTemp178 - fTemp198);
			float fTemp199 = fRec51[1] - fRec89[1];
			fRec89[0] = fRec89[1] + fConst8 * fTemp199;
			float fRec90 = fRec89[1] + fConst7 * fTemp199;
			float fTemp200 = fSlow85 * (fRec51[1] + fSlow86 * fRec90);
			fVec44[0] = fTemp200;
			fRec91[0] = fSlow90 * (fRec91[1] + std::min<float>(3.4028235e+38f, fVec44[1] - fTemp200));
			fVec45[IOTA0 & 65535] = 0.35355338f * (fRec91[0] + fTemp200) + 1e-20f;
			float fTemp201 = 0.6f * fRec87[1] + fVec45[(IOTA0 - iConst64) & 65535];
			fVec46[IOTA0 & 4095] = fTemp201 - fTemp174;
			fRec87[0] = fVec46[(IOTA0 - iConst65) & 4095];
			float fRec88 = 0.6f * (fTemp174 - fTemp201);
			fRec44[0] = fRec87[1] + fRec82[1] + fRec77[1] + fRec72[1] + fRec67[1] + fRec62[1] + fRec52[1] + fRec57[1] + fRec88 + fRec83 + fRec78 + fRec73 + fTemp189;
			fRec45[0] = fRec67[1] + fRec62[1] + fRec52[1] + fRec57[1] + fTemp189 - (fRec87[1] + fRec82[1] + fRec77[1] + fRec72[1] + fRec88 + fRec83 + fRec73 + fRec78);
			float fTemp202 = fRec63 + fRec68;
			fRec46[0] = fRec77[1] + fRec72[1] + fRec52[1] + fRec57[1] + fRec78 + fRec73 + fTemp182 - (fRec87[1] + fRec82[1] + fRec67[1] + fRec62[1] + fRec88 + fRec83 + fTemp202);
			fRec47[0] = fRec87[1] + fRec82[1] + fRec52[1] + fRec57[1] + fRec88 + fRec83 + fTemp182 - (fRec77[1] + fRec72[1] + fRec67[1] + fRec62[1] + fRec78 + fRec73 + fTemp202);
			float fTemp203 = fRec53 + fRec68;
			float fTemp204 = fRec58 + fRec63;
			fRec48[0] = fRec82[1] + fRec72[1] + fRec62[1] + fRec57[1] + fRec83 + fRec73 + fTemp204 - (fRec87[1] + fRec77[1] + fRec67[1] + fRec52[1] + fRec88 + fRec78 + fTemp203);
			fRec49[0] = fRec87[1] + fRec77[1] + fRec62[1] + fRec57[1] + fRec88 + fRec78 + fTemp204 - (fRec82[1] + fRec72[1] + fRec67[1] + fRec52[1] + fRec83 + fRec73 + fTemp203);
			float fTemp205 = fRec53 + fRec63;
			float fTemp206 = fRec58 + fRec68;
			fRec50[0] = fRec87[1] + fRec72[1] + fRec67[1] + fRec57[1] + fRec88 + fRec73 + fTemp206 - (fRec82[1] + fRec77[1] + fRec62[1] + fRec52[1] + fRec83 + fRec78 + fTemp205);
			fRec51[0] = fRec82[1] + fRec77[1] + fRec67[1] + fRec57[1] + fRec83 + fRec78 + fTemp206 - (fRec87[1] + fRec72[1] + fRec62[1] + fRec52[1] + fRec88 + fRec73 + fTemp205);
			output0[i0] = FAUSTFLOAT(fSlow91 * (fRec45[0] + fRec46[0]) + fSlow38 * fTemp171 * fTemp170);
			output1[i0] = FAUSTFLOAT(fSlow91 * (fRec45[0] - fRec46[0]) + fSlow92 * fTemp171 * fVec20[(IOTA0 - iSlow39) & 8191]);
			iVec0[1] = iVec0[0];
			iVec1[1] = iVec1[0];
			fRec0[1] = fRec0[0];
			iVec2[1] = iVec2[0];
			fVec3[1] = fVec3[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fVec4[1] = fVec4[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fVec5[1] = fVec5[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fVec6[1] = fVec6[0];
			fRec7[1] = fRec7[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec8[1] = fRec8[0];
			iVec7[1] = iVec7[0];
			fVec8[1] = fVec8[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			iVec9[1] = iVec9[0];
			fVec10[1] = fVec10[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			iVec11[1] = iVec11[0];
			fVec12[1] = fVec12[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			iVec13[1] = iVec13[0];
			fVec14[1] = fVec14[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fVec15[1] = fVec15[0];
			fRec24[1] = fRec24[0];
			iRec26[1] = iRec26[0];
			iRec27[1] = iRec27[0];
			fVec17[1] = fVec17[0];
			fVec18[1] = fVec18[0];
			fRec33[1] = fRec33[0];
			fRec32[1] = fRec32[0];
			fRec31[1] = fRec31[0];
			fRec30[1] = fRec30[0];
			fRec29[1] = fRec29[0];
			fRec28[1] = fRec28[0];
			fVec19[1] = fVec19[0];
			fRec36[1] = fRec36[0];
			iRec34[1] = iRec34[0];
			iRec35[1] = iRec35[0];
			fRec42[1] = fRec42[0];
			fRec41[1] = fRec41[0];
			fRec40[1] = fRec40[0];
			fRec39[1] = fRec39[0];
			fRec38[1] = fRec38[0];
			fRec37[1] = fRec37[0];
			IOTA0 = IOTA0 + 1;
			fVec21[1] = fVec21[0];
			fRec43[1] = fRec43[0];
			fRec54[1] = fRec54[0];
			fVec23[1] = fVec23[0];
			fRec56[1] = fRec56[0];
			fRec52[1] = fRec52[0];
			fRec59[1] = fRec59[0];
			fVec26[1] = fVec26[0];
			fRec61[1] = fRec61[0];
			fRec57[1] = fRec57[0];
			fRec64[1] = fRec64[0];
			fVec29[1] = fVec29[0];
			fRec66[1] = fRec66[0];
			fRec62[1] = fRec62[0];
			fRec69[1] = fRec69[0];
			fVec32[1] = fVec32[0];
			fRec71[1] = fRec71[0];
			fRec67[1] = fRec67[0];
			fRec74[1] = fRec74[0];
			fVec35[1] = fVec35[0];
			fRec76[1] = fRec76[0];
			fRec72[1] = fRec72[0];
			fRec79[1] = fRec79[0];
			fVec38[1] = fVec38[0];
			fRec81[1] = fRec81[0];
			fRec77[1] = fRec77[0];
			fRec84[1] = fRec84[0];
			fVec41[1] = fVec41[0];
			fRec86[1] = fRec86[0];
			fRec82[1] = fRec82[0];
			fRec89[1] = fRec89[0];
			fVec44[1] = fVec44[0];
			fRec91[1] = fRec91[0];
			fRec87[1] = fRec87[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
			fRec46[1] = fRec46[0];
			fRec47[1] = fRec47[0];
			fRec48[1] = fRec48[0];
			fRec49[1] = fRec49[0];
			fRec50[1] = fRec50[0];
			fRec51[1] = fRec51[0];
		}
	}
};
}
dsp* makeFfi_modalbar()    { return new inFfi_modalbar::Ffi_modalbar(); }

class Ffi_tunedSIG0 {
  private:
	int iVec16[2];
	int iRec29[2];
  public:
	int getNumInputsFfi_tunedSIG0() {
		return 0;
	}
	int getNumOutputsFfi_tunedSIG0() {
		return 1;
	}
	void instanceInitFfi_tunedSIG0(int sample_rate) {
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			iVec16[l41] = 0;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			iRec29[l42] = 0;
		}
	}
	void fillFfi_tunedSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec16[0] = 1;
			iRec29[0] = (iVec16[1] + iRec29[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec29[0]));
			iVec16[1] = iVec16[0];
			iRec29[1] = iRec29[0];
		}
	}
};
static Ffi_tunedSIG0* newFfi_tunedSIG0() { return (Ffi_tunedSIG0*)new Ffi_tunedSIG0(); }
static void deleteFfi_tunedSIG0(Ffi_tunedSIG0* dsp) { delete dsp; }
static float Ffi_tuned_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Ffi_tunedSIG0[65536];
class Ffi_tuned : public dsp {
 private:
	FAUSTFLOAT fEntry0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst3;
	float fConst4;
	int iVec0[2];
	int iVec1[2];
	float fConst5;
	float fVec2[2];
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT fEntry2;
	FAUSTFLOAT fButton0;
	float fVec3[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int iRec8[2];
	float fConst6;
	float fRec9[2];
	float fConst7;
	float fConst8;
	float fConst9;
	FAUSTFLOAT fHslider2;
	int IOTA0;
	float fVec4[8192];
	float fRec5[2];
	float fRec6[2];
	float fRec4[2];
	float fRec0[2];
	float fConst10;
	int iVec5[2];
	float fVec6[2];
	float fVec7[4096];
	float fConst11;
	float fRec11[2];
	float fRec12[2];
	float fRec10[2];
	float fRec1[2];
	float fConst12;
	int iVec8[2];
	float fVec9[2];
	float fVec10[1024];
	float fConst13;
	float fRec15[2];
	float fRec16[2];
	float fRec14[2];
	float fRec2[2];
	float fConst14;
	int iVec11[2];
	float fVec12[2];
	float fVec13[1024];
	float fConst15;
	float fRec19[2];
	float fRec20[2];
	float fRec18[2];
	float fRec3[2];
	float fVec14[2];
	FAUSTFLOAT fEntry3;
	FAUSTFLOAT fHslider3;
	float fVec15[2];
	float fConst16;
	float fRec22[2];
	float fRec28[2];
	float fRec27[2];
	float fRec26[2];
	float fRec25[2];
	float fRec24[2];
	float fRec23[2];
	FAUSTFLOAT fHslider4;
	float fVec17[2];
	float fRec32[2];
	float fConst17;
	int iRec30[2];
	int iRec31[2];
	float fRec38[2];
	float fRec37[2];
	float fRec36[2];
	float fRec35[2];
	float fRec34[2];
	float fRec33[2];
	float fVec18[8192];
	FAUSTFLOAT fHslider5;
	float fVec19[2];
	float fRec39[2];
	FAUSTFLOAT fHslider6;
	float fVec20[8192];
	FAUSTFLOAT fHslider7;
	float fConst18;
	float fConst20;
	float fConst21;
	float fRec50[2];
	FAUSTFLOAT fHslider8;
	float fConst24;
	float fConst25;
	float fVec21[2];
	float fConst26;
	float fRec52[2];
	float fVec22[65536];
	int iConst28;
	float fVec23[8192];
	int iConst29;
	float fRec48[2];
	float fRec55[2];
	float fConst32;
	float fConst33;
	float fVec24[2];
	float fRec57[2];
	float fVec25[32768];
	int iConst35;
	float fVec26[4096];
	int iConst36;
	float fRec53[2];
	float fRec60[2];
	float fConst39;
	float fConst40;
	float fVec27[2];
	float fRec62[2];
	float fVec28[32768];
	int iConst42;
	float fVec29[8192];
	int iConst43;
	float fRec58[2];
	float fRec65[2];
	float fConst46;
	float fConst47;
	float fVec30[2];
	float fRec67[2];
	float fVec31[32768];
	int iConst49;
	float fVec32[4096];
	int iConst50;
	float fRec63[2];
	float fRec70[2];
	float fConst53;
	float fConst54;
	float fVec33[2];
	float fRec72[2];
	float fVec34[65536];
	int iConst56;
	float fVec35[8192];
	int iConst57;
	float fRec68[2];
	float fRec75[2];
	float fConst60;
	float fConst61;
	float fVec36[2];
	float fRec77[2];
	float fVec37[65536];
	int iConst63;
	float fVec38[8192];
	int iConst64;
	float fRec73[2];
	float fRec80[2];
	float fConst67;
	float fConst68;
	float fVec39[2];
	float fRec82[2];
	float fVec40[65536];
	int iConst70;
	float fVec41[8192];
	int iConst71;
	float fRec78[2];
	float fRec85[2];
	float fConst74;
	float fConst75;
	float fVec42[2];
	float fRec87[2];
	float fVec43[65536];
	int iConst77;
	float fVec44[4096];
	int iConst78;
	float fRec83[2];
	float fRec40[2];
	float fRec41[2];
	float fRec42[2];
	float fRec43[2];
	float fRec44[2];
	float fRec45[2];
	float fRec46[2];
	float fRec47[2];
 public:
	Ffi_tuned() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Ffi_tunedSIG0* sig0 = newFfi_tunedSIG0();
		sig0->instanceInitFfi_tunedSIG0(sample_rate);
		sig0->fillFfi_tunedSIG0(65536, ftbl0Ffi_tunedSIG0);
		deleteFfi_tunedSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 3.1415927f / fConst0;
		float fConst2 = 100.53097f / fConst0;
		fConst3 = 4.0f * (1.0f - fConst2);
		fConst4 = 10106.475f / Ffi_tuned_faustpower2_f(fConst0);
		fConst5 = 201.06194f * ((2.0f - fConst2) / fConst0);
		fConst6 = 1.0f / std::max<float>(1.0f, 0.01f * fConst0);
		fConst7 = std::max<float>(1.0f, 0.02f * fConst0);
		fConst8 = 1.0f / fConst7;
		fConst9 = 0.1f / std::max<float>(1.0f, 0.005f * fConst0);
		fConst10 = 12.628697f / fConst0;
		fConst11 = 0.24876617f * fConst0;
		fConst12 = 33.673157f / fConst0;
		fConst13 = 0.09329665f * fConst0;
		fConst14 = 56.767654f / fConst0;
		fConst15 = 0.055341247f * fConst0;
		fConst16 = 1.0f - 44.1f / fConst0;
		fConst17 = 1.0f / fConst0;
		fConst18 = 0.5f * fConst0;
		float fConst19 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst20 = fConst19 * std::min<float>(3.4028235e+38f, 1.0f / (fConst19 + 1.0f));
		fConst21 = 2.0f * fConst20;
		float fConst22 = std::floor(0.174713f * fConst0 + 0.5f);
		float fConst23 = fConst22 / fConst0;
		fConst24 = 3.4538777f * fConst23;
		fConst25 = 2.3025851f * fConst23;
		fConst26 = ((6e+03f > (0.49f * fConst0)) ? -1.0f : std::cos(37699.113f / fConst0));
		float fConst27 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst28 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst22 + (-1.0f - fConst27))));
		iConst29 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst27 + -1.0f)));
		float fConst30 = std::floor(0.153129f * fConst0 + 0.5f);
		float fConst31 = fConst30 / fConst0;
		fConst32 = 3.4538777f * fConst31;
		fConst33 = 2.3025851f * fConst31;
		float fConst34 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst35 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst30 + (-1.0f - fConst34))));
		iConst36 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst34 + -1.0f)));
		float fConst37 = std::floor(0.127837f * fConst0 + 0.5f);
		float fConst38 = fConst37 / fConst0;
		fConst39 = 3.4538777f * fConst38;
		fConst40 = 2.3025851f * fConst38;
		float fConst41 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst42 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst37 + (-1.0f - fConst41))));
		iConst43 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst41 + -1.0f)));
		float fConst44 = std::floor(0.125f * fConst0 + 0.5f);
		float fConst45 = fConst44 / fConst0;
		fConst46 = 3.4538777f * fConst45;
		fConst47 = 2.3025851f * fConst45;
		float fConst48 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst49 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst44 + (-1.0f - fConst48))));
		iConst50 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst48 + -1.0f)));
		float fConst51 = std::floor(0.210389f * fConst0 + 0.5f);
		float fConst52 = fConst51 / fConst0;
		fConst53 = 3.4538777f * fConst52;
		fConst54 = 2.3025851f * fConst52;
		float fConst55 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst56 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst51 + (-1.0f - fConst55))));
		iConst57 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst55 + -1.0f)));
		float fConst58 = std::floor(0.192303f * fConst0 + 0.5f);
		float fConst59 = fConst58 / fConst0;
		fConst60 = 3.4538777f * fConst59;
		fConst61 = 2.3025851f * fConst59;
		float fConst62 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst63 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst58 + (-1.0f - fConst62))));
		iConst64 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst62 + -1.0f)));
		float fConst65 = std::floor(0.256891f * fConst0 + 0.5f);
		float fConst66 = fConst65 / fConst0;
		fConst67 = 3.4538777f * fConst66;
		fConst68 = 2.3025851f * fConst66;
		float fConst69 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst70 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst65 + (-1.0f - fConst69))));
		iConst71 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst69 + -1.0f)));
		float fConst72 = std::floor(0.219991f * fConst0 + 0.5f);
		float fConst73 = fConst72 / fConst0;
		fConst74 = 3.4538777f * fConst73;
		fConst75 = 2.3025851f * fConst73;
		float fConst76 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst77 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst72 + (-1.0f - fConst76))));
		iConst78 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst76 + -1.0f)));
	}
	virtual void instanceResetUserInterface() {
		fEntry0 = FAUSTFLOAT(4.4e+02f);
		fEntry1 = FAUSTFLOAT(0.8f);
		fEntry2 = FAUSTFLOAT(0.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(1.0f);
		fHslider2 = FAUSTFLOAT(0.2f);
		fEntry3 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
		fHslider4 = FAUSTFLOAT(2.2e+02f);
		fHslider5 = FAUSTFLOAT(0.137f);
		fHslider6 = FAUSTFLOAT(0.6f);
		fHslider7 = FAUSTFLOAT(0.5f);
		fHslider8 = FAUSTFLOAT(0.72f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fVec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec3[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec8[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec9[l5] = 0.0f;
		}
		IOTA0 = 0;
		for (int l6 = 0; l6 < 8192; l6 = l6 + 1) {
			fVec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec6[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec0[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iVec5[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 4096; l13 = l13 + 1) {
			fVec7[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec11[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec12[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec10[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec1[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iVec8[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fVec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 1024; l20 = l20 + 1) {
			fVec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec15[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec16[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec14[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec2[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iVec11[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fVec12[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 1024; l27 = l27 + 1) {
			fVec13[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec19[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec20[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec18[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec3[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fVec14[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fVec15[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec22[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec28[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec27[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec26[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec25[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec24[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec23[l40] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fVec17[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec32[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			iRec30[l45] = 0;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			iRec31[l46] = 0;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec38[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec37[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec36[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec35[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec34[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec33[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 8192; l53 = l53 + 1) {
			fVec18[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fVec19[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec39[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 8192; l56 = l56 + 1) {
			fVec20[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec50[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fVec21[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec52[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 65536; l60 = l60 + 1) {
			fVec22[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 8192; l61 = l61 + 1) {
			fVec23[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec48[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec55[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fVec24[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec57[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 32768; l66 = l66 + 1) {
			fVec25[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 4096; l67 = l67 + 1) {
			fVec26[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec53[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec60[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fVec27[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec62[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 32768; l72 = l72 + 1) {
			fVec28[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 8192; l73 = l73 + 1) {
			fVec29[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec58[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec65[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fVec30[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec67[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 32768; l78 = l78 + 1) {
			fVec31[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 4096; l79 = l79 + 1) {
			fVec32[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec63[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec70[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fVec33[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec72[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 65536; l84 = l84 + 1) {
			fVec34[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 8192; l85 = l85 + 1) {
			fVec35[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec68[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec75[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fVec36[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec77[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 65536; l90 = l90 + 1) {
			fVec37[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 8192; l91 = l91 + 1) {
			fVec38[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec73[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec80[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fVec39[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fRec82[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 65536; l96 = l96 + 1) {
			fVec40[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 8192; l97 = l97 + 1) {
			fVec41[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			fRec78[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 2; l99 = l99 + 1) {
			fRec85[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = l100 + 1) {
			fVec42[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = l101 + 1) {
			fRec87[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 65536; l102 = l102 + 1) {
			fVec43[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 4096; l103 = l103 + 1) {
			fVec44[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			fRec83[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = l105 + 1) {
			fRec40[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = l106 + 1) {
			fRec41[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec42[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = l108 + 1) {
			fRec43[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 2; l109 = l109 + 1) {
			fRec44[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 2; l110 = l110 + 1) {
			fRec45[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = l111 + 1) {
			fRec46[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			fRec47[l112] = 0.0f;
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
	virtual Ffi_tuned* clone() {
		return new Ffi_tuned();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("tunedBar");
		ui_interface->openHorizontalBox("Basic_Parameters");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "tooltip", "Tone frequency");
		ui_interface->declare(&fEntry0, "unit", "Hz");
		ui_interface->addNumEntry("freq", &fEntry0, FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fEntry1, "1", "");
		ui_interface->declare(&fEntry1, "tooltip", "Gain (value between 0 and 1)");
		ui_interface->addNumEntry("gain", &fEntry1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fButton0, "1", "");
		ui_interface->declare(&fButton0, "tooltip", "noteOn = 1, noteOff = 0");
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Physical_and_Nonlinearity");
		ui_interface->openVerticalBox("Nonlinear_Filter_Parameters");
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "tooltip", "Frequency of the sine wave for the modulation of theta (works if Modulation Type=3)");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("Modulation_Frequency", &fHslider4, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.1f));
		ui_interface->declare(&fEntry3, "3", "");
		ui_interface->declare(&fEntry3, "tooltip", "0=theta is modulated by the incoming signal; 1=theta is modulated by the averaged incoming signal; 2=theta is modulated by the squared incoming signal; 3=theta is modulated by a sine wave of frequency freqMod; 4=theta is modulated by a sine wave of frequency freq;");
		ui_interface->addNumEntry("Modulation_Type", &fEntry3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "tooltip", "Nonlinearity factor (value between 0 and 1)");
		ui_interface->addHorizontalSlider("Nonlinearity", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Physical_Parameters");
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Base_Gain", &fHslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "tooltip", "Bow pressure on the instrument (Value between 0 and 1)");
		ui_interface->addHorizontalSlider("Bow_Pressure", &fHslider2, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fEntry2, "2", "");
		ui_interface->declare(&fEntry2, "tooltip", "0=Bow; 1=Strike");
		ui_interface->addNumEntry("Excitation_Selector", &fEntry2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Integration_Constant", &fHslider0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Reverb");
		ui_interface->addHorizontalSlider("reverbGain", &fHslider5, FAUSTFLOAT(0.137f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("roomSize", &fHslider8, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Spat");
		ui_interface->addHorizontalSlider("pan angle", &fHslider6, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("spatial width", &fHslider7, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fEntry0);
		float fSlow1 = fConst1 * fSlow0;
		float fSlow2 = fConst4 + fConst3 * Ffi_tuned_faustpower2_f(std::cos(fSlow1));
		float fSlow3 = fConst4 + fConst3 * Ffi_tuned_faustpower2_f(std::sin(fSlow1));
		int iSlow4 = fSlow3 > fSlow2;
		float fSlow5 = std::max<float>(((iSlow4) ? fSlow2 : fSlow3), 1.4210855e-14f);
		float fSlow6 = std::max<float>(((iSlow4) ? fSlow3 : fSlow2), 1.4210855e-14f);
		float fSlow7 = std::min<float>(3.4028235e+38f, 1.0f / fSlow6);
		float fSlow8 = std::sqrt(fSlow7 * fSlow5);
		float fSlow9 = fSlow7 * std::min<float>(3.4028235e+38f, 1.0f / fSlow8);
		float fSlow10 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow9), 0.0f));
		float fSlow11 = std::min<float>(3.4028235e+38f, 1.0f / fSlow10);
		float fSlow12 = fSlow8 * fSlow10;
		float fSlow13 = fSlow9 * (fConst5 + fSlow5);
		float fSlow14 = float(fEntry1);
		float fSlow15 = float(fEntry2);
		float fSlow16 = float(fButton0);
		float fSlow17 = fSlow16 * fSlow15 * fSlow14;
		float fSlow18 = float(fHslider0);
		float fSlow19 = 0.1f * float(fHslider1) + 0.9f;
		int iSlow20 = fSlow16 == 0.0f;
		float fSlow21 = float(fSlow16 > 0.0f);
		float fSlow22 = 0.1f * fSlow14 + 0.03f;
		float fSlow23 = 1e+01f - 9.0f * float(fHslider2);
		float fSlow24 = fSlow15 + -1.0f;
		int iSlow25 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst0 / fSlow0)));
		float fSlow26 = fSlow6 * fSlow8;
		float fSlow27 = float(1 - 2 * iSlow4);
		float fSlow28 = fSlow9 * fSlow11;
		float fSlow29 = fConst10 * fSlow0;
		float fSlow30 = fConst4 + fConst3 * Ffi_tuned_faustpower2_f(std::cos(fSlow29));
		float fSlow31 = fConst4 + fConst3 * Ffi_tuned_faustpower2_f(std::sin(fSlow29));
		int iSlow32 = fSlow31 > fSlow30;
		float fSlow33 = std::max<float>(((iSlow32) ? fSlow30 : fSlow31), 1.4210855e-14f);
		float fSlow34 = std::max<float>(((iSlow32) ? fSlow31 : fSlow30), 1.4210855e-14f);
		float fSlow35 = std::min<float>(3.4028235e+38f, 1.0f / fSlow34);
		float fSlow36 = std::sqrt(fSlow35 * fSlow33);
		float fSlow37 = fSlow35 * std::min<float>(3.4028235e+38f, 1.0f / fSlow36);
		float fSlow38 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow37), 0.0f));
		float fSlow39 = std::min<float>(3.4028235e+38f, 1.0f / fSlow38);
		float fSlow40 = fSlow36 * fSlow38;
		float fSlow41 = fSlow37 * (fConst5 + fSlow33);
		int iSlow42 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst11 / fSlow0)));
		float fSlow43 = fSlow34 * fSlow36;
		float fSlow44 = float(1 - 2 * iSlow32);
		float fSlow45 = fSlow37 * fSlow39;
		float fSlow46 = fConst12 * fSlow0;
		float fSlow47 = fConst4 + fConst3 * Ffi_tuned_faustpower2_f(std::cos(fSlow46));
		float fSlow48 = fConst4 + fConst3 * Ffi_tuned_faustpower2_f(std::sin(fSlow46));
		int iSlow49 = fSlow48 > fSlow47;
		float fSlow50 = std::max<float>(((iSlow49) ? fSlow47 : fSlow48), 1.4210855e-14f);
		float fSlow51 = std::max<float>(((iSlow49) ? fSlow48 : fSlow47), 1.4210855e-14f);
		float fSlow52 = std::min<float>(3.4028235e+38f, 1.0f / fSlow51);
		float fSlow53 = std::sqrt(fSlow52 * fSlow50);
		float fSlow54 = fSlow52 * std::min<float>(3.4028235e+38f, 1.0f / fSlow53);
		float fSlow55 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow54), 0.0f));
		float fSlow56 = std::min<float>(3.4028235e+38f, 1.0f / fSlow55);
		float fSlow57 = fSlow53 * fSlow55;
		float fSlow58 = fSlow54 * (fConst5 + fSlow50);
		int iSlow59 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst13 / fSlow0)));
		float fSlow60 = fSlow51 * fSlow53;
		float fSlow61 = float(1 - 2 * iSlow49);
		float fSlow62 = fSlow54 * fSlow56;
		float fSlow63 = fConst14 * fSlow0;
		float fSlow64 = fConst4 + fConst3 * Ffi_tuned_faustpower2_f(std::cos(fSlow63));
		float fSlow65 = fConst4 + fConst3 * Ffi_tuned_faustpower2_f(std::sin(fSlow63));
		int iSlow66 = fSlow65 > fSlow64;
		float fSlow67 = std::max<float>(((iSlow66) ? fSlow64 : fSlow65), 1.4210855e-14f);
		float fSlow68 = std::max<float>(((iSlow66) ? fSlow65 : fSlow64), 1.4210855e-14f);
		float fSlow69 = std::min<float>(3.4028235e+38f, 1.0f / fSlow68);
		float fSlow70 = std::sqrt(fSlow69 * fSlow67);
		float fSlow71 = fSlow69 * std::min<float>(3.4028235e+38f, 1.0f / fSlow70);
		float fSlow72 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst5 * fSlow71), 0.0f));
		float fSlow73 = std::min<float>(3.4028235e+38f, 1.0f / fSlow72);
		float fSlow74 = fSlow70 * fSlow72;
		float fSlow75 = fSlow71 * (fConst5 + fSlow67);
		int iSlow76 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst15 / fSlow0)));
		float fSlow77 = fSlow68 * fSlow70;
		float fSlow78 = float(1 - 2 * iSlow66);
		float fSlow79 = fSlow71 * fSlow73;
		float fSlow80 = float(fEntry3);
		float fSlow81 = 50.265484f * float(fSlow80 == 2.0f);
		float fSlow82 = 12.566371f * float(fSlow80 == 0.0f);
		float fSlow83 = 6.2831855f * float(fSlow80 == 1.0f);
		float fSlow84 = float(fHslider3);
		float fSlow85 = float(fSlow80 < 3.0f);
		float fSlow86 = float(fHslider4);
		float fSlow87 = float(fSlow80 != 4.0f);
		float fSlow88 = fSlow0 * float(fSlow80 == 4.0f);
		float fSlow89 = float(fSlow80 >= 3.0f);
		float fSlow90 = float(fHslider5);
		float fSlow91 = float(fHslider6);
		float fSlow92 = 1.0f - fSlow91;
		int iSlow93 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst18 * (float(fHslider7) / fSlow0))));
		float fSlow94 = 0.3f * fSlow91;
		float fSlow95 = float(fHslider8);
		float fSlow96 = std::exp(-(fConst24 / fSlow95));
		float fSlow97 = std::exp(-(fConst25 / fSlow95)) / fSlow96 + -1.0f;
		float fSlow98 = Ffi_tuned_faustpower2_f(fSlow96);
		float fSlow99 = 1.0f - fSlow98 * fConst26;
		float fSlow100 = 1.0f - fSlow98;
		float fSlow101 = 1.0f / fSlow100 * fSlow99 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_tuned_faustpower2_f(fSlow100) * Ffi_tuned_faustpower2_f(fSlow99) + -1.0f));
		float fSlow102 = 0.3f * fSlow92;
		float fSlow103 = std::exp(-(fConst32 / fSlow95));
		float fSlow104 = std::exp(-(fConst33 / fSlow95)) / fSlow103 + -1.0f;
		float fSlow105 = Ffi_tuned_faustpower2_f(fSlow103);
		float fSlow106 = 1.0f - fSlow105 * fConst26;
		float fSlow107 = 1.0f - fSlow105;
		float fSlow108 = 1.0f / fSlow107 * fSlow106 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_tuned_faustpower2_f(fSlow107) * Ffi_tuned_faustpower2_f(fSlow106) + -1.0f));
		float fSlow109 = std::exp(-(fConst39 / fSlow95));
		float fSlow110 = std::exp(-(fConst40 / fSlow95)) / fSlow109 + -1.0f;
		float fSlow111 = Ffi_tuned_faustpower2_f(fSlow109);
		float fSlow112 = 1.0f - fSlow111 * fConst26;
		float fSlow113 = 1.0f - fSlow111;
		float fSlow114 = 1.0f / fSlow113 * fSlow112 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_tuned_faustpower2_f(fSlow113) * Ffi_tuned_faustpower2_f(fSlow112) + -1.0f));
		float fSlow115 = std::exp(-(fConst46 / fSlow95));
		float fSlow116 = std::exp(-(fConst47 / fSlow95)) / fSlow115 + -1.0f;
		float fSlow117 = Ffi_tuned_faustpower2_f(fSlow115);
		float fSlow118 = 1.0f - fSlow117 * fConst26;
		float fSlow119 = 1.0f - fSlow117;
		float fSlow120 = 1.0f / fSlow119 * fSlow118 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_tuned_faustpower2_f(fSlow119) * Ffi_tuned_faustpower2_f(fSlow118) + -1.0f));
		float fSlow121 = std::exp(-(fConst53 / fSlow95));
		float fSlow122 = std::exp(-(fConst54 / fSlow95)) / fSlow121 + -1.0f;
		float fSlow123 = Ffi_tuned_faustpower2_f(fSlow121);
		float fSlow124 = 1.0f - fSlow123 * fConst26;
		float fSlow125 = 1.0f - fSlow123;
		float fSlow126 = 1.0f / fSlow125 * fSlow124 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_tuned_faustpower2_f(fSlow125) * Ffi_tuned_faustpower2_f(fSlow124) + -1.0f));
		float fSlow127 = std::exp(-(fConst60 / fSlow95));
		float fSlow128 = std::exp(-(fConst61 / fSlow95)) / fSlow127 + -1.0f;
		float fSlow129 = Ffi_tuned_faustpower2_f(fSlow127);
		float fSlow130 = 1.0f - fSlow129 * fConst26;
		float fSlow131 = 1.0f - fSlow129;
		float fSlow132 = 1.0f / fSlow131 * fSlow130 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_tuned_faustpower2_f(fSlow131) * Ffi_tuned_faustpower2_f(fSlow130) + -1.0f));
		float fSlow133 = std::exp(-(fConst67 / fSlow95));
		float fSlow134 = std::exp(-(fConst68 / fSlow95)) / fSlow133 + -1.0f;
		float fSlow135 = Ffi_tuned_faustpower2_f(fSlow133);
		float fSlow136 = 1.0f - fSlow135 * fConst26;
		float fSlow137 = 1.0f - fSlow135;
		float fSlow138 = 1.0f / fSlow137 * fSlow136 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_tuned_faustpower2_f(fSlow137) * Ffi_tuned_faustpower2_f(fSlow136) + -1.0f));
		float fSlow139 = std::exp(-(fConst74 / fSlow95));
		float fSlow140 = std::exp(-(fConst75 / fSlow95)) / fSlow139 + -1.0f;
		float fSlow141 = Ffi_tuned_faustpower2_f(fSlow139);
		float fSlow142 = 1.0f - fSlow141 * fConst26;
		float fSlow143 = 1.0f - fSlow141;
		float fSlow144 = 1.0f / fSlow143 * fSlow142 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_tuned_faustpower2_f(fSlow143) * Ffi_tuned_faustpower2_f(fSlow142) + -1.0f));
		float fSlow145 = 0.525f / std::sqrt(2.0f * fSlow95);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = iSlow4;
			iVec1[0] = 1;
			int iTemp0 = iSlow4 != iVec0[1];
			fVec2[0] = fSlow11;
			float fTemp1 = ((iTemp0) ? -(fSlow12 * fRec5[1] * fVec2[1]) : fRec6[1]);
			float fTemp2 = ((iTemp0) ? -(fSlow12 * fVec2[1] * fRec6[1]) : fRec5[1]);
			fVec3[0] = fSlow16;
			iRec8[0] = iSlow20 * (iRec8[1] + 1);
			fRec9[0] = fSlow21 + fRec9[1] * float(fVec3[1] >= fSlow16);
			float fTemp3 = fSlow22 * std::max<float>(0.0f, std::min<float>(fConst8 * fRec9[0], std::max<float>(fConst9 * (fConst7 - fRec9[0]) + 1.0f, 0.9f)) * (1.0f - fConst6 * float(iRec8[0]))) - fSlow19 * (fRec0[1] + fRec2[1] + fRec1[1] + fRec3[1]) - fSlow18;
			float fTemp4 = std::pow(std::fabs(fSlow23 * fTemp3) + 0.75f, -4.0f);
			float fTemp5 = 0.25f * (fSlow24 * fTemp3 * (float(fTemp4 > 1.0f) + fTemp4 * float(fTemp4 <= 1.0f)) - fSlow17);
			fVec4[IOTA0 & 8191] = fRec4[1] - fTemp5;
			float fTemp6 = fSlow26 * (0.999f * fVec4[(IOTA0 - iSlow25) & 8191] * fSlow10 - (fSlow13 * fTemp2 + fTemp1));
			fRec5[0] = fSlow27 * (fTemp2 + 0.5f * fTemp6);
			float fTemp7 = fTemp2 + 0.25f * fTemp6;
			fRec6[0] = fSlow27 * (fTemp1 + 2.0f * fSlow8 * fTemp7);
			float fRec7 = fConst5 * fSlow28 * fTemp7;
			fRec4[0] = fRec7;
			fRec0[0] = fRec4[0];
			iVec5[0] = iSlow32;
			int iTemp8 = iSlow32 != iVec5[1];
			fVec6[0] = fSlow39;
			float fTemp9 = ((iTemp8) ? -(fSlow40 * fRec11[1] * fVec6[1]) : fRec12[1]);
			float fTemp10 = ((iTemp8) ? -(fSlow40 * fVec6[1] * fRec12[1]) : fRec11[1]);
			fVec7[IOTA0 & 4095] = fRec10[1] - fTemp5;
			float fTemp11 = fSlow43 * (0.998001f * fVec7[(IOTA0 - iSlow42) & 4095] * fSlow38 - (fSlow41 * fTemp10 + fTemp9));
			fRec11[0] = fSlow44 * (fTemp10 + 0.5f * fTemp11);
			float fTemp12 = fTemp10 + 0.25f * fTemp11;
			fRec12[0] = fSlow44 * (fTemp9 + 2.0f * fSlow36 * fTemp12);
			float fRec13 = fConst5 * fSlow45 * fTemp12;
			fRec10[0] = fRec13;
			fRec1[0] = fRec10[0];
			iVec8[0] = iSlow49;
			int iTemp13 = iSlow49 != iVec8[1];
			fVec9[0] = fSlow56;
			float fTemp14 = ((iTemp13) ? -(fSlow57 * fRec15[1] * fVec9[1]) : fRec16[1]);
			float fTemp15 = ((iTemp13) ? -(fSlow57 * fVec9[1] * fRec16[1]) : fRec15[1]);
			fVec10[IOTA0 & 1023] = fRec14[1] - fTemp5;
			float fTemp16 = fSlow60 * (0.997003f * fVec10[(IOTA0 - iSlow59) & 1023] * fSlow55 - (fSlow58 * fTemp15 + fTemp14));
			fRec15[0] = fSlow61 * (fTemp15 + 0.5f * fTemp16);
			float fTemp17 = fTemp15 + 0.25f * fTemp16;
			fRec16[0] = fSlow61 * (fTemp14 + 2.0f * fSlow53 * fTemp17);
			float fRec17 = fConst5 * fSlow62 * fTemp17;
			fRec14[0] = fRec17;
			fRec2[0] = fRec14[0];
			iVec11[0] = iSlow66;
			int iTemp18 = iSlow66 != iVec11[1];
			fVec12[0] = fSlow73;
			float fTemp19 = ((iTemp18) ? -(fSlow74 * fRec19[1] * fVec12[1]) : fRec20[1]);
			float fTemp20 = ((iTemp18) ? -(fSlow74 * fVec12[1] * fRec20[1]) : fRec19[1]);
			fVec13[IOTA0 & 1023] = fRec18[1] - fTemp5;
			float fTemp21 = fSlow77 * (0.996006f * fVec13[(IOTA0 - iSlow76) & 1023] * fSlow72 - (fSlow75 * fTemp20 + fTemp19));
			fRec19[0] = fSlow78 * (fTemp20 + 0.5f * fTemp21);
			float fTemp22 = fTemp20 + 0.25f * fTemp21;
			fRec20[0] = fSlow78 * (fTemp19 + 2.0f * fSlow70 * fTemp22);
			float fRec21 = fConst5 * fSlow79 * fTemp22;
			fRec18[0] = fRec21;
			fRec3[0] = fRec18[0];
			float fTemp23 = fRec3[0] + fRec0[0] + fRec2[0] + fRec1[0];
			fVec14[0] = fTemp23;
			float fTemp24 = fSlow83 * (fTemp23 + fVec14[1]);
			fVec15[0] = fSlow84;
			fRec22[0] = fConst16 * (std::min<float>(3.4028235e+38f, fVec15[1] - fSlow84) + fRec22[1]);
			float fTemp25 = fSlow84 + fRec22[0];
			float fTemp26 = fTemp25 * (fTemp24 + fTemp23 * (fSlow82 + fSlow81 * fTemp23));
			float fTemp27 = fTemp25 * (fSlow82 * fTemp23 + fTemp24 + fSlow81 * Ffi_tuned_faustpower2_f(fTemp23));
			float fTemp28 = std::sin(fTemp27);
			float fTemp29 = std::cos(fTemp27);
			float fTemp30 = 4.0f * fTemp23 * fTemp29 - fTemp28 * fRec23[1];
			float fTemp31 = fTemp29 * fTemp30 - fTemp28 * fRec24[1];
			float fTemp32 = fTemp29 * fTemp31 - fTemp28 * fRec25[1];
			float fTemp33 = fTemp29 * fTemp32 - fTemp28 * fRec26[1];
			float fTemp34 = fTemp29 * fTemp33 - fTemp28 * fRec27[1];
			fRec28[0] = fTemp29 * fTemp34 - fTemp28 * fRec28[1];
			fRec27[0] = fTemp28 * fTemp34 + fTemp29 * fRec28[1];
			fRec26[0] = fTemp28 * fTemp33 + fTemp29 * fRec27[1];
			fRec25[0] = fTemp28 * fTemp32 + fTemp29 * fRec26[1];
			fRec24[0] = fTemp28 * fTemp31 + fTemp29 * fRec25[1];
			fRec23[0] = fTemp28 * fTemp30 + fTemp29 * fRec24[1];
			float fTemp35 = 4.0f * fTemp23 * (1.0f - fRec22[0] - fSlow84);
			int iTemp36 = 1 - iVec1[1];
			fVec17[0] = fSlow86;
			fRec32[0] = fConst16 * (std::min<float>(3.4028235e+38f, fVec17[1] - fSlow86) + fRec32[1]);
			float fTemp37 = fConst17 * (fSlow88 + fSlow87 * (fSlow86 + fRec32[0]));
			float fTemp38 = 1.0737418e+09f * (fTemp37 - std::rint(fTemp37));
			float fTemp39 = std::floor(fTemp38);
			int iTemp40 = iRec31[1] + int(16777216.0f * (fTemp38 - fTemp39));
			iRec30[0] = ((iTemp36) ? 0 : (iRec30[1] + int(fTemp39) + (iTemp40 >> 24)) & 1073741823);
			iRec31[0] = ((iTemp36) ? 0 : iTemp40 & 16777215);
			float fTemp41 = 3.1415927f * fTemp25 * ftbl0Ffi_tunedSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec30[0] >> 6)), 65535))];
			float fTemp42 = std::cos(fTemp41);
			float fTemp43 = std::sin(fTemp41);
			float fTemp44 = 4.0f * fTemp23 * fTemp42 - fTemp43 * fRec33[1];
			float fTemp45 = fTemp42 * fTemp44 - fTemp43 * fRec34[1];
			float fTemp46 = fTemp42 * fTemp45 - fTemp43 * fRec35[1];
			float fTemp47 = fTemp42 * fTemp46 - fTemp43 * fRec36[1];
			float fTemp48 = fTemp42 * fTemp47 - fTemp43 * fRec37[1];
			fRec38[0] = fTemp42 * fTemp48 - fTemp43 * fRec38[1];
			fRec37[0] = fTemp43 * fTemp48 + fTemp42 * fRec38[1];
			fRec36[0] = fTemp43 * fTemp47 + fTemp42 * fRec37[1];
			fRec35[0] = fTemp43 * fTemp46 + fTemp42 * fRec36[1];
			fRec34[0] = fTemp43 * fTemp45 + fTemp42 * fRec35[1];
			fRec33[0] = fTemp43 * fTemp44 + fTemp42 * fRec34[1];
			float fTemp49 = fSlow89 * (4.0f * fTemp23 * fTemp43 + fRec33[1] * fTemp42);
			float fTemp50 = fTemp49 + fSlow85 * (fTemp35 + fTemp25 * (4.0f * fTemp23 * std::sin(fTemp26) + fRec23[1] * std::cos(fTemp26)));
			fVec18[IOTA0 & 8191] = fTemp50;
			fVec19[0] = fSlow90;
			fRec39[0] = fConst16 * (fRec39[1] + std::min<float>(3.4028235e+38f, fVec19[1] - fSlow90));
			float fTemp51 = 1.0f - fRec39[0] - fSlow90;
			float fTemp52 = fTemp49 + fSlow85 * (fTemp25 * (4.0f * fTemp23 * fTemp28 + fRec23[1] * fTemp29) + fTemp35);
			fVec20[IOTA0 & 8191] = fTemp52;
			float fTemp53 = fSlow90 + fRec39[0];
			float fTemp54 = fSlow94 * fTemp53 * fVec20[(IOTA0 - iSlow93) & 8191];
			float fTemp55 = fRec44[1] - fRec50[1];
			fRec50[0] = fRec50[1] + fConst21 * fTemp55;
			float fRec51 = fRec50[1] + fConst20 * fTemp55;
			float fTemp56 = fSlow96 * (fRec44[1] + fSlow97 * fRec51);
			fVec21[0] = fTemp56;
			fRec52[0] = fSlow101 * (fRec52[1] + std::min<float>(3.4028235e+38f, fVec21[1] - fTemp56));
			fVec22[IOTA0 & 65535] = 0.35355338f * (fRec52[0] + fTemp56) + 1e-20f;
			float fTemp57 = fVec22[(IOTA0 - iConst28) & 65535] + fTemp54 - 0.6f * fRec48[1];
			fVec23[IOTA0 & 8191] = fTemp57;
			fRec48[0] = fVec23[(IOTA0 - iConst29) & 8191];
			float fRec49 = 0.6f * fTemp57;
			float fTemp58 = fSlow102 * fTemp53 * fTemp52;
			float fTemp59 = fRec40[1] - fRec55[1];
			fRec55[0] = fRec55[1] + fConst21 * fTemp59;
			float fRec56 = fRec55[1] + fConst20 * fTemp59;
			float fTemp60 = fSlow103 * (fRec40[1] + fSlow104 * fRec56);
			fVec24[0] = fTemp60;
			fRec57[0] = fSlow108 * (fRec57[1] + std::min<float>(3.4028235e+38f, fVec24[1] - fTemp60));
			fVec25[IOTA0 & 32767] = 0.35355338f * (fRec57[0] + fTemp60) + 1e-20f;
			float fTemp61 = fVec25[(IOTA0 - iConst35) & 32767] + fTemp58 - 0.6f * fRec53[1];
			fVec26[IOTA0 & 4095] = fTemp61;
			fRec53[0] = fVec26[(IOTA0 - iConst36) & 4095];
			float fRec54 = 0.6f * fTemp61;
			float fTemp62 = fRec54 + fRec49;
			float fTemp63 = fRec42[1] - fRec60[1];
			fRec60[0] = fRec60[1] + fConst21 * fTemp63;
			float fRec61 = fRec60[1] + fConst20 * fTemp63;
			float fTemp64 = fSlow109 * (fRec42[1] + fSlow110 * fRec61);
			fVec27[0] = fTemp64;
			fRec62[0] = fSlow114 * (fRec62[1] + std::min<float>(3.4028235e+38f, fVec27[1] - fTemp64));
			fVec28[IOTA0 & 32767] = 0.35355338f * (fRec62[0] + fTemp64) + 1e-20f;
			float fTemp65 = fVec28[(IOTA0 - iConst42) & 32767] - (fTemp58 + 0.6f * fRec58[1]);
			fVec29[IOTA0 & 8191] = fTemp65;
			fRec58[0] = fVec29[(IOTA0 - iConst43) & 8191];
			float fRec59 = 0.6f * fTemp65;
			float fTemp66 = fRec46[1] - fRec65[1];
			fRec65[0] = fRec65[1] + fConst21 * fTemp66;
			float fRec66 = fRec65[1] + fConst20 * fTemp66;
			float fTemp67 = fSlow115 * (fRec46[1] + fSlow116 * fRec66);
			fVec30[0] = fTemp67;
			fRec67[0] = fSlow120 * (fRec67[1] + std::min<float>(3.4028235e+38f, fVec30[1] - fTemp67));
			fVec31[IOTA0 & 32767] = 0.35355338f * (fRec67[0] + fTemp67) + 1e-20f;
			float fTemp68 = fVec31[(IOTA0 - iConst49) & 32767] - (fTemp54 + 0.6f * fRec63[1]);
			fVec32[IOTA0 & 4095] = fTemp68;
			fRec63[0] = fVec32[(IOTA0 - iConst50) & 4095];
			float fRec64 = 0.6f * fTemp68;
			float fTemp69 = fRec64 + fRec59 + fTemp62;
			float fTemp70 = fRec41[1] - fRec70[1];
			fRec70[0] = fRec70[1] + fConst21 * fTemp70;
			float fRec71 = fRec70[1] + fConst20 * fTemp70;
			float fTemp71 = fSlow121 * (fRec41[1] + fSlow122 * fRec71);
			fVec33[0] = fTemp71;
			fRec72[0] = fSlow126 * (fRec72[1] + std::min<float>(3.4028235e+38f, fVec33[1] - fTemp71));
			fVec34[IOTA0 & 65535] = 0.35355338f * (fRec72[0] + fTemp71) + 1e-20f;
			float fTemp72 = fVec34[(IOTA0 - iConst56) & 65535] + fTemp58 + 0.6f * fRec68[1];
			fVec35[IOTA0 & 8191] = fTemp72;
			fRec68[0] = fVec35[(IOTA0 - iConst57) & 8191];
			float fRec69 = -(0.6f * fTemp72);
			float fTemp73 = fRec45[1] - fRec75[1];
			fRec75[0] = fRec75[1] + fConst21 * fTemp73;
			float fRec76 = fRec75[1] + fConst20 * fTemp73;
			float fTemp74 = fSlow127 * (fRec45[1] + fSlow128 * fRec76);
			fVec36[0] = fTemp74;
			fRec77[0] = fSlow132 * (fRec77[1] + std::min<float>(3.4028235e+38f, fVec36[1] - fTemp74));
			fVec37[IOTA0 & 65535] = 0.35355338f * (fRec77[0] + fTemp74) + 1e-20f;
			float fTemp75 = fVec37[(IOTA0 - iConst63) & 65535] + fTemp54 + 0.6f * fRec73[1];
			fVec38[IOTA0 & 8191] = fTemp75;
			fRec73[0] = fVec38[(IOTA0 - iConst64) & 8191];
			float fRec74 = -(0.6f * fTemp75);
			float fTemp76 = fRec43[1] - fRec80[1];
			fRec80[0] = fRec80[1] + fConst21 * fTemp76;
			float fRec81 = fRec80[1] + fConst20 * fTemp76;
			float fTemp77 = fSlow133 * (fRec43[1] + fSlow134 * fRec81);
			fVec39[0] = fTemp77;
			fRec82[0] = fSlow138 * (fRec82[1] + std::min<float>(3.4028235e+38f, fVec39[1] - fTemp77));
			fVec40[IOTA0 & 65535] = 0.35355338f * (fRec82[0] + fTemp77) + 1e-20f;
			float fTemp78 = 0.6f * fRec78[1] + fVec40[(IOTA0 - iConst70) & 65535];
			fVec41[IOTA0 & 8191] = fTemp78 - fTemp58;
			fRec78[0] = fVec41[(IOTA0 - iConst71) & 8191];
			float fRec79 = 0.6f * (fTemp58 - fTemp78);
			float fTemp79 = fRec47[1] - fRec85[1];
			fRec85[0] = fRec85[1] + fConst21 * fTemp79;
			float fRec86 = fRec85[1] + fConst20 * fTemp79;
			float fTemp80 = fSlow139 * (fRec47[1] + fSlow140 * fRec86);
			fVec42[0] = fTemp80;
			fRec87[0] = fSlow144 * (fRec87[1] + std::min<float>(3.4028235e+38f, fVec42[1] - fTemp80));
			fVec43[IOTA0 & 65535] = 0.35355338f * (fRec87[0] + fTemp80) + 1e-20f;
			float fTemp81 = 0.6f * fRec83[1] + fVec43[(IOTA0 - iConst77) & 65535];
			fVec44[IOTA0 & 4095] = fTemp81 - fTemp54;
			fRec83[0] = fVec44[(IOTA0 - iConst78) & 4095];
			float fRec84 = 0.6f * (fTemp54 - fTemp81);
			fRec40[0] = fRec83[1] + fRec78[1] + fRec73[1] + fRec68[1] + fRec63[1] + fRec58[1] + fRec48[1] + fRec53[1] + fRec84 + fRec79 + fRec74 + fRec69 + fTemp69;
			fRec41[0] = fRec63[1] + fRec58[1] + fRec48[1] + fRec53[1] + fTemp69 - (fRec83[1] + fRec78[1] + fRec73[1] + fRec68[1] + fRec84 + fRec79 + fRec69 + fRec74);
			float fTemp82 = fRec59 + fRec64;
			fRec42[0] = fRec73[1] + fRec68[1] + fRec48[1] + fRec53[1] + fRec74 + fRec69 + fTemp62 - (fRec83[1] + fRec78[1] + fRec63[1] + fRec58[1] + fRec84 + fRec79 + fTemp82);
			fRec43[0] = fRec83[1] + fRec78[1] + fRec48[1] + fRec53[1] + fRec84 + fRec79 + fTemp62 - (fRec73[1] + fRec68[1] + fRec63[1] + fRec58[1] + fRec74 + fRec69 + fTemp82);
			float fTemp83 = fRec49 + fRec64;
			float fTemp84 = fRec54 + fRec59;
			fRec44[0] = fRec78[1] + fRec68[1] + fRec58[1] + fRec53[1] + fRec79 + fRec69 + fTemp84 - (fRec83[1] + fRec73[1] + fRec63[1] + fRec48[1] + fRec84 + fRec74 + fTemp83);
			fRec45[0] = fRec83[1] + fRec73[1] + fRec58[1] + fRec53[1] + fRec84 + fRec74 + fTemp84 - (fRec78[1] + fRec68[1] + fRec63[1] + fRec48[1] + fRec79 + fRec69 + fTemp83);
			float fTemp85 = fRec49 + fRec59;
			float fTemp86 = fRec54 + fRec64;
			fRec46[0] = fRec83[1] + fRec68[1] + fRec63[1] + fRec53[1] + fRec84 + fRec69 + fTemp86 - (fRec78[1] + fRec73[1] + fRec58[1] + fRec48[1] + fRec79 + fRec74 + fTemp85);
			fRec47[0] = fRec78[1] + fRec73[1] + fRec63[1] + fRec53[1] + fRec79 + fRec74 + fTemp86 - (fRec83[1] + fRec68[1] + fRec58[1] + fRec48[1] + fRec84 + fRec69 + fTemp85);
			output0[i0] = FAUSTFLOAT(fSlow145 * (fRec41[0] + fRec42[0]) + fSlow92 * fTemp51 * fTemp50);
			output1[i0] = FAUSTFLOAT(fSlow145 * (fRec41[0] - fRec42[0]) + fSlow91 * fTemp51 * fVec18[(IOTA0 - iSlow93) & 8191]);
			iVec0[1] = iVec0[0];
			iVec1[1] = iVec1[0];
			fVec2[1] = fVec2[0];
			fVec3[1] = fVec3[0];
			iRec8[1] = iRec8[0];
			fRec9[1] = fRec9[0];
			IOTA0 = IOTA0 + 1;
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			iVec5[1] = iVec5[0];
			fVec6[1] = fVec6[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec10[1] = fRec10[0];
			fRec1[1] = fRec1[0];
			iVec8[1] = iVec8[0];
			fVec9[1] = fVec9[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec14[1] = fRec14[0];
			fRec2[1] = fRec2[0];
			iVec11[1] = iVec11[0];
			fVec12[1] = fVec12[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec18[1] = fRec18[0];
			fRec3[1] = fRec3[0];
			fVec14[1] = fVec14[0];
			fVec15[1] = fVec15[0];
			fRec22[1] = fRec22[0];
			fRec28[1] = fRec28[0];
			fRec27[1] = fRec27[0];
			fRec26[1] = fRec26[0];
			fRec25[1] = fRec25[0];
			fRec24[1] = fRec24[0];
			fRec23[1] = fRec23[0];
			fVec17[1] = fVec17[0];
			fRec32[1] = fRec32[0];
			iRec30[1] = iRec30[0];
			iRec31[1] = iRec31[0];
			fRec38[1] = fRec38[0];
			fRec37[1] = fRec37[0];
			fRec36[1] = fRec36[0];
			fRec35[1] = fRec35[0];
			fRec34[1] = fRec34[0];
			fRec33[1] = fRec33[0];
			fVec19[1] = fVec19[0];
			fRec39[1] = fRec39[0];
			fRec50[1] = fRec50[0];
			fVec21[1] = fVec21[0];
			fRec52[1] = fRec52[0];
			fRec48[1] = fRec48[0];
			fRec55[1] = fRec55[0];
			fVec24[1] = fVec24[0];
			fRec57[1] = fRec57[0];
			fRec53[1] = fRec53[0];
			fRec60[1] = fRec60[0];
			fVec27[1] = fVec27[0];
			fRec62[1] = fRec62[0];
			fRec58[1] = fRec58[0];
			fRec65[1] = fRec65[0];
			fVec30[1] = fVec30[0];
			fRec67[1] = fRec67[0];
			fRec63[1] = fRec63[0];
			fRec70[1] = fRec70[0];
			fVec33[1] = fVec33[0];
			fRec72[1] = fRec72[0];
			fRec68[1] = fRec68[0];
			fRec75[1] = fRec75[0];
			fVec36[1] = fVec36[0];
			fRec77[1] = fRec77[0];
			fRec73[1] = fRec73[0];
			fRec80[1] = fRec80[0];
			fVec39[1] = fVec39[0];
			fRec82[1] = fRec82[0];
			fRec78[1] = fRec78[0];
			fRec85[1] = fRec85[0];
			fVec42[1] = fVec42[0];
			fRec87[1] = fRec87[0];
			fRec83[1] = fRec83[0];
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
dsp* makeFfi_tuned()    { return new Ffi_tuned(); }

static float Ffi_uniform_faustpower2_f(float value) {
	return value * value;
}
class Ffi_uniform : public dsp {
 private:
	FAUSTFLOAT fHslider0;
	float fVec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec0[2];
	FAUSTFLOAT fEntry0;
	float fConst2;
	float fConst4;
	float fConst5;
	int iVec1[2];
	float fConst6;
	float fVec2[2];
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT fEntry2;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fButton0;
	float fVec3[2];
	int iRec9[2];
	float fConst7;
	float fRec10[2];
	float fConst8;
	float fConst9;
	float fConst10;
	FAUSTFLOAT fHslider3;
	int IOTA0;
	float fVec4[8192];
	float fRec6[2];
	float fRec7[2];
	float fRec5[2];
	float fRec1[2];
	float fConst11;
	int iVec5[2];
	float fVec6[2];
	float fVec7[4096];
	float fConst12;
	float fRec12[2];
	float fRec13[2];
	float fRec11[2];
	float fRec2[2];
	float fConst13;
	int iVec8[2];
	float fVec9[2];
	float fVec10[2048];
	float fConst14;
	float fRec16[2];
	float fRec17[2];
	float fRec15[2];
	float fRec3[2];
	float fConst15;
	int iVec11[2];
	float fVec12[2];
	float fVec13[2048];
	float fConst16;
	float fRec20[2];
	float fRec21[2];
	float fRec19[2];
	float fRec4[2];
	float fVec14[8192];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fConst17;
	float fConst19;
	float fConst20;
	float fRec33[2];
	FAUSTFLOAT fHslider6;
	float fConst23;
	float fConst24;
	float fVec15[2];
	float fConst25;
	float fRec35[2];
	float fVec16[65536];
	int iConst27;
	float fVec17[8192];
	int iConst28;
	float fRec31[2];
	float fRec38[2];
	float fConst31;
	float fConst32;
	float fVec18[2];
	float fRec40[2];
	float fVec19[32768];
	int iConst34;
	float fVec20[4096];
	int iConst35;
	float fRec36[2];
	float fRec43[2];
	float fConst38;
	float fConst39;
	float fVec21[2];
	float fRec45[2];
	float fVec22[32768];
	int iConst41;
	float fVec23[8192];
	int iConst42;
	float fRec41[2];
	float fRec48[2];
	float fConst45;
	float fConst46;
	float fVec24[2];
	float fRec50[2];
	float fVec25[32768];
	int iConst48;
	float fVec26[4096];
	int iConst49;
	float fRec46[2];
	float fRec53[2];
	float fConst52;
	float fConst53;
	float fVec27[2];
	float fRec55[2];
	float fVec28[65536];
	int iConst55;
	float fVec29[8192];
	int iConst56;
	float fRec51[2];
	float fRec58[2];
	float fConst59;
	float fConst60;
	float fVec30[2];
	float fRec60[2];
	float fVec31[65536];
	int iConst62;
	float fVec32[8192];
	int iConst63;
	float fRec56[2];
	float fRec63[2];
	float fConst66;
	float fConst67;
	float fVec33[2];
	float fRec65[2];
	float fVec34[65536];
	int iConst69;
	float fVec35[8192];
	int iConst70;
	float fRec61[2];
	float fRec68[2];
	float fConst73;
	float fConst74;
	float fVec36[2];
	float fRec70[2];
	float fVec37[65536];
	int iConst76;
	float fVec38[4096];
	int iConst77;
	float fRec66[2];
	float fRec23[2];
	float fRec24[2];
	float fRec25[2];
	float fRec26[2];
	float fRec27[2];
	float fRec28[2];
	float fRec29[2];
	float fRec30[2];
 public:
	Ffi_uniform() {}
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
		fConst1 = 1.0f - 44.1f / fConst0;
		fConst2 = 3.1415927f / fConst0;
		float fConst3 = 100.53097f / fConst0;
		fConst4 = 4.0f * (1.0f - fConst3);
		fConst5 = 10106.475f / Ffi_uniform_faustpower2_f(fConst0);
		fConst6 = 201.06194f * ((2.0f - fConst3) / fConst0);
		fConst7 = 1.0f / std::max<float>(1.0f, 0.01f * fConst0);
		fConst8 = std::max<float>(1.0f, 0.02f * fConst0);
		fConst9 = 1.0f / fConst8;
		fConst10 = 0.1f / std::max<float>(1.0f, 0.005f * fConst0);
		fConst11 = 8.65823f / fConst0;
		fConst12 = 0.3628447f * fConst0;
		fConst13 = 16.977167f / fConst0;
		fConst14 = 0.18504812f * fConst0;
		fConst15 = 28.063847f / fConst0;
		fConst16 = 0.111944474f * fConst0;
		fConst17 = 0.5f * fConst0;
		float fConst18 = std::tan(std::max<float>(0.0f, std::min<float>(628.31854f / fConst0, 1.5676547f)));
		fConst19 = fConst18 * std::min<float>(3.4028235e+38f, 1.0f / (fConst18 + 1.0f));
		fConst20 = 2.0f * fConst19;
		float fConst21 = std::floor(0.174713f * fConst0 + 0.5f);
		float fConst22 = fConst21 / fConst0;
		fConst23 = 3.4538777f * fConst22;
		fConst24 = 2.3025851f * fConst22;
		fConst25 = ((6e+03f > (0.49f * fConst0)) ? -1.0f : std::cos(37699.113f / fConst0));
		float fConst26 = std::floor(0.022904f * fConst0 + 0.5f);
		iConst27 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst21 + (-1.0f - fConst26))));
		iConst28 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst26 + -1.0f)));
		float fConst29 = std::floor(0.153129f * fConst0 + 0.5f);
		float fConst30 = fConst29 / fConst0;
		fConst31 = 3.4538777f * fConst30;
		fConst32 = 2.3025851f * fConst30;
		float fConst33 = std::floor(0.020346f * fConst0 + 0.5f);
		iConst34 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst29 + (-1.0f - fConst33))));
		iConst35 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst33 + -1.0f)));
		float fConst36 = std::floor(0.127837f * fConst0 + 0.5f);
		float fConst37 = fConst36 / fConst0;
		fConst38 = 3.4538777f * fConst37;
		fConst39 = 2.3025851f * fConst37;
		float fConst40 = std::floor(0.031604f * fConst0 + 0.5f);
		iConst41 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst36 + (-1.0f - fConst40))));
		iConst42 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst40 + -1.0f)));
		float fConst43 = std::floor(0.125f * fConst0 + 0.5f);
		float fConst44 = fConst43 / fConst0;
		fConst45 = 3.4538777f * fConst44;
		fConst46 = 2.3025851f * fConst44;
		float fConst47 = std::floor(0.013458f * fConst0 + 0.5f);
		iConst48 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst43 + (-1.0f - fConst47))));
		iConst49 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst47 + -1.0f)));
		float fConst50 = std::floor(0.210389f * fConst0 + 0.5f);
		float fConst51 = fConst50 / fConst0;
		fConst52 = 3.4538777f * fConst51;
		fConst53 = 2.3025851f * fConst51;
		float fConst54 = std::floor(0.024421f * fConst0 + 0.5f);
		iConst55 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst50 + (-1.0f - fConst54))));
		iConst56 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst54 + -1.0f)));
		float fConst57 = std::floor(0.192303f * fConst0 + 0.5f);
		float fConst58 = fConst57 / fConst0;
		fConst59 = 3.4538777f * fConst58;
		fConst60 = 2.3025851f * fConst58;
		float fConst61 = std::floor(0.029291f * fConst0 + 0.5f);
		iConst62 = int(std::min<float>(32768.0f, std::max<float>(0.0f, fConst57 + (-1.0f - fConst61))));
		iConst63 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst61 + -1.0f)));
		float fConst64 = std::floor(0.256891f * fConst0 + 0.5f);
		float fConst65 = fConst64 / fConst0;
		fConst66 = 3.4538777f * fConst65;
		fConst67 = 2.3025851f * fConst65;
		float fConst68 = std::floor(0.027333f * fConst0 + 0.5f);
		iConst69 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst64 + (-1.0f - fConst68))));
		iConst70 = int(std::min<float>(8192.0f, std::max<float>(0.0f, fConst68 + -1.0f)));
		float fConst71 = std::floor(0.219991f * fConst0 + 0.5f);
		float fConst72 = fConst71 / fConst0;
		fConst73 = 3.4538777f * fConst72;
		fConst74 = 2.3025851f * fConst72;
		float fConst75 = std::floor(0.019123f * fConst0 + 0.5f);
		iConst76 = int(std::min<float>(65536.0f, std::max<float>(0.0f, fConst71 + (-1.0f - fConst75))));
		iConst77 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst75 + -1.0f)));
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.137f);
		fEntry0 = FAUSTFLOAT(4.4e+02f);
		fEntry1 = FAUSTFLOAT(0.8f);
		fEntry2 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(1.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.2f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(0.5f);
		fHslider6 = FAUSTFLOAT(0.72f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iVec1[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fVec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec3[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec9[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec10[l6] = 0.0f;
		}
		IOTA0 = 0;
		for (int l7 = 0; l7 < 8192; l7 = l7 + 1) {
			fVec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec6[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec7[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec1[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iVec5[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fVec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 4096; l14 = l14 + 1) {
			fVec7[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec12[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec13[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec11[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec2[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iVec8[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fVec9[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2048; l21 = l21 + 1) {
			fVec10[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec16[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec17[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec15[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec3[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iVec11[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fVec12[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2048; l28 = l28 + 1) {
			fVec13[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec20[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec21[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec19[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec4[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 8192; l33 = l33 + 1) {
			fVec14[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec33[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fVec15[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec35[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 65536; l37 = l37 + 1) {
			fVec16[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 8192; l38 = l38 + 1) {
			fVec17[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec31[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec38[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fVec18[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec40[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 32768; l43 = l43 + 1) {
			fVec19[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 4096; l44 = l44 + 1) {
			fVec20[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec36[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec43[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fVec21[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec45[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 32768; l49 = l49 + 1) {
			fVec22[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 8192; l50 = l50 + 1) {
			fVec23[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec41[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec48[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fVec24[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec50[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 32768; l55 = l55 + 1) {
			fVec25[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 4096; l56 = l56 + 1) {
			fVec26[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec46[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec53[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fVec27[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec55[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 65536; l61 = l61 + 1) {
			fVec28[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 8192; l62 = l62 + 1) {
			fVec29[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec51[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec58[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fVec30[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec60[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 65536; l67 = l67 + 1) {
			fVec31[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 8192; l68 = l68 + 1) {
			fVec32[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec56[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec63[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fVec33[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec65[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 65536; l73 = l73 + 1) {
			fVec34[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 8192; l74 = l74 + 1) {
			fVec35[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec61[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec68[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fVec36[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec70[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 65536; l79 = l79 + 1) {
			fVec37[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 4096; l80 = l80 + 1) {
			fVec38[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec66[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec23[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec24[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec25[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fRec26[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec27[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec28[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec29[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec30[l89] = 0.0f;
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
	virtual Ffi_uniform* clone() {
		return new Ffi_uniform();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("UniBar");
		ui_interface->openHorizontalBox("Basic_Parameters");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "tooltip", "Tone frequency");
		ui_interface->declare(&fEntry0, "unit", "Hz");
		ui_interface->addNumEntry("freq", &fEntry0, FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fEntry1, "1", "");
		ui_interface->declare(&fEntry1, "tooltip", "Gain (value between 0 and 1)");
		ui_interface->addNumEntry("gain", &fEntry1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fButton0, "1", "");
		ui_interface->declare(&fButton0, "tooltip", "noteOn = 1, noteOff = 0");
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
		ui_interface->openHorizontalBox("Physical_and_Nonlinearity");
		ui_interface->openVerticalBox("Physical_Parameters");
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Base_Gain", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "tooltip", "Bow pressure on the instrument (Value between 0 and 1)");
		ui_interface->addHorizontalSlider("Bow_Pressure", &fHslider3, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fEntry2, "2", "");
		ui_interface->declare(&fEntry2, "tooltip", "0=Bow; 1=Strike");
		ui_interface->addNumEntry("Excitation_Selector", &fEntry2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "tooltip", "A value between 0 and 1");
		ui_interface->addHorizontalSlider("Integration_Constant", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Reverb");
		ui_interface->addHorizontalSlider("reverbGain", &fHslider0, FAUSTFLOAT(0.137f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("roomSize", &fHslider6, FAUSTFLOAT(0.72f), FAUSTFLOAT(0.01f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->openVerticalBox("Spat");
		ui_interface->addHorizontalSlider("pan angle", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("spatial width", &fHslider5, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = float(fHslider0);
		float fSlow1 = float(fEntry0);
		float fSlow2 = fConst2 * fSlow1;
		float fSlow3 = fConst5 + fConst4 * Ffi_uniform_faustpower2_f(std::cos(fSlow2));
		float fSlow4 = fConst5 + fConst4 * Ffi_uniform_faustpower2_f(std::sin(fSlow2));
		int iSlow5 = fSlow4 > fSlow3;
		float fSlow6 = std::max<float>(((iSlow5) ? fSlow3 : fSlow4), 1.4210855e-14f);
		float fSlow7 = std::max<float>(((iSlow5) ? fSlow4 : fSlow3), 1.4210855e-14f);
		float fSlow8 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow9 = std::sqrt(fSlow8 * fSlow6);
		float fSlow10 = fSlow8 * std::min<float>(3.4028235e+38f, 1.0f / fSlow9);
		float fSlow11 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst6 * fSlow10), 0.0f));
		float fSlow12 = std::min<float>(3.4028235e+38f, 1.0f / fSlow11);
		float fSlow13 = fSlow9 * fSlow11;
		float fSlow14 = fSlow10 * (fConst6 + fSlow6);
		float fSlow15 = float(fEntry1);
		float fSlow16 = float(fEntry2);
		float fSlow17 = fSlow16 * fSlow15;
		float fSlow18 = float(fHslider1);
		float fSlow19 = 0.1f * float(fHslider2) + 0.9f;
		float fSlow20 = float(fButton0);
		int iSlow21 = fSlow20 == 0.0f;
		float fSlow22 = float(fSlow20 > 0.0f);
		float fSlow23 = 0.1f * fSlow15 + 0.03f;
		float fSlow24 = 1e+01f - 9.0f * float(fHslider3);
		float fSlow25 = fSlow16 + -1.0f;
		int iSlow26 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst0 / fSlow1)));
		float fSlow27 = fSlow7 * fSlow9;
		float fSlow28 = float(1 - 2 * iSlow5);
		float fSlow29 = fSlow10 * fSlow12;
		float fSlow30 = fConst11 * fSlow1;
		float fSlow31 = fConst5 + fConst4 * Ffi_uniform_faustpower2_f(std::cos(fSlow30));
		float fSlow32 = fConst5 + fConst4 * Ffi_uniform_faustpower2_f(std::sin(fSlow30));
		int iSlow33 = fSlow32 > fSlow31;
		float fSlow34 = std::max<float>(((iSlow33) ? fSlow31 : fSlow32), 1.4210855e-14f);
		float fSlow35 = std::max<float>(((iSlow33) ? fSlow32 : fSlow31), 1.4210855e-14f);
		float fSlow36 = std::min<float>(3.4028235e+38f, 1.0f / fSlow35);
		float fSlow37 = std::sqrt(fSlow36 * fSlow34);
		float fSlow38 = fSlow36 * std::min<float>(3.4028235e+38f, 1.0f / fSlow37);
		float fSlow39 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst6 * fSlow38), 0.0f));
		float fSlow40 = std::min<float>(3.4028235e+38f, 1.0f / fSlow39);
		float fSlow41 = fSlow37 * fSlow39;
		float fSlow42 = fSlow38 * (fConst6 + fSlow34);
		int iSlow43 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst12 / fSlow1)));
		float fSlow44 = fSlow35 * fSlow37;
		float fSlow45 = float(1 - 2 * iSlow33);
		float fSlow46 = fSlow38 * fSlow40;
		float fSlow47 = fConst13 * fSlow1;
		float fSlow48 = fConst5 + fConst4 * Ffi_uniform_faustpower2_f(std::cos(fSlow47));
		float fSlow49 = fConst5 + fConst4 * Ffi_uniform_faustpower2_f(std::sin(fSlow47));
		int iSlow50 = fSlow49 > fSlow48;
		float fSlow51 = std::max<float>(((iSlow50) ? fSlow48 : fSlow49), 1.4210855e-14f);
		float fSlow52 = std::max<float>(((iSlow50) ? fSlow49 : fSlow48), 1.4210855e-14f);
		float fSlow53 = std::min<float>(3.4028235e+38f, 1.0f / fSlow52);
		float fSlow54 = std::sqrt(fSlow53 * fSlow51);
		float fSlow55 = fSlow53 * std::min<float>(3.4028235e+38f, 1.0f / fSlow54);
		float fSlow56 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst6 * fSlow55), 0.0f));
		float fSlow57 = std::min<float>(3.4028235e+38f, 1.0f / fSlow56);
		float fSlow58 = fSlow54 * fSlow56;
		float fSlow59 = fSlow55 * (fConst6 + fSlow51);
		int iSlow60 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst14 / fSlow1)));
		float fSlow61 = fSlow52 * fSlow54;
		float fSlow62 = float(1 - 2 * iSlow50);
		float fSlow63 = fSlow55 * fSlow57;
		float fSlow64 = fConst15 * fSlow1;
		float fSlow65 = fConst5 + fConst4 * Ffi_uniform_faustpower2_f(std::cos(fSlow64));
		float fSlow66 = fConst5 + fConst4 * Ffi_uniform_faustpower2_f(std::sin(fSlow64));
		int iSlow67 = fSlow66 > fSlow65;
		float fSlow68 = std::max<float>(((iSlow67) ? fSlow65 : fSlow66), 1.4210855e-14f);
		float fSlow69 = std::max<float>(((iSlow67) ? fSlow66 : fSlow65), 1.4210855e-14f);
		float fSlow70 = std::min<float>(3.4028235e+38f, 1.0f / fSlow69);
		float fSlow71 = std::sqrt(fSlow70 * fSlow68);
		float fSlow72 = fSlow70 * std::min<float>(3.4028235e+38f, 1.0f / fSlow71);
		float fSlow73 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fConst6 * fSlow72), 0.0f));
		float fSlow74 = std::min<float>(3.4028235e+38f, 1.0f / fSlow73);
		float fSlow75 = fSlow71 * fSlow73;
		float fSlow76 = fSlow72 * (fConst6 + fSlow68);
		int iSlow77 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst16 / fSlow1)));
		float fSlow78 = fSlow69 * fSlow71;
		float fSlow79 = float(1 - 2 * iSlow67);
		float fSlow80 = fSlow72 * fSlow74;
		float fSlow81 = float(fHslider4);
		float fSlow82 = 1.0f - fSlow81;
		float fSlow83 = 14.0f * fSlow82;
		int iSlow84 = int(std::min<float>(4096.0f, std::max<float>(0.0f, fConst17 * (float(fHslider5) / fSlow1))));
		float fSlow85 = 4.2f * fSlow81;
		float fSlow86 = float(fHslider6);
		float fSlow87 = std::exp(-(fConst23 / fSlow86));
		float fSlow88 = std::exp(-(fConst24 / fSlow86)) / fSlow87 + -1.0f;
		float fSlow89 = Ffi_uniform_faustpower2_f(fSlow87);
		float fSlow90 = 1.0f - fSlow89 * fConst25;
		float fSlow91 = 1.0f - fSlow89;
		float fSlow92 = 1.0f / fSlow91 * fSlow90 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_uniform_faustpower2_f(fSlow91) * Ffi_uniform_faustpower2_f(fSlow90) + -1.0f));
		float fSlow93 = 4.2f * fSlow82;
		float fSlow94 = std::exp(-(fConst31 / fSlow86));
		float fSlow95 = std::exp(-(fConst32 / fSlow86)) / fSlow94 + -1.0f;
		float fSlow96 = Ffi_uniform_faustpower2_f(fSlow94);
		float fSlow97 = 1.0f - fSlow96 * fConst25;
		float fSlow98 = 1.0f - fSlow96;
		float fSlow99 = 1.0f / fSlow98 * fSlow97 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_uniform_faustpower2_f(fSlow98) * Ffi_uniform_faustpower2_f(fSlow97) + -1.0f));
		float fSlow100 = std::exp(-(fConst38 / fSlow86));
		float fSlow101 = std::exp(-(fConst39 / fSlow86)) / fSlow100 + -1.0f;
		float fSlow102 = Ffi_uniform_faustpower2_f(fSlow100);
		float fSlow103 = 1.0f - fSlow102 * fConst25;
		float fSlow104 = 1.0f - fSlow102;
		float fSlow105 = 1.0f / fSlow104 * fSlow103 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_uniform_faustpower2_f(fSlow104) * Ffi_uniform_faustpower2_f(fSlow103) + -1.0f));
		float fSlow106 = std::exp(-(fConst45 / fSlow86));
		float fSlow107 = std::exp(-(fConst46 / fSlow86)) / fSlow106 + -1.0f;
		float fSlow108 = Ffi_uniform_faustpower2_f(fSlow106);
		float fSlow109 = 1.0f - fSlow108 * fConst25;
		float fSlow110 = 1.0f - fSlow108;
		float fSlow111 = 1.0f / fSlow110 * fSlow109 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_uniform_faustpower2_f(fSlow110) * Ffi_uniform_faustpower2_f(fSlow109) + -1.0f));
		float fSlow112 = std::exp(-(fConst52 / fSlow86));
		float fSlow113 = std::exp(-(fConst53 / fSlow86)) / fSlow112 + -1.0f;
		float fSlow114 = Ffi_uniform_faustpower2_f(fSlow112);
		float fSlow115 = 1.0f - fSlow114 * fConst25;
		float fSlow116 = 1.0f - fSlow114;
		float fSlow117 = 1.0f / fSlow116 * fSlow115 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_uniform_faustpower2_f(fSlow116) * Ffi_uniform_faustpower2_f(fSlow115) + -1.0f));
		float fSlow118 = std::exp(-(fConst59 / fSlow86));
		float fSlow119 = std::exp(-(fConst60 / fSlow86)) / fSlow118 + -1.0f;
		float fSlow120 = Ffi_uniform_faustpower2_f(fSlow118);
		float fSlow121 = 1.0f - fSlow120 * fConst25;
		float fSlow122 = 1.0f - fSlow120;
		float fSlow123 = 1.0f / fSlow122 * fSlow121 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_uniform_faustpower2_f(fSlow122) * Ffi_uniform_faustpower2_f(fSlow121) + -1.0f));
		float fSlow124 = std::exp(-(fConst66 / fSlow86));
		float fSlow125 = std::exp(-(fConst67 / fSlow86)) / fSlow124 + -1.0f;
		float fSlow126 = Ffi_uniform_faustpower2_f(fSlow124);
		float fSlow127 = 1.0f - fSlow126 * fConst25;
		float fSlow128 = 1.0f - fSlow126;
		float fSlow129 = 1.0f / fSlow128 * fSlow127 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_uniform_faustpower2_f(fSlow128) * Ffi_uniform_faustpower2_f(fSlow127) + -1.0f));
		float fSlow130 = std::exp(-(fConst73 / fSlow86));
		float fSlow131 = std::exp(-(fConst74 / fSlow86)) / fSlow130 + -1.0f;
		float fSlow132 = Ffi_uniform_faustpower2_f(fSlow130);
		float fSlow133 = 1.0f - fSlow132 * fConst25;
		float fSlow134 = 1.0f - fSlow132;
		float fSlow135 = 1.0f / fSlow134 * fSlow133 - std::sqrt(std::max<float>(0.0f, 1.0f / Ffi_uniform_faustpower2_f(fSlow134) * Ffi_uniform_faustpower2_f(fSlow133) + -1.0f));
		float fSlow136 = 0.525f / std::sqrt(2.0f * fSlow86);
		float fSlow137 = 14.0f * fSlow81;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			fRec0[0] = fConst1 * (fRec0[1] + std::min<float>(3.4028235e+38f, fVec0[1] - fSlow0));
			float fTemp0 = 1.0f - fRec0[0] - fSlow0;
			iVec1[0] = iSlow5;
			int iTemp1 = iSlow5 != iVec1[1];
			fVec2[0] = fSlow12;
			float fTemp2 = ((iTemp1) ? -(fSlow13 * fRec6[1] * fVec2[1]) : fRec7[1]);
			float fTemp3 = ((iTemp1) ? -(fSlow13 * fVec2[1] * fRec7[1]) : fRec6[1]);
			fVec3[0] = fSlow20;
			iRec9[0] = iSlow21 * (iRec9[1] + 1);
			fRec10[0] = fSlow22 + fRec10[1] * float(fVec3[1] >= fSlow20);
			float fTemp4 = fSlow23 * std::max<float>(0.0f, std::min<float>(fConst9 * fRec10[0], std::max<float>(fConst10 * (fConst8 - fRec10[0]) + 1.0f, 0.9f)) * (1.0f - fConst7 * float(iRec9[0]))) - fSlow19 * (fRec1[1] + fRec3[1] + fRec2[1] + fRec4[1]) - fSlow18;
			float fTemp5 = std::pow(std::fabs(fSlow24 * fTemp4) + 0.75f, -4.0f);
			float fTemp6 = 0.25f * (fSlow25 * fTemp4 * (float(fTemp5 > 1.0f) + fTemp5 * float(fTemp5 <= 1.0f)) - fSlow17);
			fVec4[IOTA0 & 8191] = fRec5[1] - fTemp6;
			float fTemp7 = fSlow27 * (0.9f * fVec4[(IOTA0 - iSlow26) & 8191] * fSlow11 - (fSlow14 * fTemp3 + fTemp2));
			fRec6[0] = fSlow28 * (fTemp3 + 0.5f * fTemp7);
			float fTemp8 = fTemp3 + 0.25f * fTemp7;
			fRec7[0] = fSlow28 * (fTemp2 + 2.0f * fSlow9 * fTemp8);
			float fRec8 = fConst6 * fSlow29 * fTemp8;
			fRec5[0] = fRec8;
			fRec1[0] = fRec5[0];
			iVec5[0] = iSlow33;
			int iTemp9 = iSlow33 != iVec5[1];
			fVec6[0] = fSlow40;
			float fTemp10 = ((iTemp9) ? -(fSlow41 * fRec12[1] * fVec6[1]) : fRec13[1]);
			float fTemp11 = ((iTemp9) ? -(fSlow41 * fVec6[1] * fRec13[1]) : fRec12[1]);
			fVec7[IOTA0 & 4095] = fRec11[1] - fTemp6;
			float fTemp12 = fSlow44 * (0.81f * fVec7[(IOTA0 - iSlow43) & 4095] * fSlow39 - (fSlow42 * fTemp11 + fTemp10));
			fRec12[0] = fSlow45 * (fTemp11 + 0.5f * fTemp12);
			float fTemp13 = fTemp11 + 0.25f * fTemp12;
			fRec13[0] = fSlow45 * (fTemp10 + 2.0f * fSlow37 * fTemp13);
			float fRec14 = fConst6 * fSlow46 * fTemp13;
			fRec11[0] = fRec14;
			fRec2[0] = fRec11[0];
			iVec8[0] = iSlow50;
			int iTemp14 = iSlow50 != iVec8[1];
			fVec9[0] = fSlow57;
			float fTemp15 = ((iTemp14) ? -(fSlow58 * fRec16[1] * fVec9[1]) : fRec17[1]);
			float fTemp16 = ((iTemp14) ? -(fSlow58 * fVec9[1] * fRec17[1]) : fRec16[1]);
			fVec10[IOTA0 & 2047] = fRec15[1] - fTemp6;
			float fTemp17 = fSlow61 * (0.729f * fVec10[(IOTA0 - iSlow60) & 2047] * fSlow56 - (fSlow59 * fTemp16 + fTemp15));
			fRec16[0] = fSlow62 * (fTemp16 + 0.5f * fTemp17);
			float fTemp18 = fTemp16 + 0.25f * fTemp17;
			fRec17[0] = fSlow62 * (fTemp15 + 2.0f * fSlow54 * fTemp18);
			float fRec18 = fConst6 * fSlow63 * fTemp18;
			fRec15[0] = fRec18;
			fRec3[0] = fRec15[0];
			iVec11[0] = iSlow67;
			int iTemp19 = iSlow67 != iVec11[1];
			fVec12[0] = fSlow74;
			float fTemp20 = ((iTemp19) ? -(fSlow75 * fRec20[1] * fVec12[1]) : fRec21[1]);
			float fTemp21 = ((iTemp19) ? -(fSlow75 * fVec12[1] * fRec21[1]) : fRec20[1]);
			fVec13[IOTA0 & 2047] = fRec19[1] - fTemp6;
			float fTemp22 = fSlow78 * (0.6561f * fVec13[(IOTA0 - iSlow77) & 2047] * fSlow73 - (fSlow76 * fTemp21 + fTemp20));
			fRec20[0] = fSlow79 * (fTemp21 + 0.5f * fTemp22);
			float fTemp23 = fTemp21 + 0.25f * fTemp22;
			fRec21[0] = fSlow79 * (fTemp20 + 2.0f * fSlow71 * fTemp23);
			float fRec22 = fConst6 * fSlow80 * fTemp23;
			fRec19[0] = fRec22;
			fRec4[0] = fRec19[0];
			float fTemp24 = fRec4[0] + fRec1[0] + fRec3[0] + fRec2[0];
			fVec14[IOTA0 & 8191] = fTemp24;
			float fTemp25 = fVec14[(IOTA0 - iSlow84) & 8191];
			float fTemp26 = fSlow0 + fRec0[0];
			float fTemp27 = fSlow85 * fTemp26 * fTemp25;
			float fTemp28 = fRec27[1] - fRec33[1];
			fRec33[0] = fRec33[1] + fConst20 * fTemp28;
			float fRec34 = fRec33[1] + fConst19 * fTemp28;
			float fTemp29 = fSlow87 * (fRec27[1] + fSlow88 * fRec34);
			fVec15[0] = fTemp29;
			fRec35[0] = fSlow92 * (fRec35[1] + std::min<float>(3.4028235e+38f, fVec15[1] - fTemp29));
			fVec16[IOTA0 & 65535] = 0.35355338f * (fRec35[0] + fTemp29) + 1e-20f;
			float fTemp30 = fVec16[(IOTA0 - iConst27) & 65535] + fTemp27 - 0.6f * fRec31[1];
			fVec17[IOTA0 & 8191] = fTemp30;
			fRec31[0] = fVec17[(IOTA0 - iConst28) & 8191];
			float fRec32 = 0.6f * fTemp30;
			float fTemp31 = fSlow93 * fTemp26 * fTemp24;
			float fTemp32 = fRec23[1] - fRec38[1];
			fRec38[0] = fRec38[1] + fConst20 * fTemp32;
			float fRec39 = fRec38[1] + fConst19 * fTemp32;
			float fTemp33 = fSlow94 * (fRec23[1] + fSlow95 * fRec39);
			fVec18[0] = fTemp33;
			fRec40[0] = fSlow99 * (fRec40[1] + std::min<float>(3.4028235e+38f, fVec18[1] - fTemp33));
			fVec19[IOTA0 & 32767] = 0.35355338f * (fRec40[0] + fTemp33) + 1e-20f;
			float fTemp34 = fVec19[(IOTA0 - iConst34) & 32767] + fTemp31 - 0.6f * fRec36[1];
			fVec20[IOTA0 & 4095] = fTemp34;
			fRec36[0] = fVec20[(IOTA0 - iConst35) & 4095];
			float fRec37 = 0.6f * fTemp34;
			float fTemp35 = fRec37 + fRec32;
			float fTemp36 = fRec25[1] - fRec43[1];
			fRec43[0] = fRec43[1] + fConst20 * fTemp36;
			float fRec44 = fRec43[1] + fConst19 * fTemp36;
			float fTemp37 = fSlow100 * (fRec25[1] + fSlow101 * fRec44);
			fVec21[0] = fTemp37;
			fRec45[0] = fSlow105 * (fRec45[1] + std::min<float>(3.4028235e+38f, fVec21[1] - fTemp37));
			fVec22[IOTA0 & 32767] = 0.35355338f * (fRec45[0] + fTemp37) + 1e-20f;
			float fTemp38 = fVec22[(IOTA0 - iConst41) & 32767] - (fTemp31 + 0.6f * fRec41[1]);
			fVec23[IOTA0 & 8191] = fTemp38;
			fRec41[0] = fVec23[(IOTA0 - iConst42) & 8191];
			float fRec42 = 0.6f * fTemp38;
			float fTemp39 = fRec29[1] - fRec48[1];
			fRec48[0] = fRec48[1] + fConst20 * fTemp39;
			float fRec49 = fRec48[1] + fConst19 * fTemp39;
			float fTemp40 = fSlow106 * (fRec29[1] + fSlow107 * fRec49);
			fVec24[0] = fTemp40;
			fRec50[0] = fSlow111 * (fRec50[1] + std::min<float>(3.4028235e+38f, fVec24[1] - fTemp40));
			fVec25[IOTA0 & 32767] = 0.35355338f * (fRec50[0] + fTemp40) + 1e-20f;
			float fTemp41 = fVec25[(IOTA0 - iConst48) & 32767] - (fTemp27 + 0.6f * fRec46[1]);
			fVec26[IOTA0 & 4095] = fTemp41;
			fRec46[0] = fVec26[(IOTA0 - iConst49) & 4095];
			float fRec47 = 0.6f * fTemp41;
			float fTemp42 = fRec47 + fRec42 + fTemp35;
			float fTemp43 = fRec24[1] - fRec53[1];
			fRec53[0] = fRec53[1] + fConst20 * fTemp43;
			float fRec54 = fRec53[1] + fConst19 * fTemp43;
			float fTemp44 = fSlow112 * (fRec24[1] + fSlow113 * fRec54);
			fVec27[0] = fTemp44;
			fRec55[0] = fSlow117 * (fRec55[1] + std::min<float>(3.4028235e+38f, fVec27[1] - fTemp44));
			fVec28[IOTA0 & 65535] = 0.35355338f * (fRec55[0] + fTemp44) + 1e-20f;
			float fTemp45 = fVec28[(IOTA0 - iConst55) & 65535] + fTemp31 + 0.6f * fRec51[1];
			fVec29[IOTA0 & 8191] = fTemp45;
			fRec51[0] = fVec29[(IOTA0 - iConst56) & 8191];
			float fRec52 = -(0.6f * fTemp45);
			float fTemp46 = fRec28[1] - fRec58[1];
			fRec58[0] = fRec58[1] + fConst20 * fTemp46;
			float fRec59 = fRec58[1] + fConst19 * fTemp46;
			float fTemp47 = fSlow118 * (fRec28[1] + fSlow119 * fRec59);
			fVec30[0] = fTemp47;
			fRec60[0] = fSlow123 * (fRec60[1] + std::min<float>(3.4028235e+38f, fVec30[1] - fTemp47));
			fVec31[IOTA0 & 65535] = 0.35355338f * (fRec60[0] + fTemp47) + 1e-20f;
			float fTemp48 = fVec31[(IOTA0 - iConst62) & 65535] + fTemp27 + 0.6f * fRec56[1];
			fVec32[IOTA0 & 8191] = fTemp48;
			fRec56[0] = fVec32[(IOTA0 - iConst63) & 8191];
			float fRec57 = -(0.6f * fTemp48);
			float fTemp49 = fRec26[1] - fRec63[1];
			fRec63[0] = fRec63[1] + fConst20 * fTemp49;
			float fRec64 = fRec63[1] + fConst19 * fTemp49;
			float fTemp50 = fSlow124 * (fRec26[1] + fSlow125 * fRec64);
			fVec33[0] = fTemp50;
			fRec65[0] = fSlow129 * (fRec65[1] + std::min<float>(3.4028235e+38f, fVec33[1] - fTemp50));
			fVec34[IOTA0 & 65535] = 0.35355338f * (fRec65[0] + fTemp50) + 1e-20f;
			float fTemp51 = 0.6f * fRec61[1] + fVec34[(IOTA0 - iConst69) & 65535];
			fVec35[IOTA0 & 8191] = fTemp51 - fTemp31;
			fRec61[0] = fVec35[(IOTA0 - iConst70) & 8191];
			float fRec62 = 0.6f * (fTemp31 - fTemp51);
			float fTemp52 = fRec30[1] - fRec68[1];
			fRec68[0] = fRec68[1] + fConst20 * fTemp52;
			float fRec69 = fRec68[1] + fConst19 * fTemp52;
			float fTemp53 = fSlow130 * (fRec30[1] + fSlow131 * fRec69);
			fVec36[0] = fTemp53;
			fRec70[0] = fSlow135 * (fRec70[1] + std::min<float>(3.4028235e+38f, fVec36[1] - fTemp53));
			fVec37[IOTA0 & 65535] = 0.35355338f * (fRec70[0] + fTemp53) + 1e-20f;
			float fTemp54 = 0.6f * fRec66[1] + fVec37[(IOTA0 - iConst76) & 65535];
			fVec38[IOTA0 & 4095] = fTemp54 - fTemp27;
			fRec66[0] = fVec38[(IOTA0 - iConst77) & 4095];
			float fRec67 = 0.6f * (fTemp27 - fTemp54);
			fRec23[0] = fRec66[1] + fRec61[1] + fRec56[1] + fRec51[1] + fRec46[1] + fRec41[1] + fRec31[1] + fRec36[1] + fRec67 + fRec62 + fRec57 + fRec52 + fTemp42;
			fRec24[0] = fRec46[1] + fRec41[1] + fRec31[1] + fRec36[1] + fTemp42 - (fRec66[1] + fRec61[1] + fRec56[1] + fRec51[1] + fRec67 + fRec62 + fRec52 + fRec57);
			float fTemp55 = fRec42 + fRec47;
			fRec25[0] = fRec56[1] + fRec51[1] + fRec31[1] + fRec36[1] + fRec57 + fRec52 + fTemp35 - (fRec66[1] + fRec61[1] + fRec46[1] + fRec41[1] + fRec67 + fRec62 + fTemp55);
			fRec26[0] = fRec66[1] + fRec61[1] + fRec31[1] + fRec36[1] + fRec67 + fRec62 + fTemp35 - (fRec56[1] + fRec51[1] + fRec46[1] + fRec41[1] + fRec57 + fRec52 + fTemp55);
			float fTemp56 = fRec32 + fRec47;
			float fTemp57 = fRec37 + fRec42;
			fRec27[0] = fRec61[1] + fRec51[1] + fRec41[1] + fRec36[1] + fRec62 + fRec52 + fTemp57 - (fRec66[1] + fRec56[1] + fRec46[1] + fRec31[1] + fRec67 + fRec57 + fTemp56);
			fRec28[0] = fRec66[1] + fRec56[1] + fRec41[1] + fRec36[1] + fRec67 + fRec57 + fTemp57 - (fRec61[1] + fRec51[1] + fRec46[1] + fRec31[1] + fRec62 + fRec52 + fTemp56);
			float fTemp58 = fRec32 + fRec42;
			float fTemp59 = fRec37 + fRec47;
			fRec29[0] = fRec66[1] + fRec51[1] + fRec46[1] + fRec36[1] + fRec67 + fRec52 + fTemp59 - (fRec61[1] + fRec56[1] + fRec41[1] + fRec31[1] + fRec62 + fRec57 + fTemp58);
			fRec30[0] = fRec61[1] + fRec56[1] + fRec46[1] + fRec36[1] + fRec62 + fRec57 + fTemp59 - (fRec66[1] + fRec51[1] + fRec41[1] + fRec31[1] + fRec67 + fRec52 + fTemp58);
			output0[i0] = FAUSTFLOAT(fSlow136 * (fRec24[0] + fRec25[0]) + fSlow83 * fTemp24 * fTemp0);
			output1[i0] = FAUSTFLOAT(fSlow136 * (fRec24[0] - fRec25[0]) + fSlow137 * fTemp25 * fTemp0);
			fVec0[1] = fVec0[0];
			fRec0[1] = fRec0[0];
			iVec1[1] = iVec1[0];
			fVec2[1] = fVec2[0];
			fVec3[1] = fVec3[0];
			iRec9[1] = iRec9[0];
			fRec10[1] = fRec10[0];
			IOTA0 = IOTA0 + 1;
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec5[1] = fRec5[0];
			fRec1[1] = fRec1[0];
			iVec5[1] = iVec5[0];
			fVec6[1] = fVec6[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec11[1] = fRec11[0];
			fRec2[1] = fRec2[0];
			iVec8[1] = iVec8[0];
			fVec9[1] = fVec9[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec15[1] = fRec15[0];
			fRec3[1] = fRec3[0];
			iVec11[1] = iVec11[0];
			fVec12[1] = fVec12[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec19[1] = fRec19[0];
			fRec4[1] = fRec4[0];
			fRec33[1] = fRec33[0];
			fVec15[1] = fVec15[0];
			fRec35[1] = fRec35[0];
			fRec31[1] = fRec31[0];
			fRec38[1] = fRec38[0];
			fVec18[1] = fVec18[0];
			fRec40[1] = fRec40[0];
			fRec36[1] = fRec36[0];
			fRec43[1] = fRec43[0];
			fVec21[1] = fVec21[0];
			fRec45[1] = fRec45[0];
			fRec41[1] = fRec41[0];
			fRec48[1] = fRec48[0];
			fVec24[1] = fVec24[0];
			fRec50[1] = fRec50[0];
			fRec46[1] = fRec46[0];
			fRec53[1] = fRec53[0];
			fVec27[1] = fVec27[0];
			fRec55[1] = fRec55[0];
			fRec51[1] = fRec51[0];
			fRec58[1] = fRec58[0];
			fVec30[1] = fVec30[0];
			fRec60[1] = fRec60[0];
			fRec56[1] = fRec56[0];
			fRec63[1] = fRec63[0];
			fVec33[1] = fVec33[0];
			fRec65[1] = fRec65[0];
			fRec61[1] = fRec61[0];
			fRec68[1] = fRec68[0];
			fVec36[1] = fVec36[0];
			fRec70[1] = fRec70[0];
			fRec66[1] = fRec66[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
		}
	}
};
dsp* makeFfi_uniform()    { return new Ffi_uniform(); }

class Ffi_clar2SIG0 {
  private:
	int iVec2[2];
	int iRec17[2];
  public:
	int getNumInputsFfi_clar2SIG0() {
		return 0;
	}
	int getNumOutputsFfi_clar2SIG0() {
		return 1;
	}
	void instanceInitFfi_clar2SIG0(int sample_rate) {
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iVec2[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec17[l7] = 0;
		}
	}
	void fillFfi_clar2SIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec17[0] = (iVec2[1] + iRec17[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec17[0]));
			iVec2[1] = iVec2[0];
			iRec17[1] = iRec17[0];
		}
	}
};
static Ffi_clar2SIG0* newFfi_clar2SIG0() { return (Ffi_clar2SIG0*)new Ffi_clar2SIG0(); }
static void deleteFfi_clar2SIG0(Ffi_clar2SIG0* dsp) { delete dsp; }
static float ftbl0Ffi_clar2SIG0[65536];
class Ffi_clar2 : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	float fConst2;
	int iRec8[2];
	FAUSTFLOAT fHslider0;
	float fConst3;
	float fRec14[2];
	int iConst7;
	int iConst8;
	int iRec18[2];
	int iRec19[2];
	FAUSTFLOAT fHslider1;
	float fConst9;
	float fConst10;
	int iRec23[2];
	float fConst11;
	float fConst12;
	float fRec20[2];
	float fConst13;
	float fRec21[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fRec15[2];
	FAUSTFLOAT fHslider4;
	int IOTA0;
	float fRec16[2048];
	float fConst14;
	float fConst15;
	float fConst16;
	FAUSTFLOAT fHslider5;
	float fConst17;
	float fVec3[2];
	float fRec13[3];
	float fRec4[2048];
	float fRec2[2];
 public:
	Ffi_clar2() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Ffi_clar2SIG0* sig0 = newFfi_clar2SIG0();
		sig0->instanceInitFfi_clar2SIG0(sample_rate);
		sig0->fillFfi_clar2SIG0(65536, ftbl0Ffi_clar2SIG0);
		deleteFfi_clar2SIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.15f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.05f * fConst0);
		fConst3 = 4.41e+04f / fConst0;
		float fConst4 = 5.0f / fConst0;
		float fConst5 = 1.0737418e+09f * (fConst4 - std::rint(fConst4));
		float fConst6 = std::floor(fConst5);
		iConst7 = int(16777216.0f * (fConst5 - fConst6));
		iConst8 = int(fConst6);
		fConst9 = std::tan(std::max<float>(0.0f, std::min<float>(6283.1855f / fConst0, 1.5676547f)));
		fConst10 = fConst9 + 1.4142135f;
		fConst11 = fConst9 * std::min<float>(3.4028235e+38f, 1.0f / (fConst9 * fConst10 + 1.0f));
		fConst12 = 2.0f * fConst11;
		fConst13 = 2.0f * fConst9;
		fConst14 = 0.00882353f * fConst0 + 4.0f;
		fConst15 = 1.02e+03f / fConst0;
		fConst16 = 3.4e+02f / fConst0;
		fConst17 = 0.0014705883f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.1f);
		fHslider2 = FAUSTFLOAT(0.8f);
		fHslider3 = FAUSTFLOAT(0.7f);
		fHslider4 = FAUSTFLOAT(0.5f);
		fHslider5 = FAUSTFLOAT(2.2e+02f);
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
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec14[l5] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec18[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec19[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec23[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec20[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec21[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec15[l13] = 0.0f;
		}
		IOTA0 = 0;
		for (int l14 = 0; l14 < 2048; l14 = l14 + 1) {
			fRec16[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fVec3[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 3; l16 = l16 + 1) {
			fRec13[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2048; l17 = l17 + 1) {
			fRec4[l17] = 0.0f;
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
	virtual Ffi_clar2* clone() {
		return new Ffi_clar2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Breath", &fHslider3, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.3f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0007f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Vibrato", &fHslider1, FAUSTFLOAT(0.1f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0005f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Reed", &fHslider4, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0007f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Bell", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0008f));
		ui_interface->addHorizontalSlider("freq", &fHslider5, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider2, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = std::pow(float(fHslider0), fConst3);
		float fSlow4 = float(fHslider1);
		float fSlow5 = float(fHslider2);
		float fSlow6 = float(fHslider3) * fSlow5;
		float fSlow7 = 0.26f * float(fHslider4) + -0.44f;
		float fSlow8 = fConst17 * std::max<float>(fConst15, 1.7e+02f / float(fHslider5) - fConst16 * (0.964f * (fSlow3 / std::max<float>(1.0f - fSlow3, 0.01f)) + 5.99f));
		float fSlow9 = fSlow8 + -1.499995f;
		int iSlow10 = int(std::min<float>(fConst14, std::max<float>(-4.0f, fSlow9)));
		int iSlow11 = int(std::min<float>(fConst14, float(std::max<int>(0, iSlow10 + 4)))) + 1;
		float fSlow12 = std::floor(fSlow9);
		float fSlow13 = fSlow8 + (-3.0f - fSlow12);
		float fSlow14 = fSlow8 + (-2.0f - fSlow12);
		float fSlow15 = fSlow8 + (-1.0f - fSlow12);
		float fSlow16 = fSlow8 - fSlow12;
		float fSlow17 = fSlow16 * fSlow15;
		float fSlow18 = fSlow17 * fSlow14;
		float fSlow19 = 0.041666668f * fSlow18 * fSlow13;
		int iSlow20 = int(std::min<float>(fConst14, float(std::max<int>(0, iSlow10 + 3)))) + 1;
		float fSlow21 = 0.16666667f * fSlow18;
		int iSlow22 = int(std::min<float>(fConst14, float(std::max<int>(0, iSlow10 + 2)))) + 1;
		float fSlow23 = 0.25f * fSlow17;
		int iSlow24 = int(std::min<float>(fConst14, float(std::max<int>(0, iSlow10 + 1)))) + 1;
		float fSlow25 = 0.16666667f * fSlow16;
		int iSlow26 = int(std::min<float>(fConst14, float(std::max<int>(0, iSlow10)))) + 1;
		float fSlow27 = 0.041666668f * fSlow15;
		float fSlow28 = fSlow8 + (-4.0f - fSlow12);
		float fSlow29 = 0.7f * fSlow5;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0])));
			iRec8[0] = 0;
			fRec14[0] = fSlow3 * (fRec14[1] + std::min<float>(3.4028235e+38f, fRec13[2] - fRec13[1]));
			float fRec12 = fRec14[0] + fRec13[1] + float(iRec8[1]);
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iConst7 + iRec19[1];
			iRec18[0] = ((iTemp1) ? 0 : (iConst8 + iRec18[1] + (iTemp2 >> 24)) & 1073741823);
			iRec19[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = fSlow4 * ftbl0Ffi_clar2SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec18[0] >> 6)), 65535))];
			iRec23[0] = 1103515245 * iRec23[1] + 12345;
			float fTemp4 = 4.656613e-10f * float(iRec23[0]);
			float fTemp5 = fTemp4 - (fConst10 * fRec20[1] + fRec21[1]);
			fRec20[0] = fRec20[1] + fConst12 * fTemp5;
			float fTemp6 = fRec20[1] + fConst11 * fTemp5;
			fRec21[0] = fRec21[1] + fConst13 * fTemp6;
			float fRec22 = fRec21[1] + fConst9 * fTemp6;
			float fTemp7 = fSlow6 * fTemp0 * (0.05f * fRec22 + 1.0f);
			fRec15[0] = fTemp7 + fRec2[1] + fTemp3;
			fRec16[IOTA0 & 2047] = fTemp3 + fTemp7 - fRec15[1] * std::max<float>(-1.0f, std::min<float>(1.0f, 0.7f - fSlow7 * fRec15[1]));
			fVec3[0] = fSlow28 * (fSlow13 * (fSlow14 * (fSlow27 * fRec16[(IOTA0 - iSlow26) & 2047] - fSlow25 * fRec16[(IOTA0 - iSlow24) & 2047]) + fSlow23 * fRec16[(IOTA0 - iSlow22) & 2047]) - fSlow21 * fRec16[(IOTA0 - iSlow20) & 2047]) + fSlow19 * fRec16[(IOTA0 - iSlow11) & 2047];
			fRec13[0] = fVec3[1];
			float fRec9 = fRec12;
			float fRec10 = fRec13[0];
			float fRec11 = fRec13[0];
			fRec4[IOTA0 & 2047] = fRec9;
			float fRec5 = fSlow28 * (fSlow13 * (fSlow14 * (fSlow27 * fRec4[(IOTA0 - iSlow26) & 2047] - fSlow25 * fRec4[(IOTA0 - iSlow24) & 2047]) + fSlow23 * fRec4[(IOTA0 - iSlow22) & 2047]) - fSlow21 * fRec4[(IOTA0 - iSlow20) & 2047]) + fSlow19 * fRec4[(IOTA0 - iSlow11) & 2047];
			float fRec6 = fRec10;
			float fRec7 = fRec11;
			fRec2[0] = fRec5;
			float fRec3 = fRec7;
			output0[i0] = FAUSTFLOAT(fSlow29 * fRec3 * fTemp0);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec8[1] = iRec8[0];
			fRec14[1] = fRec14[0];
			iRec18[1] = iRec18[0];
			iRec19[1] = iRec19[0];
			iRec23[1] = iRec23[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec15[1] = fRec15[0];
			IOTA0 = IOTA0 + 1;
			fVec3[1] = fVec3[0];
			fRec13[2] = fRec13[1];
			fRec13[1] = fRec13[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFfi_clar2()    { return new Ffi_clar2(); }

class Ffi_brass2SIG0 {
  private:
	int iVec2[2];
	int iRec22[2];
  public:
	int getNumInputsFfi_brass2SIG0() {
		return 0;
	}
	int getNumOutputsFfi_brass2SIG0() {
		return 1;
	}
	void instanceInitFfi_brass2SIG0(int sample_rate) {
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iVec2[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec22[l11] = 0;
		}
	}
	void fillFfi_brass2SIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec22[0] = (iVec2[1] + iRec22[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec22[0]));
			iVec2[1] = iVec2[0];
			iRec22[1] = iRec22[0];
		}
	}
};
static Ffi_brass2SIG0* newFfi_brass2SIG0() { return (Ffi_brass2SIG0*)new Ffi_brass2SIG0(); }
static void deleteFfi_brass2SIG0(Ffi_brass2SIG0* dsp) { delete dsp; }
static float ftbl0Ffi_brass2SIG0[65536];
static float Ffi_brass2_faustpower2_f(float value) {
	return value * value;
}
class Ffi_brass2 : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec0[2];
	int fSampleRate;
	float fConst1;
	float fRec1[2];
	float fConst2;
	int iRec8[2];
	FAUSTFLOAT fHslider0;
	float fConst3;
	float fRec14[2];
	float fRec15[2];
	float fConst4;
	float fConst5;
	int iRec21[2];
	float fConst6;
	float fConst7;
	float fRec18[2];
	float fConst8;
	float fRec19[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	int iConst12;
	int iConst13;
	int iRec23[2];
	int iRec24[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fConst14;
	float fConst15;
	float fConst16;
	int iVec3[2];
	float fConst17;
	float fConst18;
	float fVec4[2];
	float fRec25[2];
	float fRec26[2];
	float fVec5[2];
	float fVec6[2];
	float fConst19;
	float fRec17[2];
	int IOTA0;
	float fRec16[4096];
	float fConst20;
	float fConst21;
	float fConst22;
	float fConst23;
	float fConst24;
	float fVec7[2];
	float fRec13[3];
	float fRec4[4096];
	float fRec2[2];
 public:
	Ffi_brass2() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Ffi_brass2SIG0* sig0 = newFfi_brass2SIG0();
		sig0->instanceInitFfi_brass2SIG0(sample_rate);
		sig0->fillFfi_brass2SIG0(65536, ftbl0Ffi_brass2SIG0);
		deleteFfi_brass2SIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.15f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.06f * fConst0);
		fConst3 = 4.41e+04f / fConst0;
		fConst4 = std::tan(std::max<float>(0.0f, std::min<float>(6283.1855f / fConst0, 1.5676547f)));
		fConst5 = fConst4 + 1.4142135f;
		fConst6 = fConst4 * std::min<float>(3.4028235e+38f, 1.0f / (fConst4 * fConst5 + 1.0f));
		fConst7 = 2.0f * fConst6;
		fConst8 = 2.0f * fConst4;
		float fConst9 = 5.0f / fConst0;
		float fConst10 = 1.0737418e+09f * (fConst9 - std::rint(fConst9));
		float fConst11 = std::floor(fConst10);
		iConst12 = int(16777216.0f * (fConst10 - fConst11));
		iConst13 = int(fConst11);
		fConst14 = 3.1415927f / fConst0;
		fConst15 = 0.30068183f / fConst0;
		fConst16 = 0.090409555f / Ffi_brass2_faustpower2_f(fConst0);
		fConst17 = 100.22727f / fConst0;
		fConst18 = 0.60136366f / fConst0;
		fConst19 = std::pow(0.995f, fConst3);
		fConst20 = 0.014705882f * fConst0 + 4.0f;
		fConst21 = 6.2831855f / fConst0;
		fConst22 = 0.15915494f * fConst0;
		fConst23 = 1.0f / fConst0;
		fConst24 = 0.5f * fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.6f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(0.7f);
		fHslider3 = FAUSTFLOAT(0.05f);
		fHslider4 = FAUSTFLOAT(0.5f);
		fHslider5 = FAUSTFLOAT(2.2e+02f);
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
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec14[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec15[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec21[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec18[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec19[l9] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec23[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec24[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iVec3[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fVec4[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec25[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec26[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fVec5[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fVec6[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec17[l20] = 0.0f;
		}
		IOTA0 = 0;
		for (int l21 = 0; l21 < 4096; l21 = l21 + 1) {
			fRec16[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fVec7[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 3; l23 = l23 + 1) {
			fRec13[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 4096; l24 = l24 + 1) {
			fRec4[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec2[l25] = 0.0f;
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
	virtual Ffi_brass2* clone() {
		return new Ffi_brass2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Lips", &fHslider4, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0006f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->addHorizontalSlider("Open", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0009f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Breath", &fHslider2, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.3f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0007f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Vibrato", &fHslider3, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0005f));
		ui_interface->addHorizontalSlider("freq", &fHslider5, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = std::pow(float(fHslider0), fConst3);
		float fSlow4 = float(fHslider1);
		float fSlow5 = float(fHslider2) * fSlow4;
		float fSlow6 = float(fHslider3);
		float fSlow7 = std::pow(4.0f, 2.0f * float(fHslider4) + -1.0f);
		float fSlow8 = float(fHslider5);
		float fSlow9 = fSlow8 * fSlow7;
		float fSlow10 = fConst14 * fSlow9;
		float fSlow11 = fConst15 * fSlow9;
		float fSlow12 = 1.0f - fSlow11;
		float fSlow13 = fConst16 * Ffi_brass2_faustpower2_f(fSlow8) * Ffi_brass2_faustpower2_f(fSlow7);
		float fSlow14 = fSlow13 + 4.0f * fSlow12 * Ffi_brass2_faustpower2_f(std::cos(fSlow10));
		float fSlow15 = fSlow13 + 4.0f * fSlow12 * Ffi_brass2_faustpower2_f(std::sin(fSlow10));
		int iSlow16 = fSlow15 > fSlow14;
		float fSlow17 = std::max<float>(((iSlow16) ? fSlow15 : fSlow14), 1.4210855e-14f);
		float fSlow18 = std::min<float>(3.4028235e+38f, 1.0f / fSlow17);
		float fSlow19 = 0.012f * Ffi_brass2_faustpower2_f(fConst17 * fSlow9);
		float fSlow20 = fConst18 * fSlow9 * (2.0f - fSlow11);
		float fSlow21 = std::max<float>(((iSlow16) ? fSlow14 : fSlow15), 1.4210855e-14f);
		float fSlow22 = std::sqrt(fSlow18 * fSlow21);
		float fSlow23 = fSlow18 * std::min<float>(3.4028235e+38f, 1.0f / fSlow22);
		float fSlow24 = fSlow23 * (2.0f - fSlow20 * fSlow18);
		float fSlow25 = std::min<float>(3.4028235e+38f, 1.0f / fSlow21) - fSlow18;
		float fSlow26 = std::max<float>(1.1754944e-38f, std::max<float>(std::fabs(fSlow24), std::fabs(fSlow25)));
		float fSlow27 = std::min<float>(3.4028235e+38f, 1.0f / fSlow26);
		float fSlow28 = fSlow22 * fSlow26;
		float fSlow29 = fSlow23 * (fSlow20 + fSlow21);
		float fSlow30 = fSlow17 * fSlow22;
		float fSlow31 = float(1 - 2 * iSlow16);
		float fSlow32 = 1.2081f - 1.2447f * std::pow(fSlow8, -0.9191f);
		float fSlow33 = fConst21 * (fSlow8 / fSlow32);
		float fSlow34 = std::sin(fSlow33);
		float fSlow35 = std::cos(fSlow33);
		float fSlow36 = std::atan2(fSlow34, 1.0f - fSlow35);
		float fSlow37 = std::atan2(fConst19 * fSlow34, 1.0f - fConst19 * fSlow35);
		float fSlow38 = std::atan2(fSlow3 * fSlow34, 1.0f - fSlow3 * fSlow35);
		float fSlow39 = fSlow32 / fSlow8;
		int iSlow40 = int(std::min<float>(fConst20, std::max<float>(-4.0f, fConst24 * (fSlow39 - fConst23 * (fConst22 * (fSlow32 * (fSlow38 + fSlow37 - fSlow36) / fSlow8) + 6.0f)) + -1.499995f)));
		int iSlow41 = int(std::min<float>(fConst20, float(std::max<int>(0, iSlow40 + 4)))) + 1;
		float fSlow42 = fConst24 * (fSlow39 - fConst23 * (fConst22 * (fSlow32 * (fSlow38 - (fSlow36 - fSlow37)) / fSlow8) + 6.0f));
		float fSlow43 = std::floor(fSlow42 + -1.499995f);
		float fSlow44 = fSlow42 + (-3.0f - fSlow43);
		float fSlow45 = fSlow42 + (-2.0f - fSlow43);
		float fSlow46 = fSlow42 + (-1.0f - fSlow43);
		float fSlow47 = fSlow42 - fSlow43;
		float fSlow48 = fSlow47 * fSlow46;
		float fSlow49 = fSlow48 * fSlow45;
		float fSlow50 = 0.041666668f * fSlow49 * fSlow44;
		int iSlow51 = int(std::min<float>(fConst20, float(std::max<int>(0, iSlow40 + 3)))) + 1;
		float fSlow52 = 0.16666667f * fSlow49;
		int iSlow53 = int(std::min<float>(fConst20, float(std::max<int>(0, iSlow40 + 2)))) + 1;
		float fSlow54 = 0.25f * fSlow48;
		int iSlow55 = int(std::min<float>(fConst20, float(std::max<int>(0, iSlow40 + 1)))) + 1;
		float fSlow56 = 0.16666667f * fSlow47;
		int iSlow57 = int(std::min<float>(fConst20, float(std::max<int>(0, iSlow40)))) + 1;
		float fSlow58 = 0.041666668f * fSlow46;
		float fSlow59 = fSlow42 + (-4.0f - fSlow43);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0])));
			iRec8[0] = 0;
			fRec14[0] = fSlow3 * (fRec14[1] + std::min<float>(3.4028235e+38f, fRec13[2] - fRec13[1]));
			float fRec12 = fRec14[0] + fRec13[1] + float(iRec8[1]);
			fRec15[0] = fRec2[1];
			iRec21[0] = 1103515245 * iRec21[1] + 12345;
			float fTemp1 = 4.656613e-10f * float(iRec21[0]);
			float fTemp2 = fTemp1 - (fConst5 * fRec18[1] + fRec19[1]);
			fRec18[0] = fRec18[1] + fConst7 * fTemp2;
			float fTemp3 = fRec18[1] + fConst6 * fTemp2;
			fRec19[0] = fRec19[1] + fConst8 * fTemp3;
			float fRec20 = fRec19[1] + fConst4 * fTemp3;
			int iTemp4 = 1 - iVec0[1];
			int iTemp5 = iConst12 + iRec24[1];
			iRec23[0] = ((iTemp4) ? 0 : (iConst13 + iRec23[1] + (iTemp5 >> 24)) & 1073741823);
			iRec24[0] = ((iTemp4) ? 0 : iTemp5 & 16777215);
			float fTemp6 = fSlow6 * ftbl0Ffi_brass2SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec23[0] >> 6)), 65535))] + fSlow5 * fTemp0 * (0.05f * fRec20 + 1.0f);
			float fTemp7 = 0.3f * fTemp6 - 0.85f * fRec15[1];
			iVec3[0] = iSlow16;
			int iTemp8 = iSlow16 != iVec3[1];
			fVec4[0] = fSlow27;
			float fTemp9 = ((iTemp8) ? -(fSlow28 * fRec25[1] * fVec4[1]) : fRec26[1]);
			float fTemp10 = ((iTemp8) ? -(fSlow28 * fVec4[1] * fRec26[1]) : fRec25[1]);
			float fTemp11 = fSlow30 * (fSlow19 * fTemp7 * fSlow26 - (fSlow29 * fTemp10 + fTemp9));
			fRec25[0] = fSlow31 * (fTemp10 + 0.5f * fTemp11);
			float fTemp12 = fTemp10 + 0.25f * fTemp11;
			float fTemp13 = fSlow22 * fTemp12;
			fRec26[0] = fSlow31 * (fTemp9 + 2.0f * fTemp13);
			float fRec27 = fSlow27 * (fSlow24 * fTemp12 + fSlow25 * (fTemp9 + fTemp13));
			fVec5[0] = fRec27 + fSlow19 * fSlow18 * fTemp7;
			float fTemp14 = std::max<float>(-1.0f, std::min<float>(1.0f, Ffi_brass2_faustpower2_f(fVec5[1])));
			float fTemp15 = 0.85f * fRec15[1] * (1.0f - fTemp14);
			float fTemp16 = 0.3f * fTemp6 * fTemp14;
			fVec6[0] = fTemp16 + fTemp15;
			fRec17[0] = fTemp15 + fConst19 * fRec17[1] + fTemp16 - fVec6[1];
			fRec16[IOTA0 & 4095] = fRec17[0];
			fVec7[0] = fSlow59 * (fSlow44 * (fSlow45 * (fSlow58 * fRec16[(IOTA0 - iSlow57) & 4095] - fSlow56 * fRec16[(IOTA0 - iSlow55) & 4095]) + fSlow54 * fRec16[(IOTA0 - iSlow53) & 4095]) - fSlow52 * fRec16[(IOTA0 - iSlow51) & 4095]) + fSlow50 * fRec16[(IOTA0 - iSlow41) & 4095];
			fRec13[0] = fVec7[1];
			float fRec9 = fRec12;
			float fRec10 = fRec13[0];
			float fRec11 = fRec13[0];
			fRec4[IOTA0 & 4095] = fRec9;
			float fRec5 = fSlow59 * (fSlow44 * (fSlow45 * (fSlow58 * fRec4[(IOTA0 - iSlow57) & 4095] - fSlow56 * fRec4[(IOTA0 - iSlow55) & 4095]) + fSlow54 * fRec4[(IOTA0 - iSlow53) & 4095]) - fSlow52 * fRec4[(IOTA0 - iSlow51) & 4095]) + fSlow50 * fRec4[(IOTA0 - iSlow41) & 4095];
			float fRec6 = fRec10;
			float fRec7 = fRec11;
			fRec2[0] = fRec5;
			float fRec3 = fRec7;
			output0[i0] = FAUSTFLOAT(fSlow4 * fRec3 * fTemp0);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec8[1] = iRec8[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			iRec21[1] = iRec21[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			iRec23[1] = iRec23[0];
			iRec24[1] = iRec24[0];
			iVec3[1] = iVec3[0];
			fVec4[1] = fVec4[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fVec5[1] = fVec5[0];
			fVec6[1] = fVec6[0];
			fRec17[1] = fRec17[0];
			IOTA0 = IOTA0 + 1;
			fVec7[1] = fVec7[0];
			fRec13[2] = fRec13[1];
			fRec13[1] = fRec13[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFfi_brass2()    { return new Ffi_brass2(); }

class Ffi_flute3SIG0 {
  private:
	int iVec3[2];
	int iRec30[2];
  public:
	int getNumInputsFfi_flute3SIG0() {
		return 0;
	}
	int getNumOutputsFfi_flute3SIG0() {
		return 1;
	}
	void instanceInitFfi_flute3SIG0(int sample_rate) {
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iVec3[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec30[l13] = 0;
		}
	}
	void fillFfi_flute3SIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec3[0] = 1;
			iRec30[0] = (iVec3[1] + iRec30[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec30[0]));
			iVec3[1] = iVec3[0];
			iRec30[1] = iRec30[0];
		}
	}
};
static Ffi_flute3SIG0* newFfi_flute3SIG0() { return (Ffi_flute3SIG0*)new Ffi_flute3SIG0(); }
static void deleteFfi_flute3SIG0(Ffi_flute3SIG0* dsp) { delete dsp; }
static float ftbl0Ffi_flute3SIG0[65536];
static float Ffi_flute3_faustpower2_f(float value) {
	return value * value;
}
class Ffi_flute3 : public dsp {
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
	int iRec17[2];
	float fConst4;
	float fRec23[2];
	float fRec24[2];
	int IOTA0;
	float fRec25[4096];
	float fConst5;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst6;
	float fVec2[2];
	float fConst7;
	float fConst8;
	int iRec29[2];
	float fConst9;
	float fConst10;
	float fRec26[2];
	float fConst11;
	float fRec27[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	int iConst15;
	int iConst16;
	int iRec31[2];
	int iRec32[2];
	FAUSTFLOAT fHslider5;
	float fVec4[4096];
	float fVec5[2];
	float fRec22[3];
	float fRec13[4096];
	float fRec9[2];
	float fRec5[4096];
	float fRec3[2];
	float fRec4[2];
	float fConst17;
	float fRec2[2];
 public:
	Ffi_flute3() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Ffi_flute3SIG0* sig0 = newFfi_flute3SIG0();
		sig0->instanceInitFfi_flute3SIG0(sample_rate);
		sig0->fillFfi_flute3SIG0(65536, ftbl0Ffi_flute3SIG0);
		deleteFfi_flute3SIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.15f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.05f * fConst0);
		float fConst3 = 4.41e+04f / fConst0;
		fConst4 = std::pow(0.7f, fConst3);
		fConst5 = 0.011764706f * fConst0 + 4.0f;
		fConst6 = 6.2831855f / fConst0;
		fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(6283.1855f / fConst0, 1.5676547f)));
		fConst8 = fConst7 + 1.4142135f;
		fConst9 = fConst7 * std::min<float>(3.4028235e+38f, 1.0f / (fConst7 * fConst8 + 1.0f));
		fConst10 = 2.0f * fConst9;
		fConst11 = 2.0f * fConst7;
		float fConst12 = 5.0f / fConst0;
		float fConst13 = 1.0737418e+09f * (fConst12 - std::rint(fConst12));
		float fConst14 = std::floor(fConst13);
		iConst15 = int(16777216.0f * (fConst13 - fConst14));
		iConst16 = int(fConst14);
		fConst17 = std::pow(0.995f, fConst3);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.05f);
		fHslider3 = FAUSTFLOAT(0.8f);
		fHslider4 = FAUSTFLOAT(0.7f);
		fHslider5 = FAUSTFLOAT(0.05f);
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
			iRec17[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec23[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec24[l6] = 0.0f;
		}
		IOTA0 = 0;
		for (int l7 = 0; l7 < 4096; l7 = l7 + 1) {
			fRec25[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec29[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec26[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec27[l11] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec31[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec32[l15] = 0;
		}
		for (int l16 = 0; l16 < 4096; l16 = l16 + 1) {
			fVec4[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fVec5[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 3; l18 = l18 + 1) {
			fRec22[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 4096; l19 = l19 + 1) {
			fRec13[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec9[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 4096; l21 = l21 + 1) {
			fRec5[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec3[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec4[l23] = 0.0f;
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
	virtual Ffi_flute3* clone() {
		return new Ffi_flute3();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider0, "1", "");
		ui_interface->addHorizontalSlider("Mouth", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.2f), FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0006f));
		ui_interface->declare(&fHslider4, "2", "");
		ui_interface->addHorizontalSlider("Breath", &fHslider4, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.3f), FAUSTFLOAT(1.4f), FAUSTFLOAT(0.0011f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Noise", &fHslider2, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0003f));
		ui_interface->declare(&fHslider5, "4", "");
		ui_interface->addHorizontalSlider("Vibrato", &fHslider5, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0005f));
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
		float fSlow3 = 0.4f * (float(fHslider0) + -0.5f);
		float fSlow4 = fSlow3 + 0.27f;
		float fSlow5 = 1.0f - 0.5f * fSlow4;
		float fSlow6 = float(fHslider1);
		float fSlow7 = fConst6 * fSlow6;
		float fSlow8 = std::atan2(fConst4 * std::sin(fSlow7), 1.0f - fConst4 * std::cos(fSlow7));
		float fSlow9 = fConst0 * ((1.0f - 0.21979298f * fSlow8) / fSlow6 + 3.7619047e-05f) + -6.418f;
		int iSlow10 = int(std::min<float>(fConst5, std::max<float>(-4.0f, 0.6287726f * (fSlow4 * fSlow9 / fSlow5) + -1.499995f)));
		int iSlow11 = int(std::min<float>(fConst5, float(std::max<int>(0, iSlow10 + 4)))) + 1;
		float fSlow12 = fConst0 * (1.0f / fSlow6 + 3.7619047e-05f - 0.21979298f * (fSlow8 / fSlow6)) + -6.418f;
		float fSlow13 = 0.6287726f * (fSlow4 * fSlow12 / fSlow5);
		float fSlow14 = std::floor(fSlow13 + -1.499995f);
		float fSlow15 = fSlow13 + (-3.0f - fSlow14);
		float fSlow16 = fSlow13 + (-2.0f - fSlow14);
		float fSlow17 = fSlow13 + (-1.0f - fSlow14);
		float fSlow18 = fSlow13 - fSlow14;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = fSlow19 * fSlow16;
		float fSlow21 = 0.041666668f * fSlow20 * fSlow15;
		int iSlow22 = int(std::min<float>(fConst5, float(std::max<int>(0, iSlow10 + 3)))) + 1;
		float fSlow23 = 0.16666667f * fSlow20;
		int iSlow24 = int(std::min<float>(fConst5, float(std::max<int>(0, iSlow10 + 2)))) + 1;
		float fSlow25 = 0.25f * fSlow19;
		int iSlow26 = int(std::min<float>(fConst5, float(std::max<int>(0, iSlow10 + 1)))) + 1;
		float fSlow27 = 0.16666667f * fSlow18;
		int iSlow28 = int(std::min<float>(fConst5, float(std::max<int>(0, iSlow10)))) + 1;
		float fSlow29 = 0.041666668f * fSlow17;
		float fSlow30 = fSlow13 + (-4.0f - fSlow14);
		float fSlow31 = float(fHslider2);
		float fSlow32 = float(fHslider3);
		float fSlow33 = float(fHslider4) * fSlow32;
		float fSlow34 = float(fHslider5);
		float fSlow35 = 0.73f - fSlow3;
		int iSlow36 = int(std::min<float>(fConst5, std::max<float>(-4.0f, 0.6287726f * (fSlow35 * fSlow9 / fSlow5) + -1.499995f)));
		int iSlow37 = int(std::min<float>(fConst5, float(std::max<int>(0, iSlow36 + 4)))) + 1;
		float fSlow38 = 0.6287726f * (fSlow35 * fSlow12 / fSlow5);
		float fSlow39 = std::floor(fSlow38 + -1.499995f);
		float fSlow40 = fSlow38 + (-3.0f - fSlow39);
		float fSlow41 = fSlow38 + (-2.0f - fSlow39);
		float fSlow42 = fSlow38 + (-1.0f - fSlow39);
		float fSlow43 = fSlow38 - fSlow39;
		float fSlow44 = fSlow43 * fSlow42;
		float fSlow45 = fSlow44 * fSlow41;
		float fSlow46 = 0.041666668f * fSlow45 * fSlow40;
		int iSlow47 = int(std::min<float>(fConst5, float(std::max<int>(0, iSlow36 + 3)))) + 1;
		float fSlow48 = 0.16666667f * fSlow45;
		int iSlow49 = int(std::min<float>(fConst5, float(std::max<int>(0, iSlow36 + 2)))) + 1;
		float fSlow50 = 0.25f * fSlow44;
		int iSlow51 = int(std::min<float>(fConst5, float(std::max<int>(0, iSlow36 + 1)))) + 1;
		float fSlow52 = 0.16666667f * fSlow43;
		int iSlow53 = int(std::min<float>(fConst5, float(std::max<int>(0, iSlow36)))) + 1;
		float fSlow54 = 0.041666668f * fSlow42;
		float fSlow55 = fSlow38 + (-4.0f - fSlow39);
		float fSlow56 = 0.7f * fSlow32;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0])));
			iRec17[0] = 0;
			fRec23[0] = fConst4 * (fRec23[1] + std::min<float>(3.4028235e+38f, -(0.95f * (fRec22[1] - fRec22[2]))));
			float fRec21 = fRec23[0] + 0.95f * fRec22[1] + float(iRec17[1]);
			fRec24[0] = fRec3[1];
			fRec25[IOTA0 & 4095] = 0.95f * fRec24[1];
			fVec2[0] = fSlow30 * (fSlow15 * (fSlow16 * (fSlow29 * fRec25[(IOTA0 - iSlow28) & 4095] - fSlow27 * fRec25[(IOTA0 - iSlow26) & 4095]) + fSlow25 * fRec25[(IOTA0 - iSlow24) & 4095]) - fSlow23 * fRec25[(IOTA0 - iSlow22) & 4095]) + fSlow21 * fRec25[(IOTA0 - iSlow11) & 4095];
			iRec29[0] = 1103515245 * iRec29[1] + 12345;
			float fTemp1 = 4.656613e-10f * float(iRec29[0]);
			float fTemp2 = fTemp1 - (fConst8 * fRec26[1] + fRec27[1]);
			fRec26[0] = fRec26[1] + fConst10 * fTemp2;
			float fTemp3 = fRec26[1] + fConst9 * fTemp2;
			fRec27[0] = fRec27[1] + fConst11 * fTemp3;
			float fRec28 = fRec27[1] + fConst7 * fTemp3;
			int iTemp4 = 1 - iVec0[1];
			int iTemp5 = iConst15 + iRec32[1];
			iRec31[0] = ((iTemp4) ? 0 : (iConst16 + iRec31[1] + (iTemp5 >> 24)) & 1073741823);
			iRec32[0] = ((iTemp4) ? 0 : iTemp5 & 16777215);
			float fTemp6 = fSlow34 * ftbl0Ffi_flute3SIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec31[0] >> 6)), 65535))] + fSlow33 * fTemp0 * (fSlow31 * fRec28 + 1.0f) - 0.5f * fVec2[1];
			float fTemp7 = 0.5f * fRec9[1] + std::max<float>(-1.0f, std::min<float>(1.0f, fTemp6 * (Ffi_flute3_faustpower2_f(fTemp6) + -1.0f)));
			fVec4[IOTA0 & 4095] = fTemp7;
			fVec5[0] = fSlow55 * (fSlow40 * (fSlow41 * (fSlow54 * fVec4[(IOTA0 - iSlow53) & 4095] - fSlow52 * fVec4[(IOTA0 - iSlow51) & 4095]) + fSlow50 * fVec4[(IOTA0 - iSlow49) & 4095]) - fSlow48 * fVec4[(IOTA0 - iSlow47) & 4095]) + fSlow46 * fVec4[(IOTA0 - iSlow37) & 4095];
			fRec22[0] = fVec5[1];
			float fRec18 = fRec21;
			float fRec19 = fRec22[0];
			float fRec20 = fRec22[0];
			fRec13[IOTA0 & 4095] = fRec18;
			float fRec14 = fSlow55 * (fSlow40 * (fSlow41 * (fSlow54 * fRec13[(IOTA0 - iSlow53) & 4095] - fSlow52 * fRec13[(IOTA0 - iSlow51) & 4095]) + fSlow50 * fRec13[(IOTA0 - iSlow49) & 4095]) - fSlow48 * fRec13[(IOTA0 - iSlow47) & 4095]) + fSlow46 * fRec13[(IOTA0 - iSlow37) & 4095];
			float fRec15 = fRec19;
			float fRec16 = fRec20;
			fRec9[0] = fRec14;
			float fRec10 = fRec9[1];
			float fRec11 = fRec15;
			float fRec12 = fRec16;
			fRec5[IOTA0 & 4095] = fRec10;
			float fRec6 = fSlow30 * (fSlow15 * (fSlow16 * (fSlow29 * fRec5[(IOTA0 - iSlow28) & 4095] - fSlow27 * fRec5[(IOTA0 - iSlow26) & 4095]) + fSlow25 * fRec5[(IOTA0 - iSlow24) & 4095]) - fSlow23 * fRec5[(IOTA0 - iSlow22) & 4095]) + fSlow21 * fRec5[(IOTA0 - iSlow11) & 4095];
			float fRec7 = fRec11;
			float fRec8 = fRec12;
			fRec3[0] = fRec6;
			fRec4[0] = fRec8;
			fRec2[0] = fRec4[0] + fConst17 * fRec2[1] - fRec4[1];
			output0[i0] = FAUSTFLOAT(fSlow56 * fRec2[0] * fTemp0);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec17[1] = iRec17[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			IOTA0 = IOTA0 + 1;
			fVec2[1] = fVec2[0];
			iRec29[1] = iRec29[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			iRec31[1] = iRec31[0];
			iRec32[1] = iRec32[0];
			fVec5[1] = fVec5[0];
			fRec22[2] = fRec22[1];
			fRec22[1] = fRec22[0];
			fRec9[1] = fRec9[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFfi_flute3()    { return new Ffi_flute3(); }
