// Made by tools/more/build_faust.py. Change the .def files instead.
#include "faust.h"
#include "stk/bass.h"
#include "stk/harpsichord.h"
#include "stk/modalBar.h"
#include "stk/piano.h"
#define RESTRICT

/* link with : "" */
class Fk_melodySIG0 {
  private:
	int iVec3[2];
	int iRec12[2];
  public:
	int getNumInputsFk_melodySIG0() {
		return 0;
	}
	int getNumOutputsFk_melodySIG0() {
		return 1;
	}
	void instanceInitFk_melodySIG0(int sample_rate) {
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iVec3[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec12[l12] = 0;
		}
	}
	void fillFk_melodySIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec3[0] = 1;
			iRec12[0] = (iVec3[1] + iRec12[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec12[0]));
			iVec3[1] = iVec3[0];
			iRec12[1] = iRec12[0];
		}
	}
};
static Fk_melodySIG0* newFk_melodySIG0() { return (Fk_melodySIG0*)new Fk_melodySIG0(); }
static void deleteFk_melodySIG0(Fk_melodySIG0* dsp) { delete dsp; }
static float Fk_melody_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Fk_melodySIG0[65536];
class Fk_melody : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	int fSampleRate;
	float fConst1;
	float fRec0[2];
	int iVec2[2];
	float fRec1[2];
	int iRec2[2];
	float fConst2;
	float fRec3[2];
	float fConst3;
	FAUSTFLOAT fHslider0;
	float fConst4;
	float fConst5;
	float fConst6;
	float fConst7;
	int iRec11[2];
	float fRec10[4];
	FAUSTFLOAT fHslider1;
	float fConst8;
	float fRec7[2];
	float fRec8[2];
	FAUSTFLOAT fHslider2;
	float fConst9;
	float fConst10;
	float fConst12;
	float fConst13;
	float fRec19[2];
	float fRec20[2];
	float fRec18[2];
	float fConst14;
	float fConst15;
	float fRec15[2];
	float fConst16;
	float fRec16[2];
	int iConst20;
	int iConst21;
	int iRec21[2];
	int iRec22[2];
	int iConst25;
	int iConst26;
	int iRec23[2];
	int iRec24[2];
	FAUSTFLOAT fHslider3;
	float fConst27;
	int iRec13[2];
	int iRec14[2];
	float fConst28;
	int iRec26[2];
	int iRec27[2];
	float fVec4[2];
	int IOTA0;
	float fVec5[4096];
	float fConst29;
	float fConst30;
	float fConst31;
	float fRec25[2];
	float fConst32;
	float fRec4[2];
	float fRec5[2];
	FAUSTFLOAT fHslider4;
 public:
	Fk_melody() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fk_melodySIG0* sig0 = newFk_melodySIG0();
		sig0->instanceInitFk_melodySIG0(sample_rate);
		sig0->fillFk_melodySIG0(65536, ftbl0Fk_melodySIG0);
		deleteFk_melodySIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = std::exp(-(0.125f / fConst0));
		fConst2 = 1.0f / std::max<float>(1.0f, 0.12f * fConst0);
		fConst3 = 1.0f / std::max<float>(1.0f, 0.03f * fConst0);
		fConst4 = 3.1415927f / fConst0;
		fConst5 = 2.0f * fConst0;
		fConst6 = 2.0f * fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(565.4867f / fConst0, 1.5676547f)));
		fConst7 = 0.5f / fConst0;
		fConst8 = 6.2831855f / fConst0;
		fConst9 = std::tan(std::max<float>(0.0f, std::min<float>(9.424778f / fConst0, 1.5676547f)));
		fConst10 = fConst9 + 1.4142135f;
		float fConst11 = 18.849556f / fConst0;
		fConst12 = std::cos(fConst11);
		fConst13 = std::sin(fConst11);
		fConst14 = fConst9 * std::min<float>(3.4028235e+38f, 1.0f / (fConst9 * fConst10 + 1.0f));
		fConst15 = 2.0f * fConst14;
		fConst16 = 2.0f * fConst9;
		float fConst17 = 0.7f / fConst0;
		float fConst18 = 1.0737418e+09f * (fConst17 - std::rint(fConst17));
		float fConst19 = std::floor(fConst18);
		iConst20 = int(16777216.0f * (fConst18 - fConst19));
		iConst21 = int(fConst19);
		float fConst22 = 5.9f / fConst0;
		float fConst23 = 1.0737418e+09f * (fConst22 - std::rint(fConst22));
		float fConst24 = std::floor(fConst23);
		iConst25 = int(16777216.0f * (fConst23 - fConst24));
		iConst26 = int(fConst24);
		fConst27 = 2.0f / fConst0;
		fConst28 = 1.0f / fConst0;
		fConst29 = 0.5f * fConst0;
		fConst30 = 0.25f * fConst0;
		fConst31 = 1.0f - 48.0f / fConst0;
		fConst32 = 4.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(3e+03f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.6f);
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
			fRec0[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iVec2[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec11[l7] = 0;
		}
		for (int l8 = 0; l8 < 4; l8 = l8 + 1) {
			fRec10[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec7[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec8[l10] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec19[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec20[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec18[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec15[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec16[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			iRec21[l18] = 0;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			iRec22[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			iRec23[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			iRec24[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			iRec13[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			iRec14[l23] = 0;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			iRec26[l24] = 0;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			iRec27[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = l26 + 1) {
			fVec4[l26] = 0.0f;
		}
		IOTA0 = 0;
		for (int l27 = 0; l27 < 4096; l27 = l27 + 1) {
			fVec5[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec25[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec4[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec5[l30] = 0.0f;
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
	virtual Fk_melody* clone() {
		return new Fk_melody();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Breath", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Tone", &fHslider0, FAUSTFLOAT(3e+03f), FAUSTFLOAT(9e+02f), FAUSTFLOAT(7e+03f), FAUSTFLOAT(6.1f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Wow", &fHslider3, FAUSTFLOAT(0.004f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.02f), FAUSTFLOAT(2e-05f));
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
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * float(fHslider0), 1.5676547f)));
		float fSlow4 = fConst5 * fSlow3;
		float fSlow5 = std::sqrt(fConst5 * fSlow3 * std::min<float>(fSlow4, fConst6));
		float fSlow6 = Fk_melody_faustpower2_f(fSlow5);
		float fSlow7 = std::max<float>(std::max<float>(0.0f, fSlow4 - fSlow6 / std::max<float>(fSlow4, 1.1754944e-38f)), 0.0005f * fSlow5);
		float fSlow8 = fSlow7 + fConst7 * fSlow6;
		float fSlow9 = float(fHslider1);
		float fSlow10 = std::tan(std::max<float>(0.0f, std::min<float>(fConst8 * fSlow9, 1.5676547f)));
		float fSlow11 = -0.25f - fSlow10;
		float fSlow12 = fSlow10 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow10 * (fSlow10 + 0.25f) + 1.0f));
		float fSlow13 = float(fHslider2);
		float fSlow14 = float(fHslider3);
		float fSlow15 = fConst27 * fSlow9;
		float fSlow16 = fConst32 * fSlow9;
		float fSlow17 = std::max<float>(1.1754944e-38f, std::max<float>(fSlow5, fSlow7));
		float fSlow18 = 1.0f / fSlow17;
		float fSlow19 = fConst7 * fSlow8 + 1.0f;
		float fSlow20 = fSlow17 / fSlow19;
		float fSlow21 = fConst28 * fSlow20;
		float fSlow22 = fConst7 * fSlow20;
		float fSlow23 = fSlow6 / fSlow17;
		float fSlow24 = fConst28 * fSlow23;
		float fSlow25 = float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			float fTemp0 = fSlow0 - fVec1[1];
			float fTemp1 = fTemp0 * float(fTemp0 > 0.0f);
			float fTemp2 = ((fTemp1 > fRec0[1]) ? 0.0f : fConst1);
			fRec0[0] = fTemp1 * (1.0f - fTemp2) + fRec0[1] * fTemp2;
			int iTemp3 = fRec0[0] > 0.3679f;
			iVec2[0] = iTemp3;
			fRec1[0] = 0.999f * (fRec1[1] + std::min<float>(3.4028235e+38f, float(iVec2[1] - iTemp3)));
			iRec2[0] = iSlow1 * (iRec2[1] + 1);
			fRec3[0] = fSlow2 + fRec3[1] * float(fVec1[1] >= fSlow0);
			iRec11[0] = 1103515245 * iRec11[1] + 12345;
			float fTemp4 = 4.656613e-10f * float(iRec11[0]);
			fRec10[0] = 0.5221894f * fRec10[3] + fTemp4 + 2.494956f * fRec10[1] - 2.0172658f * fRec10[2];
			float fTemp5 = fRec7[1] + fSlow12 * (0.049922034f * fRec10[0] + 0.0506127f * fRec10[2] + fSlow11 * fRec7[1] - (0.095993534f * fRec10[1] + 0.004408786f * fRec10[3] + fRec8[1]));
			fRec7[0] = 2.0f * fTemp5 - fRec7[1];
			fRec8[0] = 2.0f * (fRec8[1] + fSlow10 * fTemp5) - fRec8[1];
			float fRec9 = fTemp5;
			int iTemp6 = 1 - iVec0[1];
			fRec19[0] = fConst13 * fRec20[1] + fConst12 * fRec19[1];
			fRec20[0] = float(iTemp6) + fConst12 * fRec20[1] - fConst13 * fRec19[1];
			fRec18[0] = (((fRec19[1] <= 0.0f) & (fRec19[0] > 0.0f)) ? fTemp4 : fRec18[1]);
			float fTemp7 = fRec18[0] - (fConst10 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst15 * fTemp7;
			float fTemp8 = fRec15[1] + fConst14 * fTemp7;
			fRec16[0] = fRec16[1] + fConst16 * fTemp8;
			float fRec17 = fRec16[1] + fConst9 * fTemp8;
			int iTemp9 = iConst20 + iRec22[1];
			iRec21[0] = ((iTemp6) ? 0 : (iConst21 + iRec21[1] + (iTemp9 >> 24)) & 1073741823);
			iRec22[0] = ((iTemp6) ? 0 : iTemp9 & 16777215);
			int iTemp10 = iConst25 + iRec24[1];
			iRec23[0] = ((iTemp6) ? 0 : (iConst26 + iRec23[1] + (iTemp10 >> 24)) & 1073741823);
			iRec24[0] = ((iTemp6) ? 0 : iTemp10 & 16777215);
			float fTemp11 = fSlow14 * (0.6f * ftbl0Fk_melodySIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec23[0] >> 6)), 65535))] + ftbl0Fk_melodySIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec21[0] >> 6)), 65535))] + 0.5f * fRec17) + 1.0f;
			float fTemp12 = fSlow15 * fTemp11;
			float fTemp13 = 1.0737418e+09f * (fTemp12 - std::rint(fTemp12));
			float fTemp14 = std::floor(fTemp13);
			int iTemp15 = iRec14[1] + int(16777216.0f * (fTemp13 - fTemp14));
			iRec13[0] = ((iTemp6) ? 0 : (iRec13[1] + int(fTemp14) + (iTemp15 >> 24)) & 1073741823);
			iRec14[0] = ((iTemp6) ? 0 : iTemp15 & 16777215);
			float fTemp16 = std::max<float>(fSlow9 * fTemp11, 23.44895f);
			float fTemp17 = std::max<float>(2e+01f, std::fabs(fTemp16));
			float fTemp18 = fConst28 * fTemp17;
			float fTemp19 = 1.0737418e+09f * (fTemp18 - std::rint(fTemp18));
			float fTemp20 = std::floor(fTemp19);
			int iTemp21 = iRec27[1] + int(16777216.0f * (fTemp19 - fTemp20));
			iRec26[0] = ((iTemp6) ? 0 : (iRec26[1] + int(fTemp20) + (iTemp21 >> 24)) & 1073741823);
			iRec27[0] = ((iTemp6) ? 0 : iTemp21 & 16777215);
			float fTemp22 = Fk_melody_faustpower2_f(1.1920929e-07f * float(iRec26[0] >> 6) + -1.0f);
			fVec4[0] = fTemp22;
			float fTemp23 = float(iVec0[1]) * (fTemp22 - fVec4[1]) / fTemp17;
			fVec5[IOTA0 & 4095] = fTemp23;
			float fTemp24 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst29 / fTemp16));
			int iTemp25 = int(fTemp24);
			float fTemp26 = std::floor(fTemp24);
			fRec25[0] = fConst31 * fRec25[1] + fConst30 * (fTemp23 - fVec5[(IOTA0 - iTemp25) & 4095] * (fTemp26 + (1.0f - fTemp24)) - (fTemp24 - fTemp26) * fVec5[(IOTA0 - (iTemp25 + 1)) & 4095]);
			float fTemp27 = fSlow18 * (fSlow7 * (fSlow16 * fRec25[0] * fTemp11 + 0.3f * ftbl0Fk_melodySIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec13[0] >> 6)), 65535))] + fSlow13 * fRec9) - fSlow8 * fRec4[1]) - fRec5[1];
			fRec4[0] = fRec4[1] + fSlow21 * fTemp27;
			float fTemp28 = fRec4[1] + fSlow22 * fTemp27;
			fRec5[0] = fRec5[1] + fSlow24 * fTemp28;
			float fRec6 = fTemp28;
			output0[i0] = FAUSTFLOAT(fSlow25 * tanhf(1.8f * fRec6) * std::max<float>(0.0f, std::min<float>(fConst3 * fRec3[0], 1.0f) * (1.0f - fConst2 * float(iRec2[0]))) * (fRec1[0] + float(iTemp3)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			fRec0[1] = fRec0[0];
			iVec2[1] = iVec2[0];
			fRec1[1] = fRec1[0];
			iRec2[1] = iRec2[0];
			fRec3[1] = fRec3[0];
			iRec11[1] = iRec11[0];
			for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
				fRec10[j0] = fRec10[j0 - 1];
			}
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec18[1] = fRec18[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			iRec21[1] = iRec21[0];
			iRec22[1] = iRec22[0];
			iRec23[1] = iRec23[0];
			iRec24[1] = iRec24[0];
			iRec13[1] = iRec13[0];
			iRec14[1] = iRec14[0];
			iRec26[1] = iRec26[0];
			iRec27[1] = iRec27[0];
			fVec4[1] = fVec4[0];
			IOTA0 = IOTA0 + 1;
			fRec25[1] = fRec25[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFk_melody()    { return new Fk_melody(); }

/* link with : "" */
static float Fk_prepared_faustpower2_f(float value) {
	return value * value;
}
class Fk_prepared : public dsp {
 private:
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	float fConst1;
	int iRec0[2];
	int iRec1[2];
	FAUSTFLOAT fHslider2;
	int iRec3[2];
	FAUSTFLOAT fButton0;
	float fVec1[2];
	float fConst2;
	float fRec4[2];
	int IOTA0;
	FAUSTFLOAT fHslider3;
	float fVec2[2];
	FAUSTFLOAT fHslider4;
	float fRec2[16384];
	float fRec5[2];
	float fConst3;
	float fConst4;
	float fConst5;
	float fConst6;
	float fRec7[2];
	float fVec3[2];
	float fConst7;
	float fRec6[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	float fRec11[2];
	int iRec12[2];
	float fConst8;
	float fRec13[2];
	float fConst9;
	FAUSTFLOAT fHslider5;
 public:
	Fk_prepared() {}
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
		fConst2 = std::exp(-(5e+02f / fConst0));
		fConst3 = 0.45f * fConst0;
		fConst4 = 3.1415927f / fConst0;
		fConst5 = 3.4538777f / fConst0;
		fConst6 = std::exp(-(625.0f / fConst0));
		fConst7 = 11025.0f / fConst0;
		fConst8 = 1.0f / std::max<float>(1.0f, 0.15f * fConst0);
		fConst9 = 1.0f / std::max<float>(1.0f, 0.0005f * fConst0);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.73f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(0.5f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider3 = FAUSTFLOAT(0.6f);
		fHslider4 = FAUSTFLOAT(1.2f);
		fHslider5 = FAUSTFLOAT(0.8f);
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
			iRec3[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec4[l5] = 0.0f;
		}
		IOTA0 = 0;
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fVec2[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 16384; l7 = l7 + 1) {
			fRec2[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec5[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec7[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fVec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec6[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec8[l12] = 0.0f;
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
			iRec12[l16] = 0;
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
	virtual Fk_prepared* clone() {
		return new Fk_prepared();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->declare(&fHslider4, "scale", "log");
		ui_interface->declare(&fHslider4, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider4, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.1f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0059f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Felt", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->addHorizontalSlider("Bolt", &fHslider0, FAUSTFLOAT(2.73f), FAUSTFLOAT(1.1f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0079f));
		ui_interface->declare(&fHslider2, "4", "");
		ui_interface->addHorizontalSlider("Bolts", &fHslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider1);
		float fSlow1 = fConst1 * fSlow0 * float(fHslider0);
		float fSlow2 = 1.0737418e+09f * (fSlow1 - std::rint(fSlow1));
		float fSlow3 = std::floor(fSlow2);
		int iSlow4 = int(16777216.0f * (fSlow2 - fSlow3));
		int iSlow5 = int(fSlow3);
		float fSlow6 = float(fHslider2);
		float fSlow7 = float(fButton0);
		float fSlow8 = float(fHslider3);
		float fSlow9 = std::max<float>(3.0f, fSlow8 + fConst0 / fSlow0 + -3.5f);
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
		float fSlow30 = 1.0f - fSlow8;
		float fSlow31 = fSlow8 + 1.0f;
		float fSlow32 = 0.5f * std::pow(0.001f, 1.0f / (fSlow0 * float(fHslider4)));
		float fSlow33 = 6.1f * fSlow0;
		float fSlow34 = tanhf(fConst5 / (0.06666667f * float(fSlow33 < fConst3) + 0.0001f));
		float fSlow35 = Fk_prepared_faustpower2_f(fSlow34);
		float fSlow36 = fSlow35 + (1.0f - fSlow35) * Fk_prepared_faustpower2_f(std::sin(fConst4 * std::min<float>(fConst3, fSlow33)));
		float fSlow37 = std::min<float>(fSlow34 / fSlow36, 3.4028235e+38f) + 1.0f;
		float fSlow38 = Fk_prepared_faustpower2_f(fSlow34 + 1.0f);
		float fSlow39 = std::min<float>(fConst7 * (fSlow6 * fSlow38 / fSlow36), 3.4028235e+38f);
		float fSlow40 = std::min<float>(4.0f * (fSlow36 / fSlow38), 3.4028235e+38f);
		float fSlow41 = 4.2f * fSlow0;
		float fSlow42 = tanhf(fConst5 / (0.1f * float(fSlow41 < fConst3) + 0.0001f));
		float fSlow43 = Fk_prepared_faustpower2_f(fSlow42);
		float fSlow44 = fSlow43 + (1.0f - fSlow43) * Fk_prepared_faustpower2_f(std::sin(fConst4 * std::min<float>(fConst3, fSlow41)));
		float fSlow45 = std::min<float>(fSlow42 / fSlow44, 3.4028235e+38f) + 1.0f;
		float fSlow46 = Fk_prepared_faustpower2_f(fSlow42 + 1.0f);
		float fSlow47 = std::min<float>(fConst7 * (fSlow6 * fSlow46 / fSlow44), 3.4028235e+38f);
		float fSlow48 = std::min<float>(4.0f * (fSlow44 / fSlow46), 3.4028235e+38f);
		float fSlow49 = 2.3f * fSlow0;
		float fSlow50 = tanhf(fConst5 / (0.2f * float(fSlow49 < fConst3) + 0.0001f));
		float fSlow51 = Fk_prepared_faustpower2_f(fSlow50);
		float fSlow52 = fSlow51 + (1.0f - fSlow51) * Fk_prepared_faustpower2_f(std::sin(fConst4 * std::min<float>(fConst3, fSlow49)));
		float fSlow53 = std::min<float>(fSlow50 / fSlow52, 3.4028235e+38f) + 1.0f;
		float fSlow54 = Fk_prepared_faustpower2_f(fSlow50 + 1.0f);
		float fSlow55 = std::min<float>(fConst7 * (fSlow6 * fSlow54 / fSlow52), 3.4028235e+38f);
		float fSlow56 = std::min<float>(4.0f * (fSlow52 / fSlow54), 3.4028235e+38f);
		int iSlow57 = fSlow7 == 0.0f;
		float fSlow58 = float(fSlow7 > 0.0f);
		float fSlow59 = 1.6f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow4 + iRec1[1];
			iRec0[0] = ((iTemp0) ? 0 : (iSlow5 + iRec0[1] + (iTemp1 >> 24)) & 1073741823);
			iRec1[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = 5.9604645e-08f * float(iRec0[0] >> 6);
			iRec3[0] = 1103515245 * iRec3[1] + 12345;
			float fTemp3 = float(iRec3[0]);
			fVec1[0] = fSlow7;
			float fTemp4 = fSlow7 - fVec1[1];
			float fTemp5 = fTemp4 * float(fTemp4 > 0.0f);
			float fTemp6 = ((fTemp5 > fRec4[1]) ? 0.0f : fConst2);
			fRec4[0] = fTemp5 * (1.0f - fTemp6) + fRec4[1] * fTemp6;
			float fTemp7 = fSlow29 * (fSlow14 * (fSlow15 * (fSlow28 * fRec2[(IOTA0 - iSlow27) & 16383] - fSlow26 * fRec2[(IOTA0 - iSlow25) & 16383]) + fSlow24 * fRec2[(IOTA0 - iSlow23) & 16383]) - fSlow22 * fRec2[(IOTA0 - iSlow21) & 16383]) + fSlow20 * fRec2[(IOTA0 - iSlow12) & 16383];
			fVec2[0] = fTemp7;
			fRec2[IOTA0 & 16383] = fSlow32 * (fSlow31 * fTemp7 + fSlow30 * fVec2[1]) + 5.5879357e-10f * fRec4[0] * fTemp3;
			fRec5[0] = fRec5[1] + fRec6[1];
			float fTemp8 = ((fTemp5 > fRec7[1]) ? 0.0f : fConst6);
			fRec7[0] = fTemp5 * (1.0f - fTemp8) + fRec7[1] * fTemp8;
			float fTemp9 = fRec7[0] * (2.7939678e-10f * fTemp3 + 1.0f);
			fVec3[0] = fTemp9;
			float fTemp10 = fTemp9 + fVec3[1];
			fRec6[0] = fRec6[1] + fSlow40 * (fSlow39 * fTemp10 - (fRec5[1] + fSlow37 * fRec6[1]));
			fRec8[0] = fRec8[1] + fRec9[1];
			fRec9[0] = fRec9[1] + fSlow48 * (fSlow47 * fTemp10 - (fRec8[1] + fSlow45 * fRec9[1]));
			fRec10[0] = fRec10[1] + fRec11[1];
			fRec11[0] = fRec11[1] + fSlow56 * (fSlow55 * fTemp10 - (fRec10[1] + fSlow53 * fRec11[1]));
			iRec12[0] = iSlow57 * (iRec12[1] + 1);
			fRec13[0] = fSlow58 + fRec13[1] * float(fVec1[1] >= fSlow7);
			output0[i0] = FAUSTFLOAT(fSlow59 * std::max<float>(0.0f, std::min<float>(fConst9 * fRec13[0], 1.0f) * (1.0f - fConst8 * float(iRec12[0]))) * (fRec11[0] + fRec9[0] + fRec6[0] + fRec2[IOTA0 & 16383] * (fSlow6 * (1.5f * std::sin(6.2831855f * (fTemp2 - std::floor(fTemp2))) + -1.0f) + 1.0f)));
			iVec0[1] = iVec0[0];
			iRec0[1] = iRec0[0];
			iRec1[1] = iRec1[0];
			iRec3[1] = iRec3[0];
			fVec1[1] = fVec1[0];
			fRec4[1] = fRec4[0];
			IOTA0 = IOTA0 + 1;
			fVec2[1] = fVec2[0];
			fRec5[1] = fRec5[0];
			fRec7[1] = fRec7[0];
			fVec3[1] = fVec3[0];
			fRec6[1] = fRec6[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			iRec12[1] = iRec12[0];
			fRec13[1] = fRec13[0];
		}
	}
};
dsp* makeFk_prepared()    { return new Fk_prepared(); }

/* link with : "" */
static float Fk_celesta_faustpower2_f(float value) {
	return value * value;
}
class Fk_celesta : public dsp {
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
	float fRec9[2];
	FAUSTFLOAT fHslider4;
 public:
	Fk_celesta() {}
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
		fConst5 = 882.0f / fConst0;
		fConst6 = 2756.25f / fConst0;
		fConst7 = 11025.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(1.6f);
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(0.35f);
		fHslider3 = FAUSTFLOAT(0.5f);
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
	virtual Fk_celesta* clone() {
		return new Fk_celesta();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Hardness", &fHslider2, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Tube", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Ring", &fHslider1, FAUSTFLOAT(1.6f), FAUSTFLOAT(0.2f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0058f));
		ui_interface->addHorizontalSlider("freq", &fHslider0, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fHslider0);
		float fSlow1 = 10.4f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = tanhf(fConst3 / (0.2173913f * fSlow2 * float(fSlow1 < fConst1) + 0.0001f));
		float fSlow4 = Fk_celesta_faustpower2_f(fSlow3);
		float fSlow5 = fSlow4 + (1.0f - fSlow4) * Fk_celesta_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow1)));
		float fSlow6 = std::min<float>(fSlow3 / fSlow5, 3.4028235e+38f) + 1.0f;
		float fSlow7 = float(fButton0);
		float fSlow8 = 0.003f * (1.0f - float(fHslider2)) + 0.0004f;
		int iSlow9 = std::fabs(fSlow8) < 1.1920929e-07f;
		float fSlow10 = ((iSlow9) ? 0.0f : std::exp(-(fConst4 / ((iSlow9) ? 1.0f : fSlow8))));
		float fSlow11 = Fk_celesta_faustpower2_f(fSlow3 + 1.0f);
		float fSlow12 = std::min<float>(fConst5 * (fSlow11 / fSlow5), 3.4028235e+38f);
		float fSlow13 = std::min<float>(4.0f * (fSlow5 / fSlow11), 3.4028235e+38f);
		float fSlow14 = 4.02f * fSlow0;
		float fSlow15 = tanhf(fConst3 / (0.29411766f * fSlow2 * float(fSlow14 < fConst1) + 0.0001f));
		float fSlow16 = Fk_celesta_faustpower2_f(fSlow15);
		float fSlow17 = fSlow16 + (1.0f - fSlow16) * Fk_celesta_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow14)));
		float fSlow18 = std::min<float>(fSlow15 / fSlow17, 3.4028235e+38f) + 1.0f;
		float fSlow19 = Fk_celesta_faustpower2_f(fSlow15 + 1.0f);
		float fSlow20 = std::min<float>(fConst6 * (fSlow19 / fSlow17), 3.4028235e+38f);
		float fSlow21 = std::min<float>(4.0f * (fSlow17 / fSlow19), 3.4028235e+38f);
		float fSlow22 = 2.0f * fSlow0;
		float fSlow23 = tanhf(fConst3 / (0.45454547f * fSlow2 * float(fSlow22 < fConst1) + 0.0001f));
		float fSlow24 = Fk_celesta_faustpower2_f(fSlow23);
		float fSlow25 = fSlow24 + (1.0f - fSlow24) * Fk_celesta_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow22)));
		float fSlow26 = std::min<float>(fSlow23 / fSlow25, 3.4028235e+38f) + 1.0f;
		float fSlow27 = Fk_celesta_faustpower2_f(fSlow23 + 1.0f);
		float fSlow28 = std::min<float>(fConst7 * (float(fHslider3) * fSlow27 / fSlow25), 3.4028235e+38f);
		float fSlow29 = std::min<float>(4.0f * (fSlow25 / fSlow27), 3.4028235e+38f);
		float fSlow30 = tanhf(fConst3 / (fSlow2 * float(fSlow0 < fConst1) + 0.0001f));
		float fSlow31 = Fk_celesta_faustpower2_f(fSlow30);
		float fSlow32 = fSlow31 + (1.0f - fSlow31) * Fk_celesta_faustpower2_f(std::sin(fConst2 * std::min<float>(fConst1, fSlow0)));
		float fSlow33 = std::min<float>(fSlow30 / fSlow32, 3.4028235e+38f) + 1.0f;
		float fSlow34 = Fk_celesta_faustpower2_f(fSlow30 + 1.0f);
		float fSlow35 = std::min<float>(fConst7 * (fSlow34 / fSlow32), 3.4028235e+38f);
		float fSlow36 = std::min<float>(4.0f * (fSlow32 / fSlow34), 3.4028235e+38f);
		float fSlow37 = 1.4f * float(fHslider4);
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
			fRec9[0] = fRec9[1] + fSlow36 * (fSlow35 * fTemp4 - (fRec8[1] + fSlow33 * fRec9[1]));
			output0[i0] = FAUSTFLOAT(fSlow37 * (fRec9[0] + fRec7[0] + fRec5[0] + fRec1[0]));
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
dsp* makeFk_celesta()    { return new Fk_celesta(); }

class Fn_hyper : public dsp {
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
	FAUSTFLOAT fHslider4;
	float fConst2;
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
	int iRec23[2];
	int iRec25[2];
	int iRec26[2];
	int IOTA0;
	float fVec1[2048];
	float fConst3;
	float fRec5[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider5;
	int iConst8;
	float fConst10;
	int iConst11;
	float fConst12;
	float fRec31[2];
	float fRec28[2];
	float fRec29[2];
 public:
	Fn_hyper() {}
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
		fConst3 = 2.5132742f / fConst0;
		float fConst4 = 0.5f * fConst0;
		int iConst5 = int(fConst4) + 1;
		float fConst6 = std::max<float>(0.0f, std::min<float>(0.007f * fConst0, fConst4 + -2.0f));
		int iConst7 = int(std::min<float>(float(iConst5), fConst6));
		iConst8 = std::min<int>(iConst5, std::max<int>(0, iConst7 + 1));
		float fConst9 = std::floor(fConst6);
		fConst10 = fConst6 - fConst9;
		iConst11 = std::min<int>(iConst5, std::max<int>(0, iConst7));
		fConst12 = fConst9 + (1.0f - fConst6);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(0.005f);
		fHslider2 = FAUSTFLOAT(9e+03f);
		fHslider3 = FAUSTFLOAT(0.22f);
		fHslider4 = FAUSTFLOAT(2.2e+02f);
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
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec8[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec10[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec11[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec13[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec14[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec16[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec17[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec19[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec20[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			iRec22[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec23[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			iRec25[l15] = 0;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec26[l16] = 0;
		}
		IOTA0 = 0;
		for (int l17 = 0; l17 < 2048; l17 = l17 + 1) {
			fVec1[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec5[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec2[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec3[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec31[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec28[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec29[l23] = 0.0f;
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
	virtual Fn_hyper* clone() {
		return new Fn_hyper();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Spread", &fHslider3, FAUSTFLOAT(0.22f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Bright", &fHslider2, FAUSTFLOAT(9e+03f), FAUSTFLOAT(5e+02f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(17.5f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Attack", &fHslider1, FAUSTFLOAT(0.005f), FAUSTFLOAT(0.001f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.001999f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Release", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.02f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00398f));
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
		float fSlow4 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider1));
		float fSlow5 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * float(fHslider2), 1.5676547f)));
		float fSlow6 = fSlow5 + 1.4142135f;
		float fSlow7 = float(fHslider3);
		float fSlow8 = 0.083333336f * fSlow7;
		float fSlow9 = float(fHslider4);
		float fSlow10 = std::fabs(fSlow9 * std::pow(2.0f, fSlow8 + 0.0042f));
		float fSlow11 = fConst2 * fSlow10;
		float fSlow12 = 0.055555556f * fSlow7;
		float fSlow13 = std::fabs(fSlow9 * std::pow(2.0f, fSlow12 + 0.0035f));
		float fSlow14 = fConst2 * fSlow13;
		float fSlow15 = 1.0737418e+09f * (fSlow14 - std::floor(fSlow14));
		float fSlow16 = std::floor(fSlow15);
		int iSlow17 = int(16777216.0f * (fSlow15 - fSlow16));
		int iSlow18 = int(fSlow16);
		float fSlow19 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow13));
		float fSlow20 = std::fabs(fSlow9 * std::pow(2.0f, 0.027777778f * fSlow7 + 0.0028f));
		float fSlow21 = fConst2 * fSlow20;
		float fSlow22 = 1.0737418e+09f * (fSlow21 - std::floor(fSlow21));
		float fSlow23 = std::floor(fSlow22);
		int iSlow24 = int(16777216.0f * (fSlow22 - fSlow23));
		int iSlow25 = int(fSlow23);
		float fSlow26 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow20));
		float fSlow27 = std::fabs(1.0014566f * fSlow9);
		float fSlow28 = fConst2 * fSlow27;
		float fSlow29 = 1.0737418e+09f * (fSlow28 - std::floor(fSlow28));
		float fSlow30 = std::floor(fSlow29);
		int iSlow31 = int(16777216.0f * (fSlow29 - fSlow30));
		int iSlow32 = int(fSlow30);
		float fSlow33 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow27));
		float fSlow34 = std::fabs(fSlow9 * std::pow(2.0f, 0.0014f - 0.027777778f * fSlow7));
		float fSlow35 = fConst2 * fSlow34;
		float fSlow36 = 1.0737418e+09f * (fSlow35 - std::floor(fSlow35));
		float fSlow37 = std::floor(fSlow36);
		int iSlow38 = int(16777216.0f * (fSlow36 - fSlow37));
		int iSlow39 = int(fSlow37);
		float fSlow40 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow34));
		float fSlow41 = std::fabs(fSlow9 * std::pow(2.0f, 0.0007f - fSlow12));
		float fSlow42 = fConst2 * fSlow41;
		float fSlow43 = 1.0737418e+09f * (fSlow42 - std::floor(fSlow42));
		float fSlow44 = std::floor(fSlow43);
		int iSlow45 = int(16777216.0f * (fSlow43 - fSlow44));
		int iSlow46 = int(fSlow44);
		float fSlow47 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow41));
		float fSlow48 = std::fabs(fSlow9 * std::pow(2.0f, -fSlow8));
		float fSlow49 = fConst2 * fSlow48;
		float fSlow50 = 1.0737418e+09f * (fSlow49 - std::floor(fSlow49));
		float fSlow51 = std::floor(fSlow50);
		int iSlow52 = int(16777216.0f * (fSlow50 - fSlow51));
		int iSlow53 = int(fSlow51);
		float fSlow54 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow48));
		float fSlow55 = fConst2 * (fSlow13 + fSlow34 + fSlow27 + fSlow48 + fSlow41 + fSlow20);
		float fSlow56 = 1.0737418e+09f * (fSlow11 - std::floor(fSlow11));
		float fSlow57 = std::floor(fSlow56);
		int iSlow58 = int(16777216.0f * (fSlow56 - fSlow57));
		int iSlow59 = int(fSlow57);
		float fSlow60 = 9.313226e-10f * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fSlow10));
		float fSlow61 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * fSlow9, 1.5676547f)));
		float fSlow62 = std::min<float>(3.4028235e+38f, 1.0f / (fSlow61 + 1.0f));
		float fSlow63 = 2.0f * fSlow61 * fSlow62;
		float fSlow64 = fSlow5 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow5 * fSlow6 + 1.0f));
		float fSlow65 = 2.0f * fSlow64;
		float fSlow66 = 2.0f * fSlow5;
		float fSlow67 = 0.5f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow3 + fRec1[1] * float(fVec0[1] >= fSlow0);
			float fTemp0 = std::max<float>(0.0f, std::min<float>(fSlow4 * fRec1[0], 1.0f) * (1.0f - fSlow2 * float(iRec0[0])));
			int iTemp1 = iSlow17 + iRec8[1];
			int iTemp2 = iSlow18 + iRec7[1] + (iTemp1 >> 24);
			iRec7[0] = iTemp2 & 1073741823;
			iRec8[0] = iTemp1 & 16777215;
			int iRec9 = iTemp2;
			float fTemp3 = float(iRec9 & 1073741823);
			int iTemp4 = iSlow24 + iRec11[1];
			int iTemp5 = iSlow25 + iRec10[1] + (iTemp4 >> 24);
			iRec10[0] = iTemp5 & 1073741823;
			iRec11[0] = iTemp4 & 16777215;
			int iRec12 = iTemp5;
			float fTemp6 = float(iRec12 & 1073741823);
			int iTemp7 = iSlow31 + iRec14[1];
			int iTemp8 = iSlow32 + iRec13[1] + (iTemp7 >> 24);
			iRec13[0] = iTemp8 & 1073741823;
			iRec14[0] = iTemp7 & 16777215;
			int iRec15 = iTemp8;
			float fTemp9 = float(iRec15 & 1073741823);
			int iTemp10 = iSlow38 + iRec17[1];
			int iTemp11 = iSlow39 + iRec16[1] + (iTemp10 >> 24);
			iRec16[0] = iTemp11 & 1073741823;
			iRec17[0] = iTemp10 & 16777215;
			int iRec18 = iTemp11;
			float fTemp12 = float(iRec18 & 1073741823);
			int iTemp13 = iSlow45 + iRec20[1];
			int iTemp14 = iSlow46 + iRec19[1] + (iTemp13 >> 24);
			iRec19[0] = iTemp14 & 1073741823;
			iRec20[0] = iTemp13 & 16777215;
			int iRec21 = iTemp14;
			float fTemp15 = float(iRec21 & 1073741823);
			int iTemp16 = iSlow52 + iRec23[1];
			int iTemp17 = iSlow53 + iRec22[1] + (iTemp16 >> 24);
			iRec22[0] = iTemp17 & 1073741823;
			iRec23[0] = iTemp16 & 16777215;
			int iRec24 = iTemp17;
			float fTemp18 = float(iRec24 & 1073741823);
			int iTemp19 = iSlow58 + iRec26[1];
			int iTemp20 = iSlow59 + iRec25[1] + (iTemp19 >> 24);
			iRec25[0] = iTemp20 & 1073741823;
			iRec26[0] = iTemp19 & 16777215;
			int iRec27 = iTemp20;
			float fTemp21 = float(iRec27 & 1073741823);
			float fTemp22 = 2.0f * ((iRec27 > 1073741823) ? fSlow60 * fTemp21 + 1.0f : 9.313226e-10f * fTemp21) + (-1.0f - (fSlow55 + 2.0f * (1.0f - (((iRec24 > 1073741823) ? fSlow54 * fTemp18 + 1.0f : 9.313226e-10f * fTemp18) + ((iRec21 > 1073741823) ? fSlow47 * fTemp15 + 1.0f : 9.313226e-10f * fTemp15)) + (1.0f - (((iRec18 > 1073741823) ? fSlow40 * fTemp12 + 1.0f : 9.313226e-10f * fTemp12) + ((iRec15 > 1073741823) ? fSlow33 * fTemp9 + 1.0f : 9.313226e-10f * fTemp9))) + (1.0f - (((iRec12 > 1073741823) ? fSlow26 * fTemp6 + 1.0f : 9.313226e-10f * fTemp6) + ((iRec9 > 1073741823) ? fSlow19 * fTemp3 + 1.0f : 9.313226e-10f * fTemp3)))))) - fSlow11;
			fVec1[IOTA0 & 2047] = fTemp22;
			float fTemp23 = 0.37796447f * fTemp22 - fRec5[1];
			fRec5[0] = fRec5[1] + fSlow63 * fTemp23;
			float fRec6 = fSlow62 * fTemp23;
			float fTemp24 = fRec6 - (fSlow6 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fSlow65 * fTemp24;
			float fTemp25 = fRec2[1] + fSlow64 * fTemp24;
			fRec3[0] = fRec3[1] + fSlow66 * fTemp25;
			float fRec4 = fRec3[1] + fSlow5 * fTemp25;
			output0[i0] = FAUSTFLOAT(fSlow67 * fRec4 * fTemp0);
			float fTemp26 = 0.37796447f * (fConst12 * fVec1[(IOTA0 - iConst11) & 2047] + fConst10 * fVec1[(IOTA0 - iConst8) & 2047]) - fRec31[1];
			fRec31[0] = fRec31[1] + fSlow63 * fTemp26;
			float fRec32 = fSlow62 * fTemp26;
			float fTemp27 = fRec32 - (fSlow6 * fRec28[1] + fRec29[1]);
			fRec28[0] = fRec28[1] + fSlow65 * fTemp27;
			float fTemp28 = fRec28[1] + fSlow64 * fTemp27;
			fRec29[0] = fRec29[1] + fSlow66 * fTemp28;
			float fRec30 = fRec29[1] + fSlow5 * fTemp28;
			output1[i0] = FAUSTFLOAT(fSlow67 * fRec30 * fTemp0);
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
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
			iRec23[1] = iRec23[0];
			iRec25[1] = iRec25[0];
			iRec26[1] = iRec26[0];
			IOTA0 = IOTA0 + 1;
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec31[1] = fRec31[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
		}
	}
};
dsp* makeFn_hyper()    { return new Fn_hyper(); }

class Fn_softSIG0 {
  private:
	int iVec2[2];
	int iRec8[2];
  public:
	int getNumInputsFn_softSIG0() {
		return 0;
	}
	int getNumOutputsFn_softSIG0() {
		return 1;
	}
	void instanceInitFn_softSIG0(int sample_rate) {
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iVec2[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec8[l8] = 0;
		}
	}
	void fillFn_softSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec8[0] = (iVec2[1] + iRec8[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec8[0]));
			iVec2[1] = iVec2[0];
			iRec8[1] = iRec8[0];
		}
	}
};
static Fn_softSIG0* newFn_softSIG0() { return (Fn_softSIG0*)new Fn_softSIG0(); }
static void deleteFn_softSIG0(Fn_softSIG0* dsp) { delete dsp; }
static float ftbl0Fn_softSIG0[65536];
class Fn_soft : public dsp {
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
	FAUSTFLOAT fHslider1;
	int iRec5[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider2;
	float fConst4;
	float fConst5;
	int iConst9;
	int iConst10;
	int iRec9[2];
	int iRec10[2];
	FAUSTFLOAT fHslider3;
	float fConst11;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider4;
 public:
	Fn_soft() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fn_softSIG0* sig0 = newFn_softSIG0();
		sig0->instanceInitFn_softSIG0(sample_rate);
		sig0->fillFn_softSIG0(65536, ftbl0Fn_softSIG0);
		deleteFn_softSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.12f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.03f * fConst0);
		fConst3 = 3.1415927f / fConst0;
		fConst4 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst5 = 1.0f / std::max<float>(1.0f, 0.6f * fConst0);
		float fConst6 = 5.6f / fConst0;
		float fConst7 = 1.0737418e+09f * (fConst6 - std::rint(fConst6));
		float fConst8 = std::floor(fConst7);
		iConst9 = int(16777216.0f * (fConst7 - fConst8));
		iConst10 = int(fConst8);
		fConst11 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(12.0f);
		fHslider2 = FAUSTFLOAT(0.25f);
		fHslider3 = FAUSTFLOAT(0.006f);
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
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec9[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec10[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec6[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec7[l12] = 0;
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
	virtual Fn_soft* clone() {
		return new Fn_soft();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Vibrato", &fHslider3, FAUSTFLOAT(0.006f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.03f), FAUSTFLOAT(3e-05f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Air focus", &fHslider1, FAUSTFLOAT(12.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.038f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->addHorizontalSlider("Air", &fHslider2, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.0015f));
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
		float fSlow5 = 1.0f / float(fHslider1);
		float fSlow6 = std::max<float>(std::fabs(fSlow5), 1.0f);
		float fSlow7 = fSlow6 * fSlow4;
		float fSlow8 = 1.0f / fSlow6;
		float fSlow9 = fSlow7 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow4 * (fSlow5 + fSlow4) + 1.0f));
		float fSlow10 = float(fHslider2);
		float fSlow11 = float(fHslider3);
		float fSlow12 = fConst11 * fSlow3;
		float fSlow13 = 0.8f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = float(iRec0[0]);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			iRec5[0] = 1103515245 * iRec5[1] + 12345;
			float fTemp1 = fRec2[1] + fSlow9 * (4.656613e-10f * float(iRec5[0]) - fSlow8 * (fSlow5 * fRec2[1] + fSlow8 * (fSlow7 * fRec2[1] + fRec3[1])));
			fRec2[0] = 2.0f * fTemp1 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fSlow7 * fTemp1) - fRec3[1];
			float fRec4 = fSlow8 * fTemp1;
			int iTemp2 = 1 - iVec0[1];
			int iTemp3 = iConst9 + iRec10[1];
			iRec9[0] = ((iTemp2) ? 0 : (iConst10 + iRec9[1] + (iTemp3 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp2) ? 0 : iTemp3 & 16777215);
			float fTemp4 = fSlow12 * (fSlow11 * ftbl0Fn_softSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec9[0] >> 6)), 65535))] * std::max<float>(0.0f, std::min<float>(fConst5 * fRec1[0], 1.0f) - fConst4 * fTemp0) + 1.0f);
			float fTemp5 = 1.0737418e+09f * (fTemp4 - std::rint(fTemp4));
			float fTemp6 = std::floor(fTemp5);
			int iTemp7 = iRec7[1] + int(16777216.0f * (fTemp5 - fTemp6));
			iRec6[0] = ((iTemp2) ? 0 : (iRec6[1] + int(fTemp6) + (iTemp7 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp2) ? 0 : iTemp7 & 16777215);
			float fTemp8 = 5.9604645e-08f * float(iRec6[0] >> 6);
			output0[i0] = FAUSTFLOAT(fSlow13 * (std::sin(6.2831855f * (fTemp8 - std::floor(fTemp8))) + fSlow10 * fRec4) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * fTemp0)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			iRec9[1] = iRec9[0];
			iRec10[1] = iRec10[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
		}
	}
};
dsp* makeFn_soft()    { return new Fn_soft(); }

class Fn_pwmSIG0 {
  private:
	int iVec4[2];
	int iRec8[2];
  public:
	int getNumInputsFn_pwmSIG0() {
		return 0;
	}
	int getNumOutputsFn_pwmSIG0() {
		return 1;
	}
	void instanceInitFn_pwmSIG0(int sample_rate) {
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iVec4[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec8[l9] = 0;
		}
	}
	void fillFn_pwmSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec4[0] = 1;
			iRec8[0] = (iVec4[1] + iRec8[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec8[0]));
			iVec4[1] = iVec4[0];
			iRec8[1] = iRec8[0];
		}
	}
};
static Fn_pwmSIG0* newFn_pwmSIG0() { return (Fn_pwmSIG0*)new Fn_pwmSIG0(); }
static void deleteFn_pwmSIG0(Fn_pwmSIG0* dsp) { delete dsp; }
static float Fn_pwm_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0Fn_pwmSIG0[65536];
class Fn_pwm : public dsp {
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
	float fConst4;
	FAUSTFLOAT fHslider0;
	float fConst5;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst6;
	int iRec6[2];
	int iRec7[2];
	float fVec2[2];
	float fConst7;
	int IOTA0;
	float fVec3[8192];
	FAUSTFLOAT fHslider3;
	int iRec9[2];
	int iRec10[2];
	FAUSTFLOAT fHslider4;
	float fVec5[2];
	float fConst8;
	float fRec5[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider5;
 public:
	Fn_pwm() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fn_pwmSIG0* sig0 = newFn_pwmSIG0();
		sig0->instanceInitFn_pwmSIG0(sample_rate);
		sig0->fillFn_pwmSIG0(65536, ftbl0Fn_pwmSIG0);
		deleteFn_pwmSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.12f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.004f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 0.2f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst5 = 3.1415927f / fConst0;
		fConst6 = 1.0f / fConst0;
		fConst7 = 0.25f * fConst0;
		fConst8 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(3.5e+03f);
		fHslider1 = FAUSTFLOAT(1.5f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.8f);
		fHslider4 = FAUSTFLOAT(0.7f);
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
	virtual Fn_pwm* clone() {
		return new Fn_pwm();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->addHorizontalSlider("Depth", &fHslider4, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.05f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.00895f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Cutoff", &fHslider0, FAUSTFLOAT(3.5e+03f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(1.4e+04f), FAUSTFLOAT(13.8f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Edge", &fHslider1, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.7f), FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0083f));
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
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst5 * float(fHslider0), 1.5676547f)));
		float fSlow4 = 1.0f / float(fHslider1);
		float fSlow5 = std::max<float>(std::fabs(fSlow4), 1.0f);
		float fSlow6 = fSlow5 * fSlow3;
		float fSlow7 = 1.0f / fSlow5;
		float fSlow8 = std::max<float>(float(fHslider2), 23.44895f);
		float fSlow9 = std::max<float>(2e+01f, std::fabs(fSlow8));
		float fSlow10 = fConst6 * fSlow9;
		float fSlow11 = 1.0737418e+09f * (fSlow10 - std::rint(fSlow10));
		float fSlow12 = std::floor(fSlow11);
		int iSlow13 = int(16777216.0f * (fSlow11 - fSlow12));
		int iSlow14 = int(fSlow12);
		float fSlow15 = fConst7 / fSlow9;
		float fSlow16 = fConst6 * float(fHslider3);
		float fSlow17 = 1.0737418e+09f * (fSlow16 - std::rint(fSlow16));
		float fSlow18 = std::floor(fSlow17);
		int iSlow19 = int(16777216.0f * (fSlow17 - fSlow18));
		int iSlow20 = int(fSlow18);
		float fSlow21 = 0.45f * float(fHslider4);
		float fSlow22 = fConst0 / fSlow8;
		float fSlow23 = fSlow6 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 * (fSlow4 + fSlow3) + 1.0f));
		float fSlow24 = 1.0f / Fn_pwm_faustpower2_f(fSlow5);
		float fSlow25 = 0.7f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow13 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow14 + iRec6[1] + (iTemp1 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = Fn_pwm_faustpower2_f(1.1920929e-07f * float(iRec6[0] >> 6) + -1.0f);
			fVec2[0] = fTemp2;
			float fTemp3 = fSlow15 * float(iVec0[1]) * (fTemp2 - fVec2[1]);
			fVec3[IOTA0 & 8191] = fTemp3;
			int iTemp4 = iSlow19 + iRec10[1];
			iRec9[0] = ((iTemp0) ? 0 : (iSlow20 + iRec9[1] + (iTemp4 >> 24)) & 1073741823);
			iRec10[0] = ((iTemp0) ? 0 : iTemp4 & 16777215);
			float fTemp5 = std::max<float>(0.0f, std::min<float>(8191.0f, fSlow22 * (0.5f - fSlow21 * ftbl0Fn_pwmSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec9[0] >> 6)), 65535))])));
			int iTemp6 = int(fTemp5);
			float fTemp7 = std::floor(fTemp5);
			float fTemp8 = fVec3[(IOTA0 - iTemp6) & 8191] * (fTemp7 + (1.0f - fTemp5)) + (fTemp5 - fTemp7) * fVec3[(IOTA0 - (iTemp6 + 1)) & 8191];
			fVec5[0] = fTemp3 - fTemp8;
			fRec5[0] = fConst8 * fRec5[1] + fTemp3 - (fTemp8 + fVec5[1]);
			float fTemp9 = fRec2[1] + fSlow23 * (fRec5[0] - fSlow7 * (fSlow4 * fRec2[1] + fSlow7 * (fSlow6 * fRec2[1] + fRec3[1])));
			fRec2[0] = 2.0f * fTemp9 - fRec2[1];
			float fTemp10 = fRec3[1] + fSlow6 * fTemp9;
			fRec3[0] = 2.0f * fTemp10 - fRec3[1];
			float fRec4 = fSlow24 * fTemp10;
			output0[i0] = FAUSTFLOAT(fSlow25 * fRec4 * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fConst4 * (fConst2 - fRec1[0]) + 1.0f, 0.8f)) * (1.0f - fConst1 * float(iRec0[0]))));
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
		}
	}
};
dsp* makeFn_pwm()    { return new Fn_pwm(); }

/* link with : "" */
class Fn_syncripSIG0 {
  private:
	int iVec2[2];
	int iRec2[2];
  public:
	int getNumInputsFn_syncripSIG0() {
		return 0;
	}
	int getNumOutputsFn_syncripSIG0() {
		return 1;
	}
	void instanceInitFn_syncripSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
		}
	}
	void fillFn_syncripSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec2[0] = (iVec2[1] + iRec2[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec2[0]));
			iVec2[1] = iVec2[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fn_syncripSIG0* newFn_syncripSIG0() { return (Fn_syncripSIG0*)new Fn_syncripSIG0(); }
static void deleteFn_syncripSIG0(Fn_syncripSIG0* dsp) { delete dsp; }
static float ftbl0Fn_syncripSIG0[65536];
class Fn_syncrip : public dsp {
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
	float fConst4;
	FAUSTFLOAT fHslider0;
	float fConst5;
	int iRec5[2];
	int iRec6[2];
	float fVec3[2];
	int iRec7[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
 public:
	Fn_syncrip() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fn_syncripSIG0* sig0 = newFn_syncripSIG0();
		sig0->instanceInitFn_syncripSIG0(sample_rate);
		sig0->fillFn_syncripSIG0(65536, ftbl0Fn_syncripSIG0);
		deleteFn_syncripSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst2 = std::max<float>(1.0f, 0.003f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 0.1f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst5 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(0.6f);
		fHslider3 = FAUSTFLOAT(4.0f);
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
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec5[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec6[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec7[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec3[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec4[l11] = 0;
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
	virtual Fn_syncrip* clone() {
		return new Fn_syncrip();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Climb", &fHslider3, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("Climb time", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.005f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.002995f));
		ui_interface->declare(&fHslider2, "3", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Fall", &fHslider2, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.02f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00398f));
		ui_interface->declare(&fHslider4, "4", "");
		ui_interface->addHorizontalSlider("Dirt", &fHslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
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
		float fSlow3 = fConst5 * float(fHslider0);
		float fSlow4 = 1.0737418e+09f * (fSlow3 - std::rint(fSlow3));
		float fSlow5 = std::floor(fSlow4);
		int iSlow6 = int(16777216.0f * (fSlow4 - fSlow5));
		int iSlow7 = int(fSlow5);
		float fSlow8 = std::max<float>(1.0f, fConst0 * float(fHslider1));
		float fSlow9 = 1.0f / fSlow8;
		float fSlow10 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider2));
		float fSlow11 = float(fHslider3);
		float fSlow12 = float(fHslider4) + 1.0f;
		float fSlow13 = 0.8f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow6 + iRec6[1];
			iRec5[0] = ((iTemp0) ? 0 : (iSlow7 + iRec5[1] + (iTemp1 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = float(iRec5[0] >> 6);
			fVec3[0] = fTemp2;
			int iTemp3 = iTemp0 | ((5.9604645e-08f * (fTemp2 - fVec3[1])) < 0.0f);
			iRec7[0] = (fSlow0 > fVec1[1]) + (fSlow0 <= fVec1[1]) * (iRec7[1] + (iRec7[1] > 0));
			float fTemp4 = float(iRec7[0]);
			float fTemp5 = fSlow3 * (fSlow11 * std::max<float>(0.0f, std::min<float>(fSlow9 * fTemp4, fSlow10 * (fSlow8 - fTemp4) + 1.0f)) + 1.0f);
			float fTemp6 = 1.0737418e+09f * (fTemp5 - std::rint(fTemp5));
			float fTemp7 = std::floor(fTemp6);
			int iTemp8 = iRec4[1] + int(16777216.0f * (fTemp6 - fTemp7));
			iRec3[0] = ((iTemp3) ? 0 : (iRec3[1] + int(fTemp7) + (iTemp8 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp3) ? 0 : iTemp8 & 16777215);
			output0[i0] = FAUSTFLOAT(fSlow13 * tanhf(fSlow12 * ftbl0Fn_syncripSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))]) * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fConst4 * (fConst2 - fRec1[0]) + 1.0f, 0.9f)) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			fVec3[1] = fVec3[0];
			iRec7[1] = iRec7[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
		}
	}
};
dsp* makeFn_syncrip()    { return new Fn_syncrip(); }

class Fn_chip : public dsp {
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
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT fHslider1;
	float fConst4;
	int iRec5[2];
	int iRec6[2];
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	int iRec3[2];
	int iRec4[2];
	float fVec2[2];
	float fConst5;
	float fRec2[2];
	FAUSTFLOAT fHslider5;
 public:
	Fn_chip() {}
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
		fConst2 = std::max<float>(1.0f, 0.001f * fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 1.0f / fConst0;
		fConst5 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.8f);
		fEntry0 = FAUSTFLOAT(1.0f);
		fHslider1 = FAUSTFLOAT(16.0f);
		fEntry1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(4.0f);
		fHslider3 = FAUSTFLOAT(7.0f);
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
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec5[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec6[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec3[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec4[l7] = 0;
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
	virtual Fn_chip* clone() {
		return new Fn_chip();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fEntry0, "1", "");
		ui_interface->declare(&fEntry0, "style", "menu{'Thin':0;'Quarter':1;'Square':2;'Stairs':3}");
		ui_interface->addNumEntry("Wave", &fEntry0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Decay", &fHslider0, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.00395f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->declare(&fHslider1, "scale", "log");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("Arp speed", &fHslider1, FAUSTFLOAT(16.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fEntry1, "4", "");
		ui_interface->declare(&fEntry1, "style", "menu{'Off':0;'On':1}");
		ui_interface->addNumEntry("Arp", &fEntry1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider2, "5", "");
		ui_interface->addHorizontalSlider("Second", &fHslider2, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider3, "6", "");
		ui_interface->addHorizontalSlider("Third", &fHslider3, FAUSTFLOAT(7.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("freq", &fHslider4, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider5, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		int iSlow1 = fSlow0 == 0.0f;
		float fSlow2 = float(fSlow0 > 0.0f);
		float fSlow3 = 0.6f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = float(fEntry0);
		int iSlow5 = fSlow4 >= 2.0f;
		int iSlow6 = fSlow4 >= 1.0f;
		float fSlow7 = fConst4 * float(fHslider1);
		float fSlow8 = 1.0737418e+09f * (fSlow7 - std::rint(fSlow7));
		float fSlow9 = std::floor(fSlow8);
		int iSlow10 = int(16777216.0f * (fSlow8 - fSlow9));
		int iSlow11 = int(fSlow9);
		float fSlow12 = float(fEntry1);
		float fSlow13 = float(fHslider2);
		float fSlow14 = float(fHslider3);
		float fSlow15 = fConst4 * float(fHslider4);
		int iSlow16 = fSlow4 >= 3.0f;
		float fSlow17 = 0.9f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow10 + iRec6[1];
			iRec5[0] = ((iTemp0) ? 0 : (iSlow11 + iRec5[1] + (iTemp1 >> 24)) & 1073741823);
			iRec6[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = fSlow12 * float(int(1.7881393e-07f * float(iRec5[0] >> 6)));
			float fTemp3 = fSlow15 * std::pow(2.0f, 0.083333336f * ((fTemp2 >= 2.0f) ? fSlow14 : ((fTemp2 >= 1.0f) ? fSlow13 : 0.0f)));
			float fTemp4 = 1.0737418e+09f * (fTemp3 - std::rint(fTemp3));
			float fTemp5 = std::floor(fTemp4);
			int iTemp6 = iRec4[1] + int(16777216.0f * (fTemp4 - fTemp5));
			iRec3[0] = ((iTemp0) ? 0 : (iRec3[1] + int(fTemp5) + (iTemp6 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp6 & 16777215);
			float fTemp7 = float(iRec3[0] >> 6);
			float fTemp8 = 5.9604645e-08f * fTemp7;
			float fTemp9 = ((iSlow5) ? ((iSlow16) ? 0.06666667f * std::floor(15.0f * (1.0f - std::fabs(1.1920929e-07f * fTemp7 + -1.0f))) : float(fTemp8 <= 0.5f)) : ((iSlow6) ? float(fTemp8 <= 0.25f) : float(fTemp8 <= 0.125f)));
			fVec2[0] = fTemp9;
			fRec2[0] = fConst5 * fRec2[1] + fTemp9 - fVec2[1];
			output0[i0] = FAUSTFLOAT(fSlow17 * fRec2[0] * std::max<float>(0.0f, std::min<float>(fConst3 * fRec1[0], std::max<float>(fSlow3 * (fConst2 - fRec1[0]) + 1.0f, 0.4f)) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec5[1] = iRec5[0];
			iRec6[1] = iRec6[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec2[1] = fVec2[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFn_chip()    { return new Fn_chip(); }

class Fn_laserharp : public dsp {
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
	float fConst4;
	int iRec2[2];
	int iRec3[2];
	FAUSTFLOAT fHslider3;
	int iRec4[2];
	int iRec5[2];
	FAUSTFLOAT fHslider4;
 public:
	Fn_laserharp() {}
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
		fConst2 = 1.0f / std::max<float>(1.0f, 0.005f * fConst0);
		fConst3 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst4 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.8f);
		fHslider1 = FAUSTFLOAT(2.2e+02f);
		fHslider2 = FAUSTFLOAT(2.0f);
		fHslider3 = FAUSTFLOAT(0.9f);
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
			iRec4[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec5[l7] = 0;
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
	virtual Fn_laserharp* clone() {
		return new Fn_laserharp();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->addHorizontalSlider("Ratio", &fHslider2, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.5f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.0075f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Bright", &fHslider3, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.003f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Grow", &fHslider0, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(0.00499f));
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
		float fSlow5 = fConst4 * float(fHslider2) * fSlow4;
		float fSlow6 = 1.0737418e+09f * (fSlow5 - std::rint(fSlow5));
		float fSlow7 = std::floor(fSlow6);
		int iSlow8 = int(16777216.0f * (fSlow6 - fSlow7));
		int iSlow9 = int(fSlow7);
		float fSlow10 = float(fHslider3);
		float fSlow11 = fConst4 * fSlow4;
		float fSlow12 = 1.0737418e+09f * (fSlow11 - std::rint(fSlow11));
		float fSlow13 = std::floor(fSlow12);
		int iSlow14 = int(16777216.0f * (fSlow12 - fSlow13));
		int iSlow15 = int(fSlow13);
		float fSlow16 = 0.8f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = float(iRec0[0]);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow8 + iRec3[1];
			iRec2[0] = ((iTemp1) ? 0 : (iSlow9 + iRec2[1] + (iTemp2 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = 5.9604645e-08f * float(iRec2[0] >> 6);
			float fTemp4 = fTemp3 + 0.2f * std::sin(6.2831855f * (fTemp3 - std::floor(fTemp3)));
			int iTemp5 = iSlow14 + iRec5[1];
			iRec4[0] = ((iTemp1) ? 0 : (iSlow15 + iRec4[1] + (iTemp5 >> 24)) & 1073741823);
			iRec5[0] = ((iTemp1) ? 0 : iTemp5 & 16777215);
			float fTemp6 = 5.9604645e-08f * float(iRec4[0] >> 6) + fSlow10 * std::sin(6.2831855f * (fTemp4 - std::floor(fTemp4))) * std::max<float>(0.0f, std::min<float>(fSlow3 * fRec1[0], 1.0f) - fConst3 * fTemp0);
			output0[i0] = FAUSTFLOAT(fSlow16 * std::sin(6.2831855f * (fTemp6 - std::floor(fTemp6))) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * fTemp0)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			iRec5[1] = iRec5[0];
		}
	}
};
dsp* makeFn_laserharp()    { return new Fn_laserharp(); }

class Fn_ringleadSIG0 {
  private:
	int iVec2[2];
	int iRec2[2];
  public:
	int getNumInputsFn_ringleadSIG0() {
		return 0;
	}
	int getNumOutputsFn_ringleadSIG0() {
		return 1;
	}
	void instanceInitFn_ringleadSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec2[l5] = 0;
		}
	}
	void fillFn_ringleadSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec2[0] = (iVec2[1] + iRec2[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec2[0]));
			iVec2[1] = iVec2[0];
			iRec2[1] = iRec2[0];
		}
	}
};
static Fn_ringleadSIG0* newFn_ringleadSIG0() { return (Fn_ringleadSIG0*)new Fn_ringleadSIG0(); }
static void deleteFn_ringleadSIG0(Fn_ringleadSIG0* dsp) { delete dsp; }
static float ftbl0Fn_ringleadSIG0[65536];
static float Fn_ringlead_faustpower2_f(float value) {
	return value * value;
}
class Fn_ringlead : public dsp {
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
	FAUSTFLOAT fHslider2;
	float fConst3;
	int iRec3[2];
	int iRec4[2];
	FAUSTFLOAT fHslider3;
	int iRec6[2];
	int iRec7[2];
	float fVec3[2];
	float fConst4;
	int IOTA0;
	float fVec4[4096];
	float fConst5;
	float fConst6;
	float fRec5[2];
	FAUSTFLOAT fHslider4;
 public:
	Fn_ringlead() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fn_ringleadSIG0* sig0 = newFn_ringleadSIG0();
		sig0->instanceInitFn_ringleadSIG0(sample_rate);
		sig0->fillFn_ringleadSIG0(65536, ftbl0Fn_ringleadSIG0);
		deleteFn_ringleadSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.15f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.008f * fConst0);
		fConst3 = 1.0f / fConst0;
		fConst4 = 0.25f * fConst0;
		fConst5 = 0.5f * fConst0;
		fConst6 = 1.0f - 48.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(2.2e+02f);
		fHslider1 = FAUSTFLOAT(1.5f);
		fHslider2 = FAUSTFLOAT(1.0f);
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
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec3[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec4[l7] = 0;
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
		IOTA0 = 0;
		for (int l11 = 0; l11 < 4096; l11 = l11 + 1) {
			fVec4[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec5[l12] = 0.0f;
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
	virtual Fn_ringlead* clone() {
		return new Fn_ringlead();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Ratio", &fHslider1, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.25f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.00575f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("Drift", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->addHorizontalSlider("Ring", &fHslider3, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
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
		float fSlow4 = fConst3 * (float(fHslider2) + float(fHslider1) * fSlow3);
		float fSlow5 = 1.0737418e+09f * (fSlow4 - std::rint(fSlow4));
		float fSlow6 = std::floor(fSlow5);
		int iSlow7 = int(16777216.0f * (fSlow5 - fSlow6));
		int iSlow8 = int(fSlow6);
		float fSlow9 = float(fHslider3);
		float fSlow10 = 8.0f * fSlow9;
		float fSlow11 = 4.0f * (1.0f - fSlow9);
		float fSlow12 = std::max<float>(fSlow3, 23.44895f);
		float fSlow13 = std::max<float>(2e+01f, std::fabs(fSlow12));
		float fSlow14 = fConst3 * fSlow13;
		float fSlow15 = 1.0737418e+09f * (fSlow14 - std::rint(fSlow14));
		float fSlow16 = std::floor(fSlow15);
		int iSlow17 = int(16777216.0f * (fSlow15 - fSlow16));
		int iSlow18 = int(fSlow16);
		float fSlow19 = fConst4 / fSlow13;
		float fSlow20 = std::max<float>(0.0f, std::min<float>(8191.0f, fConst5 / fSlow12));
		int iSlow21 = int(fSlow20);
		int iSlow22 = iSlow21 + 1;
		float fSlow23 = std::floor(fSlow20);
		float fSlow24 = fSlow20 - fSlow23;
		float fSlow25 = fSlow23 + (1.0f - fSlow20);
		float fSlow26 = fConst3 * fSlow3 * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow7 + iRec4[1];
			iRec3[0] = ((iTemp0) ? 0 : (iSlow8 + iRec3[1] + (iTemp1 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			int iTemp2 = iSlow17 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow18 + iRec6[1] + (iTemp2 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp2 & 16777215);
			float fTemp3 = Fn_ringlead_faustpower2_f(1.1920929e-07f * float(iRec6[0] >> 6) + -1.0f);
			fVec3[0] = fTemp3;
			float fTemp4 = fSlow19 * float(iVec0[1]) * (fTemp3 - fVec3[1]);
			fVec4[IOTA0 & 4095] = fTemp4;
			fRec5[0] = fConst6 * fRec5[1] + fTemp4 - (fSlow25 * fVec4[(IOTA0 - iSlow21) & 4095] + fSlow24 * fVec4[(IOTA0 - iSlow22) & 4095]);
			output0[i0] = FAUSTFLOAT(fSlow26 * fRec5[0] * (fSlow11 + fSlow10 * ftbl0Fn_ringleadSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec3[0] >> 6)), 65535))]) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fVec3[1] = fVec3[0];
			IOTA0 = IOTA0 + 1;
			fRec5[1] = fRec5[0];
		}
	}
};
dsp* makeFn_ringlead()    { return new Fn_ringlead(); }

/* link with : "" */
class Fn_feedback : public dsp {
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
	FAUSTFLOAT fHslider1;
	float fConst4;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst5;
	int iRec7[2];
	int iRec8[2];
	int iRec10[2];
	float fConst6;
	float fRec11[2];
	int IOTA0;
	float fVec2[2];
	float fRec9[16384];
	FAUSTFLOAT fHslider4;
	float fRec4[2];
	float fRec5[2];
	float fConst8;
	float fConst9;
	float fRec2[2];
	FAUSTFLOAT fHslider5;
 public:
	Fn_feedback() {}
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
		fConst3 = 3.1415927f / fConst0;
		fConst4 = 1.0f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst5 = 2.0f / fConst0;
		fConst6 = std::exp(-(5e+02f / fConst0));
		float fConst7 = std::tan(std::max<float>(0.0f, std::min<float>(376.99112f / fConst0, 1.5676547f)));
		fConst8 = std::min<float>(3.4028235e+38f, 1.0f / (fConst7 + 1.0f));
		fConst9 = 2.0f * fConst7 * fConst8;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(4.2e+03f);
		fHslider1 = FAUSTFLOAT(0.4f);
		fHslider2 = FAUSTFLOAT(1.2f);
		fHslider3 = FAUSTFLOAT(2.2e+02f);
		fHslider4 = FAUSTFLOAT(24.0f);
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
			iRec7[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec8[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec10[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec11[l7] = 0.0f;
		}
		IOTA0 = 0;
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 16384; l9 = l9 + 1) {
			fRec9[l9] = 0.0f;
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
	virtual Fn_feedback* clone() {
		return new Fn_feedback();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "scale", "log");
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("Bloom", &fHslider2, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.1f), FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0059f));
		ui_interface->declare(&fHslider1, "2", "");
		ui_interface->addHorizontalSlider("Feedback", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Drive", &fHslider4, FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(48.0f), FAUSTFLOAT(0.048f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speaker", &fHslider0, FAUSTFLOAT(4.2e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(9e+03f), FAUSTFLOAT(7.8f));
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
		float fSlow3 = std::tan(std::max<float>(0.0f, std::min<float>(fConst3 * float(fHslider0), 1.5676547f)));
		float fSlow4 = fSlow3 + 1.4142135f;
		float fSlow5 = float(fHslider1);
		float fSlow6 = fConst4 * fSlow5;
		float fSlow7 = fSlow5 / std::max<float>(1.0f, fConst0 * float(fHslider2));
		float fSlow8 = float(fHslider3);
		float fSlow9 = fConst5 * fSlow8;
		float fSlow10 = 1.0737418e+09f * (fSlow9 - std::rint(fSlow9));
		float fSlow11 = std::floor(fSlow10);
		int iSlow12 = int(16777216.0f * (fSlow10 - fSlow11));
		int iSlow13 = int(fSlow11);
		float fSlow14 = std::max<float>(3.0f, fConst0 / fSlow8 + -2.7f);
		float fSlow15 = fSlow14 + -1.499995f;
		int iSlow16 = int(std::min<float>(8196.0f, std::max<float>(-4.0f, fSlow15)));
		int iSlow17 = std::min<int>(8196, std::max<int>(0, iSlow16 + 4)) + 1;
		float fSlow18 = std::floor(fSlow15);
		float fSlow19 = fSlow14 + (-3.0f - fSlow18);
		float fSlow20 = fSlow14 + (-2.0f - fSlow18);
		float fSlow21 = fSlow14 + (-1.0f - fSlow18);
		float fSlow22 = fSlow14 - fSlow18;
		float fSlow23 = fSlow22 * fSlow21;
		float fSlow24 = fSlow23 * fSlow20;
		float fSlow25 = 0.041666668f * fSlow24 * fSlow19;
		int iSlow26 = std::min<int>(8196, std::max<int>(0, iSlow16 + 3)) + 1;
		float fSlow27 = 0.16666667f * fSlow24;
		int iSlow28 = std::min<int>(8196, std::max<int>(0, iSlow16 + 2)) + 1;
		float fSlow29 = 0.25f * fSlow23;
		int iSlow30 = std::min<int>(8196, std::max<int>(0, iSlow16 + 1)) + 1;
		float fSlow31 = 0.16666667f * fSlow22;
		int iSlow32 = std::min<int>(8196, std::max<int>(0, iSlow16)) + 1;
		float fSlow33 = 0.041666668f * fSlow21;
		float fSlow34 = fSlow14 + (-4.0f - fSlow18);
		float fSlow35 = std::pow(0.001f, 0.33333334f / fSlow8);
		float fSlow36 = std::pow(1e+01f, 0.05f * float(fHslider4));
		float fSlow37 = fSlow3 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow3 * fSlow4 + 1.0f));
		float fSlow38 = 2.0f * fSlow37;
		float fSlow39 = 2.0f * fSlow3;
		float fSlow40 = 0.6f * float(fHslider5);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = float(iRec0[0]);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp1 = 1 - iVec0[1];
			int iTemp2 = iSlow12 + iRec8[1];
			iRec7[0] = ((iTemp1) ? 0 : (iSlow13 + iRec7[1] + (iTemp2 >> 24)) & 1073741823);
			iRec8[0] = ((iTemp1) ? 0 : iTemp2 & 16777215);
			float fTemp3 = 5.9604645e-08f * float(iRec7[0] >> 6);
			iRec10[0] = 1103515245 * iRec10[1] + 12345;
			float fTemp4 = fSlow0 - fVec1[1];
			float fTemp5 = fTemp4 * float(fTemp4 > 0.0f);
			float fTemp6 = ((fTemp5 > fRec11[1]) ? 0.0f : fConst6);
			fRec11[0] = fTemp5 * (1.0f - fTemp6) + fRec11[1] * fTemp6;
			float fTemp7 = fSlow34 * (fSlow19 * (fSlow20 * (fSlow33 * fRec9[(IOTA0 - iSlow32) & 16383] - fSlow31 * fRec9[(IOTA0 - iSlow30) & 16383]) + fSlow29 * fRec9[(IOTA0 - iSlow28) & 16383]) - fSlow27 * fRec9[(IOTA0 - iSlow26) & 16383]) + fSlow25 * fRec9[(IOTA0 - iSlow17) & 16383];
			fVec2[0] = fTemp7;
			fRec9[IOTA0 & 16383] = fSlow35 * (0.9f * fTemp7 + 0.1f * fVec2[1]) + 6.9849193e-10f * fRec11[0] * float(iRec10[0]);
			float fTemp8 = tanhf(fSlow36 * (fRec9[IOTA0 & 16383] + std::sin(6.2831855f * (fTemp3 - std::floor(fTemp3))) * std::max<float>(0.0f, std::min<float>(fSlow7 * fRec1[0], fSlow5) - fSlow6 * fTemp0)));
			float fTemp9 = fTemp8 - (fSlow4 * fRec4[1] + fRec5[1]);
			fRec4[0] = fRec4[1] + fSlow38 * fTemp9;
			float fTemp10 = fRec4[1] + fSlow37 * fTemp9;
			fRec5[0] = fRec5[1] + fSlow39 * fTemp10;
			float fRec6 = fRec5[1] + fSlow3 * fTemp10;
			float fTemp11 = fRec6 - fRec2[1];
			fRec2[0] = fRec2[1] + fConst9 * fTemp11;
			float fRec3 = fConst8 * fTemp11;
			output0[i0] = FAUSTFLOAT(fSlow40 * fRec3 * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * fTemp0)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec10[1] = iRec10[0];
			fRec11[1] = fRec11[0];
			IOTA0 = IOTA0 + 1;
			fVec2[1] = fVec2[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFn_feedback()    { return new Fn_feedback(); }

class Fn_trumpetSIG0 {
  private:
	int iVec2[2];
	int iRec5[2];
  public:
	int getNumInputsFn_trumpetSIG0() {
		return 0;
	}
	int getNumOutputsFn_trumpetSIG0() {
		return 1;
	}
	void instanceInitFn_trumpetSIG0(int sample_rate) {
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iVec2[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec5[l6] = 0;
		}
	}
	void fillFn_trumpetSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec5[0] = (iVec2[1] + iRec5[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec2[1] = iVec2[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fn_trumpetSIG0* newFn_trumpetSIG0() { return (Fn_trumpetSIG0*)new Fn_trumpetSIG0(); }
static void deleteFn_trumpetSIG0(Fn_trumpetSIG0* dsp) { delete dsp; }
static float ftbl0Fn_trumpetSIG0[65536];
class Fn_trumpet : public dsp {
 private:
	FAUSTFLOAT fButton0;
	float fVec0[2];
	int iVec1[2];
	float fRec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst2;
	int iRec1[2];
	float fConst3;
	float fConst4;
	float fConst5;
	float fRec4[2];
	float fConst6;
	int iConst10;
	int iConst11;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst12;
	int iRec2[2];
	int iRec3[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
 public:
	Fn_trumpet() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fn_trumpetSIG0* sig0 = newFn_trumpetSIG0();
		sig0->instanceInitFn_trumpetSIG0(sample_rate);
		sig0->fillFn_trumpetSIG0(65536, ftbl0Fn_trumpetSIG0);
		deleteFn_trumpetSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		float fConst1 = std::max<float>(1.0f, 0.15f * fConst0);
		fConst2 = 0.15f / fConst1;
		fConst3 = 1.0f / std::max<float>(1.0f, 0.1f * fConst0);
		fConst4 = 0.3f / fConst1;
		fConst5 = std::exp(-(33.333332f / fConst0));
		fConst6 = 1.0f / std::max<float>(1.0f, 0.5f * fConst0);
		float fConst7 = 5.2f / fConst0;
		float fConst8 = 1.0737418e+09f * (fConst7 - std::rint(fConst7));
		float fConst9 = std::floor(fConst8);
		iConst10 = int(16777216.0f * (fConst8 - fConst9));
		iConst11 = int(fConst9);
		fConst12 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.05f);
		fHslider1 = FAUSTFLOAT(0.005f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.7f);
		fHslider4 = FAUSTFLOAT(0.8f);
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
			iRec1[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec4[l4] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec6[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec7[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec2[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec3[l10] = 0;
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
	virtual Fn_trumpet* clone() {
		return new Fn_trumpet();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider3, "1", "");
		ui_interface->addHorizontalSlider("Edge", &fHslider3, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.002f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Lips", &fHslider0, FAUSTFLOAT(0.05f), FAUSTFLOAT(0.005f), FAUSTFLOAT(0.4f), FAUSTFLOAT(0.000395f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Vibrato", &fHslider1, FAUSTFLOAT(0.005f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.02f), FAUSTFLOAT(2e-05f));
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(2.2e+02f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider4, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addButton("gate", &fButton0);
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = float(fButton0);
		float fSlow1 = float(fSlow0 > 0.0f);
		float fSlow2 = std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow3 = 1.0f / fSlow2;
		int iSlow4 = fSlow0 == 0.0f;
		float fSlow5 = float(fHslider1);
		float fSlow6 = fConst12 * float(fHslider2);
		float fSlow7 = float(fHslider4);
		float fSlow8 = fSlow7 * float(fHslider3);
		float fSlow9 = 0.8f * fSlow7;
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			fVec0[0] = fSlow0;
			iVec1[0] = 1;
			fRec0[0] = fSlow1 + fRec0[1] * float(fVec0[1] >= fSlow0);
			float fTemp0 = fSlow3 * fRec0[0];
			float fTemp1 = fSlow2 - fRec0[0];
			iRec1[0] = iSlow4 * (iRec1[1] + 1);
			float fTemp2 = fConst3 * float(iRec1[0]);
			float fTemp3 = 1.0f - fTemp2;
			int iTemp4 = 1 - iVec1[1];
			float fTemp5 = fSlow0 - fVec0[1];
			float fTemp6 = fTemp5 * float(fTemp5 > 0.0f);
			float fTemp7 = ((fTemp6 > fRec4[1]) ? 0.0f : fConst5);
			fRec4[0] = fTemp6 * (1.0f - fTemp7) + fRec4[1] * fTemp7;
			int iTemp8 = iConst10 + iRec7[1];
			iRec6[0] = ((iTemp4) ? 0 : (iConst11 + iRec6[1] + (iTemp8 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp4) ? 0 : iTemp8 & 16777215);
			float fTemp9 = fSlow6 * (fSlow5 * ftbl0Fn_trumpetSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))] * std::max<float>(0.0f, std::min<float>(fConst6 * fRec0[0], 1.0f) - fTemp2) + (1.0f - 0.03f * fRec4[0]));
			float fTemp10 = 1.0737418e+09f * (fTemp9 - std::rint(fTemp9));
			float fTemp11 = std::floor(fTemp10);
			int iTemp12 = iRec3[1] + int(16777216.0f * (fTemp10 - fTemp11));
			iRec2[0] = ((iTemp4) ? 0 : (iRec2[1] + int(fTemp11) + (iTemp12 >> 24)) & 1073741823);
			iRec3[0] = ((iTemp4) ? 0 : iTemp12 & 16777215);
			float fTemp13 = 5.9604645e-08f * float(iRec2[0] >> 6);
			float fTemp14 = fTemp13 + fSlow8 * std::sin(6.2831855f * (fTemp13 - std::floor(fTemp13))) * std::max<float>(0.0f, std::min<float>(fTemp0, std::max<float>(fConst4 * fTemp1 + 1.0f, 0.7f)) * fTemp3);
			output0[i0] = FAUSTFLOAT(fSlow9 * std::sin(6.2831855f * (fTemp14 - std::floor(fTemp14))) * std::max<float>(0.0f, fTemp3 * std::min<float>(fTemp0, std::max<float>(fConst2 * fTemp1 + 1.0f, 0.85f))));
			fVec0[1] = fVec0[0];
			iVec1[1] = iVec1[0];
			fRec0[1] = fRec0[0];
			iRec1[1] = iRec1[0];
			fRec4[1] = fRec4[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec2[1] = iRec2[0];
			iRec3[1] = iRec3[0];
		}
	}
};
dsp* makeFn_trumpet()    { return new Fn_trumpet(); }

class Fn_thereminSIG0 {
  private:
	int iVec2[2];
	int iRec5[2];
  public:
	int getNumInputsFn_thereminSIG0() {
		return 0;
	}
	int getNumOutputsFn_thereminSIG0() {
		return 1;
	}
	void instanceInitFn_thereminSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec5[l5] = 0;
		}
	}
	void fillFn_thereminSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec5[0] = (iVec2[1] + iRec5[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec2[1] = iVec2[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fn_thereminSIG0* newFn_thereminSIG0() { return (Fn_thereminSIG0*)new Fn_thereminSIG0(); }
static void deleteFn_thereminSIG0(Fn_thereminSIG0* dsp) { delete dsp; }
static float ftbl0Fn_thereminSIG0[65536];
class Fn_theremin : public dsp {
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
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fVec3[2];
	FAUSTFLOAT fHslider3;
	float fRec8[2];
	int iRec3[2];
	int iRec4[2];
	float fVec4[2];
	float fConst4;
	float fRec2[2];
	FAUSTFLOAT fHslider4;
 public:
	Fn_theremin() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fn_thereminSIG0* sig0 = newFn_thereminSIG0();
		sig0->instanceInitFn_thereminSIG0(sample_rate);
		sig0->fillFn_thereminSIG0(65536, ftbl0Fn_thereminSIG0);
		deleteFn_thereminSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.25f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.09f * fConst0);
		fConst3 = 1.0f / fConst0;
		fConst4 = std::pow(0.995f, 4.41e+04f / fConst0);
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(5.8f);
		fHslider1 = FAUSTFLOAT(0.012f);
		fHslider2 = FAUSTFLOAT(2.2e+02f);
		fHslider3 = FAUSTFLOAT(0.09f);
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
			iRec6[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec7[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fVec3[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec8[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec3[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			iRec4[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fVec4[l12] = 0.0f;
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
	virtual Fn_theremin* clone() {
		return new Fn_theremin();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("Shake", &fHslider1, FAUSTFLOAT(0.012f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.05f), FAUSTFLOAT(5e-05f));
		ui_interface->declare(&fHslider0, "2", "");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(5.8f), FAUSTFLOAT(2.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider3, "3", "");
		ui_interface->declare(&fHslider3, "scale", "log");
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("Slide", &fHslider3, FAUSTFLOAT(0.09f), FAUSTFLOAT(0.005f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.000995f));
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
		float fSlow3 = fConst3 * float(fHslider0);
		float fSlow4 = 1.0737418e+09f * (fSlow3 - std::rint(fSlow3));
		float fSlow5 = std::floor(fSlow4);
		int iSlow6 = int(16777216.0f * (fSlow4 - fSlow5));
		int iSlow7 = int(fSlow5);
		float fSlow8 = float(fHslider1);
		float fSlow9 = float(fHslider2);
		float fSlow10 = float(fHslider3);
		int iSlow11 = std::fabs(fSlow10) < 1.1920929e-07f;
		float fSlow12 = ((iSlow11) ? 0.0f : std::exp(-(fConst3 / ((iSlow11) ? 1.0f : fSlow10))));
		float fSlow13 = 0.9f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow6 + iRec7[1];
			iRec6[0] = ((iTemp0) ? 0 : (iSlow7 + iRec6[1] + (iTemp1 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			fVec3[0] = fSlow9;
			fRec8[0] = fSlow12 * (std::min<float>(3.4028235e+38f, fVec3[1] - fSlow9) + fRec8[1]);
			float fTemp2 = fConst3 * (fSlow9 + fRec8[0]) * (fSlow8 * ftbl0Fn_thereminSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))] + 1.0f);
			float fTemp3 = 1.0737418e+09f * (fTemp2 - std::rint(fTemp2));
			float fTemp4 = std::floor(fTemp3);
			int iTemp5 = iRec4[1] + int(16777216.0f * (fTemp3 - fTemp4));
			iRec3[0] = ((iTemp0) ? 0 : (iRec3[1] + int(fTemp4) + (iTemp5 >> 24)) & 1073741823);
			iRec4[0] = ((iTemp0) ? 0 : iTemp5 & 16777215);
			float fTemp6 = 5.9604645e-08f * float(iRec3[0] >> 6);
			float fTemp7 = std::sin(6.2831855f * (fTemp6 - std::floor(fTemp6)));
			float fTemp8 = fTemp7 * (0.25f * fTemp7 + 1.0f);
			fVec4[0] = fTemp8;
			fRec2[0] = fConst4 * fRec2[1] + fTemp8 - fVec4[1];
			output0[i0] = FAUSTFLOAT(fSlow13 * fRec2[0] * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * float(iRec0[0]))));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			fVec3[1] = fVec3[0];
			fRec8[1] = fRec8[0];
			iRec3[1] = iRec3[0];
			iRec4[1] = iRec4[0];
			fVec4[1] = fVec4[0];
			fRec2[1] = fRec2[0];
		}
	}
};
dsp* makeFn_theremin()    { return new Fn_theremin(); }

class Fn_talkSIG0 {
  private:
	int iVec2[2];
	int iRec5[2];
  public:
	int getNumInputsFn_talkSIG0() {
		return 0;
	}
	int getNumOutputsFn_talkSIG0() {
		return 1;
	}
	void instanceInitFn_talkSIG0(int sample_rate) {
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iVec2[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			iRec5[l5] = 0;
		}
	}
	void fillFn_talkSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec5[0] = (iVec2[1] + iRec5[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec5[0]));
			iVec2[1] = iVec2[0];
			iRec5[1] = iRec5[0];
		}
	}
};
static Fn_talkSIG0* newFn_talkSIG0() { return (Fn_talkSIG0*)new Fn_talkSIG0(); }
static void deleteFn_talkSIG0(Fn_talkSIG0* dsp) { delete dsp; }
static float ftbl0Fn_talkSIG0[65536];
class Fn_talk : public dsp {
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
	float fConst4;
	int iConst8;
	int iConst9;
	int iRec6[2];
	int iRec7[2];
	FAUSTFLOAT fHslider3;
	float fConst10;
	int iRec8[2];
	int iRec9[2];
	float fRec2[2];
	float fRec3[2];
	float fRec11[2];
	float fRec12[2];
	float fRec14[2];
	float fRec15[2];
	FAUSTFLOAT fHslider4;
 public:
	Fn_talk() {}
	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	static void classInit(int sample_rate) {
		Fn_talkSIG0* sig0 = newFn_talkSIG0();
		sig0->instanceInitFn_talkSIG0(sample_rate);
		sig0->fillFn_talkSIG0(65536, ftbl0Fn_talkSIG0);
		deleteFn_talkSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = 1.0f / std::max<float>(1.0f, 0.12f * fConst0);
		fConst2 = 1.0f / std::max<float>(1.0f, 0.02f * fConst0);
		fConst3 = 1.0f / std::max<float>(1.0f, 0.2f * fConst0);
		fConst4 = 3.1415927f / fConst0;
		float fConst5 = 5.4f / fConst0;
		float fConst6 = 1.0737418e+09f * (fConst5 - std::rint(fConst5));
		float fConst7 = std::floor(fConst6);
		iConst8 = int(16777216.0f * (fConst6 - fConst7));
		iConst9 = int(fConst7);
		fConst10 = 1.0f / fConst0;
	}
	virtual void instanceResetUserInterface() {
		fButton0 = FAUSTFLOAT(0.0f);
		fHslider0 = FAUSTFLOAT(0.25f);
		fHslider1 = FAUSTFLOAT(0.0f);
		fHslider2 = FAUSTFLOAT(1.0f);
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
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			iRec6[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			iRec7[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			iRec8[l8] = 0;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iRec9[l9] = 0;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec2[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec3[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec11[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec12[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec14[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec15[l15] = 0.0f;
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
	virtual Fn_talk* clone() {
		return new Fn_talk();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider1, "1", "");
		ui_interface->addHorizontalSlider("From", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "2", "");
		ui_interface->addHorizontalSlider("To", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "3", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("Time", &fHslider0, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.02f), FAUSTFLOAT(3.0f), FAUSTFLOAT(0.00298f));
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
		float fSlow3 = 1.0f / std::max<float>(1.0f, fConst0 * float(fHslider0));
		float fSlow4 = float(fHslider1);
		float fSlow5 = float(fHslider2) - fSlow4;
		float fSlow6 = float(fHslider3);
		float fSlow7 = 2.4f * float(fHslider4);
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			fVec1[0] = fSlow0;
			iRec0[0] = iSlow1 * (iRec0[1] + 1);
			float fTemp0 = float(iRec0[0]);
			fRec1[0] = fSlow2 + fRec1[1] * float(fVec1[1] >= fSlow0);
			float fTemp1 = fSlow4 + fSlow5 * std::max<float>(0.0f, std::min<float>(fSlow3 * fRec1[0], 1.0f) - fConst3 * fTemp0);
			float fTemp2 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * (5.6e+02f * fTemp1 + 2.44e+03f), 1.5676547f)));
			int iTemp3 = 1 - iVec0[1];
			int iTemp4 = iConst8 + iRec7[1];
			iRec6[0] = ((iTemp3) ? 0 : (iConst9 + iRec6[1] + (iTemp4 >> 24)) & 1073741823);
			iRec7[0] = ((iTemp3) ? 0 : iTemp4 & 16777215);
			float fTemp5 = std::fabs(fSlow6 * (0.004f * ftbl0Fn_talkSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec6[0] >> 6)), 65535))] + 1.0f));
			float fTemp6 = fConst10 * fTemp5;
			float fTemp7 = 1.0737418e+09f * (fTemp6 - std::floor(fTemp6));
			float fTemp8 = std::floor(fTemp7);
			int iTemp9 = iRec9[1] + int(16777216.0f * (fTemp7 - fTemp8));
			int iTemp10 = iRec8[1] + int(fTemp8) + (iTemp9 >> 24);
			iRec8[0] = iTemp10 & 1073741823;
			iRec9[0] = iTemp9 & 16777215;
			int iRec10 = iTemp10;
			float fTemp11 = float(iRec10 & 1073741823);
			float fTemp12 = 2.0f * ((iRec10 > 1073741823) ? 9.313226e-10f * fTemp11 * (1.0f - fConst0 / std::max<float>(1.1920929e-07f, fTemp5)) + 1.0f : 9.313226e-10f * fTemp11);
			float fTemp13 = fRec2[1] + fTemp2 * (fTemp12 + fRec2[1] * (-0.11111111f - fTemp2) + (-1.0f - (fTemp6 + fRec3[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp2 * (fTemp2 + 0.11111111f) + 1.0f));
			fRec2[0] = 2.0f * fTemp13 - fRec2[1];
			fRec3[0] = 2.0f * (fRec3[1] + fTemp2 * fTemp13) - fRec3[1];
			float fRec4 = 0.41666666f * fTemp13;
			float fTemp14 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * (1.15e+03f * fTemp1 + 1.09e+03f), 1.5676547f)));
			float fTemp15 = fRec11[1] + fTemp14 * (fTemp12 + fRec11[1] * (-0.11111111f - fTemp14) + (-1.0f - (fTemp6 + fRec12[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp14 * (fTemp14 + 0.11111111f) + 1.0f));
			fRec11[0] = 2.0f * fTemp15 - fRec11[1];
			fRec12[0] = 2.0f * (fRec12[1] + fTemp14 * fTemp15) - fRec12[1];
			float fRec13 = 0.5882353f * fTemp15;
			float fTemp16 = std::tan(std::max<float>(0.0f, std::min<float>(fConst4 * (7.3e+02f - 4.3e+02f * fTemp1), 1.5676547f)));
			float fTemp17 = fRec14[1] + fTemp16 * (fTemp12 + fRec14[1] * (-0.11111111f - fTemp16) + (-1.0f - (fTemp6 + fRec15[1]))) * std::min<float>(3.4028235e+38f, 1.0f / (fTemp16 * (fTemp16 + 0.11111111f) + 1.0f));
			fRec14[0] = 2.0f * fTemp17 - fRec14[1];
			fRec15[0] = 2.0f * (fRec15[1] + fTemp16 * fTemp17) - fRec15[1];
			float fRec16 = fTemp17;
			output0[i0] = FAUSTFLOAT(fSlow7 * (fRec16 + fRec13 + fRec4) * std::max<float>(0.0f, std::min<float>(fConst2 * fRec1[0], 1.0f) * (1.0f - fConst1 * fTemp0)));
			iVec0[1] = iVec0[0];
			fVec1[1] = fVec1[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			iRec6[1] = iRec6[0];
			iRec7[1] = iRec7[0];
			iRec8[1] = iRec8[0];
			iRec9[1] = iRec9[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
		}
	}
};
dsp* makeFn_talk()    { return new Fn_talk(); }

/* link with : "" */
static float Fa_silver_faustpower2_f(float value) {
	return value * value;
}
static float Fa_silver_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_silver : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst7;
	float fConst10;
	float fConst11;
	float fConst14;
	float fConst17;
	float fConst18;
	float fConst19;
	float fConst22;
	float fConst25;
	float fConst26;
	float fConst27;
	float fConst28;
	float fConst29;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst30;
	float fConst31;
	FAUSTFLOAT fHslider2;
	float fConst33;
	float fConst34;
	float fRec28[2];
	float fConst36;
	float fConst37;
	float fRec26[2];
	float fConst39;
	float fConst40;
	float fConst41;
	float fRec24[2];
	FAUSTFLOAT fHslider3;
	float fRec30[2];
	FAUSTFLOAT fHslider4;
	float fRec20[2];
	float fRec21[2];
	float fRec22[2];
	float fConst42;
	float fConst43;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fConst44;
	float fConst45;
	float fRec15[2];
	float fConst46;
	float fRec16[2];
	float fConst47;
	float fConst48;
	float fRec12[2];
	float fRec13[2];
	float fConst49;
	float fConst50;
	float fConst51;
	float fRec9[2];
	float fRec10[2];
	float fConst52;
	float fConst53;
	float fConst54;
	float fRec6[2];
	float fRec7[2];
	float fConst55;
	float fConst56;
	float fConst57;
	float fRec3[2];
	float fConst58;
	float fRec4[2];
	float fConst59;
	float fConst60;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[64];
	int iConst63;
	float fConst65;
	int iConst66;
	float fConst67;
	FAUSTFLOAT fHslider6;
 public:
	Fa_silver() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(16336.282f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(2.9e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 10932.742f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(522.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 3860.7273f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		fConst19 = tanhf(0.0f);
		float fConst20 = std::max<float>(0.001f, std::min<float>(112.5f, fConst4)) / fConst0;
		float fConst21 = fConst0 * std::sin(6.2831855f * fConst20);
		fConst22 = 565.4867f / fConst21;
		float fConst23 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst20, 1.5676547f)));
		float fConst24 = std::max<float>(std::fabs(fConst22), 1.0f);
		fConst25 = fConst24 * fConst23;
		fConst26 = 1.0f / fConst24;
		fConst27 = std::tan(std::max<float>(0.0f, std::min<float>(212.05751f / fConst0, 1.5676547f)));
		fConst28 = fConst27 + 1.4142135f;
		fConst29 = tanhf(0.18f);
		fConst30 = 0.5f / fConst0;
		fConst31 = tanhf(0.12f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(94.24778f / fConst0, 1.5676547f)));
		fConst33 = std::min<float>(3.4028235e+38f, 1.0f / (fConst32 + 1.0f));
		fConst34 = 2.0f * fConst32 * fConst33;
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(43982.297f / fConst0, 1.5676547f)));
		fConst36 = fConst35 * std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(6911.504f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = fConst38 * fConst39;
		fConst41 = 2.0f * fConst40;
		fConst42 = std::exp(-(7.142857f / fConst0));
		fConst43 = std::exp(-(2.5e+02f / fConst0));
		fConst44 = fConst27 * std::min<float>(3.4028235e+38f, 1.0f / (fConst27 * fConst28 + 1.0f));
		fConst45 = 2.0f * fConst44;
		fConst46 = 2.0f * fConst27;
		fConst47 = std::min<float>(3.4028235e+38f, 1.0f / (fConst23 * (fConst22 + fConst23) + 1.0f));
		fConst48 = fConst25 * fConst47;
		fConst49 = 798.7712f / fConst21;
		fConst50 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst51 = fConst17 * fConst50;
		fConst52 = 2733.1855f / fConst13;
		fConst53 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst54 = fConst10 * fConst53;
		fConst55 = 19441.47f / fConst6;
		fConst56 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst57 = 2.0f * fConst56;
		fConst58 = 2.0f * fConst1;
		fConst59 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst60 = 2.0f * fConst59;
		float fConst61 = std::max<float>(0.0f, 0.00021f * fConst0);
		int iConst62 = int(std::min<float>(257.0f, fConst61));
		iConst63 = std::min<int>(257, std::max<int>(0, iConst62 + 1));
		float fConst64 = std::floor(fConst61);
		fConst65 = fConst61 - fConst64;
		iConst66 = std::min<int>(257, std::max<int>(0, iConst62));
		fConst67 = fConst64 + (1.0f - fConst61);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(1e+01f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(1.2f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec28[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec26[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec24[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec30[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec20[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec21[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec22[l6] = 0.0f;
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
		IOTA0 = 0;
		for (int l20 = 0; l20 < 64; l20 = l20 + 1) {
			fRec2[l20] = 0.0f;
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
	virtual Fa_silver* clone() {
		return new Fa_silver();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(36.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Bright", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->addHorizontalSlider("Sag", &fHslider5, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider6, "7", "");
		ui_interface->declare(&fHslider6, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::exp(3.4f * (float(fHslider0) + -1.0f));
		float fSlow1 = 3.525e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 4.935e-10f * fSlow0 - 1.974e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -1.2126e-10f) + fSlow1 + 1.41e-10f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 4.70564e-07f * fSlow2;
		float fSlow7 = fSlow2 * (1.17641e-05f * fSlow0 + -4.215336e-06f - fSlow6) + 0.000118691f * fSlow0 + 5.18864e-06f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst30 * fSlow8;
		float fSlow10 = fConst30 * fSlow7;
		float fSlow11 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.02503f * fSlow0;
		float fSlow14 = 0.00047f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 3e-05f * fSlow15 + fSlow14 + fSlow13 + 0.0010012f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 4.41e-07f * fSlow15 + fSlow2 * (4.84664e-07f - fSlow6) + fSlow0 * (1.17641e-05f * fSlow2 + 1.191e-06f) + 4.764e-08f;
		float fSlow21 = fSlow2 * (fSlow3 + 1.974e-11f) + fSlow15 * (fSlow1 + 1.41e-10f * (1.0f - fSlow2)) + fConst30 * fSlow7 * fSlow17 * (fSlow20 + fConst30 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.0157312f;
		float fSlow23 = Fa_silver_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst30 * fSlow8 * (fConst30 * fSlow18 * fSlow23 * (fSlow22 + fConst30 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst30 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst30 * fSlow7 * Fa_silver_faustpower2_f(fSlow4) * fSlow5 * Fa_silver_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = float(fHslider5);
		float fSlow31 = 0.6666667f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow11 * (float(input0[i0]) + float(input1[i0])) + 0.12f) - fRec28[1] - fConst31;
			fRec28[0] = fRec28[1] + fConst34 * fTemp0;
			float fRec29 = fConst33 * fTemp0;
			float fTemp1 = fRec29 - fRec26[1];
			fRec26[0] = fRec26[1] + fConst37 * fTemp1;
			float fRec27 = fRec26[1] + fConst36 * fTemp1;
			float fTemp2 = fRec27 - fRec24[1];
			fRec24[0] = fRec24[1] + fConst41 * fTemp2;
			float fRec25 = fConst39 * fTemp2;
			float fTemp3 = fRec27 - fRec30[1];
			fRec30[0] = fRec30[1] + fConst41 * fTemp3;
			float fRec31 = fRec30[1] + fConst40 * fTemp3;
			float fTemp4 = fRec31 + fSlow12 * fRec25;
			float fTemp5 = fRec20[1] + fSlow5 * (fSlow21 * fTemp4 + fSlow10 * (fRec21[1] + fSlow9 * fRec22[1]));
			float fTemp6 = fSlow24 * fTemp5;
			float fTemp7 = fSlow9 * (fRec22[1] + fSlow28 * (fSlow16 * fTemp4 - fSlow27 * fTemp5 - fSlow26 * fTemp5));
			fRec20[0] = 2.0f * (fRec20[1] + fSlow9 * (fTemp7 + fSlow25 * fTemp4 + fRec21[1] - fTemp6)) - fRec20[1];
			fRec21[0] = 2.0f * (fRec21[1] + fTemp7) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] - fSlow29 * fTemp5) - fRec22[1];
			float fRec23 = fTemp6;
			float fTemp8 = tanhf(9.0f * fRec23 + 0.18f) - fConst29;
			float fTemp9 = std::fabs(fTemp8);
			float fTemp10 = ((fTemp9 > fRec19[1]) ? fConst43 : fConst42);
			fRec19[0] = fTemp9 * (1.0f - fTemp10) + fRec19[1] * fTemp10;
			float fTemp11 = tanhf(1.5f * (fTemp8 / (fSlow30 * fRec19[0] + 1.0f)));
			float fTemp12 = fTemp11 - (fConst28 * fRec15[1] + fRec16[1]) - fConst19;
			fRec15[0] = fRec15[1] + fConst45 * fTemp12;
			float fTemp13 = fRec15[1] + fConst44 * fTemp12;
			fRec16[0] = fRec16[1] + fConst46 * fTemp13;
			float fRec17 = fTemp13;
			float fRec18 = fRec16[1] + fConst27 * fTemp13;
			float fTemp14 = fTemp11 - (fRec18 + 1.4142135f * fRec17 + fConst26 * (fConst26 * (fConst25 * fRec12[1] + fRec13[1]) + fConst22 * fRec12[1])) - fConst19;
			float fTemp15 = fRec12[1] + fConst48 * fTemp14;
			fRec12[0] = 2.0f * fTemp15 - fRec12[1];
			float fTemp16 = fRec13[1] + fConst25 * fTemp15;
			fRec13[0] = 2.0f * fTemp16 - fRec13[1];
			float fRec14 = fConst47 * fTemp14 + fConst26 * (fConst26 * fTemp16 + fConst49 * fTemp15);
			float fTemp17 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp18 = fRec9[1] + fConst51 * fTemp17;
			fRec9[0] = 2.0f * fTemp18 - fRec9[1];
			float fTemp19 = fRec10[1] + fConst17 * fTemp18;
			fRec10[0] = 2.0f * fTemp19 - fRec10[1];
			float fRec11 = fConst50 * fTemp17 + fConst18 * (fConst18 * fTemp19 + fConst52 * fTemp18);
			float fTemp20 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp21 = fRec6[1] + fConst54 * fTemp20;
			fRec6[0] = 2.0f * fTemp21 - fRec6[1];
			float fTemp22 = fRec7[1] + fConst10 * fTemp21;
			fRec7[0] = 2.0f * fTemp22 - fRec7[1];
			float fRec8 = fConst53 * fTemp20 + fConst11 * (fConst11 * fTemp22 + fConst55 * fTemp21);
			float fTemp23 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst57 * fTemp23;
			float fTemp24 = fRec3[1] + fConst56 * fTemp23;
			fRec4[0] = fRec4[1] + fConst58 * fTemp24;
			float fRec5 = fRec4[1] + fConst1 * fTemp24;
			float fTemp25 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst60 * fTemp25;
			float fTemp26 = fRec0[1] + fConst59 * fTemp25;
			fRec1[0] = fRec1[1] + fConst58 * fTemp26;
			fRec2[IOTA0 & 63] = fRec1[1] + fConst1 * fTemp26;
			float fTemp27 = fSlow31 * (fRec2[IOTA0 & 63] + 0.5f * (fConst67 * fRec2[(IOTA0 - iConst66) & 63] + fConst65 * fRec2[(IOTA0 - iConst63) & 63]));
			output0[i0] = FAUSTFLOAT(fTemp27);
			output1[i0] = FAUSTFLOAT(fTemp27);
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec30[1] = fRec30[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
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
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFa_silver()    { return new Fa_silver(); }

/* link with : "" */
static float Fa_porch_faustpower2_f(float value) {
	return value * value;
}
static float Fa_porch_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_porch : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst7;
	float fConst10;
	float fConst11;
	float fConst14;
	float fConst17;
	float fConst18;
	float fConst19;
	float fConst22;
	float fConst25;
	float fConst26;
	float fConst27;
	float fConst28;
	float fConst29;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst30;
	float fConst31;
	FAUSTFLOAT fHslider2;
	float fConst33;
	float fConst34;
	float fRec28[2];
	float fConst36;
	float fConst37;
	float fRec26[2];
	float fConst39;
	float fConst40;
	float fConst41;
	float fRec24[2];
	FAUSTFLOAT fHslider3;
	float fRec30[2];
	FAUSTFLOAT fHslider4;
	float fRec20[2];
	float fRec21[2];
	float fRec22[2];
	float fConst42;
	float fConst43;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fConst44;
	float fConst45;
	float fRec15[2];
	float fConst46;
	float fRec16[2];
	float fConst47;
	float fConst48;
	float fRec12[2];
	float fRec13[2];
	float fConst49;
	float fConst50;
	float fConst51;
	float fRec9[2];
	float fRec10[2];
	float fConst52;
	float fConst53;
	float fConst54;
	float fRec6[2];
	float fRec7[2];
	float fConst55;
	float fConst56;
	float fConst57;
	float fRec3[2];
	float fConst58;
	float fRec4[2];
	float fConst59;
	float fConst60;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider6;
 public:
	Fa_porch() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(16964.6f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(3e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 11309.733f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(5.4e+02f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 3993.8557f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		fConst19 = tanhf(0.0f);
		float fConst20 = std::max<float>(0.001f, std::min<float>(162.5f, fConst4)) / fConst0;
		float fConst21 = fConst0 * std::sin(6.2831855f * fConst20);
		fConst22 = 816.8141f / fConst21;
		float fConst23 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst20, 1.5676547f)));
		float fConst24 = std::max<float>(std::fabs(fConst22), 1.0f);
		fConst25 = fConst24 * fConst23;
		fConst26 = 1.0f / fConst24;
		fConst27 = std::tan(std::max<float>(0.0f, std::min<float>(306.3053f / fConst0, 1.5676547f)));
		fConst28 = fConst27 + 1.4142135f;
		fConst29 = tanhf(0.3f);
		fConst30 = 0.5f / fConst0;
		fConst31 = tanhf(0.2f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(94.24778f / fConst0, 1.5676547f)));
		fConst33 = std::min<float>(3.4028235e+38f, 1.0f / (fConst32 + 1.0f));
		fConst34 = 2.0f * fConst32 * fConst33;
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(43982.297f / fConst0, 1.5676547f)));
		fConst36 = fConst35 * std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(6911.504f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = fConst38 * fConst39;
		fConst41 = 2.0f * fConst40;
		fConst42 = std::exp(-(7.142857f / fConst0));
		fConst43 = std::exp(-(2.5e+02f / fConst0));
		fConst44 = fConst27 * std::min<float>(3.4028235e+38f, 1.0f / (fConst27 * fConst28 + 1.0f));
		fConst45 = 2.0f * fConst44;
		fConst46 = 2.0f * fConst27;
		fConst47 = std::min<float>(3.4028235e+38f, 1.0f / (fConst23 * (fConst22 + fConst23) + 1.0f));
		fConst48 = fConst25 * fConst47;
		fConst49 = 1153.7805f / fConst21;
		fConst50 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst51 = fConst17 * fConst50;
		fConst52 = 2827.4333f / fConst13;
		fConst53 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst54 = fConst10 * fConst53;
		fConst55 = 20111.867f / fConst6;
		fConst56 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst57 = 2.0f * fConst56;
		fConst58 = 2.0f * fConst1;
		fConst59 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst60 = 2.0f * fConst59;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(14.0f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(2.5f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec28[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec26[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec24[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec30[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec20[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec21[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec22[l6] = 0.0f;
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
	virtual Fa_porch* clone() {
		return new Fa_porch();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(14.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.04f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Bright", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->addHorizontalSlider("Sag", &fHslider5, FAUSTFLOAT(2.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider6, "7", "");
		ui_interface->declare(&fHslider6, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::exp(3.4f * (float(fHslider0) + -1.0f));
		float fSlow1 = 7.34375e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 4.935e-10f * fSlow0 - 9.4752e-12f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -1.315248e-10f) + fSlow1 + 1.41e-10f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 1.0855872e-07f * fSlow2;
		float fSlow7 = fSlow2 * (5.6541e-06f * fSlow0 + -2.1333412e-06f - fSlow6) + 0.00011998125f * fSlow0 + 3.22239e-06f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst30 * fSlow8;
		float fSlow10 = fConst30 * fSlow7;
		float fSlow11 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.0250625f * fSlow0;
		float fSlow14 = 0.0002256f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 6.25e-05f * fSlow15 + fSlow14 + fSlow13 + 0.0004812f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 9.1875e-07f * fSlow15 + fSlow2 * (1.2265872e-07f - fSlow6) + fSlow0 * (5.6541e-06f * fSlow2 + 2.48125e-06f) + 4.764e-08f;
		float fSlow21 = fSlow2 * (fSlow3 + 9.4752e-12f) + fSlow15 * (fSlow1 + 1.41e-10f * (1.0f - fSlow2)) + fConst30 * fSlow7 * fSlow17 * (fSlow20 + fConst30 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.0152437f;
		float fSlow23 = Fa_porch_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst30 * fSlow8 * (fConst30 * fSlow18 * fSlow23 * (fSlow22 + fConst30 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst30 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst30 * fSlow7 * Fa_porch_faustpower2_f(fSlow4) * fSlow5 * Fa_porch_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = float(fHslider5);
		float fSlow31 = std::pow(1e+01f, 0.05f * (float(fHslider6) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow11 * (float(input0[i0]) + float(input1[i0])) + 0.2f) - fRec28[1] - fConst31;
			fRec28[0] = fRec28[1] + fConst34 * fTemp0;
			float fRec29 = fConst33 * fTemp0;
			float fTemp1 = fRec29 - fRec26[1];
			fRec26[0] = fRec26[1] + fConst37 * fTemp1;
			float fRec27 = fRec26[1] + fConst36 * fTemp1;
			float fTemp2 = fRec27 - fRec24[1];
			fRec24[0] = fRec24[1] + fConst41 * fTemp2;
			float fRec25 = fConst39 * fTemp2;
			float fTemp3 = fRec27 - fRec30[1];
			fRec30[0] = fRec30[1] + fConst41 * fTemp3;
			float fRec31 = fRec30[1] + fConst40 * fTemp3;
			float fTemp4 = fRec31 + fSlow12 * fRec25;
			float fTemp5 = fRec20[1] + fSlow5 * (fSlow21 * fTemp4 + fSlow10 * (fRec21[1] + fSlow9 * fRec22[1]));
			float fTemp6 = fSlow24 * fTemp5;
			float fTemp7 = fSlow9 * (fRec22[1] + fSlow28 * (fSlow16 * fTemp4 - fSlow27 * fTemp5 - fSlow26 * fTemp5));
			fRec20[0] = 2.0f * (fRec20[1] + fSlow9 * (fTemp7 + fSlow25 * fTemp4 + fRec21[1] - fTemp6)) - fRec20[1];
			fRec21[0] = 2.0f * (fRec21[1] + fTemp7) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] - fSlow29 * fTemp5) - fRec22[1];
			float fRec23 = fTemp6;
			float fTemp8 = tanhf(9.0f * fRec23 + 0.3f) - fConst29;
			float fTemp9 = std::fabs(fTemp8);
			float fTemp10 = ((fTemp9 > fRec19[1]) ? fConst43 : fConst42);
			fRec19[0] = fTemp9 * (1.0f - fTemp10) + fRec19[1] * fTemp10;
			float fTemp11 = tanhf(1.5f * (fTemp8 / (fSlow30 * fRec19[0] + 1.0f)));
			float fTemp12 = fTemp11 - (fConst28 * fRec15[1] + fRec16[1]) - fConst19;
			fRec15[0] = fRec15[1] + fConst45 * fTemp12;
			float fTemp13 = fRec15[1] + fConst44 * fTemp12;
			fRec16[0] = fRec16[1] + fConst46 * fTemp13;
			float fRec17 = fTemp13;
			float fRec18 = fRec16[1] + fConst27 * fTemp13;
			float fTemp14 = fTemp11 - (fRec18 + 1.4142135f * fRec17 + fConst26 * (fConst26 * (fConst25 * fRec12[1] + fRec13[1]) + fConst22 * fRec12[1])) - fConst19;
			float fTemp15 = fRec12[1] + fConst48 * fTemp14;
			fRec12[0] = 2.0f * fTemp15 - fRec12[1];
			float fTemp16 = fRec13[1] + fConst25 * fTemp15;
			fRec13[0] = 2.0f * fTemp16 - fRec13[1];
			float fRec14 = fConst47 * fTemp14 + fConst26 * (fConst26 * fTemp16 + fConst49 * fTemp15);
			float fTemp17 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp18 = fRec9[1] + fConst51 * fTemp17;
			fRec9[0] = 2.0f * fTemp18 - fRec9[1];
			float fTemp19 = fRec10[1] + fConst17 * fTemp18;
			fRec10[0] = 2.0f * fTemp19 - fRec10[1];
			float fRec11 = fConst50 * fTemp17 + fConst18 * (fConst18 * fTemp19 + fConst52 * fTemp18);
			float fTemp20 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp21 = fRec6[1] + fConst54 * fTemp20;
			fRec6[0] = 2.0f * fTemp21 - fRec6[1];
			float fTemp22 = fRec7[1] + fConst10 * fTemp21;
			fRec7[0] = 2.0f * fTemp22 - fRec7[1];
			float fRec8 = fConst53 * fTemp20 + fConst11 * (fConst11 * fTemp22 + fConst55 * fTemp21);
			float fTemp23 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst57 * fTemp23;
			float fTemp24 = fRec3[1] + fConst56 * fTemp23;
			fRec4[0] = fRec4[1] + fConst58 * fTemp24;
			float fRec5 = fRec4[1] + fConst1 * fTemp24;
			float fTemp25 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst60 * fTemp25;
			float fTemp26 = fRec0[1] + fConst59 * fTemp25;
			fRec1[0] = fRec1[1] + fConst58 * fTemp26;
			float fRec2 = fRec1[1] + fConst1 * fTemp26;
			float fTemp27 = fSlow31 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp27);
			output1[i0] = FAUSTFLOAT(fTemp27);
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec30[1] = fRec30[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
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
		}
	}
};
dsp* makeFa_porch()    { return new Fa_porch(); }

/* link with : "" */
static float Fa_tweed_faustpower2_f(float value) {
	return value * value;
}
static float Fa_tweed_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_tweed : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst7;
	float fConst10;
	float fConst11;
	float fConst14;
	float fConst17;
	float fConst18;
	float fConst19;
	float fConst22;
	float fConst25;
	float fConst26;
	float fConst27;
	float fConst28;
	float fConst29;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst30;
	float fConst31;
	FAUSTFLOAT fHslider2;
	float fConst33;
	float fConst34;
	float fRec28[2];
	float fConst36;
	float fConst37;
	float fRec26[2];
	float fConst39;
	float fConst40;
	float fConst41;
	float fRec24[2];
	FAUSTFLOAT fHslider3;
	float fRec30[2];
	FAUSTFLOAT fHslider4;
	float fRec20[2];
	float fRec21[2];
	float fRec22[2];
	float fConst42;
	float fConst43;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fConst44;
	float fConst45;
	float fRec15[2];
	float fConst46;
	float fRec16[2];
	float fConst47;
	float fConst48;
	float fRec12[2];
	float fRec13[2];
	float fConst49;
	float fConst50;
	float fConst51;
	float fRec9[2];
	float fRec10[2];
	float fConst52;
	float fConst53;
	float fConst54;
	float fRec6[2];
	float fRec7[2];
	float fConst55;
	float fConst56;
	float fConst57;
	float fRec3[2];
	float fConst58;
	float fRec4[2];
	float fConst59;
	float fConst60;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[64];
	int iConst63;
	float fConst65;
	int iConst66;
	float fConst67;
	FAUSTFLOAT fHslider6;
 public:
	Fa_tweed() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(17592.918f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(3.2e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 12063.716f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(576.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 4260.113f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		fConst19 = tanhf(0.0f);
		float fConst20 = std::max<float>(0.001f, std::min<float>(131.25f, fConst4)) / fConst0;
		float fConst21 = fConst0 * std::sin(6.2831855f * fConst20);
		fConst22 = 659.73444f / fConst21;
		float fConst23 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst20, 1.5676547f)));
		float fConst24 = std::max<float>(std::fabs(fConst22), 1.0f);
		fConst25 = fConst24 * fConst23;
		fConst26 = 1.0f / fConst24;
		fConst27 = std::tan(std::max<float>(0.0f, std::min<float>(247.40042f / fConst0, 1.5676547f)));
		fConst28 = fConst27 + 1.4142135f;
		fConst29 = tanhf(0.45f);
		fConst30 = 0.5f / fConst0;
		fConst31 = tanhf(0.3f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(94.24778f / fConst0, 1.5676547f)));
		fConst33 = std::min<float>(3.4028235e+38f, 1.0f / (fConst32 + 1.0f));
		fConst34 = 2.0f * fConst32 * fConst33;
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(43982.297f / fConst0, 1.5676547f)));
		fConst36 = fConst35 * std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(6911.504f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = fConst38 * fConst39;
		fConst41 = 2.0f * fConst40;
		fConst42 = std::exp(-(7.142857f / fConst0));
		fConst43 = std::exp(-(2.5e+02f / fConst0));
		fConst44 = fConst27 * std::min<float>(3.4028235e+38f, 1.0f / (fConst27 * fConst28 + 1.0f));
		fConst45 = 2.0f * fConst44;
		fConst46 = 2.0f * fConst27;
		fConst47 = std::min<float>(3.4028235e+38f, 1.0f / (fConst23 * (fConst22 + fConst23) + 1.0f));
		fConst48 = fConst25 * fConst47;
		fConst49 = 879.77f / fConst21;
		fConst50 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst51 = fConst17 * fConst50;
		fConst52 = 3015.929f / fConst13;
		fConst53 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst54 = fConst10 * fConst53;
		fConst55 = 24070.277f / fConst6;
		fConst56 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst57 = 2.0f * fConst56;
		fConst58 = 2.0f * fConst1;
		fConst59 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst60 = 2.0f * fConst59;
		float fConst61 = std::max<float>(0.0f, 0.00024f * fConst0);
		int iConst62 = int(std::min<float>(257.0f, fConst61));
		iConst63 = std::min<int>(257, std::max<int>(0, iConst62 + 1));
		float fConst64 = std::floor(fConst61);
		fConst65 = fConst61 - fConst64;
		iConst66 = std::min<int>(257, std::max<int>(0, iConst62));
		fConst67 = fConst64 + (1.0f - fConst61);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(16.0f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(2.0f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec28[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec26[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec24[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec30[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec20[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec21[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec22[l6] = 0.0f;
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
		IOTA0 = 0;
		for (int l20 = 0; l20 < 64; l20 = l20 + 1) {
			fRec2[l20] = 0.0f;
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
	virtual Fa_tweed* clone() {
		return new Fa_tweed();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(16.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(42.0f), FAUSTFLOAT(0.042f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Bright", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->addHorizontalSlider("Sag", &fHslider5, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider6, "7", "");
		ui_interface->declare(&fHslider6, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::exp(3.4f * (float(fHslider0) + -1.0f));
		float fSlow1 = 1.4e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 7.65e-10f * fSlow0 - 1.9125e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -1.5875e-11f) + fSlow1 + 3.5e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 2.53125e-07f * fSlow2;
		float fSlow7 = fSlow2 * (1.0125e-05f * fSlow0 + -2.75625e-07f - fSlow6) + 2.421e-05f * fSlow0 + 7.4525e-07f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst30 * fSlow8;
		float fSlow10 = fConst30 * fSlow7;
		float fSlow11 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.02025f * fSlow0;
		float fSlow14 = 0.0005f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 6.25e-05f * fSlow15 + fSlow14 + fSlow13 + 0.00050625f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 1.4e-07f * fSlow15 + fSlow2 * (2.84375e-07f - fSlow6) + fSlow0 * (1.0125e-05f * fSlow2 + 1.81e-06f) + 4.525e-08f;
		float fSlow21 = fSlow2 * (fSlow3 + 1.9125e-11f) + fSlow15 * (fSlow1 + 3.5e-11f * (1.0f - fSlow2)) + fConst30 * fSlow7 * fSlow17 * (fSlow20 + fConst30 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.00280875f;
		float fSlow23 = Fa_tweed_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst30 * fSlow8 * (fConst30 * fSlow18 * fSlow23 * (fSlow22 + fConst30 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst30 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst30 * fSlow7 * Fa_tweed_faustpower2_f(fSlow4) * fSlow5 * Fa_tweed_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = float(fHslider5);
		float fSlow31 = 0.625f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow11 * (float(input0[i0]) + float(input1[i0])) + 0.3f) - fRec28[1] - fConst31;
			fRec28[0] = fRec28[1] + fConst34 * fTemp0;
			float fRec29 = fConst33 * fTemp0;
			float fTemp1 = fRec29 - fRec26[1];
			fRec26[0] = fRec26[1] + fConst37 * fTemp1;
			float fRec27 = fRec26[1] + fConst36 * fTemp1;
			float fTemp2 = fRec27 - fRec24[1];
			fRec24[0] = fRec24[1] + fConst41 * fTemp2;
			float fRec25 = fConst39 * fTemp2;
			float fTemp3 = fRec27 - fRec30[1];
			fRec30[0] = fRec30[1] + fConst41 * fTemp3;
			float fRec31 = fRec30[1] + fConst40 * fTemp3;
			float fTemp4 = fRec31 + fSlow12 * fRec25;
			float fTemp5 = fRec20[1] + fSlow5 * (fSlow21 * fTemp4 + fSlow10 * (fRec21[1] + fSlow9 * fRec22[1]));
			float fTemp6 = fSlow24 * fTemp5;
			float fTemp7 = fSlow9 * (fRec22[1] + fSlow28 * (fSlow16 * fTemp4 - fSlow27 * fTemp5 - fSlow26 * fTemp5));
			fRec20[0] = 2.0f * (fRec20[1] + fSlow9 * (fTemp7 + fSlow25 * fTemp4 + fRec21[1] - fTemp6)) - fRec20[1];
			fRec21[0] = 2.0f * (fRec21[1] + fTemp7) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] - fSlow29 * fTemp5) - fRec22[1];
			float fRec23 = fTemp6;
			float fTemp8 = tanhf(9.0f * fRec23 + 0.45f) - fConst29;
			float fTemp9 = std::fabs(fTemp8);
			float fTemp10 = ((fTemp9 > fRec19[1]) ? fConst43 : fConst42);
			fRec19[0] = fTemp9 * (1.0f - fTemp10) + fRec19[1] * fTemp10;
			float fTemp11 = tanhf(1.5f * (fTemp8 / (fSlow30 * fRec19[0] + 1.0f)));
			float fTemp12 = fTemp11 - (fConst28 * fRec15[1] + fRec16[1]) - fConst19;
			fRec15[0] = fRec15[1] + fConst45 * fTemp12;
			float fTemp13 = fRec15[1] + fConst44 * fTemp12;
			fRec16[0] = fRec16[1] + fConst46 * fTemp13;
			float fRec17 = fTemp13;
			float fRec18 = fRec16[1] + fConst27 * fTemp13;
			float fTemp14 = fTemp11 - (fRec18 + 1.4142135f * fRec17 + fConst26 * (fConst26 * (fConst25 * fRec12[1] + fRec13[1]) + fConst22 * fRec12[1])) - fConst19;
			float fTemp15 = fRec12[1] + fConst48 * fTemp14;
			fRec12[0] = 2.0f * fTemp15 - fRec12[1];
			float fTemp16 = fRec13[1] + fConst25 * fTemp15;
			fRec13[0] = 2.0f * fTemp16 - fRec13[1];
			float fRec14 = fConst47 * fTemp14 + fConst26 * (fConst26 * fTemp16 + fConst49 * fTemp15);
			float fTemp17 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp18 = fRec9[1] + fConst51 * fTemp17;
			fRec9[0] = 2.0f * fTemp18 - fRec9[1];
			float fTemp19 = fRec10[1] + fConst17 * fTemp18;
			fRec10[0] = 2.0f * fTemp19 - fRec10[1];
			float fRec11 = fConst50 * fTemp17 + fConst18 * (fConst18 * fTemp19 + fConst52 * fTemp18);
			float fTemp20 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp21 = fRec6[1] + fConst54 * fTemp20;
			fRec6[0] = 2.0f * fTemp21 - fRec6[1];
			float fTemp22 = fRec7[1] + fConst10 * fTemp21;
			fRec7[0] = 2.0f * fTemp22 - fRec7[1];
			float fRec8 = fConst53 * fTemp20 + fConst11 * (fConst11 * fTemp22 + fConst55 * fTemp21);
			float fTemp23 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst57 * fTemp23;
			float fTemp24 = fRec3[1] + fConst56 * fTemp23;
			fRec4[0] = fRec4[1] + fConst58 * fTemp24;
			float fRec5 = fRec4[1] + fConst1 * fTemp24;
			float fTemp25 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst60 * fTemp25;
			float fTemp26 = fRec0[1] + fConst59 * fTemp25;
			fRec1[0] = fRec1[1] + fConst58 * fTemp26;
			fRec2[IOTA0 & 63] = fRec1[1] + fConst1 * fTemp26;
			float fTemp27 = fSlow31 * (fRec2[IOTA0 & 63] + 0.6f * (fConst67 * fRec2[(IOTA0 - iConst66) & 63] + fConst65 * fRec2[(IOTA0 - iConst63) & 63]));
			output0[i0] = FAUSTFLOAT(fTemp27);
			output1[i0] = FAUSTFLOAT(fTemp27);
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec30[1] = fRec30[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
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
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFa_tweed()    { return new Fa_tweed(); }

/* link with : "" */
static float Fa_deville_faustpower2_f(float value) {
	return value * value;
}
static float Fa_deville_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_deville : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst7;
	float fConst10;
	float fConst11;
	float fConst14;
	float fConst17;
	float fConst18;
	float fConst19;
	float fConst22;
	float fConst25;
	float fConst26;
	float fConst27;
	float fConst28;
	float fConst29;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst30;
	float fConst31;
	FAUSTFLOAT fHslider2;
	float fConst33;
	float fConst34;
	float fRec28[2];
	float fConst36;
	float fConst37;
	float fRec26[2];
	float fConst39;
	float fConst40;
	float fConst41;
	float fRec24[2];
	FAUSTFLOAT fHslider3;
	float fRec30[2];
	FAUSTFLOAT fHslider4;
	float fRec20[2];
	float fRec21[2];
	float fRec22[2];
	float fConst42;
	float fConst43;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fConst44;
	float fConst45;
	float fRec15[2];
	float fConst46;
	float fRec16[2];
	float fConst47;
	float fConst48;
	float fRec12[2];
	float fRec13[2];
	float fConst49;
	float fConst50;
	float fConst51;
	float fRec9[2];
	float fRec10[2];
	float fConst52;
	float fConst53;
	float fConst54;
	float fRec6[2];
	float fRec7[2];
	float fConst55;
	float fConst56;
	float fConst57;
	float fRec3[2];
	float fConst58;
	float fRec4[2];
	float fConst59;
	float fConst60;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[64];
	int iConst63;
	float fConst65;
	int iConst66;
	float fConst67;
	FAUSTFLOAT fHslider6;
 public:
	Fa_deville() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(17592.918f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(3.2e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 12063.716f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(576.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 4260.113f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		fConst19 = tanhf(0.0f);
		float fConst20 = std::max<float>(0.001f, std::min<float>(131.25f, fConst4)) / fConst0;
		float fConst21 = fConst0 * std::sin(6.2831855f * fConst20);
		fConst22 = 659.73444f / fConst21;
		float fConst23 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst20, 1.5676547f)));
		float fConst24 = std::max<float>(std::fabs(fConst22), 1.0f);
		fConst25 = fConst24 * fConst23;
		fConst26 = 1.0f / fConst24;
		fConst27 = std::tan(std::max<float>(0.0f, std::min<float>(247.40042f / fConst0, 1.5676547f)));
		fConst28 = fConst27 + 1.4142135f;
		fConst29 = tanhf(0.15f);
		fConst30 = 0.5f / fConst0;
		fConst31 = tanhf(0.1f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(94.24778f / fConst0, 1.5676547f)));
		fConst33 = std::min<float>(3.4028235e+38f, 1.0f / (fConst32 + 1.0f));
		fConst34 = 2.0f * fConst32 * fConst33;
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(43982.297f / fConst0, 1.5676547f)));
		fConst36 = fConst35 * std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(6911.504f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = fConst38 * fConst39;
		fConst41 = 2.0f * fConst40;
		fConst42 = std::exp(-(7.142857f / fConst0));
		fConst43 = std::exp(-(2.5e+02f / fConst0));
		fConst44 = fConst27 * std::min<float>(3.4028235e+38f, 1.0f / (fConst27 * fConst28 + 1.0f));
		fConst45 = 2.0f * fConst44;
		fConst46 = 2.0f * fConst27;
		fConst47 = std::min<float>(3.4028235e+38f, 1.0f / (fConst23 * (fConst22 + fConst23) + 1.0f));
		fConst48 = fConst25 * fConst47;
		fConst49 = 879.77f / fConst21;
		fConst50 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst51 = fConst17 * fConst50;
		fConst52 = 3015.929f / fConst13;
		fConst53 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst54 = fConst10 * fConst53;
		fConst55 = 24070.277f / fConst6;
		fConst56 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst57 = 2.0f * fConst56;
		fConst58 = 2.0f * fConst1;
		fConst59 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst60 = 2.0f * fConst59;
		float fConst61 = std::max<float>(0.0f, 0.00024f * fConst0);
		int iConst62 = int(std::min<float>(257.0f, fConst61));
		iConst63 = std::min<int>(257, std::max<int>(0, iConst62 + 1));
		float fConst64 = std::floor(fConst61);
		fConst65 = fConst61 - fConst64;
		iConst66 = std::min<int>(257, std::max<int>(0, iConst62));
		fConst67 = fConst64 + (1.0f - fConst61);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(9.0f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(1.2f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec28[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec26[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec24[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec30[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec20[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec21[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec22[l6] = 0.0f;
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
		IOTA0 = 0;
		for (int l20 = 0; l20 < 64; l20 = l20 + 1) {
			fRec2[l20] = 0.0f;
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
	virtual Fa_deville* clone() {
		return new Fa_deville();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(9.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(35.0f), FAUSTFLOAT(0.035f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Bright", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->addHorizontalSlider("Sag", &fHslider5, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider6, "7", "");
		ui_interface->declare(&fHslider6, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::exp(3.4f * (float(fHslider0) + -1.0f));
		float fSlow1 = 4.46875e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 1.30625e-09f * fSlow0 - 1.30625e-10f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -3.1625e-10f) + fSlow1 + 4.46875e-10f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 1.3784374e-06f * fSlow2;
		float fSlow7 = fSlow2 * (1.3784375e-05f * fSlow0 + -5.7371876e-06f - fSlow6) + 7.405375e-05f * fSlow0 + 8.396625e-06f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst30 * fSlow8;
		float fSlow10 = fConst30 * fSlow7;
		float fSlow11 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.0250625f * fSlow0;
		float fSlow14 = 0.00055f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 6.25e-05f * fSlow15 + fSlow14 + fSlow13 + 0.00250625f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 9.9125e-07f * fSlow15 + fSlow2 * (1.4128125e-06f - fSlow6) + fSlow0 * (1.3784375e-05f * fSlow2 + 2.55375e-06f) + 2.55375e-07f;
		float fSlow21 = fSlow2 * (fSlow3 + 1.30625e-10f) + fSlow15 * (fSlow1 + 4.46875e-10f * (1.0f - fSlow2)) + fConst30 * fSlow7 * fSlow17 * (fSlow20 + fConst30 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.01842875f;
		float fSlow23 = Fa_deville_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst30 * fSlow8 * (fConst30 * fSlow18 * fSlow23 * (fSlow22 + fConst30 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst30 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst30 * fSlow7 * Fa_deville_faustpower2_f(fSlow4) * fSlow5 * Fa_deville_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = float(fHslider5);
		float fSlow31 = 0.625f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow11 * (float(input0[i0]) + float(input1[i0])) + 0.1f) - fRec28[1] - fConst31;
			fRec28[0] = fRec28[1] + fConst34 * fTemp0;
			float fRec29 = fConst33 * fTemp0;
			float fTemp1 = fRec29 - fRec26[1];
			fRec26[0] = fRec26[1] + fConst37 * fTemp1;
			float fRec27 = fRec26[1] + fConst36 * fTemp1;
			float fTemp2 = fRec27 - fRec24[1];
			fRec24[0] = fRec24[1] + fConst41 * fTemp2;
			float fRec25 = fConst39 * fTemp2;
			float fTemp3 = fRec27 - fRec30[1];
			fRec30[0] = fRec30[1] + fConst41 * fTemp3;
			float fRec31 = fRec30[1] + fConst40 * fTemp3;
			float fTemp4 = fRec31 + fSlow12 * fRec25;
			float fTemp5 = fRec20[1] + fSlow5 * (fSlow21 * fTemp4 + fSlow10 * (fRec21[1] + fSlow9 * fRec22[1]));
			float fTemp6 = fSlow24 * fTemp5;
			float fTemp7 = fSlow9 * (fRec22[1] + fSlow28 * (fSlow16 * fTemp4 - fSlow27 * fTemp5 - fSlow26 * fTemp5));
			fRec20[0] = 2.0f * (fRec20[1] + fSlow9 * (fTemp7 + fSlow25 * fTemp4 + fRec21[1] - fTemp6)) - fRec20[1];
			fRec21[0] = 2.0f * (fRec21[1] + fTemp7) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] - fSlow29 * fTemp5) - fRec22[1];
			float fRec23 = fTemp6;
			float fTemp8 = tanhf(9.0f * fRec23 + 0.15f) - fConst29;
			float fTemp9 = std::fabs(fTemp8);
			float fTemp10 = ((fTemp9 > fRec19[1]) ? fConst43 : fConst42);
			fRec19[0] = fTemp9 * (1.0f - fTemp10) + fRec19[1] * fTemp10;
			float fTemp11 = tanhf(1.5f * (fTemp8 / (fSlow30 * fRec19[0] + 1.0f)));
			float fTemp12 = fTemp11 - (fConst28 * fRec15[1] + fRec16[1]) - fConst19;
			fRec15[0] = fRec15[1] + fConst45 * fTemp12;
			float fTemp13 = fRec15[1] + fConst44 * fTemp12;
			fRec16[0] = fRec16[1] + fConst46 * fTemp13;
			float fRec17 = fTemp13;
			float fRec18 = fRec16[1] + fConst27 * fTemp13;
			float fTemp14 = fTemp11 - (fRec18 + 1.4142135f * fRec17 + fConst26 * (fConst26 * (fConst25 * fRec12[1] + fRec13[1]) + fConst22 * fRec12[1])) - fConst19;
			float fTemp15 = fRec12[1] + fConst48 * fTemp14;
			fRec12[0] = 2.0f * fTemp15 - fRec12[1];
			float fTemp16 = fRec13[1] + fConst25 * fTemp15;
			fRec13[0] = 2.0f * fTemp16 - fRec13[1];
			float fRec14 = fConst47 * fTemp14 + fConst26 * (fConst26 * fTemp16 + fConst49 * fTemp15);
			float fTemp17 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp18 = fRec9[1] + fConst51 * fTemp17;
			fRec9[0] = 2.0f * fTemp18 - fRec9[1];
			float fTemp19 = fRec10[1] + fConst17 * fTemp18;
			fRec10[0] = 2.0f * fTemp19 - fRec10[1];
			float fRec11 = fConst50 * fTemp17 + fConst18 * (fConst18 * fTemp19 + fConst52 * fTemp18);
			float fTemp20 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp21 = fRec6[1] + fConst54 * fTemp20;
			fRec6[0] = 2.0f * fTemp21 - fRec6[1];
			float fTemp22 = fRec7[1] + fConst10 * fTemp21;
			fRec7[0] = 2.0f * fTemp22 - fRec7[1];
			float fRec8 = fConst53 * fTemp20 + fConst11 * (fConst11 * fTemp22 + fConst55 * fTemp21);
			float fTemp23 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst57 * fTemp23;
			float fTemp24 = fRec3[1] + fConst56 * fTemp23;
			fRec4[0] = fRec4[1] + fConst58 * fTemp24;
			float fRec5 = fRec4[1] + fConst1 * fTemp24;
			float fTemp25 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst60 * fTemp25;
			float fTemp26 = fRec0[1] + fConst59 * fTemp25;
			fRec1[0] = fRec1[1] + fConst58 * fTemp26;
			fRec2[IOTA0 & 63] = fRec1[1] + fConst1 * fTemp26;
			float fTemp27 = fSlow31 * (fRec2[IOTA0 & 63] + 0.6f * (fConst67 * fRec2[(IOTA0 - iConst66) & 63] + fConst65 * fRec2[(IOTA0 - iConst63) & 63]));
			output0[i0] = FAUSTFLOAT(fTemp27);
			output1[i0] = FAUSTFLOAT(fTemp27);
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec30[1] = fRec30[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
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
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFa_deville()    { return new Fa_deville(); }

/* link with : "" */
static float Fa_blues_faustpower2_f(float value) {
	return value * value;
}
static float Fa_blues_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_blues : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst7;
	float fConst10;
	float fConst11;
	float fConst14;
	float fConst17;
	float fConst18;
	float fConst19;
	float fConst22;
	float fConst25;
	float fConst26;
	float fConst27;
	float fConst28;
	float fConst29;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst30;
	float fConst31;
	FAUSTFLOAT fHslider2;
	float fConst33;
	float fConst34;
	float fRec28[2];
	float fConst36;
	float fConst37;
	float fRec26[2];
	float fConst39;
	float fConst40;
	float fConst41;
	float fRec24[2];
	FAUSTFLOAT fHslider3;
	float fRec30[2];
	FAUSTFLOAT fHslider4;
	float fRec20[2];
	float fRec21[2];
	float fRec22[2];
	float fConst42;
	float fConst43;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fConst44;
	float fConst45;
	float fRec15[2];
	float fConst46;
	float fRec16[2];
	float fConst47;
	float fConst48;
	float fRec12[2];
	float fRec13[2];
	float fConst49;
	float fConst50;
	float fConst51;
	float fRec9[2];
	float fRec10[2];
	float fConst52;
	float fConst53;
	float fConst54;
	float fRec6[2];
	float fRec7[2];
	float fConst55;
	float fConst56;
	float fConst57;
	float fRec3[2];
	float fConst58;
	float fRec4[2];
	float fConst59;
	float fConst60;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider6;
 public:
	Fa_blues() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(15079.645f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(2.6e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 9801.77f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(468.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 3461.3418f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		fConst19 = tanhf(0.0f);
		float fConst20 = std::max<float>(0.001f, std::min<float>(118.75f, fConst4)) / fConst0;
		float fConst21 = fConst0 * std::sin(6.2831855f * fConst20);
		fConst22 = 596.9026f / fConst21;
		float fConst23 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst20, 1.5676547f)));
		float fConst24 = std::max<float>(std::fabs(fConst22), 1.0f);
		fConst25 = fConst24 * fConst23;
		fConst26 = 1.0f / fConst24;
		fConst27 = std::tan(std::max<float>(0.0f, std::min<float>(223.83847f / fConst0, 1.5676547f)));
		fConst28 = fConst27 + 1.4142135f;
		fConst29 = tanhf(0.33f);
		fConst30 = 0.5f / fConst0;
		fConst31 = tanhf(0.22f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(94.24778f / fConst0, 1.5676547f)));
		fConst33 = std::min<float>(3.4028235e+38f, 1.0f / (fConst32 + 1.0f));
		fConst34 = 2.0f * fConst32 * fConst33;
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(43982.297f / fConst0, 1.5676547f)));
		fConst36 = fConst35 * std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(6911.504f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = fConst38 * fConst39;
		fConst41 = 2.0f * fConst40;
		fConst42 = std::exp(-(7.142857f / fConst0));
		fConst43 = std::exp(-(2.5e+02f / fConst0));
		fConst44 = fConst27 * std::min<float>(3.4028235e+38f, 1.0f / (fConst27 * fConst28 + 1.0f));
		fConst45 = 2.0f * fConst44;
		fConst46 = 2.0f * fConst27;
		fConst47 = std::min<float>(3.4028235e+38f, 1.0f / (fConst23 * (fConst22 + fConst23) + 1.0f));
		fConst48 = fConst25 * fConst47;
		fConst49 = 843.14734f / fConst21;
		fConst50 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst51 = fConst17 * fConst50;
		fConst52 = 2450.4424f / fConst13;
		fConst53 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst54 = fConst10 * fConst53;
		fConst55 = 15534.757f / fConst6;
		fConst56 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst57 = 2.0f * fConst56;
		fConst58 = 2.0f * fConst1;
		fConst59 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst60 = 2.0f * fConst59;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(15.0f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(1.2f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec28[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec26[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec24[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec30[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec20[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec21[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec22[l6] = 0.0f;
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
	virtual Fa_blues* clone() {
		return new Fa_blues();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(15.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(41.0f), FAUSTFLOAT(0.041f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Bright", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->addHorizontalSlider("Sag", &fHslider5, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider6, "7", "");
		ui_interface->declare(&fHslider6, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::exp(3.4f * (float(fHslider0) + -1.0f));
		float fSlow1 = 7.5625e-10f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 2.646875e-10f * fSlow0 - 2.646875e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -4.915625e-11f) + fSlow1 + 7.5625e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 3.059375e-07f * fSlow2;
		float fSlow7 = fSlow2 * (3.059375e-06f * fSlow0 + -8.696875e-07f - fSlow6) + 1.271875e-05f * fSlow0 + 1.546875e-06f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst30 * fSlow8;
		float fSlow10 = fConst30 * fSlow7;
		float fSlow11 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.0055625f * fSlow0;
		float fSlow14 = 0.00055f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 6.25e-05f * fSlow15 + fSlow14 + fSlow13 + 0.00055625f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 2.75e-07f * fSlow15 + fSlow2 * (3.403125e-07f - fSlow6) + fSlow0 * (3.059375e-06f * fSlow2 + 6.1875e-07f) + 6.1875e-08f;
		float fSlow21 = fSlow2 * (fSlow3 + 2.646875e-11f) + fSlow15 * (fSlow1 + 7.5625e-11f * (1.0f - fSlow2)) + fConst30 * fSlow7 * fSlow17 * (fSlow20 + fConst30 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.00501875f;
		float fSlow23 = Fa_blues_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst30 * fSlow8 * (fConst30 * fSlow18 * fSlow23 * (fSlow22 + fConst30 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst30 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst30 * fSlow7 * Fa_blues_faustpower2_f(fSlow4) * fSlow5 * Fa_blues_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = float(fHslider5);
		float fSlow31 = std::pow(1e+01f, 0.05f * (float(fHslider6) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow11 * (float(input0[i0]) + float(input1[i0])) + 0.22f) - fRec28[1] - fConst31;
			fRec28[0] = fRec28[1] + fConst34 * fTemp0;
			float fRec29 = fConst33 * fTemp0;
			float fTemp1 = fRec29 - fRec26[1];
			fRec26[0] = fRec26[1] + fConst37 * fTemp1;
			float fRec27 = fRec26[1] + fConst36 * fTemp1;
			float fTemp2 = fRec27 - fRec24[1];
			fRec24[0] = fRec24[1] + fConst41 * fTemp2;
			float fRec25 = fConst39 * fTemp2;
			float fTemp3 = fRec27 - fRec30[1];
			fRec30[0] = fRec30[1] + fConst41 * fTemp3;
			float fRec31 = fRec30[1] + fConst40 * fTemp3;
			float fTemp4 = fRec31 + fSlow12 * fRec25;
			float fTemp5 = fRec20[1] + fSlow5 * (fSlow21 * fTemp4 + fSlow10 * (fRec21[1] + fSlow9 * fRec22[1]));
			float fTemp6 = fSlow24 * fTemp5;
			float fTemp7 = fSlow9 * (fRec22[1] + fSlow28 * (fSlow16 * fTemp4 - fSlow27 * fTemp5 - fSlow26 * fTemp5));
			fRec20[0] = 2.0f * (fRec20[1] + fSlow9 * (fTemp7 + fSlow25 * fTemp4 + fRec21[1] - fTemp6)) - fRec20[1];
			fRec21[0] = 2.0f * (fRec21[1] + fTemp7) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] - fSlow29 * fTemp5) - fRec22[1];
			float fRec23 = fTemp6;
			float fTemp8 = tanhf(9.0f * fRec23 + 0.33f) - fConst29;
			float fTemp9 = std::fabs(fTemp8);
			float fTemp10 = ((fTemp9 > fRec19[1]) ? fConst43 : fConst42);
			fRec19[0] = fTemp9 * (1.0f - fTemp10) + fRec19[1] * fTemp10;
			float fTemp11 = tanhf(1.5f * (fTemp8 / (fSlow30 * fRec19[0] + 1.0f)));
			float fTemp12 = fTemp11 - (fConst28 * fRec15[1] + fRec16[1]) - fConst19;
			fRec15[0] = fRec15[1] + fConst45 * fTemp12;
			float fTemp13 = fRec15[1] + fConst44 * fTemp12;
			fRec16[0] = fRec16[1] + fConst46 * fTemp13;
			float fRec17 = fTemp13;
			float fRec18 = fRec16[1] + fConst27 * fTemp13;
			float fTemp14 = fTemp11 - (fRec18 + 1.4142135f * fRec17 + fConst26 * (fConst26 * (fConst25 * fRec12[1] + fRec13[1]) + fConst22 * fRec12[1])) - fConst19;
			float fTemp15 = fRec12[1] + fConst48 * fTemp14;
			fRec12[0] = 2.0f * fTemp15 - fRec12[1];
			float fTemp16 = fRec13[1] + fConst25 * fTemp15;
			fRec13[0] = 2.0f * fTemp16 - fRec13[1];
			float fRec14 = fConst47 * fTemp14 + fConst26 * (fConst26 * fTemp16 + fConst49 * fTemp15);
			float fTemp17 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp18 = fRec9[1] + fConst51 * fTemp17;
			fRec9[0] = 2.0f * fTemp18 - fRec9[1];
			float fTemp19 = fRec10[1] + fConst17 * fTemp18;
			fRec10[0] = 2.0f * fTemp19 - fRec10[1];
			float fRec11 = fConst50 * fTemp17 + fConst18 * (fConst18 * fTemp19 + fConst52 * fTemp18);
			float fTemp20 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp21 = fRec6[1] + fConst54 * fTemp20;
			fRec6[0] = 2.0f * fTemp21 - fRec6[1];
			float fTemp22 = fRec7[1] + fConst10 * fTemp21;
			fRec7[0] = 2.0f * fTemp22 - fRec7[1];
			float fRec8 = fConst53 * fTemp20 + fConst11 * (fConst11 * fTemp22 + fConst55 * fTemp21);
			float fTemp23 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst57 * fTemp23;
			float fTemp24 = fRec3[1] + fConst56 * fTemp23;
			fRec4[0] = fRec4[1] + fConst58 * fTemp24;
			float fRec5 = fRec4[1] + fConst1 * fTemp24;
			float fTemp25 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst60 * fTemp25;
			float fTemp26 = fRec0[1] + fConst59 * fTemp25;
			fRec1[0] = fRec1[1] + fConst58 * fTemp26;
			float fRec2 = fRec1[1] + fConst1 * fTemp26;
			float fTemp27 = fSlow31 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp27);
			output1[i0] = FAUSTFLOAT(fTemp27);
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec30[1] = fRec30[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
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
		}
	}
};
dsp* makeFa_blues()    { return new Fa_blues(); }

/* link with : "" */
static float Fa_surf_faustpower2_f(float value) {
	return value * value;
}
static float Fa_surf_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_surf : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst7;
	float fConst10;
	float fConst11;
	float fConst14;
	float fConst17;
	float fConst18;
	float fConst19;
	float fConst22;
	float fConst25;
	float fConst26;
	float fConst27;
	float fConst28;
	int IOTA0;
	int iConst33;
	float fConst35;
	int iConst36;
	float fConst37;
	float fVec0[2];
	float fRec37[2];
	float fRec36[2];
	float fRec35[2];
	float fRec34[2];
	float fRec33[2];
	float fRec32[2];
	float fRec31[2];
	float fRec30[2];
	float fRec29[2];
	float fRec28[2];
	float fRec27[2];
	float fRec26[2];
	float fRec25[2];
	float fRec24[2];
	float fRec23[2];
	float fRec22[2];
	float fConst39;
	float fConst40;
	float fRec20[2];
	float fConst41;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst42;
	float fConst43;
	FAUSTFLOAT fHslider2;
	float fConst45;
	float fConst46;
	float fRec47[2];
	float fConst48;
	float fConst49;
	float fRec45[2];
	float fConst51;
	float fConst52;
	float fConst53;
	float fRec43[2];
	FAUSTFLOAT fHslider3;
	float fRec49[2];
	FAUSTFLOAT fHslider4;
	float fRec39[2];
	float fRec40[2];
	float fRec41[2];
	float fConst54;
	float fConst55;
	float fRec38[2];
	FAUSTFLOAT fHslider5;
	float fRec19[8192];
	FAUSTFLOAT fHslider6;
	float fConst56;
	float fConst57;
	float fRec15[2];
	float fConst58;
	float fRec16[2];
	float fConst59;
	float fConst60;
	float fRec12[2];
	float fRec13[2];
	float fConst61;
	float fConst62;
	float fConst63;
	float fRec9[2];
	float fRec10[2];
	float fConst64;
	float fConst65;
	float fConst66;
	float fRec6[2];
	float fRec7[2];
	float fConst67;
	float fConst68;
	float fConst69;
	float fRec3[2];
	float fConst70;
	float fRec4[2];
	float fConst71;
	float fConst72;
	float fRec0[2];
	float fRec1[2];
	float fRec2[64];
	int iConst75;
	float fConst77;
	int iConst78;
	float fConst79;
	FAUSTFLOAT fHslider7;
 public:
	Fa_surf() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(16336.282f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(2.9e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 10932.742f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(522.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 3860.7273f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		fConst19 = tanhf(0.0f);
		float fConst20 = std::max<float>(0.001f, std::min<float>(112.5f, fConst4)) / fConst0;
		float fConst21 = fConst0 * std::sin(6.2831855f * fConst20);
		fConst22 = 565.4867f / fConst21;
		float fConst23 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst20, 1.5676547f)));
		float fConst24 = std::max<float>(std::fabs(fConst22), 1.0f);
		fConst25 = fConst24 * fConst23;
		fConst26 = 1.0f / fConst24;
		fConst27 = std::tan(std::max<float>(0.0f, std::min<float>(212.05751f / fConst0, 1.5676547f)));
		fConst28 = fConst27 + 1.4142135f;
		float fConst29 = 0.5f * fConst0;
		int iConst30 = int(fConst29) + 1;
		float fConst31 = std::max<float>(0.0f, std::min<float>(0.037f * fConst0, fConst29 + -2.0f));
		int iConst32 = int(std::min<float>(float(iConst30), fConst31));
		iConst33 = std::min<int>(iConst30, std::max<int>(0, iConst32 + 1)) + 1;
		float fConst34 = std::floor(fConst31);
		fConst35 = fConst31 - fConst34;
		iConst36 = std::min<int>(iConst30, std::max<int>(0, iConst32)) + 1;
		fConst37 = fConst34 + (1.0f - fConst31);
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(9424.778f / fConst0, 1.5676547f)));
		fConst39 = fConst38 * std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = 2.0f * fConst39;
		fConst41 = tanhf(0.18f);
		fConst42 = 0.5f / fConst0;
		fConst43 = tanhf(0.12f);
		float fConst44 = std::tan(std::max<float>(0.0f, std::min<float>(94.24778f / fConst0, 1.5676547f)));
		fConst45 = std::min<float>(3.4028235e+38f, 1.0f / (fConst44 + 1.0f));
		fConst46 = 2.0f * fConst44 * fConst45;
		float fConst47 = std::tan(std::max<float>(0.0f, std::min<float>(43982.297f / fConst0, 1.5676547f)));
		fConst48 = fConst47 * std::min<float>(3.4028235e+38f, 1.0f / (fConst47 + 1.0f));
		fConst49 = 2.0f * fConst48;
		float fConst50 = std::tan(std::max<float>(0.0f, std::min<float>(6911.504f / fConst0, 1.5676547f)));
		fConst51 = std::min<float>(3.4028235e+38f, 1.0f / (fConst50 + 1.0f));
		fConst52 = fConst50 * fConst51;
		fConst53 = 2.0f * fConst52;
		fConst54 = std::exp(-(7.142857f / fConst0));
		fConst55 = std::exp(-(2.5e+02f / fConst0));
		fConst56 = fConst27 * std::min<float>(3.4028235e+38f, 1.0f / (fConst27 * fConst28 + 1.0f));
		fConst57 = 2.0f * fConst56;
		fConst58 = 2.0f * fConst27;
		fConst59 = std::min<float>(3.4028235e+38f, 1.0f / (fConst23 * (fConst22 + fConst23) + 1.0f));
		fConst60 = fConst25 * fConst59;
		fConst61 = 798.7712f / fConst21;
		fConst62 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst63 = fConst17 * fConst62;
		fConst64 = 2733.1855f / fConst13;
		fConst65 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst66 = fConst10 * fConst65;
		fConst67 = 19441.47f / fConst6;
		fConst68 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst69 = 2.0f * fConst68;
		fConst70 = 2.0f * fConst1;
		fConst71 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst72 = 2.0f * fConst71;
		float fConst73 = std::max<float>(0.0f, 0.00021f * fConst0);
		int iConst74 = int(std::min<float>(257.0f, fConst73));
		iConst75 = std::min<int>(257, std::max<int>(0, iConst74 + 1));
		float fConst76 = std::floor(fConst73);
		fConst77 = fConst73 - fConst76;
		iConst78 = std::min<int>(257, std::max<int>(0, iConst74));
		fConst79 = fConst76 + (1.0f - fConst73);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(1e+01f);
		fHslider3 = FAUSTFLOAT(3.0f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(1.2f);
		fHslider6 = FAUSTFLOAT(0.35f);
		fHslider7 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec37[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec36[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec35[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec34[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec33[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec32[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec31[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec30[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec29[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec28[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec27[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec26[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec25[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec24[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec23[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec22[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec20[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = l18 + 1) {
			fRec47[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = l19 + 1) {
			fRec45[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = l20 + 1) {
			fRec43[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = l21 + 1) {
			fRec49[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = l22 + 1) {
			fRec39[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = l23 + 1) {
			fRec40[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec41[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = l25 + 1) {
			fRec38[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 8192; l26 = l26 + 1) {
			fRec19[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			fRec15[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			fRec16[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = l29 + 1) {
			fRec12[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = l30 + 1) {
			fRec13[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = l31 + 1) {
			fRec9[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = l32 + 1) {
			fRec10[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = l33 + 1) {
			fRec6[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = l34 + 1) {
			fRec7[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = l35 + 1) {
			fRec3[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = l36 + 1) {
			fRec4[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = l37 + 1) {
			fRec0[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = l38 + 1) {
			fRec1[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 64; l39 = l39 + 1) {
			fRec2[l39] = 0.0f;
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
	virtual Fa_surf* clone() {
		return new Fa_surf();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(36.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Bright", &fHslider3, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->addHorizontalSlider("Sag", &fHslider5, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider6, "7", "");
		ui_interface->addHorizontalSlider("Springs", &fHslider6, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider7, "8", "");
		ui_interface->declare(&fHslider7, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider7, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::exp(3.4f * (float(fHslider0) + -1.0f));
		float fSlow1 = 7.34375e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 1.028125e-09f * fSlow0 - 4.1125e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -2.52625e-10f) + fSlow1 + 2.9375e-10f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 4.71175e-07f * fSlow2;
		float fSlow7 = fSlow2 * (1.1779375e-05f * fSlow0 + -4.19945e-06f - fSlow6) + 0.00011998125f * fSlow0 + 5.718e-06f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst42 * fSlow8;
		float fSlow10 = fConst42 * fSlow7;
		float fSlow11 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.0250625f * fSlow0;
		float fSlow14 = 0.00047f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 6.25e-05f * fSlow15 + fSlow14 + fSlow13 + 0.0010025f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 9.1875e-07f * fSlow15 + fSlow2 * (5.0055e-07f - fSlow6) + fSlow0 * (1.1779375e-05f * fSlow2 + 2.48125e-06f) + 9.925e-08f;
		float fSlow21 = fSlow2 * (fSlow3 + 4.1125e-11f) + fSlow15 * (fSlow1 + 2.9375e-10f * (1.0f - fSlow2)) + fConst42 * fSlow7 * fSlow17 * (fSlow20 + fConst42 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.015765f;
		float fSlow23 = Fa_surf_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst42 * fSlow8 * (fConst42 * fSlow18 * fSlow23 * (fSlow22 + fConst42 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst42 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst42 * fSlow7 * Fa_surf_faustpower2_f(fSlow4) * fSlow5 * Fa_surf_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = float(fHslider5);
		float fSlow31 = float(fHslider6);
		float fSlow32 = 0.6666667f * std::pow(1e+01f, 0.05f * (float(fHslider7) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = fConst37 * fRec19[(IOTA0 - iConst36) & 8191] + fConst35 * fRec19[(IOTA0 - iConst33) & 8191];
			fVec0[0] = fTemp0;
			fRec37[0] = fVec0[1] - 0.4f * (fRec37[1] - fTemp0);
			fRec36[0] = fRec37[1] + 0.4f * (fRec37[0] - fRec36[1]);
			fRec35[0] = fRec36[1] + 0.4f * (fRec36[0] - fRec35[1]);
			fRec34[0] = fRec35[1] + 0.4f * (fRec35[0] - fRec34[1]);
			fRec33[0] = fRec34[1] + 0.4f * (fRec34[0] - fRec33[1]);
			fRec32[0] = fRec33[1] + 0.4f * (fRec33[0] - fRec32[1]);
			fRec31[0] = fRec32[1] + 0.4f * (fRec32[0] - fRec31[1]);
			fRec30[0] = fRec31[1] + 0.4f * (fRec31[0] - fRec30[1]);
			fRec29[0] = fRec30[1] + 0.4f * (fRec30[0] - fRec29[1]);
			fRec28[0] = fRec29[1] + 0.4f * (fRec29[0] - fRec28[1]);
			fRec27[0] = fRec28[1] + 0.4f * (fRec28[0] - fRec27[1]);
			fRec26[0] = fRec27[1] + 0.4f * (fRec27[0] - fRec26[1]);
			fRec25[0] = fRec26[1] + 0.4f * (fRec26[0] - fRec25[1]);
			fRec24[0] = fRec25[1] + 0.4f * (fRec25[0] - fRec24[1]);
			fRec23[0] = fRec24[1] + 0.4f * (fRec24[0] - fRec23[1]);
			fRec22[0] = fRec23[1] + 0.4f * (fRec23[0] - fRec22[1]);
			float fTemp1 = fRec22[0] - fRec20[1];
			fRec20[0] = fRec20[1] + fConst40 * fTemp1;
			float fRec21 = fRec20[1] + fConst39 * fTemp1;
			float fTemp2 = tanhf(fSlow11 * (float(input0[i0]) + float(input1[i0])) + 0.12f) - fRec47[1] - fConst43;
			fRec47[0] = fRec47[1] + fConst46 * fTemp2;
			float fRec48 = fConst45 * fTemp2;
			float fTemp3 = fRec48 - fRec45[1];
			fRec45[0] = fRec45[1] + fConst49 * fTemp3;
			float fRec46 = fRec45[1] + fConst48 * fTemp3;
			float fTemp4 = fRec46 - fRec43[1];
			fRec43[0] = fRec43[1] + fConst53 * fTemp4;
			float fRec44 = fConst51 * fTemp4;
			float fTemp5 = fRec46 - fRec49[1];
			fRec49[0] = fRec49[1] + fConst53 * fTemp5;
			float fRec50 = fRec49[1] + fConst52 * fTemp5;
			float fTemp6 = fRec50 + fSlow12 * fRec44;
			float fTemp7 = fRec39[1] + fSlow5 * (fSlow21 * fTemp6 + fSlow10 * (fRec40[1] + fSlow9 * fRec41[1]));
			float fTemp8 = fSlow24 * fTemp7;
			float fTemp9 = fSlow9 * (fRec41[1] + fSlow28 * (fSlow16 * fTemp6 - fSlow27 * fTemp7 - fSlow26 * fTemp7));
			fRec39[0] = 2.0f * (fRec39[1] + fSlow9 * (fTemp9 + fSlow25 * fTemp6 + fRec40[1] - fTemp8)) - fRec39[1];
			fRec40[0] = 2.0f * (fRec40[1] + fTemp9) - fRec40[1];
			fRec41[0] = 2.0f * (fRec41[1] - fSlow29 * fTemp7) - fRec41[1];
			float fRec42 = fTemp8;
			float fTemp10 = tanhf(9.0f * fRec42 + 0.18f) - fConst41;
			float fTemp11 = std::fabs(fTemp10);
			float fTemp12 = ((fTemp11 > fRec38[1]) ? fConst55 : fConst54);
			fRec38[0] = fTemp11 * (1.0f - fTemp12) + fRec38[1] * fTemp12;
			float fTemp13 = tanhf(1.5f * (fTemp10 / (fSlow30 * fRec38[0] + 1.0f)));
			fRec19[IOTA0 & 8191] = fTemp13 - 0.7f * fRec21 - fConst19;
			float fTemp14 = fTemp13 + fSlow31 * fRec19[IOTA0 & 8191];
			float fTemp15 = fTemp14 - (fConst28 * fRec15[1] + fRec16[1]) - fConst19;
			fRec15[0] = fRec15[1] + fConst57 * fTemp15;
			float fTemp16 = fRec15[1] + fConst56 * fTemp15;
			fRec16[0] = fRec16[1] + fConst58 * fTemp16;
			float fRec17 = fTemp16;
			float fRec18 = fRec16[1] + fConst27 * fTemp16;
			float fTemp17 = fTemp14 - (fRec18 + 1.4142135f * fRec17 + fConst26 * (fConst26 * (fConst25 * fRec12[1] + fRec13[1]) + fConst22 * fRec12[1])) - fConst19;
			float fTemp18 = fRec12[1] + fConst60 * fTemp17;
			fRec12[0] = 2.0f * fTemp18 - fRec12[1];
			float fTemp19 = fRec13[1] + fConst25 * fTemp18;
			fRec13[0] = 2.0f * fTemp19 - fRec13[1];
			float fRec14 = fConst59 * fTemp17 + fConst26 * (fConst26 * fTemp19 + fConst61 * fTemp18);
			float fTemp20 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp21 = fRec9[1] + fConst63 * fTemp20;
			fRec9[0] = 2.0f * fTemp21 - fRec9[1];
			float fTemp22 = fRec10[1] + fConst17 * fTemp21;
			fRec10[0] = 2.0f * fTemp22 - fRec10[1];
			float fRec11 = fConst62 * fTemp20 + fConst18 * (fConst18 * fTemp22 + fConst64 * fTemp21);
			float fTemp23 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp24 = fRec6[1] + fConst66 * fTemp23;
			fRec6[0] = 2.0f * fTemp24 - fRec6[1];
			float fTemp25 = fRec7[1] + fConst10 * fTemp24;
			fRec7[0] = 2.0f * fTemp25 - fRec7[1];
			float fRec8 = fConst65 * fTemp23 + fConst11 * (fConst11 * fTemp25 + fConst67 * fTemp24);
			float fTemp26 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst69 * fTemp26;
			float fTemp27 = fRec3[1] + fConst68 * fTemp26;
			fRec4[0] = fRec4[1] + fConst70 * fTemp27;
			float fRec5 = fRec4[1] + fConst1 * fTemp27;
			float fTemp28 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst72 * fTemp28;
			float fTemp29 = fRec0[1] + fConst71 * fTemp28;
			fRec1[0] = fRec1[1] + fConst70 * fTemp29;
			fRec2[IOTA0 & 63] = fRec1[1] + fConst1 * fTemp29;
			float fTemp30 = fSlow32 * (fRec2[IOTA0 & 63] + 0.5f * (fConst79 * fRec2[(IOTA0 - iConst78) & 63] + fConst77 * fRec2[(IOTA0 - iConst75) & 63]));
			output0[i0] = FAUSTFLOAT(fTemp30);
			output1[i0] = FAUSTFLOAT(fTemp30);
			IOTA0 = IOTA0 + 1;
			fVec0[1] = fVec0[0];
			fRec37[1] = fRec37[0];
			fRec36[1] = fRec36[0];
			fRec35[1] = fRec35[0];
			fRec34[1] = fRec34[0];
			fRec33[1] = fRec33[0];
			fRec32[1] = fRec32[0];
			fRec31[1] = fRec31[0];
			fRec30[1] = fRec30[0];
			fRec29[1] = fRec29[0];
			fRec28[1] = fRec28[0];
			fRec27[1] = fRec27[0];
			fRec26[1] = fRec26[0];
			fRec25[1] = fRec25[0];
			fRec24[1] = fRec24[0];
			fRec23[1] = fRec23[0];
			fRec22[1] = fRec22[0];
			fRec20[1] = fRec20[0];
			fRec47[1] = fRec47[0];
			fRec45[1] = fRec45[0];
			fRec43[1] = fRec43[0];
			fRec49[1] = fRec49[0];
			fRec39[1] = fRec39[0];
			fRec40[1] = fRec40[0];
			fRec41[1] = fRec41[0];
			fRec38[1] = fRec38[0];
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
		}
	}
};
dsp* makeFa_surf()    { return new Fa_surf(); }

/* link with : "" */
class Fa_shakeSIG0 {
  private:
	int iVec1[2];
	int iRec19[2];
  public:
	int getNumInputsFa_shakeSIG0() {
		return 0;
	}
	int getNumOutputsFa_shakeSIG0() {
		return 1;
	}
	void instanceInitFa_shakeSIG0(int sample_rate) {
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			iRec19[l2] = 0;
		}
	}
	void fillFa_shakeSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec1[0] = 1;
			iRec19[0] = (iVec1[1] + iRec19[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * float(iRec19[0]));
			iVec1[1] = iVec1[0];
			iRec19[1] = iRec19[0];
		}
	}
};
static Fa_shakeSIG0* newFa_shakeSIG0() { return (Fa_shakeSIG0*)new Fa_shakeSIG0(); }
static void deleteFa_shakeSIG0(Fa_shakeSIG0* dsp) { delete dsp; }
static float ftbl0Fa_shakeSIG0[65536];
static float Fa_shake_faustpower2_f(float value) {
	return value * value;
}
static float Fa_shake_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_shake : public dsp {
 private:
	int iVec0[2];
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst7;
	float fConst10;
	float fConst11;
	float fConst14;
	float fConst17;
	float fConst18;
	float fConst21;
	float fConst24;
	float fConst25;
	float fConst26;
	float fConst27;
	FAUSTFLOAT fHslider0;
	float fConst28;
	int iRec20[2];
	int iRec21[2];
	FAUSTFLOAT fHslider1;
	float fConst29;
	float fConst30;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fConst31;
	float fConst32;
	FAUSTFLOAT fHslider4;
	float fConst34;
	float fConst35;
	float fRec31[2];
	float fConst37;
	float fConst38;
	float fRec29[2];
	float fConst40;
	float fConst41;
	float fConst42;
	float fRec27[2];
	FAUSTFLOAT fHslider5;
	float fRec33[2];
	FAUSTFLOAT fHslider6;
	float fRec23[2];
	float fRec24[2];
	float fRec25[2];
	float fConst43;
	float fConst44;
	float fRec22[2];
	FAUSTFLOAT fHslider7;
	float fConst45;
	float fConst46;
	float fRec15[2];
	float fConst47;
	float fRec16[2];
	float fConst48;
	float fConst49;
	float fRec12[2];
	float fRec13[2];
	float fConst50;
	float fConst51;
	float fConst52;
	float fRec9[2];
	float fRec10[2];
	float fConst53;
	float fConst54;
	float fConst55;
	float fRec6[2];
	float fRec7[2];
	float fConst56;
	float fConst57;
	float fConst58;
	float fRec3[2];
	float fConst59;
	float fRec4[2];
	float fConst60;
	float fConst61;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider8;
 public:
	Fa_shake() {}
	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	static void classInit(int sample_rate) {
		Fa_shakeSIG0* sig0 = newFa_shakeSIG0();
		sig0->instanceInitFa_shakeSIG0(sample_rate);
		sig0->fillFa_shakeSIG0(65536, ftbl0Fa_shakeSIG0);
		deleteFa_shakeSIG0(sig0);
	}
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		float fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, float(fSampleRate)));
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(13194.689f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(2e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 7539.8223f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(3.6e+02f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 2662.5706f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		float fConst19 = std::max<float>(0.001f, std::min<float>(1e+02f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 502.65482f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(188.49556f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = 1.0f / fConst0;
		fConst29 = tanhf(0.0f);
		fConst30 = tanhf(0.18f);
		fConst31 = 0.5f / fConst0;
		fConst32 = tanhf(0.12f);
		float fConst33 = std::tan(std::max<float>(0.0f, std::min<float>(94.24778f / fConst0, 1.5676547f)));
		fConst34 = std::min<float>(3.4028235e+38f, 1.0f / (fConst33 + 1.0f));
		fConst35 = 2.0f * fConst33 * fConst34;
		float fConst36 = std::tan(std::max<float>(0.0f, std::min<float>(43982.297f / fConst0, 1.5676547f)));
		fConst37 = fConst36 * std::min<float>(3.4028235e+38f, 1.0f / (fConst36 + 1.0f));
		fConst38 = 2.0f * fConst37;
		float fConst39 = std::tan(std::max<float>(0.0f, std::min<float>(6911.504f / fConst0, 1.5676547f)));
		fConst40 = std::min<float>(3.4028235e+38f, 1.0f / (fConst39 + 1.0f));
		fConst41 = fConst39 * fConst40;
		fConst42 = 2.0f * fConst41;
		fConst43 = std::exp(-(7.142857f / fConst0));
		fConst44 = std::exp(-(2.5e+02f / fConst0));
		fConst45 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst46 = 2.0f * fConst45;
		fConst47 = 2.0f * fConst26;
		fConst48 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst49 = fConst24 * fConst48;
		fConst50 = 893.8607f / fConst20;
		fConst51 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst52 = fConst17 * fConst51;
		fConst53 = 1884.9556f / fConst13;
		fConst54 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst55 = fConst10 * fConst54;
		fConst56 = 10650.282f / fConst6;
		fConst57 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst58 = 2.0f * fConst57;
		fConst59 = 2.0f * fConst1;
		fConst60 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst61 = 2.0f * fConst60;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(4.5f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(0.4f);
		fHslider3 = FAUSTFLOAT(0.5f);
		fHslider4 = FAUSTFLOAT(1e+01f);
		fHslider5 = FAUSTFLOAT(3.0f);
		fHslider6 = FAUSTFLOAT(0.6f);
		fHslider7 = FAUSTFLOAT(1.2f);
		fHslider8 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			iVec0[l0] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			iRec20[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			iRec21[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec31[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec29[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec27[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec33[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fRec23[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec24[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec25[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec22[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec15[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec16[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec12[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec13[l16] = 0.0f;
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
			fRec0[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec1[l24] = 0.0f;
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
	virtual Fa_shake* clone() {
		return new Fa_shake();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider4, "1", "");
		ui_interface->declare(&fHslider4, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider4, FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(36.0f), FAUSTFLOAT(0.036f));
		ui_interface->declare(&fHslider5, "2", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Bright", &fHslider5, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider6, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider6, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider7, "6", "");
		ui_interface->addHorizontalSlider("Sag", &fHslider7, FAUSTFLOAT(1.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider1, "7", "");
		ui_interface->addHorizontalSlider("Pulse", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "8", "");
		ui_interface->declare(&fHslider0, "scale", "log");
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("Speed", &fHslider0, FAUSTFLOAT(4.5f), FAUSTFLOAT(0.5f), FAUSTFLOAT(11.0f), FAUSTFLOAT(0.0105f));
		ui_interface->declare(&fHslider8, "9", "");
		ui_interface->declare(&fHslider8, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider8, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = fConst28 * float(fHslider0);
		float fSlow1 = 1.0737418e+09f * (fSlow0 - std::rint(fSlow0));
		float fSlow2 = std::floor(fSlow1);
		int iSlow3 = int(16777216.0f * (fSlow1 - fSlow2));
		int iSlow4 = int(fSlow2);
		float fSlow5 = 0.5f * float(fHslider1);
		float fSlow6 = std::exp(3.4f * (float(fHslider2) + -1.0f));
		float fSlow7 = 3.525e-09f * fSlow6;
		float fSlow8 = float(fHslider3);
		float fSlow9 = 4.935e-10f * fSlow6 - 1.974e-11f * fSlow8;
		float fSlow10 = fSlow8 * (fSlow9 + -1.2126e-10f) + fSlow7 + 1.41e-10f;
		float fSlow11 = std::min<float>(3.4028235e+38f, 1.0f / fSlow10);
		float fSlow12 = 4.70564e-07f * fSlow8;
		float fSlow13 = fSlow8 * (1.17641e-05f * fSlow6 + -4.215336e-06f - fSlow12) + 0.000118691f * fSlow6 + 5.18864e-06f;
		float fSlow14 = fSlow13 * fSlow11;
		float fSlow15 = fConst31 * fSlow14;
		float fSlow16 = fConst31 * fSlow13;
		float fSlow17 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider4));
		float fSlow18 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow19 = 0.02503f * fSlow6;
		float fSlow20 = 0.00047f * fSlow8;
		float fSlow21 = float(fHslider6);
		float fSlow22 = 3e-05f * fSlow21 + fSlow20 + fSlow19 + 0.0010012f;
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / fSlow13);
		float fSlow24 = fSlow13 * fSlow10 * fSlow11;
		float fSlow25 = fSlow24 * fSlow23;
		float fSlow26 = 4.41e-07f * fSlow21 + fSlow8 * (4.84664e-07f - fSlow12) + fSlow6 * (1.17641e-05f * fSlow8 + 1.191e-06f) + 4.764e-08f;
		float fSlow27 = fSlow8 * (fSlow9 + 1.974e-11f) + fSlow21 * (fSlow7 + 1.41e-10f * (1.0f - fSlow8)) + fConst31 * fSlow13 * fSlow23 * (fSlow26 + fConst31 * fSlow25 * fSlow22);
		float fSlow28 = fSlow20 + fSlow19 + 0.0157312f;
		float fSlow29 = Fa_shake_faustpower2_f(fSlow23);
		float fSlow30 = std::min<float>(3.4028235e+38f, 1.0f / (fConst31 * fSlow14 * (fConst31 * fSlow24 * fSlow29 * (fSlow28 + fConst31 * fSlow25) + 1.0f) + 1.0f));
		float fSlow31 = fSlow26 * fSlow23;
		float fSlow32 = fConst31 * fSlow25 * fSlow30;
		float fSlow33 = fSlow28 * fSlow30;
		float fSlow34 = fSlow10 * fSlow29;
		float fSlow35 = fConst31 * fSlow13 * Fa_shake_faustpower2_f(fSlow10) * fSlow11 * Fa_shake_faustpower3_f(fSlow23) * fSlow30;
		float fSlow36 = float(fHslider7);
		float fSlow37 = std::pow(1e+01f, 0.05f * (float(fHslider8) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			iVec0[0] = 1;
			int iTemp0 = 1 - iVec0[1];
			int iTemp1 = iSlow3 + iRec21[1];
			iRec20[0] = ((iTemp0) ? 0 : (iSlow4 + iRec20[1] + (iTemp1 >> 24)) & 1073741823);
			iRec21[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			float fTemp2 = tanhf(fSlow17 * (float(input0[i0]) + float(input1[i0])) + 0.12f) - fRec31[1] - fConst32;
			fRec31[0] = fRec31[1] + fConst35 * fTemp2;
			float fRec32 = fConst34 * fTemp2;
			float fTemp3 = fRec32 - fRec29[1];
			fRec29[0] = fRec29[1] + fConst38 * fTemp3;
			float fRec30 = fRec29[1] + fConst37 * fTemp3;
			float fTemp4 = fRec30 - fRec27[1];
			fRec27[0] = fRec27[1] + fConst42 * fTemp4;
			float fRec28 = fConst40 * fTemp4;
			float fTemp5 = fRec30 - fRec33[1];
			fRec33[0] = fRec33[1] + fConst42 * fTemp5;
			float fRec34 = fRec33[1] + fConst41 * fTemp5;
			float fTemp6 = fRec34 + fSlow18 * fRec28;
			float fTemp7 = fRec23[1] + fSlow11 * (fSlow27 * fTemp6 + fSlow16 * (fRec24[1] + fSlow15 * fRec25[1]));
			float fTemp8 = fSlow30 * fTemp7;
			float fTemp9 = fSlow15 * (fRec25[1] + fSlow34 * (fSlow22 * fTemp6 - fSlow33 * fTemp7 - fSlow32 * fTemp7));
			fRec23[0] = 2.0f * (fRec23[1] + fSlow15 * (fTemp9 + fSlow31 * fTemp6 + fRec24[1] - fTemp8)) - fRec23[1];
			fRec24[0] = 2.0f * (fRec24[1] + fTemp9) - fRec24[1];
			fRec25[0] = 2.0f * (fRec25[1] - fSlow35 * fTemp7) - fRec25[1];
			float fRec26 = fTemp8;
			float fTemp10 = tanhf(9.0f * fRec26 + 0.18f) - fConst30;
			float fTemp11 = std::fabs(fTemp10);
			float fTemp12 = ((fTemp11 > fRec22[1]) ? fConst44 : fConst43);
			fRec22[0] = fTemp11 * (1.0f - fTemp12) + fRec22[1] * fTemp12;
			float fTemp13 = (tanhf(1.5f * (fTemp10 / (fSlow36 * fRec22[0] + 1.0f))) - fConst29) * (1.0f - fSlow5 * (ftbl0Fa_shakeSIG0[std::max<int>(0, std::min<int>(int(0.00390625f * float(iRec20[0] >> 6)), 65535))] + 1.0f));
			float fTemp14 = fTemp13 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst46 * fTemp14;
			float fTemp15 = fRec15[1] + fConst45 * fTemp14;
			fRec16[0] = fRec16[1] + fConst47 * fTemp15;
			float fRec17 = fTemp15;
			float fRec18 = fRec16[1] + fConst26 * fTemp15;
			float fTemp16 = fTemp13 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp17 = fRec12[1] + fConst49 * fTemp16;
			fRec12[0] = 2.0f * fTemp17 - fRec12[1];
			float fTemp18 = fRec13[1] + fConst24 * fTemp17;
			fRec13[0] = 2.0f * fTemp18 - fRec13[1];
			float fRec14 = fConst48 * fTemp16 + fConst25 * (fConst25 * fTemp18 + fConst50 * fTemp17);
			float fTemp19 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp20 = fRec9[1] + fConst52 * fTemp19;
			fRec9[0] = 2.0f * fTemp20 - fRec9[1];
			float fTemp21 = fRec10[1] + fConst17 * fTemp20;
			fRec10[0] = 2.0f * fTemp21 - fRec10[1];
			float fRec11 = fConst51 * fTemp19 + fConst18 * (fConst18 * fTemp21 + fConst53 * fTemp20);
			float fTemp22 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp23 = fRec6[1] + fConst55 * fTemp22;
			fRec6[0] = 2.0f * fTemp23 - fRec6[1];
			float fTemp24 = fRec7[1] + fConst10 * fTemp23;
			fRec7[0] = 2.0f * fTemp24 - fRec7[1];
			float fRec8 = fConst54 * fTemp22 + fConst11 * (fConst11 * fTemp24 + fConst56 * fTemp23);
			float fTemp25 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst58 * fTemp25;
			float fTemp26 = fRec3[1] + fConst57 * fTemp25;
			fRec4[0] = fRec4[1] + fConst59 * fTemp26;
			float fRec5 = fRec4[1] + fConst1 * fTemp26;
			float fTemp27 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst61 * fTemp27;
			float fTemp28 = fRec0[1] + fConst60 * fTemp27;
			fRec1[0] = fRec1[1] + fConst59 * fTemp28;
			float fRec2 = fRec1[1] + fConst1 * fTemp28;
			float fTemp29 = fSlow37 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp29);
			output1[i0] = FAUSTFLOAT(fTemp29);
			iVec0[1] = iVec0[0];
			iRec20[1] = iRec20[0];
			iRec21[1] = iRec21[0];
			fRec31[1] = fRec31[0];
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec33[1] = fRec33[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec22[1] = fRec22[0];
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
		}
	}
};
dsp* makeFa_shake()    { return new Fa_shake(); }

/* link with : "" */
static float Fa_jazz2_faustpower2_f(float value) {
	return value * value;
}
static float Fa_jazz2_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_jazz2 : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst7;
	float fConst10;
	float fConst11;
	float fConst14;
	float fConst17;
	float fConst18;
	float fConst19;
	float fConst22;
	float fConst25;
	float fConst26;
	float fConst27;
	float fConst28;
	float fConst29;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst30;
	float fConst31;
	FAUSTFLOAT fHslider2;
	float fConst33;
	float fConst34;
	float fRec28[2];
	float fConst36;
	float fConst37;
	float fRec26[2];
	float fConst39;
	float fConst40;
	float fConst41;
	float fRec24[2];
	FAUSTFLOAT fHslider3;
	float fRec30[2];
	FAUSTFLOAT fHslider4;
	float fRec20[2];
	float fRec21[2];
	float fRec22[2];
	float fConst42;
	float fConst43;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fConst44;
	float fConst45;
	float fRec15[2];
	float fConst46;
	float fRec16[2];
	float fConst47;
	float fConst48;
	float fRec12[2];
	float fRec13[2];
	float fConst49;
	float fConst50;
	float fConst51;
	float fRec9[2];
	float fRec10[2];
	float fConst52;
	float fConst53;
	float fConst54;
	float fRec6[2];
	float fRec7[2];
	float fConst55;
	float fConst56;
	float fConst57;
	float fRec3[2];
	float fConst58;
	float fRec4[2];
	float fConst59;
	float fConst60;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider6;
 public:
	Fa_jazz2() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(15079.645f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(2.6e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 9801.77f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(468.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 3461.3418f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		fConst19 = tanhf(0.0f);
		float fConst20 = std::max<float>(0.001f, std::min<float>(118.75f, fConst4)) / fConst0;
		float fConst21 = fConst0 * std::sin(6.2831855f * fConst20);
		fConst22 = 596.9026f / fConst21;
		float fConst23 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst20, 1.5676547f)));
		float fConst24 = std::max<float>(std::fabs(fConst22), 1.0f);
		fConst25 = fConst24 * fConst23;
		fConst26 = 1.0f / fConst24;
		fConst27 = std::tan(std::max<float>(0.0f, std::min<float>(223.83847f / fConst0, 1.5676547f)));
		fConst28 = fConst27 + 1.4142135f;
		fConst29 = tanhf(0.075f);
		fConst30 = 0.5f / fConst0;
		fConst31 = tanhf(0.05f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(94.24778f / fConst0, 1.5676547f)));
		fConst33 = std::min<float>(3.4028235e+38f, 1.0f / (fConst32 + 1.0f));
		fConst34 = 2.0f * fConst32 * fConst33;
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(43982.297f / fConst0, 1.5676547f)));
		fConst36 = fConst35 * std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(6911.504f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = fConst38 * fConst39;
		fConst41 = 2.0f * fConst40;
		fConst42 = std::exp(-(7.142857f / fConst0));
		fConst43 = std::exp(-(2.5e+02f / fConst0));
		fConst44 = fConst27 * std::min<float>(3.4028235e+38f, 1.0f / (fConst27 * fConst28 + 1.0f));
		fConst45 = 2.0f * fConst44;
		fConst46 = 2.0f * fConst27;
		fConst47 = std::min<float>(3.4028235e+38f, 1.0f / (fConst23 * (fConst22 + fConst23) + 1.0f));
		fConst48 = fConst25 * fConst47;
		fConst49 = 843.14734f / fConst21;
		fConst50 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst51 = fConst17 * fConst50;
		fConst52 = 2450.4424f / fConst13;
		fConst53 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst54 = fConst10 * fConst53;
		fConst55 = 15534.757f / fConst6;
		fConst56 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst57 = 2.0f * fConst56;
		fConst58 = 2.0f * fConst1;
		fConst59 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst60 = 2.0f * fConst59;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(6.0f);
		fHslider3 = FAUSTFLOAT(0.0f);
		fHslider4 = FAUSTFLOAT(0.3f);
		fHslider5 = FAUSTFLOAT(0.4f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec28[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec26[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec24[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec30[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec20[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec21[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec22[l6] = 0.0f;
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
	virtual Fa_jazz2* clone() {
		return new Fa_jazz2();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(6.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(32.0f), FAUSTFLOAT(0.032f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Bright", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->addHorizontalSlider("Sag", &fHslider5, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider6, "7", "");
		ui_interface->declare(&fHslider6, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::exp(3.4f * (float(fHslider0) + -1.0f));
		float fSlow1 = 8.1e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 3.5814e-09f * fSlow0 - 3.366516e-10f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -4.247484e-10f) + fSlow1 + 7.614e-10f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 1.0607618e-05f * fSlow2;
		float fSlow7 = fSlow2 * (0.000112847f * fSlow0 + -1.9801382e-05f - fSlow6) + 0.00032604f * fSlow0 + 3.118776e-05f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst30 * fSlow8;
		float fSlow10 = fConst30 * fSlow7;
		float fSlow11 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.060025f * fSlow0;
		float fSlow14 = 0.00188f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 2.5e-05f * fSlow15 + fSlow14 + fSlow13 + 0.00564235f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 5.4e-07f * fSlow15 + fSlow2 * (1.0654618e-05f - fSlow6) + fSlow0 * (0.000112847f * fSlow2 + 2.04e-06f) + 1.9176e-07f;
		float fSlow21 = fSlow2 * (fSlow3 + 3.366516e-10f) + fSlow15 * (fSlow1 + 7.614e-10f * (1.0f - fSlow2)) + fConst30 * fSlow7 * fSlow17 * (fSlow20 + fConst30 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.02726735f;
		float fSlow23 = Fa_jazz2_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst30 * fSlow8 * (fConst30 * fSlow18 * fSlow23 * (fSlow22 + fConst30 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst30 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst30 * fSlow7 * Fa_jazz2_faustpower2_f(fSlow4) * fSlow5 * Fa_jazz2_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = float(fHslider5);
		float fSlow31 = std::pow(1e+01f, 0.05f * (float(fHslider6) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow11 * (float(input0[i0]) + float(input1[i0])) + 0.05f) - fRec28[1] - fConst31;
			fRec28[0] = fRec28[1] + fConst34 * fTemp0;
			float fRec29 = fConst33 * fTemp0;
			float fTemp1 = fRec29 - fRec26[1];
			fRec26[0] = fRec26[1] + fConst37 * fTemp1;
			float fRec27 = fRec26[1] + fConst36 * fTemp1;
			float fTemp2 = fRec27 - fRec24[1];
			fRec24[0] = fRec24[1] + fConst41 * fTemp2;
			float fRec25 = fConst39 * fTemp2;
			float fTemp3 = fRec27 - fRec30[1];
			fRec30[0] = fRec30[1] + fConst41 * fTemp3;
			float fRec31 = fRec30[1] + fConst40 * fTemp3;
			float fTemp4 = fRec31 + fSlow12 * fRec25;
			float fTemp5 = fRec20[1] + fSlow5 * (fSlow21 * fTemp4 + fSlow10 * (fRec21[1] + fSlow9 * fRec22[1]));
			float fTemp6 = fSlow24 * fTemp5;
			float fTemp7 = fSlow9 * (fRec22[1] + fSlow28 * (fSlow16 * fTemp4 - fSlow27 * fTemp5 - fSlow26 * fTemp5));
			fRec20[0] = 2.0f * (fRec20[1] + fSlow9 * (fTemp7 + fSlow25 * fTemp4 + fRec21[1] - fTemp6)) - fRec20[1];
			fRec21[0] = 2.0f * (fRec21[1] + fTemp7) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] - fSlow29 * fTemp5) - fRec22[1];
			float fRec23 = fTemp6;
			float fTemp8 = tanhf(9.0f * fRec23 + 0.075f) - fConst29;
			float fTemp9 = std::fabs(fTemp8);
			float fTemp10 = ((fTemp9 > fRec19[1]) ? fConst43 : fConst42);
			fRec19[0] = fTemp9 * (1.0f - fTemp10) + fRec19[1] * fTemp10;
			float fTemp11 = tanhf(1.5f * (fTemp8 / (fSlow30 * fRec19[0] + 1.0f)));
			float fTemp12 = fTemp11 - (fConst28 * fRec15[1] + fRec16[1]) - fConst19;
			fRec15[0] = fRec15[1] + fConst45 * fTemp12;
			float fTemp13 = fRec15[1] + fConst44 * fTemp12;
			fRec16[0] = fRec16[1] + fConst46 * fTemp13;
			float fRec17 = fTemp13;
			float fRec18 = fRec16[1] + fConst27 * fTemp13;
			float fTemp14 = fTemp11 - (fRec18 + 1.4142135f * fRec17 + fConst26 * (fConst26 * (fConst25 * fRec12[1] + fRec13[1]) + fConst22 * fRec12[1])) - fConst19;
			float fTemp15 = fRec12[1] + fConst48 * fTemp14;
			fRec12[0] = 2.0f * fTemp15 - fRec12[1];
			float fTemp16 = fRec13[1] + fConst25 * fTemp15;
			fRec13[0] = 2.0f * fTemp16 - fRec13[1];
			float fRec14 = fConst47 * fTemp14 + fConst26 * (fConst26 * fTemp16 + fConst49 * fTemp15);
			float fTemp17 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp18 = fRec9[1] + fConst51 * fTemp17;
			fRec9[0] = 2.0f * fTemp18 - fRec9[1];
			float fTemp19 = fRec10[1] + fConst17 * fTemp18;
			fRec10[0] = 2.0f * fTemp19 - fRec10[1];
			float fRec11 = fConst50 * fTemp17 + fConst18 * (fConst18 * fTemp19 + fConst52 * fTemp18);
			float fTemp20 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp21 = fRec6[1] + fConst54 * fTemp20;
			fRec6[0] = 2.0f * fTemp21 - fRec6[1];
			float fTemp22 = fRec7[1] + fConst10 * fTemp21;
			fRec7[0] = 2.0f * fTemp22 - fRec7[1];
			float fRec8 = fConst53 * fTemp20 + fConst11 * (fConst11 * fTemp22 + fConst55 * fTemp21);
			float fTemp23 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst57 * fTemp23;
			float fTemp24 = fRec3[1] + fConst56 * fTemp23;
			fRec4[0] = fRec4[1] + fConst58 * fTemp24;
			float fRec5 = fRec4[1] + fConst1 * fTemp24;
			float fTemp25 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst60 * fTemp25;
			float fTemp26 = fRec0[1] + fConst59 * fTemp25;
			fRec1[0] = fRec1[1] + fConst58 * fTemp26;
			float fRec2 = fRec1[1] + fConst1 * fTemp26;
			float fTemp27 = fSlow31 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp27);
			output1[i0] = FAUSTFLOAT(fTemp27);
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec30[1] = fRec30[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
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
		}
	}
};
dsp* makeFa_jazz2()    { return new Fa_jazz2(); }

/* link with : "" */
static float Fa_piano_faustpower2_f(float value) {
	return value * value;
}
static float Fa_piano_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_piano : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst7;
	float fConst10;
	float fConst11;
	float fConst14;
	float fConst17;
	float fConst18;
	float fConst19;
	float fConst22;
	float fConst25;
	float fConst26;
	float fConst27;
	float fConst28;
	float fConst29;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst30;
	float fConst31;
	FAUSTFLOAT fHslider2;
	float fConst33;
	float fConst34;
	float fRec28[2];
	float fConst36;
	float fConst37;
	float fRec26[2];
	float fConst39;
	float fConst40;
	float fConst41;
	float fRec24[2];
	FAUSTFLOAT fHslider3;
	float fRec30[2];
	FAUSTFLOAT fHslider4;
	float fRec20[2];
	float fRec21[2];
	float fRec22[2];
	float fConst42;
	float fConst43;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fConst44;
	float fConst45;
	float fRec15[2];
	float fConst46;
	float fRec16[2];
	float fConst47;
	float fConst48;
	float fRec12[2];
	float fRec13[2];
	float fConst49;
	float fConst50;
	float fConst51;
	float fRec9[2];
	float fRec10[2];
	float fConst52;
	float fConst53;
	float fConst54;
	float fRec6[2];
	float fRec7[2];
	float fConst55;
	float fConst56;
	float fConst57;
	float fRec3[2];
	float fConst58;
	float fRec4[2];
	float fConst59;
	float fConst60;
	float fRec0[2];
	float fRec1[2];
	FAUSTFLOAT fHslider6;
 public:
	Fa_piano() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(26703.537f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(4.2e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 15833.627f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(756.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 5591.398f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		fConst19 = tanhf(0.0f);
		float fConst20 = std::max<float>(0.001f, std::min<float>(75.0f, fConst4)) / fConst0;
		float fConst21 = fConst0 * std::sin(6.2831855f * fConst20);
		fConst22 = 376.99112f / fConst21;
		float fConst23 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst20, 1.5676547f)));
		float fConst24 = std::max<float>(std::fabs(fConst22), 1.0f);
		fConst25 = fConst24 * fConst23;
		fConst26 = 1.0f / fConst24;
		fConst27 = std::tan(std::max<float>(0.0f, std::min<float>(141.37167f / fConst0, 1.5676547f)));
		fConst28 = fConst27 + 1.4142135f;
		fConst29 = tanhf(0.045f);
		fConst30 = 0.5f / fConst0;
		fConst31 = tanhf(0.03f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(94.24778f / fConst0, 1.5676547f)));
		fConst33 = std::min<float>(3.4028235e+38f, 1.0f / (fConst32 + 1.0f));
		fConst34 = 2.0f * fConst32 * fConst33;
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(43982.297f / fConst0, 1.5676547f)));
		fConst36 = fConst35 * std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(6911.504f / fConst0, 1.5676547f)));
		fConst39 = std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = fConst38 * fConst39;
		fConst41 = 2.0f * fConst40;
		fConst42 = std::exp(-(7.142857f / fConst0));
		fConst43 = std::exp(-(2.5e+02f / fConst0));
		fConst44 = fConst27 * std::min<float>(3.4028235e+38f, 1.0f / (fConst27 * fConst28 + 1.0f));
		fConst45 = 2.0f * fConst44;
		fConst46 = 2.0f * fConst27;
		fConst47 = std::min<float>(3.4028235e+38f, 1.0f / (fConst23 * (fConst22 + fConst23) + 1.0f));
		fConst48 = fConst25 * fConst47;
		fConst49 = 532.5141f / fConst21;
		fConst50 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst51 = fConst17 * fConst50;
		fConst52 = 3958.4067f / fConst13;
		fConst53 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst54 = fConst10 * fConst53;
		fConst55 = 31592.238f / fConst6;
		fConst56 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst57 = 2.0f * fConst56;
		fConst58 = 2.0f * fConst1;
		fConst59 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst60 = 2.0f * fConst59;
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.5f);
		fHslider1 = FAUSTFLOAT(0.5f);
		fHslider2 = FAUSTFLOAT(4.0f);
		fHslider3 = FAUSTFLOAT(4.0f);
		fHslider4 = FAUSTFLOAT(0.6f);
		fHslider5 = FAUSTFLOAT(0.2f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec28[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec26[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec24[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec30[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec20[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec21[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec22[l6] = 0.0f;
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
	virtual Fa_piano* clone() {
		return new Fa_piano();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.03f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->declare(&fHslider3, "unit", "dB");
		ui_interface->addHorizontalSlider("Bright", &fHslider3, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.012f));
		ui_interface->declare(&fHslider4, "3", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "4", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "5", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->addHorizontalSlider("Sag", &fHslider5, FAUSTFLOAT(0.2f), FAUSTFLOAT(0.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.008f));
		ui_interface->declare(&fHslider6, "7", "");
		ui_interface->declare(&fHslider6, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::exp(3.4f * (float(fHslider0) + -1.0f));
		float fSlow1 = 1.66419e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 4.724676e-10f * fSlow0 - 1.8898704e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -4.7668897e-11f) + fSlow1 + 6.65676e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 2.72568e-07f * fSlow2;
		float fSlow7 = fSlow2 * (6.8142e-06f * fSlow0 + -7.87692e-07f - fSlow6) + 2.85144e-05f * fSlow0 + 1.423476e-06f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst30 * fSlow8;
		float fSlow10 = fConst30 * fSlow7;
		float fSlow11 = 0.5f * std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = std::pow(1e+01f, 0.05f * float(fHslider3));
		float fSlow13 = 0.00831f * fSlow0;
		float fSlow14 = 0.00082f * fSlow2;
		float fSlow15 = float(fHslider4);
		float fSlow16 = 6e-05f * fSlow15 + fSlow14 + fSlow13 + 0.0003324f;
		float fSlow17 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow18 = fSlow7 * fSlow4 * fSlow5;
		float fSlow19 = fSlow18 * fSlow17;
		float fSlow20 = 2.829e-07f * fSlow15 + fSlow2 * (3.21768e-07f - fSlow6) + fSlow0 * (6.8142e-06f * fSlow2 + 7.779e-07f) + 3.1116e-08f;
		float fSlow21 = fSlow2 * (fSlow3 + 1.8898704e-11f) + fSlow15 * (fSlow1 + 6.65676e-11f * (1.0f - fSlow2)) + fConst30 * fSlow7 * fSlow17 * (fSlow20 + fConst30 * fSlow19 * fSlow16);
		float fSlow22 = fSlow14 + fSlow13 + 0.0051074f;
		float fSlow23 = Fa_piano_faustpower2_f(fSlow17);
		float fSlow24 = std::min<float>(3.4028235e+38f, 1.0f / (fConst30 * fSlow8 * (fConst30 * fSlow18 * fSlow23 * (fSlow22 + fConst30 * fSlow19) + 1.0f) + 1.0f));
		float fSlow25 = fSlow20 * fSlow17;
		float fSlow26 = fConst30 * fSlow19 * fSlow24;
		float fSlow27 = fSlow22 * fSlow24;
		float fSlow28 = fSlow4 * fSlow23;
		float fSlow29 = fConst30 * fSlow7 * Fa_piano_faustpower2_f(fSlow4) * fSlow5 * Fa_piano_faustpower3_f(fSlow17) * fSlow24;
		float fSlow30 = float(fHslider5);
		float fSlow31 = std::pow(1e+01f, 0.05f * (float(fHslider6) + -4.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = tanhf(fSlow11 * (float(input0[i0]) + float(input1[i0])) + 0.03f) - fRec28[1] - fConst31;
			fRec28[0] = fRec28[1] + fConst34 * fTemp0;
			float fRec29 = fConst33 * fTemp0;
			float fTemp1 = fRec29 - fRec26[1];
			fRec26[0] = fRec26[1] + fConst37 * fTemp1;
			float fRec27 = fRec26[1] + fConst36 * fTemp1;
			float fTemp2 = fRec27 - fRec24[1];
			fRec24[0] = fRec24[1] + fConst41 * fTemp2;
			float fRec25 = fConst39 * fTemp2;
			float fTemp3 = fRec27 - fRec30[1];
			fRec30[0] = fRec30[1] + fConst41 * fTemp3;
			float fRec31 = fRec30[1] + fConst40 * fTemp3;
			float fTemp4 = fRec31 + fSlow12 * fRec25;
			float fTemp5 = fRec20[1] + fSlow5 * (fSlow21 * fTemp4 + fSlow10 * (fRec21[1] + fSlow9 * fRec22[1]));
			float fTemp6 = fSlow24 * fTemp5;
			float fTemp7 = fSlow9 * (fRec22[1] + fSlow28 * (fSlow16 * fTemp4 - fSlow27 * fTemp5 - fSlow26 * fTemp5));
			fRec20[0] = 2.0f * (fRec20[1] + fSlow9 * (fTemp7 + fSlow25 * fTemp4 + fRec21[1] - fTemp6)) - fRec20[1];
			fRec21[0] = 2.0f * (fRec21[1] + fTemp7) - fRec21[1];
			fRec22[0] = 2.0f * (fRec22[1] - fSlow29 * fTemp5) - fRec22[1];
			float fRec23 = fTemp6;
			float fTemp8 = tanhf(9.0f * fRec23 + 0.045f) - fConst29;
			float fTemp9 = std::fabs(fTemp8);
			float fTemp10 = ((fTemp9 > fRec19[1]) ? fConst43 : fConst42);
			fRec19[0] = fTemp9 * (1.0f - fTemp10) + fRec19[1] * fTemp10;
			float fTemp11 = tanhf(1.5f * (fTemp8 / (fSlow30 * fRec19[0] + 1.0f)));
			float fTemp12 = fTemp11 - (fConst28 * fRec15[1] + fRec16[1]) - fConst19;
			fRec15[0] = fRec15[1] + fConst45 * fTemp12;
			float fTemp13 = fRec15[1] + fConst44 * fTemp12;
			fRec16[0] = fRec16[1] + fConst46 * fTemp13;
			float fRec17 = fTemp13;
			float fRec18 = fRec16[1] + fConst27 * fTemp13;
			float fTemp14 = fTemp11 - (fRec18 + 1.4142135f * fRec17 + fConst26 * (fConst26 * (fConst25 * fRec12[1] + fRec13[1]) + fConst22 * fRec12[1])) - fConst19;
			float fTemp15 = fRec12[1] + fConst48 * fTemp14;
			fRec12[0] = 2.0f * fTemp15 - fRec12[1];
			float fTemp16 = fRec13[1] + fConst25 * fTemp15;
			fRec13[0] = 2.0f * fTemp16 - fRec13[1];
			float fRec14 = fConst47 * fTemp14 + fConst26 * (fConst26 * fTemp16 + fConst49 * fTemp15);
			float fTemp17 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp18 = fRec9[1] + fConst51 * fTemp17;
			fRec9[0] = 2.0f * fTemp18 - fRec9[1];
			float fTemp19 = fRec10[1] + fConst17 * fTemp18;
			fRec10[0] = 2.0f * fTemp19 - fRec10[1];
			float fRec11 = fConst50 * fTemp17 + fConst18 * (fConst18 * fTemp19 + fConst52 * fTemp18);
			float fTemp20 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp21 = fRec6[1] + fConst54 * fTemp20;
			fRec6[0] = 2.0f * fTemp21 - fRec6[1];
			float fTemp22 = fRec7[1] + fConst10 * fTemp21;
			fRec7[0] = 2.0f * fTemp22 - fRec7[1];
			float fRec8 = fConst53 * fTemp20 + fConst11 * (fConst11 * fTemp22 + fConst55 * fTemp21);
			float fTemp23 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst57 * fTemp23;
			float fTemp24 = fRec3[1] + fConst56 * fTemp23;
			fRec4[0] = fRec4[1] + fConst58 * fTemp24;
			float fRec5 = fRec4[1] + fConst1 * fTemp24;
			float fTemp25 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst60 * fTemp25;
			float fTemp26 = fRec0[1] + fConst59 * fTemp25;
			fRec1[0] = fRec1[1] + fConst58 * fTemp26;
			float fRec2 = fRec1[1] + fConst1 * fTemp26;
			float fTemp27 = fSlow31 * fRec2;
			output0[i0] = FAUSTFLOAT(fTemp27);
			output1[i0] = FAUSTFLOAT(fTemp27);
			fRec28[1] = fRec28[0];
			fRec26[1] = fRec26[0];
			fRec24[1] = fRec24[0];
			fRec30[1] = fRec30[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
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
		}
	}
};
dsp* makeFa_piano()    { return new Fa_piano(); }

/* link with : "" */
static float Fa_jtm_faustpower2_f(float value) {
	return value * value;
}
static float Fa_jtm_faustpower3_f(float value) {
	return value * value * value;
}
class Fa_jtm : public dsp {
 private:
	int fSampleRate;
	float fConst1;
	float fConst2;
	float fConst3;
	float fConst7;
	float fConst10;
	float fConst11;
	float fConst14;
	float fConst17;
	float fConst18;
	float fConst21;
	float fConst24;
	float fConst25;
	float fConst26;
	float fConst27;
	float fConst28;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fConst29;
	float fConst30;
	float fConst31;
	float fConst33;
	float fConst34;
	float fRec35[2];
	FAUSTFLOAT fHslider2;
	float fConst36;
	float fConst37;
	float fRec33[2];
	float fConst39;
	float fConst40;
	float fRec31[2];
	float fConst42;
	float fConst43;
	float fRec29[2];
	float fConst45;
	float fConst46;
	float fRec27[2];
	FAUSTFLOAT fHslider3;
	float fRec23[2];
	float fRec24[2];
	float fRec25[2];
	FAUSTFLOAT fHslider4;
	float fConst47;
	float fConst48;
	float fRec22[2];
	float fVec0[2];
	float fConst49;
	float fRec21[2];
	float fConst51;
	float fConst52;
	float fConst53;
	float fRec19[2];
	FAUSTFLOAT fHslider5;
	float fRec37[2];
	float fConst54;
	float fConst55;
	float fRec15[2];
	float fConst56;
	float fRec16[2];
	float fConst57;
	float fConst58;
	float fRec12[2];
	float fRec13[2];
	float fConst59;
	float fConst60;
	float fConst61;
	float fRec9[2];
	float fRec10[2];
	float fConst62;
	float fConst63;
	float fConst64;
	float fRec6[2];
	float fRec7[2];
	float fConst65;
	float fConst66;
	float fConst67;
	float fRec3[2];
	float fConst68;
	float fRec4[2];
	float fConst69;
	float fConst70;
	float fRec0[2];
	float fRec1[2];
	int IOTA0;
	float fRec2[128];
	int iConst73;
	float fConst75;
	int iConst76;
	float fConst77;
	FAUSTFLOAT fHslider6;
 public:
	Fa_jtm() {}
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
		fConst1 = std::tan(std::max<float>(0.0f, std::min<float>(14137.167f / fConst0, 1.5676547f)));
		fConst2 = fConst1 + 0.76536685f;
		fConst3 = fConst1 + 1.847759f;
		float fConst4 = 0.499f * fConst0;
		float fConst5 = std::max<float>(0.001f, std::min<float>(2.7e+03f, fConst4)) / fConst0;
		float fConst6 = fConst0 * std::sin(6.2831855f * fConst5);
		fConst7 = 10178.76f / fConst6;
		float fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst5, 1.5676547f)));
		float fConst9 = std::max<float>(std::fabs(fConst7), 1.0f);
		fConst10 = fConst9 * fConst8;
		fConst11 = 1.0f / fConst9;
		float fConst12 = std::max<float>(0.001f, std::min<float>(486.0f, fConst4)) / fConst0;
		float fConst13 = fConst0 * std::sin(6.2831855f * fConst12);
		fConst14 = 3594.4702f / fConst13;
		float fConst15 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst12, 1.5676547f)));
		float fConst16 = std::max<float>(std::fabs(fConst14), 1.0f);
		fConst17 = fConst16 * fConst15;
		fConst18 = 1.0f / fConst16;
		float fConst19 = std::max<float>(0.001f, std::min<float>(131.25f, fConst4)) / fConst0;
		float fConst20 = fConst0 * std::sin(6.2831855f * fConst19);
		fConst21 = 659.73444f / fConst20;
		float fConst22 = std::tan(std::max<float>(0.0f, std::min<float>(3.1415927f * fConst19, 1.5676547f)));
		float fConst23 = std::max<float>(std::fabs(fConst21), 1.0f);
		fConst24 = fConst23 * fConst22;
		fConst25 = 1.0f / fConst23;
		fConst26 = std::tan(std::max<float>(0.0f, std::min<float>(247.40042f / fConst0, 1.5676547f)));
		fConst27 = fConst26 + 1.4142135f;
		fConst28 = tanhf(0.08f);
		fConst29 = 0.5f / fConst0;
		fConst30 = tanhf(-0.2f);
		fConst31 = tanhf(0.3f);
		float fConst32 = std::tan(std::max<float>(0.0f, std::min<float>(282.74335f / fConst0, 1.5676547f)));
		fConst33 = std::min<float>(3.4028235e+38f, 1.0f / (fConst32 + 1.0f));
		fConst34 = 2.0f * fConst32 * fConst33;
		float fConst35 = std::tan(std::max<float>(0.0f, std::min<float>(157.07964f / fConst0, 1.5676547f)));
		fConst36 = std::min<float>(3.4028235e+38f, 1.0f / (fConst35 + 1.0f));
		fConst37 = 2.0f * fConst35 * fConst36;
		float fConst38 = std::tan(std::max<float>(0.0f, std::min<float>(29845.13f / fConst0, 1.5676547f)));
		fConst39 = fConst38 * std::min<float>(3.4028235e+38f, 1.0f / (fConst38 + 1.0f));
		fConst40 = 2.0f * fConst39;
		float fConst41 = std::tan(std::max<float>(0.0f, std::min<float>(219.91148f / fConst0, 1.5676547f)));
		fConst42 = std::min<float>(3.4028235e+38f, 1.0f / (fConst41 + 1.0f));
		fConst43 = 2.0f * fConst41 * fConst42;
		float fConst44 = std::tan(std::max<float>(0.0f, std::min<float>(26703.537f / fConst0, 1.5676547f)));
		fConst45 = fConst44 * std::min<float>(3.4028235e+38f, 1.0f / (fConst44 + 1.0f));
		fConst46 = 2.0f * fConst45;
		fConst47 = std::exp(-(7.142857f / fConst0));
		fConst48 = std::exp(-(2.5e+02f / fConst0));
		fConst49 = std::pow(0.995f, 4.41e+04f / fConst0);
		float fConst50 = std::tan(std::max<float>(0.0f, std::min<float>(9424.778f / fConst0, 1.5676547f)));
		fConst51 = std::min<float>(3.4028235e+38f, 1.0f / (fConst50 + 1.0f));
		fConst52 = fConst50 * fConst51;
		fConst53 = 2.0f * fConst52;
		fConst54 = fConst26 * std::min<float>(3.4028235e+38f, 1.0f / (fConst26 * fConst27 + 1.0f));
		fConst55 = 2.0f * fConst54;
		fConst56 = 2.0f * fConst26;
		fConst57 = std::min<float>(3.4028235e+38f, 1.0f / (fConst22 * (fConst21 + fConst22) + 1.0f));
		fConst58 = fConst24 * fConst57;
		fConst59 = 1316.3433f / fConst20;
		fConst60 = std::min<float>(3.4028235e+38f, 1.0f / (fConst15 * (fConst14 + fConst15) + 1.0f));
		fConst61 = fConst17 * fConst60;
		fConst62 = 2544.69f / fConst13;
		fConst63 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 * (fConst7 + fConst8) + 1.0f));
		fConst64 = fConst10 * fConst63;
		fConst65 = 18100.68f / fConst6;
		fConst66 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst3 + 1.0f));
		fConst67 = 2.0f * fConst66;
		fConst68 = 2.0f * fConst1;
		fConst69 = fConst1 * std::min<float>(3.4028235e+38f, 1.0f / (fConst1 * fConst2 + 1.0f));
		fConst70 = 2.0f * fConst69;
		float fConst71 = std::max<float>(0.0f, 0.00034f * fConst0);
		int iConst72 = int(std::min<float>(257.0f, fConst71));
		iConst73 = std::min<int>(257, std::max<int>(0, iConst72 + 1));
		float fConst74 = std::floor(fConst71);
		fConst75 = fConst71 - fConst74;
		iConst76 = std::min<int>(257, std::max<int>(0, iConst72));
		fConst77 = fConst74 + (1.0f - fConst71);
	}
	virtual void instanceResetUserInterface() {
		fHslider0 = FAUSTFLOAT(0.4f);
		fHslider1 = FAUSTFLOAT(0.6f);
		fHslider2 = FAUSTFLOAT(18.0f);
		fHslider3 = FAUSTFLOAT(0.6f);
		fHslider4 = FAUSTFLOAT(2.5f);
		fHslider5 = FAUSTFLOAT(3.0f);
		fHslider6 = FAUSTFLOAT(0.0f);
	}
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = l0 + 1) {
			fRec35[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = l1 + 1) {
			fRec33[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = l2 + 1) {
			fRec31[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = l3 + 1) {
			fRec29[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = l4 + 1) {
			fRec27[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = l5 + 1) {
			fRec23[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = l6 + 1) {
			fRec24[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = l7 + 1) {
			fRec25[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = l8 + 1) {
			fRec22[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			fVec0[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			fRec21[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec19[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			fRec37[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec15[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			fRec16[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec12[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			fRec13[l16] = 0.0f;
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
			fRec0[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = l24 + 1) {
			fRec1[l24] = 0.0f;
		}
		IOTA0 = 0;
		for (int l25 = 0; l25 < 128; l25 = l25 + 1) {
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
	virtual Fa_jtm* clone() {
		return new Fa_jtm();
	}
	virtual int getSampleRate() {
		return fSampleRate;
	}
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("stdin");
		ui_interface->declare(&fHslider2, "1", "");
		ui_interface->declare(&fHslider2, "unit", "dB");
		ui_interface->addHorizontalSlider("Gain", &fHslider2, FAUSTFLOAT(18.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(44.0f), FAUSTFLOAT(0.044f));
		ui_interface->declare(&fHslider3, "2", "");
		ui_interface->addHorizontalSlider("Treble", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "3", "");
		ui_interface->addHorizontalSlider("Middle", &fHslider1, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "4", "");
		ui_interface->addHorizontalSlider("Bass", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "5", "");
		ui_interface->addHorizontalSlider("Power", &fHslider4, FAUSTFLOAT(2.5f), FAUSTFLOAT(0.5f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0095f));
		ui_interface->declare(&fHslider5, "6", "");
		ui_interface->declare(&fHslider5, "unit", "dB");
		ui_interface->addHorizontalSlider("Presence", &fHslider5, FAUSTFLOAT(3.0f), FAUSTFLOAT(-6.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.018f));
		ui_interface->declare(&fHslider6, "7", "");
		ui_interface->declare(&fHslider6, "unit", "dB");
		ui_interface->addHorizontalSlider("Volume", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(-3e+01f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.042f));
		ui_interface->closeBox();
	}
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::exp(3.4f * (float(fHslider0) + -1.0f));
		float fSlow1 = 1.07811e-09f * fSlow0;
		float fSlow2 = float(fHslider1);
		float fSlow3 = 9.24561e-10f * fSlow0 - 2.3114025e-11f * fSlow2;
		float fSlow4 = fSlow2 * (fSlow3 + -3.838725e-12f) + fSlow1 + 2.695275e-11f;
		float fSlow5 = std::min<float>(3.4028235e+38f, 1.0f / fSlow4);
		float fSlow6 = 3.062125e-07f * fSlow2;
		float fSlow7 = fSlow2 * (1.22485e-05f * fSlow0 + -5.59625e-08f - fSlow6) + 1.784904e-05f * fSlow0 + 5.44236e-07f;
		float fSlow8 = fSlow7 * fSlow5;
		float fSlow9 = fConst29 * fSlow8;
		float fSlow10 = fConst29 * fSlow7;
		float fSlow11 = std::pow(1e+01f, 0.05f * float(fHslider2));
		float fSlow12 = 0.02227f * fSlow0;
		float fSlow13 = 0.00055f * fSlow2;
		float fSlow14 = float(fHslider3);
		float fSlow15 = 6.75e-05f * fSlow14 + fSlow13 + fSlow12 + 0.00055675f;
		float fSlow16 = std::min<float>(3.4028235e+38f, 1.0f / fSlow7);
		float fSlow17 = fSlow7 * fSlow4 * fSlow5;
		float fSlow18 = fSlow17 * fSlow16;
		float fSlow19 = 9.801e-08f * fSlow14 + fSlow2 * (3.433375e-07f - fSlow6) + fSlow0 * (1.22485e-05f * fSlow2 + 1.87704e-06f) + 4.6926e-08f;
		float fSlow20 = fSlow2 * (fSlow3 + 2.3114025e-11f) + fSlow14 * (fSlow1 + 2.695275e-11f * (1.0f - fSlow2)) + fConst29 * fSlow7 * fSlow16 * (fSlow19 + fConst29 * fSlow18 * fSlow15);
		float fSlow21 = fSlow13 + fSlow12 + 0.00207625f;
		float fSlow22 = Fa_jtm_faustpower2_f(fSlow16);
		float fSlow23 = std::min<float>(3.4028235e+38f, 1.0f / (fConst29 * fSlow8 * (fConst29 * fSlow17 * fSlow22 * (fSlow21 + fConst29 * fSlow18) + 1.0f) + 1.0f));
		float fSlow24 = fSlow19 * fSlow16;
		float fSlow25 = fConst29 * fSlow18 * fSlow23;
		float fSlow26 = fSlow21 * fSlow23;
		float fSlow27 = fSlow4 * fSlow22;
		float fSlow28 = fConst29 * fSlow7 * Fa_jtm_faustpower2_f(fSlow4) * fSlow5 * Fa_jtm_faustpower3_f(fSlow16) * fSlow23;
		float fSlow29 = 8.0f * float(fHslider4);
		float fSlow30 = std::pow(1e+01f, 0.05f * float(fHslider5));
		float fSlow31 = 0.625f * std::pow(1e+01f, 0.05f * (float(fHslider6) + -6.0f));
		for (int i0 = 0; i0 < count; i0 = i0 + 1) {
			float fTemp0 = 0.5f * (float(input0[i0]) + float(input1[i0])) - fRec35[1];
			fRec35[0] = fRec35[1] + fConst34 * fTemp0;
			float fRec36 = fConst33 * fTemp0;
			float fTemp1 = tanhf(fSlow11 * fRec36 + 0.3f) - fRec33[1] - fConst31;
			fRec33[0] = fRec33[1] + fConst37 * fTemp1;
			float fRec34 = fConst36 * fTemp1;
			float fTemp2 = fRec34 - fRec31[1];
			fRec31[0] = fRec31[1] + fConst40 * fTemp2;
			float fRec32 = fRec31[1] + fConst39 * fTemp2;
			float fTemp3 = tanhf(3.0f * fRec32 + -0.2f) - fRec29[1] - fConst30;
			fRec29[0] = fRec29[1] + fConst43 * fTemp3;
			float fRec30 = fConst42 * fTemp3;
			float fTemp4 = fRec30 - fRec27[1];
			fRec27[0] = fRec27[1] + fConst46 * fTemp4;
			float fRec28 = fRec27[1] + fConst45 * fTemp4;
			float fTemp5 = fRec23[1] + fSlow5 * (fSlow20 * fRec28 + fSlow10 * (fRec24[1] + fSlow9 * fRec25[1]));
			float fTemp6 = fSlow23 * fTemp5;
			float fTemp7 = fSlow9 * (fRec25[1] + fSlow27 * (fSlow15 * fRec28 - fSlow26 * fTemp5 - fSlow25 * fTemp5));
			fRec23[0] = 2.0f * (fRec23[1] + fSlow9 * (fTemp7 + fSlow24 * fRec28 + fRec24[1] - fTemp6)) - fRec23[1];
			fRec24[0] = 2.0f * (fRec24[1] + fTemp7) - fRec24[1];
			fRec25[0] = 2.0f * (fRec25[1] - fSlow28 * fTemp5) - fRec25[1];
			float fRec26 = fTemp6;
			float fTemp8 = std::fabs(fSlow29 * fRec26);
			float fTemp9 = ((fTemp8 > fRec22[1]) ? fConst48 : fConst47);
			fRec22[0] = fTemp8 * (1.0f - fTemp9) + fRec22[1] * fTemp9;
			float fTemp10 = tanhf(fSlow29 * (fRec26 / (0.8f * fRec22[0] + 1.0f)) + 0.08f);
			fVec0[0] = fTemp10 - fConst28;
			fRec21[0] = fConst49 * fRec21[1] + fTemp10 - fVec0[1] - fConst28;
			float fTemp11 = fRec21[0] - fRec19[1];
			fRec19[0] = fRec19[1] + fConst53 * fTemp11;
			float fRec20 = fConst51 * fTemp11;
			float fTemp12 = fRec21[0] - fRec37[1];
			fRec37[0] = fRec37[1] + fConst53 * fTemp12;
			float fRec38 = fRec37[1] + fConst52 * fTemp12;
			float fTemp13 = fRec38 + fSlow30 * fRec20;
			float fTemp14 = fTemp13 - (fConst27 * fRec15[1] + fRec16[1]);
			fRec15[0] = fRec15[1] + fConst55 * fTemp14;
			float fTemp15 = fRec15[1] + fConst54 * fTemp14;
			fRec16[0] = fRec16[1] + fConst56 * fTemp15;
			float fRec17 = fTemp15;
			float fRec18 = fRec16[1] + fConst26 * fTemp15;
			float fTemp16 = fTemp13 - (fRec18 + 1.4142135f * fRec17 + fConst25 * (fConst25 * (fConst24 * fRec12[1] + fRec13[1]) + fConst21 * fRec12[1]));
			float fTemp17 = fRec12[1] + fConst58 * fTemp16;
			fRec12[0] = 2.0f * fTemp17 - fRec12[1];
			float fTemp18 = fRec13[1] + fConst24 * fTemp17;
			fRec13[0] = 2.0f * fTemp18 - fRec13[1];
			float fRec14 = fConst57 * fTemp16 + fConst25 * (fConst25 * fTemp18 + fConst59 * fTemp17);
			float fTemp19 = fRec14 - fConst18 * (fConst18 * (fConst17 * fRec9[1] + fRec10[1]) + fConst14 * fRec9[1]);
			float fTemp20 = fRec9[1] + fConst61 * fTemp19;
			fRec9[0] = 2.0f * fTemp20 - fRec9[1];
			float fTemp21 = fRec10[1] + fConst17 * fTemp20;
			fRec10[0] = 2.0f * fTemp21 - fRec10[1];
			float fRec11 = fConst60 * fTemp19 + fConst18 * (fConst18 * fTemp21 + fConst62 * fTemp20);
			float fTemp22 = fRec11 - fConst11 * (fConst11 * (fConst10 * fRec6[1] + fRec7[1]) + fConst7 * fRec6[1]);
			float fTemp23 = fRec6[1] + fConst64 * fTemp22;
			fRec6[0] = 2.0f * fTemp23 - fRec6[1];
			float fTemp24 = fRec7[1] + fConst10 * fTemp23;
			fRec7[0] = 2.0f * fTemp24 - fRec7[1];
			float fRec8 = fConst63 * fTemp22 + fConst11 * (fConst11 * fTemp24 + fConst65 * fTemp23);
			float fTemp25 = fRec8 - (fConst3 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fConst67 * fTemp25;
			float fTemp26 = fRec3[1] + fConst66 * fTemp25;
			fRec4[0] = fRec4[1] + fConst68 * fTemp26;
			float fRec5 = fRec4[1] + fConst1 * fTemp26;
			float fTemp27 = fRec5 - (fConst2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fConst70 * fTemp27;
			float fTemp28 = fRec0[1] + fConst69 * fTemp27;
			fRec1[0] = fRec1[1] + fConst68 * fTemp28;
			fRec2[IOTA0 & 127] = fRec1[1] + fConst1 * fTemp28;
			float fTemp29 = fSlow31 * (fRec2[IOTA0 & 127] + 0.6f * (fConst77 * fRec2[(IOTA0 - iConst76) & 127] + fConst75 * fRec2[(IOTA0 - iConst73) & 127]));
			output0[i0] = FAUSTFLOAT(fTemp29);
			output1[i0] = FAUSTFLOAT(fTemp29);
			fRec35[1] = fRec35[0];
			fRec33[1] = fRec33[0];
			fRec31[1] = fRec31[0];
			fRec29[1] = fRec29[0];
			fRec27[1] = fRec27[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec22[1] = fRec22[0];
			fVec0[1] = fVec0[0];
			fRec21[1] = fRec21[0];
			fRec19[1] = fRec19[0];
			fRec37[1] = fRec37[0];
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
			IOTA0 = IOTA0 + 1;
		}
	}
};
dsp* makeFa_jtm()    { return new Fa_jtm(); }
