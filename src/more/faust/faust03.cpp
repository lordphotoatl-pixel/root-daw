// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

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

/* link with : "" */
const static float fFfi_marimbaSIG0Wave0[250] = {1.0f,0.776725f,0.625723f,0.855223f,0.760159f,0.698373f,0.768011f,0.641127f,0.244034f,0.707754f,0.634013f,0.247527f,0.660849f,0.450396f,0.567783f,0.106361f,0.716814f,0.66392f,0.291208f,0.310599f,0.801495f,0.635292f,0.307435f,0.874124f,0.497668f,0.487088f,0.459115f,0.733455f,0.541818f,0.441318f,0.31392f,0.40309f,0.685353f,0.60314f,0.400552f,0.453511f,0.634386f,0.291547f,0.131605f,0.368507f,0.839907f,0.60216f,0.288296f,0.57967f,0.0242493f,0.262746f,0.368588f,0.890284f,0.408963f,0.556072f,0.884427f,0.83211f,0.612015f,0.757176f,0.919477f,1.0f,0.827963f,0.89241f,0.0357408f,0.480789f,0.752872f,0.0546301f,0.235937f,0.362938f,0.444472f,0.101751f,0.703418f,0.453136f,0.316629f,0.490394f,0.982508f,0.551622f,0.602009f,0.666957f,0.77683f,0.905662f,0.0987197f,0.402968f,0.829452f,0.307645f,0.64048f,0.983971f,0.584205f,0.650365f,0.334447f,0.58357f,0.540191f,0.672534f,0.245712f,0.687298f,0.883058f,0.79295f,0.600619f,0.572682f,0.122612f,0.388248f,0.290658f,0.380255f,0.290967f,0.567819f,0.0737721f,0.42099f,0.0786578f,0.393995f,0.268983f,0.260614f,0.494086f,0.238026f,0.0987824f,0.277879f,0.440563f,0.0770212f,0.450591f,0.128137f,0.0368275f,0.128699f,0.329605f,0.374512f,0.36359f,0.272594f,0.379052f,0.305241f,0.0741129f,0.345728f,0.29935f,0.221284f,0.0261391f,0.293202f,0.361885f,0.11433f,0.239005f,0.434156f,0.329583f,0.21946f,0.284175f,0.198555f,0.431976f,0.302985f,1.0f,0.146221f,0.140701f,0.264243f,0.185997f,0.426322f,0.30478f,0.34399f,0.19543f,0.386955f,0.1876f,0.172812f,0.0434115f,0.303761f,0.069454f,0.453943f,0.832451f,0.317817f,0.940601f,1.0f,0.180658f,0.737921f,0.832297f,0.402352f,0.126786f,0.594398f,0.485455f,0.32447f,0.365102f,0.777922f,0.588272f,0.401353f,0.610735f,0.158693f,0.0746072f,0.825099f,0.925459f,0.65377f,0.260792f,0.719384f,0.559908f,0.37259f,0.360035f,0.622939f,0.210271f,0.444595f,0.311286f,0.464309f,0.557231f,0.52408f,0.0701056f,0.320749f,0.19446f,0.727609f,0.522062f,0.394004f,0.235035f,0.395646f,0.494796f,0.517318f,0.109752f,0.692849f,0.00632009f,0.0207583f,0.00306107f,0.0637191f,0.081661f,0.03511f,0.127814f,0.202294f,0.0764145f,0.263127f,0.400199f,0.267278f,0.633385f,1.0f,0.739902f,0.413763f,0.41811f,0.612715f,0.672374f,0.339674f,0.21172f,0.459645f,0.1025f,0.32589f,0.148154f,0.265442f,0.0974305f,0.286438f,0.275213f,0.109111f,0.575089f,0.370283f,0.29411f,0.259826f,0.0648719f,0.583418f,0.282663f,0.182004f,0.117421f,0.417727f,0.16965f,0.24853f,0.122819f,0.185486f,0.0433618f,0.373849f,0.252768f,0.195103f,0.0927835f,0.166543f};
class Ffi_marimbaSIG0 {
  private:
	int fFfi_marimbaSIG0Wave0_idx;
  public:
	int getNumInputsFfi_marimbaSIG0() {
		return 0;
	}
	int getNumOutputsFfi_marimbaSIG0() {
		return 1;
	}
	void instanceInitFfi_marimbaSIG0(int sample_rate) {
		fFfi_marimbaSIG0Wave0_idx = 0;
	}
	void fillFfi_marimbaSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			table[i1] = fFfi_marimbaSIG0Wave0[fFfi_marimbaSIG0Wave0_idx];
			fFfi_marimbaSIG0Wave0_idx = (1 + fFfi_marimbaSIG0Wave0_idx) % 250;
		}
	}
};
static Ffi_marimbaSIG0* newFfi_marimbaSIG0() { return (Ffi_marimbaSIG0*)new Ffi_marimbaSIG0(); }
static void deleteFfi_marimbaSIG0(Ffi_marimbaSIG0* dsp) { delete dsp; }
static float Ffi_marimba_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Ffi_marimbaSIG0[250];
class Ffi_marimba : public dsp {
 private:
	int iRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec4[2];
	int IOTA0;
	float fVec0[2048];
	float fConst2;
	FAUSTFLOAT fHslider0;
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst6;
	float fRec2[3];
	float fRec5[2];
	float fConst7;
	float fConst8;
	float fConst9;
	float fConst10;
	float fConst11;
	FAUSTFLOAT fHslider1;
	float fConst13;
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int iRec7[2];
	float fConst14;
	FAUSTFLOAT fHslider2;
	float fConst15;
	float fConst16;
	float fConst17;
	int iRec15[2];
	float fConst18;
	float fConst19;
	float fRec11[2];
	float fConst20;
	float fRec12[2];
	float fRec8[2];
	float fRec9[2];
	FAUSTFLOAT fHslider3;
	float fVec2[2];
	float fConst21;
	float fRec6[2];
	float fRec16[2];
	float fConst22;
	float fConst23;
	float fConst24;
	float fConst25;
	float fConst27;
	float fConst28;
	float fRec17[2];
	float fRec18[2];
	float fConst29;
	float fConst30;
	float fConst31;
	float fConst32;
	float fConst34;
	float fConst35;
	float fRec19[2];
	float fRec20[2];
	float fConst36;
	float fConst37;
	float fConst38;
	float fConst39;
	float fConst41;
	float fConst42;
	float fRec21[2];
	float fRec22[2];
	float fConst43;
	float fConst44;
	float fConst45;
	float fConst46;
	float fConst48;
	float fConst49;
	float fRec23[2];
	float fRec24[2];
	float fConst50;
	float fConst51;
	float fConst52;
	float fConst53;
	float fConst55;
	float fConst56;
	float fRec25[2];
	float fRec26[2];
	float fConst57;
	float fConst58;
	float fConst59;
	float fConst60;
	float fConst62;
	float fConst63;
	float fRec27[2];
	float fRec28[2];
	float fConst64;
	float fConst65;
	float fConst66;
	float fConst67;
	float fConst69;
	float fConst70;
	float fRec29[2];
	float fRec30[2];
	float fConst71;
	float fConst72;
	float fConst73;
	float fConst74;
	float fConst76;
	float fConst77;
	float fRec31[2];
	float fRec32[2];
	float fConst78;
	float fConst79;
	float fConst80;
	float fConst81;
	float fConst83;
	float fConst84;
	float fRec33[2];
	float fRec34[2];
	float fConst85;
	float fConst86;
	float fConst87;
	float fConst88;
	float fConst90;
	float fConst91;
	float fRec35[2];
	float fRec36[2];
	float fConst92;
	float fConst93;
	float fConst94;
	float fConst95;
	float fConst97;
	float fConst98;
	float fRec37[2];
	float fRec38[2];
	float fConst99;
	float fConst100;
	float fConst101;
	float fConst102;
	float fConst104;
	float fConst105;
	float fRec39[2];
	float fRec40[2];
	float fConst106;
	float fConst107;
	float fConst108;
	float fConst109;
	float fConst111;
	float fConst112;
	float fRec41[2];
	float fRec42[2];
	float fConst113;
	float fConst114;
	float fConst115;
	float fConst116;
	float fConst118;
	float fConst119;
	float fRec43[2];
	float fRec44[2];
	float fConst120;
	float fConst121;
	float fConst122;
	float fConst123;
	float fConst125;
	float fConst126;
	float fRec45[2];
	float fRec46[2];
	float fConst127;
	float fConst128;
	float fConst129;
	float fConst130;
	float fConst132;
	float fConst133;
	float fRec47[2];
	float fRec48[2];
	float fConst134;
	float fConst135;
	float fConst136;
	float fConst137;
	float fConst139;
	float fConst140;
	float fRec49[2];
	float fRec50[2];
	float fConst141;
	float fConst142;
	float fConst143;
	float fConst144;
	float fConst146;
	float fConst147;
	float fRec51[2];
	float fRec52[2];
	float fConst148;
	float fConst149;
	float fConst150;
	float fConst151;
	float fConst153;
	float fConst154;
	float fRec53[2];
	float fRec54[2];
	float fConst155;
	float fConst156;
	float fConst157;
	float fConst158;
	float fConst160;
	float fConst161;
	float fRec55[2];
	float fRec56[2];
	float fConst162;
	float fConst163;
	float fConst164;
	float fConst165;
	float fConst167;
	float fConst168;
	float fRec57[2];
	float fRec58[2];
	float fConst169;
	float fConst170;
	float fConst171;
	float fConst172;
	float fConst174;
	float fConst175;
	float fRec59[2];
	float fRec60[2];
	float fConst176;
	float fConst177;
	float fConst178;
	float fConst179;
	float fConst181;
	float fConst182;
	float fRec61[2];
	float fRec62[2];
	float fConst183;
	float fConst184;
	float fConst185;
	float fConst186;
	float fConst188;
	float fConst189;
	float fRec63[2];
	float fRec64[2];
	float fConst190;
	float fConst191;
	float fConst192;
	float fConst193;
	float fConst195;
	float fConst196;
	float fRec65[2];
	float fRec66[2];
	float fConst197;
	float fConst198;
	float fConst199;
	float fConst200;
	float fConst202;
	float fConst203;
	float fRec67[2];
	float fRec68[2];
	float fConst204;
	float fConst205;
	float fConst206;
	float fConst207;
	float fConst209;
	float fConst210;
	float fRec69[2];
	float fRec70[2];
	float fConst211;
	float fConst212;
	float fConst213;
	float fConst214;
	float fConst216;
	float fConst217;
	float fRec71[2];
	float fRec72[2];
	float fConst218;
	float fConst219;
	float fConst220;
	float fConst221;
	float fConst223;
	float fConst224;
	float fRec73[2];
	float fRec74[2];
	float fConst225;
	float fConst226;
	float fConst227;
	float fConst228;
	float fConst230;
	float fConst231;
	float fRec75[2];
	float fRec76[2];
	float fConst232;
	float fConst233;
	float fConst234;
	float fConst235;
	float fConst237;
	float fConst238;
	float fRec77[2];
	float fRec78[2];
	float fConst239;
	float fConst240;
	float fConst241;
	float fConst242;
	float fConst244;
	float fConst245;
	float fRec79[2];
	float fRec80[2];
	float fConst246;
	float fConst247;
	float fConst248;
	float fConst249;
	float fConst251;
	float fConst252;
	float fRec81[2];
	float fRec82[2];
	float fConst253;
	float fConst254;
	float fConst255;
	float fConst256;
	float fConst258;
	float fConst259;
	float fRec83[2];
	float fRec84[2];
	float fConst260;
	float fConst261;
	float fConst262;
	float fConst263;
	float fConst265;
	float fConst266;
	float fRec85[2];
	float fRec86[2];
	float fConst267;
	float fConst268;
	float fConst269;
	float fConst270;
	float fConst272;
	float fConst273;
	float fRec87[2];
	float fRec88[2];
	float fConst274;
	float fConst275;
	float fConst276;
	float fConst277;
	float fConst279;
	float fConst280;
	float fRec89[2];
	float fRec90[2];
	float fConst281;
	float fConst282;
	float fConst283;
	float fConst284;
	float fConst286;
	float fConst287;
	float fRec91[2];
	float fRec92[2];
	float fConst288;
	float fConst289;
	float fConst290;
	float fConst291;
	float fConst293;
	float fConst294;
	float fRec93[2];
	float fRec94[2];
	float fConst295;
	float fConst296;
	float fConst297;
	float fConst298;
	float fConst300;
	float fConst301;
	float fRec95[2];
	float fRec96[2];
	float fConst302;
	float fConst303;
	float fConst304;
	float fConst305;
	float fConst307;
	float fConst308;
	float fRec97[2];
	float fRec98[2];
	float fConst309;
	float fConst310;
	float fConst311;
	float fConst312;
	float fConst314;
	float fConst315;
	float fRec99[2];
	float fRec100[2];
	float fConst316;
	float fConst317;
	float fConst318;
	float fConst319;
	float fConst321;
	float fConst322;
	float fRec101[2];
	float fRec102[2];
	float fConst323;
	float fConst324;
	float fConst325;
	float fConst326;
	float fConst328;
	float fConst329;
	float fRec103[2];
	float fRec104[2];
	float fConst330;
	float fConst331;
	float fConst332;
	float fConst333;
	float fConst335;
	float fConst336;
	float fRec105[2];
	float fRec106[2];
	float fConst337;
	float fConst338;
	float fConst339;
	float fConst340;
	float fConst342;
	float fConst343;
	float fRec107[2];
	float fRec108[2];
	float fConst344;
	float fConst345;
	float fConst346;
	float fConst347;
	float fConst349;
	float fConst350;
	float fRec109[2];
	float fRec110[2];
	float fConst351;
	float fConst352;
	float fConst353;
	float fConst354;
	float fConst356;
	float fConst357;
	float fRec111[2];
	float fRec112[2];
	float fConst358;
	float fConst359;
	float fConst360;
	float fConst362;
	float fConst363;
	float fRec113[2];
	float fVec3[2];
	float fRec114[2];
	float fVec4[2048];
	float fRec3[3];
 public:
	Ffi_marimba() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Ffi_marimbaSIG0* sig0 = newFfi_marimbaSIG0();
		sig0->instanceInitFfi_marimbaSIG0(sample_rate);
		sig0->fillFfi_marimbaSIG0(250, ftbl0Ffi_marimbaSIG0);
		deleteFfi_marimbaSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = std::pow(0.95f, 4.41e+04f / fConst0);
		fConst2 = 0.00882353f * fConst0 + 4.0f;
		fConst3 = 6.2831855f / fConst0;
		fConst4 = 0.9801f * Ffi_marimba_faustpower2_f(1.0f - fConst1);
		fConst5 = 1.0f / fConst0;
		fConst6 = 0.5f * fConst0;
		fConst7 = 614.1971f / fConst0;
		fConst8 = tanhf(5.4078685e+14f / fConst0);
		fConst9 = Ffi_marimba_faustpower2_f(fConst8);
		fConst10 = 1.0f - fConst9;
		fConst11 = fConst6 + -1.0f;
		float fConst12 = Ffi_marimba_faustpower2_f(fConst8 + 1.0f);
		fConst13 = 11025.0f * (fConst12 / fConst0);
		fConst14 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
		fConst15 = 3.1415927f / fConst0;
		fConst16 = std::tan(std::max<float>(0.0f, std::min<float>(31.415926f / fConst0, 1.5676547f)));
		fConst17 = fConst16 + 1.4142135f;
		fConst18 = fConst16 * std::min<float>(3.4028235e+38f, 1.0f / (fConst16 * fConst17 + 1.0f));
		fConst19 = 2.0f * fConst18;
		fConst20 = 2.0f * fConst16;
		fConst21 = 4.0f / fConst12;
		fConst22 = 603.7827f / fConst0;
		fConst23 = tanhf(1.3190577e+10f / fConst0);
		fConst24 = Ffi_marimba_faustpower2_f(fConst23);
		fConst25 = 1.0f - fConst24;
		float fConst26 = Ffi_marimba_faustpower2_f(fConst23 + 1.0f);
		fConst27 = 11025.0f * (fConst26 / fConst0);
		fConst28 = 4.0f / fConst26;
		fConst29 = 598.0618f / fConst0;
		fConst30 = tanhf(1.8347802e+09f / fConst0);
		fConst31 = Ffi_marimba_faustpower2_f(fConst30);
		fConst32 = 1.0f - fConst31;
		float fConst33 = Ffi_marimba_faustpower2_f(fConst30 + 1.0f);
		fConst34 = 11025.0f * (fConst33 / fConst0);
		fConst35 = 4.0f / fConst33;
		fConst36 = 582.445f / fConst0;
		fConst37 = tanhf(7.610025e+07f / fConst0);
		fConst38 = Ffi_marimba_faustpower2_f(fConst37);
		fConst39 = 1.0f - fConst38;
		float fConst40 = Ffi_marimba_faustpower2_f(fConst37 + 1.0f);
		fConst41 = 11025.0f * (fConst40 / fConst0);
		fConst42 = 4.0f / fConst40;
		fConst43 = 570.1425f / fConst0;
		fConst44 = tanhf(15714331.0f / fConst0);
		fConst45 = Ffi_marimba_faustpower2_f(fConst44);
		fConst46 = 1.0f - fConst45;
		float fConst47 = Ffi_marimba_faustpower2_f(fConst44 + 1.0f);
		fConst48 = 11025.0f * (fConst47 / fConst0);
		fConst49 = 4.0f / fConst47;
		fConst50 = 562.14716f / fConst0;
		fConst51 = tanhf(6991109.5f / fConst0);
		fConst52 = Ffi_marimba_faustpower2_f(fConst51);
		fConst53 = 1.0f - fConst52;
		float fConst54 = Ffi_marimba_faustpower2_f(fConst51 + 1.0f);
		fConst55 = 11025.0f * (fConst54 / fConst0);
		fConst56 = 4.0f / fConst54;
		fConst57 = 548.09485f / fConst0;
		fConst58 = tanhf(2176735.0f / fConst0);
		fConst59 = Ffi_marimba_faustpower2_f(fConst58);
		fConst60 = 1.0f - fConst59;
		float fConst61 = Ffi_marimba_faustpower2_f(fConst58 + 1.0f);
		fConst62 = 11025.0f * (fConst61 / fConst0);
		fConst63 = 4.0f / fConst61;
		fConst64 = 539.9235f / fConst0;
		fConst65 = tanhf(1229488.4f / fConst0);
		fConst66 = Ffi_marimba_faustpower2_f(fConst65);
		fConst67 = 1.0f - fConst66;
		float fConst68 = Ffi_marimba_faustpower2_f(fConst65 + 1.0f);
		fConst69 = 11025.0f * (fConst68 / fConst0);
		fConst70 = 4.0f / fConst68;
		fConst71 = 528.11743f / fConst0;
		fConst72 = tanhf(595611.0f / fConst0);
		fConst73 = Ffi_marimba_faustpower2_f(fConst72);
		fConst74 = 1.0f - fConst73;
		float fConst75 = Ffi_marimba_faustpower2_f(fConst72 + 1.0f);
		fConst76 = 11025.0f * (fConst75 / fConst0);
		fConst77 = 4.0f / fConst75;
		fConst78 = 496.94656f / fConst0;
		fConst79 = tanhf(129789.27f / fConst0);
		fConst80 = Ffi_marimba_faustpower2_f(fConst79);
		fConst81 = 1.0f - fConst80;
		float fConst82 = Ffi_marimba_faustpower2_f(fConst79 + 1.0f);
		fConst83 = 11025.0f * (fConst82 / fConst0);
		fConst84 = 4.0f / fConst82;
		fConst85 = 488.8224f / fConst0;
		fConst86 = tanhf(93205.28f / fConst0);
		fConst87 = Ffi_marimba_faustpower2_f(fConst86);
		fConst88 = 1.0f - fConst87;
		float fConst89 = Ffi_marimba_faustpower2_f(fConst86 + 1.0f);
		fConst90 = 11025.0f * (fConst89 / fConst0);
		fConst91 = 4.0f / fConst89;
		fConst92 = 481.18518f / fConst0;
		fConst93 = tanhf(69570.96f / fConst0);
		fConst94 = Ffi_marimba_faustpower2_f(fConst93);
		fConst95 = 1.0f - fConst94;
		float fConst96 = Ffi_marimba_faustpower2_f(fConst93 + 1.0f);
		fConst97 = 11025.0f * (fConst96 / fConst0);
		fConst98 = 4.0f / fConst96;
		fConst99 = 477.62576f / fConst0;
		fConst100 = tanhf(61048.945f / fConst0);
		fConst101 = Ffi_marimba_faustpower2_f(fConst100);
		fConst102 = 1.0f - fConst101;
		float fConst103 = Ffi_marimba_faustpower2_f(fConst100 + 1.0f);
		fConst104 = 11025.0f * (fConst103 / fConst0);
		fConst105 = 4.0f / fConst103;
		fConst106 = 469.47333f / fConst0;
		fConst107 = tanhf(45817.375f / fConst0);
		fConst108 = Ffi_marimba_faustpower2_f(fConst107);
		fConst109 = 1.0f - fConst108;
		float fConst110 = Ffi_marimba_faustpower2_f(fConst107 + 1.0f);
		fConst111 = 11025.0f * (fConst110 / fConst0);
		fConst112 = 4.0f / fConst110;
		fConst113 = 454.11407f / fConst0;
		fConst114 = tanhf(27798.389f / fConst0);
		fConst115 = Ffi_marimba_faustpower2_f(fConst114);
		fConst116 = 1.0f - fConst115;
		float fConst117 = Ffi_marimba_faustpower2_f(fConst114 + 1.0f);
		fConst118 = 11025.0f * (fConst117 / fConst0);
		fConst119 = 4.0f / fConst117;
		fConst120 = 419.33035f / fConst0;
		fConst121 = tanhf(10482.216f / fConst0);
		fConst122 = Ffi_marimba_faustpower2_f(fConst121);
		fConst123 = 1.0f - fConst122;
		float fConst124 = Ffi_marimba_faustpower2_f(fConst121 + 1.0f);
		fConst125 = 11025.0f * (fConst124 / fConst0);
		fConst126 = 4.0f / fConst124;
		fConst127 = 415.5039f / fConst0;
		fConst128 = tanhf(9517.609f / fConst0);
		fConst129 = Ffi_marimba_faustpower2_f(fConst128);
		fConst130 = 1.0f - fConst129;
		float fConst131 = Ffi_marimba_faustpower2_f(fConst128 + 1.0f);
		fConst132 = 11025.0f * (fConst131 / fConst0);
		fConst133 = 4.0f / fConst131;
		fConst134 = 408.3505f / fConst0;
		fConst135 = tanhf(7984.68f / fConst0);
		fConst136 = Ffi_marimba_faustpower2_f(fConst135);
		fConst137 = 1.0f - fConst136;
		float fConst138 = Ffi_marimba_faustpower2_f(fConst135 + 1.0f);
		fConst139 = 11025.0f * (fConst138 / fConst0);
		fConst140 = 4.0f / fConst138;
		fConst141 = 399.12363f / fConst0;
		fConst142 = tanhf(6422.1055f / fConst0);
		fConst143 = Ffi_marimba_faustpower2_f(fConst142);
		fConst144 = 1.0f - fConst143;
		float fConst145 = Ffi_marimba_faustpower2_f(fConst142 + 1.0f);
		fConst146 = 11025.0f * (fConst145 / fConst0);
		fConst147 = 4.0f / fConst145;
		fConst148 = 374.96793f / fConst0;
		fConst149 = tanhf(3784.1924f / fConst0);
		fConst150 = Ffi_marimba_faustpower2_f(fConst149);
		fConst151 = 1.0f - fConst150;
		float fConst152 = Ffi_marimba_faustpower2_f(fConst149 + 1.0f);
		fConst153 = 11025.0f * (fConst152 / fConst0);
		fConst154 = 4.0f / fConst152;
		fConst155 = 357.59494f / fConst0;
		fConst156 = tanhf(2670.5825f / fConst0);
		fConst157 = Ffi_marimba_faustpower2_f(fConst156);
		fConst158 = 1.0f - fConst157;
		float fConst159 = Ffi_marimba_faustpower2_f(fConst156 + 1.0f);
		fConst160 = 11025.0f * (fConst159 / fConst0);
		fConst161 = 4.0f / fConst159;
		fConst162 = 352.07513f / fConst0;
		fConst163 = tanhf(2402.3777f / fConst0);
		fConst164 = Ffi_marimba_faustpower2_f(fConst163);
		fConst165 = 1.0f - fConst164;
		float fConst166 = Ffi_marimba_faustpower2_f(fConst163 + 1.0f);
		fConst167 = 11025.0f * (fConst166 / fConst0);
		fConst168 = 4.0f / fConst166;
		fConst169 = 347.52298f / fConst0;
		fConst170 = tanhf(2205.224f / fConst0);
		fConst171 = Ffi_marimba_faustpower2_f(fConst170);
		fConst172 = 1.0f - fConst171;
		float fConst173 = Ffi_marimba_faustpower2_f(fConst170 + 1.0f);
		fConst174 = 11025.0f * (fConst173 / fConst0);
		fConst175 = 4.0f / fConst173;
		fConst176 = 306.24466f / fConst0;
		fConst177 = tanhf(1077.6412f / fConst0);
		fConst178 = Ffi_marimba_faustpower2_f(fConst177);
		fConst179 = 1.0f - fConst178;
		float fConst180 = Ffi_marimba_faustpower2_f(fConst177 + 1.0f);
		fConst181 = 11025.0f * (fConst180 / fConst0);
		fConst182 = 4.0f / fConst180;
		fConst183 = 299.0526f / fConst0;
		fConst184 = tanhf(960.6614f / fConst0);
		fConst185 = Ffi_marimba_faustpower2_f(fConst184);
		fConst186 = 1.0f - fConst185;
		float fConst187 = Ffi_marimba_faustpower2_f(fConst184 + 1.0f);
		fConst188 = 11025.0f * (fConst187 / fConst0);
		fConst189 = 4.0f / fConst187;
		fConst190 = 292.0616f / fConst0;
		fConst191 = tanhf(861.2646f / fConst0);
		fConst192 = Ffi_marimba_faustpower2_f(fConst191);
		fConst193 = 1.0f - fConst192;
		float fConst194 = Ffi_marimba_faustpower2_f(fConst191 + 1.0f);
		fConst195 = 11025.0f * (fConst194 / fConst0);
		fConst196 = 4.0f / fConst194;
		fConst197 = 282.67422f / fConst0;
		fConst198 = tanhf(746.50134f / fConst0);
		fConst199 = Ffi_marimba_faustpower2_f(fConst198);
		fConst200 = 1.0f - fConst199;
		float fConst201 = Ffi_marimba_faustpower2_f(fConst198 + 1.0f);
		fConst202 = 11025.0f * (fConst201 / fConst0);
		fConst203 = 4.0f / fConst201;
		fConst204 = 253.9585f / fConst0;
		fConst205 = tanhf(493.60773f / fConst0);
		fConst206 = Ffi_marimba_faustpower2_f(fConst205);
		fConst207 = 1.0f - fConst206;
		float fConst208 = Ffi_marimba_faustpower2_f(fConst205 + 1.0f);
		fConst209 = 11025.0f * (fConst208 / fConst0);
		fConst210 = 4.0f / fConst208;
		fConst211 = 247.21822f / fConst0;
		fConst212 = tanhf(450.07376f / fConst0);
		fConst213 = Ffi_marimba_faustpower2_f(fConst212);
		fConst214 = 1.0f - fConst213;
		float fConst215 = Ffi_marimba_faustpower2_f(fConst212 + 1.0f);
		fConst216 = 11025.0f * (fConst215 / fConst0);
		fConst217 = 4.0f / fConst215;
		fConst218 = 234.14322f / fConst0;
		fConst219 = tanhf(378.0506f / fConst0);
		fConst220 = Ffi_marimba_faustpower2_f(fConst219);
		fConst221 = 1.0f - fConst220;
		float fConst222 = Ffi_marimba_faustpower2_f(fConst219 + 1.0f);
		fConst223 = 11025.0f * (fConst222 / fConst0);
		fConst224 = 4.0f / fConst222;
		fConst225 = 210.35696f / fConst0;
		fConst226 = tanhf(279.38458f / fConst0);
		fConst227 = Ffi_marimba_faustpower2_f(fConst226);
		fConst228 = 1.0f - fConst227;
		float fConst229 = Ffi_marimba_faustpower2_f(fConst226 + 1.0f);
		fConst230 = 11025.0f * (fConst229 / fConst0);
		fConst231 = 4.0f / fConst229;
		fConst232 = 205.34329f / fConst0;
		fConst233 = tanhf(262.72568f / fConst0);
		fConst234 = Ffi_marimba_faustpower2_f(fConst233);
		fConst235 = 1.0f - fConst234;
		float fConst236 = Ffi_marimba_faustpower2_f(fConst233 + 1.0f);
		fConst237 = 11025.0f * (fConst236 / fConst0);
		fConst238 = 4.0f / fConst236;
		fConst239 = 199.64381f / fConst0;
		fConst240 = tanhf(245.21318f / fConst0);
		fConst241 = Ffi_marimba_faustpower2_f(fConst240);
		fConst242 = 1.0f - fConst241;
		float fConst243 = Ffi_marimba_faustpower2_f(fConst240 + 1.0f);
		fConst244 = 11025.0f * (fConst243 / fConst0);
		fConst245 = 4.0f / fConst243;
		fConst246 = 183.11087f / fConst0;
		fConst247 = tanhf(201.79384f / fConst0);
		fConst248 = Ffi_marimba_faustpower2_f(fConst247);
		fConst249 = 1.0f - fConst248;
		float fConst250 = Ffi_marimba_faustpower2_f(fConst247 + 1.0f);
		fConst251 = 11025.0f * (fConst250 / fConst0);
		fConst252 = 4.0f / fConst250;
		fConst253 = 164.7137f / fConst0;
		fConst254 = tanhf(163.85168f / fConst0);
		fConst255 = Ffi_marimba_faustpower2_f(fConst254);
		fConst256 = 1.0f - fConst255;
		float fConst257 = Ffi_marimba_faustpower2_f(fConst254 + 1.0f);
		fConst258 = 11025.0f * (fConst257 / fConst0);
		fConst259 = 4.0f / fConst257;
		fConst260 = 160.28091f / fConst0;
		fConst261 = tanhf(156.02972f / fConst0);
		fConst262 = Ffi_marimba_faustpower2_f(fConst261);
		fConst263 = 1.0f - fConst262;
		float fConst264 = Ffi_marimba_faustpower2_f(fConst261 + 1.0f);
		fConst265 = 11025.0f * (fConst264 / fConst0);
		fConst266 = 4.0f / fConst264;
		fConst267 = 149.67772f / fConst0;
		fConst268 = tanhf(139.06583f / fConst0);
		fConst269 = Ffi_marimba_faustpower2_f(fConst268);
		fConst270 = 1.0f - fConst269;
		float fConst271 = Ffi_marimba_faustpower2_f(fConst268 + 1.0f);
		fConst272 = 11025.0f * (fConst271 / fConst0);
		fConst273 = 4.0f / fConst271;
		fConst274 = 125.862885f / fConst0;
		fConst275 = tanhf(108.38648f / fConst0);
		fConst276 = Ffi_marimba_faustpower2_f(fConst275);
		fConst277 = 1.0f - fConst276;
		float fConst278 = Ffi_marimba_faustpower2_f(fConst275 + 1.0f);
		fConst279 = 11025.0f * (fConst278 / fConst0);
		fConst280 = 4.0f / fConst278;
		fConst281 = 118.97305f / fConst0;
		fConst282 = tanhf(101.07401f / fConst0);
		fConst283 = Ffi_marimba_faustpower2_f(fConst282);
		fConst284 = 1.0f - fConst283;
		float fConst285 = Ffi_marimba_faustpower2_f(fConst282 + 1.0f);
		fConst286 = 11025.0f * (fConst285 / fConst0);
		fConst287 = 4.0f / fConst285;
		fConst288 = 116.467636f / fConst0;
		fConst289 = tanhf(98.562675f / fConst0);
		fConst290 = Ffi_marimba_faustpower2_f(fConst289);
		fConst291 = 1.0f - fConst290;
		float fConst292 = Ffi_marimba_faustpower2_f(fConst289 + 1.0f);
		fConst293 = 11025.0f * (fConst292 / fConst0);
		fConst294 = 4.0f / fConst292;
		fConst295 = 91.08859f / fConst0;
		fConst296 = tanhf(76.91636f / fConst0);
		fConst297 = Ffi_marimba_faustpower2_f(fConst296);
		fConst298 = 1.0f - fConst297;
		float fConst299 = Ffi_marimba_faustpower2_f(fConst296 + 1.0f);
		fConst300 = 11025.0f * (fConst299 / fConst0);
		fConst301 = 4.0f / fConst299;
		fConst302 = 82.239044f / fConst0;
		fConst303 = tanhf(70.743744f / fConst0);
		fConst304 = Ffi_marimba_faustpower2_f(fConst303);
		fConst305 = 1.0f - fConst304;
		float fConst306 = Ffi_marimba_faustpower2_f(fConst303 + 1.0f);
		fConst307 = 11025.0f * (fConst306 / fConst0);
		fConst308 = 4.0f / fConst306;
		fConst309 = 66.00549f / fConst0;
		fConst310 = tanhf(60.895264f / fConst0);
		fConst311 = Ffi_marimba_faustpower2_f(fConst310);
		fConst312 = 1.0f - fConst311;
		float fConst313 = Ffi_marimba_faustpower2_f(fConst310 + 1.0f);
		fConst314 = 11025.0f * (fConst313 / fConst0);
		fConst315 = 4.0f / fConst313;
		fConst316 = 57.75504f / fConst0;
		fConst317 = tanhf(56.52343f / fConst0);
		fConst318 = Ffi_marimba_faustpower2_f(fConst317);
		fConst319 = 1.0f - fConst318;
		float fConst320 = Ffi_marimba_faustpower2_f(fConst317 + 1.0f);
		fConst321 = 11025.0f * (fConst320 / fConst0);
		fConst322 = 4.0f / fConst320;
		fConst323 = 44.34955f / fConst0;
		fConst324 = tanhf(50.195442f / fConst0);
		fConst325 = Ffi_marimba_faustpower2_f(fConst324);
		fConst326 = 1.0f - fConst325;
		float fConst327 = Ffi_marimba_faustpower2_f(fConst324 + 1.0f);
		fConst328 = 11025.0f * (fConst327 / fConst0);
		fConst329 = 4.0f / fConst327;
		fConst330 = 29.681076f / fConst0;
		fConst331 = tanhf(44.219154f / fConst0);
		fConst332 = Ffi_marimba_faustpower2_f(fConst331);
		fConst333 = 1.0f - fConst332;
		float fConst334 = Ffi_marimba_faustpower2_f(fConst331 + 1.0f);
		fConst335 = 11025.0f * (fConst334 / fConst0);
		fConst336 = 4.0f / fConst334;
		fConst337 = 25.33107f / fConst0;
		fConst338 = tanhf(42.61365f / fConst0);
		fConst339 = Ffi_marimba_faustpower2_f(fConst338);
		fConst340 = 1.0f - fConst339;
		float fConst341 = Ffi_marimba_faustpower2_f(fConst338 + 1.0f);
		fConst342 = 11025.0f * (fConst341 / fConst0);
		fConst343 = 4.0f / fConst341;
		fConst344 = 12.047034f / fConst0;
		fConst345 = tanhf(38.12609f / fConst0);
		fConst346 = Ffi_marimba_faustpower2_f(fConst345);
		fConst347 = 1.0f - fConst346;
		float fConst348 = Ffi_marimba_faustpower2_f(fConst345 + 1.0f);
		fConst349 = 11025.0f * (fConst348 / fConst0);
		fConst350 = 4.0f / fConst348;
		fConst351 = 10.409856f / fConst0;
		fConst352 = tanhf(37.613186f / fConst0);
		fConst353 = Ffi_marimba_faustpower2_f(fConst352);
		fConst354 = 1.0f - fConst353;
		float fConst355 = Ffi_marimba_faustpower2_f(fConst352 + 1.0f);
		fConst356 = 11025.0f * (fConst355 / fConst0);
		fConst357 = 4.0f / fConst355;
		fConst358 = tanhf(35.433723f / fConst0);
		fConst359 = Ffi_marimba_faustpower2_f(fConst358);
		fConst360 = 1.0f - fConst359;
		float fConst361 = Ffi_marimba_faustpower2_f(fConst358 + 1.0f);
		fConst362 = 11025.0f * (fConst361 / fConst0);
		fConst363 = 4.0f / fConst361;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(2.0f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(5e+03f);
		fHslider3 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iRec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec4[l1] = 0.0f;
		}
		IOTA0 = 0;
		for (int l2 = 0; l2 < 2048; l2 = l2 + 1) {
			fVec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 3; l3 = l3 + 1) {
			fRec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec5[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fVec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec7[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec15[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec11[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec12[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec8[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec9[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec2[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec16[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec17[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec18[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec19[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec20[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec21[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec22[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec23[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec24[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec25[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec26[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec27[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec28[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec29[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec30[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec31[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec32[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec33[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec34[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec35[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec36[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec37[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec38[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec39[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec40[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec41[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec42[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec43[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec44[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec45[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec46[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec47[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec48[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec49[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			fRec50[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			fRec51[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			fRec52[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			fRec53[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			fRec54[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			fRec55[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			fRec56[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			fRec57[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			fRec58[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			fRec59[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			fRec60[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			fRec61[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			fRec62[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			fRec63[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec64[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec65[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec66[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec67[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec68[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec69[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = l68 + 1) {
			fRec70[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = l69 + 1) {
			fRec71[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = l70 + 1) {
			fRec72[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = l71 + 1) {
			fRec73[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = l72 + 1) {
			fRec74[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = l73 + 1) {
			fRec75[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = l74 + 1) {
			fRec76[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = l75 + 1) {
			fRec77[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = l76 + 1) {
			fRec78[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = l77 + 1) {
			fRec79[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = l78 + 1) {
			fRec80[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = l79 + 1) {
			fRec81[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = l80 + 1) {
			fRec82[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = l81 + 1) {
			fRec83[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = l82 + 1) {
			fRec84[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = l83 + 1) {
			fRec85[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = l84 + 1) {
			fRec86[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = l85 + 1) {
			fRec87[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = l86 + 1) {
			fRec88[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = l87 + 1) {
			fRec89[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = l88 + 1) {
			fRec90[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = l89 + 1) {
			fRec91[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = l90 + 1) {
			fRec92[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = l91 + 1) {
			fRec93[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = l92 + 1) {
			fRec94[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = l93 + 1) {
			fRec95[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = l94 + 1) {
			fRec96[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = l95 + 1) {
			fRec97[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = l96 + 1) {
			fRec98[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = l97 + 1) {
			fRec99[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = l98 + 1) {
			fRec100[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 2; l99 = l99 + 1) {
			fRec101[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = l100 + 1) {
			fRec102[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = l101 + 1) {
			fRec103[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = l102 + 1) {
			fRec104[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 2; l103 = l103 + 1) {
			fRec105[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 2; l104 = l104 + 1) {
			fRec106[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = l105 + 1) {
			fRec107[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = l106 + 1) {
			fRec108[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = l107 + 1) {
			fRec109[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = l108 + 1) {
			fRec110[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 2; l109 = l109 + 1) {
			fRec111[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 2; l110 = l110 + 1) {
			fRec112[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = l111 + 1) {
			fRec113[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = l112 + 1) {
			fVec3[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = l113 + 1) {
			fRec114[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 2048; l114 = l114 + 1) {
			fVec4[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 3; l115 = l115 + 1) {
			fRec3[l115] = 0.0f;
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
	virtual Ffi_marimba* clone() {
		return new Ffi_marimba();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Strike at", &fHslider1, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Mallet", &fHslider2, FAUSTFLOAT(5e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(11.5f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst3 * fSlow0;
		float fSlow2 = std::cos(fSlow1);
		float fSlow3 = fConst1 * (fConst1 - 2.0f * fSlow2) + 1.0f;
		float fSlow4 = std::sin(fSlow1);
		float fSlow5 = fConst6 * (fConst5 * (0.31830987f * (fConst0 * (std::atan2(fConst1 * fSlow4, 1.0f - fConst1 * fSlow2) / fSlow0) + fConst1 * (fSlow4 * (1.0f - fConst4 / fSlow3) / fSlow3)) + 2.0f) - 1.0f / fSlow0);
		float fSlow6 = -1.499995f - fSlow5;
		int iSlow7 = int(std::min<float>(fConst2, std::max<float>(-4.0f, fSlow6)));
		int iSlow8 = int(std::min<float>(fConst2, float(std::max<int>(0, iSlow7 + 4))));
		float fSlow9 = fSlow5 + std::floor(fSlow6);
		float fSlow10 = -3.0f - fSlow9;
		float fSlow11 = -2.0f - fSlow9;
		float fSlow12 = -1.0f - fSlow9;
		float fSlow13 = fSlow9 * fSlow12;
		float fSlow14 = fSlow13 * fSlow11;
		float fSlow15 = 0.041666668f * fSlow14 * fSlow10;
		int iSlow16 = int(std::min<float>(fConst2, float(std::max<int>(0, iSlow7 + 3))));
		float fSlow17 = 0.16666667f * fSlow14;
		int iSlow18 = int(std::min<float>(fConst2, float(std::max<int>(0, iSlow7 + 2))));
		float fSlow19 = 0.25f * fSlow13;
		int iSlow20 = int(std::min<float>(fConst2, float(std::max<int>(0, iSlow7 + 1))));
		float fSlow21 = 0.16666667f * fSlow9;
		int iSlow22 = int(std::min<float>(fConst2, float(std::max<int>(0, iSlow7))));
		float fSlow23 = 0.041666668f * fSlow12;
		float fSlow24 = -4.0f - fSlow9;
		float fSlow25 = fConst9 + fConst10 * Ffi_marimba_faustpower2_f(std::sin(fConst7 * fSlow0));
		float fSlow26 = std::min<float>(fConst8 / fSlow25, 3.4028235e+38f) + 1.0f;
		int iSlow27 = 50 * int(float(fHslider1));
		float fSlow28 = std::min<float>(fConst13 / fSlow25 * (((195.505f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 49] : 0.0f), 3.4028235e+38f);
		float fSlow29 = float(fButton0);
		float fSlow30 = std::tan(std::max<float>(0.0f, std::min<float>(fConst15 * float(fHslider2), 1.5676547f)));
		float fSlow31 = fSlow30 + 1.4142135f;
		float fSlow32 = fSlow30 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow30 * fSlow31 + 1.0f));
		float fSlow33 = 2.0f * fSlow32;
		float fSlow34 = 2.0f * fSlow30;
		float fSlow35 = float(fHslider3);
		float fSlow36 = std::min<float>(fConst21 * fSlow25, 3.4028235e+38f);
		float fSlow37 = fConst24 + fConst25 * Ffi_marimba_faustpower2_f(std::sin(fConst22 * fSlow0));
		float fSlow38 = std::min<float>(fConst23 / fSlow37, 3.4028235e+38f) + 1.0f;
		float fSlow39 = std::min<float>(fConst27 / fSlow37 * (((192.19f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 48] : 0.0f), 3.4028235e+38f);
		float fSlow40 = std::min<float>(fConst28 * fSlow37, 3.4028235e+38f);
		float fSlow41 = fConst31 + fConst32 * Ffi_marimba_faustpower2_f(std::sin(fConst29 * fSlow0));
		float fSlow42 = std::min<float>(fConst30 / fSlow41, 3.4028235e+38f) + 1.0f;
		float fSlow43 = std::min<float>(fConst34 / fSlow41 * (((190.369f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 47] : 0.0f), 3.4028235e+38f);
		float fSlow44 = std::min<float>(fConst35 * fSlow41, 3.4028235e+38f);
		float fSlow45 = fConst38 + fConst39 * Ffi_marimba_faustpower2_f(std::sin(fConst36 * fSlow0));
		float fSlow46 = std::min<float>(fConst37 / fSlow45, 3.4028235e+38f) + 1.0f;
		float fSlow47 = std::min<float>(fConst41 / fSlow45 * (((185.398f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 46] : 0.0f), 3.4028235e+38f);
		float fSlow48 = std::min<float>(fConst42 * fSlow45, 3.4028235e+38f);
		float fSlow49 = fConst45 + fConst46 * Ffi_marimba_faustpower2_f(std::sin(fConst43 * fSlow0));
		float fSlow50 = std::min<float>(fConst44 / fSlow49, 3.4028235e+38f) + 1.0f;
		float fSlow51 = std::min<float>(fConst48 / fSlow49 * (((181.482f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 45] : 0.0f), 3.4028235e+38f);
		float fSlow52 = std::min<float>(fConst49 * fSlow49, 3.4028235e+38f);
		float fSlow53 = fConst52 + fConst53 * Ffi_marimba_faustpower2_f(std::sin(fConst50 * fSlow0));
		float fSlow54 = std::min<float>(fConst51 / fSlow53, 3.4028235e+38f) + 1.0f;
		float fSlow55 = std::min<float>(fConst55 / fSlow53 * (((178.937f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 44] : 0.0f), 3.4028235e+38f);
		float fSlow56 = std::min<float>(fConst56 * fSlow53, 3.4028235e+38f);
		float fSlow57 = fConst59 + fConst60 * Ffi_marimba_faustpower2_f(std::sin(fConst57 * fSlow0));
		float fSlow58 = std::min<float>(fConst58 / fSlow57, 3.4028235e+38f) + 1.0f;
		float fSlow59 = std::min<float>(fConst62 / fSlow57 * (((174.464f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 43] : 0.0f), 3.4028235e+38f);
		float fSlow60 = std::min<float>(fConst63 * fSlow57, 3.4028235e+38f);
		float fSlow61 = fConst66 + fConst67 * Ffi_marimba_faustpower2_f(std::sin(fConst64 * fSlow0));
		float fSlow62 = std::min<float>(fConst65 / fSlow61, 3.4028235e+38f) + 1.0f;
		float fSlow63 = std::min<float>(fConst69 / fSlow61 * (((171.863f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 42] : 0.0f), 3.4028235e+38f);
		float fSlow64 = std::min<float>(fConst70 * fSlow61, 3.4028235e+38f);
		float fSlow65 = fConst73 + fConst74 * Ffi_marimba_faustpower2_f(std::sin(fConst71 * fSlow0));
		float fSlow66 = std::min<float>(fConst72 / fSlow65, 3.4028235e+38f) + 1.0f;
		float fSlow67 = std::min<float>(fConst76 / fSlow65 * (((168.105f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 41] : 0.0f), 3.4028235e+38f);
		float fSlow68 = std::min<float>(fConst77 * fSlow65, 3.4028235e+38f);
		float fSlow69 = fConst80 + fConst81 * Ffi_marimba_faustpower2_f(std::sin(fConst78 * fSlow0));
		float fSlow70 = std::min<float>(fConst79 / fSlow69, 3.4028235e+38f) + 1.0f;
		float fSlow71 = std::min<float>(fConst83 / fSlow69 * (((158.183f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 40] : 0.0f), 3.4028235e+38f);
		float fSlow72 = std::min<float>(fConst84 * fSlow69, 3.4028235e+38f);
		float fSlow73 = fConst87 + fConst88 * Ffi_marimba_faustpower2_f(std::sin(fConst85 * fSlow0));
		float fSlow74 = std::min<float>(fConst86 / fSlow73, 3.4028235e+38f) + 1.0f;
		float fSlow75 = std::min<float>(fConst90 / fSlow73 * (((155.597f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 39] : 0.0f), 3.4028235e+38f);
		float fSlow76 = std::min<float>(fConst91 * fSlow73, 3.4028235e+38f);
		float fSlow77 = fConst94 + fConst95 * Ffi_marimba_faustpower2_f(std::sin(fConst92 * fSlow0));
		float fSlow78 = std::min<float>(fConst93 / fSlow77, 3.4028235e+38f) + 1.0f;
		float fSlow79 = std::min<float>(fConst97 / fSlow77 * (((153.166f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 38] : 0.0f), 3.4028235e+38f);
		float fSlow80 = std::min<float>(fConst98 * fSlow77, 3.4028235e+38f);
		float fSlow81 = fConst101 + fConst102 * Ffi_marimba_faustpower2_f(std::sin(fConst99 * fSlow0));
		float fSlow82 = std::min<float>(fConst100 / fSlow81, 3.4028235e+38f) + 1.0f;
		float fSlow83 = std::min<float>(fConst104 / fSlow81 * (((152.033f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 37] : 0.0f), 3.4028235e+38f);
		float fSlow84 = std::min<float>(fConst105 * fSlow81, 3.4028235e+38f);
		float fSlow85 = fConst108 + fConst109 * Ffi_marimba_faustpower2_f(std::sin(fConst106 * fSlow0));
		float fSlow86 = std::min<float>(fConst107 / fSlow85, 3.4028235e+38f) + 1.0f;
		float fSlow87 = std::min<float>(fConst111 / fSlow85 * (((149.438f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 36] : 0.0f), 3.4028235e+38f);
		float fSlow88 = std::min<float>(fConst112 * fSlow85, 3.4028235e+38f);
		float fSlow89 = fConst115 + fConst116 * Ffi_marimba_faustpower2_f(std::sin(fConst113 * fSlow0));
		float fSlow90 = std::min<float>(fConst114 / fSlow89, 3.4028235e+38f) + 1.0f;
		float fSlow91 = std::min<float>(fConst118 / fSlow89 * (((144.549f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 35] : 0.0f), 3.4028235e+38f);
		float fSlow92 = std::min<float>(fConst119 * fSlow89, 3.4028235e+38f);
		float fSlow93 = fConst122 + fConst123 * Ffi_marimba_faustpower2_f(std::sin(fConst120 * fSlow0));
		float fSlow94 = std::min<float>(fConst121 / fSlow93, 3.4028235e+38f) + 1.0f;
		float fSlow95 = std::min<float>(fConst125 / fSlow93 * (((133.477f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 34] : 0.0f), 3.4028235e+38f);
		float fSlow96 = std::min<float>(fConst126 * fSlow93, 3.4028235e+38f);
		float fSlow97 = fConst129 + fConst130 * Ffi_marimba_faustpower2_f(std::sin(fConst127 * fSlow0));
		float fSlow98 = std::min<float>(fConst128 / fSlow97, 3.4028235e+38f) + 1.0f;
		float fSlow99 = std::min<float>(fConst132 / fSlow97 * (((132.259f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 33] : 0.0f), 3.4028235e+38f);
		float fSlow100 = std::min<float>(fConst133 * fSlow97, 3.4028235e+38f);
		float fSlow101 = fConst136 + fConst137 * Ffi_marimba_faustpower2_f(std::sin(fConst134 * fSlow0));
		float fSlow102 = std::min<float>(fConst135 / fSlow101, 3.4028235e+38f) + 1.0f;
		float fSlow103 = std::min<float>(fConst139 / fSlow101 * (((129.982f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 32] : 0.0f), 3.4028235e+38f);
		float fSlow104 = std::min<float>(fConst140 * fSlow101, 3.4028235e+38f);
		float fSlow105 = fConst143 + fConst144 * Ffi_marimba_faustpower2_f(std::sin(fConst141 * fSlow0));
		float fSlow106 = std::min<float>(fConst142 / fSlow105, 3.4028235e+38f) + 1.0f;
		float fSlow107 = std::min<float>(fConst146 / fSlow105 * (((127.045f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 31] : 0.0f), 3.4028235e+38f);
		float fSlow108 = std::min<float>(fConst147 * fSlow105, 3.4028235e+38f);
		float fSlow109 = fConst150 + fConst151 * Ffi_marimba_faustpower2_f(std::sin(fConst148 * fSlow0));
		float fSlow110 = std::min<float>(fConst149 / fSlow109, 3.4028235e+38f) + 1.0f;
		float fSlow111 = std::min<float>(fConst153 / fSlow109 * (((119.356f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 30] : 0.0f), 3.4028235e+38f);
		float fSlow112 = std::min<float>(fConst154 * fSlow109, 3.4028235e+38f);
		float fSlow113 = fConst157 + fConst158 * Ffi_marimba_faustpower2_f(std::sin(fConst155 * fSlow0));
		float fSlow114 = std::min<float>(fConst156 / fSlow113, 3.4028235e+38f) + 1.0f;
		float fSlow115 = std::min<float>(fConst160 / fSlow113 * (((113.826f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 29] : 0.0f), 3.4028235e+38f);
		float fSlow116 = std::min<float>(fConst161 * fSlow113, 3.4028235e+38f);
		float fSlow117 = fConst164 + fConst165 * Ffi_marimba_faustpower2_f(std::sin(fConst162 * fSlow0));
		float fSlow118 = std::min<float>(fConst163 / fSlow117, 3.4028235e+38f) + 1.0f;
		float fSlow119 = std::min<float>(fConst167 / fSlow117 * (((112.069f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 28] : 0.0f), 3.4028235e+38f);
		float fSlow120 = std::min<float>(fConst168 * fSlow117, 3.4028235e+38f);
		float fSlow121 = fConst171 + fConst172 * Ffi_marimba_faustpower2_f(std::sin(fConst169 * fSlow0));
		float fSlow122 = std::min<float>(fConst170 / fSlow121, 3.4028235e+38f) + 1.0f;
		float fSlow123 = std::min<float>(fConst174 / fSlow121 * (((110.62f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 27] : 0.0f), 3.4028235e+38f);
		float fSlow124 = std::min<float>(fConst175 * fSlow121, 3.4028235e+38f);
		float fSlow125 = fConst178 + fConst179 * Ffi_marimba_faustpower2_f(std::sin(fConst176 * fSlow0));
		float fSlow126 = std::min<float>(fConst177 / fSlow125, 3.4028235e+38f) + 1.0f;
		float fSlow127 = std::min<float>(fConst181 / fSlow125 * (((97.4807f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 26] : 0.0f), 3.4028235e+38f);
		float fSlow128 = std::min<float>(fConst182 * fSlow125, 3.4028235e+38f);
		float fSlow129 = fConst185 + fConst186 * Ffi_marimba_faustpower2_f(std::sin(fConst183 * fSlow0));
		float fSlow130 = std::min<float>(fConst184 / fSlow129, 3.4028235e+38f) + 1.0f;
		float fSlow131 = std::min<float>(fConst188 / fSlow129 * (((95.1914f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 25] : 0.0f), 3.4028235e+38f);
		float fSlow132 = std::min<float>(fConst189 * fSlow129, 3.4028235e+38f);
		float fSlow133 = fConst192 + fConst193 * Ffi_marimba_faustpower2_f(std::sin(fConst190 * fSlow0));
		float fSlow134 = std::min<float>(fConst191 / fSlow133, 3.4028235e+38f) + 1.0f;
		float fSlow135 = std::min<float>(fConst195 / fSlow133 * (((92.9661f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 24] : 0.0f), 3.4028235e+38f);
		float fSlow136 = std::min<float>(fConst196 * fSlow133, 3.4028235e+38f);
		float fSlow137 = fConst199 + fConst200 * Ffi_marimba_faustpower2_f(std::sin(fConst197 * fSlow0));
		float fSlow138 = std::min<float>(fConst198 / fSlow137, 3.4028235e+38f) + 1.0f;
		float fSlow139 = std::min<float>(fConst202 / fSlow137 * (((89.978f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 23] : 0.0f), 3.4028235e+38f);
		float fSlow140 = std::min<float>(fConst203 * fSlow137, 3.4028235e+38f);
		float fSlow141 = fConst206 + fConst207 * Ffi_marimba_faustpower2_f(std::sin(fConst204 * fSlow0));
		float fSlow142 = std::min<float>(fConst205 / fSlow141, 3.4028235e+38f) + 1.0f;
		float fSlow143 = std::min<float>(fConst209 / fSlow141 * (((80.8375f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 22] : 0.0f), 3.4028235e+38f);
		float fSlow144 = std::min<float>(fConst210 * fSlow141, 3.4028235e+38f);
		float fSlow145 = fConst213 + fConst214 * Ffi_marimba_faustpower2_f(std::sin(fConst211 * fSlow0));
		float fSlow146 = std::min<float>(fConst212 / fSlow145, 3.4028235e+38f) + 1.0f;
		float fSlow147 = std::min<float>(fConst216 / fSlow145 * (((78.692f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 21] : 0.0f), 3.4028235e+38f);
		float fSlow148 = std::min<float>(fConst217 * fSlow145, 3.4028235e+38f);
		float fSlow149 = fConst220 + fConst221 * Ffi_marimba_faustpower2_f(std::sin(fConst218 * fSlow0));
		float fSlow150 = std::min<float>(fConst219 / fSlow149, 3.4028235e+38f) + 1.0f;
		float fSlow151 = std::min<float>(fConst223 / fSlow149 * (((74.5301f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 20] : 0.0f), 3.4028235e+38f);
		float fSlow152 = std::min<float>(fConst224 * fSlow149, 3.4028235e+38f);
		float fSlow153 = fConst227 + fConst228 * Ffi_marimba_faustpower2_f(std::sin(fConst225 * fSlow0));
		float fSlow154 = std::min<float>(fConst226 / fSlow153, 3.4028235e+38f) + 1.0f;
		float fSlow155 = std::min<float>(fConst230 / fSlow153 * (((66.9587f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 19] : 0.0f), 3.4028235e+38f);
		float fSlow156 = std::min<float>(fConst231 * fSlow153, 3.4028235e+38f);
		float fSlow157 = fConst234 + fConst235 * Ffi_marimba_faustpower2_f(std::sin(fConst232 * fSlow0));
		float fSlow158 = std::min<float>(fConst233 / fSlow157, 3.4028235e+38f) + 1.0f;
		float fSlow159 = std::min<float>(fConst237 / fSlow157 * (((65.3628f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 18] : 0.0f), 3.4028235e+38f);
		float fSlow160 = std::min<float>(fConst238 * fSlow157, 3.4028235e+38f);
		float fSlow161 = fConst241 + fConst242 * Ffi_marimba_faustpower2_f(std::sin(fConst239 * fSlow0));
		float fSlow162 = std::min<float>(fConst240 / fSlow161, 3.4028235e+38f) + 1.0f;
		float fSlow163 = std::min<float>(fConst244 / fSlow161 * (((63.5486f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 17] : 0.0f), 3.4028235e+38f);
		float fSlow164 = std::min<float>(fConst245 * fSlow161, 3.4028235e+38f);
		float fSlow165 = fConst248 + fConst249 * Ffi_marimba_faustpower2_f(std::sin(fConst246 * fSlow0));
		float fSlow166 = std::min<float>(fConst247 / fSlow165, 3.4028235e+38f) + 1.0f;
		float fSlow167 = std::min<float>(fConst251 / fSlow165 * (((58.286f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 16] : 0.0f), 3.4028235e+38f);
		float fSlow168 = std::min<float>(fConst252 * fSlow165, 3.4028235e+38f);
		float fSlow169 = fConst255 + fConst256 * Ffi_marimba_faustpower2_f(std::sin(fConst253 * fSlow0));
		float fSlow170 = std::min<float>(fConst254 / fSlow169, 3.4028235e+38f) + 1.0f;
		float fSlow171 = std::min<float>(fConst258 / fSlow169 * (((52.43f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 15] : 0.0f), 3.4028235e+38f);
		float fSlow172 = std::min<float>(fConst259 * fSlow169, 3.4028235e+38f);
		float fSlow173 = fConst262 + fConst263 * Ffi_marimba_faustpower2_f(std::sin(fConst260 * fSlow0));
		float fSlow174 = std::min<float>(fConst261 / fSlow173, 3.4028235e+38f) + 1.0f;
		float fSlow175 = std::min<float>(fConst265 / fSlow173 * (((51.019f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 14] : 0.0f), 3.4028235e+38f);
		float fSlow176 = std::min<float>(fConst266 * fSlow173, 3.4028235e+38f);
		float fSlow177 = fConst269 + fConst270 * Ffi_marimba_faustpower2_f(std::sin(fConst267 * fSlow0));
		float fSlow178 = std::min<float>(fConst268 / fSlow177, 3.4028235e+38f) + 1.0f;
		float fSlow179 = std::min<float>(fConst272 / fSlow177 * (((47.6439f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 13] : 0.0f), 3.4028235e+38f);
		float fSlow180 = std::min<float>(fConst273 * fSlow177, 3.4028235e+38f);
		float fSlow181 = fConst276 + fConst277 * Ffi_marimba_faustpower2_f(std::sin(fConst274 * fSlow0));
		float fSlow182 = std::min<float>(fConst275 / fSlow181, 3.4028235e+38f) + 1.0f;
		float fSlow183 = std::min<float>(fConst279 / fSlow181 * (((40.0634f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 12] : 0.0f), 3.4028235e+38f);
		float fSlow184 = std::min<float>(fConst280 * fSlow181, 3.4028235e+38f);
		float fSlow185 = fConst283 + fConst284 * Ffi_marimba_faustpower2_f(std::sin(fConst281 * fSlow0));
		float fSlow186 = std::min<float>(fConst282 / fSlow185, 3.4028235e+38f) + 1.0f;
		float fSlow187 = std::min<float>(fConst286 / fSlow185 * (((37.8703f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 11] : 0.0f), 3.4028235e+38f);
		float fSlow188 = std::min<float>(fConst287 * fSlow185, 3.4028235e+38f);
		float fSlow189 = fConst290 + fConst291 * Ffi_marimba_faustpower2_f(std::sin(fConst288 * fSlow0));
		float fSlow190 = std::min<float>(fConst289 / fSlow189, 3.4028235e+38f) + 1.0f;
		float fSlow191 = std::min<float>(fConst293 / fSlow189 * (((37.0728f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 10] : 0.0f), 3.4028235e+38f);
		float fSlow192 = std::min<float>(fConst294 * fSlow189, 3.4028235e+38f);
		float fSlow193 = fConst297 + fConst298 * Ffi_marimba_faustpower2_f(std::sin(fConst295 * fSlow0));
		float fSlow194 = std::min<float>(fConst296 / fSlow193, 3.4028235e+38f) + 1.0f;
		float fSlow195 = std::min<float>(fConst300 / fSlow193 * (((28.9944f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 9] : 0.0f), 3.4028235e+38f);
		float fSlow196 = std::min<float>(fConst301 * fSlow193, 3.4028235e+38f);
		float fSlow197 = fConst304 + fConst305 * Ffi_marimba_faustpower2_f(std::sin(fConst302 * fSlow0));
		float fSlow198 = std::min<float>(fConst303 / fSlow197, 3.4028235e+38f) + 1.0f;
		float fSlow199 = std::min<float>(fConst307 / fSlow197 * (((26.1775f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 8] : 0.0f), 3.4028235e+38f);
		float fSlow200 = std::min<float>(fConst308 * fSlow197, 3.4028235e+38f);
		float fSlow201 = fConst311 + fConst312 * Ffi_marimba_faustpower2_f(std::sin(fConst309 * fSlow0));
		float fSlow202 = std::min<float>(fConst310 / fSlow201, 3.4028235e+38f) + 1.0f;
		float fSlow203 = std::min<float>(fConst314 / fSlow201 * (((21.0102f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 7] : 0.0f), 3.4028235e+38f);
		float fSlow204 = std::min<float>(fConst315 * fSlow201, 3.4028235e+38f);
		float fSlow205 = fConst318 + fConst319 * Ffi_marimba_faustpower2_f(std::sin(fConst316 * fSlow0));
		float fSlow206 = std::min<float>(fConst317 / fSlow205, 3.4028235e+38f) + 1.0f;
		float fSlow207 = std::min<float>(fConst321 / fSlow205 * (((18.384f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 6] : 0.0f), 3.4028235e+38f);
		float fSlow208 = std::min<float>(fConst322 * fSlow205, 3.4028235e+38f);
		float fSlow209 = fConst325 + fConst326 * Ffi_marimba_faustpower2_f(std::sin(fConst323 * fSlow0));
		float fSlow210 = std::min<float>(fConst324 / fSlow209, 3.4028235e+38f) + 1.0f;
		float fSlow211 = std::min<float>(fConst328 / fSlow209 * (((14.1169f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 5] : 0.0f), 3.4028235e+38f);
		float fSlow212 = std::min<float>(fConst329 * fSlow209, 3.4028235e+38f);
		float fSlow213 = fConst332 + fConst333 * Ffi_marimba_faustpower2_f(std::sin(fConst330 * fSlow0));
		float fSlow214 = std::min<float>(fConst331 / fSlow213, 3.4028235e+38f) + 1.0f;
		float fSlow215 = std::min<float>(fConst335 / fSlow213 * (((9.44778f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 4] : 0.0f), 3.4028235e+38f);
		float fSlow216 = std::min<float>(fConst336 * fSlow213, 3.4028235e+38f);
		float fSlow217 = fConst339 + fConst340 * Ffi_marimba_faustpower2_f(std::sin(fConst337 * fSlow0));
		float fSlow218 = std::min<float>(fConst338 / fSlow217, 3.4028235e+38f) + 1.0f;
		float fSlow219 = std::min<float>(fConst342 / fSlow217 * (((8.06313f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 3] : 0.0f), 3.4028235e+38f);
		float fSlow220 = std::min<float>(fConst343 * fSlow217, 3.4028235e+38f);
		float fSlow221 = fConst346 + fConst347 * Ffi_marimba_faustpower2_f(std::sin(fConst344 * fSlow0));
		float fSlow222 = std::min<float>(fConst345 / fSlow221, 3.4028235e+38f) + 1.0f;
		float fSlow223 = std::min<float>(fConst349 / fSlow221 * (((3.83469f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 2] : 0.0f), 3.4028235e+38f);
		float fSlow224 = std::min<float>(fConst350 * fSlow221, 3.4028235e+38f);
		float fSlow225 = fConst353 + fConst354 * Ffi_marimba_faustpower2_f(std::sin(fConst351 * fSlow0));
		float fSlow226 = std::min<float>(fConst352 / fSlow225, 3.4028235e+38f) + 1.0f;
		float fSlow227 = std::min<float>(fConst356 / fSlow225 * (((3.31356f * fSlow0) < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27 + 1] : 0.0f), 3.4028235e+38f);
		float fSlow228 = std::min<float>(fConst357 * fSlow225, 3.4028235e+38f);
		float fSlow229 = fConst359 + fConst360 * Ffi_marimba_faustpower2_f(std::sin(fConst15 * fSlow0));
		float fSlow230 = std::min<float>(fConst358 / fSlow229, 3.4028235e+38f) + 1.0f;
		float fSlow231 = std::min<float>(fConst362 / fSlow229 * ((fSlow0 < fConst11) ? ftbl0Ffi_marimbaSIG0[iSlow27] : 0.0f), 3.4028235e+38f);
		float fSlow232 = std::min<float>(fConst363 * fSlow229, 3.4028235e+38f);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iRec0[0] = 0;
			fRec4[0] = fConst1 * (fRec4[1] + std::min<float>(3.4028235e+38f, fRec3[2] - fRec3[1]));
			float fTemp0 = 0.99f * (fRec4[0] + fRec3[1]) + float(iRec0[1]);
			fVec0[IOTA0 & 2047] = fTemp0;
			fRec2[0] = fSlow24 * (fSlow10 * (fSlow11 * (fSlow23 * fVec0[(IOTA0 - iSlow22) & 2047] + fSlow21 * fVec0[(IOTA0 - iSlow20) & 2047]) - fSlow19 * fVec0[(IOTA0 - iSlow18) & 2047]) + fSlow17 * fVec0[(IOTA0 - iSlow16) & 2047]) - fSlow15 * fVec0[(IOTA0 - iSlow8) & 2047];
			fRec5[0] = fRec5[1] + fRec6[1];
			fVec1[0] = fSlow29;
			iRec7[0] = (iRec7[1] + (iRec7[1] > 0)) * (fSlow29 <= fVec1[1]) + (fSlow29 > fVec1[1]);
			float fTemp1 = fConst14 * float(iRec7[0]);
			iRec15[0] = 1103515245 * iRec15[1] + 12345;
			float fTemp2 = 4.656613e-10f * float(iRec15[0]);
			float fTemp3 = fTemp2 - (fConst17 * fRec11[1] + fRec12[1]);
			fRec11[0] = fRec11[1] + fConst19 * fTemp3;
			float fTemp4 = fRec11[1] + fConst18 * fTemp3;
			fRec12[0] = fRec12[1] + fConst20 * fTemp4;
			float fRec13 = fTemp4;
			float fRec14 = fRec12[1] + fConst16 * fTemp4;
			float fTemp5 = fRec14 + 1.4142135f * fRec13;
			float fTemp6 = fTemp2 - (fTemp5 + fSlow31 * fRec8[1] + fRec9[1]);
			fRec8[0] = fRec8[1] + fSlow33 * fTemp6;
			float fTemp7 = fRec8[1] + fSlow32 * fTemp6;
			fRec9[0] = fRec9[1] + fSlow34 * fTemp7;
			float fRec10 = fRec9[1] + fSlow30 * fTemp7;
			float fTemp8 = fSlow35 * fRec10 * std::max<float>(0.0f, std::min<float>(fTemp1, 2.0f - fTemp1));
			fVec2[0] = fTemp8;
			float fTemp9 = fTemp8 + fVec2[1];
			fRec6[0] = fRec6[1] + fSlow36 * (fTemp9 * fSlow28 - (fRec5[1] + fSlow26 * fRec6[1]));
			fRec16[0] = fRec16[1] + fRec17[1];
			fRec17[0] = fRec17[1] + fSlow40 * (fTemp9 * fSlow39 - (fRec16[1] + fSlow38 * fRec17[1]));
			fRec18[0] = fRec18[1] + fRec19[1];
			fRec19[0] = fRec19[1] + fSlow44 * (fTemp9 * fSlow43 - (fRec18[1] + fSlow42 * fRec19[1]));
			fRec20[0] = fRec20[1] + fRec21[1];
			fRec21[0] = fRec21[1] + fSlow48 * (fTemp9 * fSlow47 - (fRec20[1] + fSlow46 * fRec21[1]));
			fRec22[0] = fRec22[1] + fRec23[1];
			fRec23[0] = fRec23[1] + fSlow52 * (fTemp9 * fSlow51 - (fRec22[1] + fSlow50 * fRec23[1]));
			fRec24[0] = fRec24[1] + fRec25[1];
			fRec25[0] = fRec25[1] + fSlow56 * (fTemp9 * fSlow55 - (fRec24[1] + fSlow54 * fRec25[1]));
			fRec26[0] = fRec26[1] + fRec27[1];
			fRec27[0] = fRec27[1] + fSlow60 * (fTemp9 * fSlow59 - (fRec26[1] + fSlow58 * fRec27[1]));
			fRec28[0] = fRec28[1] + fRec29[1];
			fRec29[0] = fRec29[1] + fSlow64 * (fTemp9 * fSlow63 - (fRec28[1] + fSlow62 * fRec29[1]));
			fRec30[0] = fRec30[1] + fRec31[1];
			fRec31[0] = fRec31[1] + fSlow68 * (fTemp9 * fSlow67 - (fRec30[1] + fSlow66 * fRec31[1]));
			fRec32[0] = fRec32[1] + fRec33[1];
			fRec33[0] = fRec33[1] + fSlow72 * (fTemp9 * fSlow71 - (fRec32[1] + fSlow70 * fRec33[1]));
			fRec34[0] = fRec34[1] + fRec35[1];
			fRec35[0] = fRec35[1] + fSlow76 * (fTemp9 * fSlow75 - (fRec34[1] + fSlow74 * fRec35[1]));
			fRec36[0] = fRec36[1] + fRec37[1];
			fRec37[0] = fRec37[1] + fSlow80 * (fTemp9 * fSlow79 - (fRec36[1] + fSlow78 * fRec37[1]));
			fRec38[0] = fRec38[1] + fRec39[1];
			fRec39[0] = fRec39[1] + fSlow84 * (fTemp9 * fSlow83 - (fRec38[1] + fSlow82 * fRec39[1]));
			fRec40[0] = fRec40[1] + fRec41[1];
			fRec41[0] = fRec41[1] + fSlow88 * (fTemp9 * fSlow87 - (fRec40[1] + fSlow86 * fRec41[1]));
			fRec42[0] = fRec42[1] + fRec43[1];
			fRec43[0] = fRec43[1] + fSlow92 * (fTemp9 * fSlow91 - (fRec42[1] + fSlow90 * fRec43[1]));
			fRec44[0] = fRec44[1] + fRec45[1];
			fRec45[0] = fRec45[1] + fSlow96 * (fTemp9 * fSlow95 - (fRec44[1] + fSlow94 * fRec45[1]));
			fRec46[0] = fRec46[1] + fRec47[1];
			fRec47[0] = fRec47[1] + fSlow100 * (fTemp9 * fSlow99 - (fRec46[1] + fSlow98 * fRec47[1]));
			fRec48[0] = fRec48[1] + fRec49[1];
			fRec49[0] = fRec49[1] + fSlow104 * (fTemp9 * fSlow103 - (fRec48[1] + fSlow102 * fRec49[1]));
			fRec50[0] = fRec50[1] + fRec51[1];
			fRec51[0] = fRec51[1] + fSlow108 * (fTemp9 * fSlow107 - (fRec50[1] + fSlow106 * fRec51[1]));
			fRec52[0] = fRec52[1] + fRec53[1];
			fRec53[0] = fRec53[1] + fSlow112 * (fTemp9 * fSlow111 - (fRec52[1] + fSlow110 * fRec53[1]));
			fRec54[0] = fRec54[1] + fRec55[1];
			fRec55[0] = fRec55[1] + fSlow116 * (fTemp9 * fSlow115 - (fRec54[1] + fSlow114 * fRec55[1]));
			fRec56[0] = fRec56[1] + fRec57[1];
			fRec57[0] = fRec57[1] + fSlow120 * (fTemp9 * fSlow119 - (fRec56[1] + fSlow118 * fRec57[1]));
			fRec58[0] = fRec58[1] + fRec59[1];
			fRec59[0] = fRec59[1] + fSlow124 * (fTemp9 * fSlow123 - (fRec58[1] + fSlow122 * fRec59[1]));
			fRec60[0] = fRec60[1] + fRec61[1];
			fRec61[0] = fRec61[1] + fSlow128 * (fTemp9 * fSlow127 - (fRec60[1] + fSlow126 * fRec61[1]));
			fRec62[0] = fRec62[1] + fRec63[1];
			fRec63[0] = fRec63[1] + fSlow132 * (fTemp9 * fSlow131 - (fRec62[1] + fSlow130 * fRec63[1]));
			fRec64[0] = fRec64[1] + fRec65[1];
			fRec65[0] = fRec65[1] + fSlow136 * (fTemp9 * fSlow135 - (fRec64[1] + fSlow134 * fRec65[1]));
			fRec66[0] = fRec66[1] + fRec67[1];
			fRec67[0] = fRec67[1] + fSlow140 * (fTemp9 * fSlow139 - (fRec66[1] + fSlow138 * fRec67[1]));
			fRec68[0] = fRec68[1] + fRec69[1];
			fRec69[0] = fRec69[1] + fSlow144 * (fTemp9 * fSlow143 - (fRec68[1] + fSlow142 * fRec69[1]));
			fRec70[0] = fRec70[1] + fRec71[1];
			fRec71[0] = fRec71[1] + fSlow148 * (fTemp9 * fSlow147 - (fRec70[1] + fSlow146 * fRec71[1]));
			fRec72[0] = fRec72[1] + fRec73[1];
			fRec73[0] = fRec73[1] + fSlow152 * (fTemp9 * fSlow151 - (fRec72[1] + fSlow150 * fRec73[1]));
			fRec74[0] = fRec74[1] + fRec75[1];
			fRec75[0] = fRec75[1] + fSlow156 * (fTemp9 * fSlow155 - (fRec74[1] + fSlow154 * fRec75[1]));
			fRec76[0] = fRec76[1] + fRec77[1];
			fRec77[0] = fRec77[1] + fSlow160 * (fTemp9 * fSlow159 - (fRec76[1] + fSlow158 * fRec77[1]));
			fRec78[0] = fRec78[1] + fRec79[1];
			fRec79[0] = fRec79[1] + fSlow164 * (fTemp9 * fSlow163 - (fRec78[1] + fSlow162 * fRec79[1]));
			fRec80[0] = fRec80[1] + fRec81[1];
			fRec81[0] = fRec81[1] + fSlow168 * (fTemp9 * fSlow167 - (fRec80[1] + fSlow166 * fRec81[1]));
			fRec82[0] = fRec82[1] + fRec83[1];
			fRec83[0] = fRec83[1] + fSlow172 * (fTemp9 * fSlow171 - (fRec82[1] + fSlow170 * fRec83[1]));
			fRec84[0] = fRec84[1] + fRec85[1];
			fRec85[0] = fRec85[1] + fSlow176 * (fTemp9 * fSlow175 - (fRec84[1] + fSlow174 * fRec85[1]));
			fRec86[0] = fRec86[1] + fRec87[1];
			fRec87[0] = fRec87[1] + fSlow180 * (fTemp9 * fSlow179 - (fRec86[1] + fSlow178 * fRec87[1]));
			fRec88[0] = fRec88[1] + fRec89[1];
			fRec89[0] = fRec89[1] + fSlow184 * (fTemp9 * fSlow183 - (fRec88[1] + fSlow182 * fRec89[1]));
			fRec90[0] = fRec90[1] + fRec91[1];
			fRec91[0] = fRec91[1] + fSlow188 * (fTemp9 * fSlow187 - (fRec90[1] + fSlow186 * fRec91[1]));
			fRec92[0] = fRec92[1] + fRec93[1];
			fRec93[0] = fRec93[1] + fSlow192 * (fTemp9 * fSlow191 - (fRec92[1] + fSlow190 * fRec93[1]));
			fRec94[0] = fRec94[1] + fRec95[1];
			fRec95[0] = fRec95[1] + fSlow196 * (fTemp9 * fSlow195 - (fRec94[1] + fSlow194 * fRec95[1]));
			fRec96[0] = fRec96[1] + fRec97[1];
			fRec97[0] = fRec97[1] + fSlow200 * (fTemp9 * fSlow199 - (fRec96[1] + fSlow198 * fRec97[1]));
			fRec98[0] = fRec98[1] + fRec99[1];
			fRec99[0] = fRec99[1] + fSlow204 * (fTemp9 * fSlow203 - (fRec98[1] + fSlow202 * fRec99[1]));
			fRec100[0] = fRec100[1] + fRec101[1];
			fRec101[0] = fRec101[1] + fSlow208 * (fTemp9 * fSlow207 - (fRec100[1] + fSlow206 * fRec101[1]));
			fRec102[0] = fRec102[1] + fRec103[1];
			fRec103[0] = fRec103[1] + fSlow212 * (fTemp9 * fSlow211 - (fRec102[1] + fSlow210 * fRec103[1]));
			fRec104[0] = fRec104[1] + fRec105[1];
			fRec105[0] = fRec105[1] + fSlow216 * (fTemp9 * fSlow215 - (fRec104[1] + fSlow214 * fRec105[1]));
			fRec106[0] = fRec106[1] + fRec107[1];
			fRec107[0] = fRec107[1] + fSlow220 * (fTemp9 * fSlow219 - (fRec106[1] + fSlow218 * fRec107[1]));
			fRec108[0] = fRec108[1] + fRec109[1];
			fRec109[0] = fRec109[1] + fSlow224 * (fTemp9 * fSlow223 - (fRec108[1] + fSlow222 * fRec109[1]));
			fRec110[0] = fRec110[1] + fRec111[1];
			fRec111[0] = fRec111[1] + fSlow228 * (fTemp9 * fSlow227 - (fRec110[1] + fSlow226 * fRec111[1]));
			fRec112[0] = fRec112[1] + fRec113[1];
			fRec113[0] = fRec113[1] + fSlow232 * (fSlow231 * fTemp9 - (fRec112[1] + fSlow230 * fRec113[1]));
			fVec3[0] = fRec113[0] + fRec111[0] + fRec109[0] + fRec107[0] + fRec105[0] + fRec103[0] + fRec101[0] + fRec99[0] + fRec97[0] + fRec95[0] + fRec93[0] + fRec91[0] + fRec89[0] + fRec87[0] + fRec85[0] + fRec83[0] + fRec81[0] + fRec79[0] + fRec77[0] + fRec75[0] + fRec73[0] + fRec71[0] + fRec69[0] + fRec67[0] + fRec65[0] + fRec63[0] + fRec61[0] + fRec59[0] + fRec57[0] + fRec55[0] + fRec53[0] + fRec51[0] + fRec49[0] + fRec47[0] + fRec45[0] + fRec43[0] + fRec41[0] + fRec39[0] + fRec37[0] + fRec35[0] + fRec33[0] + fRec31[0] + fRec29[0] + fRec27[0] + fRec25[0] + fRec23[0] + fRec21[0] + fRec19[0] + fRec17[0] + fRec6[0];
			fRec114[0] = fConst1 * (fRec114[1] + std::min<float>(3.4028235e+38f, fRec2[2] - fRec2[1]));
			float fTemp10 = 0.99f * (fRec114[0] + fRec2[1]) + 0.02f * fVec3[1];
			fVec4[IOTA0 & 2047] = fTemp10;
			fRec3[0] = fSlow24 * (fSlow10 * (fSlow11 * (fSlow23 * fVec4[(IOTA0 - iSlow22) & 2047] + fSlow21 * fVec4[(IOTA0 - iSlow20) & 2047]) - fSlow19 * fVec4[(IOTA0 - iSlow18) & 2047]) + fSlow17 * fVec4[(IOTA0 - iSlow16) & 2047]) - fSlow15 * fVec4[(IOTA0 - iSlow8) & 2047];
			float fRec1 = fRec3[0];
			output0[i0] = FAUSTFLOAT(fRec1);
			iRec0[1] = iRec0[0];
			fRec4[1] = fRec4[0];
			IOTA0 = IOTA0 + 1;
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fRec5[1] = fRec5[0];
			fVec1[1] = fVec1[0];
			iRec7[1] = iRec7[0];
			iRec15[1] = iRec15[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fVec2[1] = fVec2[0];
			fRec6[1] = fRec6[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec39[1] = fRec39[0];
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
			fVec3[1] = fVec3[0];
			fRec114[1] = fRec114[0];
			fRec3[2] = fRec3[1];
			fRec3[1] = fRec3[0];
		}
	}
};
dsp* makeFfi_marimba()    { return new Ffi_marimba(); }

/* link with : "" */
static float Ffi_djembe_faustpower2_f(float value) {
	return value * value;
}
class Ffi_djembe : public dsp {
 private:
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst4;
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec2[2];
	FAUSTFLOAT fHslider1;
	float fConst5;
	FAUSTFLOAT fHslider2;
	int iRec10[2];
	float fRec6[2];
	float fRec7[2];
	float fRec3[2];
	float fRec4[2];
	FAUSTFLOAT fHslider3;
	float fVec1[2];
	float fConst7;
	float fConst8;
	float fRec1[2];
	float fRec11[2];
	float fConst9;
	float fConst10;
	float fConst11;
	float fConst13;
	float fConst14;
	float fRec12[2];
	float fRec13[2];
	float fConst15;
	float fConst16;
	float fConst17;
	float fConst19;
	float fConst20;
	float fRec14[2];
	float fRec15[2];
	float fConst21;
	float fConst22;
	float fConst23;
	float fConst25;
	float fConst26;
	float fRec16[2];
	float fRec17[2];
	float fConst27;
	float fConst28;
	float fConst29;
	float fConst31;
	float fConst32;
	float fRec18[2];
	float fRec19[2];
	float fConst33;
	float fConst34;
	float fConst35;
	float fConst37;
	float fConst38;
	float fRec20[2];
	float fRec21[2];
	float fConst39;
	float fConst40;
	float fConst41;
	float fConst43;
	float fConst44;
	float fRec22[2];
	float fRec23[2];
	float fConst45;
	float fConst46;
	float fConst47;
	float fConst49;
	float fConst50;
	float fRec24[2];
	float fRec25[2];
	float fConst51;
	float fConst52;
	float fConst53;
	float fConst55;
	float fConst56;
	float fRec26[2];
	float fRec27[2];
	float fConst57;
	float fConst58;
	float fConst59;
	float fConst61;
	float fConst62;
	float fRec28[2];
	float fRec29[2];
	float fConst63;
	float fConst64;
	float fConst65;
	float fConst67;
	float fConst68;
	float fRec30[2];
	float fRec31[2];
	float fConst69;
	float fConst70;
	float fConst71;
	float fConst73;
	float fConst74;
	float fRec32[2];
	float fRec33[2];
	float fConst75;
	float fConst76;
	float fConst77;
	float fConst79;
	float fConst80;
	float fRec34[2];
	float fRec35[2];
	float fConst81;
	float fConst82;
	float fConst83;
	float fConst85;
	float fConst86;
	float fRec36[2];
	float fRec37[2];
	float fConst87;
	float fConst88;
	float fConst89;
	float fConst91;
	float fConst92;
	float fRec38[2];
	float fRec39[2];
	float fConst93;
	float fConst94;
	float fConst95;
	float fConst97;
	float fConst98;
	float fRec40[2];
	float fRec41[2];
	float fConst99;
	float fConst100;
	float fConst101;
	float fConst103;
	float fConst104;
	float fRec42[2];
	float fRec43[2];
	float fConst105;
	float fConst106;
	float fConst107;
	float fConst109;
	float fConst110;
	float fRec44[2];
	float fRec45[2];
	float fConst111;
	float fConst112;
	float fConst113;
	float fConst115;
	float fConst116;
	float fRec46[2];
	float fRec47[2];
	float fConst117;
	float fConst118;
	float fConst119;
	float fConst121;
	float fConst122;
	float fRec48[2];
 public:
	Ffi_djembe() {}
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
		fConst2 = tanhf(115.12926f / fConst0);
		fConst3 = Ffi_djembe_faustpower2_f(fConst2);
		fConst4 = 1.0f - fConst3;
		fConst5 = 0.002f * fConst0;
		float fConst6 = Ffi_djembe_faustpower2_f(fConst2 + 1.0f);
		fConst7 = 27.5625f * (fConst6 / fConst0);
		fConst8 = 4.0f / fConst6;
		fConst9 = tanhf(57.56463f / fConst0);
		fConst10 = Ffi_djembe_faustpower2_f(fConst9);
		fConst11 = 1.0f - fConst10;
		float fConst12 = Ffi_djembe_faustpower2_f(fConst9 + 1.0f);
		fConst13 = 30.540167f * (fConst12 / fConst0);
		fConst14 = 4.0f / fConst12;
		fConst15 = tanhf(38.37642f / fConst0);
		fConst16 = Ffi_djembe_faustpower2_f(fConst15);
		fConst17 = 1.0f - fConst16;
		float fConst18 = Ffi_djembe_faustpower2_f(fConst15 + 1.0f);
		fConst19 = 34.02778f * (fConst18 / fConst0);
		fConst20 = 4.0f / fConst18;
		fConst21 = tanhf(28.782314f / fConst0);
		fConst22 = Ffi_djembe_faustpower2_f(fConst21);
		fConst23 = 1.0f - fConst22;
		float fConst24 = Ffi_djembe_faustpower2_f(fConst21 + 1.0f);
		fConst25 = 38.14879f * (fConst24 / fConst0);
		fConst26 = 4.0f / fConst24;
		fConst27 = tanhf(23.02585f / fConst0);
		fConst28 = Ffi_djembe_faustpower2_f(fConst27);
		fConst29 = 1.0f - fConst28;
		float fConst30 = Ffi_djembe_faustpower2_f(fConst27 + 1.0f);
		fConst31 = 43.066406f * (fConst30 / fConst0);
		fConst32 = 4.0f / fConst30;
		fConst33 = tanhf(19.18821f / fConst0);
		fConst34 = Ffi_djembe_faustpower2_f(fConst33);
		fConst35 = 1.0f - fConst34;
		float fConst36 = Ffi_djembe_faustpower2_f(fConst33 + 1.0f);
		fConst37 = 49.0f * (fConst36 / fConst0);
		fConst38 = 4.0f / fConst36;
		fConst39 = tanhf(16.447037f / fConst0);
		fConst40 = Ffi_djembe_faustpower2_f(fConst39);
		fConst41 = 1.0f - fConst40;
		float fConst42 = Ffi_djembe_faustpower2_f(fConst39 + 1.0f);
		fConst43 = 56.25f * (fConst42 / fConst0);
		fConst44 = 4.0f / fConst42;
		fConst45 = tanhf(14.391157f / fConst0);
		fConst46 = Ffi_djembe_faustpower2_f(fConst45);
		fConst47 = 1.0f - fConst46;
		float fConst48 = Ffi_djembe_faustpower2_f(fConst45 + 1.0f);
		fConst49 = 65.23669f * (fConst48 / fConst0);
		fConst50 = 4.0f / fConst48;
		fConst51 = tanhf(12.792139f / fConst0);
		fConst52 = Ffi_djembe_faustpower2_f(fConst51);
		fConst53 = 1.0f - fConst52;
		float fConst54 = Ffi_djembe_faustpower2_f(fConst51 + 1.0f);
		fConst55 = 76.5625f * (fConst54 / fConst0);
		fConst56 = 4.0f / fConst54;
		fConst57 = tanhf(11.512925f / fConst0);
		fConst58 = Ffi_djembe_faustpower2_f(fConst57);
		fConst59 = 1.0f - fConst58;
		float fConst60 = Ffi_djembe_faustpower2_f(fConst57 + 1.0f);
		fConst61 = 91.1157f * (fConst60 / fConst0);
		fConst62 = 4.0f / fConst60;
		fConst63 = tanhf(10.466296f / fConst0);
		fConst64 = Ffi_djembe_faustpower2_f(fConst63);
		fConst65 = 1.0f - fConst64;
		float fConst66 = Ffi_djembe_faustpower2_f(fConst63 + 1.0f);
		fConst67 = 110.25f * (fConst66 / fConst0);
		fConst68 = 4.0f / fConst66;
		fConst69 = tanhf(9.594105f / fConst0);
		fConst70 = Ffi_djembe_faustpower2_f(fConst69);
		fConst71 = 1.0f - fConst70;
		float fConst72 = Ffi_djembe_faustpower2_f(fConst69 + 1.0f);
		fConst73 = 136.11111f * (fConst72 / fConst0);
		fConst74 = 4.0f / fConst72;
		fConst75 = tanhf(8.856096f / fConst0);
		fConst76 = Ffi_djembe_faustpower2_f(fConst75);
		fConst77 = 1.0f - fConst76;
		float fConst78 = Ffi_djembe_faustpower2_f(fConst75 + 1.0f);
		fConst79 = 172.26562f * (fConst78 / fConst0);
		fConst80 = 4.0f / fConst78;
		fConst81 = tanhf(8.223518f / fConst0);
		fConst82 = Ffi_djembe_faustpower2_f(fConst81);
		fConst83 = 1.0f - fConst82;
		float fConst84 = Ffi_djembe_faustpower2_f(fConst81 + 1.0f);
		fConst85 = 225.0f * (fConst84 / fConst0);
		fConst86 = 4.0f / fConst84;
		fConst87 = tanhf(7.6752834f / fConst0);
		fConst88 = Ffi_djembe_faustpower2_f(fConst87);
		fConst89 = 1.0f - fConst88;
		float fConst90 = Ffi_djembe_faustpower2_f(fConst87 + 1.0f);
		fConst91 = 306.25f * (fConst90 / fConst0);
		fConst92 = 4.0f / fConst90;
		fConst93 = tanhf(7.1955786f / fConst0);
		fConst94 = Ffi_djembe_faustpower2_f(fConst93);
		fConst95 = 1.0f - fConst94;
		float fConst96 = Ffi_djembe_faustpower2_f(fConst93 + 1.0f);
		fConst97 = 441.0f * (fConst96 / fConst0);
		fConst98 = 4.0f / fConst96;
		fConst99 = tanhf(6.7723093f / fConst0);
		fConst100 = Ffi_djembe_faustpower2_f(fConst99);
		fConst101 = 1.0f - fConst100;
		float fConst102 = Ffi_djembe_faustpower2_f(fConst99 + 1.0f);
		fConst103 = 689.0625f * (fConst102 / fConst0);
		fConst104 = 4.0f / fConst102;
		fConst105 = tanhf(6.3960695f / fConst0);
		fConst106 = Ffi_djembe_faustpower2_f(fConst105);
		fConst107 = 1.0f - fConst106;
		float fConst108 = Ffi_djembe_faustpower2_f(fConst105 + 1.0f);
		fConst109 = 1225.0f * (fConst108 / fConst0);
		fConst110 = 4.0f / fConst108;
		fConst111 = tanhf(6.0594344f / fConst0);
		fConst112 = Ffi_djembe_faustpower2_f(fConst111);
		fConst113 = 1.0f - fConst112;
		float fConst114 = Ffi_djembe_faustpower2_f(fConst111 + 1.0f);
		fConst115 = 2756.25f * (fConst114 / fConst0);
		fConst116 = 4.0f / fConst114;
		fConst117 = tanhf(5.7564626f / fConst0);
		fConst118 = Ffi_djembe_faustpower2_f(fConst117);
		fConst119 = 1.0f - fConst118;
		float fConst120 = Ffi_djembe_faustpower2_f(fConst117 + 1.0f);
		fConst121 = 11025.0f * (fConst120 / fConst0);
		fConst122 = 4.0f / fConst120;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(0.3f);
		fHslider3 = FAUSTFLOAT(0.8f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec2[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec10[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec1[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec1[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec11[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec12[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec13[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec14[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec15[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec16[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec17[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec18[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec19[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec20[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec21[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec22[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec23[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec24[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec25[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec26[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fRec27[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec28[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec29[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec30[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec31[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec32[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec33[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec34[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec35[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec36[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec37[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec38[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec39[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			fRec40[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			fRec41[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			fRec42[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			fRec43[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			fRec44[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			fRec45[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			fRec46[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			fRec47[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			fRec48[l47] = 0.0f;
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
	virtual Ffi_djembe* clone() {
		return new Ffi_djembe();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Strike at", &fHslider2, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Sharp", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.05f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00495f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = fConst3 + fConst4 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 3.8e+03f)));
		float fSlow2 = std::min<float>(fConst2 / fSlow1, 3.4028235e+38f) + 1.0f;
		float fSlow3 = float(fButton0);
		float fSlow4 = 1.0f / std::max<float>(1.0f, fConst5 * float(fHslider1));
		float fSlow5 = float(fHslider2);
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * (1.5e+04f * fSlow5 + 5e+02f), 1.5676547f)));
		float fSlow7 = fSlow6 + 1.4142135f;
		float fSlow8 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * (5e+02f * fSlow5 + 4e+01f), 1.5676547f)));
		float fSlow9 = fSlow8 + 1.4142135f;
		float fSlow10 = fSlow8 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow8 * fSlow9 + 1.0f));
		float fSlow11 = 2.0f * fSlow10;
		float fSlow12 = 2.0f * fSlow8;
		float fSlow13 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 * fSlow7 + 1.0f));
		float fSlow14 = 2.0f * fSlow13;
		float fSlow15 = 2.0f * fSlow6;
		float fSlow16 = float(fHslider3);
		float fSlow17 = std::min<float>(fConst7 / fSlow1, 3.4028235e+38f);
		float fSlow18 = std::min<float>(fConst8 * fSlow1, 3.4028235e+38f);
		float fSlow19 = fConst10 + fConst11 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 3.6e+03f)));
		float fSlow20 = std::min<float>(fConst9 / fSlow19, 3.4028235e+38f) + 1.0f;
		float fSlow21 = std::min<float>(fConst13 / fSlow19, 3.4028235e+38f);
		float fSlow22 = std::min<float>(fConst14 * fSlow19, 3.4028235e+38f);
		float fSlow23 = fConst16 + fConst17 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 3.4e+03f)));
		float fSlow24 = std::min<float>(fConst15 / fSlow23, 3.4028235e+38f) + 1.0f;
		float fSlow25 = std::min<float>(fConst19 / fSlow23, 3.4028235e+38f);
		float fSlow26 = std::min<float>(fConst20 * fSlow23, 3.4028235e+38f);
		float fSlow27 = fConst22 + fConst23 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 3.2e+03f)));
		float fSlow28 = std::min<float>(fConst21 / fSlow27, 3.4028235e+38f) + 1.0f;
		float fSlow29 = std::min<float>(fConst25 / fSlow27, 3.4028235e+38f);
		float fSlow30 = std::min<float>(fConst26 * fSlow27, 3.4028235e+38f);
		float fSlow31 = fConst28 + fConst29 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 3e+03f)));
		float fSlow32 = std::min<float>(fConst27 / fSlow31, 3.4028235e+38f) + 1.0f;
		float fSlow33 = std::min<float>(fConst31 / fSlow31, 3.4028235e+38f);
		float fSlow34 = std::min<float>(fConst32 * fSlow31, 3.4028235e+38f);
		float fSlow35 = fConst34 + fConst35 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 2.8e+03f)));
		float fSlow36 = std::min<float>(fConst33 / fSlow35, 3.4028235e+38f) + 1.0f;
		float fSlow37 = std::min<float>(fConst37 / fSlow35, 3.4028235e+38f);
		float fSlow38 = std::min<float>(fConst38 * fSlow35, 3.4028235e+38f);
		float fSlow39 = fConst40 + fConst41 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 2.6e+03f)));
		float fSlow40 = std::min<float>(fConst39 / fSlow39, 3.4028235e+38f) + 1.0f;
		float fSlow41 = std::min<float>(fConst43 / fSlow39, 3.4028235e+38f);
		float fSlow42 = std::min<float>(fConst44 * fSlow39, 3.4028235e+38f);
		float fSlow43 = fConst46 + fConst47 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 2.4e+03f)));
		float fSlow44 = std::min<float>(fConst45 / fSlow43, 3.4028235e+38f) + 1.0f;
		float fSlow45 = std::min<float>(fConst49 / fSlow43, 3.4028235e+38f);
		float fSlow46 = std::min<float>(fConst50 * fSlow43, 3.4028235e+38f);
		float fSlow47 = fConst52 + fConst53 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 2.2e+03f)));
		float fSlow48 = std::min<float>(fConst51 / fSlow47, 3.4028235e+38f) + 1.0f;
		float fSlow49 = std::min<float>(fConst55 / fSlow47, 3.4028235e+38f);
		float fSlow50 = std::min<float>(fConst56 * fSlow47, 3.4028235e+38f);
		float fSlow51 = fConst58 + fConst59 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 2e+03f)));
		float fSlow52 = std::min<float>(fConst57 / fSlow51, 3.4028235e+38f) + 1.0f;
		float fSlow53 = std::min<float>(fConst61 / fSlow51, 3.4028235e+38f);
		float fSlow54 = std::min<float>(fConst62 * fSlow51, 3.4028235e+38f);
		float fSlow55 = fConst64 + fConst65 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 1.8e+03f)));
		float fSlow56 = std::min<float>(fConst63 / fSlow55, 3.4028235e+38f) + 1.0f;
		float fSlow57 = std::min<float>(fConst67 / fSlow55, 3.4028235e+38f);
		float fSlow58 = std::min<float>(fConst68 * fSlow55, 3.4028235e+38f);
		float fSlow59 = fConst70 + fConst71 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 1.6e+03f)));
		float fSlow60 = std::min<float>(fConst69 / fSlow59, 3.4028235e+38f) + 1.0f;
		float fSlow61 = std::min<float>(fConst73 / fSlow59, 3.4028235e+38f);
		float fSlow62 = std::min<float>(fConst74 * fSlow59, 3.4028235e+38f);
		float fSlow63 = fConst76 + fConst77 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 1.4e+03f)));
		float fSlow64 = std::min<float>(fConst75 / fSlow63, 3.4028235e+38f) + 1.0f;
		float fSlow65 = std::min<float>(fConst79 / fSlow63, 3.4028235e+38f);
		float fSlow66 = std::min<float>(fConst80 * fSlow63, 3.4028235e+38f);
		float fSlow67 = fConst82 + fConst83 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 1.2e+03f)));
		float fSlow68 = std::min<float>(fConst81 / fSlow67, 3.4028235e+38f) + 1.0f;
		float fSlow69 = std::min<float>(fConst85 / fSlow67, 3.4028235e+38f);
		float fSlow70 = std::min<float>(fConst86 * fSlow67, 3.4028235e+38f);
		float fSlow71 = fConst88 + fConst89 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 1e+03f)));
		float fSlow72 = std::min<float>(fConst87 / fSlow71, 3.4028235e+38f) + 1.0f;
		float fSlow73 = std::min<float>(fConst91 / fSlow71, 3.4028235e+38f);
		float fSlow74 = std::min<float>(fConst92 * fSlow71, 3.4028235e+38f);
		float fSlow75 = fConst94 + fConst95 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 8e+02f)));
		float fSlow76 = std::min<float>(fConst93 / fSlow75, 3.4028235e+38f) + 1.0f;
		float fSlow77 = std::min<float>(fConst97 / fSlow75, 3.4028235e+38f);
		float fSlow78 = std::min<float>(fConst98 * fSlow75, 3.4028235e+38f);
		float fSlow79 = fConst100 + fConst101 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 6e+02f)));
		float fSlow80 = std::min<float>(fConst99 / fSlow79, 3.4028235e+38f) + 1.0f;
		float fSlow81 = std::min<float>(fConst103 / fSlow79, 3.4028235e+38f);
		float fSlow82 = std::min<float>(fConst104 * fSlow79, 3.4028235e+38f);
		float fSlow83 = fConst106 + fConst107 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 4e+02f)));
		float fSlow84 = std::min<float>(fConst105 / fSlow83, 3.4028235e+38f) + 1.0f;
		float fSlow85 = std::min<float>(fConst109 / fSlow83, 3.4028235e+38f);
		float fSlow86 = std::min<float>(fConst110 * fSlow83, 3.4028235e+38f);
		float fSlow87 = fConst112 + fConst113 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * (fSlow0 + 2e+02f)));
		float fSlow88 = std::min<float>(fConst111 / fSlow87, 3.4028235e+38f) + 1.0f;
		float fSlow89 = std::min<float>(fConst115 / fSlow87, 3.4028235e+38f);
		float fSlow90 = std::min<float>(fConst116 * fSlow87, 3.4028235e+38f);
		float fSlow91 = fConst118 + fConst119 * Ffi_djembe_faustpower2_f(std::sin(fConst1 * fSlow0));
		float fSlow92 = std::min<float>(fConst117 / fSlow91, 3.4028235e+38f) + 1.0f;
		float fSlow93 = std::min<float>(fConst121 / fSlow91, 3.4028235e+38f);
		float fSlow94 = std::min<float>(fConst122 * fSlow91, 3.4028235e+38f);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fRec0[0] = fRec0[1] + fRec1[1];
			fVec0[0] = fSlow3;
			iRec2[0] = (iRec2[1] + (iRec2[1] > 0)) * (fSlow3 <= fVec0[1]) + (fSlow3 > fVec0[1]);
			float fTemp0 = fSlow4 * float(iRec2[0]);
			iRec10[0] = 1103515245 * iRec10[1] + 12345;
			float fTemp1 = 4.656613e-10f * float(iRec10[0]);
			float fTemp2 = fTemp1 - (fSlow9 * fRec6[1] + fRec7[1]);
			fRec6[0] = fRec6[1] + fSlow11 * fTemp2;
			float fTemp3 = fRec6[1] + fSlow10 * fTemp2;
			fRec7[0] = fRec7[1] + fSlow12 * fTemp3;
			float fRec8 = fTemp3;
			float fRec9 = fRec7[1] + fSlow8 * fTemp3;
			float fTemp4 = fRec9 + 1.4142135f * fRec8;
			float fTemp5 = fTemp1 - (fTemp4 + fSlow7 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow14 * fTemp5;
			float fTemp6 = fRec3[1] + fSlow13 * fTemp5;
			fRec4[0] = fRec4[1] + fSlow15 * fTemp6;
			float fRec5 = fRec4[1] + fSlow6 * fTemp6;
			float fTemp7 = fSlow16 * fRec5 * std::max<float>(0.0f, std::min<float>(fTemp0, 2.0f - fTemp0));
			fVec1[0] = fTemp7;
			float fTemp8 = fTemp7 + fVec1[1];
			fRec1[0] = fRec1[1] + fSlow18 * (fSlow17 * fTemp8 - (fRec0[1] + fSlow2 * fRec1[1]));
			fRec11[0] = fRec11[1] + fRec12[1];
			fRec12[0] = fRec12[1] + fSlow22 * (fSlow21 * fTemp8 - (fRec11[1] + fSlow20 * fRec12[1]));
			fRec13[0] = fRec13[1] + fRec14[1];
			fRec14[0] = fRec14[1] + fSlow26 * (fSlow25 * fTemp8 - (fRec13[1] + fSlow24 * fRec14[1]));
			fRec15[0] = fRec15[1] + fRec16[1];
			fRec16[0] = fRec16[1] + fSlow30 * (fSlow29 * fTemp8 - (fRec15[1] + fSlow28 * fRec16[1]));
			fRec17[0] = fRec17[1] + fRec18[1];
			fRec18[0] = fRec18[1] + fSlow34 * (fSlow33 * fTemp8 - (fRec17[1] + fSlow32 * fRec18[1]));
			fRec19[0] = fRec19[1] + fRec20[1];
			fRec20[0] = fRec20[1] + fSlow38 * (fSlow37 * fTemp8 - (fRec19[1] + fSlow36 * fRec20[1]));
			fRec21[0] = fRec21[1] + fRec22[1];
			fRec22[0] = fRec22[1] + fSlow42 * (fSlow41 * fTemp8 - (fRec21[1] + fSlow40 * fRec22[1]));
			fRec23[0] = fRec23[1] + fRec24[1];
			fRec24[0] = fRec24[1] + fSlow46 * (fSlow45 * fTemp8 - (fRec23[1] + fSlow44 * fRec24[1]));
			fRec25[0] = fRec25[1] + fRec26[1];
			fRec26[0] = fRec26[1] + fSlow50 * (fSlow49 * fTemp8 - (fRec25[1] + fSlow48 * fRec26[1]));
			fRec27[0] = fRec27[1] + fRec28[1];
			fRec28[0] = fRec28[1] + fSlow54 * (fSlow53 * fTemp8 - (fRec27[1] + fSlow52 * fRec28[1]));
			fRec29[0] = fRec29[1] + fRec30[1];
			fRec30[0] = fRec30[1] + fSlow58 * (fSlow57 * fTemp8 - (fRec29[1] + fSlow56 * fRec30[1]));
			fRec31[0] = fRec31[1] + fRec32[1];
			fRec32[0] = fRec32[1] + fSlow62 * (fSlow61 * fTemp8 - (fRec31[1] + fSlow60 * fRec32[1]));
			fRec33[0] = fRec33[1] + fRec34[1];
			fRec34[0] = fRec34[1] + fSlow66 * (fSlow65 * fTemp8 - (fRec33[1] + fSlow64 * fRec34[1]));
			fRec35[0] = fRec35[1] + fRec36[1];
			fRec36[0] = fRec36[1] + fSlow70 * (fSlow69 * fTemp8 - (fRec35[1] + fSlow68 * fRec36[1]));
			fRec37[0] = fRec37[1] + fRec38[1];
			fRec38[0] = fRec38[1] + fSlow74 * (fSlow73 * fTemp8 - (fRec37[1] + fSlow72 * fRec38[1]));
			fRec39[0] = fRec39[1] + fRec40[1];
			fRec40[0] = fRec40[1] + fSlow78 * (fSlow77 * fTemp8 - (fRec39[1] + fSlow76 * fRec40[1]));
			fRec41[0] = fRec41[1] + fRec42[1];
			fRec42[0] = fRec42[1] + fSlow82 * (fSlow81 * fTemp8 - (fRec41[1] + fSlow80 * fRec42[1]));
			fRec43[0] = fRec43[1] + fRec44[1];
			fRec44[0] = fRec44[1] + fSlow86 * (fSlow85 * fTemp8 - (fRec43[1] + fSlow84 * fRec44[1]));
			fRec45[0] = fRec45[1] + fRec46[1];
			fRec46[0] = fRec46[1] + fSlow90 * (fSlow89 * fTemp8 - (fRec45[1] + fSlow88 * fRec46[1]));
			fRec47[0] = fRec47[1] + fRec48[1];
			fRec48[0] = fRec48[1] + fSlow94 * (fSlow93 * fTemp8 - (fRec47[1] + fSlow92 * fRec48[1]));
			output0[i0] = FAUSTFLOAT(0.075f * (fRec48[0] + fRec46[0] + fRec44[0] + fRec42[0] + fRec40[0] + fRec38[0] + fRec36[0] + fRec34[0] + fRec32[0] + fRec30[0] + fRec28[0] + fRec26[0] + fRec24[0] + fRec22[0] + fRec20[0] + fRec18[0] + fRec16[0] + fRec14[0] + fRec12[0] + fRec1[0]));
			fRec0[1] = fRec0[0];
			fVec0[1] = fVec0[0];
			iRec2[1] = iRec2[0];
			iRec10[1] = iRec10[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fVec1[1] = fVec1[0];
			fRec1[1] = fRec1[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec39[1] = fRec39[0];
			fRec40[1] = fRec40[0];
			fRec41[1] = fRec41[0];
			fRec42[1] = fRec42[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
			fRec46[1] = fRec46[0];
			fRec47[1] = fRec47[0];
			fRec48[1] = fRec48[0];
		}
	}
};
dsp* makeFfi_djembe()    { return new Ffi_djembe(); }

class Fp_stringsSIG0 {
  private:
	int iVec2[2];
	int iRec2[2];
  public:
	int getNumInputsFp_stringsSIG0() {
		return 0;
	}
	int getNumOutputsFp_stringsSIG0() {
		return 1;
	}
	void instanceInitFp_stringsSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
		}
	}
	void fillFp_stringsSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec2[0] = (iVec2[1] + iRec2[1]) % 65536;
			table[i1] = std::cos(9.58738e-05f * float(iRec2[0]));
			iVec2[1] = iVec2[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fp_stringsSIG0* newFp_stringsSIG0() { return (Fp_stringsSIG0*)new Fp_stringsSIG0(); }
static void deleteFp_stringsSIG0(Fp_stringsSIG0* dsp) { delete dsp; }
class Fp_stringsSIG1 {
  private:
	int iVec3[2];
	int iRec5[2];
  public:
	int getNumInputsFp_stringsSIG1() {
		return 0;
	}
	int getNumOutputsFp_stringsSIG1() {
		return 1;
	}
	void instanceInitFp_stringsSIG1(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec3[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec5[l9] = 0;
		}
	}
	void fillFp_stringsSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec3[0] = 1;
			iRec5[0] = (iVec3[1] + iRec5[1]) % 65536;
			table[i2] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec3[1] = iVec3[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fp_stringsSIG1* newFp_stringsSIG1() { return (Fp_stringsSIG1*)new Fp_stringsSIG1(); }
static void deleteFp_stringsSIG1(Fp_stringsSIG1* dsp) { delete dsp; }
static float ftbl0Fp_stringsSIG0[65536];
static float ftbl1Fp_stringsSIG1[65536];
class Fp_strings : public dsp {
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
	int iConst10;
	int iConst11;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider2;
	float fConst13;
	FAUSTFLOAT fHslider3;
	float fConst14;
	FAUSTFLOAT fHslider4;
	float fConst15;
	int iRec13[2];
	int iRec14[2];
	FAUSTFLOAT fHslider5;
	int iRec16[2];
	int iRec17[2];
	float fConst16;
	float fRec11[2];
	float fRec8[2];
	float fRec9[2];
	int IOTA0;
	float fRec10[2048];
	int iConst17;
	float fConst18;
	FAUSTFLOAT fHslider6;
 public:
	Fp_strings() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fp_stringsSIG0* sig0 = newFp_stringsSIG0();
		sig0->instanceInitFp_stringsSIG0(sample_rate);
		sig0->fillFp_stringsSIG0(65536, ftbl0Fp_stringsSIG0);
		Fp_stringsSIG1* sig1 = newFp_stringsSIG1();
		sig1->instanceInitFp_stringsSIG1(sample_rate);
		sig1->fillFp_stringsSIG1(65536, ftbl1Fp_stringsSIG1);
		deleteFp_stringsSIG0(sig0);
		deleteFp_stringsSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 0.1f / std::max<float>(1.0f, 0.2f * fConst0);
		float fConst2 = 6.1f / fConst0;
		float fConst3 = 1.0737418e+09f * (fConst2 - std::rint(fConst2));
		float fConst4 = std::floor(fConst3);
		iConst5 = int(16777216.0f * (fConst3 - fConst4));
		iConst6 = int(fConst4);
		float fConst7 = 0.63f / fConst0;
		float fConst8 = 1.0737418e+09f * (fConst7 - std::rint(fConst7));
		float fConst9 = std::floor(fConst8);
		iConst10 = int(16777216.0f * (fConst8 - fConst9));
		iConst11 = int(fConst9);
		float fConst12 = 0.5f * fConst0;
		fConst13 = fConst12 + -2.0f;
		fConst14 = 3.1415927f / fConst0;
		fConst15 = 1.0f / fConst0;
		fConst16 = 2.1991148f / fConst0;
		iConst17 = int(fConst12) + 1;
		fConst18 = float(iConst17);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.9f);
		fHslider1 = FAUSTFLOAT(0.35f);
		fHslider2 = FAUSTFLOAT(0.7f);
		fHslider3 = FAUSTFLOAT(5e+03f);
		fHslider4 = FAUSTFLOAT(2.2e+02f);
		fHslider5 = FAUSTFLOAT(0.5f);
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
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec6[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec7[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec13[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec14[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec16[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec17[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec11[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec8[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec9[l18] = 0.0f;
		}
		IOTA0 = 0;
		for (int l19 = 0; l19 < 2048; l19 = l19 + 1) {
			fRec10[l19] = 0.0f;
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
	virtual Fp_strings* clone() {
		return new Fp_strings();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider5, "1", "");
		ui_interface->addHorizontalSlider("Upper", &fHslider5, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider3, FAUSTFLOAT(5e+03f), FAUSTFLOAT(7e+02f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(13.3f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Ensemble", &fHslider2, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.01f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00399f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.05f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00595f));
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
		float fSlow4 = std::max<float>(1.0f, fConst0 * float(fHslider1));
		float fSlow5 = 1.0f / fSlow4;
		float fSlow6 = 0.0025f * float(fHslider2);
		float fSlow7 = std::tan(std::max<float>(0.0f, std::min<float>(fConst14 * float(fHslider3), 1.5676547f)));
		float fSlow8 = fSlow7 + 1.4142135f;
		float fSlow9 = float(fHslider4);
		float fSlow10 = std::fabs(fSlow9);
		float fSlow11 = fConst15 * fSlow10;
		float fSlow12 = std::fabs(2.0f * fSlow9);
		float fSlow13 = fConst15 * fSlow12;
		float fSlow14 = 1.0737418e+09f * (fSlow13 - std::floor(fSlow13));
		float fSlow15 = std::floor(fSlow14);
		int iSlow16 = int(16777216.0f * (fSlow14 - fSlow15));
		int iSlow17 = int(fSlow15);
		float fSlow18 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow12));
		float fSlow19 = float(fHslider5);
		float fSlow20 = 1.0737418e+09f * (fSlow11 - std::floor(fSlow11));
		float fSlow21 = std::floor(fSlow20);
		int iSlow22 = int(16777216.0f * (fSlow20 - fSlow21));
		int iSlow23 = int(fSlow21);
		float fSlow24 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow10));
		float fSlow25 = std::tan(std::max<float>(0.0f, std::min<float>(fConst16 * fSlow9, 1.5676547f)));
		float fSlow26 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow25 + 1.0f));
		float fSlow27 = 2.0f * fSlow25 * fSlow26;
		float fSlow28 = fSlow7 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow7 * fSlow8 + 1.0f));
		float fSlow29 = 2.0f * fSlow28;
		float fSlow30 = 2.0f * fSlow7;
		float fSlow31 = 0.22f * float(fHslider6);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fSlow5 * fRec1[0], std::max<float>(fConst1 * (fSlow4 - fRec1[0]) + 1.0f, 0.9f)) * (1.0f - fSlow2 * float(iRec0[0])));
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iConst5 + iRec4[1];
			iRec3[0] = ((iTemp1) ? 0 : (iConst6 + iRec3[1] + (iTemp2 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			int iTemp3 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535));
			float fTemp4 = ftbl0Fp_stringsSIG0[iTemp3];
			float fTemp5 = ftbl1Fp_stringsSIG1[iTemp3];
			int iTemp6 = iConst10 + iRec7[1];
			iRec6[0] = ((iTemp1) ? 0 : (iConst11 + iRec6[1] + (iTemp6 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp1) ? 0 : iTemp6 & 16777215);
			int iTemp7 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535));
			float fTemp8 = ftbl0Fp_stringsSIG0[iTemp7];
			float fTemp9 = ftbl1Fp_stringsSIG1[iTemp7];
			float fTemp10 = std::max<float>(0.0f, std::min<float>(fConst0 * (0.006f - fSlow6 * (0.50759315f * fTemp9 + 0.8615969f * fTemp8 + 0.25f * (0.50759315f * fTemp5 + 0.8615969f * fTemp4))), fConst13));
			float fTemp11 = std::floor(fTemp10);
			int iTemp12 = iSlow16 + iRec14[1];
			int iTemp13 = iSlow17 + iRec13[1] + (iTemp12 >> 24);
			iRec13[0] = iTemp13 & 1073741823;
			iRec14[0] = iTemp12 & 16777215;
			int iRec15 = iTemp13;
			float fTemp14 = float(iRec15 & 1073741823);
			int iTemp15 = iSlow22 + iRec17[1];
			int iTemp16 = iSlow23 + iRec16[1] + (iTemp15 >> 24);
			iRec16[0] = iTemp16 & 1073741823;
			iRec17[0] = iTemp15 & 16777215;
			int iRec18 = iTemp16;
			float fTemp17 = float(iRec18 & 1073741823);
			float fTemp18 = 2.0f * ((iRec18 > 1073741823) ? fSlow24 * fTemp17 + 1.0f : 9.313226e-10f * fTemp17) + fSlow19 * (2.0f * ((iRec15 > 1073741823) ? fSlow18 * fTemp14 + 1.0f : 9.313226e-10f * fTemp14) + -1.0f - fSlow13) + (-1.0f - fRec11[1]) - fSlow11;
			fRec11[0] = fRec11[1] + fSlow27 * fTemp18;
			float fRec12 = fSlow26 * fTemp18;
			float fTemp19 = fRec12 - (fSlow8 * fRec8[1] + fRec9[1]);
			fRec8[0] = fRec8[1] + fSlow29 * fTemp19;
			float fTemp20 = fRec8[1] + fSlow28 * fTemp19;
			fRec9[0] = fRec9[1] + fSlow30 * fTemp20;
			fRec10[IOTA0 & 2047] = fRec9[1] + fSlow7 * fTemp20;
			int iTemp21 = int(std::min<float>(fConst18, fTemp10));
			float fTemp22 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (0.8682146f * fTemp8 + 0.25f * (0.8682146f * fTemp4 - 0.4961889f * fTemp5) - 0.4961889f * fTemp9) + 0.006f), fConst13));
			float fTemp23 = std::floor(fTemp22);
			int iTemp24 = int(std::min<float>(fConst18, fTemp22));
			float fTemp25 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (fTemp9 + 0.25f * fTemp5) + 0.006f), fConst13));
			int iTemp26 = int(std::min<float>(fConst18, fTemp25));
			float fTemp27 = std::floor(fTemp25);
			output0[i0] = FAUSTFLOAT(fSlow31 * ((fTemp10 - fTemp11) * fRec10[(IOTA0 - std::min<int>(iConst17, std::max<int>(0, iTemp21 + 1))) & 2047] + (fTemp22 - fTemp23) * fRec10[(IOTA0 - std::min<int>(iConst17, std::max<int>(0, iTemp24 + 1))) & 2047] + fRec10[(IOTA0 - std::min<int>(iConst17, std::max<int>(0, iTemp26))) & 2047] * (fTemp27 + (1.0f - fTemp25)) + (fTemp25 - fTemp27) * fRec10[(IOTA0 - std::min<int>(iConst17, std::max<int>(0, iTemp26 + 1))) & 2047] + fRec10[(IOTA0 - std::min<int>(iConst17, std::max<int>(0, iTemp24))) & 2047] * (fTemp23 + (1.0f - fTemp22)) + fRec10[(IOTA0 - std::min<int>(iConst17, std::max<int>(0, iTemp21))) & 2047] * (fTemp11 + (1.0f - fTemp10))) * fTemp0);
			float fTemp28 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (0.45075506f * fTemp9 + 0.25f * (0.45075506f * fTemp5 - 0.8926477f * fTemp4) - 0.8926477f * fTemp8) + 0.006f), fConst13));
			float fTemp29 = std::floor(fTemp28);
			int iTemp30 = int(std::min<float>(fConst18, fTemp28));
			float fTemp31 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (0.051569767f * fTemp8 + 0.25f * (0.051569767f * fTemp4 - 0.9986694f * fTemp5) - 0.9986694f * fTemp9) + 0.006f), fConst13));
			float fTemp32 = std::floor(fTemp31);
			int iTemp33 = int(std::min<float>(fConst18, fTemp31));
			float fTemp34 = std::max<float>(0.0f, std::min<float>(fConst0 * (fSlow6 * (0.5403023f * fTemp9 + 0.84147096f * fTemp8 + 0.25f * (0.5403023f * fTemp5 + 0.84147096f * fTemp4)) + 0.006f), fConst13));
			int iTemp35 = int(std::min<float>(fConst18, fTemp34));
			float fTemp36 = std::floor(fTemp34);
			output1[i0] = FAUSTFLOAT(fSlow31 * fTemp0 * ((fTemp28 - fTemp29) * fRec10[(IOTA0 - std::min<int>(iConst17, std::max<int>(0, iTemp30 + 1))) & 2047] + (fTemp31 - fTemp32) * fRec10[(IOTA0 - std::min<int>(iConst17, std::max<int>(0, iTemp33 + 1))) & 2047] + fRec10[(IOTA0 - std::min<int>(iConst17, std::max<int>(0, iTemp35))) & 2047] * (fTemp36 + (1.0f - fTemp34)) + (fTemp34 - fTemp36) * fRec10[(IOTA0 - std::min<int>(iConst17, std::max<int>(0, iTemp35 + 1))) & 2047] + fRec10[(IOTA0 - std::min<int>(iConst17, std::max<int>(0, iTemp33))) & 2047] * (fTemp32 + (1.0f - fTemp31)) + fRec10[(IOTA0 - std::min<int>(iConst17, std::max<int>(0, iTemp30))) & 2047] * (fTemp29 + (1.0f - fTemp28))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			iRec16[1] = iRec16[0];
			iRec17[1] = iRec17[0];
			fRec11[1] = fRec11[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFp_strings()    { return new Fp_strings(); }

class Fp_choirpadSIG0 {
  private:
	int iVec2[2];
	int iRec8[2];
  public:
	int getNumInputsFp_choirpadSIG0() {
		return 0;
	}
	int getNumOutputsFp_choirpadSIG0() {
		return 1;
	}
	void instanceInitFp_choirpadSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec8[l5] = 0;
		}
	}
	void fillFp_choirpadSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec8[0] = (iVec2[1] + iRec8[1]) % 65536;
			table[i1] = std::cos(9.58738e-05f * float(iRec8[0]));
			iVec2[1] = iVec2[0];
			iRec8[1] = iRec8[0];
		}
	}
};
static Fp_choirpadSIG0* newFp_choirpadSIG0() { return (Fp_choirpadSIG0*)new Fp_choirpadSIG0(); }
static void deleteFp_choirpadSIG0(Fp_choirpadSIG0* dsp) { delete dsp; }
class Fp_choirpadSIG1 {
  private:
	int iVec3[2];
	int iRec11[2];
  public:
	int getNumInputsFp_choirpadSIG1() {
		return 0;
	}
	int getNumOutputsFp_choirpadSIG1() {
		return 1;
	}
	void instanceInitFp_choirpadSIG1(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec3[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec11[l9] = 0;
		}
	}
	void fillFp_choirpadSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iVec3[0] = 1;
			iRec11[0] = (iVec3[1] + iRec11[1]) % 65536;
			table[i2] = std::sin(9.58738e-05f * float(iRec11[0]));
			iVec3[1] = iVec3[0];
			iRec11[1] = iRec11[0];
		}
	}
};
static Fp_choirpadSIG1* newFp_choirpadSIG1() { return (Fp_choirpadSIG1*)new Fp_choirpadSIG1(); }
static void deleteFp_choirpadSIG1(Fp_choirpadSIG1* dsp) { delete dsp; }
static float ftbl0Fp_choirpadSIG0[65536];
static float ftbl1Fp_choirpadSIG1[65536];
class Fp_choirpad : public dsp {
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
	int iRec9[2];
	int iRec10[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst7;
	int iRec5[2];
	int iRec6[2];
	int iConst11;
	int iConst12;
	int iRec15[2];
	int iRec16[2];
	int iRec12[2];
	int iRec13[2];
	int iConst16;
	int iConst17;
	int iRec20[2];
	int iRec21[2];
	int iRec17[2];
	int iRec18[2];
	int iConst21;
	int iConst22;
	int iRec25[2];
	int iRec26[2];
	int iRec22[2];
	int iRec23[2];
	int iConst26;
	int iConst27;
	int iRec30[2];
	int iRec31[2];
	int iRec27[2];
	int iRec28[2];
	int iConst31;
	int iConst32;
	int iRec35[2];
	int iRec36[2];
	int iRec32[2];
	int iRec33[2];
	float fConst33;
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider4;
	float fConst34;
	float fRec37[2];
	float fRec38[2];
	float fRec40[2];
	float fRec41[2];
	FAUSTFLOAT fHslider5;
	int iConst38;
	int iConst39;
	int iRec49[2];
	int iRec50[2];
	int iRec46[2];
	int iRec47[2];
	int iConst43;
	int iConst44;
	int iRec54[2];
	int iRec55[2];
	int iRec51[2];
	int iRec52[2];
	int iConst48;
	int iConst49;
	int iRec59[2];
	int iRec60[2];
	int iRec56[2];
	int iRec57[2];
	int iConst53;
	int iConst54;
	int iRec64[2];
	int iRec65[2];
	int iRec61[2];
	int iRec62[2];
	int iConst58;
	int iConst59;
	int iRec69[2];
	int iRec70[2];
	int iRec66[2];
	int iRec67[2];
	int iConst63;
	int iConst64;
	int iRec74[2];
	int iRec75[2];
	int iRec71[2];
	int iRec72[2];
	float fRec43[2];
	float fRec44[2];
	float fRec76[2];
	float fRec77[2];
	float fRec79[2];
	float fRec80[2];
 public:
	Fp_choirpad() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fp_choirpadSIG0* sig0 = newFp_choirpadSIG0();
		sig0->instanceInitFp_choirpadSIG0(sample_rate);
		sig0->fillFp_choirpadSIG0(65536, ftbl0Fp_choirpadSIG0);
		Fp_choirpadSIG1* sig1 = newFp_choirpadSIG1();
		sig1->instanceInitFp_choirpadSIG1(sample_rate);
		sig1->fillFp_choirpadSIG1(65536, ftbl1Fp_choirpadSIG1);
		deleteFp_choirpadSIG0(sig0);
		deleteFp_choirpadSIG1(sig1);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(8482.3f / fConst0, 1.5676547f)));
		float fConst2 = 0.86f / fConst0;
		float fConst3 = 1.0737418e+09f * (fConst2 - std::rint(fConst2));
		float fConst4 = std::floor(fConst3);
		iConst5 = int(16777216.0f * (fConst3 - fConst4));
		iConst6 = int(fConst4);
		fConst7 = 1.0f / fConst0;
		float fConst8 = 0.73f / fConst0;
		float fConst9 = 1.0737418e+09f * (fConst8 - std::rint(fConst8));
		float fConst10 = std::floor(fConst9);
		iConst11 = int(16777216.0f * (fConst9 - fConst10));
		iConst12 = int(fConst10);
		float fConst13 = 0.6f / fConst0;
		float fConst14 = 1.0737418e+09f * (fConst13 - std::rint(fConst13));
		float fConst15 = std::floor(fConst14);
		iConst16 = int(16777216.0f * (fConst14 - fConst15));
		iConst17 = int(fConst15);
		float fConst18 = 0.47f / fConst0;
		float fConst19 = 1.0737418e+09f * (fConst18 - std::rint(fConst18));
		float fConst20 = std::floor(fConst19);
		iConst21 = int(16777216.0f * (fConst19 - fConst20));
		iConst22 = int(fConst20);
		float fConst23 = 0.34f / fConst0;
		float fConst24 = 1.0737418e+09f * (fConst23 - std::rint(fConst23));
		float fConst25 = std::floor(fConst24);
		iConst26 = int(16777216.0f * (fConst24 - fConst25));
		iConst27 = int(fConst25);
		float fConst28 = 0.21f / fConst0;
		float fConst29 = 1.0737418e+09f * (fConst28 - std::rint(fConst28));
		float fConst30 = std::floor(fConst29);
		iConst31 = int(16777216.0f * (fConst29 - fConst30));
		iConst32 = int(fConst30);
		fConst33 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * (fConst1 + 0.11111111f) + 1.0f));
		fConst34 = 3.1415927f / fConst0;
		float fConst35 = 0.93f / fConst0;
		float fConst36 = 1.0737418e+09f * (fConst35 - std::rint(fConst35));
		float fConst37 = std::floor(fConst36);
		iConst38 = int(16777216.0f * (fConst36 - fConst37));
		iConst39 = int(fConst37);
		float fConst40 = 0.8f / fConst0;
		float fConst41 = 1.0737418e+09f * (fConst40 - std::rint(fConst40));
		float fConst42 = std::floor(fConst41);
		iConst43 = int(16777216.0f * (fConst41 - fConst42));
		iConst44 = int(fConst42);
		float fConst45 = 0.67f / fConst0;
		float fConst46 = 1.0737418e+09f * (fConst45 - std::rint(fConst45));
		float fConst47 = std::floor(fConst46);
		iConst48 = int(16777216.0f * (fConst46 - fConst47));
		iConst49 = int(fConst47);
		float fConst50 = 0.54f / fConst0;
		float fConst51 = 1.0737418e+09f * (fConst50 - std::rint(fConst50));
		float fConst52 = std::floor(fConst51);
		iConst53 = int(16777216.0f * (fConst51 - fConst52));
		iConst54 = int(fConst52);
		float fConst55 = 0.41f / fConst0;
		float fConst56 = 1.0737418e+09f * (fConst55 - std::rint(fConst55));
		float fConst57 = std::floor(fConst56);
		iConst58 = int(16777216.0f * (fConst56 - fConst57));
		iConst59 = int(fConst57);
		float fConst60 = 0.28f / fConst0;
		float fConst61 = 1.0737418e+09f * (fConst60 - std::rint(fConst60));
		float fConst62 = std::floor(fConst61);
		iConst63 = int(16777216.0f * (fConst61 - fConst62));
		iConst64 = int(fConst62);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.4f);
		fHslider1 = FAUSTFLOAT(0.8f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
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
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec9[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec10[l7] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec5[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec6[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec15[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec16[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec12[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec13[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec20[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			iRec21[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec17[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec18[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec25[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec26[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iRec22[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			iRec23[l23] = 0;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			iRec30[l24] = 0;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec31[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			iRec27[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			iRec28[l27] = 0;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			iRec35[l28] = 0;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			iRec36[l29] = 0;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			iRec32[l30] = 0;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			iRec33[l31] = 0;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec2[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec3[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec37[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec38[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec40[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec41[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			iRec49[l38] = 0;
		}
		for (int l39 = 0; l39 < 2; l39 = l39 + 1) {
			iRec50[l39] = 0;
		}
		for (int l40 = 0; l40 < 2; l40 = l40 + 1) {
			iRec46[l40] = 0;
		}
		for (int l41 = 0; l41 < 2; l41 = l41 + 1) {
			iRec47[l41] = 0;
		}
		for (int l42 = 0; l42 < 2; l42 = l42 + 1) {
			iRec54[l42] = 0;
		}
		for (int l43 = 0; l43 < 2; l43 = l43 + 1) {
			iRec55[l43] = 0;
		}
		for (int l44 = 0; l44 < 2; l44 = l44 + 1) {
			iRec51[l44] = 0;
		}
		for (int l45 = 0; l45 < 2; l45 = l45 + 1) {
			iRec52[l45] = 0;
		}
		for (int l46 = 0; l46 < 2; l46 = l46 + 1) {
			iRec59[l46] = 0;
		}
		for (int l47 = 0; l47 < 2; l47 = l47 + 1) {
			iRec60[l47] = 0;
		}
		for (int l48 = 0; l48 < 2; l48 = l48 + 1) {
			iRec56[l48] = 0;
		}
		for (int l49 = 0; l49 < 2; l49 = l49 + 1) {
			iRec57[l49] = 0;
		}
		for (int l50 = 0; l50 < 2; l50 = l50 + 1) {
			iRec64[l50] = 0;
		}
		for (int l51 = 0; l51 < 2; l51 = l51 + 1) {
			iRec65[l51] = 0;
		}
		for (int l52 = 0; l52 < 2; l52 = l52 + 1) {
			iRec61[l52] = 0;
		}
		for (int l53 = 0; l53 < 2; l53 = l53 + 1) {
			iRec62[l53] = 0;
		}
		for (int l54 = 0; l54 < 2; l54 = l54 + 1) {
			iRec69[l54] = 0;
		}
		for (int l55 = 0; l55 < 2; l55 = l55 + 1) {
			iRec70[l55] = 0;
		}
		for (int l56 = 0; l56 < 2; l56 = l56 + 1) {
			iRec66[l56] = 0;
		}
		for (int l57 = 0; l57 < 2; l57 = l57 + 1) {
			iRec67[l57] = 0;
		}
		for (int l58 = 0; l58 < 2; l58 = l58 + 1) {
			iRec74[l58] = 0;
		}
		for (int l59 = 0; l59 < 2; l59 = l59 + 1) {
			iRec75[l59] = 0;
		}
		for (int l60 = 0; l60 < 2; l60 = l60 + 1) {
			iRec71[l60] = 0;
		}
		for (int l61 = 0; l61 < 2; l61 = l61 + 1) {
			iRec72[l61] = 0;
		}
		for (int l62 = 0; l62 < 2; l62 = l62 + 1) {
			fRec43[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = l63 + 1) {
			fRec44[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = l64 + 1) {
			fRec76[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = l65 + 1) {
			fRec77[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = l66 + 1) {
			fRec79[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = l67 + 1) {
			fRec80[l67] = 0.0f;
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
	virtual Fp_choirpad* clone() {
		return new Fp_choirpad();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Crowd", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.02f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00498f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(1.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.00795f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->addHorizontalSlider("Vowel", &fHslider4, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow5 = 0.0035f * float(fHslider2);
		float fSlow6 = float(fHslider3);
		float fSlow7 = float(fHslider4);
		float fSlow8 = std::tan(std::max<float>(0.0f, std::min<float>(fConst34 * (9e+02f * fSlow7 + 1.15e+03f), 1.5676547f)));
		float fSlow9 = fSlow8 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow8 * (fSlow8 + 0.125f) + 1.0f));
		float fSlow10 = std::tan(std::max<float>(0.0f, std::min<float>(fConst34 * (7.2e+02f - 4e+02f * fSlow7), 1.5676547f)));
		float fSlow11 = fSlow10 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow10 * (fSlow10 + 0.16666667f) + 1.0f));
		float fSlow12 = 2.6f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0])));
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iConst5 + iRec10[1];
			iRec9[0] = ((iTemp1) ? 0 : (iConst6 + iRec9[1] + (iTemp2 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			int iTemp3 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec9[0] >> 6)), 65535));
			float fTemp4 = std::fabs(fSlow6 * (fSlow5 * (0.7086698f * ftbl1Fp_choirpadSIG1[iTemp3] - 0.7055403f * ftbl0Fp_choirpadSIG0[iTemp3]) + 1.0f));
			float fTemp5 = fConst7 * fTemp4;
			float fTemp6 = 1.0737418e+09f * (fTemp5 - std::floor(fTemp5));
			float fTemp7 = std::floor(fTemp6);
			int iTemp8 = iRec6[1] + int(16777216.0f * (fTemp6 - fTemp7));
			int iTemp9 = iRec5[1] + int(fTemp7) + (iTemp8 >> 24);
			iRec5[0] = iTemp9 & 1073741823;
			iRec6[0] = iTemp8 & 16777215;
			int iRec7 = iTemp9;
			float fTemp10 = float(iRec7 & 1073741823);
			int iTemp11 = iConst11 + iRec16[1];
			iRec15[0] = ((iTemp1) ? 0 : (iConst12 + iRec15[1] + (iTemp11 >> 24)) & 1073741823);
			iRec16[0] = ((iTemp1) ? 0 : iTemp11 & 16777215);
			int iTemp12 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec15[0] >> 6)), 65535));
			float fTemp13 = std::fabs(fSlow6 * (1.0f - fSlow5 * (0.30733287f * ftbl1Fp_choirpadSIG1[iTemp12] + 0.9516021f * ftbl0Fp_choirpadSIG0[iTemp12])));
			float fTemp14 = fConst7 * fTemp13;
			float fTemp15 = 1.0737418e+09f * (fTemp14 - std::floor(fTemp14));
			float fTemp16 = std::floor(fTemp15);
			int iTemp17 = iRec13[1] + int(16777216.0f * (fTemp15 - fTemp16));
			int iTemp18 = iRec12[1] + int(fTemp16) + (iTemp17 >> 24);
			iRec12[0] = iTemp18 & 1073741823;
			iRec13[0] = iTemp17 & 16777215;
			int iRec14 = iTemp18;
			float fTemp19 = float(iRec14 & 1073741823);
			int iTemp20 = iConst16 + iRec21[1];
			iRec20[0] = ((iTemp1) ? 0 : (iConst17 + iRec20[1] + (iTemp20 >> 24)) & 1073741823);
			iRec21[0] = ((iTemp1) ? 0 : iTemp20 & 16777215);
			int iTemp21 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec20[0] >> 6)), 65535));
			float fTemp22 = std::fabs(fSlow6 * (1.0f - fSlow5 * (0.98747975f * ftbl1Fp_choirpadSIG1[iTemp21] + 0.15774569f * ftbl0Fp_choirpadSIG0[iTemp21])));
			float fTemp23 = fConst7 * fTemp22;
			float fTemp24 = 1.0737418e+09f * (fTemp23 - std::floor(fTemp23));
			float fTemp25 = std::floor(fTemp24);
			int iTemp26 = iRec18[1] + int(16777216.0f * (fTemp24 - fTemp25));
			int iTemp27 = iRec17[1] + int(fTemp25) + (iTemp26 >> 24);
			iRec17[0] = iTemp27 & 1073741823;
			iRec18[0] = iTemp26 & 16777215;
			int iRec19 = iTemp27;
			float fTemp28 = float(iRec19 & 1073741823);
			int iTemp29 = iConst21 + iRec26[1];
			iRec25[0] = ((iTemp1) ? 0 : (iConst22 + iRec25[1] + (iTemp29 >> 24)) & 1073741823);
			iRec26[0] = ((iTemp1) ? 0 : iTemp29 & 16777215);
			int iTemp30 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec25[0] >> 6)), 65535));
			float fTemp31 = std::fabs(fSlow6 * (fSlow5 * (0.8084964f * ftbl0Fp_choirpadSIG0[iTemp30] - 0.5885011f * ftbl1Fp_choirpadSIG1[iTemp30]) + 1.0f));
			float fTemp32 = fConst7 * fTemp31;
			float fTemp33 = 1.0737418e+09f * (fTemp32 - std::floor(fTemp32));
			float fTemp34 = std::floor(fTemp33);
			int iTemp35 = iRec23[1] + int(16777216.0f * (fTemp33 - fTemp34));
			int iTemp36 = iRec22[1] + int(fTemp34) + (iTemp35 >> 24);
			iRec22[0] = iTemp36 & 1073741823;
			iRec23[0] = iTemp35 & 16777215;
			int iRec24 = iTemp36;
			float fTemp37 = float(iRec24 & 1073741823);
			int iTemp38 = iConst26 + iRec31[1];
			iRec30[0] = ((iTemp1) ? 0 : (iConst27 + iRec30[1] + (iTemp38 >> 24)) & 1073741823);
			iRec31[0] = ((iTemp1) ? 0 : iTemp38 & 16777215);
			int iTemp39 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec30[0] >> 6)), 65535));
			float fTemp40 = std::fabs(fSlow6 * (fSlow5 * (0.45359612f * ftbl1Fp_choirpadSIG1[iTemp39] + 0.89120734f * ftbl0Fp_choirpadSIG0[iTemp39]) + 1.0f));
			float fTemp41 = fConst7 * fTemp40;
			float fTemp42 = 1.0737418e+09f * (fTemp41 - std::floor(fTemp41));
			float fTemp43 = std::floor(fTemp42);
			int iTemp44 = iRec28[1] + int(16777216.0f * (fTemp42 - fTemp43));
			int iTemp45 = iRec27[1] + int(fTemp43) + (iTemp44 >> 24);
			iRec27[0] = iTemp45 & 1073741823;
			iRec28[0] = iTemp44 & 16777215;
			int iRec29 = iTemp45;
			float fTemp46 = float(iRec29 & 1073741823);
			int iTemp47 = iConst31 + iRec36[1];
			iRec35[0] = ((iTemp1) ? 0 : (iConst32 + iRec35[1] + (iTemp47 >> 24)) & 1073741823);
			iRec36[0] = ((iTemp1) ? 0 : iTemp47 & 16777215);
			float fTemp48 = std::fabs(fSlow6 * (fSlow5 * ftbl1Fp_choirpadSIG1[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec35[0] >> 6)), 65535))] + 1.0f));
			float fTemp49 = fConst7 * fTemp48;
			float fTemp50 = 1.0737418e+09f * (fTemp49 - std::floor(fTemp49));
			float fTemp51 = std::floor(fTemp50);
			int iTemp52 = iRec33[1] + int(16777216.0f * (fTemp50 - fTemp51));
			int iTemp53 = iRec32[1] + int(fTemp51) + (iTemp52 >> 24);
			iRec32[0] = iTemp53 & 1073741823;
			iRec33[0] = iTemp52 & 16777215;
			int iRec34 = iTemp53;
			float fTemp54 = float(iRec34 & 1073741823);
			float fTemp55 = 0.17f * (fConst7 * (fTemp4 + fTemp22 + fTemp48 + fTemp40 + fTemp31 + fTemp13) + 2.0f * (1.0f - (((iRec34 > 1073741823) ? 9.313226e-10f * fTemp54 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp48)) + 1.0f : 9.313226e-10f * fTemp54) + ((iRec29 > 1073741823) ? 9.313226e-10f * fTemp46 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp40)) + 1.0f : 9.313226e-10f * fTemp46)) + (1.0f - (((iRec24 > 1073741823) ? 9.313226e-10f * fTemp37 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp31)) + 1.0f : 9.313226e-10f * fTemp37) + ((iRec19 > 1073741823) ? 9.313226e-10f * fTemp28 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp22)) + 1.0f : 9.313226e-10f * fTemp28))) + (1.0f - (((iRec14 > 1073741823) ? 9.313226e-10f * fTemp19 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp13)) + 1.0f : 9.313226e-10f * fTemp19) + ((iRec7 > 1073741823) ? 9.313226e-10f * fTemp10 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp4)) + 1.0f : 9.313226e-10f * fTemp10)))));
			float fTemp56 = fRec2[1] - fConst33 * (fRec3[1] + fTemp55 + 0.11111111f * fRec2[1] + fConst1 * fRec2[1]);
			fRec2[0] = 2.0f * fTemp56 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fConst1 * fTemp56) - fRec3[1];
			float fRec4 = 0.3f * fTemp56;
			float fTemp57 = fRec37[1] - fSlow9 * (fRec38[1] + fTemp55 + 0.125f * fRec37[1] + fSlow8 * fRec37[1]);
			fRec37[0] = 2.0f * fTemp57 - fRec37[1];
			fRec38[0] = 2.0f * (fRec38[1] + fSlow8 * fTemp57) - fRec38[1];
			float fRec39 = 0.6f * fTemp57;
			float fTemp58 = fRec40[1] - fSlow11 * (fRec41[1] + fTemp55 + 0.16666667f * fRec40[1] + fSlow10 * fRec40[1]);
			fRec40[0] = 2.0f * fTemp58 - fRec40[1];
			fRec41[0] = 2.0f * (fRec41[1] + fSlow10 * fTemp58) - fRec41[1];
			float fRec42 = fTemp58;
			output0[i0] = FAUSTFLOAT(fSlow12 * (fRec42 + fRec39 + fRec4) * fTemp0);
			int iTemp59 = iConst38 + iRec50[1];
			iRec49[0] = ((iTemp1) ? 0 : (iConst39 + iRec49[1] + (iTemp59 >> 24)) & 1073741823);
			iRec50[0] = ((iTemp1) ? 0 : iTemp59 & 16777215);
			int iTemp60 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec49[0] >> 6)), 65535));
			float fTemp61 = std::fabs(fSlow6 * (fSlow5 * (0.7086698f * ftbl1Fp_choirpadSIG1[iTemp60] - 0.7055403f * ftbl0Fp_choirpadSIG0[iTemp60]) + 1.0f));
			float fTemp62 = fConst7 * fTemp61;
			float fTemp63 = 1.0737418e+09f * (fTemp62 - std::floor(fTemp62));
			float fTemp64 = std::floor(fTemp63);
			int iTemp65 = iRec47[1] + int(16777216.0f * (fTemp63 - fTemp64));
			int iTemp66 = iRec46[1] + int(fTemp64) + (iTemp65 >> 24);
			iRec46[0] = iTemp66 & 1073741823;
			iRec47[0] = iTemp65 & 16777215;
			int iRec48 = iTemp66;
			float fTemp67 = float(iRec48 & 1073741823);
			int iTemp68 = iConst43 + iRec55[1];
			iRec54[0] = ((iTemp1) ? 0 : (iConst44 + iRec54[1] + (iTemp68 >> 24)) & 1073741823);
			iRec55[0] = ((iTemp1) ? 0 : iTemp68 & 16777215);
			int iTemp69 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec54[0] >> 6)), 65535));
			float fTemp70 = std::fabs(fSlow6 * (1.0f - fSlow5 * (0.30733287f * ftbl1Fp_choirpadSIG1[iTemp69] + 0.9516021f * ftbl0Fp_choirpadSIG0[iTemp69])));
			float fTemp71 = fConst7 * fTemp70;
			float fTemp72 = 1.0737418e+09f * (fTemp71 - std::floor(fTemp71));
			float fTemp73 = std::floor(fTemp72);
			int iTemp74 = iRec52[1] + int(16777216.0f * (fTemp72 - fTemp73));
			int iTemp75 = iRec51[1] + int(fTemp73) + (iTemp74 >> 24);
			iRec51[0] = iTemp75 & 1073741823;
			iRec52[0] = iTemp74 & 16777215;
			int iRec53 = iTemp75;
			float fTemp76 = float(iRec53 & 1073741823);
			int iTemp77 = iConst48 + iRec60[1];
			iRec59[0] = ((iTemp1) ? 0 : (iConst49 + iRec59[1] + (iTemp77 >> 24)) & 1073741823);
			iRec60[0] = ((iTemp1) ? 0 : iTemp77 & 16777215);
			int iTemp78 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec59[0] >> 6)), 65535));
			float fTemp79 = std::fabs(fSlow6 * (1.0f - fSlow5 * (0.98747975f * ftbl1Fp_choirpadSIG1[iTemp78] + 0.15774569f * ftbl0Fp_choirpadSIG0[iTemp78])));
			float fTemp80 = fConst7 * fTemp79;
			float fTemp81 = 1.0737418e+09f * (fTemp80 - std::floor(fTemp80));
			float fTemp82 = std::floor(fTemp81);
			int iTemp83 = iRec57[1] + int(16777216.0f * (fTemp81 - fTemp82));
			int iTemp84 = iRec56[1] + int(fTemp82) + (iTemp83 >> 24);
			iRec56[0] = iTemp84 & 1073741823;
			iRec57[0] = iTemp83 & 16777215;
			int iRec58 = iTemp84;
			float fTemp85 = float(iRec58 & 1073741823);
			int iTemp86 = iConst53 + iRec65[1];
			iRec64[0] = ((iTemp1) ? 0 : (iConst54 + iRec64[1] + (iTemp86 >> 24)) & 1073741823);
			iRec65[0] = ((iTemp1) ? 0 : iTemp86 & 16777215);
			int iTemp87 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec64[0] >> 6)), 65535));
			float fTemp88 = std::fabs(fSlow6 * (fSlow5 * (0.8084964f * ftbl0Fp_choirpadSIG0[iTemp87] - 0.5885011f * ftbl1Fp_choirpadSIG1[iTemp87]) + 1.0f));
			float fTemp89 = fConst7 * fTemp88;
			float fTemp90 = 1.0737418e+09f * (fTemp89 - std::floor(fTemp89));
			float fTemp91 = std::floor(fTemp90);
			int iTemp92 = iRec62[1] + int(16777216.0f * (fTemp90 - fTemp91));
			int iTemp93 = iRec61[1] + int(fTemp91) + (iTemp92 >> 24);
			iRec61[0] = iTemp93 & 1073741823;
			iRec62[0] = iTemp92 & 16777215;
			int iRec63 = iTemp93;
			float fTemp94 = float(iRec63 & 1073741823);
			int iTemp95 = iConst58 + iRec70[1];
			iRec69[0] = ((iTemp1) ? 0 : (iConst59 + iRec69[1] + (iTemp95 >> 24)) & 1073741823);
			iRec70[0] = ((iTemp1) ? 0 : iTemp95 & 16777215);
			int iTemp96 = std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec69[0] >> 6)), 65535));
			float fTemp97 = std::fabs(fSlow6 * (fSlow5 * (0.45359612f * ftbl1Fp_choirpadSIG1[iTemp96] + 0.89120734f * ftbl0Fp_choirpadSIG0[iTemp96]) + 1.0f));
			float fTemp98 = fConst7 * fTemp97;
			float fTemp99 = 1.0737418e+09f * (fTemp98 - std::floor(fTemp98));
			float fTemp100 = std::floor(fTemp99);
			int iTemp101 = iRec67[1] + int(16777216.0f * (fTemp99 - fTemp100));
			int iTemp102 = iRec66[1] + int(fTemp100) + (iTemp101 >> 24);
			iRec66[0] = iTemp102 & 1073741823;
			iRec67[0] = iTemp101 & 16777215;
			int iRec68 = iTemp102;
			float fTemp103 = float(iRec68 & 1073741823);
			int iTemp104 = iConst63 + iRec75[1];
			iRec74[0] = ((iTemp1) ? 0 : (iConst64 + iRec74[1] + (iTemp104 >> 24)) & 1073741823);
			iRec75[0] = ((iTemp1) ? 0 : iTemp104 & 16777215);
			float fTemp105 = std::fabs(fSlow6 * (fSlow5 * ftbl1Fp_choirpadSIG1[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec74[0] >> 6)), 65535))] + 1.0f));
			float fTemp106 = fConst7 * fTemp105;
			float fTemp107 = 1.0737418e+09f * (fTemp106 - std::floor(fTemp106));
			float fTemp108 = std::floor(fTemp107);
			int iTemp109 = iRec72[1] + int(16777216.0f * (fTemp107 - fTemp108));
			int iTemp110 = iRec71[1] + int(fTemp108) + (iTemp109 >> 24);
			iRec71[0] = iTemp110 & 1073741823;
			iRec72[0] = iTemp109 & 16777215;
			int iRec73 = iTemp110;
			float fTemp111 = float(iRec73 & 1073741823);
			float fTemp112 = 0.17f * (fConst7 * (fTemp61 + fTemp79 + fTemp105 + fTemp97 + fTemp88 + fTemp70) + 2.0f * (1.0f - (((iRec73 > 1073741823) ? 9.313226e-10f * fTemp111 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp105)) + 1.0f : 9.313226e-10f * fTemp111) + ((iRec68 > 1073741823) ? 9.313226e-10f * fTemp103 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp97)) + 1.0f : 9.313226e-10f * fTemp103)) + (1.0f - (((iRec63 > 1073741823) ? 9.313226e-10f * fTemp94 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp88)) + 1.0f : 9.313226e-10f * fTemp94) + ((iRec58 > 1073741823) ? 9.313226e-10f * fTemp85 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp79)) + 1.0f : 9.313226e-10f * fTemp85))) + (1.0f - (((iRec53 > 1073741823) ? 9.313226e-10f * fTemp76 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp70)) + 1.0f : 9.313226e-10f * fTemp76) + ((iRec48 > 1073741823) ? 9.313226e-10f * fTemp67 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp61)) + 1.0f : 9.313226e-10f * fTemp67)))));
			float fTemp113 = fRec43[1] - fConst33 * (fRec44[1] + fTemp112 + 0.11111111f * fRec43[1] + fConst1 * fRec43[1]);
			fRec43[0] = 2.0f * fTemp113 - fRec43[1];
			fRec44[0] = 2.0f * (fRec44[1] + fConst1 * fTemp113) - fRec44[1];
			float fRec45 = 0.3f * fTemp113;
			float fTemp114 = fRec76[1] - fSlow9 * (fRec77[1] + fTemp112 + 0.125f * fRec76[1] + fSlow8 * fRec76[1]);
			fRec76[0] = 2.0f * fTemp114 - fRec76[1];
			fRec77[0] = 2.0f * (fRec77[1] + fSlow8 * fTemp114) - fRec77[1];
			float fRec78 = 0.6f * fTemp114;
			float fTemp115 = fRec79[1] - fSlow11 * (fRec80[1] + fTemp112 + 0.16666667f * fRec79[1] + fSlow10 * fRec79[1]);
			fRec79[0] = 2.0f * fTemp115 - fRec79[1];
			fRec80[0] = 2.0f * (fRec80[1] + fSlow10 * fTemp115) - fRec80[1];
			float fRec81 = fTemp115;
			output1[i0] = FAUSTFLOAT(fSlow12 * (fRec81 + fRec78 + fRec45) * fTemp0);
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			iRec15[1] = iRec15[0];
			iRec16[1] = iRec16[0];
			iRec12[1] = iRec12[0];
			iRec13[1] = iRec13[0];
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
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec40[1] = fRec40[0];
			fRec41[1] = fRec41[0];
			iRec49[1] = iRec49[0];
			iRec50[1] = iRec50[0];
			iRec46[1] = iRec46[0];
			iRec47[1] = iRec47[0];
			iRec54[1] = iRec54[0];
			iRec55[1] = iRec55[0];
			iRec51[1] = iRec51[0];
			iRec52[1] = iRec52[0];
			iRec59[1] = iRec59[0];
			iRec60[1] = iRec60[0];
			iRec56[1] = iRec56[0];
			iRec57[1] = iRec57[0];
			iRec64[1] = iRec64[0];
			iRec65[1] = iRec65[0];
			iRec61[1] = iRec61[0];
			iRec62[1] = iRec62[0];
			iRec69[1] = iRec69[0];
			iRec70[1] = iRec70[0];
			iRec66[1] = iRec66[0];
			iRec67[1] = iRec67[0];
			iRec74[1] = iRec74[0];
			iRec75[1] = iRec75[0];
			iRec71[1] = iRec71[0];
			iRec72[1] = iRec72[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
			fRec76[1] = fRec76[0];
			fRec77[1] = fRec77[0];
			fRec79[1] = fRec79[0];
			fRec80[1] = fRec80[0];
		}
	}
};
dsp* makeFp_choirpad()    { return new Fp_choirpad(); }

/* link with : "" */
class Fp_glass : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fRec1[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst1;
	FAUSTFLOAT fHslider3;
	int iRec5[2];
	float fRec2[2];
	float fRec3[2];
	float fRec7[2];
	float fRec8[2];
	float fRec10[2];
	float fRec11[2];
	float fRec13[2];
	float fRec14[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fRec16[2];
	float fRec17[2];
	float fRec19[2];
	float fRec20[2];
	float fRec22[2];
	float fRec23[2];
	float fRec25[2];
	float fRec26[2];
 public:
	Fp_glass() {}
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
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(1.6f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(0.8f);
		fHslider5 = FAUSTFLOAT(9.0f);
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
			fRec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec7[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec8[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec10[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec11[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec13[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec14[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec16[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec17[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec19[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec20[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec22[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec23[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec25[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec26[l19] = 0.0f;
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
	virtual Fp_glass* clone() {
		return new Fp_glass();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Focus", &fHslider3, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(0.88f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.02f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00498f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(1.6f), FAUSTFLOAT(0.05f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.00895f));
		ui_interface->declare(&fHslider5, "4", "");
		ui_interface->addHorizontalSlider("Pressure", &fHslider5, FAUSTFLOAT(9.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(0.018f));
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
		float fSlow4 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider1));
		float fSlow5 = float(fHslider2);
		float fSlow6 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(1.8e+04f, 6.63f * fSlow5), 1.5676547f)));
		float fSlow7 = 1.0f / float(fHslider3);
		float fSlow8 = std::max<float>(std::fabs(fSlow7), 1.0f);
		float fSlow9 = fSlow8 * fSlow6;
		float fSlow10 = 1.0f / fSlow8;
		float fSlow11 = fSlow9 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow6 * (fSlow7 + fSlow6) + 1.0f));
		float fSlow12 = 0.1724138f / fSlow8;
		float fSlow13 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(1.8e+04f, 4.25f * fSlow5), 1.5676547f)));
		float fSlow14 = fSlow8 * fSlow13;
		float fSlow15 = fSlow14 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow13 * (fSlow7 + fSlow13) + 1.0f));
		float fSlow16 = 0.23809524f / fSlow8;
		float fSlow17 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(1.8e+04f, 2.32f * fSlow5), 1.5676547f)));
		float fSlow18 = fSlow8 * fSlow17;
		float fSlow19 = fSlow18 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow17 * (fSlow7 + fSlow17) + 1.0f));
		float fSlow20 = 0.3846154f / fSlow8;
		float fSlow21 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(1.8e+04f, fSlow5), 1.5676547f)));
		float fSlow22 = fSlow8 * fSlow21;
		float fSlow23 = fSlow22 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow21 * (fSlow7 + fSlow21) + 1.0f));
		float fSlow24 = float(fHslider5) * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec0[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0])));
			int iTemp1 = 1103515245 * (iRec5[1] + 12345);
			iRec5[0] = 1103515245 * (iTemp1 + 12345);
			int iRec6 = iTemp1;
			float fTemp2 = 4.656613e-10f * float(iRec5[0]);
			float fTemp3 = fRec2[1] + fSlow11 * (fTemp2 - fSlow10 * (fSlow7 * fRec2[1] + fSlow10 * (fSlow9 * fRec2[1] + fRec3[1])));
			fRec2[0] = 2.0f * fTemp3 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fSlow9 * fTemp3) - fRec3[1];
			float fRec4 = fSlow12 * fTemp3;
			float fTemp4 = fRec7[1] + fSlow15 * (fTemp2 - fSlow10 * (fSlow7 * fRec7[1] + fSlow10 * (fSlow14 * fRec7[1] + fRec8[1])));
			fRec7[0] = 2.0f * fTemp4 - fRec7[1];
			fRec8[0] = 2.0f * (fRec8[1] + fSlow14 * fTemp4) - fRec8[1];
			float fRec9 = fSlow16 * fTemp4;
			float fTemp5 = fRec10[1] + fSlow19 * (fTemp2 - fSlow10 * (fSlow7 * fRec10[1] + fSlow10 * (fSlow18 * fRec10[1] + fRec11[1])));
			fRec10[0] = 2.0f * fTemp5 - fRec10[1];
			fRec11[0] = 2.0f * (fRec11[1] + fSlow18 * fTemp5) - fRec11[1];
			float fRec12 = fSlow20 * fTemp5;
			float fTemp6 = fRec13[1] + fSlow23 * (fTemp2 - fSlow10 * (fSlow7 * fRec13[1] + fSlow10 * (fSlow22 * fRec13[1] + fRec14[1])));
			fRec13[0] = 2.0f * fTemp6 - fRec13[1];
			fRec14[0] = 2.0f * (fRec14[1] + fSlow22 * fTemp6) - fRec14[1];
			float fRec15 = fSlow10 * fTemp6;
			output0[i0] = FAUSTFLOAT(tanhf(fSlow24 * (fRec15 + fRec12 + fRec9 + fRec4) * fTemp0));
			float fTemp7 = 4.656613e-10f * float(iRec6);
			float fTemp8 = fRec16[1] + fSlow11 * (fTemp7 - fSlow10 * (fSlow7 * fRec16[1] + fSlow10 * (fSlow9 * fRec16[1] + fRec17[1])));
			fRec16[0] = 2.0f * fTemp8 - fRec16[1];
			fRec17[0] = 2.0f * (fRec17[1] + fSlow9 * fTemp8) - fRec17[1];
			float fRec18 = fSlow12 * fTemp8;
			float fTemp9 = fRec19[1] + fSlow15 * (fTemp7 - fSlow10 * (fSlow7 * fRec19[1] + fSlow10 * (fSlow14 * fRec19[1] + fRec20[1])));
			fRec19[0] = 2.0f * fTemp9 - fRec19[1];
			fRec20[0] = 2.0f * (fRec20[1] + fSlow14 * fTemp9) - fRec20[1];
			float fRec21 = fSlow16 * fTemp9;
			float fTemp10 = fRec22[1] + fSlow19 * (fTemp7 - fSlow10 * (fSlow7 * fRec22[1] + fSlow10 * (fSlow18 * fRec22[1] + fRec23[1])));
			fRec22[0] = 2.0f * fTemp10 - fRec22[1];
			fRec23[0] = 2.0f * (fRec23[1] + fSlow18 * fTemp10) - fRec23[1];
			float fRec24 = fSlow20 * fTemp10;
			float fTemp11 = fRec25[1] + fSlow23 * (fTemp7 - fSlow10 * (fSlow7 * fRec25[1] + fSlow10 * (fSlow22 * fRec25[1] + fRec26[1])));
			fRec25[0] = 2.0f * fTemp11 - fRec25[1];
			fRec26[0] = 2.0f * (fRec26[1] + fSlow22 * fTemp11) - fRec26[1];
			float fRec27 = fSlow10 * fTemp11;
			output1[i0] = FAUSTFLOAT(tanhf(fSlow24 * (fRec27 + fRec24 + fRec21 + fRec18) * fTemp0));
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
		}
	}
};
dsp* makeFp_glass()    { return new Fp_glass(); }
